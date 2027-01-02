#include "dials.h"
#include "click.h"
#include "digits_64.h"
#include "styles_defaults.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boards.h"
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#include "esp_heap_caps.h"
#define ROOM(n) heap_caps_calloc(1, n, MALLOC_CAP_SPIRAM)
#else
#define EXT_RAM_BSS_ATTR
#define ROOM(n) calloc(1, n)
#endif
#define R 180
#define MOST 18                                              /* digits in all */
#define FW 46                                                /* one dial, flat: as wide as its letters' widest, */
#define FH 73                                                /* and as high as is seen of its drum, with the room for a blurred one */
#define SEEN (STY_CAR_SEEN_DEG * .0174533f)
typedef struct { int8_t v; float off, sp, hard, glow; bool held; float key[3]; uint8_t *px; } dial;   /* v: the digit in front; off: how far it is past its place, in digits; sp: a second; key: what px was drawn from */
static struct {
    lv_obj_t *o; lv_timer_t *t; uint32_t ms; const char *unit; void (*set)(const char *); char text[MOST + 4];
    int before, after, lit, pos; dial d[MOST]; float off, sp, stop; bool held;   /* places: 0 the ones, 1 the first after the dot, -1 the tens; d[i + before - 1]. lit: the leftmost that counts as a digit, the one before it is the faint 0. pos, off, sp: the wheel that they stand on; stop: where it comes to rest, between two */
    struct { lv_point_t p0, last; int i; uint8_t way; bool ran; uint32_t ms[8]; int16_t at[8]; int n; } f;   /* the finger. way: 0 not known yet, 1 sideways, 2 a dial */
} q;
static float cl(float v, float a, float b) { return fmaxf(a, fminf(b, v)); }
static float size_of(float a) { const float u = fminf(1, fabsf(a) * 57.29578f / STY_CAR_SEEN_DEG); return 1 - (1 - STY_CAR_END_SIZE) * u * u * u; }
static dial *at(int i) { return &q.d[i + q.before - 1]; }
static int left(void) { return (int)fmaxf((float)(1 - q.before), (float)(q.lit - 1)); }
static float stands(void) { return q.pos - q.off; }
static int front(void) { return (int)cl(roundf(stands() + .01f), (float)left(), (float)q.after); }
const char *dials_text(void) { return q.text; }
static void tell(void) {
    int a = 0, b = 0, n = 0; for (int i = 1 - q.before; i <= q.after; i++) if (at(i)->v) { if (i < a) a = i; if (i > b) b = i; }
    for (int i = a; i <= b; i++) { if (i == 1) q.text[n++] = '.'; q.text[n++] = (char)('0' + at(i)->v); } q.text[n] = 0; if (!strcmp(q.text, "0")) q.text[0] = 0; if (q.set) q.set(q.text);
}
static void turned(dial *d, int v) { if (v == d->v) return; const int i = (int)(d - q.d) - q.before + 1; d->v = (int8_t)v; if (i < q.lit && v) q.lit = i; click_play(); tell(); }
static void pull(dial *d, float by) { d->off += by; while (d->off <= -.5f) { d->off += 1; turned(d, (d->v + 1) % 10); } while (d->off >= .5f) { d->off -= 1; turned(d, (d->v + 9) % 10); } }
static void slide(float by) {                                /* the wheel under them, by so many places */
    const int lo = left(), hi = q.after; if ((q.off + by > 0 && q.pos == lo && q.off + by > q.off) || (q.off + by < 0 && q.pos == hi && q.off + by < q.off)) { if (!q.held) { q.sp = 0; return; } by *= STY_CAR_END_PULL; }
    q.off += by; while (q.off <= -.5f && q.pos < hi) { q.pos++; q.off += 1; } while (q.off >= .5f && q.pos > lo) { q.pos--; q.off -= 1; } if (fabsf(q.off) > .45f && (q.off > 0 ? q.pos == lo : q.pos == hi)) q.off = copysignf(fminf(.95f, fabsf(q.off)), q.off);
}
static void go(float to) { q.stop = cl(to, (float)left(), (float)q.after); const int i = (int)floorf(q.stop); q.off += i - q.pos; q.pos = i; }
static void wakes(void) { if (q.t) { q.ms = lv_tick_get(); lv_timer_resume(q.t); } lv_obj_invalidate(q.o); }
static void settle(void) {                                   /* let go sideways */
    const float p = stands() - cl(q.sp * STY_DIAL_THROW, -STY_DIAL_THROW_MOST, STY_DIAL_THROW_MOST), to = cl(roundf(p - STY_DIAL_HOME) + STY_DIAL_HOME, (float)left(), (float)q.after); q.sp = 0; go(fabsf(to - STY_DIAL_HOME) <= STY_DIAL_HOME_NEAR ? STY_DIAL_HOME : to);
}
void dials_zero(void) {
    if (!q.o) return; for (int i = 1 - q.before; i <= q.after; i++) { dial *const d = at(i); if (d->v) { d->off += d->v > 5 ? d->v - 10 : d->v; d->v = 0; d->sp = 0; } } q.lit = 0; q.sp = 0; go(STY_DIAL_HOME); wakes(); click_play(); tell();
}

