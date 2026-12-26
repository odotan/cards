#pragma GCC diagnostic ignored "-Wmisleading-indentation"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-variable"
/* The board's wires, for a run in the emulator: a panel that takes 20 bytes a microsecond, a finger that follows a script, a microphone with quiet noise in real time, no SD card. */
#include <string.h>
#include <stdio.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "esp_timer.h"
#include "esp_heap_caps.h"
#include "esp_lcd_panel_io.h"
#include "driver/spi_master.h"
#include "driver/i2c_master.h"
#include "driver/i2s_std.h"
#include "driver/i2s_pdm.h"
#include "driver/ledc.h"
#include "driver/gpio.h"
#include "esp_vfs_fat.h"
#include "esp_random.h"
#include "lvgl.h"
#include "display.h"
#include "boardver.h"
#include "seedstore.h"
static esp_lcd_panel_io_color_trans_done_cb_t done_cb; static SemaphoreHandle_t wire; static int64_t wire_end; static volatile int out_n; static esp_timer_handle_t tm[8]; static int tk;
static uint8_t win[2][4]; static int cur_y; uint32_t q_bytes, q_sends;
uint16_t *q_gram; 
static void wire_done(void *a) { done_cb(NULL, NULL, NULL); out_n--; xSemaphoreGive(wire); }
esp_err_t __wrap_spi_bus_initialize(spi_host_device_t h, const spi_bus_config_t *c, spi_dma_chan_t d) { return ESP_OK; }
esp_err_t __wrap_esp_lcd_new_panel_io_spi(esp_lcd_spi_bus_handle_t b, const esp_lcd_panel_io_spi_config_t *c, esp_lcd_panel_io_handle_t *o) { done_cb = c->on_color_trans_done; wire = xSemaphoreCreateBinary(); for (int i = 0; i < 8; i++) { esp_timer_create_args_t a = { .callback = wire_done, .name = "wire" }; esp_timer_create(&a, &tm[i]); } q_gram = heap_caps_calloc(360 * 360, 2, MALLOC_CAP_SPIRAM); *o = (void *)1; return ESP_OK; }
static void idle_wire(void) { while (out_n) xSemaphoreTake(wire, pdMS_TO_TICKS(2)); }
esp_err_t __wrap_esp_lcd_panel_io_tx_param(esp_lcd_panel_io_handle_t io, int cmd, const void *p, size_t n) { idle_wire(); int c = cmd >> 8 & 255; if (n == 4 && (c == 0x2A || c == 0x2B)) memcpy(win[c - 0x2A], p, 4); int64_t t = esp_timer_get_time() + 12; while (esp_timer_get_time() < t) ; return ESP_OK; }
esp_err_t __wrap_esp_lcd_panel_io_tx_color(esp_lcd_panel_io_handle_t io, int cmd, const void *p, size_t n) {
    int x1 = win[0][0] << 8 | win[0][1], x2 = win[0][2] << 8 | win[0][3], y1 = win[1][0] << 8 | win[1][1], y2 = win[1][2] << 8 | win[1][3]; const uint16_t *s = p; (void)s; (void)x1; (void)x2; (void)y1; (void)y2;
    int64_t now = esp_timer_get_time(); if (wire_end < now) wire_end = now; wire_end += n / 20; q_bytes += n; q_sends++; out_n++; esp_timer_start_once(tm[tk++ & 7], wire_end - now); return ESP_OK; }
/* the finger */
volatile int q_down, q_x, q_y;                              /* as LVGL sees it */
esp_err_t __wrap_i2c_new_master_bus(const i2c_master_bus_config_t *c, i2c_master_bus_handle_t *o) { *o = (void *)1; return ESP_OK; }
esp_err_t __wrap_i2c_master_bus_add_device(i2c_master_bus_handle_t b, const i2c_device_config_t *c, i2c_master_dev_handle_t *o) { *o = (void *)1; return ESP_OK; }
esp_err_t __wrap_i2c_master_probe(i2c_master_bus_handle_t b, uint16_t a, int t) { return ESP_FAIL; }
esp_err_t __wrap_i2c_master_transmit_receive(i2c_master_dev_handle_t d, const uint8_t *w, size_t wn, uint8_t *r, size_t rn, int t) {
    if (!q_down) return ESP_FAIL;
    float a = display_angle() * 3.14159265f / 180, c = cosf(a), s = sinf(a), dx = q_x - 180, dy = q_y - 180; int x = lrintf(180 + dx * c - dy * s), y = lrintf(180 + dx * s + dy * c); if (x < 0) x = 0; if (y < 0) y = 0; if (x > 359) x = 359; if (y > 359) y = 359;
    r[0] = 1; r[1] = x >> 8; r[2] = x; r[3] = y >> 8; r[4] = y; return ESP_OK; }
