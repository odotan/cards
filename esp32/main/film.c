/* film.c: see film.h. */
#include <math.h>
#include <string.h>
#include "film.h"
#include "dome.h"
#include "him.h"
#include "esp_heap_caps.h"
#include "boards.h"
#include "styles_defaults.h"
#include "misc/lv_bidi.h"
#include "misc/lv_bidi_private.h"
static inline uint32_t wide(uint16_t c) { return (c | (uint32_t)c << 16) & 0x07E0F81F; }
static inline uint16_t blend(uint16_t a, uint16_t b, uint32_t w32) {   /* w32: how much of b, 0 to 32 */
    const uint32_t p = wide(a), q = wide(b), m = (p + ((q - p) * w32 >> 5)) & 0x07E0F81F; return (uint16_t)(m | m >> 16);
}
void sheet_run(sheet_way *w, bool down, float v) { const float t = (down ? STY_SHEET_DROP_MS : STY_SHEET_LIFT_MS) / 1000.0f; w->goes = down; w->g = 2 / (t * t); w->v = down ? LV_MAX(0.0f, v) : LV_MIN(0.0f, v); w->gives = down && w->p < .7f; w->there = false; }
void sheet_moves(sheet_way *w, float dt) {
    for (int i = 0; i < 4 && !w->there; i++) {
        const float h = dt / 4; w->v += (w->goes ? w->g : -w->g) * h; w->p += w->v * h;
        if (w->p >= 1) { w->p = 1; if (w->gives) { const float T = STY_SHEET_GIVE_MS / 1000.0f; w->gives = false; w->g = 8 * STY_SHEET_GIVE / (T * T); w->v = -4 * STY_SHEET_GIVE / T; } else if (w->v >= 0) w->there = true; }
        if (!w->goes && w->p <= 0) { w->p = 0; w->there = true; }
    }
}
int sheet_dy(float p) { return LV_CLAMP(-(int)SHEET_H - 1, (int)lrintf((p - 1) * SHEET_H), 0); }
float sheet_shade(float p) { return p >= 1 ? 0 : LV_CLAMP(0.0f, 12 * p, 1.0f); }
void film_ready(film_t *f) {
    memset(f->balls_on, 0, sizeof f->balls_on);
    for (int i = 0; i < f->balls; i++) { const film_ball *b = &f->ball[i]; const float at = b->y + b->dy + f->top.dy; for (int y = LV_MAX(0, (int)floorf(at - b->r - 1)), e = LV_MIN(FILM_W - 1, (int)ceilf(at + b->r + 1)); y <= e; y++) f->balls_on[y] |= 1u << i; }
}
/* A circle out of its screen's picture. Its edge is worked out anew, and takes its colour a little further in, where no ground is mixed in. px: row y's pixel 0; dy: how far it has moved down */
static void FAST_CODE ball_row(const film_ball *b, int dy, uint16_t *px, int l, int r, int y) {
    const float cx = b->x + b->dx, Y = y + .5f - b->y - dy, out = b->r + .5f, in = b->r - 1, o2 = out * out - Y * Y, i2 = in * in - Y * Y; if (o2 <= 0) return;
    const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : 0; int a = (int)floorf(cx - o), e = (int)ceilf(cx + o), c = (int)ceilf(cx - i), d = (int)floorf(cx + i) - 1; if (a < l) a = l; if (e > r) e = r; if (c > d) { c = e + 1; d = e; }
    const int sy = y - dy;
    for (int x = a; x <= e; x++) {
        if (x >= c && x <= d) { const int n = LV_MIN(d, e) - x + 1; if (sy >= 0 && sy < FILM_W) { const uint16_t *p = b->px + sy * FILM_W + x - b->dx; int k = 0; if (x - b->dx < 0) k = b->dx - x; const int m = LV_MIN(n, FILM_W - x + b->dx); if (m > k) memcpy(px + x + k, p + k, 2 * (size_t)(m - k)); } x += n - 1; continue; }
        const float X = x + .5f - cx, L = sqrtf(X * X + Y * Y), cov = LV_MIN(1.0f, out - L); if (cov <= 0) continue;
        const float back = L > in ? 1 - (L - in) / L : 1; const int qx = LV_CLAMP(0, (int)(b->x + X * back), FILM_W - 1), qy = LV_CLAMP(0, (int)(b->y + Y * back), FILM_W - 1);
        px[x] = blend(px[x], b->px[qy * FILM_W + qx], (uint32_t)(cov * 32 + .5f));
    }
}
static void FAST_CODE word_row(const film_word *q, uint16_t *px, int l, int r, int y) {
    const float in = 1 / q->s, sy = (y + 0.5f - q->y) * in + q->h / 2.0f - 0.5f; if (sy <= -1 || sy >= q->h) return;
    const int yi = (int)floorf(sy); const uint32_t wy = (uint32_t)((sy - yi) * 256), opa = (uint32_t)(q->opa * 256); const uint8_t *p = yi >= 0 ? q->a + yi * q->w : NULL, *n = yi + 1 < q->h ? q->a + (yi + 1) * q->w : NULL;
    const float hw = q->w / 2.0f * q->s; for (int x = LV_MAX(l, (int)floorf(q->x - hw)), e = LV_MIN(r, (int)ceilf(q->x + hw)); x <= e; x++) {
        const float sx = (x + 0.5f - q->x) * in + q->w / 2.0f - 0.5f; const int xi = (int)floorf(sx); if (xi < -1 || xi >= q->w) continue; const uint32_t wx = (uint32_t)((sx - xi) * 256);
        #define AT(l, i) ((l) && (i) >= 0 && (i) < q->w ? (l)[i] : 0)
        const uint32_t t = AT(p, xi) * (256 - wx) + AT(p, xi + 1) * wx, u = AT(n, xi) * (256 - wx) + AT(n, xi + 1) * wx, c = (t * (256 - wy) + u * wy) >> 16; if (c > 3) px[x] = blend(px[x], q->ink, (c * opa * 32 / 255 + 128) >> 8);
    }
}
void film_word_rows(const film_word *w, uint16_t *out, int stride, int x1, int y1, int x2, int y2) { for (int y = y1; y <= y2; y++) word_row(w, out + (y - y1) * stride - x1, x1, x2, y); }   /* a word by itself, on any picture */
#define NIGHT 0x0883                                        /* the dark of a shadow */
typedef struct { int l, r, a, b; } span;                    /* what a disc has of a row: from l to r, and wholly from a to b */
static inline span across(float cx, float cy, float R, int x1, int x2, int y) {
    const float Y = y + .5f - cy, ro = R + .5f, ri = R - .5f, o2 = ro * ro - Y * Y, i2 = ri * ri - Y * Y; span q = { x2 + 1, x1 - 1, x2 + 1, x2 }; if (o2 <= 0) return q;
    const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : -1; q.l = LV_MAX(x1, (int)LV_CLAMP(-9.0f, floorf(cx - o), 999.0f)); q.r = LV_MIN(x2, (int)LV_CLAMP(-9.0f, ceilf(cx + o), 999.0f));
    if (i >= 0) { q.a = LV_MAX(q.l, (int)LV_CLAMP(-9.0f, ceilf(cx - i), 999.0f)); q.b = LV_MIN(q.r, (int)LV_CLAMP(-9.0f, floorf(cx + i) - 1, 999.0f)); } if (q.a > q.b) { q.a = q.r + 1; q.b = q.r; } return q;
}
static void FAST_CODE soft_edge(const span *q, const uint16_t *was, uint16_t *px, float cx, float cy, float R, int y) {
    const float Y = y + .5f - cy;
    for (int x = q->l; x <= q->r; x++) { if (x == q->a) { x = q->b; continue; } const float X = x + .5f - cx, cov = R + .5f - sqrtf(X * X + Y * Y); if (cov < 1) px[x] = blend(was[x], px[x], cov <= 0 ? 0 : (uint32_t)(cov * 32 + .5f)); }
}
static void FAST_CODE ground(uint16_t *px, const uint16_t *tile, uint16_t own, int sy, int l, int r) { if (!tile) { for (int x = l; x <= r; x++) px[x] = own; return; } const uint16_t *t = tile + LV_CLAMP(0, sy, FILM_W - 1) * FILM_TILE; for (int x = l; x <= r; x++) px[x] = t[x & 3]; }
/* The same for the area at the top: what stands on it is made ready beside it */
static void FAST_CODE area_row(const film_sheet *q, const film_t *f, uint16_t *px, int l, int r, int y) {
    if (y > q->at.low + q->at.far + 1) return; uint16_t line[FILM_W]; const int sy = LV_CLAMP(0, y - q->dy, FILM_W - 1); if (q->px) memcpy(line + l, q->px + sy * FILM_W + l, 2 * (size_t)(r - l + 1)); else ground(line, q->tile, q->own, sy, l, r);
    if (f) { for (uint32_t on = f->balls_on[y]; on; on &= on - 1) { const film_ball *b = &f->ball[__builtin_ctz(on)]; ball_row(b, b->dy + q->dy, line, l, r, y); } if (f->arc.px) ball_row(&f->arc, 0, line, l, r, y); }
    if (q->glass > 0 && q->bare) {
        uint16_t lit[FILM_W]; const uint16_t *const g = q->bare + sy * 4; dome_rim rim; dome_rim_set(&rim, FILM_W / 2.0f, FILM_W / 2.0f, FILM_W / 2.0f, DOME_SCREEN, q->at.strength, q->glass);
        memcpy(lit + l, line + l, 2 * (size_t)(r - l + 1)); dome_rim_row(&rim, lit, l, r, y); for (int x = l; x <= r; x++) if (line[x] == g[x & 3]) line[x] = lit[x];
    }
    top_area_row(&q->at, px, l, r, y, line);
}
/* A sheet's part of row y, over what is there. f: with the circles that fall onto it, and its arc; line: this row of it, when it is on the glass already. px, line: the row's pixel 0 */
static void FAST_CODE sheet_row(const film_sheet *q, const film_t *f, const uint16_t *line, uint16_t *px, int l, int r, int y) {
    const float cx = FILM_W / 2.0f, R = cx, cy = R + q->dy; const span s = q->dy ? across(cx, cy, R, l, r, y) : (span){ l, r, l, r }; uint16_t was[FILM_W];
    const float Y = y + .5f - cy, far = STY_SHEET_SHADE * R, out = R + far, o2 = out * out - Y * Y;
    if (q->shade > 0 && o2 > 0 && Y > 0) {
        const float o = sqrtf(o2), dark = STY_SHEET_DARK * q->shade * 32; int x = LV_MAX(l, (int)(cx - o)); const int e = LV_MIN(r, (int)(cx + o));
        for (; x <= e; x++) { if (x == s.a && s.a <= s.b) { x = s.b; continue; } const float X = x + .5f - cx, d = LV_MIN(1.0f, 1 - (sqrtf(X * X + Y * Y) - R) / far); if (d > 0) px[x] = blend(px[x], NIGHT, (uint32_t)(dark * d * d)); }
    }
    if (s.l > s.r) return;
    for (int x = s.l; x < s.a; x++) was[x] = px[x]; for (int x = LV_MAX(s.l, s.b + 1); x <= s.r; x++) was[x] = px[x];
    const int sy = y - q->dy; if (line) memcpy(px + s.l, line + s.l, 2 * (size_t)(s.r - s.l + 1)); else if (q->px) memcpy(px + s.l, q->px + LV_CLAMP(0, sy, FILM_W - 1) * FILM_W + s.l, 2 * (size_t)(s.r - s.l + 1)); else {
        ground(px, q->tile, q->own, sy, s.l, s.r);
        const float A = y + .5f - q->ay, ar = STY_ARC_R * R + .5f, a2 = ar * ar - A * A; if (q->ay > 0 && a2 > 0) { const float a = sqrtf(a2); for (int x = LV_MAX(s.l, (int)(cx - a)), e = LV_MIN(s.r, (int)(cx + a)); x <= e; x++) { const float X = x + .5f - cx, cov = ar - sqrtf(X * X + A * A); if (cov > 0) px[x] = cov >= 1 ? q->arc : blend(px[x], q->arc, (uint32_t)(cov * 32)); } }
    }
    if (f) { for (uint32_t on = f->balls_on[y]; on; on &= on - 1) { const film_ball *b = &f->ball[__builtin_ctz(on)]; ball_row(b, b->dy + q->dy, px, s.l, s.r, y); } if (f->arc.px) ball_row(&f->arc, 0, px, s.l, s.r, y); }
    if (q->dy) soft_edge(&s, was, px, cx, cy, R, y);
}
/* A page on a disc that is smaller than the glass, from its picture: between four of its dots, or the words would crawl as it grows */
static inline uint32_t half_of(uint32_t p, uint32_t q, uint32_t w32) { return ((p * (32 - w32) + q * w32 + (16u | 16u << 11 | 16u << 21)) >> 5) & 0x07E0F81F; }   /* rounded, not cut off: a page would get darker by it */
static inline uint16_t FAST_CODE between(const uint16_t *p, float x, float y) {
    const int X = LV_CLAMP(0, (int)(x * 32), 32 * (FILM_W - 1) - 1), Y = LV_CLAMP(0, (int)(y * 32), 32 * (FILM_W - 1) - 1), u = X & 31, v = Y & 31; p += (Y >> 5) * FILM_W + (X >> 5);
    const uint16_t a = p[0], b = p[1], c = p[FILM_W], d = p[FILM_W + 1]; if (a == b && c == d && a == c) return a; const uint32_t m = half_of(half_of(wide(a), wide(b), (uint32_t)u), half_of(wide(c), wide(d), (uint32_t)u), (uint32_t)v); return (uint16_t)(m | m >> 16);
}
static void FAST_CODE grow_row(const film_t *f, uint16_t *px, int l, int r, int y) {
    const film_grow *g = &f->grow; const float Y = y + .5f - g->y, R = FILM_W / 2.0f, far = STY_SHEET_SHADE * R, out = g->r + far, o2 = out * out - Y * Y; const span s = across(g->x, g->y, g->r, l, r, y); uint16_t was[FILM_W];
    if (g->shade > 0 && o2 > 0) {
        const float o = sqrtf(o2), dark = STY_SHEET_DARK * g->shade * 32; const int e = LV_MIN(r, (int)(g->x + o));
        for (int x = LV_MAX(l, (int)(g->x - o)); x <= e; x++) { if (x == s.a && s.a <= s.b) { x = s.b; continue; } const float X = x + .5f - g->x, d = LV_MIN(1.0f, 1 - (sqrtf(X * X + Y * Y) - g->r) / far); if (d > 0) px[x] = blend(px[x], NIGHT, (uint32_t)(dark * d * d)); }
    }
    if (s.l > s.r) return; for (int x = s.l; x < s.a; x++) was[x] = px[x]; for (int x = LV_MAX(s.l, s.b + 1); x <= s.r; x++) was[x] = px[x];
    const uint32_t much = (uint32_t)(LV_CLAMP(0.0f, g->much, 1.0f) * 32 + .5f), gone = (uint32_t)((1 - LV_CLAMP(0.0f, g->word, 1.0f)) * 32 + .5f); const float k = R / g->r, b = g->br / g->r, py = R + Y * k - .5f, by = g->by + Y * b - .5f; const span w = across(g->x, g->y, .84f * g->r, l, r, y);
    for (int x = s.l; x <= s.r; x++) {
        const float X = x + .5f - g->x; uint16_t c = 0; if (much) c = between(f->top.px, R + X * k - .5f, py);
        if (much < 32) { uint16_t q = g->own; if (g->ball && !(gone == 32 && x >= w.a && x <= w.b)) { q = between(g->ball, g->bx + X * b - .5f, by); if (x >= w.a && x <= w.b) q = blend(q, g->own, gone); } c = much ? blend(q, c, much) : q; }
        px[x] = c;
    }
    for (uint32_t on = f->balls_on[y]; on; on &= on - 1) { const film_ball *q = &f->ball[__builtin_ctz(on)]; ball_row(q, q->dy, px, s.l, s.r, y); }
    soft_edge(&s, was, px, g->x, g->y, g->r, y);
}
static void FAST_CODE turn_row(const film_turn *t, uint16_t *px, int l, int r, int y) {
    const float R = FILM_W / 2.0f, w = LV_MAX(.012f, fabsf(cosf(t->z * (float)M_PI))), h = 1 - STY_TURN_LOW * (1 - w), Y = (y + .5f - R) / h, k = 1 / w, o2 = R * R - Y * Y; const uint16_t *const p = t->z < .5f ? t->one : t->two; for (int x = l; x <= r; x++) px[x] = NIGHT; if (o2 <= 0 || !p) return;
    const float o = sqrtf(o2) * w; const int a = LV_MAX(l, (int)floorf(R - o)), b = LV_MIN(r, (int)ceilf(R + o) - 1); const uint32_t dark = (uint32_t)(t->dark * (1 - w) * 32 + .5f);
    for (int x = a; x <= b; x++) { const float X = x + .5f - R, in = o + .5f - fabsf(X); if (in <= 0) continue; uint16_t c = between(p, R + X * k - .5f, R + Y - .5f); if (dark) c = blend(c, NIGHT, dark); px[x] = in >= 1 ? c : blend(NIGHT, c, (uint32_t)(in * 32)); }
}
void film_sheet_rows(const film_sheet *q, uint16_t *out, int stride, int x1, int y1, int x2, int y2) { for (int y = y1; y <= y2; y++, out += stride) sheet_row(q, NULL, NULL, out - x1, x1, x2, y); }
void film_lifted_rows(const film_sheet *q, const film_sheet *under, uint16_t *out, int stride, int x1, int y1, int x2, int y2) {
    uint16_t line[FILM_W]; for (int y = y1; y <= y2; y++, out += stride) { memcpy(line + x1, out, 2 * (size_t)(x2 - x1 + 1)); sheet_row(under, NULL, NULL, out - x1, x1, x2, y); sheet_row(q, NULL, line, out - x1, x1, x2, y); }
}
void FAST_CODE film_rows(const film_t *f, uint16_t *out, int stride, int x1, int y1, int x2, int y2) {
    for (int y = y1; y <= y2; y++, out += stride) {
        uint16_t *const px = out - x1; if (f->turn.on) { turn_row(&f->turn, px, x1, x2, y); continue; }
        if (f->grow.on || f->top.dy) { if (f->under) memcpy(out, f->under + y * FILM_W + x1, 2 * (size_t)(x2 - x1 + 1)); else ground(px, f->tile, f->own, y, x1, x2); }
        if (f->grow.on) grow_row(f, px, x1, x2, y); else if (f->top.area) area_row(&f->top, f, px, x1, x2, y); else if (f->top.dy > -FILM_W) sheet_row(&f->top, f, NULL, px, x1, x2, y);
    }
}
/* His eyes, the same as on Home (eye_lids in ui.c, shared/styles.js face and eyelids): two discs, the pupils where he looks, and one low lid each */
static float one(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
bool eyes_look(lv_color_t ink, lv_color_t own, lv_color_t *ball, lv_color_t *pupil) {
    const bool day = lv_color_brightness(own) > lv_color_brightness(ink); *ball = day ? own : ink; *pupil = day ? ink : own; return day;
}
void eyes_rows(const film_eyes *q, uint16_t *out, int stride, int x1, int y1, int x2, int y2) {
    const uint16_t ink = lv_color_to_u16(q->ink), own = lv_color_to_u16(q->own); const float R = q->r, t = one(q->lid), shut = t * t * (3 - 2 * t), side = STY_LID_OPEN_Y + (STY_LID_SIDE_Y - STY_LID_OPEN_Y) * shut, mid = STY_LID_OPEN_Y + (STY_LID_MIDDLE_Y - STY_LID_OPEN_Y) * shut,
        bend = (side - mid) / (STY_LID_REACH * STY_LID_REACH), half = LV_MAX(.5f, (STY_LID_LINE_OPEN + (STY_LID_LINE_SHUT - STY_LID_LINE_OPEN) * shut) / 2 * R), all = one((shut - STY_LID_CLEAR_FROM) / (1 - STY_LID_CLEAR_FROM)), end_y = mid + bend * STY_LID_LINE_END * STY_LID_LINE_END, shown = one(shut * 4);
    lv_color_t b, p; const bool day = eyes_look(q->ink, q->own, &b, &p); const uint16_t ball = lv_color_to_u16(b), pupil = lv_color_to_u16(p); const float rim = LV_MAX(STY_FACE_ON_LIGHT_MIN, STY_FACE_ON_LIGHT_LINE * R);
    for (int e = -1; e <= 1; e += 2) {
        const float cx = q->x + e * STY_FACE_APART * R; const int xa = LV_MAX(x1, (int)floorf(cx - R - 1)), xb = LV_MIN(x2, (int)ceilf(cx + R + 1)), ya = LV_MAX(y1, (int)floorf(q->y - R - 1)), yb = LV_MIN(y2, (int)ceilf(q->y + R + 1));
        for (int y = ya; y <= yb; y++) for (int x = xa; x <= xb; x++) {
            const float dx = x + .5f - cx, dy = y + .5f - q->y, in = one(R + .5f - sqrtf(dx * dx + dy * dy)); if (in <= 0) continue;
            uint16_t *o = &out[(y - y1) * stride + x - x1]; const float px = dx - q->lx * STY_FACE_LOOK * R, py = dy - q->ly * STY_FACE_LOOK * R, pu = one(STY_FACE_PUPIL * R + .5f - sqrtf(px * px + py * py));
            uint16_t c = blend(ball, pupil, (uint32_t)(32 * pu + .5f)); if (day) c = blend(c, ink, (uint32_t)(32 * one(rim - R + .5f + sqrtf(dx * dx + dy * dy)) + .5f));
            if (t > 0) {
                const float u = dx / R, v = dy / R, edge = mid + bend * u * u, slope = 2 * bend * u, n = R / sqrtf(1 + slope * slope), above = (edge - v) * n, past = fabsf(u) - STY_LID_LINE_END, off = past > 0 ? R * sqrtf(past * past + (v - end_y) * (v - end_y)) : fabsf(above);
                c = blend(c, own, (uint32_t)(32 * LV_MAX(all, one(above + .5f)) + .5f)); c = blend(c, ink, (uint32_t)(32 * shown * one(half - off + .5f) + .5f));
            }
            *o = blend(*o, c, (uint32_t)(32 * in + .5f));
        }
    }
}
static uint32_t letter(const char **t) {                     /* the next one, UTF-8 up to three bytes; 0 at the end */
    const uint8_t *q = (const uint8_t *)*t; if (!*q) return 0; if (*q < 0xC0 || !q[1]) { *t += 1; return *q; } if (*q < 0xE0 || !q[2]) { *t += 2; return (*q & 31u) << 6 | (q[1] & 63u); } *t += 3; return (*q & 15u) << 12 | (q[1] & 63u) << 6 | (q[2] & 63u);
}
bool film_mask(film_word *w, const char *text, int n, const lv_font_t *font) {
    memset(w, 0, sizeof *w); w->s = 1; int width = 0; char b[132], own[132]; if (n > 128) for (n = 128; n && (text[n] & 0xC0) == 0x80;) n--; memcpy(b, text, n); b[n] = b[n + 1] = 0;
    for (const char *t = b; *t; t++) if ((uint8_t)*t >= 0xD6 && (uint8_t)*t <= 0xDB) { memcpy(own, b, n + 1); lv_bidi_process_paragraph(own, b, n, lv_bidi_detect_base_dir(own), NULL, 0); break; }   /* from right to left, in the order it stands on the glass */
    for (const char *t = b; *t;) { const uint32_t c = letter(&t); const char *u = t; width += lv_font_get_glyph_width(font, c, letter(&u)); }
    w->w = width + 2; w->h = lv_font_get_line_height(font); w->a = heap_caps_calloc(1, (size_t)w->w * w->h, OUTSIDE_MEM); if (!w->a || !width) { heap_caps_free(w->a); w->a = NULL; return false; }
    int x = 1; const int base = w->h - font->base_line;
    for (const char *t = b; *t;) {
        const uint32_t ch = letter(&t); const char *u = t; lv_font_glyph_dsc_t g; if (!lv_font_get_glyph_dsc(font, &g, ch, letter(&u))) continue;
        if (g.box_w && g.box_h) {
            lv_draw_buf_t *d = lv_draw_buf_create(g.box_w, g.box_h, LV_COLOR_FORMAT_A8, 0);
            if (d && lv_font_get_glyph_bitmap(&g, d)) for (int r = 0; r < g.box_h; r++) for (int c = 0; c < g.box_w; c++) {
                const int px = x + g.ofs_x + c, py = base - g.box_h - g.ofs_y + r; if (px < 0 || px >= w->w || py < 0 || py >= w->h) continue;
                const uint8_t v = d->data[r * d->header.stride + c]; uint8_t *q = &w->a[py * w->w + px]; if (v > *q) *q = v; }
            if (d) lv_draw_buf_destroy(d);
            lv_font_glyph_release_draw_data(&g);
        }
        x += g.adv_w;
    }
    return true;
}
