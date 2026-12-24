/*
 * display.c - the round ST77916 screen over quad SPI, drawn by LVGL.
 * The ST77916 takes each command as a 32-bit word: 0x02 <cmd> for a command with data,
 * 0x32 <0x2C> for pixel data on all four lines (as Espressif's esp_lcd_st77916 driver does).
 */
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "driver/ledc.h"
#include "esp_lcd_panel_io.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/semphr.h"
#include <math.h>
#include "board.h"
#include "display.h"

static const char *TAG = "display";
static esp_lcd_panel_io_handle_t io;

typedef struct { uint8_t cmd; const uint8_t *data; uint8_t len; uint16_t wait_ms; } init_cmd;
static const init_cmd INIT_V1[] = {
#include "st77916_init_v1.inc"
};
static const init_cmd INIT_V2[] = {
#include "st77916_init_v2.inc"
};

static esp_err_t tx_param(uint8_t cmd, const void *d, size_t n) {
    return esp_lcd_panel_io_tx_param(io, (0x02u << 24) | ((uint32_t)cmd << 8), d, n);
}

/* The whole picture lives in one frame in PSRAM (LVGL draws only what changed into it). Each flush sends
   strips of it to the panel through two small DMA buffers, swapping the bytes on the way, since the panel
   wants the high byte first. When the screen is turned by a setting, the whole frame is sent turned, every
   time: each panel pixel looks up the frame pixel that lands on it, so any angle works, in 5-degree steps. */
static uint16_t *frame;                                   /* LCD_W x LCD_H, as LVGL draws it */
static uint16_t *strip[2];
static SemaphoreHandle_t strip_free[2];
#define STRIP_LINES 60                            /* bigger strips: fewer sends a frame (2 x 43 KB of internal memory) */
static int strip_lines = STRIP_LINES;              /* 40 if the internal memory for 60 isn't there */
static volatile int angle_deg;                             /* 0..355, clockwise */
static int32_t rot_c = 1 << 16, rot_s = 0;                 /* cos and sin of the angle, 16.16 */
static bool full_next;                                     /* the angle changed: send the whole frame once */

static volatile int done_k;                                /* strips finish in the order they were sent */
static lv_display_t *the_disp;
static volatile bool direct;                               /* turned: whole frames from PSRAM; upright: LVGL's own strips */
static bool flush_done(esp_lcd_panel_io_handle_t h, esp_lcd_panel_io_event_data_t *e, void *ctx) {
    if (!direct) { lv_display_flush_ready(the_disp); return false; }
    BaseType_t woke = pdFALSE;
    xSemaphoreGiveFromISR(strip_free[done_k], &woke);
    done_k ^= 1;
    return woke == pdTRUE;
}

static int strip_k;
static void send_rect(int x1, int y1, int x2, int y2, const uint16_t *px) {   /* px: this rectangle, packed */
    uint8_t c[4] = { x1 >> 8, x1 & 0xff, x2 >> 8, x2 & 0xff };
    uint8_t r[4] = { y1 >> 8, y1 & 0xff, y2 >> 8, y2 & 0xff };
    tx_param(0x2A, c, 4);
    tx_param(0x2B, r, 4);
    esp_lcd_panel_io_tx_color(io, (0x32u << 24) | (0x2Cu << 8), px, (size_t)(x2 - x1 + 1) * (y2 - y1 + 1) * 2);
}
static uint16_t *next_strip(void) {
    xSemaphoreTake(strip_free[strip_k], portMAX_DELAY);
    return strip[strip_k];
}
static void send_strip(int x1, int y1, int x2, int y2) {
    send_rect(x1, y1, x2, y2, strip[strip_k]);
    strip_k ^= 1;
}
static void wait_all(void) {
    for (int k = 0; k < 2; k++) { xSemaphoreTake(strip_free[k], portMAX_DELAY); }
    for (int k = 0; k < 2; k++) xSemaphoreGive(strip_free[k]);
}

