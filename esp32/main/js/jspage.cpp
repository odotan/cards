/* jspage.cpp: see jspage.h */
#include "jscanvas.h"
#include "jspage.h"
#include "avatar_code.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern "C" {
#include "lvgl.h"
#include "film.h"
#include "clock.h"
}
#include "esp_heap_caps.h"
#ifdef ESP_PLATFORM
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "nvs.h"
#endif
#define BIG(n) heap_caps_malloc(n, MALLOC_CAP_SPIRAM)
extern "C" void ui_spare(void); extern size_t js_leaves;
#define LEAVES (400 * 1024)                                                 /* only his head: the rest of its page needs memory too */
#define ROOM_ (3500 * 1024)                                                 /* it does with less, but then not at its best */
extern const JsPart js_avatar; static const JsPart *const PARTS[] = { &js_avatar };
static JsHold page; static int side; static uint16_t *pics[3]; static volatile int back_, ready_, front_; static volatile bool fresh_, any; static bool on, stage_;

/* ---- the words: LVGL's letters, the size next under the one asked for ---- */
static const lv_font_t *font_of(float px) { static const lv_font_t *const f[] = { &lv_font_montserrat_12, &lv_font_montserrat_14, &lv_font_montserrat_16, &lv_font_montserrat_18, &lv_font_montserrat_20, &lv_font_montserrat_22, &lv_font_montserrat_24, &lv_font_montserrat_28 }; static const uint8_t s[] = { 12, 14, 16, 18, 20, 22, 24, 28 }; int i = 7; while (i && s[i] > px + .5f) i--; return f[i]; }
static float width_of(const char *s, float px, int) { const lv_font_t *f = font_of(px); float w = 0; for (; *s; s++) w += lv_font_get_glyph_width(f, (uint8_t)*s, (uint8_t)s[1]); return w; }
JS_OUT static struct { film_word w; const lv_font_t *f; char t[28]; uint32_t used; } words[24]; static uint32_t uses;   /* each word is made once, and kept while it is in use */
static void words_free(void) { for (auto &q : words) { if (q.f) heap_caps_free(q.w.a); q.f = NULL; } }
static void write_(uint16_t *pic, int W, int H, const char *s, float x, float y, float px, int, int align, int middle, uint32_t argb, float alpha) {
    char dot[64]; if (const char *d = strstr(s, "\xC2\xB7")) { snprintf(dot, sizeof dot, "%.*s\xE2\x80\xA2%s", (int)(d - s), s, d + 2); s = dot; }   /* the dot between two words: these letters have only the other one */
    const int n = (int)strlen(s); if (!n || !pic || alpha < .02f) return; const lv_font_t *const f = font_of(px); auto *q = words, *old = words; for (; q < words + 24; q++) { if (q->f == f && !strncmp(q->t, s, sizeof q->t - 1)) break; if (!q->f || q->used < old->used) old = q->f || old->f ? q : old; }
    if (q == words + 24) { q = old; if (q->f) heap_caps_free(q->w.a); q->f = NULL; if (!film_mask(&q->w, s, n, f)) return; q->f = f; snprintf(q->t, sizeof q->t, "%s", s); } q->used = ++uses;
    const int w = q->w.w, h = q->w.h, x0 = (int)lroundf(x - (align == 1 ? w / 2.f : align == 2 ? w : 0)), y0 = (int)lroundf(y - (middle ? h / 2.f : h - f->base_line)); const uint32_t c = ((argb >> 8 & 0xF800) | (argb >> 5 & 0x7E0) | (argb >> 3 & 0x1F)) & 0xFFFF, wide = (c | c << 16) & 0x07E0F81Fu; const int al = (int)(alpha * 256);
    for (int r = 0; r < h; r++) { const int Y = y0 + r; if (Y < 0 || Y >= H) continue; for (int k = 0; k < w; k++) { const int a = q->w.a[r * w + k] * al >> 8, X = x0 + k; if (a < 6 || X < 0 || X >= W) continue; uint16_t *o = pic + Y * W + X; uint32_t d = (*o | (uint32_t)*o << 16) & 0x07E0F81Fu; d = (d + ((wide - d) * ((a + 4) >> 3) >> 5)) & 0x07E0F81Fu; *o = (uint16_t)(d | d >> 16); } }
}

