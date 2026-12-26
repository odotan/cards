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
#include "crash.h"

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

/* How a picture gets to the panel, which wants the high byte of each pixel first.
   A picture is always finished first, in one whole frame in the outside memory, and only then sent: in one go, row after row as the
   panel itself shows them, by a task of its own on the second core while the next picture is being drawn. 13 ms for the whole glass.
   - turned by 0, 90, 180 or 270 (90 is what Rotation 0 is on this board): the frame is the panel's own, each piece of a picture is
     turned as it is put there, and the rows of what changed are sent.
   - any other angle: the frame is as LVGL draws it, and each panel pixel looks up the frame pixel that lands on it.
   Until 1.1.424 each strip went out as soon as it was drawn. Turned by 90 a strip is a column of the panel, so the panel, which
   shows its rows one after another, was seen with some of the nine columns new and the rest old: a circle that grew had an edge in
   steps, one tooth every 40 pixels (Ofir 2026-12-26 05:40: "The edges of the circle, when a circle grows, it looks like a saw blade"). */
static uint16_t *spare;                                   /* the picture that is on its way, or was the last to go. The next one is made in frame meanwhile; then they change places */
static uint16_t *frame;                                   /* LCD_W x LCD_H: the panel's rows, bytes its way round; for any other angle as LVGL draws it */
#define STRIP_LINES 40                            /* LVGL's drawing memory, 29 KB of the internal: more left its own objects to the slow outside memory */
#define SEND_PX (LCD_W * 12)                      /* what goes out at a time, from one of two pieces of internal memory of 8.6 KB */
static uint16_t *draw_px;
static uint16_t *strip[2];
static SemaphoreHandle_t strip_free[2];
static volatile int angle_deg;                             /* 0..355, clockwise */
static int32_t rot_c = 1 << 16, rot_s = 0;                 /* cos and sin of the angle, 16.16 */
static bool full_next;                                     /* the angle changed: send the whole frame once (ANY_ANGLE) */

static volatile int done_k;                                /* strips finish in the order they were sent */
static lv_display_t *the_disp;
static volatile enum { STRAIGHT, ANY_ANGLE } way;           /* which of the two above */
static bool flush_done(esp_lcd_panel_io_handle_t h, esp_lcd_panel_io_event_data_t *e, void *ctx) {
    BaseType_t woke = pdFALSE; xSemaphoreGiveFromISR(strip_free[done_k], &woke); done_k ^= 1; return woke == pdTRUE;
}

static int strip_k;
static void send_rect(int x1, int y1, int x2, int y2, const uint16_t *px) {   /* px: this rectangle, packed */
    uint8_t c[4] = { x1 >> 8, x1 & 0xff, x2 >> 8, x2 & 0xff };
    uint8_t r[4] = { y1 >> 8, y1 & 0xff, y2 >> 8, y2 & 0xff };
    tx_param(0x2A, c, 4);
    tx_param(0x2B, r, 4);
    esp_lcd_panel_io_tx_color(io, (0x32u << 24) | (0x2Cu << 8), px, (size_t)(x2 - x1 + 1) * (y2 - y1 + 1) * 2);
}
/* Nothing here waits for ever: a picture takes 13 ms, so after 2 s the screen has stopped, and the puck starts again and says so in About */
#define WAIT_MS 2000
static void take(SemaphoreHandle_t s, const char *what) { if (xSemaphoreTake(s, pdMS_TO_TICKS(WAIT_MS)) != pdTRUE) crash_stop(what); }
static uint16_t *next_strip(void) {
    take(strip_free[strip_k], "screen strip");
    return strip[strip_k];
}
static void send_strip(int x1, int y1, int x2, int y2) {
    send_rect(x1, y1, x2, y2, strip[strip_k]);
    strip_k ^= 1;
}
static void wait_all(void) {
    for (int k = 0; k < 2; k++) take(strip_free[k], "screen strips");
    for (int k = 0; k < 2; k++) xSemaphoreGive(strip_free[k]);
}