static void send_area(int x1, int y1, int x2, int y2) {    /* not turned: straight from the frame */
    int w = x2 - x1 + 1;
    for (int y = y1; y <= y2; y += strip_lines) {
        int ye = y + strip_lines - 1 > y2 ? y2 : y + strip_lines - 1;
        uint16_t *o = next_strip();
        for (int yy = y; yy <= ye; yy++) {
            const uint16_t *f = frame + yy * LCD_W + x1;
            for (int x = 0; x < w; x++) { uint16_t v = f[x]; *o++ = (uint16_t)(v << 8 | v >> 8); }
        }
        send_strip(x1, y, x2, ye);
    }
}
static void send_turned(void) {                            /* every panel pixel, from the turned frame */
    const int cx = LCD_W / 2, cy = LCD_H / 2;
    for (int y = 0; y < LCD_H; y += strip_lines) {
        uint16_t *o = next_strip();
        for (int yy = y; yy < y + strip_lines; yy++) {
            /* panel point (x, yy) shows frame point R(-angle) * (x - cx, yy - cy) + centre */
            int32_t dy = yy - cy, dx = -cx;
            int32_t fx = (dx * rot_c + dy * rot_s) + (cx << 16) + (1 << 15);
            int32_t fy = (-dx * rot_s + dy * rot_c) + (cy << 16) + (1 << 15);
            for (int x = 0; x < LCD_W; x++) {
                int sx = fx >> 16, sy = fy >> 16;
                sx = sx < 0 ? 0 : sx >= LCD_W ? LCD_W - 1 : sx;   /* past the frame's edge: repeat the edge, so the */
                sy = sy < 0 ? 0 : sy >= LCD_H ? LCD_H - 1 : sy;   /* round edge shows the same colour right to the end */
                uint16_t v = frame[sy * LCD_W + sx];
                *o++ = (uint16_t)(v << 8 | v >> 8);
                fx += rot_c; fy -= rot_s;
            }
        }
        send_strip(0, y, LCD_W - 1, y + strip_lines - 1);
    }
}

/* A quarter turn (90, 180 or 270): only the panel rectangle that the changed part of the frame lands on, with
   plain index arithmetic, so a turned puck draws as fast as an upright one instead of resending every pixel. */
static void send_quarter(const lv_area_t *f) {
    const int W = LCD_W - 1, H = LCD_H - 1, a = angle_deg;
    int x1, y1, x2, y2;                                    /* the panel rectangle */
    if (a == 90)       { x1 = H - f->y2; x2 = H - f->y1; y1 = f->x1;     y2 = f->x2; }
    else if (a == 180) { x1 = W - f->x2; x2 = W - f->x1; y1 = H - f->y2; y2 = H - f->y1; }
    else               { x1 = f->y1;     x2 = f->y2;     y1 = W - f->x2; y2 = W - f->x1; }
    int w = x2 - x1 + 1;
    for (int y = y1; y <= y2; y += strip_lines) {
        int ye = y + strip_lines - 1 > y2 ? y2 : y + strip_lines - 1;
        uint16_t *o = next_strip();
        for (int py = y; py <= ye; py++) {
            const uint16_t *src; int step;                 /* the frame pixels this panel row shows, left to right */
            if (a == 90)       { src = frame + (H - x1) * LCD_W + py;       step = -LCD_W; }   /* frame (py, H - px) */
            else if (a == 180) { src = frame + (H - py) * LCD_W + (W - x1); step = -1; }       /* frame (W - px, H - py) */
            else               { src = frame + x1 * LCD_W + (W - py);       step = LCD_W; }    /* frame (W - py, px) */
            for (int x = 0; x < w; x++, src += step) { uint16_t v = *src; *o++ = (uint16_t)(v << 8 | v >> 8); }
        }
        send_strip(x1, y, x2, ye);
    }
}

