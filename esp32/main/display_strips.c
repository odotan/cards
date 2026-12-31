/*
 * display_strips.c - display.h for a board without outside memory: the round GC9A01 over one data wire.
 *
 * There is no room for a whole picture here (240 x 240 is 113 KB), so what LVGL draws goes out strip by strip, as it is done.
 * The page is the same 360 by 360 as on every board (board.h). Each strip is made two thirds as big on its way out: every three dots
 * become two, each a mix of the ones it lies on, so letters and round edges come out as smooth as they went in.
 */
#include <string.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_lcd_panel_io.h"
#include "esp_heap_caps.h"
#include "esp_attr.h"
#include "esp_log.h"
#include "lvgl_private.h"
#include "board.h"
#include "boards.h"
#include "display.h"
#include "light.h"
#include "crash.h"

static const char *TAG = "display";
static esp_lcd_panel_io_handle_t io;
typedef struct { uint8_t cmd; const uint8_t *data; uint8_t len; uint16_t wait_ms; } init_cmd;
static const init_cmd INIT[] = {
#include "gc9a01_init.inc"
};

#define FROM 3                                              /* so many dots of the page */
#define TO 2                                                /* become so many of the glass */
#define GLASS (LCD_W * TO / FROM)
#if UPDATER
#define STRIP_LINES 18                                      /* Wi-Fi and its locks need the rest */
#else
#define STRIP_LINES 36                                      /* of the page; both ways a number that FROM divides */
#endif
#define STRIP_PX (LCD_W * STRIP_LINES)
static uint16_t *draw_px, *out_px;                          /* LVGL's drawing memory, 17 KB; what is on its way to the glass, 7.7 KB */
static SemaphoreHandle_t gone;
static lv_display_t *the_disp;
static int angle_deg;

static void tx(uint8_t cmd, const void *d, size_t n) { esp_lcd_panel_io_tx_param(io, cmd, d, n); }
static bool sent(esp_lcd_panel_io_handle_t h, esp_lcd_panel_io_event_data_t *e, void *ctx) { BaseType_t woke = pdFALSE; xSemaphoreGiveFromISR(gone, &woke); return woke == pdTRUE; }
static void wait_gone(void) { if (xSemaphoreTake(gone, pdMS_TO_TICKS(2000)) != pdTRUE) crash_stop("screen"); }
static void send(int x1, int y1, int x2, int y2) {          /* out_px, to this part of the glass; wait_gone() before anything else is written there */
    const uint8_t c[4] = { x1 >> 8, x1 & 0xff, x2 >> 8, x2 & 0xff }, r[4] = { y1 >> 8, y1 & 0xff, y2 >> 8, y2 & 0xff };
    tx(0x2A, c, 4); tx(0x2B, r, 4); esp_lcd_panel_io_tx_color(io, 0x2C, out_px, (size_t)(x2 - x1 + 1) * (y2 - y1 + 1) * 2);
}

/* Three dots become two: the first is three parts the first and one part the middle one, the second likewise from the other end; down as across.
   A dot's three colours lie apart in 32 bits, so that all are worked out at once. What falls between two of the glass's few shades is shared out
   over the dots in a small pattern, as the page's own sheen is, so that a shade shows no bands. */
#define APART(v) (((v) | (uint32_t)(v) << 16) & 0x07E0F81Fu)
static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
static inline uint16_t swapped(uint32_t v) { v = v >> 4 & 0x07E0F81Fu; v |= v >> 16; return (uint16_t)((v & 0xFF) << 8 | (v >> 8 & 0xFF)); }
/* Three rows of the page become two of the glass, n dots wide; step: from one dot to the next there, line: from one row to the next. Most of a page is one colour, or its
   fade, which is the same every four dots: twelve dots that are like the twelve before them become the same eight again. */