/* ---------- the task that sends ---------- */
#define RECTS 40
typedef struct { int16_t x1, y1, x2, y2; } rect_t;         /* on the panel */
static rect_t out[RECTS], next[RECTS]; static int next_n;  /* what is being sent, and what the picture now being drawn has put in the frame */
static const uint16_t *out_from;                           /* the frame it is sent from */
static void (*job)(void);                                  /* something else for the task that sends: the panel's start, or a picture at an angle of its own */
static int out_n;
static TaskHandle_t sender; static SemaphoreHandle_t idle;  /* idle: there to be taken while nothing is being sent */
#define GET(v) __atomic_load_n(&(v), __ATOMIC_ACQUIRE)
#define SET(v, to) __atomic_store_n(&(v), to, __ATOMIC_RELEASE)
/* Only this task may talk to the panel, and the panel's interrupt runs on its core (isr_cpu_id in display_start). In ESP-IDF 5.4.2 a task on
   the other core can ask for the bus in the very microsecond in which the interrupt gives it up, and then both wait for ever
   (bg_exit_core in spi_bus_lock.c; mended in later ones). That was the freeze of 1.1.425, on any screen (Ofir 2026-12-26 07:05). */
static void send_task(void *arg) {
    for (;;) {
        ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
        if (job) { job(); job = NULL; wait_all(); xSemaphoreGive(idle); continue; }
        for (int i = 0; i < out_n; i++) {
            const rect_t r = out[i]; const int w = r.x2 - r.x1 + 1, lines = (SEND_PX / w) & ~1;
            for (int y = r.y1; y <= r.y2; y += lines) {
                const int ye = LV_MIN(y + lines - 1, r.y2); uint16_t *o = next_strip();
                for (int k = y; k <= ye; k++, o += w) memcpy(o, out_from + k * LCD_W + r.x1, 2 * (size_t)w);
                send_strip(r.x1, y, r.x2, ye);
            }
        }
        xSemaphoreGive(idle);
    }
}
static void sent_all(void) { take(idle, "screen"); xSemaphoreGive(idle); wait_all(); }   /* nothing more is on its way */
static void put_next(int x1, int y1, int x2, int y2) {     /* this rectangle of the frame is new; the pieces of one area come one after another, and count as one */
    if (next_n) { rect_t *p = &next[next_n - 1];
        if (p->y1 == y1 && p->y2 == y2 && (x1 == p->x2 + 1 || x2 == p->x1 - 1)) { p->x1 = LV_MIN(p->x1, x1); p->x2 = LV_MAX(p->x2, x2); return; }
        if (p->x1 == x1 && p->x2 == x2 && (y1 == p->y2 + 1 || y2 == p->y1 - 1)) { p->y1 = LV_MIN(p->y1, y1); p->y2 = LV_MAX(p->y2, y2); return; } }
    if (next_n == RECTS) { rect_t a = next[0]; for (int i = 1; i < RECTS; i++) { a.x1 = LV_MIN(a.x1, next[i].x1); a.y1 = LV_MIN(a.y1, next[i].y1); a.x2 = LV_MAX(a.x2, next[i].x2); a.y2 = LV_MAX(a.y2, next[i].y2); } next[0] = a; next_n = 1; }
    next[next_n++] = (rect_t){ x1, y1, x2, y2 };
}
static int px_of(const rect_t *r) { return (r->x2 - r->x1 + 1) * (r->y2 - r->y1 + 1); }
static void one_pass(void) {                                /* down the panel once: pieces of one circle that go out one after another are seen at different moments, as notches in its edge */
    rect_t a = next[0]; int all = 0; for (int i = 0; i < next_n; i++) { const rect_t *q = &next[i]; a.x1 = LV_MIN(a.x1, q->x1); a.y1 = LV_MIN(a.y1, q->y1); a.x2 = LV_MAX(a.x2, q->x2); a.y2 = LV_MAX(a.y2, q->y2); all += px_of(q); }
    if (px_of(&a) <= all + all / 2 + 20000) { next[0] = a; next_n = 1; return; }
    for (int i = 1; i < next_n; i++) for (int k = i; k > 0 && next[k].y1 < next[k - 1].y1; k--) { const rect_t t = next[k]; next[k] = next[k - 1]; next[k - 1] = t; }
}
/* The two frames. A picture made by LVGL is only what changed, so once it is off, the other frame first gets that too, from the second
   core while LVGL is at work on the next one. After a picture of the whole glass nothing is copied: mostly another follows. */