/* ---- what it keeps: in the flash, one line for each page. Only the interface's task writes it, as the script's own stack is in the outside memory, which is away while the flash is written ---- */
static char kept[200], key_[32]; static volatile bool news;
static void key_of(const char *k, char *o) { const char *d = strrchr(k, '.'); snprintf(o, 15, "%s", d ? d + 1 : k); }
extern "C" void js_store_get(const char *, char *out, int len) { snprintf(out, len, "%s", kept); }
extern "C" void js_store_set(const char *k, const char *v) { if (!strcmp(kept, v)) return; char n[16]; key_of(k, n); if (strlen(v) < sizeof kept) { snprintf(kept, sizeof kept, "%s", v); snprintf(key_, sizeof key_, "%s", n); news = true; } }
#ifdef ESP_PLATFORM
static bool store_find(const char *key, char *o, size_t n) { nvs_handle_t h; o[0] = 0; if (nvs_open("pages", NVS_READONLY, &h) != ESP_OK) return false; const bool ok = nvs_get_str(h, key, o, &n) == ESP_OK; if (!ok) o[0] = 0; nvs_close(h); return ok && o[0]; }
void jspage_keep(void) { if (!news) return; news = false; char v[sizeof kept]; snprintf(v, sizeof v, "%s", kept); nvs_handle_t h; if (nvs_open("pages", NVS_READWRITE, &h) != ESP_OK) return; if (nvs_set_str(h, key_, v) == ESP_OK) nvs_commit(h); nvs_close(h); }
#else
static char wrote[sizeof kept]; static bool store_find(const char *, char *o, size_t n) { snprintf(o, n, "%s", wrote); return o[0]; }
void jspage_keep(void) { if (news) memcpy(wrote, kept, sizeof wrote); news = false; }
#endif
static void store_key(const char *file, char *o, size_t n) { const char *d = strchr(file, '_'); snprintf(o, n, "%s", d ? d + 1 : file); for (; *o; o++) if (*o >= 'A' && *o <= 'Z') *o += 32; }   /* all the pages of one file keep the same: CIRCLE_AVATAR, avatar */
bool jspage_kept(const char *file) { char k[16], v[sizeof kept]; store_key(file, k, sizeof k); return store_find(k, v, sizeof v); }
bool jspage_eyes(jspage_look *e) {
    char v[sizeof kept]; if (!store_find("avatar", v, sizeof v) || (int)strlen(v) <= AVATAR_EYES_MOST) return false; static const char abc[] = AVATAR_ABC; static const uint32_t rgb[] = AVATAR_EYES_COLORS;
    const auto at = [&](int i) { const char *q = strchr(abc, v[i]); return q ? (int)(q - abc) : 99; }; const int s = at(AVATAR_EYES_S), c = at(AVATAR_EYES_C), k = at(AVATAR_EYES_SIZE);
    if (v[0] != 'A' || s >= AVATAR_EYES_N || c >= (int)(sizeof rgb / sizeof *rgb) || k > 50) return false; *e = { s, rgb[c], k / 50.f }; return true;
}

