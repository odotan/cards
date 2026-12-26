/* film.c: see film.h. */
#include <math.h>
#include <string.h>
#include "film.h"
#include "esp_heap_caps.h"
#include "styles_defaults.h"
static const uint8_t bayer[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };   /* the page's own pattern (sheen_tile in ui.c), so nothing changes when the page takes over */
static float mixf(float a, float b, float t) { return a + (b - a) * t; }
static inline uint32_t wide(uint16_t c) { return (c | (uint32_t)c << 16) & 0x07E0F81F; }
static inline uint16_t blend(uint16_t a, uint16_t b, uint32_t w32) {   /* w32: how much of b, 0 to 32 */
    const uint32_t p = wide(a), q = wide(b), m = (p + ((q - p) * w32 >> 5)) & 0x07E0F81F; return (uint16_t)(m | m >> 16);
}
/* What each row needs, worked out once a picture: it is drawn in 18 narrow bands (display_paint), and each of them has every row */
static struct { uint16_t tone[4], rest; float h, old_h; } rows_[FILM_W];   /* the new circle's four colours there, the colour beside the old screen, and half of how wide the circle and the old screen are; below 0: not there */
void film_ready(const film_t *f) {
    const uint16_t own = lv_color_to_u16(f->own); const bool plain = !memcmp(&f->own, &f->top, sizeof f->own) && !memcmp(&f->own, &f->low, sizeof f->own); const float in = 1 / f->k, half = FILM_W / 2.0f;
    for (int y = 0; y < FILM_W; y++) {
        const float dy = y + 0.5f - f->y, d2 = f->r * f->r - dy * dy, v = (y + 0.5f - f->oy) * in, dv = half * half - v * v, g = y / (float)(FILM_W - 1);
        rows_[y].h = d2 > 0 ? sqrtf(d2) : -1; rows_[y].old_h = dv > 0 ? sqrtf(dv) * f->k : -1; rows_[y].rest = lv_color_to_u16(lv_color_mix(f->rest2, f->rest, (lv_opa_t)(255 * LV_CLAMP(0.0f, (v + half) / FILM_W, 1.0f))));
        const float R = mixf(f->own.red, mixf(f->top.red, f->low.red, g), f->is_page) / 255 * 31, G = mixf(f->own.green, mixf(f->top.green, f->low.green, g), f->is_page) / 255 * 63, B = mixf(f->own.blue, mixf(f->top.blue, f->low.blue, g), f->is_page) / 255 * 31;
        for (int k = 0; k < 4; k++) {
            const float d = (bayer[y & 3][k] + 0.5f) / 16.0f; const int r5 = (int)(R + d), g6 = (int)(G + d), b5 = (int)(B + d);
            rows_[y].tone[k] = plain ? own : (uint16_t)(LV_MIN(r5, 31) << 11 | LV_MIN(g6, 63) << 5 | LV_MIN(b5, 31));   /* one plain colour: as LVGL writes it */
        }
    }
}
/* The screen you leave, from x to xe on row y */
static void old_row(const film_t *f, uint16_t *o, int x, int xe, int y) {
    const float in = 1 / f->k, half = FILM_W / 2.0f, v = (y + 0.5f - f->oy) * in, h = rows_[y].old_h; const uint16_t rest = rows_[y].rest; int a = xe + 1, b = xe;
    if (h >= 0) { a = (int)ceilf(f->ox - h - 0.5f); b = (int)floorf(f->ox + h - 0.5f); if (a < x) a = x; if (b > xe) b = xe; }
    if (a > b) { for (; x <= xe; x++) *o++ = rest; return; }
    for (; x < a; x++) *o++ = rest;
    const float sy = v + half - 0.5f; int yi = (int)floorf(sy); uint32_t wy = (uint32_t)((sy - yi) * 32); if (yi < 0) { yi = 0; wy = 0; } if (yi > FILM_W - 2) { yi = FILM_W - 2; wy = 31; }
    const uint16_t *p = f->old + yi * FILM_W, *q = p + FILM_W; int32_t u = (int32_t)(((x + 0.5f - f->ox) * in + half - 0.5f) * 65536); const int32_t du = (int32_t)(in * 65536);
    if (du == 65536 && !(u & 0xF800) && !wy) { int i = u >> 16; if (i < 0) i = 0; const int n = b - x + 1; memcpy(o, p + i, 2 * (size_t)n); o += n; x = b + 1; }   /* as it is */
    else for (; x <= b; x++, u += du) {
        int i = u >> 16; uint32_t wx = (uint32_t)(u >> 11) & 31; if (i < 0) { i = 0; wx = 0; } else if (i > FILM_W - 2) { i = FILM_W - 2; wx = 31; }
        const uint32_t s = wide(p[i]), t = wide(p[i + 1]), r = (s + ((t - s) * wx >> 5)) & 0x07E0F81F, s2 = wide(q[i]), t2 = wide(q[i + 1]), r2 = (s2 + ((t2 - s2) * wx >> 5)) & 0x07E0F81F, m = (r + ((r2 - r) * wy >> 5)) & 0x07E0F81F;
        *o++ = (uint16_t)(m | m >> 16);
    }
    for (; x <= xe; x++) *o++ = rest;
}
void film_rows(const film_t *f, uint16_t *out, int stride, int x1, int y1, int x2, int y2) {
    const uint16_t ink = lv_color_to_u16(f->ink); uint16_t *const first = out;
    for (int y = y1; y <= y2; y++, out += stride) {
        const float h = rows_[y].h, l = f->x - h, r = f->x + h;   /* the circle on this row is from l to r */
        int a = h < 0 ? x2 + 1 : (int)floorf(l), b = h < 0 ? x2 : (int)floorf(r); if (a > x2) a = x2 + 1; if (b > x2) b = x2 + 1;   /* its two soft pixels */
        if (h < 0 || a >= x1 || b <= x2) {
            if (h < 0 || a > x2 || b < x1) { old_row(f, out, x1, x2, y); continue; }
            if (a >= x1) old_row(f, out, x1, a, y);
            if (b <= x2) old_row(f, out + (LV_MAX(b, x1) - x1), LV_MAX(b, x1), x2, y);
        }
        const uint16_t *const tone = rows_[y].tone;
        const int ia = LV_MAX(a + 1, x1), ib = LV_MIN(b - 1, x2); for (int x = ia; x <= ib; x++) out[x - x1] = tone[x & 3];
        if (f->ball && f->ball_on > .01f && ia <= ib) {
            const float to = f->ball_w / (2 * f->r); int by = (int)((y + 0.5f - f->y + f->r) * to); by = LV_CLAMP(0, by, f->ball_w - 1); const uint16_t *p = f->ball + by * f->ball_w; int32_t u = (int32_t)((ia + 0.5f - f->x + f->r) * to * 65536); const int32_t du = (int32_t)(to * 65536); const uint32_t w = (uint32_t)(f->ball_on * 32 + .5f);
            for (int x = ia; x <= ib; x++, u += du) { int q = u >> 16; q = LV_CLAMP(0, q, f->ball_w - 1); out[x - x1] = blend(out[x - x1], p[q], w); }
        }
        if (a >= x1 && a <= x2) out[a - x1] = blend(out[a - x1], tone[a & 3], (uint32_t)(32 * LV_CLAMP(0.0f, a + 1 - l, 1.0f)));
        if (b >= x1 && b <= x2 && b != a) out[b - x1] = blend(out[b - x1], tone[b & 3], (uint32_t)(32 * LV_CLAMP(0.0f, r - b, 1.0f)));
        if (f->ink_opa > 0) for (int i = 0; i < f->words; i++) {
            const film_word *q = &f->word[i]; const float in = 1 / q->s, sy = (y + 0.5f - q->y) * in + q->h / 2.0f - 0.5f; if (sy <= -1 || sy >= q->h) continue;
            const int yi = (int)floorf(sy); const uint32_t wy = (uint32_t)((sy - yi) * 256); const uint8_t *p = yi >= 0 ? q->a + yi * q->w : NULL, *n = yi + 1 < q->h ? q->a + (yi + 1) * q->w : NULL;
            const float hw = q->w / 2.0f * q->s; for (int x = LV_MAX(x1, (int)floorf(q->x - hw)), e = LV_MIN(x2, (int)ceilf(q->x + hw)); x <= e; x++) {
                const float sx = (x + 0.5f - q->x) * in + q->w / 2.0f - 0.5f; const int xi = (int)floorf(sx); if (xi < -1 || xi >= q->w) continue; const uint32_t wx = (uint32_t)((sx - xi) * 256);
                #define AT(l, i) ((l) && (i) >= 0 && (i) < q->w ? (l)[i] : 0)
                const uint32_t t = AT(p, xi) * (256 - wx) + AT(p, xi + 1) * wx, u = AT(n, xi) * (256 - wx) + AT(n, xi + 1) * wx, c = (t * (256 - wy) + u * wy) >> 16; if (c > 3) out[x - x1] = blend(out[x - x1], ink, (uint32_t)(c * f->ink_opa * 32 / 255 + 0.5f));
            }
        }
    }
    if (f->has_eyes) eyes_rows(&f->eyes, first, stride, x1, y1, x2, y2);
}
/* His eyes, the same as on Home (eye_lids in ui.c, shared/styles.js face and eyelids): two discs, the pupils where he looks, and one low lid each */
static float one(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
void eyes_rows(const film_eyes *q, uint16_t *out, int stride, int x1, int y1, int x2, int y2) {
    const uint16_t ink = lv_color_to_u16(q->ink), own = lv_color_to_u16(q->own); const float R = q->r, t = one(q->lid), shut = t * t * (3 - 2 * t), side = STY_LID_OPEN_Y + (STY_LID_SIDE_Y - STY_LID_OPEN_Y) * shut, mid = STY_LID_OPEN_Y + (STY_LID_MIDDLE_Y - STY_LID_OPEN_Y) * shut,
        bend = (side - mid) / (STY_LID_REACH * STY_LID_REACH), half = LV_MAX(.5f, (STY_LID_LINE_OPEN + (STY_LID_LINE_SHUT - STY_LID_LINE_OPEN) * shut) / 2 * R), all = one((shut - STY_LID_CLEAR_FROM) / (1 - STY_LID_CLEAR_FROM)), end_y = mid + bend * STY_LID_LINE_END * STY_LID_LINE_END, shown = one(shut * 4);
    for (int e = -1; e <= 1; e += 2) {
        const float cx = q->x + e * STY_FACE_APART * R; const int xa = LV_MAX(x1, (int)floorf(cx - R - 1)), xb = LV_MIN(x2, (int)ceilf(cx + R + 1)), ya = LV_MAX(y1, (int)floorf(q->y - R - 1)), yb = LV_MIN(y2, (int)ceilf(q->y + R + 1));
        for (int y = ya; y <= yb; y++) for (int x = xa; x <= xb; x++) {
            const float dx = x + .5f - cx, dy = y + .5f - q->y, in = one(R + .5f - sqrtf(dx * dx + dy * dy)); if (in <= 0) continue;
            uint16_t *o = &out[(y - y1) * stride + x - x1]; const float px = dx - q->lx * STY_FACE_LOOK * R, py = dy - q->ly * STY_FACE_LOOK * R, pu = one(STY_FACE_PUPIL * R + .5f - sqrtf(px * px + py * py));
            uint16_t c = blend(ink, own, (uint32_t)(32 * pu + .5f));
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
    w->w = width + 2; w->h = lv_font_get_line_height(font); w->a = heap_caps_calloc(1, (size_t)w->w * w->h, MALLOC_CAP_SPIRAM); if (!w->a || !width) { heap_caps_free(w->a); w->a = NULL; return false; }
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