/* the microphone */
static int mic_on; static int64_t mic_t; static bool mic_pdm;
esp_err_t __wrap_i2s_new_channel(const i2s_chan_config_t *c, i2s_chan_handle_t *tx, i2s_chan_handle_t *rx) { if (tx) *tx = (void *)2; if (rx) *rx = (void *)3; return ESP_OK; }
esp_err_t __wrap_i2s_channel_init_pdm_rx_mode(i2s_chan_handle_t h, const i2s_pdm_rx_config_t *c) { mic_pdm = true; return ESP_OK; }
esp_err_t __wrap_i2s_channel_init_std_mode(i2s_chan_handle_t h, const i2s_std_config_t *c) { mic_pdm = false; return ESP_OK; }
esp_err_t __wrap_i2s_channel_enable(i2s_chan_handle_t h) { mic_on = 1; mic_t = esp_timer_get_time(); return ESP_OK; }
esp_err_t __wrap_i2s_channel_disable(i2s_chan_handle_t h) { mic_on = 0; return ESP_OK; }
esp_err_t __wrap_i2s_del_channel(i2s_chan_handle_t h) { return ESP_OK; }
esp_err_t __wrap_i2s_channel_write(i2s_chan_handle_t h, const void *s, size_t n, size_t *w, uint32_t t) { *w = n; vTaskDelay(pdMS_TO_TICKS(n / 96)); return ESP_OK; }
esp_err_t __wrap_i2s_channel_read(i2s_chan_handle_t h, void *d, size_t n, size_t *g, uint32_t t) {
    if (!h) return ESP_ERR_INVALID_ARG; if (!mic_on) return ESP_ERR_INVALID_STATE;
    int k = mic_pdm ? n / 2 : n / 4; mic_t += k * 1000000LL / 24000; int64_t now = esp_timer_get_time(); if (now - mic_t > 100000) mic_t = now - 100000;   /* what the driver keeps */
    if (mic_t > now) vTaskDelay(pdMS_TO_TICKS((mic_t - now) / 1000) + 1);
    for (int i = 0; i < k; i++) { static uint32_t rn = 1; rn = rn * 1664525u + 1013904223u; int v = (int)((rn >> 16) % 201) - 100; if (mic_pdm) ((int16_t *)d)[i] = v; else ((int32_t *)d)[i] = v << 14; } *g = n; return ESP_OK; }
