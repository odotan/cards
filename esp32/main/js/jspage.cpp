/* jspage.cpp: see jspage.h */
#include "jscanvas.h"
#include "jspage.h"
#include "avatar_code.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
extern "C" {
#include "lvgl.h"
#include "film.h"
#include "bounce.h"
#include "clock.h"
#include "display.h"
#include "esp_random.h"
}
#include "esp_heap_caps.h"
#ifdef ESP_PLATFORM
#include "esp_timer.h"
#include "crash.h"
#include "freertos/FreeRTOS.h"
#include "freertos/idf_additions.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "nvs.h"
#endif
#define BIG(n) heap_caps_malloc(n, MALLOC_CAP_SPIRAM)
extern "C" {
#include "lang.h"
}
extern "C" void ui_spare(void); extern "C" uint32_t display_busy_us(void); extern size_t js_leaves;
#define LEAVES_FIRST (160 * 1024)                                           /* while it opens, for a moment: that takes the most */
#define LEAVES (400 * 1024)                                                 /* so much it never takes: the page it is on, the glass and the radio need memory too */
#define ROOM_ (3500 * 1024)                                                 /* it does with less, but then not at its best */
extern const JsPart js_avatar; static const JsPart *const PARTS[] = { &js_avatar };
static JsHold page; static int side; static uint16_t *pics[3]; static JsBox boxes[3]; static volatile int back_, ready_, front_; static volatile bool fresh_, any; static bool on, stage_;