#define TWELVE 12
static bool IRAM_ATTR again(const uint32_t *a, const uint32_t *b, const uint32_t *c) { for (int i = 0; i < TWELVE / 2; i++) if (a[i] != a[i - TWELVE / 2] || b[i] != b[i - TWELVE / 2] || c[i] != c[i - TWELVE / 2]) return false; return true; }
static void IRAM_ATTR three_to_two(const uint16_t *a, int stride, uint16_t *o, int step, int line, int n, int x0, int y0) {
    const uint16_t *b = a + stride, *c = b + stride; uint32_t add[2][4]; for (int x = 0; x < 4; x++) { add[0][x] = bayer[y0 & 3][(x + x0) & 3] * 0x00200801u; add[1][x] = bayer[(y0 + 1) & 3][(x + x0) & 3] * 0x00200801u; }
    for (int x = 0; x < n; ) {
        if (x >= 8 && !(x & 7) && x + 8 <= n && again((const uint32_t *)a, (const uint32_t *)b, (const uint32_t *)c)) {
            const uint16_t *w = o - 8 * step; for (int i = 0; i < 8; i++, o += step, w += step) { const uint16_t u = w[0], v = w[line]; o[0] = u; o[line] = v; }
            x += 8; a += TWELVE; b += TWELVE; c += TWELVE; continue;
        }
        for (int e = LV_MIN(n, x + 8); x < e; x += 2, a += 3, b += 3, c += 3) {
            const uint32_t a1 = APART(a[1]), b1 = APART(b[1]), c1 = APART(c[1]), a0 = 3 * APART(a[0]) + a1, a2 = 3 * APART(a[2]) + a1, b0 = 3 * APART(b[0]) + b1, b2 = 3 * APART(b[2]) + b1, c0 = 3 * APART(c[0]) + c1, c2 = 3 * APART(c[2]) + c1;
            const int k = x & 2; o[0] = swapped(3 * a0 + b0 + add[0][k]); o[line] = swapped(3 * c0 + b0 + add[1][k]); o += step; o[0] = swapped(3 * a2 + b2 + add[0][k + 1]); o[line] = swapped(3 * c2 + b2 + add[1][k + 1]); o += step;
        }
    }
}
/* how many dots of a pair of the glass's rows lie outside its round edge on either side */
static uint8_t corners[GLASS / TO]; static inline int corner(int y) { return corners[y / TO]; }
static void corners_make(void) { for (int y = 0; y < GLASS; y += TO) { const float R = GLASS / 2 + 1, d = y + 1 < GLASS / 2 ? GLASS / 2 - y - TO : y - GLASS / 2; corners[y / TO] = (uint8_t)LV_MAX(0, (int)(GLASS / 2 - sqrtf(R * R - LV_MAX(0, d) * LV_MAX(0, d)))); } }
/* px: the part x1, y1 to x2, y2 of the page, on edges that FROM divides */
static void IRAM_ATTR strip_out(int x1, int y1, int x2, int y2, const uint16_t *px, int stride) {
    const int w = x2 - x1 + 1, h = y2 - y1 + 1, n = w / FROM * TO, m = h / FROM * TO, X = x1 / FROM * TO, last = GLASS - 1; int Y = y1 / FROM * TO;
    int gx = X, gy = Y, gw = n, gh = m, step = 1, line = n; uint16_t *o = out_px;   /* where it lands, and how one goes along it there */
    if (angle_deg == 90) { gx = last - (Y + m - 1); gy = X; gw = m; gh = n; step = m; line = -1; o += m - 1; }
    else if (angle_deg == 180) { gx = last - (X + n - 1); gy = last - (Y + m - 1); step = -1; line = -n; o += n * m - 1; }
    else if (angle_deg == 270) { gx = Y; gy = last - (X + n - 1); gw = m; gh = n; step = -m; line = 1; o += (n - 1) * m; }
    wait_gone();
    for (int y = 0; y < h; y += FROM, px += FROM * stride, Y += TO, o += 2 * line) {
        const int from = LV_MAX(0, (corner(Y) - X) & ~1), many = LV_MIN(n, GLASS - corner(Y) - X) - from; if (many <= 0) continue;   /* the glass is round: nothing is worked out for its corners */
        three_to_two(px + from / TO * FROM, stride, o + from * step, step, line, (many + 1) & ~1, X + from, Y);
    }
    send(gx, gy, gx + gw - 1, gy + gh - 1);
}