static TaskHandle_t helper; static SemaphoreHandle_t helped; static void (*help_with)(void); static bool copying, behind;   /* behind: frame misses more than that */
static rect_t same[RECTS]; static int same_n;
static void help(void (*f)(void)) { help_with = f; xTaskNotifyGive(helper); }
static void IRAM_ATTR copy_same(void) { for (int i = 0; i < same_n; i++) for (int y = same[i].y1; y <= same[i].y2; y++) memcpy(frame + y * LCD_W + same[i].x1, spare + y * LCD_W + same[i].x1, 2 * (size_t)(same[i].x2 - same[i].x1 + 1)); }
static void copied(void) { if (copying) { take(helped, "second core"); copying = false; } }
static void frame_ready(void) { copied(); if (behind) { memcpy(frame, spare, 2 * LCD_W * LCD_H); behind = false; } }   /* before a piece goes into it */
static void post(bool whole) {                              /* the picture is finished: off it goes */
    if (!next_n) return;
    one_pass(); take(idle, "screen");                      /* the one before has gone */
    out_from = frame; memcpy(out, next, sizeof out); out_n = next_n; next_n = 0; frame = spare; spare = (uint16_t *)out_from;
    if (whole) behind = true; else { memcpy(same, out, sizeof same); same_n = out_n; }
    xTaskNotifyGive(sender); if (!whole) { copying = true; help(copy_same); }
}
/* One piece of a picture into the frame, turned, with the bytes put the panel's way round. px: that piece, packed. The panel rectangle it lands on: r */
static void IRAM_ATTR turn_piece(uint16_t *to, int x1, int y1, int x2, int y2, const uint16_t *px, const rect_t *r) {
    const int w = x2 - x1 + 1, h = y2 - y1 + 1, a = angle_deg;
    const int step = a == 90 ? -w : a == 270 ? w : a == 180 ? -1 : 1, rows = r->y2 - r->y1 + 1, n = r->x2 - r->x1 + 1;
    for (int row = 0; row < rows; row++) {                 /* each panel row is a row of the piece, or a column of it: up it for 90, down it for 270 */
        const uint16_t *p = a == 90 ? px + (h - 1) * w + row : a == 270 ? px + (w - 1 - row) : a == 180 ? px + (h - row) * w - 1 : px + row * w; uint16_t *o = to + (r->y1 + row) * LCD_W + r->x1;
        for (int i = 0; i < n; i++, p += step) { const uint16_t v = *p; *o++ = (uint16_t)(v << 8 | v >> 8); }
    }
}
static void lands(int x1, int y1, int x2, int y2, rect_t *r) {
    const int W = LCD_W - 1, H = LCD_H - 1, a = angle_deg;
    if (a == 90) *r = (rect_t){ H - y2, x1, H - y1, x2 }; else if (a == 180) *r = (rect_t){ W - x2, H - y2, W - x1, H - y1 }; else if (a == 270) *r = (rect_t){ y1, W - x2, y2, W - x1 }; else *r = (rect_t){ x1, y1, x2, y2 };
}
static void put_piece(int x1, int y1, int x2, int y2, const uint16_t *px, rect_t *r) {
    lands(x1, y1, x2, y2, r);
    frame_ready(); turn_piece(frame, x1, y1, x2, y2, px, r);
}

/* ---------- a picture of the whole glass, drawn by both cores ----------
   For the way from one screen to the next (film.c): each core takes the next band, some whole rows of the picture, draws it in its half
   of LVGL's memory, and puts it in the frame. */
