/*
 * display_strips.c - display.h for a board without outside memory: the round GC9A01 over one data wire.
 *
 * There is no room for a whole picture here (240 x 240 is 113 KB), so what LVGL draws goes out strip by strip, as it is done.
 * The page is the same 360 by 360 as on every board (board.h). Each strip is made two thirds as big on its way out: every three dots
 * become two, each a mix of the ones it lies on, so letters and round edges come out as smooth as they went in.
 */
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "esp_lcd_panel_io.h"
#include "esp_heap_caps.h"
#include "esp_attr.h"
#include "esp_log.h"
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
#define STRIP_LINES 24                                      /* of the page; both ways a number that FROM divides */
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
static void IRAM_ATTR across(const uint16_t *p, uint32_t *o, int w) {
    for (; w > 0; w -= 3, p += 3, o += 2) { const uint32_t a = APART(p[0]), m = APART(p[1]), b = APART(p[2]); o[0] = 3 * a + m; o[1] = 3 * b + m; }
}
static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };
static void IRAM_ATTR put_row(const uint32_t *near_, const uint32_t *far_, uint16_t *o, int step, int n, int y) {
    uint32_t add[4]; for (int x = 0; x < 4; x++) add[x] = bayer[y & 3][x] * 0x00200801u;
    for (int x = 0; x < n; x++, near_++, far_++, o += step) { uint32_t v = (3 * *near_ + *far_ + add[x & 3]) >> 4 & 0x07E0F81Fu; v |= v >> 16; *o = (uint16_t)((v & 0xFF) << 8 | (v >> 8 & 0xFF)); }
}
/* px: the part x1, y1 to x2, y2 of the page, on edges that FROM divides */
static void IRAM_ATTR strip_out(int x1, int y1, int x2, int y2, const uint16_t *px, int stride) {
    static uint32_t row[3][GLASS]; const int w = x2 - x1 + 1, h = y2 - y1 + 1, n = w / FROM * TO, m = h / FROM * TO, X = x1 / FROM * TO, last = GLASS - 1; int Y = y1 / FROM * TO;
    int gx = X, gy = Y, gw = n, gh = m, step = 1, line = n; uint16_t *o = out_px;   /* where it lands, and how one goes along it there */
    if (angle_deg == 90) { gx = last - (Y + m - 1); gy = X; gw = m; gh = n; step = m; line = -1; o += m - 1; }
    else if (angle_deg == 180) { gx = last - (X + n - 1); gy = last - (Y + m - 1); step = -1; line = -n; o += n * m - 1; }
    else if (angle_deg == 270) { gx = Y; gy = last - (X + n - 1); gw = m; gh = n; step = -m; line = 1; o += (n - 1) * m; }
    wait_gone();
    for (int y = 0; y < h; y += FROM, px += FROM * stride) {
        for (int k = 0; k < FROM; k++) across(px + k * stride, row[k], w);
        put_row(row[0], row[1], o, step, n, Y); o += line; put_row(row[2], row[1], o, step, n, Y + 1); o += line; Y += TO;
    }
    send(gx, gy, gx + gw - 1, gy + gh - 1);
}

static void frame_starts(lv_event_t *e) { frame_start(); }
static void lit_now(void) { if (light_is_up()) return; wait_gone(); xSemaphoreGive(gone); light_up(); }
static void flush(lv_display_t *disp, const lv_area_t *a, uint8_t *px) {
    strip_out(a->x1, a->y1, a->x2, a->y2, (const uint16_t *)px, a->x2 - a->x1 + 1);
    if (lv_display_flush_is_last(disp)) { frame_end(); lit_now(); }
    lv_display_flush_ready(disp);
}
void display_paint(display_painter f) {                     /* a picture past LVGL, in the same strips */
    frame_start(); for (int y = 0; y < LCD_H; y += STRIP_LINES) { f(draw_px, LCD_W, 0, y, LCD_W - 1, y + STRIP_LINES - 1); strip_out(0, y, LCD_W - 1, y + STRIP_LINES - 1, draw_px, LCD_W); } frame_end(); lit_now();
}
void display_picture(uint16_t *to) { }                      /* nothing is kept here: who asks for it needs the outside memory */
void display_dome(int strength) { }
bool display_dome_keep(int y1, int y2) { return true; }
void display_dome_rows(int y1, int y2, bool last) { }
static void round_area(lv_event_t *e) {
    lv_area_t *a = lv_event_get_param(e); a->x1 -= a->x1 % FROM; a->y1 -= a->y1 % FROM; a->x2 += FROM - 1 - a->x2 % FROM; a->y2 += FROM - 1 - a->y2 % FROM;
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
    for (int y = 0; y < GLASS; y += STRIP_LINES * TO / FROM) { wait_gone(); send(0, y, GLASS - 1, y + STRIP_LINES * TO / FROM - 1); }
    wait_gone(); xSemaphoreGive(gone); tx(0x29, NULL, 0); vTaskDelay(pdMS_TO_TICKS(20));
}

lv_display_t *display_start(int version) {
    light_start(board->light); gone = xSemaphoreCreateBinary(); xSemaphoreGive(gone);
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
