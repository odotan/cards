/* film.c: see film.h. */
#include <math.h>
#include <string.h>
#include "film.h"
#include "dome.h"
#include "esp_heap_caps.h"
#include "boards.h"
#include "styles_defaults.h"
static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };   /* the page's own pattern (sheen_tile in ui.c), so nothing changes when the page takes over */
static float mixf(float a, float b, float t) { return a + (b - a) * t; }
static inline uint32_t wide(uint16_t c) { return (c | (uint32_t)c << 16) & 0x07E0F81F; }
static inline uint16_t blend(uint16_t a, uint16_t b, uint32_t w32) {   /* w32: how much of b, 0 to 32 */
    const uint32_t p = wide(a), q = wide(b), m = (p + ((q - p) * w32 >> 5)) & 0x07E0F81F; return (uint16_t)(m | m >> 16);
}
static void ready(film_screen *s) {                         /* each row's ground, and which circles and words lie on it */
    const float t = s->become;
    for (int y = 0; y < FILM_W; y++) {
        const float g = y / (float)(FILM_W - 1), R = mixf(mixf(s->top.red, s->low.red, g), s->to.red, t) / 255 * 31, G = mixf(mixf(s->top.green, s->low.green, g), s->to.green, t) / 255 * 63, B = mixf(mixf(s->top.blue, s->low.blue, g), s->to.blue, t) / 255 * 31;
        for (int k = 0; k < 4; k++) { const float d = (bayer[y & 3][k] + 0.5f) / 16.0f; const int r5 = (int)(R + d), g6 = (int)(G + d), b5 = (int)(B + d); s->tone[y][k] = (uint16_t)(LV_MIN(r5, 31) << 11 | LV_MIN(g6, 63) << 5 | LV_MIN(b5, 31)); }
        s->balls_on[y] = s->words_on[y] = 0;
    }
    if (lv_color_eq(s->top, s->low) && (t <= 0 || lv_color_eq(s->top, s->to))) { const uint16_t c = lv_color_to_u16(s->top); for (int y = 0; y < FILM_W; y++) for (int k = 0; k < 4; k++) s->tone[y][k] = c; }   /* one plain colour: as LVGL writes it */
    for (int i = 0; i < s->balls; i++) { const film_ball *b = &s->ball[i]; for (int y = LV_MAX(0, (int)floorf(b->y + b->dy - b->r - 1)), e = LV_MIN(FILM_W - 1, (int)ceilf(b->y + b->dy + b->r + 1)); y <= e; y++) s->balls_on[y] |= 1u << i; }
    for (int i = 0; i < s->words; i++) { const film_word *w = &s->word[i]; const float h = (w->h / 2.0f + 1) * w->s; if (w->opa > .01f) for (int y = LV_MAX(0, (int)floorf(w->y - h)), e = LV_MIN(FILM_W - 1, (int)ceilf(w->y + h)); y <= e; y++) s->words_on[y] |= 1u << i; }
}
void film_ready(film_t *f) { ready(&f->old); ready(&f->fresh); }
/* A circle out of its screen's picture. Its edge is worked out anew, and takes its colour a little further in, where no ground is mixed in. px: row y's pixel 0; opa: of 32 */
static void FAST_CODE ball_row(const film_ball *b, uint16_t *px, int l, int r, int y, uint32_t opa) {
    const float cx = b->x + b->dx, Y = y + .5f - b->y - b->dy, out = b->r + .5f, in = b->r - 1, o2 = out * out - Y * Y, i2 = in * in - Y * Y; if (o2 <= 0) return;
    const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : 0; int a = (int)floorf(cx - o), e = (int)ceilf(cx + o), c = (int)ceilf(cx - i), d = (int)floorf(cx + i) - 1; if (a < l) a = l; if (e > r) e = r; if (c > d) { c = e + 1; d = e; }
    const int sy = y - b->dy;
    for (int x = a; x <= e; x++) {
        if (x >= c && x <= d) { const int n = LV_MIN(d, e) - x + 1; if (sy >= 0 && sy < FILM_W) { const uint16_t *p = b->px + sy * FILM_W + x - b->dx; int k = 0; if (x - b->dx < 0) k = b->dx - x; const int m = LV_MIN(n, FILM_W - x + b->dx); if (m > k) { if (opa >= 32) memcpy(px + x + k, p + k, 2 * (size_t)(m - k)); else for (; k < m; k++) px[x + k] = blend(px[x + k], p[k], opa); } } x += n - 1; continue; }
        const float X = x + .5f - cx, L = sqrtf(X * X + Y * Y), cov = LV_MIN(1.0f, out - L); if (cov <= 0) continue;
        const float back = L > in ? 1 - (L - in) / L : 1; const int qx = LV_CLAMP(0, (int)(b->x + X * back), FILM_W - 1), qy = LV_CLAMP(0, (int)(b->y + Y * back), FILM_W - 1);
        px[x] = blend(px[x], b->px[qy * FILM_W + qx], (uint32_t)(cov * opa + .5f));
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
static void piece_row(const film_piece *q, uint16_t *px, int l, int r, int y) {
    if (!q->px || q->opa <= .01f) return;
    const float in = 1 / q->s; const int sy = (int)floorf((y + .5f - q->y) * in + q->h / 2.0f); if (sy < 0 || sy >= q->h) return;
    const float hw = q->w / 2.0f * q->s; const uint16_t *p = q->px + sy * q->w; const uint32_t opa = (uint32_t)(q->opa * 32 + .5f); const int a = LV_MAX(l, (int)floorf(q->x - hw)); int32_t u = (int32_t)(((a + .5f - q->x) * in + q->w / 2.0f) * 65536); const int32_t du = (int32_t)(in * 65536);
    for (int x = a, e = LV_MIN(r, (int)ceilf(q->x + hw)); x <= e; x++, u += du) { const int k = u >> 16; if (k < 0 || k >= q->w || p[k] == FILM_KEY) continue; px[x] = opa >= 32 ? p[k] : blend(px[x], p[k], opa); }
}
/* One screen's part of row y, from l to r. px: the row's pixel 0 */
static void FAST_CODE half(const film_screen *s, uint16_t *px, int l, int r, int y) {
    const uint16_t *t = s->tone[y]; for (int x = l; x <= r; x++) px[x] = t[x & 3];
    for (int k = 0; k < 2; k++) if (s->rim[k].k > 0) dome_rim_row(&s->rim[k], px, l, r, y);
    for (int k = 0; k < 3; k++) piece_row(&s->piece[k], px, l, r, y);
    for (uint32_t on = s->words_on[y]; on; on &= on - 1) word_row(&s->word[__builtin_ctz(on)], px, l, r, y);
    for (uint32_t on = s->balls_on[y]; on; on &= on - 1) ball_row(&s->ball[__builtin_ctz(on)], px, l, r, y, 32);
    const int sy = y - s->dy; if (!s->page || s->page_opa <= .01f || sy < 0 || sy >= FILM_W) return;
    const uint16_t *p = s->page + sy * FILM_W - s->dx; const uint32_t opa = (uint32_t)(s->page_opa * 32 + .5f);
    for (int x = LV_MAX(l, s->dx), e = LV_MIN(r, FILM_W - 1 + s->dx); x <= e; x++) if (p[x] != FILM_KEY) px[x] = opa >= 32 ? p[x] : blend(px[x], p[x], opa);
}
void FAST_CODE film_rows(const film_t *f, uint16_t *out, int stride, int x1, int y1, int x2, int y2) {
    const film_screen *const under = f->fresh_top ? &f->old : &f->fresh, *const over = f->fresh_top ? &f->fresh : &f->old; uint16_t was[FILM_W];
    for (int y = y1; y <= y2; y++, out += stride) {
        uint16_t *const px = out - x1; const float Y = y + .5f - f->y, ro = f->r + .5f, ri = f->r - .5f, o2 = ro * ro - Y * Y, i2 = ri * ri - Y * Y;   /* the disc on top: from l to r on this row, and wholly from a to b */
        int l = x2 + 1, r = x1 - 1, a = x2 + 1, b = x2;
        if (o2 > 0) { const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : -1; l = LV_MAX(x1, (int)LV_CLAMP(-9.0f, floorf(f->x - o), 999.0f)); r = LV_MIN(x2, (int)LV_CLAMP(-9.0f, ceilf(f->x + o), 999.0f)); if (i >= 0) { a = LV_MAX(l, (int)LV_CLAMP(-9.0f, ceilf(f->x - i), 999.0f)); b = LV_MIN(r, (int)LV_CLAMP(-9.0f, floorf(f->x + i) - 1, 999.0f)); } if (a > b) { a = r + 1; b = r; } }
        if (l > r) { half(under, px, x1, x2, y); continue; }
        if (a > x1) half(under, px, x1, LV_MIN(x2, a - 1), y);
        if (b < x2) half(under, px, b + 1, x2, y);
        for (int x = l; x < a; x++) was[x] = px[x];
        for (int x = b + 1; x <= r; x++) was[x] = px[x];
        half(over, px, l, r, y);
        if (f->arc_opa > .01f) ball_row(&f->arc, px, LV_MAX(l, x1), r, y, (uint32_t)(f->arc_opa * 32 + .5f));
        #define SOFT(x) do { const float X = (x) + .5f - f->x, cov = f->r + .5f - sqrtf(X * X + Y * Y); if (cov < 1) px[x] = blend(was[x], px[x], cov <= 0 ? 0 : (uint32_t)(cov * 32 + .5f)); } while (0)
        for (int x = l; x < a; x++) SOFT(x);
        for (int x = b + 1; x <= r; x++) SOFT(x);
        #undef SOFT
    }
}
/* His eyes, the same as on Home (eye_lids in ui.c, shared/styles.js face and eyelids): two discs, the pupils where he looks, and one low lid each */
static float one(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
bool eyes_look(lv_color_t ink, lv_color_t own, lv_color_t *ball, lv_color_t *pupil) {
    if (lv_color_brightness(own) <= lv_color_brightness(ink)) { *ball = ink; *pupil = own; return false; }
    static uint32_t of = 1u << 24, is; const uint32_t c = lv_color_to_u32(own) & 0xFFFFFF; if (c != of) { is = dome_light(c, STY_FACE_ON_LIGHT_TINT); of = c; }
    *ball = lv_color_hex(is); *pupil = ink; return true;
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
bool film_mask(film_word *w, const char *text, int n, const lv_font_t *font) {
    memset(w, 0, sizeof *w); w->s = 1; int width = 0; char b[64]; if (n > 60) n = 60; memcpy(b, text, n); b[n] = b[n + 1] = 0;
    for (int i = 0; b[i]; i++) width += lv_font_get_glyph_width(font, (uint8_t)b[i], (uint8_t)b[i + 1]);   /* the names are plain letters */
    w->w = width + 2; w->h = lv_font_get_line_height(font); w->a = heap_caps_calloc(1, (size_t)w->w * w->h, OUTSIDE_MEM); if (!w->a || !width) { heap_caps_free(w->a); w->a = NULL; return false; }
    int x = 1; const int base = w->h - font->base_line;
    for (int i = 0; b[i]; i++) {
        lv_font_glyph_dsc_t g; if (!lv_font_get_glyph_dsc(font, &g, (uint8_t)b[i], (uint8_t)b[i + 1])) continue;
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