/* ---------- one dial, flat: its digits on their drum ---------- */
static float ink_of(const uint8_t *p, int w, float x, float y) {   /* a digit's dots between its dots */
    const int a = (int)floorf(x), b = (int)floorf(y); const float u = x - a, v = y - b; float s = 0;
    for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) { const int X = a + i, Y = b + j; if (X < 0 || Y < 0 || X >= w || Y >= digits_64_high) continue; const int k = Y * w + X; s += (float)(p[k >> 1] >> (k & 1 ? 0 : 4) & 15) * (i ? u : 1 - u) * (j ? v : 1 - v); }
    return s * 17;
}
static void FAST_CODE flat(dial *d) {
    const float seen = d->off + d->hard * (fabsf(d->off) > .5f ? 0 : 4 * d->off * d->off * d->off - d->off), key[3] = { (float)d->v, roundf(seen * 200), roundf(d->glow * 50) }; if (!memcmp(key, d->key, sizeof key)) return; memcpy(d->key, key, sizeof key); memset(d->px, 0, FW * FH);
    const float Z = STY_DIAL_LETTERS / 64;
    for (int y = 0; y < FH; y++) {
        const float Y = (y + .5f - FH / 2.0f) / STY_DIAL_R; if (fabsf(Y) >= sinf(SEEN)) continue; const float a = asinf(Y), z = size_of(a), dark = powf(cosf(a), STY_DIAL_SHADE) * cl((SEEN - fabsf(a)) / STY_DIAL_EDGE, 0, 1); uint8_t *const o = d->px + y * FW;
        for (int k = -2; k <= 2; k++) {
            const float by = k + seen, a0 = by * STY_DIAL_STEP, u = fminf(1, fabsf(by)), m = u * u * (3 - 2 * u), fit = 1 + (1 / STY_CAR_MAG - 1) * m, small = size_of(a0) * fit; const digit_64 *const g = &digits_64[((d->v + k) % 10 + 10) % 10];
            const float sy = (a - a0) * STY_DIAL_R / small / Z + digits_64_high / 2.0f - .5f; if (sy < -1 || sy > digits_64_high) continue; const float s = 1 / (z * fit * Z); const uint8_t *const p = digits_64_dots + g->at;
            for (int x = 0; x < FW; x++) { const float v = ink_of(p, g->w, (x + .5f - FW / 2.0f) * s + g->w / 2.0f - .5f, sy) * dark; if (v > o[x]) o[x] = (uint8_t)v; }
        }
    }
    if (d->glow > .98f) return; static EXT_RAM_BSS_ATTR uint8_t was[FW * FH]; memcpy(was, d->px, sizeof was); const float b = (1 - d->glow) * STY_DIAL_BLUR, one = STY_DIAL_FAINT0 + (STY_DIAL_FAINT1 - STY_DIAL_FAINT0) * d->glow; const int n = (int)lrintf(b);   /* faint and soft: the same five times, a little beside each other */
    for (int y = 0; y < FH; y++) for (int x = 0; x < FW; x++) {
        float keep = 1; static const int8_t to[5][2] = { { 0, 0 }, { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } }; for (int k = 0; k < 5; k++) { const int X = x + to[k][0] * n, Y = y + to[k][1] * n; if (X >= 0 && Y >= 0 && X < FW && Y < FH) keep *= 1 - one * was[Y * FW + X] / 255; } d->px[y * FW + x] = (uint8_t)(255 * (1 - keep));
    }
}