/* ---- the words: LVGL's letters, the size next under the one asked for ---- */
static const lv_font_t *font_of(float px) { static const lv_font_t *const f[] = { &lv_font_montserrat_12, &lv_font_montserrat_14, &lv_font_montserrat_16, &lv_font_montserrat_18, &lv_font_montserrat_20, &lv_font_montserrat_22, &lv_font_montserrat_24, &lv_font_montserrat_28 }; static const uint8_t s[] = { 12, 14, 16, 18, 20, 22, 24, 28 }; int i = 7; while (i && s[i] > px + .5f) i--; return f[i]; }
static const char *tongue(const char *s, char b[160]) {                        /* in the language of the device. "Curly \xC2\xB7 3 of 28" is three texts; the dot between them is the other one that these letters have */
    const char *const d = strstr(s, " \xC2\xB7 "); if (!d) return lang_text(s); char a[96]; snprintf(a, sizeof a, "%.*s", (int)(d - s), s); int i, n; const char *const dot = lang_right() ? "-" : "\xE2\x80\xA2";   /* the dot would run from left to right */
    if (sscanf(d + 4, "%d of %d", &i, &n) == 2) snprintf(b, 160, "%s %s %d %s %d", lang_text(a), dot, i, lang_text("of"), n); else snprintf(b, 160, "%s %s %s", lang_text(a), dot, lang_text(d + 4)); return b;
}
static float width_of(const char *s, float px, int) { char b[160]; s = tongue(s, b); const lv_font_t *f = font_of(px); float w = 0; while (*s) { const uint32_t c = lang_letter(&s); const char *q = s; w += lv_font_get_glyph_width(f, c, *q ? lang_letter(&q) : 0); } return w; }
JS_OUT static struct { film_word w; const lv_font_t *f; char t[64]; uint32_t used; } words[24]; static uint32_t uses;   /* each word is made once, and kept while it is in use */
static void words_free(void) { for (auto &q : words) { if (q.f) heap_caps_free(q.w.a); q.f = NULL; } }
static void write_(uint16_t *pic, int W, int H, const char *s, float x, float y, float px, int, int align, int middle, uint32_t argb, float alpha) {
    char own[160]; s = tongue(s, own);
    const int n = (int)strlen(s); if (!n || !pic || alpha < .02f) return; const lv_font_t *const f = font_of(px); auto *q = words, *old = words; for (; q < words + 24; q++) { if (q->f == f && !strncmp(q->t, s, sizeof q->t - 1)) break; if (!q->f || q->used < old->used) old = q->f || old->f ? q : old; }
    if (q == words + 24) { q = old; if (q->f) heap_caps_free(q->w.a); q->f = NULL; if (!film_mask(&q->w, s, n, f)) return; q->f = f; snprintf(q->t, sizeof q->t, "%s", s); } q->used = ++uses;
    const int w = q->w.w, h = q->w.h, x0 = (int)lroundf(x - (align == 1 ? w / 2.f : align == 2 ? w : 0)), y0 = (int)lroundf(y - (middle ? h / 2.f : h - f->base_line)); const uint32_t c = ((argb >> 8 & 0xF800) | (argb >> 5 & 0x7E0) | (argb >> 3 & 0x1F)) & 0xFFFF, wide = (c | c << 16) & 0x07E0F81Fu; const int al = (int)(alpha * 256);
    for (int r = 0; r < h; r++) { const int Y = y0 + r; if (Y < 0 || Y >= H) continue; const int lo = LV_MAX(0, js_canvas_from[Y]), hi = LV_MIN(W, js_canvas_to[Y]); for (int k = LV_MAX(0, lo - x0); k < w && x0 + k < hi; k++) { const int a = q->w.a[r * w + k] * al >> 8, X = x0 + k; if (a < 6) continue; uint16_t *o = pic + Y * W + X; uint32_t d = (*o | (uint32_t)*o << 16) & 0x07E0F81Fu; d = (d + ((wide - d) * ((a + 4) >> 3) >> 5)) & 0x07E0F81Fu; *o = (uint16_t)(d | d >> 16); } }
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
static jspage_who st = { 0, 0xFFFF }; static int has_ = 0xFFFF; static volatile float room_x, room_y, room_k = 1; static struct tm now_; static float part_;   /* what the page asks of the device: jspage_stage, jspage_room, the time */
#define ASKS(name, v) static V a_##name(V *, int, const V *) { return N(v); }
ASKS(who, st.who) ASKS(parts, st.parts) ASKS(clock, st.clock) ASKS(seconds, st.seconds) ASKS(glide, st.glide) ASKS(half, clock_half())  ASKS(hour, now_.tm_hour) ASKS(minute, now_.tm_min) ASKS(second, LV_MIN(now_.tm_sec, 59) + part_)
static volatile bool used_, uses_; ASKS(used, used_) static V a_use(V *, int, const V *) { used_ = uses_ = true; return UNDEF; }
void jspage_used(bool yes) { if (!uses_) used_ = yes; } bool jspage_uses(void) { const bool u = uses_; uses_ = false; return u; }
static V a_has(V *, int n, const V *a) { if (n) has_ = (int)num(a[0]); return UNDEF; }
static V a_on(V *, int n, const V *a) { return N(n && a[0].t == T_STR && st.on && st.on(a[0].s->c)); }
/* An avatar on his way across the glass (js/avatar-stage.js, bounce.c). measure: the next picture has only his head, as it stands in the middle, and his outline is taken from it; bent, x, y, k: does the picture that is drawn now need its dent (over a clock he has none: what is behind him would be gone there), and where its middle is and how big it is */
#define BOX 240
static struct { volatile int phase; volatile bool known, see, seen; float base; float reach[2 * BOUNCE_N], mid; uint16_t *box; float x, y, k; struct { bool measure, bent; float x, y, k, in[2]; bounce_place at; float far; } now; } rd;   /* phase: 0 none, 1 to be measured, 2 on his way */
static float dice(void) { return esp_random() / 4294967296.0f; }
static V a_bounce_see(V *, int, const V *a) { rd.base = (float)num(a[0]); rd.known = rd.seen = false; rd.see = true; return UNDEF; }   /* with a clock: his outline is taken once, before the clock is there, at the size he keeps */
static V a_bounce_seen(V *, int, const V *) { if (rd.see && rd.known) { rd.see = false; rd.seen = true; } return N(rd.seen); }
static V a_bounce_go(V *, int, const V *a) { bounce_off(); if (rd.seen) rd.known = true; else { rd.base = (float)num(a[0]); rd.known = false; } rd.phase = 1; return UNDEF; }
static V a_bounce_step(V *, int n, const V *a) { if (rd.phase == 1 && rd.known) { rd.known = false; rd.phase = bounce_start(rd.reach, rd.mid, rd.base, dice) ? 2 : 0; } if (rd.phase == 2 && n) { const float dt = num(a[0]); for (int i = 0; i < 6; i++) bounce_step(dt / 6); if (!bounce_on()) rd.phase = 0; } return UNDEF; }
static V a_bounce_off(V *, int, const V *) { bounce_off(); rd.phase = 0; rd.known = false; return UNDEF; }
static V a_bounce_end(V *, int, const V *) { if (rd.phase == 2) bounce_end(); return UNDEF; }
static float ride_in(int i) { float o[2] = { 0, 0 }; if (rd.phase == 2 && bounce_far() * room_k < BOX / 2 - 3) bounce_in(o); return o[i]; }
static float ride_to(int i) { float o[2] = { 0, 0 }; if (rd.phase == 2) bounce_toward(o); return o[i]; }
static const bounce_place *ride_at(void) { static const bounce_place none = { 0, 0, 0, 1 }; return rd.phase == 2 ? bounce_at() : &none; }
ASKS(bounce_on, rd.phase > 0) ASKS(bounce_x, ride_at()->x + ride_in(0)) ASKS(bounce_y, ride_at()->y + ride_in(1)) ASKS(bounce_a, ride_at()->a) ASKS(bounce_k, ride_at()->k) ASKS(bounce_mid, rd.phase == 2 ? bounce_mid() : 0) ASKS(bounce_u, ride_to(0)) ASKS(bounce_v, ride_to(1)) ASKS(bounce_since, rd.phase == 2 ? bounce_since() : 9)
static float room_put(float *o, float v) { *o = v; return v; }
ASKS(room_x, room_put(&rd.x, room_x)) ASKS(room_y, room_put(&rd.y, room_y)) ASKS(room_k, room_put(&rd.k, room_k))
static void ride_off(void) { if (rd.phase == 2) bounce_off(); rd.phase = 0; rd.known = rd.see = rd.seen = false; rd.now.measure = rd.now.bent = false; heap_caps_free(rd.box); rd.box = NULL; }
static void ride_now(void) {                                               /* what the picture that was just made needs; while nobody draws */
    rd.now.measure = (rd.phase == 1 || rd.see) && !rd.known; rd.now.x = rd.x; rd.now.y = rd.y; rd.now.k = rd.now.measure ? rd.k * rd.base : rd.k; rd.now.bent = rd.phase == 2 && !rd.seen && bounce_ready(); if (!rd.now.bent) return;
    bounce_in(rd.now.in); rd.now.at = *bounce_at(); rd.now.far = bounce_far(); if (rd.now.far * rd.now.k >= BOX / 2 - 3 || !(rd.box || (rd.box = (uint16_t *)BIG(BOX * BOX * 2)))) rd.now.bent = false;
}
static inline uint32_t apart(uint16_t c) { return (c | (uint32_t)c << 16) & 0x07E0F81Fu; }
static inline uint32_t between(uint32_t a, uint32_t b, uint32_t m) { return (a + ((b - a) * m >> 5)) & 0x07E0F81Fu; }   // m: how much of b, 0 to 32
static void ride_measure(const uint16_t *p) {
    const uint16_t flat = p[side / 2 * side + 5]; const float cy = side / 2.f + rd.now.y; float top = 1e6f, low = -1e6f; for (int i = 0; i < BOUNCE_N; i++) { rd.reach[i] = 4; rd.reach[BOUNCE_N + i] = i * (6.2831853f / BOUNCE_N); }
    for (int pass = 0; pass < 2; pass++) { for (int y = 0; y < side; y++) for (int x = 0; x < side; x++) { const float X = (x + .5f - side / 2.f - rd.now.x) / rd.now.k, Y = (y + .5f - cy) / rd.now.k; if (X * X + Y * Y > 160 * 160) continue; const uint16_t c = p[y * side + x]; if (abs((c >> 5 & 63) - (flat >> 5 & 63)) < 4 && abs((c >> 11) - (flat >> 11)) < 3 && abs((c & 31) - (flat & 31)) < 3) continue;
            if (!pass) { top = LV_MIN(top, Y); low = LV_MAX(low, Y); continue; } const float v = Y - rd.mid, r = sqrtf(X * X + v * v), a = atan2f(v, X); const int i = ((int)lroundf(a / 6.2831853f * BOUNCE_N) + BOUNCE_N) % BOUNCE_N; if (r > rd.reach[i]) { rd.reach[i] = r; rd.reach[BOUNCE_N + i] = a; } }
        if (low < top) { rd.mid = 0; break; } if (!pass) rd.mid = (top + low) / 2; }
    __sync_synchronize(); rd.known = true;
}
static void ride_bend(uint16_t *p) {                                       /* he was drawn a little further in, without the dent: every point round him asks where on him it comes from */
    const float k = rd.now.k, h = side / 2.f, cx = h + rd.now.x + rd.now.at.x * k, cy = h + rd.now.y + rd.now.at.y * k, sx = cx + rd.now.in[0] * k, sy = cy + rd.now.in[1] * k, far = rd.now.far * k + 4, more = LV_MAX(fabsf(rd.now.in[0]), fabsf(rd.now.in[1])) * k; const int bx = (int)lroundf(sx) - BOX / 2, by = (int)lroundf(sy) - BOX / 2; const uint16_t flat = p[(int)(h - (cy > h ? h - 6 : 6 - h)) * side + side / 2];
    for (int y = 0; y < BOX; y++) for (int x = 0; x < BOX; x++) { const int X = x + bx, Y = y + by; rd.box[y * BOX + x] = X >= 0 && Y >= 0 && X < side && Y < side ? p[Y * side + X] : flat; }
    for (int y = LV_MAX(0, (int)(cy - far - more)); y <= LV_MIN(side - 1, (int)(cy + far + more)); y++) for (int x = LV_MAX(0, (int)(cx - far - more)); x <= LV_MIN(side - 1, (int)(cx + far + more)); x++) {
        const float X = x + .5f - h, Y = y + .5f - h; if (X * X + Y * Y > (h - 1) * (h - 1)) continue; float o[2]; const float rim = bounce_from((X - rd.now.x) / k, (Y - rd.now.y) / k, o); if (rim <= 0) { p[y * side + x] = flat; continue; }
        const float u = o[0] * k + sx - bx - .5f, v = o[1] * k + sy - by - .5f; if (u < 0 || v < 0 || u >= BOX - 1 || v >= BOX - 1) { p[y * side + x] = flat; continue; } const int i = (int)u, j = (int)v; const uint32_t a = (uint32_t)((u - i) * 32), b = (uint32_t)((v - j) * 32); const uint16_t *const q = rd.box + j * BOX + i;
        uint32_t c = between(between(apart(q[0]), apart(q[1]), a), between(apart(q[BOX]), apart(q[BOX + 1]), a), b); if (rim < 1) c = between(apart(flat), c, (uint32_t)(rim * 32)); p[y * side + x] = (uint16_t)(c | c >> 16);
    }
}
static inline int64_t us_(void); static volatile float hand_; static volatile int64_t hand_t; static int hands_; static V a_moves(V *, int, const V *a) { if (!st.behind) return N(0); hand_ = (float)num(a[0]); hand_t = us_(); hands_++; return N(1); }
bool jspage_hand(int *how, float *from, float *s) {
    if (!st.behind || !st.glide || !st.seconds || !hand_t || us_() - hand_t > 1000000) return false; struct tm t; const float part = clock_now_part(&t); *how = st.seconds; *from = hand_; *s = LV_MIN(t.tm_sec, 59) + part; return true;
}
static volatile bool juggles_; static V a_juggles(V *, int, const V *a) { juggles_ = num(a[0]) != 0; return UNDEF; }
static const struct { const char *name; V (*f)(V *, int, const V *); } ASKED[] = { { "who", a_who }, { "parts", a_parts }, { "clock", a_clock }, { "seconds", a_seconds }, { "glide", a_glide }, { "half", a_half }, { "room_x", a_room_x }, { "room_y", a_room_y }, { "room_k", a_room_k }, { "hour", a_hour }, { "minute", a_minute }, { "second", a_second }, { "juggles", a_juggles }, { "moves", a_moves }, { "has", a_has }, { "used", a_used }, { "use", a_use }, { "on", a_on }, { "bounce_go", a_bounce_go }, { "bounce_see", a_bounce_see }, { "bounce_seen", a_bounce_seen }, { "bounce_off", a_bounce_off }, { "bounce_step", a_bounce_step }, { "bounce_end", a_bounce_end }, { "bounce_on", a_bounce_on }, { "bounce_x", a_bounce_x }, { "bounce_y", a_bounce_y }, { "bounce_a", a_bounce_a }, { "bounce_k", a_bounce_k }, { "bounce_mid", a_bounce_mid }, { "bounce_u", a_bounce_u }, { "bounce_v", a_bounce_v }, { "bounce_since", a_bounce_since } };
void jspage_stage(const jspage_who *w) { st = *w; }
bool jspage_juggles(void) { return juggles_; }
void jspage_room(float x, float y, float k) { room_x = x; room_y = y; room_k = k; }
int jspage_has(void) { return has_; }
static struct { float x, y; int what; } hand[16]; static volatile unsigned h_in, h_out; static JsHold grip;
static V js(V o, const char *k, int n, const V *a) { uint8_t c = 255; return js_call(js_get_slow(o, js_str(k), &c), n, a); }
static V circle(V *, int, const V *) { V o = js_objlit(NULL, NULL, 0); js_put(o, js_str("cx"), N(side / 2.f)); js_put(o, js_str("cy"), N(side / 2.f)); js_put(o, js_str("R"), N(side / 2.f)); return o; }
static void fingers(void) {
    while (h_out != h_in) { const auto h = hand[h_out % 16]; h_out = h_out + 1; V a[2] = { N(h.x), N(h.y) }; if (h.what == 0) grip.v = js(page.v, "grab", 2, a); else if (grip.v.t == T_OBJ) { if (h.what == 1) js(grip.v, "move", 2, a); else { js(grip.v, "up", 0, NULL); grip.v = UNDEF; } } }
}
static void picture(float dt) {                                            /* one picture of it, asked for and written down */
    fingers(); part_ = clock_now_part(&now_); V d = N(dt); js(page.v, "tick", 1, &d); js_canvas_begin(); V a[4] = { js_canvas(), N(side / 2.f), N(side / 2.f), N(side / 2.f) }; js(page.v, "paint", 4, a); js_frame();
}
static volatile bool gone_;                                                /* it has stopped for good */
static bool waits(int n);
static bool begin_(const char *file, const char *name) {
    if (!js_open(PARTS, 1)) return false; part_ = clock_now_part(&now_); js_canvas_width = width_of; js_canvas_text = write_; page.v = grip.v = UNDEF; js_hold(&page); js_hold(&grip);
    V api = js_objlit(NULL, NULL, 0); js_put(api, js_str("circle"), js_fn(circle, NULL, 0)); for (const auto &q : ASKED) js_put(api, js_str(q.name), js_fn(q.f, NULL, 0)); uint8_t c = 255; V all = js(js_global("window"), file, 1, &api), sc = js_get_slow(all, js_str("screens"), &c); page.v = js(sc, name, 0, NULL); js_frame(); return page.v.t == T_OBJ;
}
static bool begin(const char *file, const char *name) { js_leaves = LEAVES_FIRST; js_full_on = true; if (setjmp(js_full)) { js_close(); js_canvas_drop(); return false; } const bool ok = begin_(file, name); js_leaves = LEAVES; return ok; }
static volatile bool asks_;                                                /* the page asks the interface to give back what it only keeps to be quick */
static bool again(const char *file, const char *name, void (*still)(void)) {   /* there was no memory left in the middle of a picture, or for the first. What he made is kept, so the page lets go of all it has and starts over, its last picture staying on the glass meanwhile. It goes on trying until there is room or it is closed */
    js_bad("the page starts again"); still();
    for (int n = 0;; n++) { ride_off(); js_close(); js_canvas_free(); words_free(); if (n > 2 && !waits(n)) return false; asks_ = true; if (!waits(0)) return false; if (begin(file, name)) return true; }
}
/* how long a picture takes: the script and the drawing apart, in ms, smoothed; and how many came to the glass in a second. About shows them, since only the device itself can say */
#ifdef ESP_PLATFORM
static inline int64_t us_(void) { return esp_timer_get_time(); }
#else
#include <time.h>
static inline int64_t us_(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec * 1000000LL + t.tv_nsec / 1000; }
#endif
static jspage_pace pace_; static void smooth_(float *o, int64_t us) { const float ms = us / 1000.f; *o += (ms - *o) * (*o ? .05f : 1); }
static int64_t came_; static void came(void) { const int64_t now = us_(); const uint32_t b = display_busy_us(); static uint32_t was; if (came_ && now - came_ < 500000) { smooth_(&pace_.every, now - came_); smooth_(&pace_.glass, b - was); } was = b; came_ = now; }
void jspage_took(jspage_pace *p) { *p = pace_; }
static bool one_picture(float dt) { js_full_on = true; if (setjmp(js_full)) return false; const int64_t t = us_(); picture(dt); smooth_(&pace_.script, us_() - t); return true; }
static bool bent_; static void draw_it(const JsList *l) { const int64_t t = us_(); js_canvas_play(l, pics[back_], side, side); const bool was_bent = bent_; bent_ = false; if (rd.now.measure) ride_measure(pics[back_]); else if (rd.now.bent) { ride_bend(pics[back_]); js_canvas_spoiled(pics[back_]); bent_ = true; } boxes[back_] = bent_ || was_bent ? (JsBox){ 0, 0, side, side } : js_canvas_new(); smooth_(&pace_.draw, us_() - t); }

#ifdef ESP_PLATFORM
static portMUX_TYPE swap_ = portMUX_INITIALIZER_UNLOCKED; static SemaphoreHandle_t idle, work; static const JsList *volatile job; static volatile bool quit, on_script, on_draw; static const char *file_, *name_;
static void draw_task(void *) {                                            /* it never gets further than one picture ahead of the glass: with the screen asleep it all stands still */
    for (;;) { xSemaphoreTake(work, portMAX_DELAY); const JsList *l = job; if (!l) break; draw_it(l); while (fresh_ && !quit) vTaskDelay(1); portENTER_CRITICAL(&swap_); const int t = back_; back_ = ready_; ready_ = t; fresh_ = any = true; portEXIT_CRITICAL(&swap_); xSemaphoreGive(idle); }
    on_draw = false; vTaskSuspend(NULL);
}
static void drawn(void) { xSemaphoreTake(idle, portMAX_DELAY); xSemaphoreGive(idle); }   /* waits until nobody draws any more */
/* A clock that somebody plays over: from one picture of it to the next. Seconds that glide are drawn over it by the interface (jspage_hand), those that jump need it only at the start of each second, and in between, or with none, it can wait */
static int64_t behind_us(void) { struct tm t; const int64_t gone = (int64_t)(clock_now_part(&t) * 1e6f); const bool two = hands_ > 1; hands_ = 0; if (!st.seconds || st.glide) return two || (!t.tm_sec && gone < 700000) ? 45000 : 200000;   /* two: one clock comes in the place of another, and then, as at a new minute, all of it moves */
    return gone < 450000 ? 45000 : LV_MIN(200000, 1000000 - gone + 5000); }
static void script_task(void *) {
    bool ok = begin(file_, name_) || again(file_, name_, drawn); int64_t was = esp_timer_get_time(), ended = 0;
    while (ok && !quit) {
        const int64_t now = esp_timer_get_time(); const float dt = (now - was) / 1e6f; was = now; if (ended) smooth_(&pace_.waits, now - ended); crash_busy(CRASH_PAGE, true); const bool all = one_picture(dt > .06f ? .06f : dt); crash_busy(CRASH_PAGE, false); ended = esp_timer_get_time(); if (!all) { ok = again(file_, name_, drawn); continue; }
        xSemaphoreTake(idle, portMAX_DELAY); ride_now(); job = js_canvas_list(); xSemaphoreGive(work); vTaskDelay(1); if (st.behind && any) for (const int64_t wait = behind_us(); !quit && esp_timer_get_time() - now < wait;) vTaskDelay(pdMS_TO_TICKS(5));
    }
    if (ok) { if (!setjmp(js_full)) js(page.v, "leave", 0, NULL); } else gone_ = true; js_full_on = false;
    xSemaphoreTake(idle, portMAX_DELAY); job = NULL; xSemaphoreGive(work); on_script = false; vTaskSuspend(NULL);
}
static TaskHandle_t t_script, t_draw;
static bool waits(int n) { for (int i = 0; i < (n ? 50 : 30) && !quit && (n || asks_); i++) vTaskDelay(pdMS_TO_TICKS(10)); return !quit; }   /* 0: until the interface has given back what it could */
#else
static const char *file_, *name_; static void drawn(void) {} static bool waits(int n) { ui_spare(); asks_ = false; return n < 5; }
#endif
static bool still_;                                                       /* stopped, and only its last picture is left */
static void script_free(void) { ride_off(); js_close(); js_canvas_free(); words_free(); }
static void memory_free(void) { if (!still_) script_free(); for (auto &p : pics) { heap_caps_free(p); p = NULL; } on = still_ = false; }
bool jspage_open(const char *file, const char *name, int s) {
    if (on) jspage_close(); juggles_ = false; side = s; stage_ = !strcmp(name, "stage"); js_canvas_ground = stage_ ? st.ground : NULL; js_canvas_ink[0] = st.ink[0]; js_canvas_ink[1] = st.ink[1]; js_canvas_pair = stage_ && st.pair; js_canvas_paper = st.paper; js_leaves = LEAVES;
    if (heap_caps_get_free_size(MALLOC_CAP_SPIRAM) < ROOM_) ui_spare();     /* pictures that are only kept to be quick */
    back_ = 0; ready_ = 1; front_ = 2; fresh_ = any = false; h_in = h_out = 0; news = gone_ = asks_ = false; came_ = 0; pace_ = {}; for (auto &p : pics) if (!(p = (uint16_t *)BIG(s * s * 2))) { memory_free(); return false; } on = true; { char k[16]; store_key(file, k, sizeof k); store_find(k, kept, sizeof kept); }
#ifdef ESP_PLATFORM
    if (!idle) { idle = xSemaphoreCreateBinary(); work = xSemaphoreCreateBinary(); } xSemaphoreTake(idle, 0); xSemaphoreTake(work, 0); xSemaphoreGive(idle); quit = false; job = NULL; file_ = file; name_ = name; on_script = on_draw = true; const uint32_t where = MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT;
    if (xTaskCreatePinnedToCoreWithCaps(draw_task, "page draws", 8192, NULL, 1, &t_draw, 0, where) != pdPASS) { memory_free(); return false; }
    if (xTaskCreatePinnedToCoreWithCaps(script_task, "page", 32768, NULL, 2, &t_script, portNUM_PROCESSORS - 1, where) != pdPASS) { job = NULL; xSemaphoreGive(work); while (on_draw) vTaskDelay(1); vTaskDeleteWithCaps(t_draw); memory_free(); return false; }
#else
    file_ = file; name_ = name; if (!begin(file, name) && !again(file, name, drawn)) { memory_free(); return false; }
#endif
    return true;
}
void jspage_finger(int what, float x, float y) { if (!on || still_) return; if (what == 1 && h_in - h_out > 8) return; if (h_in - h_out < 16) { hand[h_in % 16] = { x, y, what }; __sync_synchronize(); h_in = h_in + 1; } }
const uint16_t *jspage_picture(bool *fresh) {
    if (asks_) { ui_spare(); asks_ = false; }
    if (!on || still_) { *fresh = false; return on && any ? pics[front_] : NULL; }
#ifdef ESP_PLATFORM
    portENTER_CRITICAL(&swap_); const bool f = fresh_; if (f) { const int t = front_; front_ = ready_; ready_ = t; fresh_ = false; } portEXIT_CRITICAL(&swap_); *fresh = f; if (f) came();
#else
    static uint32_t was; const uint32_t now = lv_tick_get(); if (any && now == was) { *fresh = false; return pics[front_]; } if (gone_) { *fresh = false; return any ? pics[front_] : NULL; } if (!one_picture(any ? LV_MIN(now - was, 60u) / 1000.f : 0)) { gone_ = !again(file_, name_, drawn); *fresh = false; return any ? pics[front_] : NULL; } was = now; ride_now(); draw_it(js_canvas_list()); const int t = back_; back_ = front_; front_ = t; any = *fresh = true; came();
#endif
    if (*fresh) display_direct_at(pics[front_]); return any ? pics[front_] : NULL;
}
bool jspage_new(int box[4]) { const JsBox b = on ? boxes[front_] : (JsBox){ 0, 0, 0, 0 }; box[0] = b.x0; box[1] = b.y0; box[2] = b.x1 - 1; box[3] = b.y1 - 1; return b.x0 < b.x1 && b.y0 < b.y1; }
bool jspage_full(void) { return on && gone_ && !still_; }
static void stops(void) {
    display_direct_at(NULL);
#ifdef ESP_PLATFORM
    quit = true; while (on_script || on_draw) vTaskDelay(1); vTaskDeleteWithCaps(t_script); vTaskDeleteWithCaps(t_draw);
#else
    if (!gone_ && !setjmp(js_full)) js(page.v, "leave", 0, NULL);
#endif
    jspage_keep();
}
void jspage_close(void) { if (!on) return; if (!still_) stops(); memory_free(); }
bool jspage_stands(void) { return on && still_; }
bool jspage_still(void) {
    if (!on || still_) return false; stops(); script_free(); for (int i = 0; i < 3; i++) if (i != front_) { heap_caps_free(pics[i]); pics[i] = NULL; } still_ = true; return true;
}
