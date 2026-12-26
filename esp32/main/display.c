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
#include "esp_attr.h"
#include "esp_timer.h"
#include "freertos/semphr.h"
#include <math.h>
#include "board.h"
#include "display.h"
#include "dome.h"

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

/* How a frame gets to the panel, which wants the high byte of each pixel first:
   - upright: LVGL draws strips in internal memory, two in turn, and each goes straight out.
   - a quarter turn (what Rotation 0 is on this board: the panel sits turned by 90): LVGL draws a strip in internal
     memory, it is turned into a second strip there, and that one goes out while LVGL draws the next.
   - any other angle: LVGL draws into one whole frame in PSRAM, and each panel pixel looks up the frame pixel that
     lands on it.
   Until 1.1.399 a quarter turn also went through the frame in PSRAM: drawn there, read back sideways, one rectangle
   round everything that had moved, and nothing else done until all of it had gone out. That made each frame long, and
   as long as whatever was moving (Ofir 2026-12-25 08:49: "Everything is still super jittery"). */
static uint16_t *frame;                                   /* LCD_W x LCD_H, as LVGL draws it */
static uint16_t *strip[2];
static SemaphoreHandle_t strip_free[2];
#define STRIP_LINES 40                            /* 2 x 29 KB of internal memory: bigger ones left LVGL's own objects to the slow outside memory */
static int strip_lines = STRIP_LINES;              /* 24 if the internal memory for 40 isn't there */
static volatile int angle_deg;                             /* 0..355, clockwise */
static int32_t rot_c = 1 << 16, rot_s = 0;                 /* cos and sin of the angle, 16.16 */
static bool full_next;                                     /* the angle changed: send the whole frame once (ANY_ANGLE) */