/* ---------- all of them on their wheel ---------- */
static float strip_ink(float a) { const float m = cl((fabsf(sinf(a)) / sinf(SEEN) - 1 + STY_DIAL_STRIP_DEEP) / STY_DIAL_STRIP_DEEP, 0, 1); return powf(fmaxf(0, cosf(a)), STY_DIAL_STRIP_SHADE) * powf(1 - m, 1 + 4 * STY_DIAL_STRIP_DEEP * STY_DIAL_STRIP_DEEP + STY_DIAL_STRIP_SHADE / 6); }
static void FAST_CODE dial_draw(lv_layer_t *l, const dial *d, float by, float cy, uint16_t ink) {   /* by: how far it is from the front, in places */
    const float a0 = by * STY_DIAL_STRIP_STEP, u = fminf(1, fabsf(by)), fit = 1 + (1 / STY_CAR_MAG - 1) * u * u * (3 - 2 * u), small = size_of(a0 * STY_DIAL_STRIP_LIKE) * fit, reach = FW / 2.0f * small / STY_DIAL_STRIP_R; if (fabsf(a0) > SEEN) return;
    const lv_area_t *const c = &l->_clip_area, *const b = &l->buf_area; const int w = l->draw_buf->header.stride / 2; uint16_t *const px = (uint16_t *)l->draw_buf->data - b->y1 * w - b->x1;
    for (int x = LV_MAX(c->x1, (int)(R + STY_DIAL_STRIP_R * sinf(cl(a0 - reach, -SEEN, SEEN)))); x <= LV_MIN(c->x2, (int)(R + STY_DIAL_STRIP_R * sinf(cl(a0 + reach, -SEEN, SEEN)))); x++) {
        const float s = (x + .5f - R) / STY_DIAL_STRIP_R; if (fabsf(s) >= 1) continue; const float a = asinf(s), sx = (a - a0) * STY_DIAL_STRIP_R / small + FW / 2.0f - .5f, z = size_of(a * STY_DIAL_STRIP_LIKE) * fit; const int X = (int)floorf(sx), k = (int)(strip_ink(a) * 256), fx = (int)((sx - X) * 256); if (k < 4 || X < 0 || X >= FW - 1) continue;
        const int y1 = LV_MAX(c->y1, (int)(cy - FH / 2.0f * z)), y2 = LV_MIN(c->y2, (int)(cy + FH / 2.0f * z)), step = (int)(65536 / z); int sy = (int)(((y1 + .5f - cy) / z + FH / 2.0f - .5f) * 65536);
        for (int y = y1; y <= y2; y++, sy += step) {
            const int Y = sy >> 16, fy = (sy >> 8) & 255; if (Y < 0 || Y >= FH - 1) continue; const uint8_t *const p = d->px + Y * FW + X; const uint32_t v = ((uint32_t)((p[0] * (256 - fx) + p[1] * fx) * (256 - fy) + (p[FW] * (256 - fx) + p[FW + 1] * fx) * fy) >> 16) * k >> 8;
            if (v > 3) { uint16_t *const o = px + y * w + x; *o = lv_color_16_16_mix(ink, *o, (uint8_t)LV_MIN(255, v)); }
        }
    }
}
static int text_wide(const char *t, const lv_font_t *f) { lv_point_t s; lv_text_get_size(&s, t, f, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return s.x; }
static void sum_draw(lv_layer_t *l, float cy, lv_color_t ink) {   /* under them the whole number, the digit in front underlined */
    const int f = front(); int a = 0, b = 0, n = 0; for (int i = 1 - q.before; i <= q.after; i++) if (at(i)->v) { if (i < a) a = i; if (i > b) b = i; }
    static char t[2 * MOST + 24]; static const lv_font_t *const step[] = { &lv_font_montserrat_22, &lv_font_montserrat_20, &lv_font_montserrat_18, &lv_font_montserrat_16 }; for (int i = LV_MIN(a, f); i <= LV_MAX(b, f); i++) { if (i == 1) t[n++] = '.'; t[n++] = (char)('0' + at(i)->v); } const int digits = n; snprintf(t + n, sizeof t - n, " %s", q.unit);
    int k = 0; while (k < 3 && text_wide(t, step[k]) > STY_DIAL_SUM_WIDE) k++; const lv_font_t *const font = step[k]; const int high = lv_font_get_line_height(font); int x = R - text_wide(t, font) / 2; const int y = (int)lrintf(cy + STY_DIAL_SUM_Y) - high / 2; lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.font = font; d.color = ink; d.text_local = 1;
    for (int j = 0, i = LV_MIN(a, f); j < digits; j++) {
        char one[2] = { t[j], 0 }; const int w = text_wide(one, font); const bool dot = t[j] == '.'; d.text = one; d.opa = dot || (i >= a && i <= b) ? LV_OPA_COVER : (lv_opa_t)(255 * STY_DIAL_SUM_OFF); const lv_area_t at_ = { x, y, x + w + 2, y + high - 1 }; lv_draw_label(l, &d, &at_);
        if (!dot && i++ == f) { lv_draw_rect_dsc_t r; lv_draw_rect_dsc_init(&r); r.bg_color = ink; const int y0 = y + high / 2 + (int)lrintf(STY_DIAL_SUM_LINE_Y * lv_font_get_line_height(font) * .82f); const lv_area_t u = { x, y0, x + w - 1, y0 + LV_MAX(2, (int)lrintf(STY_DIAL_SUM_LINE)) - 1 }; lv_draw_rect(l, &r, &u); } x += w;
    }
    d.text = t + digits; d.opa = LV_OPA_COVER; const lv_area_t at_ = { x, y, x + text_wide(t + digits, font) + 2, y + high - 1 }; lv_draw_label(l, &d, &at_);
}
static void paint(lv_event_t *e) {
    lv_layer_t *const l = lv_event_get_layer(e); if (l->color_format != LV_COLOR_FORMAT_RGB565) return; const lv_color_t c = lv_obj_get_style_text_color(q.o, 0); const uint16_t ink = lv_color_to_u16(c); const float cy = R + STY_DIAL_Y, s = stands();
    for (int i = left(); i <= q.after; i++) if (fabsf(i - s) * STY_DIAL_STRIP_STEP < SEEN) { flat(at(i)); dial_draw(l, at(i), i - s, cy, ink); }
    const float a = (.5f - s) * STY_DIAL_STRIP_STEP; if (fabsf(a) < SEEN) { const float z = .55f + .45f * size_of(a * STY_DIAL_STRIP_LIKE), x = R + STY_DIAL_STRIP_R * sinf(a), y = cy + STY_DIAL_DOT_LOW * z, r = STY_DIAL_DOT_R * z; lv_draw_rect_dsc_t d; lv_draw_rect_dsc_init(&d); d.bg_color = c; d.bg_opa = (lv_opa_t)(255 * fminf(1, 2 * strip_ink(a * STY_DIAL_STRIP_LIKE))); d.radius = LV_RADIUS_CIRCLE; const lv_area_t o = { (int)lrintf(x - r), (int)lrintf(y - r), (int)lrintf(x + r) - 1, (int)lrintf(y + r) - 1 }; if (d.bg_opa > 4) lv_draw_rect(l, &d, &o); }
    sum_draw(l, R, c);
}
static void step(lv_timer_t *t) {
    const float dt = cl((float)lv_tick_elaps(q.ms) / 1000, .001f, .05f); q.ms = lv_tick_get(); bool moves = q.held;
    for (int i = 1 - q.before; i <= q.after; i++) {
        dial *const d = at(i); const float had = d->off, glow = d->glow, hard = d->hard; if (!d->held) { if (fabsf(d->sp) > STY_CAR_SNAP_SPEED) { const float by = d->sp * dt; d->sp *= expf(-STY_DIAL_DRAG * dt); pull(d, by); moves = true; } else { d->sp = 0; d->off -= d->off * fminf(1, dt * STY_DIAL_SETTLE); if (fabsf(d->off) < .003f) d->off = 0; } } else moves = true;
        d->hard += ((d->held || !d->sp ? 1 : 0) - d->hard) * fminf(1, 14 * dt); const float to = i < q.lit ? 0 : 1; d->glow = fabsf(to - d->glow) < .01f ? to : d->glow + (to - d->glow) * fminf(1, STY_DIAL_FADE * dt); moves |= d->off != had || d->glow != glow || fabsf(d->hard - hard) > .002f;
    }
    if (!q.held) { const float to = q.pos - q.stop, had = q.off; q.off += (to - q.off) * fminf(1, dt * STY_DIAL_STRIP_SETTLE); if (fabsf(to - q.off) < .002f) q.off = to; moves |= q.off != had; }
    if (moves) lv_obj_invalidate(q.o); else lv_timer_pause(q.t);
}
static int under(float x) { int best = front(); float far = 1e9f; for (int i = left(); i <= q.after; i++) { const float a = (i - stands()) * STY_DIAL_STRIP_STEP; if (fabsf(a) > SEEN) continue; const float by = fabsf(R + STY_DIAL_STRIP_R * sinf(a) - x); if (by < far) { far = by; best = i; } } return best; }
static float speed(float each) { const uint32_t now = lv_tick_get(); const int n = q.f.n; if (n < 2 || now - q.f.ms[n - 1] > 80) return 0; int k = n - 1; while (k > 0 && q.f.ms[n - 1] - q.f.ms[k - 1] <= 90) k--; return (q.f.at[n - 1] - q.f.at[k]) / each / fmaxf(.016f, (q.f.ms[n - 1] - q.f.ms[k]) / 1000.0f); }
static void touch(lv_event_t *e) {                           /* the first few pixels say which way: sideways the wheel, up and down the dial under the finger. A tap moves no number: the faint 0 becomes a digit by it, and a leftmost 0 faint again */
    const lv_event_code_t c = lv_event_get_code(e); lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); wakes();
    if (c == LV_EVENT_PRESSED) { memset(&q.f, 0, sizeof q.f); q.f.p0 = q.f.last = p; q.f.i = under((float)p.x); dial *const d = at(q.f.i); q.f.ran = fabsf(d->sp) > 0 || fabsf(q.off - (q.pos - q.stop)) > .02f; if (d->sp) { d->sp = 0; d->held = true; q.f.way = 2; } return; }
    dial *const d = at(q.f.i);
    if (c == LV_EVENT_PRESSING) {
        if (!q.f.way) { const int u = LV_ABS(p.x - q.f.p0.x), v = LV_ABS(p.y - q.f.p0.y); if (hypotf((float)u, (float)v) < STY_DIAL_SLACK) return; q.f.way = u > v ? 1 : 2; q.f.last = p; if (u > v) { q.held = true; q.sp = 0; } else d->held = true; }
        if (q.f.n == 8) { memmove(q.f.ms, q.f.ms + 1, 7 * sizeof q.f.ms[0]); memmove(q.f.at, q.f.at + 1, 7 * sizeof q.f.at[0]); q.f.n = 7; } q.f.ms[q.f.n] = lv_tick_get(); q.f.at[q.f.n++] = (int16_t)(q.f.way == 1 ? p.x : p.y);
        if (q.f.way == 1) slide((p.x - q.f.last.x) / (STY_DIAL_STRIP_R * STY_DIAL_STRIP_STEP)); else pull(d, (p.y - q.f.last.y) / STY_DIAL_FINGER); q.f.last = p; return;
    }
    const bool lost = c != LV_EVENT_RELEASED; if (q.f.way == 1) { q.held = false; q.sp = lost ? 0 : speed(STY_DIAL_STRIP_R * STY_DIAL_STRIP_STEP); settle(); return; } d->held = false;
    if (q.f.way == 2) { d->sp = lost ? 0 : cl(speed(STY_DIAL_FINGER), -STY_DIAL_FASTEST, STY_DIAL_FASTEST); return; } if (lost || q.f.ran) return; if (q.f.i < q.lit) q.lit = q.f.i; else if (q.f.i == q.lit && q.lit < 0 && !d->v) q.lit++;
}
static void gone(lv_event_t *e) { if (lv_event_get_target(e) != q.o) return; lv_timer_delete(q.t); for (int i = 0; i < MOST; i++) free(q.d[i].px); char was[sizeof q.text]; memcpy(was, q.text, sizeof was); memset(&q, 0, sizeof q); memcpy(q.text, was, sizeof was); }
lv_obj_t *dials_make(lv_obj_t *page, int before, int after, const char *unit, const char *t, void (*set)(const char *)) {
    if (q.o) lv_obj_delete(q.o); memset(&q, 0, sizeof q); q.after = LV_MIN(after, 9); q.before = LV_MIN(before, MOST - q.after); q.unit = unit; for (int i = 0; i < q.before + q.after; i++) { if (!(q.d[i].px = ROOM(FW * FH))) { for (int j = 0; j < i; j++) { free(q.d[j].px); q.d[j].px = NULL; } return NULL; } q.d[i].hard = 1; q.d[i].key[0] = -1; }
    const char *const dot = t ? strchr(t, '.') : NULL; int w = t ? dot ? (int)(dot - t) : (int)strlen(t) : 0; while (w > 1 && *t == '0') { t++; w--; } if (w > q.before) w = 0; if (w > 1) q.lit = 1 - w; for (int i = 0; i < w; i++) if (t[i] >= '0' && t[i] <= '9') at(i + 1 - w)->v = (int8_t)(t[i] - '0'); for (int i = 1; dot && dot[i] >= '0' && dot[i] <= '9' && i <= q.after; i++) at(i)->v = (int8_t)(dot[i] - '0');
    for (int i = 1 - q.before; i <= q.after; i++) at(i)->glow = i < q.lit ? 0 : 1; q.stop = STY_DIAL_HOME; q.pos = (int)floorf(q.stop); q.off = q.pos - q.stop; tell(); q.set = set;
    lv_obj_t *const o = q.o = lv_obj_create(page); lv_obj_remove_style_all(o); lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE | LV_OBJ_FLAG_PRESS_LOCK); lv_obj_add_flag(o, LV_OBJ_FLAG_PRESS_LOCK | LV_OBJ_FLAG_IGNORE_LAYOUT); const int y0 = (int)(R + STY_DIAL_Y - STY_DIAL_NEAR); lv_obj_set_pos(o, 0, y0); lv_obj_set_size(o, 2 * R, (int)(R + STY_DIAL_SUM_Y + 20) - y0);
    static const lv_event_code_t when[4] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST }; for (int i = 0; i < 4; i++) lv_obj_add_event_cb(o, touch, when[i], NULL); lv_obj_add_event_cb(o, paint, LV_EVENT_DRAW_MAIN, NULL); lv_obj_add_event_cb(o, gone, LV_EVENT_DELETE, NULL); q.ms = lv_tick_get(); q.t = lv_timer_create(step, 16, NULL); return o;
}
