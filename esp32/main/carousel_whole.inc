/* carousel_whole.inc: how the carousel is drawn on a chip without points in its sums and without outside memory (carousel.c includes it). The same look as lay() beside it:
   tests/host/carousel holds the two against each other. An item is kept with 4 bits a pixel, as its letters have no more than 16 shades, and without its empty rows; and of a wheel
   of words only as much is kept of each row as has a word on it. Before, three wheels of words took more memory than there is. */
#include "whole.h"
enum { NEAR = 24 };                                          /* angles: in 2 to the -24 */
static struct { int r; fix *size, *ink, *pic; int32_t *edge; } turn_;   /* for each row of a drum of radius r: how big and how dark an item is there, ink a word and pic a picture; edge: the angle of its upper side */
static bool turn_of(int r) {
    if (turn_.r == r) return true; heap_caps_free(turn_.size); turn_.r = 0; const int A = 2 * r; turn_.size = heap_caps_malloc((4 * A + 1) * sizeof(fix), OUTSIDE_MEM); if (!turn_.size) return false;
    turn_.ink = turn_.size + A; turn_.pic = turn_.ink + A; turn_.edge = turn_.pic + A; turn_.r = r;
    for (int p = 0; p < A; p++) { const float a = asinf((p + 0.5f) / r - 1); turn_.size[p] = fix_of(size_at(a)); turn_.ink[p] = fix_of(ink_at(a, false)); turn_.pic[p] = fix_of(ink_at(a, true)); }
    for (int p = 0; p <= A; p++) turn_.edge[p] = (int32_t)lrintf(asinf(LV_CLAMP(-1.0f, p / (float)r - 1, 1.0f)) * (1 << NEAR));
    return true;
}
/* An item's shades, w times h, one after the other from the row they were drawn in: kept small if that loses nothing */
static bool face_pack(face *f, const uint16_t *b) {
    const int w = f->w, h = f->h; uint8_t of[64]; memset(of, 255, sizeof of); int n = 0, top = h, low = -1;
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) { const int v = b[y * w + x] >> 5 & 63; if (v) { if (y < top) top = y; low = y; } if (of[v] == 255) { if (n < 16) f->shade[n] = (uint8_t)(v * 255 / 63); of[v] = (uint8_t)n++; } }
    if (low < top) { top = 0; low = 0; }
    f->top = top; f->rows = low - top + 1; f->small = n <= 16; const int line = f->small ? (w + 1) / 2 : w; f->px = heap_caps_calloc(f->rows, line, OUTSIDE_MEM); if (!f->px) return false;
    for (int y = 0; y < f->rows; y++) for (int x = 0; x < w; x++) { const int v = b[(y + top) * w + x] >> 5 & 63; if (f->small) f->px[y * line + x / 2] |= of[v] << (x & 1) * 4; else f->px[y * line + x] = (uint8_t)(v * 255 / 63); }
    return true;
}
static uint32_t line_[340 + 1];                              /* the part of the flat item under a row, and then its sum up to each place */
static void FAST_CODE under(const face *f, bool up, int n, uint32_t w, int wid) {   /* w of the item's row n, or column, comes to line_ */
    const int line = f->small ? (f->w + 1) / 2 : f->w;
    if (up) {
        if (n < f->top || n >= f->top + f->rows) return; const uint8_t *g = f->px + (n - f->top) * line;
        if (f->small) { uint32_t s[16]; for (int k = 0; k < 16; k++) s[k] = w * f->shade[k]; int m = 0; for (; m + 1 < wid; m += 2, g++) { line_[m] += s[*g & 15]; line_[m + 1] += s[*g >> 4]; } if (m < wid) line_[m] += s[*g & 15]; }
        else for (int m = 0; m < wid; m++) line_[m] += w * g[m];
    } else for (int m = 0; m < f->rows; m++) { const uint8_t *g = f->px + m * line; line_[f->top + m] += w * (f->small ? f->shade[g[n / 2] >> (n & 1) * 4 & 15] : g[n]); }
}
typedef struct { const face *f; int p, e, half; float a0, fit, small; } laid;   /* an item on its way onto the wheel: its rows, and half of its widest one */
static bool lay_at(const wheel *q, const face *f, float deg, laid *t) {   /* the first half of lay() */
    const bool up = q->c.up; const int r = q->r, len = up ? f->h : f->w, wid = up ? f->w : f->h, X = up ? q->w : q->h; const float a0 = deg * 0.0174533f;
    float fit = LV_MIN(q->z, (r * q->step * 0.0174533f - 5 * q->z) * 1.1f / (len * f->full)); if (up) fit = LV_MIN(fit, q->c.wide / (wid * f->full)); fit *= f->full;
    const float small = fit * size_at(a0), reach = len / 2.0f * small / r, end = STY_CAR_SEEN_DEG * 0.0174533f, from = LV_MAX(-end, a0 - reach), to = LV_MIN(end, a0 + reach); if (from >= to) return false;
    const int p = LV_MAX(0, (int)floorf(r + r * sinf(from))), e = LV_MIN(2 * r, (int)ceilf(r + r * sinf(to))); const float most = p <= r && e >= r ? fit : fit * LV_MAX(size_at(from), size_at(to));
    *t = (laid){ f, p, e, LV_MIN(X / 2, (int)(wid / 2 * most) + 3), a0, fit, small }; return true;
}
static void FAST_CODE lay_down(wheel *q, const laid *t) {
    const face *f = t->f; const bool up = q->c.up; const int len = up ? f->h : f->w, wid = up ? f->w : f->h, X = up ? q->w : q->h; const fix fit = fix_of(t->fit), L = len << 16, W = wid << 16, mid = (wid / 2) << 16;
    const int32_t a0 = (int32_t)lrintf(t->a0 * (1 << NEAR)); const int64_t per = (int64_t)(q->r / t->small * 65536 + .5f);
    for (int p = t->p; p < t->e; p++) {
        const fix z = fmul(fit, turn_.size[p]), dark = (f->pic ? turn_.pic : turn_.ink)[p]; if (z <= 0) continue;
        fix c0 = (fix)(((turn_.edge[p] - a0) * per) >> NEAR) + L / 2, c1 = (fix)(((turn_.edge[p + 1] - a0) * per) >> NEAR) + L / 2; c0 = LV_MAX(0, c0); c1 = LV_MIN(L, c1); if (c1 - c0 < 3277) continue;
        const int half = LV_MIN(X / 2, (int)(((int64_t)(wid / 2) * z) >> 16) + 2); memset(line_, 0, (wid + 1) * sizeof *line_);
        for (int n = c0 >> 16; n << 16 < c1; n++) under(f, up, n, (uint32_t)(LV_MIN(c1, (n + 1) << 16) - LV_MAX(c0, n << 16)), wid);
        const uint32_t much = (uint32_t)(((uint64_t)dark << 16) / (uint32_t)(c1 - c0)); uint32_t sum = 0; for (int m = 0; m <= wid; m++) { const uint32_t v = (uint32_t)(((uint64_t)line_[m] * much) >> 20); line_[m] = sum; sum += v; }   /* 255 in it is 255 times 4096 */
        #define UPTO(v) (line_[(v) >> 16] + (uint32_t)(((uint64_t)(line_[((v) >> 16) + 1] - line_[(v) >> 16]) * ((v) & 65535)) >> 16))
        const fix each = (fix)(((int64_t)FIX1 << 16) / z); const int next = up ? 1 : q->w; uint8_t *o = q->px + (up ? q->row[p] + q->half[p] - half : (X / 2 - half) * q->w + p);
        fix v1 = mid - half * each; uint32_t s1 = v1 <= 0 ? 0 : UPTO(v1);
        for (int x = -half; x < half; x++, o += next) {
            const fix v0 = v1; const uint32_t s0 = s1; v1 += each; if (v1 <= 0) continue; if (v0 >= W) break;
            s1 = v1 >= W ? line_[wid] : UPTO(v1); if (s1 == s0) continue;
            const uint32_t d = s1 - s0, c = v0 >= 0 && v1 <= W ? (uint32_t)(((uint64_t)d * z) >> 16) : (uint32_t)(((uint64_t)d << 16) / (uint32_t)(LV_MIN(v1, W) - LV_MAX(v0, 0))), i = (c + 64) >> 12; if (i > *o) *o = (uint8_t)LV_MIN(255, i);
        }
        #undef UPTO
    }
}
static bool rows_for(wheel *q, const laid *t, int n) {        /* room for the rows with something on them */
    memset(q->half, 0, q->h); for (int k = 0; k < n; k++) for (int p = t[k].p; p < t[k].e; p++) if (t[k].half > q->half[p]) q->half[p] = (uint8_t)t[k].half;
    uint32_t all = 0; for (int p = 0; p < q->h; p++) { q->row[p] = (uint16_t)all; all += 2 * q->half[p]; }
    if (all > q->room) { heap_caps_free(q->px); q->room = 0; const uint32_t some = (all + all / 4 + 1023) & ~1023u;   /* seldom anew while it turns */
        q->px = heap_caps_malloc(some, OUTSIDE_MEM); if (!q->px) return false; q->room = some; }
    if (all) memset(q->px, 0, all); return true;
}
/* LVGL makes a second copy of a picture like this each time it draws it. There is no room for that, so its ink goes on the page from here. */
static void ink_on(lv_event_t *e) {
    const wheel *q = lv_event_get_user_data(e); lv_obj_t *o = lv_event_get_target(e); lv_layer_t *l = lv_event_get_layer(e); if (!q->px || l->color_format != LV_COLOR_FORMAT_RGB565) return;
    lv_area_t a; lv_obj_get_coords(o, &a); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const uint16_t k = lv_color_to_u16(lv_obj_get_style_image_recolor(o, 0)); const int stride = l->draw_buf->header.stride / 2; const uint32_t opa = lv_obj_get_style_opa_recursive(o, 0) + 1;
    for (int y = LV_MAX(c->y1, a.y1); y <= LV_MIN(c->y2, a.y2); y++) {
        const int p = y - a.y1, half = q->half ? q->half[p] : 0, at = a.x1 + (q->half ? q->w / 2 - half : 0); uint16_t *px = (uint16_t *)l->draw_buf->data + (y - b->y1) * stride - b->x1; const uint8_t *m = q->px + (q->half ? q->row[p] : p * q->w) - at;
        for (int x = LV_MAX(c->x1, at); x <= LV_MIN(c->x2, q->half ? at + 2 * half - 1 : a.x2); x++) { const uint32_t v = m[x] * opa >> 8; if (v > 2) px[x] = v > 252 ? k : lv_color_16_16_mix(k, px[x], (uint8_t)v); }
    }
}
