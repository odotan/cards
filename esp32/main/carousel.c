/* carousel.c: see carousel.h. What is on it lies on the round surface of a drum (Shaded numbers, no drum drawn): each column of a number, or row of a word, is as big and
   as dark as shared/styles.js carousel says for its angle, so the outer side of a number is smaller. */
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "carousel.h"
#include "signs.h"
#include "memzero.h"
#include "esp_heap_caps.h"
#include "boards.h"
#include "styles_defaults.h"
#ifndef WHOLE
#define WHOLE (!ROOMY)                                      /* drawn in whole numbers, and kept small: carousel_whole.inc */
#endif
#define FACE_H 34                                           /* the writing's height, flat */
#define BIG_H 48                                            /* the same, for a wheel with bigger numbers */
#define FACES 20
__attribute__((weak)) void ui_spare(void);                  /* the ready pictures of the circles give their memory back */
static void *ui_room(size_t n) { void *p = heap_caps_malloc(n, OUTSIDE_MEM); if (!p && ui_spare) { ui_spare(); p = heap_caps_malloc(n, OUTSIDE_MEM); } return p; }   /* outside memory for a list: when there is none, what is only kept to be quick goes first */
#define TEXT 80                                              /* room for a word, in bytes: a letter of another script takes two */
#define ACROSS 44                                           /* side by side: this high */
typedef struct { char t[TEXT]; bool big; const void *pic; int w, h; float full; uint8_t *px; uint32_t used;
#if WHOLE
    int top, rows; bool small; uint8_t shade[16];           /* the rows with something on them; small: 4 bits a pixel, each one of these shades */
#endif
} face;   /* an item, flat: how much of each pixel it covers; full: its size in front, against that */
static face faces[FACES]; static uint32_t face_n;
typedef struct { carousel c; float said, z, like, mag, others; int r, finger; float step; int at, off, last, moved, first, side; float rest; uint8_t *px; int w, h; lv_obj_t *cv; float pos, v; uint32_t t; bool held, lost, soft_old; uint8_t *half_px, *quarter_px; /* soft: px at half and at a quarter of its size, blurred; soft_old: px changed since */ lv_timer_t *run, *nudge; uint32_t n0; bool nudged;
#if WHOLE
    uint16_t *row; uint8_t *half; uint32_t room;            /* up: where each row starts in px, and half of how wide it is; room: how much there is */
#endif
} wheel;