static lv_area_t dirty; static bool have_dirty;
static volatile uint32_t frames;                           /* frames sent, for the frame rate in Settings */
uint32_t display_frames(void) { return frames; }
static void flush(lv_display_t *disp, const lv_area_t *a, uint8_t *px) {
    if (lv_display_flush_is_last(disp)) frames++;
    if (!direct) {                                         /* upright: as before, fast from internal memory */
        lv_draw_sw_rgb565_swap(px, (uint32_t)lv_area_get_size(a));
        send_rect(a->x1, a->y1, a->x2, a->y2, (uint16_t *)px);
        return;                                            /* flush_done says when it has gone */
    }
    if (!have_dirty) { dirty = *a; have_dirty = true; }
    else { dirty.x1 = LV_MIN(dirty.x1, a->x1); dirty.y1 = LV_MIN(dirty.y1, a->y1); dirty.x2 = LV_MAX(dirty.x2, a->x2); dirty.y2 = LV_MAX(dirty.y2, a->y2); }
    if (lv_display_flush_is_last(disp)) {
        bool quarter = angle_deg == 90 || angle_deg == 180 || angle_deg == 270;
        if (quarter) { lv_area_t all = { 0, 0, LCD_W - 1, LCD_H - 1 }; send_quarter(full_next ? &all : &dirty); full_next = false; }
        else if (angle_deg || full_next) { if (angle_deg) send_turned(); else send_area(0, 0, LCD_W - 1, LCD_H - 1); full_next = false; }
        else send_area(dirty.x1, dirty.y1, dirty.x2, dirty.y2);
        have_dirty = false;
        wait_all();
    }
    lv_display_flush_ready(disp);
}

void display_set_angle(int deg) {
    deg = ((deg % 360) + 360) % 360;
    bool want = deg != 0;
    if (want != direct && the_disp) {                      /* switch how frames are drawn */
        direct = want;
        if (want) lv_display_set_buffers(the_disp, frame, NULL, LCD_W * LCD_H * 2, LV_DISPLAY_RENDER_MODE_DIRECT);
        else lv_display_set_buffers(the_disp, strip[0], strip[1], LCD_W * strip_lines * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);
    }
    float r = deg * 3.14159265f / 180.0f;
    rot_c = (int32_t)lrintf(cosf(r) * 65536.0f);
    rot_s = (int32_t)lrintf(sinf(r) * 65536.0f);
    angle_deg = deg;
    full_next = true;
    lv_obj_invalidate(lv_screen_active());
}
int display_angle(void) { return angle_deg; }

/* This panel wants areas that start on an even pixel and end on an odd one. */
static void round_area(lv_event_t *e) {
    lv_area_t *a = lv_event_get_param(e);
    a->x1 &= ~1; a->y1 &= ~1;
    a->x2 |= 1;  a->y2 |= 1;
}

static int light = 90;                                     /* the screen light setting, while awake */
static volatile int sleep_level;                           /* 0 awake, 1 dimmed, 2 off */
static void set_duty(int percent) {
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, (uint32_t)percent * 8191 / 100);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
}
static void fade_duty(int percent, int ms) {              /* the chip's own fader: a smooth change, no work for us */
    ledc_set_fade_with_time(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, (uint32_t)percent * 8191 / 100, ms);
    ledc_fade_start(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, LEDC_FADE_NO_WAIT);
}
void display_backlight(int percent) { light = percent; if (!sleep_level) set_duty(percent); }
void display_sleep(int level) {
    if (level == sleep_level) return;
    sleep_level = level;
    int to = level == 0 ? light : level == 1 ? (light / 5 > 3 ? light / 5 : 3) : 0;
    fade_duty(to, level == 0 ? 150 : 1500);             /* fades down over 1.5 s, back up quickly */
}
int display_sleeping(void) { return sleep_level; }
bool display_wake(void) {
    if (!sleep_level) return false;
    display_sleep(0);
    lv_display_trigger_activity(NULL);
    return true;
}