#define BAND (STRIP_LINES / 2)
#define BANDS (LCD_H / BAND)
static display_painter painter; static int band_next = BANDS;
static void bands(uint16_t *px) {
    for (int k; (k = __atomic_fetch_add(&band_next, 1, __ATOMIC_ACQ_REL)) < BANDS;) {
        const int y1 = k * BAND, y2 = y1 + BAND - 1;
        if (way == ANY_ANGLE) { painter(frame + y1 * LCD_W, LCD_W, 0, y1, LCD_W - 1, y2); continue; }
        rect_t r; lands(0, y1, LCD_W - 1, y2, &r); painter(px, LCD_W, 0, y1, LCD_W - 1, y2); turn_piece(frame, 0, y1, LCD_W - 1, y2, px, &r);
    }
}
static void other_bands(void) { bands(draw_px + LCD_W * BAND); }
static void help_task(void *arg) { for (;;) { ulTaskNotifyTake(pdTRUE, portMAX_DELAY); help_with(); xSemaphoreGive(helped); } }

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
    const int w = x2 - x1 + 1, lines = SEND_PX / LCD_W;
    for (int y = y1; y <= y2; y += lines) {
        int ye = LV_MIN(y + lines - 1, y2);
        uint16_t *to = next_strip();
        for (int ty = y; ty <= ye; ty += TILE) for (int tx = x1; tx <= x2; tx += TILE) {
            int te = LV_MIN(ty + TILE - 1, ye), xe = LV_MIN(tx + TILE - 1, x2);
            for (int yy = ty; yy <= te; yy++) {
                /* panel point (x, yy) shows frame point R(-angle) * (x - cx, yy - cy) + centre */
                int32_t dy = yy - cy, dx = tx - cx;
                int32_t fx = (dx * rot_c + dy * rot_s) + (cx << 16) + (1 << 15);
                int32_t fy = (-dx * rot_s + dy * rot_c) + (cy << 16) + (1 << 15);
                uint16_t *o = to + (yy - y) * w + (tx - x1);
                for (int x = tx; x <= xe; x++) {
                    const uint16_t v = frame[in_box(fy >> 16, 0, LCD_H - 1) * LCD_W + in_box(fx >> 16, 0, LCD_W - 1)];   /* past the frame's edge: repeat the edge */
                    *o++ = (uint16_t)(v << 8 | v >> 8);
                    fx += rot_c; fy -= rot_s;
                }
            }
        }
        send_strip(x1, y, x2, ye);
    }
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
static const lv_area_t all = { 0, 0, LCD_W - 1, LCD_H - 1 };
static void do_job(void (*f)(void)) { take(idle, "screen"); job = f; xTaskNotifyGive(sender); sent_all(); }
static lv_area_t turned; static void send_that(void) { send_turned(&turned); }
static void post_turned(const lv_area_t *a) { turned = *a; do_job(send_that); }
static bool lit; static void light_up(void);
static void flush(lv_display_t *disp, const lv_area_t *a, uint8_t *px) {
    const bool last = lv_display_flush_is_last(disp);
    if (way == STRAIGHT) { rect_t r; put_piece(a->x1, a->y1, a->x2, a->y2, (const uint16_t *)px, &r); put_next(r.x1, r.y1, r.x2, r.y2); }
    else if (!have_dirty) { dirty = *a; have_dirty = true; }
    else { dirty.x1 = LV_MIN(dirty.x1, a->x1); dirty.y1 = LV_MIN(dirty.y1, a->y1); dirty.x2 = LV_MAX(dirty.x2, a->x2); dirty.y2 = LV_MAX(dirty.y2, a->y2); }
    if (last) {
        if (way == STRAIGHT) post(false); else { post_turned(full_next ? &all : &dirty); full_next = have_dirty = false; }
        frames++; frame_end(); if (!lit) light_up();
    }
    lv_display_flush_ready(disp);
}
void display_paint(display_painter f) {
    frame_start(NULL); copied(); behind = false; painter = f; SET(band_next, 0); help(other_bands); bands(draw_px); take(helped, "second core");
    if (way == STRAIGHT) { next_n = 0; put_next(0, 0, LCD_W - 1, LCD_H - 1); post(true); } else { post_turned(&all); have_dirty = false; }
    frames++; frame_end();
}

void IRAM_ATTR display_picture(uint16_t *to) {              /* turned back from the panel's rows */
    if (way == ANY_ANGLE) { memcpy(to, frame, 2 * LCD_W * LCD_H); return; }
    const uint16_t *const p = spare; const int a = angle_deg, W = LCD_W - 1;
    for (int ty = 0; ty < LCD_H; ty += 24) for (int tx = 0; tx < LCD_W; tx += 24) for (int y = ty; y < ty + 24; y++) for (int x = tx; x < tx + 24; x++) {
        const uint16_t v = p[a == 90 ? x * LCD_W + W - y : a == 270 ? (W - x) * LCD_W + y : a == 180 ? (W - y) * LCD_W + W - x : y * LCD_W + x]; to[y * LCD_W + x] = (uint16_t)(v << 8 | v >> 8); }
}