void carousel_forget(void) { for (int i = 0; i < FACES; i++) if (faces[i].t[0]) { if (faces[i].px && !WHOLE) memzero(faces[i].px, faces[i].w * faces[i].h); memzero(faces[i].t, sizeof faces[i].t); faces[i].used = 0; } }   /* the words that were on one: they are drawn anew */
#define BIG(q) (!WHOLE && ((q)->z * (q)->mag > 1.2f || (q)->c.mag > 1))
static float size_at(float a) { return 1 - (1 - STY_CAR_END_SIZE) * powf(LV_MIN(1.0f, fabsf(a) * 57.29578f / STY_CAR_SEEN_DEG), STY_CAR_SIZE_CURVE); }
static float ink_at(float a, bool pic, bool many) {                    /* less and less from the middle on, and down to nothing at the sides */
    const float shade = many ? STY_CAR_MANY_SHADE : STY_CAR_SHADE, deep = many ? STY_CAR_MANY_DEEP : STY_CAR_DEEP, m = LV_CLAMP(0.0f, (fabsf(sinf(a)) / sinf(STY_CAR_SEEN_DEG * 0.0174533f) - 1 + deep) / deep, 1.0f); return powf(LV_MAX(0.0f, cosf(a)), pic ? STY_CAR_SHADE_PIC : shade) * powf(1 - m, 1 + 4 * deep * deep + shade / 6);
}
static float word_of(const wheel *q, const char *t) { return q->c.word > 0 && t[0] && !(t[0] >= '0' && t[0] <= '9') ? q->c.word : 1; }   /* a word among numbers is smaller */
static float fit_of(const wheel *q, const face *f) { return f->full * LV_MIN(q->z * word_of(q, f->t), q->c.up ? (q->c.wide - (q->c.band ? 24 : 0)) / (f->w * f->full) : STY_CAR_ROOM * q->z / (f->w * f->full)); }   /* one too long for its place is a little smaller */
#if WHOLE
#include "carousel_whole.inc"
#endif
static face *face_room(int w, int h) {                      /* the one longest unused, made to fit */
    face *f = &faces[0]; for (int i = 1; i < FACES; i++) if (faces[i].used < f->used) f = &faces[i];
    if (WHOLE || !f->px || f->w * f->h != w * h) { heap_caps_free(f->px); f->px = WHOLE ? NULL : ui_room(w * h); }
    f->w = w; f->h = h; f->t[0] = 0; f->pic = NULL; f->used = 0; return WHOLE || f->px ? f : NULL;
}
static int box_wide;                                        /* how wide an item with a check mark is, flat */
static bool more_letters(const char *t) { for (; *t; t++) if ((uint8_t)*t > 0x7F && (uint8_t)*t < 0xEA) return true; return false; }   /* those of other languages are there up to 28 px; from 0xEA on it is a sign */
static const face *face_of(const char *t, const lv_image_dsc_t *pic, bool big) {   /* big: its letters are of 40 px, not of 28 */
    for (int i = 0; i < FACES; i++) if (faces[i].px && faces[i].used && (pic ? faces[i].pic == pic : !faces[i].pic && faces[i].big == big && !strcmp(faces[i].t, t))) { faces[i].used = ++face_n; return &faces[i]; }
    if (pic) {
        face *f = face_room(pic->header.w, pic->header.h); if (!f) return NULL;
        if (!f->px && !(f->px = ui_room(f->w * f->h))) return NULL;
        #if WHOLE
        f->top = 0; f->rows = f->h; f->small = false;
        #endif
        for (int y = 0; y < f->h; y++) memcpy(f->px + y * f->w, pic->data + y * pic->header.stride, f->w);
        f->pic = pic; f->full = STY_CAR_PIC / (float)f->h; f->used = ++face_n; return f;
    }
    const char *const key = t; const bool fixed = t[0] == CAROUSEL_FIXED; const int box = fixed ? CAROUSEL_CHOSEN : t[0] >= CAROUSEL_BOX && t[0] <= CAROUSEL_BOX + CAROUSEL_CHOSEN ? t[0] - CAROUSEL_BOX : -1; const float go = box < 3 ? LV_MAX(0, box) / 3.0f : box == CAROUSEL_CHOSEN ? 1 : 1 + (box - 2) / 11.0f; const bool side_l = t[0] == CAROUSEL_LEFT, side_r = t[0] == CAROUSEL_RIGHT, edge = side_l || side_r; if (box >= 0 || edge) { t++; big = false; }
    lv_point_t sz; const lv_font_t *font = big ? &lv_font_montserrat_40 : &lv_font_montserrat_28; const int H = big ? BIG_H : FACE_H; const bool asked = big; lv_text_get_size(&sz, t, font, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); if (big && (sz.x > 340 || more_letters(t))) { big = false; lv_text_get_size(&sz, t, font = &lv_font_montserrat_28, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); } const bool lengthy = !big && sz.x > (edge && box_wide ? box_wide : 340); if (lengthy) lv_text_get_size(&sz, t, font = &lv_font_montserrat_20, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    const float side = 28 * STY_LIVE_PARTS_MARK; const int in = box < 0 ? 0 : (int)(side * 1.45f), w = LV_CLAMP(1, box < 0 && !edge ? sz.x : box_wide, 340); face *f = face_room(w, H); if (!f) return NULL;
    uint16_t *b = ui_room(w * H * 2); if (!b) return NULL; memset(b, 0, w * H * 2);
    static lv_draw_buf_t db; lv_draw_buf_init(&db, w, H, LV_COLOR_FORMAT_RGB565, w * 2, b, w * H * 2);
    lv_obj_t *cv = lv_canvas_create(lv_layer_top()); lv_obj_add_flag(cv, LV_OBJ_FLAG_HIDDEN); lv_canvas_set_draw_buf(cv, &db);
    lv_layer_t la; lv_canvas_init_layer(cv, &la); lv_draw_label_dsc_t d; lv_draw_label_dsc_init(&d); d.color = lv_color_white(); d.font = font; d.text = t; d.align = side_r ? LV_TEXT_ALIGN_RIGHT : LV_TEXT_ALIGN_LEFT;
    lv_area_t ar = { in, (H - sz.y) / 2, w - 1, (H - sz.y) / 2 + sz.y - 1 }; if (box >= 0) d.opa = (lv_opa_t)(255 * (STY_CHECK_NAME + (1 - STY_CHECK_NAME) * LV_MIN(1.0f, go)));
    lv_draw_label(&la, &d, &ar); lv_canvas_finish_layer(cv, &la); if (box >= 0) { lv_canvas_init_layer(cv, &la); mark_draw(&la, side * .62f, H / 2.0f, side, go, lv_color_white(), fixed ? (lv_opa_t)(255 * STY_CHECK_FIXED) : 255); lv_canvas_finish_layer(cv, &la); } lv_obj_delete(cv);
    #if WHOLE
    const bool kept = face_pack(f, b); heap_caps_free(b); if (!kept) return NULL;
    #else
    for (int i = 0; i < w * H; i++) f->px[i] = (uint8_t)(((b[i] >> 5) & 63) * 255 / 63);
    heap_caps_free(b);
    #endif
    snprintf(f->t, sizeof f->t, "%s", key); f->full = big ? 28 / 40.0f : lengthy && !edge ? 1.4f : 1; f->big = asked; f->used = ++face_n; return f;
}
#if !WHOLE
static float dim_now = 1, mag_now = 1;
static void lay(wheel *q, const face *f, float deg) {       /* one item on it, turned deg from the front. Along the drum it is squeezed by the turn, across it only by its size there */
    const bool up = q->c.up; const int r = q->r, len = up ? f->h : f->w, wid = up ? f->w : f->h, A = 2 * r, X = up ? q->w : q->h; const float a0 = deg * 0.0174533f;
    const float fit = fit_of(q, f) * mag_now, small = fit * size_at(a0 * q->like), reach = len / 2.0f * small / r, end = STY_CAR_SEEN_DEG * 0.0174533f, from = LV_MAX(-end, a0 - reach), to = LV_MIN(end, a0 + reach); if (from >= to) return;
    const int e = LV_MIN(A, (int)ceilf(r + r * sinf(to)));
    for (int p = LV_MAX(0, (int)floorf(r + r * sinf(from))); p < e; p++) {
        const float a = asinf((p + 0.5f) / r - 1), z = fit * size_at(a * q->like), dark = dim_now * ink_at(a * q->like, f->pic != NULL, q->c.five || q->c.tall || q->c.high);
        float c0 = (asinf(LV_MAX(-1.0f, p / (float)r - 1)) - a0) * r / small + len / 2.0f, c1 = (asinf(LV_MIN(1.0f, (p + 1) / (float)r - 1)) - a0) * r / small + len / 2.0f; c0 = LV_MAX(0.0f, c0); c1 = LV_MIN((float)len, c1); if (c1 - c0 < 0.05f) continue;
        const int half = LV_MIN(X / 2, (int)(wid / 2 * z) + 2), n0 = (int)c0; float line[340], all = 0; memset(line, 0, wid * sizeof line[0]);   /* the part of the flat item under this row, all of it at once: what is under one pixel is then a part of that */
        for (int n = n0; n < c1; n++) {
            const float w = LV_MIN(c1, n + 1.0f) - LV_MAX(c0, (float)n); all += w; if (up) { const uint8_t *g = f->px + n * f->w; for (int m = 0; m < wid; m++) line[m] += w * g[m]; } else { const uint8_t *g = f->px + n; for (int m = 0; m < wid; m++) line[m] += w * g[m * f->w]; }
        }
        const float much = dark / all, each = 1 / z; uint8_t *o = q->px + (up ? p * q->w + X / 2 - half : (X / 2 - half) * q->w + p); const int next = up ? 1 : q->w;
        for (int x = -half; x < half; x++, o += next) {
            float v0 = x * each + wid / 2, v1 = v0 + each; if (v1 <= 0 || v0 >= wid) continue; v0 = LV_MAX(0.0f, v0); v1 = LV_MIN((float)wid, v1);
            const int m0 = (int)v0, m1 = (int)v1; float sum; if (m0 == m1) sum = (v1 - v0) * line[m0]; else { sum = (m0 + 1 - v0) * line[m0]; for (int m = m0 + 1; m < m1; m++) sum += line[m]; if (m1 < wid) sum += (v1 - m1) * line[m1]; }
            const int c = (int)(sum / (v1 - v0) * much); if (c > *o) *o = (uint8_t)LV_MIN(255, c);
        }
    }
}
#endif
#if !WHOLE
/* Blurred toward the sides of the glass. What is on it is kept at half and at a quarter of its size too, each a little smeared, and every pixel is mixed from the two of the three that are nearest to how blurred it has to be where it stands now.
   So a list that slides sideways gets blurred on its way with nothing drawn anew, and the two small ones take a third of the room of the sharp one. They are made only once it stands to the side */
static void smear(uint8_t *p, int w, int h) {               /* 1 2 1, along and then down */
    for (int y = 0; y < h; y++) { uint8_t *o = p + y * w; int a = 0, b = o[0]; for (int x = 0; x < w; x++) { const int c = x + 1 < w ? o[x + 1] : 0; o[x] = (uint8_t)((a + 2 * b + c + 2) >> 2); a = b; b = c; } }
    for (int x = 0; x < w; x++) { uint8_t *o = p + x; int a = 0, b = o[0]; for (int y = 0; y < h; y++) { const int c = y + 1 < h ? o[(y + 1) * w] : 0; o[y * w] = (uint8_t)((a + 2 * b + c + 2) >> 2); a = b; b = c; } }
}
static void half_of(const uint8_t *s, int w, int h, uint8_t *d) { const int W = w / 2, H = h / 2; for (int y = 0; y < H; y++) { const uint8_t *a = s + 2 * y * w, *b = a + w; for (int x = 0; x < W; x++, a += 2, b += 2) *d++ = (uint8_t)((a[0] + a[1] + b[0] + b[1] + 2) >> 2); } }
static bool soft_ready(wheel *q) {
    const int W = q->w / 2, H = q->h / 2, w = W / 2, h = H / 2; if (!q->half_px && !(q->half_px = ui_room(W * H + w * h))) return false; q->quarter_px = q->half_px + W * H; if (!q->soft_old) return true;
    half_of(q->px, q->w, q->h, q->half_px); half_of(q->half_px, W, H, q->quarter_px); smear(q->half_px, W, H); smear(q->quarter_px, w, h); smear(q->quarter_px, w, h); q->soft_old = false; return true;
}
static void row_of(const uint8_t *s, int w, int h, int y, int by, uint8_t *o) {   /* one row of a small one, between its own two rows, for row y of the glass's size */
    const int at = 2 * y + 1 - by, i = at < 0 ? 0 : at / (2 * by), k = at < 0 ? 0 : at % (2 * by); const uint8_t *a = s + LV_MIN(i, h - 1) * w, *b = s + LV_MIN(i + 1, h - 1) * w; for (int x = 0; x < w; x++) o[x] = (uint8_t)((a[x] * (2 * by - k) + b[x] * k) / (2 * by)); o[w] = 0;
}
static void soft_ink(lv_event_t *e) {
    static const uint8_t D[16] = { 0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5 }; wheel *q = lv_event_get_user_data(e); lv_layer_t *l = lv_event_get_layer(e); if (l->color_format != LV_COLOR_FORMAT_RGB565 || !q->px) return;
    lv_area_t a; lv_obj_get_coords(q->cv, &a); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; const int stride = l->draw_buf->header.stride / 2, x1 = LV_MAX(c->x1, a.x1), x2 = LV_MIN(c->x2, a.x2), W = q->w / 2, w = W / 2; if (x1 > x2) return;
    const float R = lv_display_get_horizontal_resolution(NULL) / 2.0f; const bool soft = LV_ABS(a.x1 + q->w / 2 - (int)R) > 3 && soft_ready(q); uint16_t much[q->w]; for (int x = x1; x <= x2; x++) much[x - a.x1] = soft ? (uint16_t)(256 * LV_CLAMP(0.0f, (fabsf(x + .5f - R) / R - q->c.soft[0]) / (q->c.soft[1] - q->c.soft[0]), 1.0f)) : 0;
    const uint16_t own = lv_color_to_u16(q->c.ink); const int ir = own >> 11, ig = own >> 5 & 63, ib = own & 31; uint8_t half[W + 1], quarter[w + 1];
    for (int y = LV_MAX(c->y1, a.y1); y <= LV_MIN(c->y2, a.y2); y++) {
        const int r = y - a.y1; const uint8_t *const s = q->px + r * q->w; uint16_t *const d = (uint16_t *)l->draw_buf->data + (y - b->y1) * stride - b->x1; if (soft) { row_of(q->half_px, W, q->h / 2, r, 2, half); row_of(q->quarter_px, w, q->h / 4, r, 4, quarter); }
        for (int x = x1; x <= x2; x++) {
            const int i = x - a.x1, m = much[i]; int v = s[i];
            if (m) {
                const int h2 = LV_MAX(0, 2 * i - 1), h4 = LV_MAX(0, 2 * i - 3), i2 = LV_MIN(h2 / 4, W - 1), i4 = LV_MIN(h4 / 8, w - 1), v2 = half[i2] + (half[i2 + 1] - half[i2]) * (h2 % 4) / 4;
                if (m <= 128) v += (v2 - v) * m / 128; else v = v2 + (quarter[i4] + (quarter[i4 + 1] - quarter[i4]) * (h4 % 8) / 8 - v2) * (m - 128) / 128;
            }
            if (v < 2) continue; v += v >> 7; const int was = d[x], wr = was >> 11, wg = was >> 5 & 63, wb = was & 31, dot = D[(y & 3) * 4 + (x & 3)] * 16 + 8;   /* each of the three colors by itself and dotted: faint ink would get a tint of green */
            d[x] = (uint16_t)((wr * 256 + (ir - wr) * v + dot) >> 8 << 11 | (wg * 256 + (ig - wg) * v + dot) >> 8 << 5 | (wb * 256 + (ib - wb) * v + dot) >> 8);
        }
    }
}
#endif
static int step(const wheel *q, int i, int d) { i += d; if (q->c.loop) return (i % q->c.n + q->c.n) % q->c.n; return LV_CLAMP(0, i, q->c.n - 1); }
static void line_of(const char *s, int i, char *b, size_t size) {
    while (i-- > 0 && s) { s = strchr(s, '\n'); if (s) s++; }
    size_t n = s ? strcspn(s, "\n") : 0; if (n >= size) n = size - 1; if (n) memcpy(b, s, n); b[n] = 0;
}
static const lv_image_dsc_t *item_of(const wheel *q, int i, char *b, size_t size) { const lv_image_dsc_t *pic = NULL; b[0] = 0; i = step(q, i, 0); if (q->c.lines) line_of(q->c.lines, i, b, size); else q->c.item(q->c.ctx, i, b, size, &pic); return pic; }
static float long_of(const wheel *q, int i) {               /* how long an item in front is, before the wheel's own size */
    char b[TEXT]; const lv_image_dsc_t *pic = item_of(q, i, b, sizeof b); if (pic) return LV_MIN(STY_CAR_ROOM, pic->header.w * STY_CAR_PIC / (float)pic->header.h);
    lv_point_t sz; lv_text_get_size(&sz, b, &lv_font_montserrat_28, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return LV_MIN(STY_CAR_ROOM, sz.x * word_of(q, b));
}
/* apart: two beside each other that would touch stand further apart: how far that moves item i, which may be before 0 or past the last; tight: whether by pixels more go back over the first or on past the last, where a wheel gives only a little */
static float apart(const wheel *q, int i) {
    if (q->c.up || q->c.bare) return 0; const int n = q->c.n; const float p = q->at - q->off / (float)q->finger, lo = LV_MIN(i, p), hi = LV_MAX(i, p); float a = 0;
    for (int b = (int)floorf(lo); b < hi; b++) {
        if (!q->c.loop && (b < 0 || b >= n - 1)) continue; const float more = LV_MAX(0.0f, ((long_of(q, b) + long_of(q, b + 1)) / 2 + STY_CAR_GAP) * 57.29578f / STY_CAR_R - q->step);
        a += more * LV_MAX(0.0f, LV_MIN(b + 1, hi) - LV_MAX(b, lo));
    }
    return i < p ? -a : a;
}
static float nearer(const wheel *q, const face *f, float by) {   /* a narrow one beside the one in front, by items away, stands closer: so many degrees */
    if (q->c.five || q->c.tall || q->c.high) return 0; const float len = q->c.up ? f->pic ? f->h * f->full : STY_CAR_EVEN_H : LV_MIN(STY_CAR_ROOM, f->w * f->full * word_of(q, f->t));
    return LV_CLAMP(-1.0f, by, 1.0f) * LV_MAX(0.0f, STY_CAR_EVEN - len) / 2 * size_at(q->step * 0.0174533f) * 57.29578f / STY_CAR_R;
}
static bool tight(const wheel *q, int by) { const int o = q->off + by; return !q->c.loop && q->c.n && LV_ABS(o) > LV_ABS(q->off) && q->at == (o > 0 ? 0 : q->c.n - 1); }
/* stands: the face of the one k items after the one in front, NULL where there is none; by: how far it is from the front, in items; deg: where it is drawn, in degrees from the front of the drum. under: the one drawn nearest to a finger at x from the wheel's middle, in items from the one in front, wherever the wheel stands just now; false: it is on none of them. As in js/carousel.js */
static const face *stands(const wheel *q, int k, float *by, float *deg) {
    if (!q->c.n || (!q->c.loop && (q->at + k < 0 || q->at + k >= q->c.n))) return NULL;   /* nothing past the ends */
    char b[TEXT]; const lv_image_dsc_t *const pic = item_of(q, q->at + k, b, sizeof b); box_wide = q->c.up ? (int)(q->c.wide / q->z) : 0; const face *const f = pic || b[0] ? face_of(b, pic, BIG(q)) : NULL; if (!f) return NULL;
    *by = k + q->off / (float)q->finger; *deg = *by * q->step + apart(q, q->at + k) - nearer(q, f, *by); return f;
}
static int most_of(const wheel *q) { return q->c.high ? 6 : q->c.five || q->c.tall ? 4 : 2; }
static int middle_of(const wheel *q) { return (int)lrintf(q->off / (float)q->finger); }   /* on its way over several items, those around the front are others than those around at */
static bool under(const wheel *q, int x, int *k) {
    const float at = asinf(LV_CLAMP(-1.0f, x / (float)q->r, 1.0f)) * 57.29578f; float far = 1e9f; *k = 0; const int c = middle_of(q);
    for (int i = -most_of(q) - c; i <= most_of(q) - c; i++) {
        float by, deg; const face *const f = stands(q, i, &by, &deg); if (!f || fabsf(deg) >= STY_CAR_SEEN_DEG) continue;
        const float half = q->c.up ? 0 : f->w / 2.0f * fit_of(q, f) * size_at(deg * 0.0174533f * q->like) / q->r * 57.29578f, away = LV_MAX(0.0f, fabsf(deg - at) - half); if (away < far) { far = away; *k = i; }
    }
    return far <= q->step;
}
static void paint(wheel *q) {
    if (q->c.rolls && q->said != q->at - q->off / (float)q->finger) { q->said = q->at - q->off / (float)q->finger; q->c.rolls(q->c.ctx, q->said); }
    #if WHOLE
    laid t[12]; int n = 0; if (!q->cv || !turn_of(q->r, q->like)) return;
    #else
    if (!q->px) return;
    memset(q->px, 0, q->w * q->h);                          /* how much ink is on each pixel; the canvas gives it its colour */
    #endif
    const int most = most_of(q), c = middle_of(q);
    for (int k = -most - c; k <= most - c; k++) {
        float by, deg; const face *const f = stands(q, k, &by, &deg); if (!f) continue;
        if (fabsf(deg) >= STY_CAR_SEEN_DEG) continue;
        #if WHOLE
        if (n < 12 && lay_at(q, f, deg, &t[n])) n++;
    }
    if (q->half) { if (!rows_for(q, t, n)) return; } else if (!q->px) return; else memset(q->px, 0, q->w * q->h);
    for (int k = 0; k < n; k++) lay_down(q, &t[k]);
        #else
        { const float far = fabsf(by), u = LV_MIN(1.0f, far); dim_now = q->c.beside > 0 ? 1 + (q->c.beside - 1) * u * u * (3 - 2 * u) - .02f * LV_MAX(0.0f, far - 1) : 1; mag_now = 1 + (1 / (q->c.mag > 0 ? q->c.mag : STY_CAR_MAG) - 1) * u * u * (3 - 2 * u); dim_now *= 1 + (q->others - 1) * u; mag_now *= q->mag; } lay(q, f, deg); dim_now = mag_now = 1;
    }
        #endif
    q->soft_old = true; lv_obj_invalidate(q->cv);
}
static void pull(wheel *q, int by) {                        /* by pixels: each whole item it passes comes to the front */
    q->off += by;
    while (q->off <= -q->finger / 2) { int n = step(q, q->at, 1); if (n == q->at) { q->off = -q->finger / 2 + 1; q->v = 0; break; } q->at = n; q->off += q->finger; if (q->c.turned) q->c.turned(q->c.ctx, n, false); }
    while (q->off >= q->finger / 2) { int n = step(q, q->at, -1); if (n == q->at) { q->off = q->finger / 2 - 1; q->v = 0; break; } q->at = n; q->off -= q->finger; if (q->c.turned) q->c.turned(q->c.ctx, n, false); }
}
static int tap_of(const wheel *q) { return q->c.tapped ? STY_CAR_TAP_ON : STY_CAR_TAP; }   /* a finger that got no further than that is a tap; on a wheel whose items are there to be tapped it may shift more */
static void stop(wheel *q) { if (q->run) { lv_timer_delete(q->run); q->run = NULL; } if (q->nudge) { lv_timer_delete(q->nudge); q->nudge = NULL; q->off = 0; } q->v = 0; }
static void nudges(lv_timer_t *t) {                         /* once, a while after its page came, it turns a little to the side and back, so that one sees that it turns. As nudged() in js/carousel.js */
    wheel *q = lv_timer_get_user_data(t); if (!q->cv || lv_obj_get_screen(q->cv) != lv_screen_active() || q->c.n < 2 || !q->others) { q->n0 = lv_tick_get(); return; }   /* a list that is filled later waits until it has something to turn */ const float u = (lv_tick_elaps(q->n0) / 1000.0f - STY_CAR_NUDGE_WAIT_S) / STY_CAR_NUDGE_S; if (u <= 0) return;
    if (u >= 1) { q->nudged = true; stop(q); } else q->off = (int)lrintf((q->c.loop || q->at < q->c.n - 1 ? -1 : 1) * STY_CAR_NUDGE_BY * q->finger * sinf(3.14159f * u) * (1.35f - .7f * u)); paint(q);
}
static void leans(wheel *q) { if (!q->nudged && !q->nudge && !q->c.bare && !q->c.five && !q->c.rolls) { q->n0 = lv_tick_get(); q->nudge = lv_timer_create(nudges, 16, q); } }   /* until it has done so once, or a finger has turned it */
static void run(lv_timer_t *t) {                            /* let go, a long list runs on, then eases onto an item */
    wheel *q = lv_timer_get_user_data(t); const float dt = LV_CLAMP(1, lv_tick_elaps(q->t), 50) / 1000.0f; q->t = lv_tick_get();
    if (fabsf(q->v) > STY_CAR_SNAP_SPEED) { q->pos += q->v * dt * q->finger; const int by = (int)q->pos; q->pos -= by; if (tight(q, by)) { q->v = 0; paint(q); return; } q->v *= expf(-STY_CAR_DRAG * dt); pull(q, by); paint(q); return; }
    const float to = q->off * (1 - LV_MIN(1.0f, dt * STY_CAR_SETTLE)); q->off = q->off > 0 ? (int)floorf(to) : (int)ceilf(to);
    if (!q->off) { stop(q); if (q->c.runs && q->c.turned) q->c.turned(q->c.ctx, q->at, true); }
    paint(q);
}
static bool low_hold, low_has; static lv_point_t low_at;   /* this finger came from the bottom edge; a wheel lies under it */
void carousel_low(bool yes) { low_hold = yes; low_has = false; }
bool carousel_held_low(void) { return low_hold && low_has; }
static void touched(lv_obj_t *o, wheel *q, lv_event_code_t c, lv_point_t p) {
    if (low_hold && c == LV_EVENT_PRESSED) { low_has = true; low_at = p; }
    const int at = q->c.along ? (int)lrintf(q->c.along(q->c.ctx, c == LV_EVENT_PRESSED)) : q->c.up ? p.y : p.x;
    q->held = c == LV_EVENT_PRESSED || c == LV_EVENT_PRESSING;
    if (c == LV_EVENT_PRESSED) { q->nudged = true; q->lost = q->run && fabsf(q->v) > STY_CAR_SNAP_SPEED; stop(q); q->last = q->first = at; q->side = p.x; q->moved = 0; q->t = lv_tick_get(); return; }   /* lost: this touch stopped it as it ran on, so it is no tap */
    if (low_hold && c != LV_EVENT_PRESSED) { if (hypotf(p.x - low_at.x, p.y - low_at.y) >= STY_CAR_TAP) q->lost = true; if (c == LV_EVENT_PRESSING) return; }   /* nothing of it but a tap is the wheel's */
    if (c == LV_EVENT_PRESSING) {
        int by = at - q->last; if (q->c.up && q->moved < tap_of(q) && LV_ABS(p.x - q->side) > STY_CAR_TAP && LV_ABS(by) < LV_ABS(p.x - q->side)) { q->lost = true; return; }   /* a word's list is also swiped sideways, by its screen: that finger is no tap when it lifts */
        q->last = at; q->moved = LV_MAX(q->moved, LV_ABS(at - q->first));
        const uint32_t ms = lv_tick_elaps(q->t); if (q->c.runs && ms >= 8) { q->v = 0.5f * q->v + 0.5f * by * 1000.0f / ms / q->finger; q->t = lv_tick_get(); }
        if (by && tight(q, by)) { q->rest += by * STY_CAR_END_PULL; by = (int)q->rest; q->rest -= by; } else q->rest = 0;
        pull(q, by); paint(q); return;
    }
    if (q->moved < tap_of(q) && !q->lost && !q->c.along && c == LV_EVENT_RELEASED) {   /* a tap on one at the side brings it in front */
        lv_area_t a; lv_obj_get_coords(o, &a); const int x = q->c.up ? p.y - (a.y1 + a.y2) / 2 : p.x - (a.x1 + a.x2) / 2, was = q->at;
        int by = 0; const bool on = q->c.bare || under(q, x, &by); if (q->c.bare) by = LV_ABS(x) > q->c.side(q->c.ctx) ? x > 0 ? 1 : -1 : 0; else if (!on && q->c.tapped) by = 0;
        if (!by && on && q->c.taps) by = 1;
        q->at = step(q, was, by); if (q->at != was) { if (!q->c.loop) by = q->at - was; q->off = LV_CLAMP(-most_of(q) * q->finger, q->off + by * q->finger, most_of(q) * q->finger); }   /* which it glides to */
        if (q->at != was && q->c.turned) q->c.turned(q->c.ctx, q->at, false); if (q->c.tapped && on) q->c.tapped(q->c.ctx, q->at);
    }
    if (q->c.runs) {
        if (lv_tick_elaps(q->t) > 80 || q->moved < tap_of(q)) q->v = 0;
        q->v = LV_CLAMP(-STY_CAR_FASTEST, q->v, STY_CAR_FASTEST); q->pos = 0; q->t = lv_tick_get(); if (!q->run) q->run = lv_timer_create(run, 16, q);
        return;
    }
    if (q->c.turned) q->c.turned(q->c.ctx, q->at, true);
    if (q->off) { q->v = q->pos = 0; q->t = lv_tick_get(); if (!q->run) q->run = lv_timer_create(run, 16, q); } paint(q);
}
static void touch(lv_event_t *e) { lv_point_t p; lv_indev_get_point(lv_indev_active(), &p); touched(lv_event_get_target(e), lv_event_get_user_data(e), lv_event_get_code(e), p); }
void carousel_touch(lv_obj_t *o, lv_event_code_t c, lv_point_t p) { touched(o, lv_obj_get_user_data(o), c, p); }
static int wheels;                                          /* how many there are now */
static void gone(lv_event_t *e) {
    wheel *q = lv_event_get_user_data(e); stop(q); heap_caps_free(q->px); heap_caps_free(q->half_px);
    #if WHOLE
    heap_caps_free(q->row);
    #endif
    lv_free(q);
    if (!--wheels && !ROOMY) for (int i = 0; i < FACES; i++) { heap_caps_free(faces[i].px); memset(&faces[i], 0, sizeof faces[i]); }   /* with little memory nothing is kept for the next one */
}
static void band(lv_event_t *e) {                           /* the shade behind the one in front: strongest in its middle, down to nothing all round, dithered. It goes away from the names: darker under light ones, lighter under dark ones */
    lv_layer_t *l = lv_event_get_layer(e); if (l->color_format != LV_COLOR_FORMAT_RGB565) return; lv_area_t a; lv_obj_get_coords(lv_event_get_target(e), &a); const lv_area_t *c = &l->_clip_area, *b = &l->buf_area; static const uint8_t D[16] = { 0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5 };
    const bool lights = lv_color_brightness(((wheel *)lv_event_get_user_data(e))->c.ink) < 128; const float mx = (a.x1 + a.x2 + 1) / 2.0f, my = (a.y1 + a.y2 + 1) / 2.0f, hw = (a.x2 - a.x1 + 1) / 2.0f, hh = (a.y2 - a.y1 + 1) / 2.0f; const int w = l->draw_buf->header.stride / 2;
    for (int y = LV_MAX(c->y1, a.y1); y <= LV_MIN(c->y2, a.y2); y++) { const float v = fabsf(y + .5f - my) / hh, fy = (1 - v * v) * (1 - v * v) * (1 - v * v); uint16_t *p = (uint16_t *)l->draw_buf->data + (y - b->y1) * w - b->x1;
        for (int x = LV_MAX(c->x1, a.x1); x <= LV_MIN(c->x2, a.x2); x++) { const float u = LV_CLAMP(0.0f, (1 - fabsf(x + .5f - mx) / hw) / .62f, 1.0f), m = fy * u * u * (3 - 2 * u); if (m <= .004f) continue;
            const float k = .6f * m, d = (D[(y & 3) * 4 + (x & 3)] + .5f) / 16; const uint16_t q = p[x]; float r = q >> 11, g = q >> 5 & 63, z = q & 31; if (lights) { r += (31 - r) * k; g += (63 - g) * k; z += (31 - z) * k; } else { r *= 1 - k; g *= 1 - k; z *= 1 - k; }
            p[x] = (uint16_t)((int)(r + d) << 11 | (int)(g + d) << 5 | (int)(z + d)); } }
}
static bool same_page;
void carousel_same(bool yes) { same_page = yes; }
lv_obj_t *carousel_make(lv_obj_t *parent, int cx, int cy, const carousel *c, int at) {
    wheels++; wheel *q = lv_malloc_zeroed(sizeof *q); q->nudged = same_page; q->mag = q->others = 1; q->c = *c; q->at = at; q->said = at; q->z = c->px ? c->px / 28.0f : 1; q->like = c->tall ? STY_CAR_TALL_LIKE : c->five ? STY_CAR_FIVE_LIKE : 1; q->r = (int)lrintf(q->z * (c->tall ? STY_CAR_TALL_R : c->five ? STY_CAR_FIVE_R : STY_CAR_R)); q->finger = (int)lrintf(q->z * (c->tall ? STY_CAR_TALL_FINGER : c->five ? STY_CAR_FIVE_FINGER : STY_CAR_FINGER)); q->step = c->tall ? STY_CAR_TALL_STEP_DEG : c->five ? STY_CAR_FIVE_STEP_DEG : STY_CAR_STEP_DEG;
    if (c->high) { q->r = c->high / 2; q->step = c->step_deg; q->like = .6f; q->finger = (int)lrintf(q->r * sinf(c->step_deg * .0174533f)); }
    q->w = c->up ? c->wide : 2 * q->r; q->h = c->up ? 2 * q->r : (int)lrintf(ACROSS * LV_MAX(1.0f, q->z));
    #if WHOLE
    if (c->bare) {} else if (c->up) { q->row = heap_caps_calloc(q->h, 3, OUTSIDE_MEM); q->half = q->row ? (uint8_t *)(q->row + q->h) : NULL; } else
    #endif
    if (!c->bare) q->px = ui_room(q->w * q->h);
    lv_obj_t *o = lv_obj_create(parent); const int more = c->up ? 0 : 18;   /* room for a finger beside it */
    lv_obj_remove_style_all(o); lv_obj_set_size(o, q->w + 2 * more, q->h); lv_obj_set_pos(o, cx - q->w / 2 - more, cy - q->h / 2);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_GESTURE_BUBBLE); lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE); lv_obj_set_ext_click_area(o, 2);
    #if WHOLE
    if (q->px || q->half) {
         q->cv = lv_obj_create(o); lv_obj_remove_style_all(q->cv); lv_obj_set_size(q->cv, q->w, q->h); lv_obj_add_event_cb(q->cv, ink_on, LV_EVENT_DRAW_MAIN, q);
    #else
    if (q->px) {
        if (c->soft[1] > 0) { q->cv = lv_obj_create(o); lv_obj_remove_style_all(q->cv); lv_obj_set_size(q->cv, q->w, q->h); lv_obj_add_event_cb(q->cv, soft_ink, LV_EVENT_DRAW_MAIN, q); }
        else { q->cv = lv_canvas_create(o); lv_canvas_set_buffer(q->cv, q->px, q->w, q->h, LV_COLOR_FORMAT_A8); }
    #endif
        lv_obj_set_style_image_recolor(q->cv, q->c.ink, 0); lv_obj_set_pos(q->cv, more, 0); lv_obj_remove_flag(q->cv, LV_OBJ_FLAG_CLICKABLE);
    }
    static const lv_event_code_t on[] = { LV_EVENT_PRESSED, LV_EVENT_PRESSING, LV_EVENT_RELEASED, LV_EVENT_PRESS_LOST };
    for (int k = 0; k < 4; k++) lv_obj_add_event_cb(o, touch, on[k], q);
    lv_obj_add_event_cb(o, gone, LV_EVENT_DELETE, q); lv_obj_set_user_data(o, q);
    if (c->band) { const int h = (int)lrintf(STY_JOIN_BAND * lv_display_get_vertical_resolution(NULL) / 2); lv_obj_t *b = lv_obj_create(o); lv_obj_remove_style_all(b); lv_obj_set_size(b, q->w, h); lv_obj_set_pos(b, 0, (q->h - h) / 2); lv_obj_remove_flag(b, LV_OBJ_FLAG_CLICKABLE); lv_obj_add_event_cb(b, band, LV_EVENT_DRAW_MAIN, q); lv_obj_move_background(b); }
    leans(q);
    paint(q); return o;
}
void carousel_count(lv_obj_t *o, int n, int at) { wheel *q = lv_obj_get_user_data(o); q->c.n = n; if (q->at >= n) { stop(q); q->off = 0; } q->at = LV_CLAMP(0, q->run ? q->at : at, n - 1); paint(q); }
void carousel_set(lv_obj_t *o, int at) { wheel *q = lv_obj_get_user_data(o); if (!q->run) q->at = LV_CLAMP(0, at, q->c.n - 1); paint(q); }
void carousel_fill(lv_obj_t *o, const char *lines, int at) {
    wheel *q = lv_obj_get_user_data(o); stop(q); leans(q); q->off = 0; q->c.lines = lines; q->c.n = lines[0] ? 1 : 0; for (const char *s = lines; *s; s++) q->c.n += *s == '\n'; q->at = LV_CLAMP(0, at, LV_MAX(0, q->c.n - 1)); paint(q);
}
void carousel_go(lv_obj_t *o, float at) {
    wheel *q = lv_obj_get_user_data(o); stop(q); if (q->c.loop) { at = fmodf(at, q->c.n); if (at < -.5f) at += q->c.n; if (at >= q->c.n - .5f) at -= q->c.n; } else at = LV_CLAMP(-.45f, at, q->c.n - .55f); q->at = LV_CLAMP(0, (int)lrintf(at), q->c.n - 1); q->off = (int)lrintf((q->at - at) * q->finger); paint(q);
}
void carousel_roll(lv_obj_t *o, float at, bool done) {
    wheel *q = lv_obj_get_user_data(o); stop(q); if (!q->c.n) return; const int was = q->at;
    if (q->c.loop) { at = fmodf(at, q->c.n); if (at < -.5f) at += q->c.n; if (at >= q->c.n - .5f) at -= q->c.n; } else at = LV_CLAMP(-.45f, at, q->c.n - .55f);
    q->at = LV_CLAMP(0, (int)lrintf(at), q->c.n - 1); q->off = (int)lrintf((q->at - at) * q->finger); if (done) q->off = 0;
    if (q->c.turned && (done || q->at != was)) q->c.turned(q->c.ctx, q->at, done);
    paint(q);
}
float carousel_pos(lv_obj_t *o) { const wheel *q = lv_obj_get_user_data(o); return q->at - q->off / (float)q->finger; }
int carousel_n(lv_obj_t *o) { return ((wheel *)lv_obj_get_user_data(o))->c.n; }
int carousel_finger(lv_obj_t *o) { return ((wheel *)lv_obj_get_user_data(o))->finger; }
bool carousel_loops(lv_obj_t *o) { return ((wheel *)lv_obj_get_user_data(o))->c.loop; }
void carousel_ink(lv_obj_t *o, lv_color_t ink) {
    wheel *q = lv_obj_get_user_data(o); if (lv_color_eq(q->c.ink, ink) || !q->cv) return; q->c.ink = ink; lv_obj_set_style_image_recolor(q->cv, ink, 0); lv_obj_invalidate(q->cv);
}
void carousel_look(lv_obj_t *o, float mag, float others) { wheel *q = lv_obj_get_user_data(o); if (q->mag == mag && q->others == others) return; q->mag = mag; q->others = others; paint(q); }
bool carousel_turns(lv_obj_t *o) { const wheel *q = lv_obj_get_user_data(o); return q->held || q->run; }
#if !WHOLE
void carousel_rows(lv_obj_t *o, uint16_t ink, float much, uint16_t *px, int stride, int x1, int y1, int x2, int y2) {
    const wheel *q = lv_obj_get_user_data(o); lv_area_t a; if (!q->px || !q->cv) return; lv_obj_get_coords(q->cv, &a); const uint32_t c = (ink | (uint32_t)ink << 16) & 0x07E0F81F, m = (uint32_t)(256 * LV_CLAMP(0.0f, much, 1.0f));
    for (int y = LV_MAX(y1, a.y1); y <= LV_MIN(y2, a.y1 + q->h - 1); y++) {
        const uint8_t *const s = q->px + (y - a.y1) * q->w - a.x1; uint16_t *const d = px + (y - y1) * stride - x1;
        for (int x = LV_MAX(x1, a.x1); x <= LV_MIN(x2, a.x1 + q->w - 1); x++) { const uint32_t k = (s[x] * m + 1024) >> 11; if (!k) continue; const uint32_t b = (d[x] | (uint32_t)d[x] << 16) & 0x07E0F81F, r = (b + ((c - b) * LV_MIN(k, 32u) >> 5)) & 0x07E0F81F; d[x] = (uint16_t)(r | r >> 16); }
    }
}
#else
void carousel_rows(lv_obj_t *o, uint16_t ink, float much, uint16_t *px, int stride, int x1, int y1, int x2, int y2) { }
#endif
int carousel_at(lv_obj_t *o) { return ((wheel *)lv_obj_get_user_data(o))->at; }
void carousel_line(lv_obj_t *o, char *b, size_t size) { wheel *q = lv_obj_get_user_data(o); line_of(q->c.lines, q->at, b, size); }