/* Reset the panel and send one version's start-up settings. Called again during setup to try the other. */
void display_panel_init(int version) {
    static bool rst_ready;
    if (!rst_ready) { gpio_config_t g = { .pin_bit_mask = 1ULL << LCD_PIN_RST, .mode = GPIO_MODE_OUTPUT }; gpio_config(&g); rst_ready = true; }
    gpio_set_level(LCD_PIN_RST, 0); vTaskDelay(pdMS_TO_TICKS(20));
    gpio_set_level(LCD_PIN_RST, 1); vTaskDelay(pdMS_TO_TICKS(120));
    const init_cmd *init = version == 2 ? INIT_V2 : INIT_V1;
    size_t count = version == 2 ? sizeof(INIT_V2) / sizeof(INIT_V2[0]) : sizeof(INIT_V1) / sizeof(INIT_V1[0]);
    if (version != 2) {
        /* as Espressif's driver does before its default table: memory order RGB, 16-bit colour */
        tx_param(0x36, (uint8_t[]){ 0x00 }, 1);
        tx_param(0x3A, (uint8_t[]){ 0x55 }, 1);
    }
    for (size_t i = 0; i < count; i++) {
        tx_param(init[i].cmd, init[i].data, init[i].len);
        if (init[i].wait_ms) vTaskDelay(pdMS_TO_TICKS(init[i].wait_ms));
    }
    if (version != 2) {
        tx_param(0x21, NULL, 0);                          /* colours inverted, as the seller's demo sets */
        tx_param(0x29, NULL, 0);                          /* display on (version 2's table does both itself) */
    }
    vTaskDelay(pdMS_TO_TICKS(20));

    lv_obj_t *s = lv_screen_active();
    if (s) lv_obj_invalidate(s);                           /* draw everything again with the new settings */
}

lv_display_t *display_start(int version) {
    ledc_timer_config_t t = { .speed_mode = LEDC_LOW_SPEED_MODE, .duty_resolution = LEDC_TIMER_13_BIT,
                              .timer_num = LEDC_TIMER_0, .freq_hz = 5000, .clk_cfg = LEDC_AUTO_CLK };
    ledc_timer_config(&t);
    ledc_channel_config_t ch = { .gpio_num = LCD_PIN_BL, .speed_mode = LEDC_LOW_SPEED_MODE, .channel = LEDC_CHANNEL_0,
                                 .timer_sel = LEDC_TIMER_0, .duty = 0 };
    ledc_channel_config(&ch);
    ledc_fade_func_install(0);

    const int lines = STRIP_LINES;
    spi_bus_config_t bus = {
        .sclk_io_num = LCD_PIN_SCLK, .data0_io_num = LCD_PIN_D0, .data1_io_num = LCD_PIN_D1,
        .data2_io_num = LCD_PIN_D2, .data3_io_num = LCD_PIN_D3,
        .max_transfer_sz = LCD_W * lines * 2, .flags = SPICOMMON_BUSFLAG_QUAD,
    };
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_SPI_HOST, &bus, SPI_DMA_CH_AUTO));

    lv_display_t *disp = lv_display_create(LCD_W, LCD_H);
    esp_lcd_panel_io_spi_config_t ioc = {
        .cs_gpio_num = LCD_PIN_CS, .dc_gpio_num = -1, .spi_mode = 0, .pclk_hz = LCD_PCLK_HZ,
        .trans_queue_depth = 4, .lcd_cmd_bits = 32, .lcd_param_bits = 8,
        .on_color_trans_done = flush_done, .user_ctx = NULL,
        .flags = { .quad_mode = 1 },
    };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_SPI_HOST, &ioc, &io));

    display_panel_init(version);

    size_t sz = LCD_W * STRIP_LINES * 2;
    for (int k = 0; k < 2; k++) strip[k] = heap_caps_malloc(sz, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    if (!strip[0] || !strip[1]) {                  /* not enough: fall back to the 40-line strips of v0.0.17 */
        free(strip[0]); free(strip[1]);
        strip_lines = 40; sz = LCD_W * strip_lines * 2;
        for (int k = 0; k < 2; k++) strip[k] = heap_caps_malloc(sz, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    }
    for (int k = 0; k < 2; k++) { strip_free[k] = xSemaphoreCreateBinary(); xSemaphoreGive(strip_free[k]); }
    ESP_LOGI(TAG, "screen strips of %d lines", strip_lines);
    frame = heap_caps_malloc(LCD_W * LCD_H * 2, MALLOC_CAP_SPIRAM);
    assert(strip[0] && strip[1] && frame);
    the_disp = disp; direct = false;
    lv_display_set_buffers(disp, strip[0], strip[1], sz, LV_DISPLAY_RENDER_MODE_PARTIAL);   /* upright to start */
    lv_display_set_flush_cb(disp, flush);
    lv_display_add_event_cb(disp, round_area, LV_EVENT_INVALIDATE_AREA, NULL);
    display_backlight(90);
    ESP_LOGI(TAG, "screen on (%s, version %d settings)", BOARD_NAME, version);
    return disp;
}