/* ---- the script ---- */
static jspage_who st = { 0, 0xFFFF }; static int has_ = 0xFFFF; static volatile float room_y, room_k = 1; static struct tm now_;   /* what the page asks of the device: jspage_stage, jspage_room, the time */
#define ASKS(name, v) static V a_##name(V *, int, const V *) { return N(v); }
ASKS(who, st.who) ASKS(parts, st.parts) ASKS(head, st.head) ASKS(clock, st.clock) ASKS(seconds, st.seconds) ASKS(half, clock_half()) ASKS(room_y, room_y) ASKS(room_k, room_k) ASKS(hour, now_.tm_hour) ASKS(minute, now_.tm_min) ASKS(second, LV_MIN(now_.tm_sec, 59))
static V a_has(V *, int n, const V *a) { if (n) has_ = (int)num(a[0]); return UNDEF; }
static V a_on(V *, int n, const V *a) { return N(n && a[0].t == T_STR && st.on && st.on(a[0].s->c)); }
static const struct { const char *name; V (*f)(V *, int, const V *); } ASKED[] = { { "who", a_who }, { "parts", a_parts }, { "head", a_head }, { "clock", a_clock }, { "seconds", a_seconds }, { "half", a_half }, { "room_y", a_room_y }, { "room_k", a_room_k }, { "hour", a_hour }, { "minute", a_minute }, { "second", a_second }, { "has", a_has }, { "on", a_on } };
void jspage_stage(const jspage_who *w) { st = *w; room_y = 0; room_k = 1; }
void jspage_room(float y, float k) { room_y = y; room_k = k; }
int jspage_has(void) { return has_; }
static struct { float x, y; int what; } hand[16]; static volatile unsigned h_in, h_out; static JsHold grip;
static V js(V o, const char *k, int n, const V *a) { uint8_t c = 255; return js_call(js_get_slow(o, js_str(k), &c), n, a); }
static V circle(V *, int, const V *) { V o = js_objlit(NULL, NULL, 0); js_put(o, js_str("cx"), N(side / 2.f)); js_put(o, js_str("cy"), N(side / 2.f)); js_put(o, js_str("R"), N(side / 2.f)); return o; }
static void fingers(void) {
    while (h_out != h_in) { const auto h = hand[h_out % 16]; h_out = h_out + 1; V a[2] = { N(h.x), N(h.y) }; if (h.what == 0) grip.v = js(page.v, "grab", 2, a); else if (grip.v.t == T_OBJ) { if (h.what == 1) js(grip.v, "move", 2, a); else { js(grip.v, "up", 0, NULL); grip.v = UNDEF; } } }
}
static void picture(float dt) {                                            /* one picture of it, asked for and written down */
    fingers(); clock_now(&now_); V d = N(dt); js(page.v, "tick", 1, &d); js_canvas_begin(); V a[4] = { js_canvas(), N(side / 2.f), N(side / 2.f), N(side / 2.f) }; js(page.v, "paint", 4, a); js_frame();
}
static volatile int full_; static volatile bool gone_;                     /* how often in a row there was no memory left for it; it has given up */
static bool begin_(const char *file, const char *name) {
    if (!js_open(PARTS, 1)) return false; clock_now(&now_); js_canvas_width = width_of; js_canvas_text = write_; page.v = grip.v = UNDEF; js_hold(&page); js_hold(&grip);
    V api = js_objlit(NULL, NULL, 0); js_put(api, js_str("circle"), js_fn(circle, NULL, 0)); for (const auto &q : ASKED) js_put(api, js_str(q.name), js_fn(q.f, NULL, 0)); uint8_t c = 255; V all = js(js_global("window"), file, 1, &api), sc = js_get_slow(all, js_str("screens"), &c); page.v = js(sc, name, 0, NULL); js_frame(); return page.v.t == T_OBJ;
}
static bool begin(const char *file, const char *name) { js_full_on = true; if (setjmp(js_full)) { js_close(); js_canvas_drop(); return false; } return begin_(file, name); }
static bool again(const char *file, const char *name, void (*still)(void)) {   /* it had no memory left in the middle of a picture. What he made is kept, so the page starts over with all its memory free; only when that doesn't help it gives up */
    js_bad("the page starts again"); still(); js_close(); js_canvas_drop(); return ++full_ < 4 && begin(file, name);
}
static bool one_picture(float dt) { js_full_on = true; if (setjmp(js_full)) return false; picture(dt); return true; }
static void draw_it(const JsList *l) { js_canvas_play(l, pics[back_], side, side); }