static void put_together(lv_display_t *d);
static void frame_starts(lv_event_t *e) { frame_start(); lv_obj_update_layout(lv_screen_active()); lv_obj_update_layout(lv_layer_top()); put_together(lv_event_get_target(e)); }
static void lit_now(void) { if (light_is_up()) return; wait_gone(); xSemaphoreGive(gone); light_up(); }
static void flush(lv_display_t *disp, const lv_area_t *a, uint8_t *px) {
    strip_out(a->x1, a->y1, a->x2, a->y2, (const uint16_t *)px, a->x2 - a->x1 + 1);
    if (lv_display_flush_is_last(disp)) { frame_end(); lit_now(); }
    lv_display_flush_ready(disp);
}
void display_picture(uint16_t *to) { }                      /* nothing is kept here: who asks for it needs the outside memory */
void display_dome(int strength) { }
/* The glass renews itself row by row, some sixty times a second, from its own top to its foot. So each picture goes out in bands that lie along those rows, in the same
   order: then what is new and what is old meet in one straight line at most. Bands that stand across them leave steps in everything that moves, like the teeth of a saw.
   Turned by a quarter, the glass's rows are the page's columns, and the bands stand upright on the page. */
static bool upright(void) { return angle_deg == 90 || angle_deg == 270; }
static bool backwards(void) { return angle_deg == 180 || angle_deg == 270; }
bool display_bands_upright(void) { return upright(); }

/* What changed comes as many small pieces, one over the other, and each is a way through all that lies on the page. So before a picture they are put together: either
   pieces that lie close, or, where nearly all of the page moves, bands across it; whichever is less work. Nothing twice. */