/* LVGL's drawing memory for the way frames go out now. */
static void set_way(int deg) {
    const int want = deg % 90 == 0 ? STRAIGHT : ANY_ANGLE;
    if (!the_disp) return;
    sent_all(); frame_ready(); next_n = 0; have_dirty = false; if (want == (int)way) return;
    way = want;
    if (want == ANY_ANGLE) lv_display_set_buffers(the_disp, frame, NULL, LCD_W * LCD_H * 2, LV_DISPLAY_RENDER_MODE_DIRECT);
    else lv_display_set_buffers(the_disp, draw_px, NULL, LCD_W * STRIP_LINES * 2, LV_DISPLAY_RENDER_MODE_PARTIAL);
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
static int dome;                                           /* the dome on now, 0 to 3 */
/* A map of the curve takes 125 ms: made once, and again only for another strength. A code on an address page ends 12 px before the edge begins, so it needs none of its own. */
void display_dome(int k) {
    static uint8_t *map; static int made;
    if (k && !map) {
        uint16_t *tones = heap_caps_calloc(1, DOME_TONES, MALLOC_CAP_SPIRAM); map = heap_caps_malloc(DOME_W * DOME_W, MALLOC_CAP_SPIRAM);
        if (!tones || !map) { heap_caps_free(tones); heap_caps_free(map); map = NULL; return; }
        dome_room(tones);
    }
    if (k == dome && (made == k || !k)) return;
    if (k && made != k) { dome_make(map, k); made = k; }
    dome_use(k ? map : NULL); dome = k; lv_obj_invalidate(lv_screen_active());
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
void display_backlight(int percent) { light = percent; if (!sleep_level && lit) set_duty(percent); }
/* The light comes on once the first picture is on the glass. Before that the panel's memory holds whatever it woke up with, which
   showed as snow (Ofir 2026-12-26 07:05). */
static void light_up(void) { sent_all(); vTaskDelay(pdMS_TO_TICKS(25)); lit = true; if (!sleep_level) fade_duty(light, 200); }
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

static void clear_panel(void) {                             /* the page's own blue all over */
    const lv_color16_t c = { .red = 0x1C >> 3, .green = 0x28 >> 2, .blue = 0x40 >> 3 }; uint16_t v; memcpy(&v, &c, 2); v = (uint16_t)(v << 8 | v >> 8);
    for (int k = 0; k < 2; k++) for (int i = 0; i < SEND_PX; i++) strip[k][i] = v;
    for (int y = 0, n = SEND_PX / LCD_W; y < LCD_H; y += n) { next_strip(); send_strip(0, y, LCD_W - 1, LV_MIN(y + n, LCD_H) - 1); wait_all(); }
}

/* Reset the panel and send one version's start-up settings. Called again during setup to try the other. */
static int panel_version;
static void panel_start(void) {
    const int version = panel_version; static bool rst_ready;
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
        if (init[i].cmd == 0x29) continue;                 /* on, once its memory is clear */
        tx_param(init[i].cmd, init[i].data, init[i].len);
        if (init[i].wait_ms) vTaskDelay(pdMS_TO_TICKS(init[i].wait_ms));
    }
    if (version != 2) {
        tx_param(0x21, NULL, 0);                          /* colours inverted, as the seller's demo sets */
    }
    clear_panel(); tx_param(0x29, NULL, 0);                /* display on */
    vTaskDelay(pdMS_TO_TICKS(20));
}
void display_panel_init(int version) {
    panel_version = version; do_job(panel_start);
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

    spi_bus_config_t bus = {
        .sclk_io_num = LCD_PIN_SCLK, .data0_io_num = LCD_PIN_D0, .data1_io_num = LCD_PIN_D1,
        .data2_io_num = LCD_PIN_D2, .data3_io_num = LCD_PIN_D3,
        .max_transfer_sz = SEND_PX * 2, .flags = SPICOMMON_BUSFLAG_QUAD,
        .isr_cpu_id = ESP_INTR_CPU_AFFINITY_1,             /* the core of send_task: see there */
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

    const size_t sz = LCD_W * STRIP_LINES * 2;
    draw_px = heap_caps_malloc(sz, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT); if (!draw_px) draw_px = heap_caps_malloc(sz, MALLOC_CAP_SPIRAM);   /* slower, but it works */
    for (int k = 0; k < 2; k++) { strip[k] = heap_caps_malloc(SEND_PX * 2, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL); strip_free[k] = xSemaphoreCreateBinary(); xSemaphoreGive(strip_free[k]); }
    frame = heap_caps_calloc(LCD_W * LCD_H, 2, MALLOC_CAP_SPIRAM); spare = heap_caps_calloc(LCD_W * LCD_H, 2, MALLOC_CAP_SPIRAM); idle = xSemaphoreCreateBinary(); xSemaphoreGive(idle); helped = xSemaphoreCreateBinary();
    assert(strip[0] && strip[1] && frame && spare && draw_px);
    xTaskCreatePinnedToCore(send_task, "screen", 4096, NULL, 8, &sender, 1);   /* over all else on that core: it mostly waits for the wire */
    xTaskCreatePinnedToCore(help_task, "paint", 6144, NULL, 7, &helper, 1);   /* and then this: a picture waits for it, so nothing may come between */
    display_panel_init(version);
    the_disp = disp; way = STRAIGHT;
    lv_display_set_buffers(disp, draw_px, NULL, sz, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(disp, flush);
    lv_display_add_event_cb(disp, round_area, LV_EVENT_INVALIDATE_AREA, NULL);
    lv_display_add_event_cb(disp, frame_start, LV_EVENT_REFR_START, NULL);
    ESP_LOGI(TAG, "screen on (%s, version %d settings)", BOARD_NAME, version);
    return disp;
}