static volatile int done_k;                                /* strips finish in the order they were sent */
static lv_display_t *the_disp;
static volatile enum { UPRIGHT, QUARTER, ANY_ANGLE } way;   /* which of the three above */
static bool flush_done(esp_lcd_panel_io_handle_t h, esp_lcd_panel_io_event_data_t *e, void *ctx) {
    if (way == UPRIGHT) { lv_display_flush_ready(the_disp); return false; }
    BaseType_t woke = pdFALSE;
    if (way == QUARTER) { xSemaphoreGiveFromISR(strip_free[1], &woke); return woke == pdTRUE; }   /* strip 1 is the only one sent */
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

static int dome;                                           /* the dome on now, 0 to 3 */
static int in_box(int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; }
#define TILE 16                                            /* small squares: neighbours in the turned frame are neighbours in the slow memory too */
static void send_turned(const lv_area_t *f) {              /* the panel rectangle that the changed part of the frame lands on */
    const int cx = LCD_W / 2, cy = LCD_H / 2;
    int x1 = LCD_W, y1 = LCD_H, x2 = -1, y2 = -1;
    for (int k = 0; k < 4; k++) {                          /* frame point p lands on R(angle) * (p - centre) + centre */
        int64_t dx = (k & 1 ? f->x2 + 1 : f->x1) - cx, dy = (k & 2 ? f->y2 + 1 : f->y1) - cy;
        int px = (int)((dx * rot_c - dy * rot_s) >> 16) + cx, py = (int)((dx * rot_s + dy * rot_c) >> 16) + cy;
        x1 = LV_MIN(x1, px - 2); x2 = LV_MAX(x2, px + 2); y1 = LV_MIN(y1, py - 2); y2 = LV_MAX(y2, py + 2);
    }
    x1 = in_box(x1, 0, LCD_W - 1) & ~1; x2 = in_box(x2, 0, LCD_W - 1) | 1; y1 = in_box(y1, 0, LCD_H - 1) & ~1; y2 = in_box(y2, 0, LCD_H - 1) | 1;
    int w = x2 - x1 + 1;
    for (int y = y1; y <= y2; y += strip_lines) {
        int ye = LV_MIN(y + strip_lines - 1, y2);
        uint16_t *out = next_strip();
        for (int ty = y; ty <= ye; ty += TILE) for (int tx = x1; tx <= x2; tx += TILE) {
            int te = LV_MIN(ty + TILE - 1, ye), xe = LV_MIN(tx + TILE - 1, x2);
            for (int yy = ty; yy <= te; yy++) {
                /* panel point (x, yy) shows frame point R(-angle) * (x - cx, yy - cy) + centre */
                int32_t dy = yy - cy, dx = tx - cx;
                int32_t fx = (dx * rot_c + dy * rot_s) + (cx << 16) + (1 << 15);
                int32_t fy = (-dx * rot_s + dy * rot_c) + (cy << 16) + (1 << 15);
                uint16_t *o = out + (yy - y) * w + (tx - x1);
                for (int x = tx; x <= xe; x++) {
                    int sx = in_box(fx >> 16, 0, LCD_W - 1), sy = in_box(fy >> 16, 0, LCD_H - 1);   /* past the frame's edge: repeat the edge */
                    uint16_t v = dome ? dome_one(frame[sy * LCD_W + sx], sx, sy) : frame[sy * LCD_W + sx];   /* never into the frame, which is kept: it would darken again each time */
                    *o++ = (uint16_t)(v << 8 | v >> 8);
                    fx += rot_c; fy -= rot_s;
                }
            }
        }
        send_strip(x1, y, x2, ye);
    }
}

/* A quarter turn of one strip, internal memory to internal memory, with the bytes put the panel's way round. */
static void IRAM_ATTR turn_strip(const uint16_t *px, int w, int h, uint16_t *out, int a) {
    if (a == 180) { const uint16_t *p = px + w * h; for (int i = 0; i < w * h; i++) { uint16_t v = *--p; *out++ = (uint16_t)(v << 8 | v >> 8); } return; }
    for (int row = 0; row < w; row++) {                    /* each panel row is one column of the strip: up it for 90, down it for 270 */
        const uint16_t *p = a == 90 ? px + (h - 1) * w + row : px + (w - 1 - row); int step = a == 90 ? -w : w;
        for (int i = 0; i < h; i++, p += step) { uint16_t v = *p; *out++ = (uint16_t)(v << 8 | v >> 8); }
    }
}
static void send_quarter(const lv_area_t *f, const uint16_t *px) {
    const int W = LCD_W - 1, H = LCD_H - 1, a = angle_deg;
    xSemaphoreTake(strip_free[1], portMAX_DELAY);          /* the strip before this one has gone */
    turn_strip(px, lv_area_get_width(f), lv_area_get_height(f), strip[1], a);
    if (a == 90)       send_rect(H - f->y2, f->x1, H - f->y1, f->x2, strip[1]);
    else if (a == 180) send_rect(W - f->x2, H - f->y2, W - f->x1, H - f->y1, strip[1]);
    else               send_rect(f->y1, W - f->x2, f->y2, W - f->x1, strip[1]);
}

/* How long frames take, for About: while something moves, the time from one frame to the next, and the part of it
   spent drawing and sending. Each kind of motion (the menus' marbles, Game, Sing) keeps its newest second or more. */
typedef struct { uint32_t n, sum, worst, busy; } run_t;
static run_t run_now, run_kept[MOTION_KINDS]; static int run_kind; static int64_t frame_t0, frame_last;
static uint32_t busy_sum;
static void run_end(void) { if (run_kind && run_now.n >= 40) run_kept[run_kind] = run_now; memset(&run_now, 0, sizeof run_now); frame_last = 0; }
void display_motion(int kind) { if (kind != run_kind) { run_end(); run_kind = kind; } }
bool display_motion_times(int kind, frame_times *t) {
    run_end(); const run_t *k = &run_kept[kind]; if (!k->n) return false;
    t->frame_us = k->sum / k->n; t->worst_us = k->worst; t->busy_us = k->busy / k->n; return true;
}
uint32_t display_busy_us(void) { return busy_sum; }
static void frame_start(lv_event_t *e) { frame_t0 = esp_timer_get_time(); }
static void frame_end(void) {
    int64_t now = esp_timer_get_time(); uint32_t busy = (uint32_t)(now - frame_t0), gap = (uint32_t)(now - frame_last);
    busy_sum += busy;
    if (frame_last && gap < 120000) { run_now.n++; run_now.sum += gap; run_now.busy += busy; if (gap > run_now.worst) run_now.worst = gap; }
    else if (frame_last) run_end();                        /* it had stopped */
    if (run_now.n >= 600) { run_now.n /= 2; run_now.sum /= 2; run_now.busy /= 2; }   /* the newest count most */
    frame_last = now;
}

static lv_area_t dirty; static bool have_dirty;
static volatile uint32_t frames;                           /* frames sent, for the frame rate in Settings */
uint32_t display_frames(void) { return frames; }
static void flush(lv_display_t *disp, const lv_area_t *a, uint8_t *px) {
    bool last = lv_display_flush_is_last(disp);
    if (last) frames++;
    if (dome && way != ANY_ANGLE) dome_lay((uint16_t *)px, a->x1, a->y1, a->x2, a->y2);
    if (way == UPRIGHT) {
        lv_draw_sw_rgb565_swap(px, (uint32_t)lv_area_get_size(a));
        send_rect(a->x1, a->y1, a->x2, a->y2, (uint16_t *)px);
        if (last) frame_end();
        return;                                            /* flush_done says when it has gone */
    }
    if (way == QUARTER) { send_quarter(a, (uint16_t *)px); if (last) frame_end(); lv_display_flush_ready(disp); return; }
    if (!have_dirty) { dirty = *a; have_dirty = true; }
    else { dirty.x1 = LV_MIN(dirty.x1, a->x1); dirty.y1 = LV_MIN(dirty.y1, a->y1); dirty.x2 = LV_MAX(dirty.x2, a->x2); dirty.y2 = LV_MAX(dirty.y2, a->y2); }
    if (last) {
        static const lv_area_t all = { 0, 0, LCD_W - 1, LCD_H - 1 };
        send_turned(full_next ? &all : &dirty); full_next = have_dirty = false;
        wait_all(); frame_end();
    }
    lv_display_flush_ready(disp);
}

/* LVGL's drawing memory for the way frames go out now. */
static void set_way(int deg) {
    int want = deg == 0 ? UPRIGHT : deg % 90 == 0 ? QUARTER : ANY_ANGLE;
    if (!the_disp || want == (int)way) return;
    tx_param(0x00, NULL, 0);                               /* no operation: it waits until every strip under way has gone */
    way = want; have_dirty = false;
    size_t sz = LCD_W * strip_lines * 2;
    if (want == ANY_ANGLE) lv_display_set_buffers(the_disp, frame, NULL, LCD_W * LCD_H * 2, LV_DISPLAY_RENDER_MODE_DIRECT);
    else lv_display_set_buffers(the_disp, strip[0], want == UPRIGHT ? strip[1] : NULL, sz, LV_DISPLAY_RENDER_MODE_PARTIAL);
}
void display_set_angle(int deg) {
    deg = ((deg % 360) + 360) % 360;
    set_way(deg);
    float r = deg * 3.14159265f / 180.0f;
    rot_c = (int32_t)lrintf(cosf(r) * 65536.0f);
    rot_s = (int32_t)lrintf(sinf(r) * 65536.0f);
    angle_deg = deg;
    full_next = true;
    lv_obj_invalidate(lv_screen_active());
}
int display_angle(void) { return angle_deg; }
void display_dome(int k, int edge, const int *code) {
    static uint8_t *map; static int had, at[4]; const int none[4] = { 0 }, *c = k && code ? code : none; if (k == dome && (!k || edge == had) && !memcmp(c, at, sizeof at)) return;
    if (k && !map) {
        uint16_t *tones = heap_caps_calloc(1, DOME_TONES, MALLOC_CAP_SPIRAM); int8_t *bend = heap_caps_malloc(2 * DOME_BEND * DOME_BEND, MALLOC_CAP_SPIRAM); map = heap_caps_malloc(DOME_W * DOME_W, MALLOC_CAP_SPIRAM);
        if (!tones || !bend || !map) { heap_caps_free(tones); heap_caps_free(bend); heap_caps_free(map); map = NULL; return; }
        dome_room(tones, bend);
    }
    had = edge; memcpy(at, c, sizeof at); dome = k; dome_make(map, k, edge, k ? code : NULL); lv_obj_invalidate(lv_screen_active());
}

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
    if (!strip[0] || !strip[1]) {                  /* not enough: smaller ones */
        free(strip[0]); free(strip[1]);
        strip_lines = 24; sz = LCD_W * strip_lines * 2;
        for (int k = 0; k < 2; k++) strip[k] = heap_caps_malloc(sz, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    }
    for (int k = 0; k < 2; k++) { strip_free[k] = xSemaphoreCreateBinary(); xSemaphoreGive(strip_free[k]); }
    ESP_LOGI(TAG, "screen strips of %d lines", strip_lines);
    frame = heap_caps_malloc(LCD_W * LCD_H * 2, MALLOC_CAP_SPIRAM);
    assert(strip[0] && strip[1] && frame);
    the_disp = disp; way = UPRIGHT;
    lv_display_set_buffers(disp, strip[0], strip[1], sz, LV_DISPLAY_RENDER_MODE_PARTIAL);   /* upright to start */
    lv_display_set_flush_cb(disp, flush);
    lv_display_add_event_cb(disp, round_area, LV_EVENT_INVALIDATE_AREA, NULL);
    lv_display_add_event_cb(disp, frame_start, LV_EVENT_REFR_START, NULL);
    display_backlight(90);
    ESP_LOGI(TAG, "screen on (%s, version %d settings)", BOARD_NAME, version);
    return disp;
}