/* ---------- whole pages, one at a time ---------- */
static float leaf_end(const leaf_t *q, int s) { const float p = q->base + s; return p < q->lo || p > q->hi ? q->base : p; }
static float leaf_soft(float d) { return STY_LEAF_GIVE * (1 - expf(-d / STY_LEAF_GIVE / 2)); }
void leaf_grab(leaf_t *q, float i, uint32_t ms) { if (!q->on) q->at = q->goal = i; q->from = q->at; q->base = q->goal; q->by = q->v = 0; q->on = q->held = true; q->n = 1; q->h[0][0] = ms; q->h[0][1] = 0; }
void leaf_drag(leaf_t *q, float by, uint32_t ms) {
    const float lo = leaf_end(q, -1), hi = leaf_end(q, 1), p = q->from + by; q->by = by; if (q->n == 8) { memmove(q->h, q->h + 1, 7 * sizeof q->h[0]); q->n--; } q->h[q->n][0] = ms; q->h[q->n++][1] = by;
    while (q->n > 2 && ms - q->h[0][0] > 90) { memmove(q->h, q->h + 1, (q->n - 1) * sizeof q->h[0]); q->n--; } q->at = p > hi ? hi + leaf_soft(p - hi) : p < lo ? lo - leaf_soft(lo - p) : p;
}
void leaf_let_go(leaf_t *q, bool lost, uint32_t ms) {
    if (!q->held) return; q->held = false; const float *l = q->h[q->n - 1], o = q->at - q->base; float v = lost || ms - l[0] > 80 ? 0 : (l[1] - q->h[0][1]) / LV_MAX(.016f, (l[0] - q->h[0][0]) / 1000); int s = fabsf(o) > STY_LEAF_TURN_AT && o * q->by > 0 ? (o > 0 ? 1 : -1) : 0;
    if (fabsf(v) > STY_LEAF_FLICK) s = v * o >= 0 || v * q->by > 0 ? (v > 0 ? 1 : -1) : 0; if (lost) s = 0; q->goal = s ? leaf_end(q, s) : q->base; const float way = q->goal - q->at, most = STY_LEAF_SPRING * fabsf(way); q->v = v * way > 0 ? LV_CLAMP(-most, v, most) : 0;
}
bool leaf_step(leaf_t *q, float dt) {
    if (!q->on || q->held) return false; const float w = STY_LEAF_SPRING, d = q->at - q->goal, c = q->v + w * d, e = expf(-w * dt); q->at = q->goal + (d + c * dt) * e; q->v = (q->v - w * c * dt) * e;
    if (fabsf(q->at - q->goal) > .002f || fabsf(q->v) > .05f) return false; q->at = q->goal; leaf_stop(q); return true;
}
void leaf_stop(leaf_t *q) { q->on = q->held = false; q->v = 0; }