#ifdef ESP_PLATFORM
static portMUX_TYPE swap_ = portMUX_INITIALIZER_UNLOCKED; static SemaphoreHandle_t idle, work; static const JsList *volatile job; static volatile bool quit, on_script, on_draw; static const char *file_, *name_;
static void draw_task(void *) {                                            /* it never gets further than one picture ahead of the glass: with the screen asleep it all stands still */
    for (;;) { xSemaphoreTake(work, portMAX_DELAY); const JsList *l = job; if (!l) break; draw_it(l); while (fresh_ && !quit) vTaskDelay(1); portENTER_CRITICAL(&swap_); const int t = back_; back_ = ready_; ready_ = t; fresh_ = any = true; portEXIT_CRITICAL(&swap_); xSemaphoreGive(idle); }
    on_draw = false; vTaskSuspend(NULL);
}
static void drawn(void) { xSemaphoreTake(idle, portMAX_DELAY); xSemaphoreGive(idle); }   /* waits until nobody draws any more */
static void script_task(void *) {
    bool ok = begin(file_, name_); int64_t was = esp_timer_get_time(); int good = 0;
    while (ok && !quit) {
        const int64_t now = esp_timer_get_time(); const float dt = (now - was) / 1e6f; was = now; if (!one_picture(dt > .06f ? .06f : dt)) { good = 0; ok = again(file_, name_, drawn); continue; }
        if (++good == 200) full_ = 0; xSemaphoreTake(idle, portMAX_DELAY); job = js_canvas_list(); xSemaphoreGive(work); vTaskDelay(1);
    }
    if (ok) { if (!setjmp(js_full)) js(page.v, "leave", 0, NULL); } else gone_ = true; js_full_on = false;
    xSemaphoreTake(idle, portMAX_DELAY); job = NULL; xSemaphoreGive(work); on_script = false; vTaskSuspend(NULL);
}
static TaskHandle_t t_script, t_draw;
#else
static const char *file_, *name_; static uint32_t since_; static void drawn(void) {}
#endif
static void memory_free(void) { js_close(); js_canvas_free(); words_free(); for (auto &p : pics) { heap_caps_free(p); p = NULL; } on = false; }
bool jspage_open(const char *file, const char *name, int s) {
    if (on) jspage_close(); side = s; stage_ = !strcmp(name, "stage"); js_canvas_ground = stage_ ? st.ground : NULL; js_leaves = st.head && stage_ ? LEAVES : 0;
    if (heap_caps_get_free_size(MALLOC_CAP_SPIRAM) < ROOM_) ui_spare();     /* pictures that are only kept to be quick */
    back_ = 0; ready_ = 1; front_ = 2; fresh_ = any = false; h_in = h_out = 0; news = gone_ = false; full_ = 0; for (auto &p : pics) if (!(p = (uint16_t *)BIG(s * s * 2))) { memory_free(); return false; } on = true; { char k[16]; store_key(file, k, sizeof k); store_find(k, kept, sizeof kept); }
#ifdef ESP_PLATFORM
    if (!idle) { idle = xSemaphoreCreateBinary(); work = xSemaphoreCreateBinary(); } xSemaphoreTake(idle, 0); xSemaphoreTake(work, 0); xSemaphoreGive(idle); quit = false; job = NULL; file_ = file; name_ = name; on_script = on_draw = true; const uint32_t where = MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT;
    if (xTaskCreatePinnedToCoreWithCaps(draw_task, "page draws", 8192, NULL, 1, &t_draw, 0, where) != pdPASS) { memory_free(); return false; }
    if (xTaskCreatePinnedToCoreWithCaps(script_task, "page", 32768, NULL, 2, &t_script, portNUM_PROCESSORS - 1, where) != pdPASS) { job = NULL; xSemaphoreGive(work); while (on_draw) vTaskDelay(1); vTaskDeleteWithCaps(t_draw); memory_free(); return false; }
#else
    file_ = file; name_ = name; since_ = lv_tick_get(); if (!begin(file, name)) { memory_free(); return false; }
#endif
    return true;
}
void jspage_finger(int what, float x, float y) { if (!on) return; if (what == 1 && h_in - h_out > 8) return; if (h_in - h_out < 16) { hand[h_in % 16] = { x, y, what }; __sync_synchronize(); h_in = h_in + 1; } }
const uint16_t *jspage_picture(bool *fresh) {
    if (!on) { *fresh = false; return NULL; }
#ifdef ESP_PLATFORM
    portENTER_CRITICAL(&swap_); const bool f = fresh_; if (f) { const int t = front_; front_ = ready_; ready_ = t; fresh_ = false; } portEXIT_CRITICAL(&swap_); *fresh = f;
#else
    static uint32_t was; const uint32_t now = lv_tick_get(); if (any && now == was) { *fresh = false; return pics[front_]; } if (gone_) { *fresh = false; return any ? pics[front_] : NULL; } if (!one_picture(any ? LV_MIN(now - was, 60u) / 1000.f : 0)) { gone_ = !again(file_, name_, drawn); *fresh = false; return any ? pics[front_] : NULL; } was = now; if (lv_tick_get() - since_ > 5000) full_ = 0; draw_it(js_canvas_list()); const int t = back_; back_ = front_; front_ = t; any = *fresh = true;
#endif
    return any ? pics[front_] : NULL;
}
bool jspage_full(void) { return on && gone_; }
void jspage_close(void) {
    if (!on) return;
#ifdef ESP_PLATFORM
    quit = true; while (on_script || on_draw) vTaskDelay(1); vTaskDeleteWithCaps(t_script); vTaskDeleteWithCaps(t_draw);
#else
    if (!gone_ && !setjmp(js_full)) js(page.v, "leave", 0, NULL);
#endif
    jspage_keep(); memory_free();
}