#define PIECE_COSTS 2600                                    /* a way through the page, in dots drawn */
enum { BANDS = (LCD_H + STRIP_LINES - 1) / STRIP_LINES, CELL = 12, MOST = LV_INV_BUF_SIZE };
static bool as_told; void display_as_told(bool on) { as_told = on; }
static int slice(const lv_area_t *a) { return upright() ? LV_MAX(6, STRIP_PX / lv_area_get_height(a) / 6 * 6) : LV_MAX(FROM, STRIP_PX / lv_area_get_width(a) / FROM * FROM); }   /* how much of it, along the way the bands follow each other, fits into the drawing memory */
static int slices(const lv_area_t *a) { const int l = upright() ? lv_area_get_width(a) : lv_area_get_height(a), s = slice(a); return (l + s - 1) / s; }
static int costs(const lv_area_t *a) { return lv_area_get_width(a) * lv_area_get_height(a) + slices(a) * PIECE_COSTS; }
static int in_bands(const lv_area_t *a, int n, lv_area_t *band) {   /* what changed, as bands: at most two pieces in each, over a gap that is worth it */
    const bool up = upright(); int bands = 0;
    for (int k = 0; k < BANDS; k++) {
        const int top = k * STRIP_LINES, low = LV_MIN(LCD_H, top + STRIP_LINES) - 1; uint32_t on = 0; int y1 = low, y2 = top, pieces = 0;   /* as if the bands lay across the page; upright, across and down change places */
        for (int i = 0; i < n; i++) {
            const int a1 = up ? a[i].x1 : a[i].y1, a2 = up ? a[i].x2 : a[i].y2, b1 = up ? a[i].y1 : a[i].x1, b2 = up ? a[i].y2 : a[i].x2;
            if (a1 <= low && a2 >= top) { y1 = LV_MIN(y1, LV_MAX(top, a1)); y2 = LV_MAX(y2, LV_MIN(low, a2)); for (int c = b1 / CELL; c <= b2 / CELL; c++) on |= 1u << c; }
        }
        while (on) {
            const int from = __builtin_ctz(on); int to = 31 - __builtin_clz(on), gap = 0, at = 0; for (int c = from, run = 0; c <= to; c++) if (on >> c & 1) { if (run > gap) { gap = run; at = c; } run = 0; } else run++;
            const bool two = gap * CELL * (y2 - y1 + 1) > PIECE_COSTS && !pieces++; if (two) to = at - gap - 1;
            const int out = LV_MIN(corner(y1 * TO / FROM), corner(y2 * TO / FROM)) * FROM / TO / CELL * CELL, x1 = LV_MAX(from * CELL, out), x2 = LV_MIN(to * CELL + CELL, LCD_W - out) - 1;   /* no wider than the glass is there */
            if (x1 <= x2) band[bands++] = up ? (lv_area_t){ y1, x1, y2, x2 } : (lv_area_t){ x1, y1, x2, y2 };
            on = two ? on >> at << at : 0;
        }
    }
    return bands;
}
static void put_together(lv_display_t *d) {
    lv_area_t *const a = d->inv_areas, band[2 * BANDS]; int n = (int)d->inv_p, sum = 0, other = 0; const bool up = upright(); if (!n) return;
    if (!as_told && n > 1) {
        const int bands = in_bands(a, n, band); for (int i = 0; i < bands; i++) other += costs(&band[i]);
        for (bool again = true; again; ) {                  /* those that are less work as one */
            again = false;
            for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) { lv_area_t u; lv_area_join(&u, &a[i], &a[j]); if (costs(&u) <= costs(&a[i]) + costs(&a[j])) { a[i] = u; a[j--] = a[--n]; again = true; } }
        }
        for (int i = 0; i < n; i++) sum += costs(&a[i]);
        if (other < sum) { memcpy(a, band, sizeof *a * (size_t)bands); n = bands; }
    }
    if (up) for (int i = 0; i < n && n < MOST; i++) if (slices(&a[i]) > 1) { a[n] = a[i]; a[n].x1 = a[i].x1 + slice(&a[i]); a[i].x2 = a[n].x1 - 1; n++; }   /* LVGL cuts what is too much for its memory across the page: here it is cut the other way first */
    #define KEY(q) (backwards() ? -(up ? (q).x2 : (q).y2) : (up ? (q).x1 : (q).y1))
    for (int i = 1; i < n; i++) for (int j = i; j && KEY(a[j]) < KEY(a[j - 1]); j--) { const lv_area_t t = a[j]; a[j] = a[j - 1]; a[j - 1] = t; }
    d->inv_p = (uint32_t)n;
}
void display_paint(display_painter f) { display_paint_rows(f, 0, LCD_H - 1); }
void display_paint_rows(display_painter f, int y1, int y2) {   /* a picture past LVGL, in the same strips */
    frame_start();
    for (int i = 0; i < BANDS; i++) {
        const int a = (backwards() ? BANDS - 1 - i : i) * STRIP_LINES, b = LV_MIN(LCD_H, a + STRIP_LINES) - 1; if (!upright() && (b < y1 || a > y2)) continue;
        if (upright()) { f(draw_px, b - a + 1, a, 0, b, LCD_H - 1); strip_out(a, 0, b, LCD_H - 1, draw_px, b - a + 1); } else { f(draw_px, LCD_W, 0, a, LCD_W - 1, b); strip_out(0, a, LCD_W - 1, b, draw_px, LCD_W); }
    }
    frame_end(); lit_now();
}
static void round_area(lv_event_t *e) {
    lv_area_t *a = lv_event_get_param(e); a->x1 -= a->x1 % (2 * FROM); a->y1 -= a->y1 % FROM; a->x2 += 2 * FROM - 1 - a->x2 % (2 * FROM);   /* an even width: its rows are read two dots at once */
    a->y2 += FROM - 1 - a->y2 % FROM;
}

