/*
 * touch.c - CST816S/T touch chip over I2C, as an LVGL pointer.
 * Registers 0x02..0x06: number of fingers, then X and Y (12 bits each).
 * The chip sleeps between touches and may not answer then; that just means "not touched".
 */
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2c_master.h"
#include "driver/gpio.h"
#include "esp_log.h"
#include "lvgl.h"
#include "board.h"
#include "boards.h"
#include "touch.h"
#include "display.h"
#include "touch_path.h"
#include "ui.h"
#include <math.h>

static i2c_master_dev_handle_t dev;
static i2c_master_bus_handle_t bus;
static bool swallow;

/* A task of its own asks the chip, on the other core. A sleeping chip doesn't answer, and each try then waits for the
   wires and writes error lines to the USB log; that used to stand in the way of the picture, 60 times a second. */
static touch_path path;
static void touch_task(void *arg) {
    for (;;) {
        uint8_t reg = 0x02, b[5]; uint32_t v = 0;
        if (i2c_master_transmit_receive(dev, &reg, 1, b, 5, 20) == ESP_OK && (b[0] & 0x0f))
            v = 1u << 31 | (uint32_t)((b[1] & 0x0f) << 8 | b[2]) << 12 | (uint32_t)((b[3] & 0x0f) << 8 | b[4]);
        touch_path_put(&path, v);
        vTaskDelay(pdMS_TO_TICKS(8));
    }
}
static void read_cb(lv_indev_t *indev, lv_indev_data_t *d) {
    uint32_t v = touch_path_get(&path);
    if (v) {
        int x = (int)((v >> 12) & 0xfff) * LCD_W / board->w, y = (int)(v & 0xfff) * LCD_H / board->h;   /* on the page */
        int a = display_angle();
        if (a) {                                          /* the picture is turned: turn the touch back */
            float r = a * 3.14159265f / 180.0f, c = cosf(r), s = sinf(r), dx = x - 180, dy = y - 180;
            x = (int)lrintf(180 + dx * c + dy * s);
            y = (int)lrintf(180 - dx * s + dy * c);
        }
        const bool lights = ui_lights();
        if (display_wake() && !lights) swallow = true;   /* a touch on a dark screen only wakes it: */
        if (swallow) { d->state = LV_INDEV_STATE_RELEASED; return; }   /* nothing is pressed until the finger lifts */
        d->point.x = x; d->point.y = y;
        d->state = LV_INDEV_STATE_PRESSED;
    } else { d->state = LV_INDEV_STATE_RELEASED; swallow = false; }
}

void touch_start(void) {
    gpio_config_t g = { .pin_bit_mask = 1ULL << board->touch.rst, .mode = GPIO_MODE_OUTPUT };
    gpio_config(&g);
    gpio_set_level(board->touch.rst, 0); vTaskDelay(pdMS_TO_TICKS(10));
    gpio_set_level(board->touch.rst, 1); vTaskDelay(pdMS_TO_TICKS(50));
    i2c_master_bus_config_t bc = { .i2c_port = I2C_NUM_0, .sda_io_num = board->touch.sda, .scl_io_num = board->touch.scl,
                                   .clk_source = I2C_CLK_SRC_DEFAULT, .glitch_ignore_cnt = 7,
                                   .flags.enable_internal_pullup = true };
    ESP_ERROR_CHECK(i2c_new_master_bus(&bc, &bus));
    i2c_device_config_t dc = { .dev_addr_length = I2C_ADDR_BIT_LEN_7, .device_address = board->touch.addr, .scl_speed_hz = 400000 };
    ESP_ERROR_CHECK(i2c_master_bus_add_device(bus, &dc, &dev));
    esp_log_level_set("i2c.master", ESP_LOG_NONE);         /* no answer from a sleeping chip is not news */
    { uint8_t reg = 0xA7, id = 0; board_touch_id(i2c_master_transmit_receive(dev, &reg, 1, &id, 1, 20) == ESP_OK ? id : -1); }   /* which chip it is: it has just been reset, so it is awake */
    xTaskCreatePinnedToCore(touch_task, "touch", 3072, NULL, 3, NULL, portNUM_PROCESSORS - 1);
    lv_indev_t *in = lv_indev_create();
    lv_indev_set_type(in, LV_INDEV_TYPE_POINTER);
    lv_indev_set_read_cb(in, read_cb);
}

/* I2C scan for Settings: asks every address on the touch chip's wires whether a chip answers there.
   Fills found[] with the addresses that did and returns how many. */
int touch_bus_scan(uint8_t *found, int cap) {
    int n = 0;
    if (!bus) return 0;
    for (int a = 0x08; a < 0x78 && n < cap; a++)
        if (i2c_master_probe(bus, a, 30) == ESP_OK) found[n++] = (uint8_t)a;
    return n;
}