esp_err_t __wrap_ledc_timer_config(const ledc_timer_config_t *c) { return ESP_OK; }
esp_err_t __wrap_ledc_channel_config(const ledc_channel_config_t *c) { return ESP_OK; }
esp_err_t __wrap_ledc_fade_func_install(int f) { return ESP_OK; }
static void lit(const char *w, uint32_t d) { printf("LIGHT %lld ms %s %lu\n", esp_timer_get_time() / 1000, w, (unsigned long)d); }
esp_err_t __wrap_ledc_set_duty(ledc_mode_t m, ledc_channel_t c, uint32_t d) { lit("set", d); return ESP_OK; }
esp_err_t __wrap_ledc_update_duty(ledc_mode_t m, ledc_channel_t c) { return ESP_OK; }
esp_err_t __wrap_ledc_set_fade_with_time(ledc_mode_t m, ledc_channel_t c, uint32_t d, int t) { lit("fade", d); return ESP_OK; }
esp_err_t __wrap_ledc_fade_start(ledc_mode_t m, ledc_channel_t c, ledc_fade_mode_t f) { return ESP_OK; }
esp_err_t __wrap_esp_vfs_fat_sdmmc_mount(const char *b, const sdmmc_host_t *h, const void *s, const esp_vfs_fat_mount_config_t *m, sdmmc_card_t **o) { return ESP_FAIL; }
void __real_settings_load(void);
/* ---------- the walk ---------- */
#ifndef STEPS
#define STEPS "w8000", "MONKEY"
#endif
static const char *const steps[] = { STEPS };
static volatile int phase; static char now_[40] = "start"; static uint32_t n_fr, worst, sum, over33, hist[8]; static int64_t last_f, seg_t;
/* where the time goes: which code each core is in, looked at on every tick (1000 a second) */
#include "esp_freertos_hooks.h"
#include "xtensa_context.h"
typedef struct { uint32_t pc[2048]; uint16_t n[2048]; uint32_t all; } prof_t; static prof_t *prof[2];
static void IRAM_ATTR look(void) { const int c = xPortGetCoreID(); prof_t *p = prof[c]; if (!p) return; const XtExcFrame *f = *(XtExcFrame **)xTaskGetCurrentTaskHandleForCore(c); const uint32_t pc = ((uint32_t)f->pc & 0x3fffffff) | 0x40000000, k = pc >> 4; p->all++; for (uint32_t h = (k * 2654435761u) >> 21, i = 0; i < 24; i++, h = (h + 1) & 2047) { if (!p->pc[h]) p->pc[h] = k; if (p->pc[h] == k) { p->n[h]++; return; } } }
static void look_print(void) { for (int c = 0; c < 2; c++) { prof_t *p = prof[c]; if (!p) continue; prof[c] = NULL; printf("PROF %d %lu", c, (unsigned long)p->all); for (int t = 0; t < 70; t++) { int b = 0; for (int i = 1; i < 2048; i++) if (p->n[i] > p->n[b]) b = i; if (!p->n[b]) break; printf(" %lx:%u", (unsigned long)p->pc[b] << 4, p->n[b]); p->n[b] = 0; } printf("\n"); memset(p, 0, sizeof *p); prof[c] = p; } }
static void seg(const char *next) {
    printf("SEG %-18s frames %3lu  mean %5.1f ms  worst %5.1f ms  over 33 ms %lu  KB %lu sends %lu | internal free %u largest %u least %u  spiram %u\n", now_, (unsigned long)n_fr, n_fr ? sum / 1000.0 / n_fr : 0, worst / 1000.0, (unsigned long)over33, (unsigned long)(q_bytes / 1024), (unsigned long)q_sends, (unsigned)heap_caps_get_free_size(MALLOC_CAP_INTERNAL), (unsigned)heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL), (unsigned)heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL), (unsigned)heap_caps_get_free_size(MALLOC_CAP_SPIRAM));
    printf("HIST <15:%lu <18:%lu <21:%lu <25:%lu <34:%lu <50:%lu <100:%lu more:%lu\n", (unsigned long)hist[0], (unsigned long)hist[1], (unsigned long)hist[2], (unsigned long)hist[3], (unsigned long)hist[4], (unsigned long)hist[5], (unsigned long)hist[6], (unsigned long)hist[7]); memset(hist, 0, sizeof hist); look_print(); snprintf(now_, sizeof now_, "%s", next); n_fr = worst = sum = over33 = 0; q_bytes = q_sends = 0; seg_t = esp_timer_get_time(); last_f = 0; }
static TaskHandle_t main_t;
static lv_obj_t *find(lv_obj_t *o, const char *t) {
    for (int i = (int)lv_obj_get_child_count(o) - 1; i >= 0; i--) { lv_obj_t *c = lv_obj_get_child(o, i); if (lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN)) continue;
        if (lv_obj_check_type(c, &lv_label_class)) { char b[80]; snprintf(b, sizeof b, "%s", lv_label_get_text(c)); for (char *p = b; *p; p++) if (*p == '\n') *p = ' '; if (!strcmp(b, t)) return c; }
        lv_obj_t *f = find(c, t); if (f) return f; }
    return NULL; }