void display_set_angle(int deg) {                           /* quarter turns only: another angle needs the whole picture */
    deg = ((deg % 360) + 360) % 360; angle_deg = (deg + 45) / 90 % 4 * 90; lv_obj_invalidate(lv_screen_active());
}
int display_angle(void) { return angle_deg; }

void display_panel_init(int version) {
    tx(0x01, NULL, 0); vTaskDelay(pdMS_TO_TICKS(130)); tx(0x11, NULL, 0); vTaskDelay(pdMS_TO_TICKS(120));   /* no wire of its own to reset it by */
    tx(0x3A, (const uint8_t[]){ 0x55 }, 1);
    for (size_t i = 0; i < sizeof INIT / sizeof INIT[0]; i++) { tx(INIT[i].cmd, INIT[i].data, INIT[i].len); if (INIT[i].wait_ms) vTaskDelay(pdMS_TO_TICKS(INIT[i].wait_ms)); }
    tx(0x36, (const uint8_t[]){ 0x48 }, 1); tx(0x21, NULL, 0);   /* mirrored across, blue first; colours turned round */
    for (int i = 0; i < STRIP_PX * TO * TO / (FROM * FROM); i++) out_px[i] = (uint16_t)(0x1948 << 8 | 0x1948 >> 8);   /* the page's own blue all over */
    for (int y = 0; y < GLASS; y += STRIP_LINES * TO / FROM) { wait_gone(); send(0, y, GLASS - 1, LV_MIN(GLASS, y + STRIP_LINES * TO / FROM) - 1); }
    wait_gone(); xSemaphoreGive(gone); tx(0x29, NULL, 0); vTaskDelay(pdMS_TO_TICKS(20));
}

lv_display_t *display_start(int version) {
    corners_make(); light_start(board->light); gone = xSemaphoreCreateBinary(); xSemaphoreGive(gone);
    draw_px = heap_caps_aligned_alloc(4, STRIP_PX * 2, MALLOC_CAP_8BIT); out_px = heap_caps_malloc(STRIP_PX * 2 * TO * TO / (FROM * FROM), MALLOC_CAP_DMA); assert(draw_px && out_px);
    const spi_bus_config_t bus = { .sclk_io_num = LCD_PIN_SCLK, .mosi_io_num = LCD_PIN_D0, .miso_io_num = -1, .quadwp_io_num = -1, .quadhd_io_num = -1, .max_transfer_sz = STRIP_PX * 2 };
    ESP_ERROR_CHECK(spi_bus_initialize(LCD_SPI_HOST, &bus, SPI_DMA_CH_AUTO));
    const esp_lcd_panel_io_spi_config_t ioc = { .cs_gpio_num = LCD_PIN_CS, .dc_gpio_num = LCD_PIN_DC, .spi_mode = 0, .pclk_hz = LCD_PCLK_HZ, .trans_queue_depth = 2, .lcd_cmd_bits = 8, .lcd_param_bits = 8, .on_color_trans_done = sent };
    ESP_ERROR_CHECK(esp_lcd_new_panel_io_spi((esp_lcd_spi_bus_handle_t)LCD_SPI_HOST, &ioc, &io));
    display_panel_init(version);
    lv_display_t *disp = the_disp = lv_display_create(LCD_W, LCD_H);
    lv_display_set_buffers(disp, draw_px, NULL, STRIP_PX * 2, LV_DISPLAY_RENDER_MODE_PARTIAL); lv_display_set_flush_cb(disp, flush);
    lv_display_add_event_cb(disp, round_area, LV_EVENT_INVALIDATE_AREA, NULL); lv_display_add_event_cb(disp, frame_starts, LV_EVENT_REFR_START, NULL);
    ESP_LOGI(TAG, "screen on (%s)", board->name); return disp;
}