static void list(lv_obj_t *o) { for (int i = 0; i < (int)lv_obj_get_child_count(o); i++) { lv_obj_t *c = lv_obj_get_child(o, i); if (lv_obj_check_type(c, &lv_label_class)) { lv_area_t a; lv_obj_get_coords(c, &a); printf(" [%s]%s %d,%d", lv_label_get_text(c), lv_obj_has_flag(c, LV_OBJ_FLAG_HIDDEN) ? "h" : "", (int)(a.x1 + a.x2) / 2, (int)(a.y1 + a.y2) / 2); } list(c); } }
static int mdx, mdy;
static void walk(lv_timer_t *tt) {
    static int at, held; static int64_t until; int64_t t = esp_timer_get_time();
    if (held) { q_x += mdx; q_y += mdy; if (q_x < 0) q_x = 0; if (q_y < 0) q_y = 0; if (q_x > 359) q_x = 359; if (q_y > 359) q_y = 359; if (t > until) { q_down = 0; held = 0; until = t + 30000 + (at < 3 ? esp_random() % 700000 : 0); } return; }
    if (t < until) return;
    if (at >= (int)(sizeof steps / sizeof steps[0])) { static bool said; if (!said) { said = true; seg("end"); printf("WALK DONE main stack left %u\n", (unsigned)uxTaskGetStackHighWaterMark(main_t)); } return; }
    const char *s = steps[at++]; if (s[0] == 'w' && s[1] >= '0' && s[1] <= '9') { until = t + atoi(s + 1) * 1000LL; return; }
    if (!strcmp(s, "MONKEY")) { static int64_t end; static int n; if (!end) { end = t + 240000000; } if (t < end) { at--; if (n++ % 40 == 0) seg("monkey"); q_x = 180 + (int)(esp_random() % 300) - 150; q_y = 180 + (int)(esp_random() % 300) - 150; if (esp_random() % 5 == 0) { q_x = 180; q_y = 335; } q_down = 1; held = 1; until = t + 40000 + esp_random() % 300000; mdx = esp_random() % 3 ? 0 : (int)(esp_random() % 21) - 10; mdy = mdx ? (int)(esp_random() % 21) - 10 : 0; return; } printf("MONKEY fine\n"); return; }
    if (!strcmp(s, "HANG")) { printf("HANG now %lld\n", t / 1000); for (;;) ; }
    if (!strcmp(s, "STOP")) { extern void crash_stop(const char *); crash_stop("screen strip"); }
    seg(s); int x = 180, y = 335; if (strcmp(s, "^")) { lv_obj_t *o = find(lv_screen_active(), s); if (!o) { printf("NO %s, there is:", s); list(lv_screen_active()); printf("\n"); return; } lv_area_t a; lv_obj_get_coords(o, &a); x = (a.x1 + a.x2) / 2; y = (a.y1 + a.y2) / 2; }
    if (x < 6) x = 6; if (x > 354) x = 354; printf("TAP %s at %d %d, %lld ms\n", s, x, y, t / 1000); q_x = x; q_y = y; q_down = 1; held = 1; until = t + 70000; }
static void watch_(void *a) { uint32_t f = display_frames(); int64_t alive = esp_timer_get_time(); for (;;) { vTaskDelay(1); uint32_t g = display_frames(); int64_t t = esp_timer_get_time(); if (g != f) { f = g; if (last_f && t - last_f < 400000) { uint32_t d = t - last_f; n_fr++; sum += d; if (d > worst) worst = d; if (d > 33000) over33++; hist[d < 15000 ? 0 : d < 18000 ? 1 : d < 21000 ? 2 : d < 25000 ? 3 : d < 34000 ? 4 : d < 50000 ? 5 : d < 100000 ? 6 : 7]++; } last_f = t; }
    extern volatile uint32_t q_beat; static uint32_t b; if (q_beat != b) { b = q_beat; alive = t; } else if (t - alive > 1500000) { printf("HUNG main has not come round for %lld ms in %s\n", (t - alive) / 1000, now_); static int n; if (n++ < 3) { char *l = malloc(1500); vTaskList(l); printf("%s\n", l); free(l); } vTaskDelay(1000); } } }
volatile uint32_t q_beat;
uint32_t __real_lv_timer_handler(void); uint32_t __wrap_lv_timer_handler(void) { q_beat++; int64_t t = esp_timer_get_time(); uint32_t r = __real_lv_timer_handler(); int64_t d = esp_timer_get_time() - t; if (d > 45000) printf("SLOW %lld ms in one go, %s\n", d / 1000, now_); return r; }
void __wrap_settings_load(void) {
    __real_settings_load(); setting_save_screen(1); setting_save_mic(1); main_t = xTaskGetCurrentTaskHandle(); for (int c = 0; c < 2; c++) { prof[c] = heap_caps_calloc(1, sizeof(prof_t), MALLOC_CAP_SPIRAM); esp_register_freertos_tick_hook_for_cpu(look, c); }
    printf("SEED %d\n", puck_seed_save("abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about", "")); xTaskCreatePinnedToCore(watch_, "watch", 4096, NULL, 23, NULL, 0); }
void __real_ui_start(void); void __wrap_ui_start(void) {  __real_ui_start(); lv_timer_create(walk, 15, NULL); }
int __real_gpio_get_level(gpio_num_t n); int __wrap_gpio_get_level(gpio_num_t n) { return n == 0 ? 1 : __real_gpio_get_level(n); }

bool __wrap_puck_seed_read(char *w, size_t a, char *p, size_t b) { snprintf(w, a, "abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about"); p[0] = 0; return true; }
