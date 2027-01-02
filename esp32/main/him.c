/* him.c: see him.h. */
#include <math.h>
#include <string.h>
#include <stddef.h>
#include "him.h"
#include "js/clock_digits.h"
#include "dome.h"
#include "esp_heap_caps.h"
#include "boards.h"
#include "styles_defaults.h"
#define W 360
#define OPS 128                                             /* shapes in one picture, and all their points; what doesn't fit is left out */
#define PTS 3600
#define MOST 230                                            /* points in one line that is given */
#define STRIP 8                                             /* rows that share one list of shapes */
#define STRIPS (W / STRIP)
#define WORDS (OPS / 32)
#define CHUNK 8                                             /* so many sides of a shape are left out together where they are far from a row */
#define PI 3.14159265f
#define BODIES 2                                            /* his head with what is on it, and his head with what is beside it: one outline round both would fill the corners between them */
#define BODY 24                                            /* so many ways are asked how far out he goes */
enum { FILL, DISC, EYE };                                   /* a line is a fill too: its outline, with a dot where it ends and wherever it turns sharply */
typedef struct { uint8_t kind; bool solid, back; uint8_t opa; uint16_t colour, at, n, dots; float x1, y1, x2, y2; } shape;   /* at, n: its points; the box it takes on the glass; then its dots, two points each: the middle and the radius; solid: a colour, or else the page; back: what stands behind him, as it was before he came */
typedef struct { float x, y; } spot;
typedef struct __attribute__((aligned(4))) { int16_t x, y; } point;                    /* on the glass, in 32nds of a pixel; x NONE: here one outline ends and the next begins */
#define NONE INT16_MIN
typedef struct { float cx, cy, r, ax, bx, px, py, pr, mid, bend, half, all, shown, end_y, side, steep, rim, high, low; uint16_t ball, pupil, ink; bool lid; } eye;   /* ax, bx: the way his head is turned; px, py: his pupil from the eye's middle, on the glass; the lid's numbers are in radii, half in pixels */
#ifndef WHOLE
#define WHOLE (!ROOMY)                                      /* the rows are worked out in whole numbers */
#endif
#if WHOLE
#include "whole.h"
#define EYE_KEPT whole_eye                                  /* what is kept of an eye in the list */
#else
#define EYE_KEPT eye
#endif
#define EYE_PTS ((int)((sizeof(EYE_KEPT) + sizeof(point) - 1) / sizeof(point)))
typedef struct { float a, b, c, d, x, y; } place;           /* where a point goes: a u + c v + x, b u + d v + y */
struct him_pic {
    shape op[OPS]; int16_t far[PTS / CHUNK + 1][2]; uint32_t on[STRIPS][WORDS]; int ops, pts, room;   /* room: so many points it has a place for */
    spot q[MOST]; place m, saved[6]; int depth; float alpha; uint16_t ink, page, ball; bool day, any_page, any_back; const uint16_t *ground; int ground_stride; int body, next; float out[BODIES][BODY][3];   /* ground: him_ground; body: the first of the shapes that are filled behind him, or -1; next: the first one that isn't asked for yet; out: how far he goes each way, and which point that is */
    point pt[PTS];                                          /* the last thing in it: a short list ends sooner */
};
const him_pose HIM_REST = { .pr = STY_FACE_PUPIL, .bl = STY_FACE_REST_BL, .br = STY_FACE_REST_BR, .mw = STY_FACE_REST_MW, .mc = STY_FACE_REST_MC, .mo = STY_FACE_REST_MO, .lk = 1, .nk = 1 };
static inline float one(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
static inline uint32_t wide(uint16_t c) { return (c | (uint32_t)c << 16) & 0x07E0F81F; }
static inline uint16_t blend(uint16_t a, uint16_t b, uint32_t w32) { const uint32_t p = wide(a), q = wide(b), m = (p + ((q - p) * w32 >> 5)) & 0x07E0F81F; return (uint16_t)(m | m >> 16); }   /* w32: how much of b, 0 to 32 */

/* ---------- the list ---------- */
void him_free(him_pic *p) { heap_caps_free(p); }
him_pic *him_new(bool quick) {
    him_pic *p = quick && heap_caps_get_free_size(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) > sizeof *p + 65536 && heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) > sizeof *p + 24576 ? heap_caps_malloc(sizeof *p, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT) : NULL; if (!p) p = heap_caps_malloc(sizeof *p, OUTSIDE_MEM);
    if (p) { p->room = PTS; him_begin(p, lv_color_white(), lv_color_black()); }   /* inside only where the Wi-Fi still has its room beside it */
    return p;
}
him_pic *him_new_short(int points) { him_pic *p = heap_caps_malloc(offsetof(him_pic, pt) + points * sizeof(point), OUTSIDE_MEM); if (p) { p->room = points; him_begin(p, lv_color_white(), lv_color_black()); } return p; }
void him_begin(him_pic *p, lv_color_t ink, lv_color_t page) {
    p->ops = p->pts = p->depth = 0; p->m = (place){ 1, 0, 0, 1, 0, 0 }; p->alpha = 1; p->any_page = p->any_back = false; p->ground = NULL; p->body = -1; p->ink = lv_color_to_u16(ink); p->page = lv_color_to_u16(page);
    p->day = lv_color_brightness(page) > lv_color_brightness(ink); p->ball = lv_color_to_u16(p->day ? page : ink);
}
void him_ground(him_pic *p, const uint16_t *ground, int stride) { p->ground = ground; p->ground_stride = stride; }
void him_push(him_pic *p) { if (p->depth < 6) p->saved[p->depth] = p->m; p->depth++; }
void him_pop(him_pic *p) { if (p->depth > 0 && --p->depth < 6) p->m = p->saved[p->depth]; }
void him_shift(him_pic *p, float x, float y) { place *m = &p->m; m->x += m->a * x + m->c * y; m->y += m->b * x + m->d * y; }
void him_turn(him_pic *p, float q) { const float c = cosf(q), s = sinf(q); const place m = p->m; p->m.a = m.a * c + m.c * s; p->m.b = m.b * c + m.d * s; p->m.c = m.c * c - m.a * s; p->m.d = m.d * c - m.b * s; }
void him_scale(him_pic *p, float x, float y) { p->m.a *= x; p->m.b *= x; p->m.c *= y; p->m.d *= y; }
void him_alpha(him_pic *p, float a) { p->alpha = one(a); }
static inline spot put(const place *m, float u, float v) { return (spot){ m->a * u + m->c * v + m->x, m->b * u + m->d * v + m->y }; }
static float grows(const place *m) {                        /* how much longer a length gets; squeezed one way only, a line keeps a good part of its width */
    const float x = sqrtf(m->a * m->a + m->b * m->b), y = sqrtf(m->c * m->c + m->d * m->d); return LV_MAX(sqrtf(x * y), .6f * LV_MAX(x, y));
}
static shape *add(him_pic *p, int kind, int colour) {
    if (p->ops >= OPS || p->alpha < .015f) return NULL;
    shape *s = &p->op[p->ops]; *s = (shape){ .kind = (uint8_t)kind, .solid = colour != HIM_PAGE && colour != HIM_BACK, .back = colour == HIM_BACK, .opa = (uint8_t)(p->alpha * 32 + .5f), .colour = colour == HIM_INK ? p->ink : (uint16_t)colour, .at = (uint16_t)p->pts, .x1 = 1e6f, .y1 = 1e6f, .x2 = -1e6f, .y2 = -1e6f };
    return s;
}
/* a shape is ready: with this much more on every side it takes its place in the list, unless it is off the glass */
static void keep(him_pic *p, shape *s, float more) {
    s->x1 -= more; s->y1 -= more; s->x2 += more; s->y2 += more; if (!(s->x1 < W && s->x2 > 0 && s->y1 < W && s->y2 > 0)) return;
    p->pts = s->at + s->n + 2 * s->dots; p->ops++; if (s->back) p->any_back = true; else if (!s->solid || s->kind == EYE) p->any_page = true;
}
static inline void reach(shape *s, float x, float y) { if (x < s->x1) s->x1 = x; if (x > s->x2) s->x2 = x; if (y < s->y1) s->y1 = y; if (y > s->y2) s->y2 = y; }
static inline point pack(float x, float y) { x *= 32; y *= 32; return (point){ (int16_t)(x < -32000 ? -32000 : x > 32000 ? 32000 : x < 0 ? x - .5f : x + .5f), (int16_t)(y < -32000 ? -32000 : y > 32000 ? 32000 : y < 0 ? y - .5f : y + .5f) }; }
/* The points on the glass, into p->q, without those that make no difference: as long as all that lie between two of them are nearly on the line, they are left out. How many */
static int points(him_pic *p, const float (*at)[2], int n, bool closed, float near) {
    spot *const q = p->q; int k = 0, held = 0; spot hold[6]; if (n < 1) return 0;
    for (int i = 0; i < n + closed; i++) {
        const spot c = put(&p->m, at[i % n][0], at[i % n][1]); if (!k) { q[k++] = c; continue; }
        const spot a = q[k - 1]; bool fits = held < 6; const float dx = c.x - a.x, dy = c.y - a.y, l2 = dx * dx + dy * dy;
        for (int j = 0; fits && j < held; j++) { const float ux = hold[j].x - a.x, uy = hold[j].y - a.y, off = ux * dy - uy * dx, along = ux * dx + uy * dy; fits = l2 < .04f ? ux * ux + uy * uy < near * near : off * off <= near * near * l2 && along >= 0 && along <= l2; }
        if (!fits) { if (k >= MOST - 1) return 0; q[k++] = hold[held - 1]; held = 0; }
        hold[held++] = c;
    }
    if (held) q[k++] = hold[held - 1];
    return k;
}
static bool dot(him_pic *p, shape *s, int *k, spot c, float r) { if (*k + 2 > p->room) return false; p->pt[(*k)++] = pack(c.x, c.y); p->pt[*k] = pack(r, c.y); (*k)++; s->dots++; return true; }
/* A line: as long as it bends gently, its two sides; where it turns more sharply than it is wide one outline ends, a dot rounds the corner, and the next begins */
static void stroke(him_pic *p, const float (*at)[2], int n, float w1, float w2, int colour, bool closed) {
    shape *s = add(p, FILL, colour); if (!s) return; const float g = grows(&p->m) / 2, r1 = w1 * g, r2 = w2 * g, most = LV_MAX(r1, r2); if (most < .02f) return;
    int m = points(p, at, n, closed, .1f), k = s->at, ends = 0; spot *const q = p->q; if (!m) return; float along = 0, len[MOST]; uint8_t end[MOST];
    { int j = 1; len[0] = 0; for (int i = 1; i < m; i++) { const float x = q[i].x - q[j - 1].x, y = q[i].y - q[j - 1].y, l = sqrtf(x * x + y * y); if (l < .05f) continue; q[j] = q[i]; along += l; len[j++] = along; } m = j; }   /* len: how far along each point is */
    for (int i = 0; i < m; i++) {                           /* where an outline ends */
        reach(s, q[i].x, q[i].y); bool stop = !i || i == m - 1;
        if (!stop) { const float la = len[i] - len[i - 1], lb = len[i + 1] - len[i], ax = (q[i].x - q[i - 1].x) / la, ay = (q[i].y - q[i - 1].y) / la, bx = (q[i + 1].x - q[i].x) / lb, by = (q[i + 1].y - q[i].y) / lb, c = ax * bx + ay * by, z = fabsf(ax * by - ay * bx); stop = c < .9f || most * z > .5f * (1 + c) * LV_MIN(la, lb); }
        if (stop) end[ends++] = (uint8_t)i;
    }
    for (int o = 0; o < ends - 1; o++) {
        const int a = end[o], b = end[o + 1], first = k; if (k + 2 * (b - a + 1) + 2 > p->room) return;
        for (int way = 1; way >= -1; way -= 2) for (int i = way > 0 ? a : b; way > 0 ? i <= b : i >= a; i += way) {
            float nx = 0, ny = 0, c = 1; if (i > a) { const float l = len[i] - len[i - 1]; nx = (q[i - 1].y - q[i].y) / l; ny = (q[i].x - q[i - 1].x) / l; }
            if (i < b) { const float l = len[i + 1] - len[i], x = (q[i].y - q[i + 1].y) / l, y = (q[i + 1].x - q[i].x) / l; if (i > a) c = 1 + nx * x + ny * y; nx += x; ny += y; }
            const float w = way * mixf(r1, r2, len[i] / along) / c; p->pt[k++] = pack(q[i].x + nx * w, q[i].y + ny * w);
        }
        p->pt[k] = p->pt[first]; k++; p->pt[k] = p->pt[k - 1]; p->pt[k++].x = NONE;
    }
    s->n = (uint16_t)(k - s->at); for (int o = 0; o < ends; o++) if (!(closed && o && o == ends - 1) && !dot(p, s, &k, q[end[o]], along > 0 ? mixf(r1, r2, len[end[o]] / along) : r1)) return;
    keep(p, s, most + .5f);
}
void him_line(him_pic *p, const float (*at)[2], int n, float w, int colour) { stroke(p, at, n, w, w, colour, false); }
void him_brush(him_pic *p, const float (*at)[2], int n, float w1, float w2, int colour) { stroke(p, at, n, w1, w2, colour, false); }
void him_fill(him_pic *p, const float (*at)[2], int n, int colour) {
    shape *s = add(p, FILL, colour); const int m = s && n > 2 ? points(p, at, n, true, .06f) : 0; if (m < 3 || s->at + m > p->room) return;
    for (int i = 0; i < m; i++) { p->pt[s->at + i] = pack(p->q[i].x, p->q[i].y); reach(s, p->q[i].x, p->q[i].y); }
    s->n = (uint16_t)m; keep(p, s, 0);
}
void him_disc(him_pic *p, float x, float y, float r, int colour) {
    shape *s = add(p, DISC, colour); if (!s) return; const spot c = put(&p->m, x, y); int k = s->at; r *= grows(&p->m); if (r < .05f || !dot(p, s, &k, c, r)) return;
    reach(s, c.x, c.y); keep(p, s, r + .5f);
}
int him_curve(float (*out)[2], int most, const float a[2], const float b[2], const float c[2], const float d[2]) {
    float l = 0; const float *q[4] = { a, b, c, d }; for (int i = 0; i < 3; i++) { const float x = q[i + 1][0] - q[i][0], y = q[i + 1][1] - q[i][1]; l += sqrtf(x * x + y * y); }
    int n = 4 + (int)(sqrtf(l) * 1.2f); if (n > most) n = most; if (n < 2) return 0;
    for (int i = 0; i < n; i++) { const float t = i / (float)(n - 1), v = 1 - t; for (int m = 0; m < 2; m++) out[i][m] = v * v * v * a[m] + 3 * v * v * t * b[m] + 3 * v * t * t * c[m] + t * t * t * d[m]; }
    return n;
}
void him_finish(him_pic *p) {
    memset(p->on, 0, sizeof p->on);
    for (int i = 0; i < p->ops; i++) {
        const shape *s = &p->op[i]; for (int k = LV_MAX(0, (int)s->y1) / STRIP, e = LV_MIN(W - 1, (int)LV_MIN(s->y2, 999.0f)) / STRIP; k <= e; k++) p->on[k][i / 32] |= 1u << (i & 31);
    }
    for (int c = 0; c * CHUNK < p->pts; c++) {               /* how high and how low the sides lie that start at these points; an eye's numbers among them say nothing, and nobody asks */
        int16_t a = INT16_MAX, b = INT16_MIN; for (int i = c * CHUNK; i <= LV_MIN(p->pts - 1, (c + 1) * CHUNK); i++) { const int16_t y = p->pt[i].y; if (y < a) a = y; if (y > b) b = y; }
        p->far[c][0] = a; p->far[c][1] = b;
    }
}
static float ways[BODY][2];
void him_body_open(him_pic *p) {
    if (!ways[0][0]) for (int i = 0; i < BODY; i++) { ways[i][0] = cosf(i * (2 * PI / BODY)); ways[i][1] = sinf(i * (2 * PI / BODY)); }
    if (p->ops + BODIES > OPS || p->pts + BODIES * (BODY + 1) > p->room) return; p->body = p->ops;
    for (int k = 0; k < BODIES; k++) { p->op[p->ops++] = (shape){ .kind = FILL, .opa = 32, .at = (uint16_t)p->pts, .y1 = -2, .y2 = -1 }; p->pts += BODY + 1; for (int i = 0; i < BODY; i++) p->out[k][i][0] = -1e6f; }   /* above the glass until it is known */
    p->next = p->ops;
}
static void body_at(float (*out)[3], float x, float y, float r) { for (int i = 0; i < BODY; i++) { const float c = ways[i][0], s = ways[i][1], d = x * c + y * s + r; if (d > out[i][0]) { out[i][0] = d; out[i][1] = x + r * c; out[i][2] = y + r * s; } } }
static void body_takes(const him_pic *p, const shape *s, float (*out)[3]) {
    if (s->kind == EYE) { body_at(out, (s->x1 + s->x2) / 2, (s->y1 + s->y2) / 2, (s->x2 - s->x1) / 2 - .5f); return; }
    float x1 = 1e6f, y1 = 1e6f, x2 = -1e6f, y2 = -1e6f; const point *q = p->pt + s->at, *const e = q + s->n; for (const point *a = q; a < e; a++) if (a->x != NONE) { x1 = LV_MIN(x1, a->x); x2 = LV_MAX(x2, a->x); y1 = LV_MIN(y1, a->y); y2 = LV_MAX(y2, a->y); }
    bool far = false; const float cx = (x1 + x2) / 64, cy = (y1 + y2) / 64, r = hypotf(x2 - x1, y2 - y1) / 64; for (int i = 0; s->n && i < BODY && !far; i++) far = cx * ways[i][0] + cy * ways[i][1] + r > out[i][0];   /* one that can't reach further out isn't asked point by point */
    if (far) for (const point *a = q; a < e; a++) if (a->x != NONE) body_at(out, a->x / 32.0f, a->y / 32.0f, 0);
    for (int k = 0; k < s->dots; k++) body_at(out, e[2 * k].x / 32.0f, e[2 * k].y / 32.0f, e[2 * k + 1].x / 32.0f);
}
void him_body_skip(him_pic *p) { p->next = p->ops; }
void him_body_take(him_pic *p, unsigned to) {
    if (p->body < 0) return;
    for (; p->next < p->ops; p->next++) { const shape *s = &p->op[p->next]; if (!s->solid || s->opa < 16) continue; for (int k = 0; k < BODIES; k++) if (to & 1u << k) body_takes(p, s, p->out[k]); }
}
void him_body_shut(him_pic *p) {
    if (p->body < 0) return;
    for (int k = 0; k < BODIES; k++) {
        shape *const s = &p->op[p->body + k]; const float (*const out)[3] = (const float (*)[3])p->out[k]; if (out[0][0] < -1e5f) continue; s->x1 = s->y1 = 1e6f; s->x2 = s->y2 = -1e6f;
        for (int i = 0; i <= BODY; i++) { const float *const o = out[i % BODY]; p->pt[s->at + i] = pack(o[1], o[2]); reach(s, o[1], o[2]); } s->n = BODY + 1; p->any_page = true;
    }
}
typedef struct { float cx, cy, top, low, *reach; int n; } reached;
static void reach_at(reached *q, float x, float y) { if (y < q->top) q->top = y; if (y > q->low) q->low = y; if (!q->reach) return; const float u = x - q->cx, v = y - q->cy, r = sqrtf(u * u + v * v), a = atan2f(v, u); const int i = ((int)lroundf(a / (2 * PI) * q->n) + q->n) % q->n; if (r > q->reach[i]) { q->reach[i] = r; q->reach[q->n + i] = a; } }
static void reach_round(reached *q, float x, float y, float r) { for (int i = 0; i < 48; i++) { const float a = i * (2 * PI / 48); reach_at(q, x + r * cosf(a), y + r * sinf(a)); } }
static void reach_all(const him_pic *p, reached *q) {
    for (int i = 0; i < p->ops; i++) {
        const shape *s = &p->op[i]; if (!s->solid) continue; if (s->kind == EYE) { reach_round(q, (s->x1 + s->x2) / 2, (s->y1 + s->y2) / 2, (s->x2 - s->x1) / 2 - .5f); continue; }
        for (int k = 0; k < s->n - 1; k++) { const point *a = &p->pt[s->at + k], *b = a + 1; if (a->x == NONE || b->x == NONE) continue; const float x = a->x / 32.0f, y = a->y / 32.0f, u = b->x / 32.0f - x, v = b->y / 32.0f - y; const int m = 1 + (int)(sqrtf(u * u + v * v) / 4); for (int j = 0; j < m; j++) reach_at(q, x + u * j / m, y + v * j / m); }
        for (int k = 0; k < s->dots; k++) { const point *a = &p->pt[s->at + s->n + 2 * k]; reach_round(q, a->x / 32.0f, a->y / 32.0f, a[1].x / 32.0f); }
    }
}
bool him_reach(const him_pic *p, float cx, float *cy, float *reach, int n) {
    reached q = { cx, *cy, 1e6f, -1e6f, NULL, n }; if (!(*cy > 0)) { reach_all(p, &q); if (q.low < q.top) return false; *cy = q.cy = (q.top + q.low) / 2; } for (int i = 0; i < n; i++) { reach[i] = 4; reach[n + i] = i * (2 * PI / n); } q.reach = reach; reach_all(p, &q); return true;
}
bool him_covers(const him_pic *p, lv_area_t *a) {
    float x1 = W, y1 = W, x2 = -1, y2 = -1; for (int i = 0; i < p->ops; i++) { const shape *s = &p->op[i]; x1 = LV_MIN(x1, s->x1); y1 = LV_MIN(y1, s->y1); x2 = LV_MAX(x2, s->x2); y2 = LV_MAX(y2, s->y2); }
    if (x2 < 0 || y2 < 0 || x1 >= W || y1 >= W) return false;
    a->x1 = (int)LV_MAX(0, x1); a->y1 = (int)LV_MAX(0, y1); a->x2 = LV_MIN(W - 1, (int)x2); a->y2 = LV_MIN(W - 1, (int)y2); return true;
}

/* ---------- the drawing: one row of one shape. px: the row's pixel 0; was: the same, the page before anything was drawn on it; from l to r ---------- */
/* a pixel of which a part v, 0 to 1, is inside */
static inline void FAST_CODE lay(const shape *s, uint16_t *px, const uint16_t *was, int x, float v) {
    if (v <= .015f) return;
    const uint16_t c = s->solid ? s->colour : was[x]; const uint32_t w = (uint32_t)(v * s->opa + .5f); px[x] = w >= 32 ? c : blend(px[x], c, w);
}
/* the same for all from a to b */
static inline void FAST_CODE lay_all(const shape *s, uint16_t *px, const uint16_t *was, int a, int b, float v) {
    if (v < 0) v = -v;
    if (v > 1) v = 1;
    if (v * s->opa < 31.5f) { for (int x = a; x <= b; x++) lay(s, px, was, x, v); return; }
    if (s->solid) { const uint16_t c = s->colour; for (int x = a; x <= b; x++) px[x] = c; } else for (int x = a; x <= b; x++) px[x] = was[x];
}
/* Only those pixels of a row are worked out that something touches: a bit for each. touch: makes ready the pixels a to b that were not yet */
static inline void FAST_CODE touch(uint32_t *on, float *v, int a, int b) { for (int x = a; x <= b; x++) { const uint32_t m = 1u << (x & 31); if (!(on[x >> 5] & m)) { on[x >> 5] |= m; v[x] = 0; } } }
static inline float FAST_CODE near(float r, float dx, float dy) { const float d2 = dx * dx + dy * dy, c = r > 1.5f ? .5f + (r * r - d2) / (2 * r) : r + .5f - sqrtf(d2); return c < 0 ? 0 : c > 1 ? 1 : c; }
/* a disc's row: x from a to b something of it, from c to d all of it */
static inline bool FAST_CODE across(float cx, float r, float dy, int l, int r0, int *a, int *b, int *c, int *d) {
    const float o2 = (r + .5f) * (r + .5f) - dy * dy; if (o2 <= 0) return false; const float o = sqrtf(o2), q = r - .5f, i2 = q > 0 ? q * q - dy * dy : -1;
    *a = LV_MAX(l, (int)floorf(cx - o)); *b = LV_MIN(r0, (int)floorf(cx + o)); if (*a > *b) return false;
    if (i2 > 0) { const float i = sqrtf(i2); *c = LV_MAX(*a, (int)ceilf(cx - i - .5f)); *d = LV_MIN(*b, (int)floorf(cx + i - .5f)); } else *c = *b + 1, *d = *b;
    if (*c > *d) { *c = *b + 1; *d = *b; }
    return true;
}
/* A fill or a line. What part of each pixel is inside, exactly: every side leaves how much of the row it cuts off to its right, and summed up from the left that is the cover */
static void FAST_CODE fill_row(const him_pic *p, const shape *s, uint16_t *px, const uint16_t *was, int l, int r, int y) {
    const int a = LV_MAX(l, (int)s->x1), b = LV_MIN(r, (int)s->x2), top = y * 32, low = top + 32; if (a > b) return;
    float sum[W + 2]; uint32_t on[(W + 2 + 31) / 32] = { 0 }; const float xl = 0, xr = W, to = 1 / 32.0f; bool any = false;
    struct { float x, dy, r; int a, b; } dots[24]; int n = 0;
    for (int i = s->at, last = s->at + s->n - 1; i < last; ) {
        const int c = i / CHUNK, e = LV_MIN(last, (c + 1) * CHUNK); if (p->far[c][0] >= low || p->far[c][1] <= top) { i = e; continue; }
        for (const point *q = p->pt + i; i < e; i++, q++) {
            if (q[0].y == q[1].y || (q[0].y <= top && q[1].y <= top) || (q[0].y >= low && q[1].y >= low) || q[0].x == NONE || q[1].x == NONE) continue;
            const bool up = q[0].y > q[1].y; const point *const f = q + up, *const g = q + !up; float ax = f->x * to, bx = g->x * to, h = 1;   /* from its higher end to its lower one */
            if (f->y < top || g->y > low) { const float k = (bx - ax) / (g->y - f->y); if (g->y > low) bx = ax + (low - f->y) * k; if (f->y < top) ax += (top - f->y) * k; }
            h = (LV_MIN(g->y, low) - LV_MAX(f->y, top)) * (up ? -to : to); any = true; if (ax > bx) { const float t = ax; ax = bx; bx = t; } ax = ax < xl ? xl : ax > xr ? xr : ax; bx = bx < xl ? xl : bx > xr ? xr : bx;
            const int m = (int)ax, j = (int)bx; touch(on, sum, m, j + 1);
            if (j <= m || bx - j < 1e-4f * (j == m + 1)) { const float d = ((ax + bx) / 2 - m) * h; sum[m] += h - d; sum[m + 1] += d; continue; }
            const float per = h / (bx - ax); float done = 0, had = 0;   /* across several pixels: how much of the side lies left of each pixel's right edge, and the part of the pixel it leaves uncovered */
            for (int x = m; x <= j; x++) { const float u = x == m ? ax - m : 0, v = x == j ? bx - j : 1, d = (v - u) * per, z = done + d * (1 - (u + v) / 2); sum[x] += z - had; had = z; done += d; }
            sum[j + 1] += h - had;
        }
    }
    for (const point *q = p->pt + s->at + s->n, *const e = q + 2 * s->dots; q < e && n < 24; q += 2) {
        const int d = q->y - top - 16, z = q[1].x + 16; if (d >= z || d <= -z) continue;
        const float R = q[1].x * to, x = q->x * to, dy = d * to; const int u = LV_MAX(a, (int)floorf(x - R - .5f)), v = LV_MIN(b, (int)floorf(x + R + .5f)); if (u > v) continue;
        touch(on, sum, u, v); dots[n].x = x; dots[n].dy = dy; dots[n].r = R; dots[n].a = u; dots[n++].b = v;
    }
    if (!any && !n) return;
    float t = 0; int from = 0;                              /* from: up to here it is drawn; between two pixels that a side touches nothing changes */
    for (int w = 0; w <= b >> 5; w++) for (uint32_t m = on[w]; m; m &= m - 1) {
        const int x = w * 32 + __builtin_ctz(m); if (x > b) break;
        if (x > from && x > a && (t > .015f || t < -.015f)) lay_all(s, px, was, LV_MAX(a, from), x - 1, t);
        t += sum[x]; from = x + 1; if (x < a) continue;   /* the way there counts too, though it isn't drawn */
        float z = t < 0 ? -t : t;
        for (int i = 0; i < n; i++) if (z < 1 && x >= dots[i].a && x <= dots[i].b) { const float R = dots[i].r, q = LV_MIN(R < .5f ? 4 * R * R : 1, near(R, x + .5f - dots[i].x, dots[i].dy)); if (q > z) z = q; }
        lay(s, px, was, x, z > 1 ? 1 : z);
    }
    if (t > .015f || t < -.015f) lay_all(s, px, was, LV_MAX(a, from), b, t);
}
static void FAST_CODE disc_row(uint16_t *px, const uint16_t *was, int l, int r, float cx, float cy, float R, uint16_t colour, bool solid, uint32_t opa, int y) {
    const float dy = y + .5f - cy; int a, b, c, d; if (!across(cx, R, dy, l, r, &a, &b, &c, &d)) return; const float most = R < .5f ? 4 * R * R : 1;
    #define EDGE(x) do { const uint32_t w = (uint32_t)(LV_MIN(most, near(R, (x) + .5f - cx, dy)) * opa + .5f); px[x] = blend(px[x], solid ? colour : was[x], w); } while (0)
    for (int x = a; x < c && x <= b; x++) EDGE(x);
    if (opa >= 32) { if (solid) for (int x = c; x <= d; x++) px[x] = colour; else if (d >= c) memcpy(px + c, was + c, 2 * (size_t)(d - c + 1)); }
    else for (int x = c; x <= d; x++) px[x] = blend(px[x], solid ? colour : was[x], opa);
    for (int x = d + 1; x <= b; x++) EDGE(x);
    #undef EDGE
}
/* An eye, as eyes_rows in film.c, with a pupil of any size and turned with his head */
static void FAST_CODE eye_row(const eye *q, uint16_t *px, const uint16_t *was, int l, int r, uint32_t opa, int y) {
    const float R = q->r, dy = y + .5f - q->cy;
    if (!q->lid && q->rim <= 0 && opa >= 32) {              /* wide open: its ball, and the pupil on it, never out over its edge */
        int a, b, c, d; if (!across(q->cx, R, dy, l, r, &a, &b, &c, &d)) return; const float X = q->cx + q->px, Y = q->cy + q->py, in = q->pr * R; disc_row(px, was, l, r, q->cx, q->cy, R, q->ball, true, 32, y);
        if (sqrtf(q->px * q->px + q->py * q->py) + in < R - .5f) { disc_row(px, was, l, r, X, Y, in, q->pupil, true, 32, y); return; }
        const float pY = y + .5f - Y; for (int x = a; x <= b; x++) { const float n = near(in, x + .5f - X, pY); if (n > 0) px[x] = blend(px[x], q->pupil, (uint32_t)(32 * LV_MIN(n, near(R, x + .5f - q->cx, dy)) + .5f)); } return;
    }
    int a, b, c, d; if (!across(q->cx, R, dy, l, r, &a, &b, &c, &d)) return; const float u1 = 1 / R, pr = q->pr * R, near2 = (pr + .6f) * (pr + .6f), line = LV_MAX(0, R - q->rim - .5f), line2 = q->rim > 0 ? line * line : 1e9f;
    for (int x = a; x <= b; x++) {
        const float dx = x + .5f - q->cx, v = (dy * q->ax - dx * q->bx) * u1, in = x >= c && x <= d ? 1 : near(R, dx, dy); if (in <= 0) continue;   /* u, v: with his head upright */
        const float d2 = dx * dx + dy * dy, ex = dx - q->px, ey = dy - q->py; uint16_t w;
        if (q->lid && v < q->high) w = was[x];              /* well above the lid's edge and its line: gone */
        else {
            w = q->ball; if (ex * ex + ey * ey < near2) { const float n = near(pr, ex, ey); w = n >= 1 ? q->pupil : blend(w, q->pupil, (uint32_t)(32 * n + .5f)); }
            if (q->lid && v < q->low) {
                const float u = (dx * q->ax + dy * q->bx) * u1, edge = q->mid + q->bend * u * u, slope = 2 * q->bend * u, k = 1 / sqrtf(1 + slope * slope), above = (edge - v) * k * R, foot = u + (v - edge) * slope * k * k, past = fabsf(u) - STY_LID_LINE_END;
                const float off = fabsf(foot) > STY_LID_LINE_END ? R * sqrtf(past * past + (v - q->end_y) * (v - q->end_y)) : fabsf(above), hid = LV_MAX(q->all, one(above + .5f)); if (hid > 0) w = blend(w, was[x], (uint32_t)(32 * hid + .5f));   /* foot: the nearest point of its edge; past the line's end, a round end */
                const float on = q->shown * one(q->half - off + .5f); if (on > 0) w = blend(w, q->ink, (uint32_t)(32 * on + .5f));
            } else if (q->all > 0) w = blend(w, was[x], (uint32_t)(32 * q->all + .5f));
        }
        if (d2 > line2) { const float g = sqrtf(d2), k = one(g - R + q->rim + .5f) * one((v * R - q->side * g) * q->steep + .5f); if (k > 0) w = blend(w, q->ink, (uint32_t)(32 * k + .5f)); }   /* on a light page a line round his eyeball, as far as the lid is up */
        px[x] = in >= 1 && opa >= 32 ? w : blend(px[x], w, (uint32_t)(opa * in + .5f));
    }
}
#if WHOLE
#include "him_whole.inc"
#define fill_row wfill_row
#endif
void FAST_CODE him_rows(const him_pic *p, uint16_t *out, int stride, int x1, int y1, int x2, int y2) {
    uint16_t kept[W], back[W]; if (x1 < 0 || y1 < 0 || x2 >= W || y2 >= W) return;
    for (int y = y1; y <= y2; y++, out += stride) {
        const uint32_t *on = p->on[y / STRIP]; uint16_t *const px = out - x1; const uint16_t *const page = p->ground ? p->ground + y * p->ground_stride : kept; bool copied = !p->any_page || p->ground, left = p->any_back; const int body = p->body < 0 ? -1 : p->body + BODIES - 1;
        for (int w = 0; w < WORDS; w++) for (uint32_t m = on[w]; m; m &= m - 1) {
            const shape *s = &p->op[w * 32 + __builtin_ctz(m)]; if (s->y1 >= y + 1 || s->y2 <= y) continue;
            if (!copied) { memcpy(kept + x1, out, 2 * (size_t)(x2 - x1 + 1)); copied = true; }   /* nothing is on this row yet */
            const int nth = (int)(s - p->op); if (left && nth > body) { memcpy(back + x1, out, 2 * (size_t)(x2 - x1 + 1)); left = false; }   /* what stands behind him, and what of it he covers as a whole */
            if (s->kind == FILL) fill_row(p, s, px, s->back ? back : page, x1, x2, y);
#if WHOLE
            else if (s->kind == DISC) { const fix R = p->pt[s->at + 1].x * 2048; wdisc_row(px, page, x1, x2, p->pt[s->at].x * 2048, p->pt[s->at].y * 2048, R, inv_of(R), s->colour, s->solid, s->opa, y); }
            else weye_row((const whole_eye *)&p->pt[s->at], px, page, x1, x2, s->opa, y);
#else
            else if (s->kind == DISC) disc_row(px, page, x1, x2, p->pt[s->at].x / 32.0f, p->pt[s->at].y / 32.0f, p->pt[s->at + 1].x / 32.0f, s->colour, s->solid, s->opa, y);
            else eye_row((const eye *)&p->pt[s->at], px, page, x1, x2, s->opa, y);
#endif
        }
    }
}

/* ---------- how far he goes, in radii of an eye ---------- */
float him_top(him_has h) { return h.brow ? STY_FACE_TOPS_BROW : h.lash ? STY_FACE_TOPS_LASH : STY_FACE_TOPS_EYE; }
float him_bottom(him_has h) { return h.mouth ? STY_FACE_BOTTOMS_MOUTH : h.nose ? STY_FACE_BOTTOMS_NOSE : STY_FACE_BOTTOMS_EYE; }
float him_seat(him_has h, unsigned on) { return on & HIM_HAIR ? STY_CLOTHES_HAT_HAIR : h.brow ? STY_CLOTHES_HAT_BROW : h.lash ? STY_CLOTHES_HAT_LASH : STY_CLOTHES_HAT_EYE; }
float him_up(him_has h, unsigned on) { return on & HIM_HAT ? him_seat(h, on) + STY_CLOTHES_HAT_HIGH : LV_MAX(him_top(h), LV_MAX(on & HIM_PHONES ? STY_CLOTHES_BAND : 0, on & HIM_HAIR ? STY_CLOTHES_HAIR : 0)); }
float him_neck(him_has h) { return h.mouth ? STY_CLOTHES_NECK_MOUTH + (h.nose ? STY_CLOTHES_NECK_BOTH : 0) : h.nose ? STY_CLOTHES_NECK_NOSE : STY_CLOTHES_NECK_EYE; }
float him_down(him_has h, unsigned on) { return on & HIM_TIE ? him_neck(h) + STY_CLOTHES_TIE_HIGH * STY_CLOTHES_PX / 15 : him_bottom(h); }
float him_out(unsigned on) { float o = STY_FACE_APART + 1; if (on & HIM_PHONES) o = LV_MAX(o, STY_CLOTHES_OUT_HEADPHONES); if (on & HIM_HAT) o = LV_MAX(o, STY_CLOTHES_OUT_HAT); if (on & HIM_HAIR) o = LV_MAX(o, STY_CLOTHES_OUT_HAIR); if (on & HIM_EARS) o = LV_MAX(o, STY_CLOTHES_OUT_EARS); return o; }
void him_place(him_has h, unsigned on, float *e, float *y) { const float a = him_up(h, on), b = him_down(h, on); *e = LV_MIN(STY_FACE_EYE_PX, (on ? STY_CLOTHES_ROOM : STY_FACE_ROOM) / (a + b)); *y = LV_MAX(STY_FACE_EYE_Y, STY_FACE_TOP_GAP + a * *e); }

/* ---------- his face ---------- */
static const float lash_at[] = STY_FACE_LASH_AT, lash_len[] = STY_FACE_LASH_LEN, lash_open[] = STY_FACE_LASH_OPEN, lash_r[] = STY_FACE_LASH_R, lash_turn[] = STY_FACE_LASH_TURN;
/* They stand up on the lid for as long as his eye is open at all; when it falls shut they draw in and come out again downwards. u: which side is outward */
static void lashes(him_pic *p, float ex, float cy, float e, int u, float shut, float mid, float bend, float grow) {
    const float s = one((shut - lash_turn[0]) / (lash_turn[1] - lash_turn[0])), k = fabsf(2 * s - 1) * LV_MAX(0, grow); const bool down = s > .5f; if (k < .08f) return;
    for (int i = 0; i < (int)(sizeof lash_at / sizeof *lash_at); i++) {
        const float q = lash_at[i], X = mixf(sinf(q), q * .95f, shut), Y = LV_MAX(-sqrtf(LV_MAX(0, 1 - X * X)), mid + bend * X * X), l = (down ? lash_len[i] + STY_FACE_LASH_LINE : lash_open[i]) * k;
        const float dx = down ? (.05f + .35f * q) * l : sinf(q) * l, dy = down ? .95f * l : -cosf(q) * l, ax = X + dx * .75f, ay = Y + dy * .75f, bx = ax + dx * .05f + (down ? .15f : .3f) * l, by = ay + dy * .05f - (down ? 0 : .25f) * l;
        float c[9][2]; for (int j = 0; j < 9; j++) { const float t = j / 8.0f, v = 1 - t; c[j][0] = ex + u * e * (X * v * v + 2 * ax * v * t + bx * t * t); c[j][1] = cy + e * (Y * v * v + 2 * ay * v * t + by * t * t); }
        him_brush(p, c, 9, 2 * lash_r[0] * e, 2 * lash_r[1] * e, HIM_INK);
    }
}
static void one_eye(him_pic *p, float ex, float cy, float e, const him_pose *q, float t, float shut, float side, float mid) {
    shape *s = add(p, EYE, HIM_INK); if (!s || p->pts + EYE_PTS > p->room) return;
#if WHOLE
    eye all, *const o = &all;
#else
    eye *const o = (eye *)&p->pt[p->pts];
#endif
    const float g = sqrtf(p->m.a * p->m.a + p->m.b * p->m.b); if (g * e < .3f) return; const spot c = put(&p->m, ex, cy), k = put(&p->m, ex + q->px * STY_FACE_LOOK * e, cy + q->py * STY_FACE_LOOK * e);
    *o = (eye){ .cx = c.x, .cy = c.y, .r = g * e, .ax = p->m.a / g, .bx = p->m.b / g, .px = k.x - c.x, .py = k.y - c.y, .pr = LV_MAX(0, q->pr), .mid = mid, .bend = (side - mid) / (STY_LID_REACH * STY_LID_REACH), .half = mixf(STY_LID_LINE_OPEN, STY_LID_LINE_SHUT, shut) / 2 * g * e,
        .all = shut < .97f ? one((shut - STY_LID_CLEAR_FROM) / (1 - STY_LID_CLEAR_FROM)) : 1, .shown = LV_MIN(1, shut * 4), .side = side, .steep = side > -1 ? 1 / sqrtf(1 - side * side) : 1, .rim = p->day && shut < .97f ? LV_MAX(STY_FACE_ON_LIGHT_MIN, STY_FACE_ON_LIGHT_LINE * g * e) : 0, .ball = p->ball, .pupil = p->day ? p->ink : p->page, .ink = p->ink, .lid = t > 0 };
    const float rim_y = mid + o->bend * 1.1f, far = (o->half + 1) / (g * e); o->high = LV_MIN(mid, rim_y) - far; o->low = LV_MAX(mid, rim_y) + far;   /* over and under all of the lid's edge, with its line */
    o->end_y = mid + o->bend * STY_LID_LINE_END * STY_LID_LINE_END; s->n = EYE_PTS;
#if WHOLE
    whole_from((whole_eye *)&p->pt[p->pts], o);
#endif
    reach(s, c.x, c.y); keep(p, s, g * e + .5f);
}
/* His mouth, one for every place that has it, as mouth() in js/circle-face.js: open, it is a line round the page's own colour, with a corner at either end */
void him_mouth(him_pic *p, float cx, float cy, float e, const him_pose *q, float w) {
    const bool open = q->mo > .02f; float l[58][2];
    for (int i = 0; i <= 28; i++) {
        const float t = i / 14.0f - 1, r2 = 1 - t * t, b = q->mc * STY_FACE_MOUTH_BEND * (.5f - t * t) + (q->wave != 0 ? q->wave * sinf(t * 8 + q->tm * 9) * r2 * (.6f + .4f * sinf(q->tm * 5.3f)) : 0), o = q->mo * sqrtf(r2), x = cx + (t * q->mw + q->mx) * e;
        l[i][0] = l[57 - i][0] = x; l[i][1] = cy + (b - o * STY_FACE_MOUTH_OPEN_UP) * e; l[57 - i][1] = cy + (b + o) * e;
    }
    if (open) him_fill(p, l, 58, HIM_PAGE);
    stroke(p, l, open ? 58 : 29, w * e, w * e, HIM_INK, open);
}
/* The eyes of the avatar he made, as js/avatar-eyes.js, line by line. There is no clip here, so nothing goes past an eye's own edge, and a disc that is squashed by a lid is a filled outline */
static struct { int kind; uint16_t c; float l, size; } its = { .kind = -1 };
void him_eyes(int kind, uint32_t rgb, float size) { its.kind = kind; its.c = lv_color_to_u16(lv_color_hex(rgb)); its.l = ((rgb >> 16) * .3f + (rgb >> 8 & 255) * .59f + (rgb & 255) * .11f) / 255; its.size = one(size); }
static float light_of(uint16_t c) { return ((c >> 11) / 31.0f) * .3f + ((c >> 5 & 63) / 63.0f) * .59f + ((c & 31) / 31.0f) * .11f; }
static void blob(him_pic *p, float x, float y, float r, float ry, int c) {
    if (fabsf(p->m.a * p->m.a + p->m.b * p->m.b - p->m.c * p->m.c - p->m.d * p->m.d) < 1e-3f && r == ry) { him_disc(p, x, y, r, c); return; }
    float o[28][2]; for (int i = 0; i < 28; i++) { const float a = i / 14.0f * PI; o[i][0] = x + r * cosf(a); o[i][1] = y + ry * sinf(a); } him_fill(p, o, 28, c);
}
static int bow(float (*o)[2], int n, float ax, float ay, float mx, float my, float bx, float by, int more) { for (int i = 0; i < n + more; i++) { const float t = (float)i / n, w = 1 - t; o[i][0] = ax * w * w + 2 * mx * w * t + bx * t * t; o[i][1] = ay * w * w + 2 * my * w * t + by * t * t; } return n + more; }   /* a quadratic curve; more: 1 with its end */
static void arch(him_pic *p, float w, int c, float ax, float ay, float mx, float my, float bx, float by) { float o[13][2]; him_line(p, o, bow(o, 12, ax, ay, mx, my, bx, by, 1), w, c); }
static void rim(him_pic *p, const float (*o)[2], int n, float w, int c) { stroke(p, o, n, w, w, c, true); }
static void ball(him_pic *p, float r) { const bool day = p->day; if (day) { blob(p, 0, 0, r, r, HIM_INK); r -= .1f; } blob(p, 0, 0, r, r, p->ball); }
static void other_eye(him_pic *p, int m, float cx, float cy, float e, float shut, float px, float py) {
    enum { RINGS, ROUND, BIG, ALMOND, LASHES, SLEEPY, DOTS, SMILING, CAT, STARS, WINK, HEARTS, SWIRLS, BUTTONS, ANGRY };
    const int light = p->ball, deep = p->day ? p->ink : p->page, c = its.c; const float L = its.l; const bool near = fabsf(L - light_of(p->page)) < .2f;
    int kind = its.kind; if (kind == WINK) { if (m > 0) shut = 1; kind = ROUND; }
    const float k = e * (.88f + .16f * its.size) * (kind == BIG ? .86f : kind == STARS || kind == HEARTS ? .88f : 1), u = px * .28f, v = py * .28f, f = m; float o[44][2];
    him_push(p); him_shift(p, cx, cy); him_scale(p, k, k);
    if (kind == SMILING) arch(p, .3f, HIM_INK, -.9f, .35f, 0, -1.15f, .9f, .35f);
    else if (shut > .75f) arch(p, .24f, HIM_INK, -.9f, 0, 0, .75f, .9f, 0);
    else {
        him_push(p); him_scale(p, 1, 1 - shut * .9f);
        if (kind == RINGS || kind == BUTTONS) {
            if (near) blob(p, 0, 0, 1.08f, 1.08f, HIM_INK); blob(p, 0, 0, near ? .94f : 1, near ? .94f : 1, c); const int on = L < .55f ? light : deep;
            if (kind == RINGS) blob(p, u, v, .44f, .44f, on); else for (int i = 0; i < 4; i++) blob(p, i & 1 ? .28f : -.28f, i & 2 ? .28f : -.28f, .16f, .16f, on);
        } else if (kind == DOTS) { if (near) ball(p, .86f); blob(p, u, v, .55f, .55f, c); }
        else if (kind == STARS || kind == HEARTS) {
            int n = 0; if (kind == STARS) for (; n < 10; n++) { const float a = n / 5.0f * PI - PI / 2, q = n & 1 ? .585f : 1.3f; o[n][0] = cosf(a) * q; o[n][1] = sinf(a) * q; }
            else { static const float h[7][2] = { { 0, 1.125f }, { -1.875f, -.125f }, { -1, -1.4375f }, { 0, -.525f }, { 1, -1.4375f }, { 1.875f, -.125f }, { 0, 1.125f } }; n = him_curve(o, 15, h[0], h[1], h[2], h[3]); n += him_curve(o + n, 15, h[3], h[4], h[5], h[6]); }
            if (near) rim(p, o, n, .42f, HIM_INK); him_fill(p, o, n, c); if (kind == STARS) rim(p, o, n, .2f, c);
        } else if (kind == SWIRLS) { ball(p, 1); for (int i = 0; i <= 40; i++) { const float a = i / 40.0f * 4.6f * PI, q = .8f * i / 40; o[i][0] = cosf(a) * q; o[i][1] = sinf(a) * q; } him_line(p, o, 41, .17f, fabsf(L - light_of(p->ball)) < .2f ? deep : c); }
        else if (kind == ALMOND || kind == CAT) {
            const float s = f * .22f; int n = bow(o, 14, -1.15f, s, -.1f, -1.25f, 1.15f, -s, 0); n += bow(o + n, 14, 1.15f, -s, .1f, 1.1f, -1.15f, s, 0); if (p->day || (near && kind == CAT)) rim(p, o, n, .2f, HIM_INK); him_fill(p, o, n, kind == CAT ? c : light);
            if (kind == CAT) blob(p, u, v * .3f, .16f, .46f, L < .3f ? light : deep); else { blob(p, u, v * .35f, .5f, .5f, c); if (L > .25f) blob(p, u, v * .35f, .26f, .26f, deep); }
        } else { const bool big = kind == BIG; const float r = big ? 1.28f : 1, a = big ? .92f : .62f, b = big ? .5f : .32f; ball(p, r); blob(p, u, v, a, a, c); if (L > .25f) blob(p, u, v, b, b, deep); blob(p, u - .22f * r, v - .26f * r, .17f * r, .17f * r, light); }
        him_pop(p);
        if (kind == LASHES) { static const float at[3][2] = { { -.45f, .42f }, { -.85f, .46f }, { -1.25f, .4f } }; for (int i = 0; i < 3; i++) { const float C = f * cosf(at[i][0]), S = sinf(at[i][0]), l = 1.02f + at[i][1], q[2][2] = { { C * 1.02f, S * 1.02f }, { C * l, S * l - .06f } }; him_line(p, q, 2, .17f, HIM_INK); } }
        if (kind == ALMOND) arch(p, .16f, HIM_INK, -1.12f, f * .2f, -.05f, -1.22f, 1.12f, -f * .2f);
        if (kind == LASHES) arch(p, .16f, HIM_INK, -1.12f, -.05f, -.05f, -1.95f, 1.12f, -.05f);
        if (kind == ANGRY) { const float q[4][2] = { { -1.15f * f, -.2f }, { -1.15f * f, -1.2f }, { 1.15f * f, -1.2f }, { 1.15f * f, -.75f } }, l[2][2] = { { -1.1f * f, -.15f }, { 1.1f * f, -.72f } }; him_fill(p, q, 4, HIM_PAGE); him_line(p, l, 2, .17f, HIM_INK); }
        if (kind == SLEEPY) { for (int i = 0; i <= 20; i++) { o[i][0] = -1.08f * cosf(i / 20.0f * PI); o[i][1] = -1.08f * sinf(i / 20.0f * PI); } him_fill(p, o, 21, HIM_PAGE); const float l[2][2] = { { -1.02f, 0 }, { 1.02f, 0 } }; him_line(p, l, 2, .15f, HIM_INK); }
    }
    him_pop(p);
}
static int clock_h = -1, clock_m, clock_size = 1; static bool clock_two, clock_hands, clock_under, clock_away;
void him_clock(int hour, int minute, bool two, bool hands, int size, bool under) { clock_h = hour; clock_m = minute; clock_two = two; clock_hands = hands; clock_size = LV_CLAMP(0, size, 2); clock_under = under; }
void him_clock_away(bool on) { clock_away = on; }
int him_clock_is(void) { return clock_h < 0 ? 0 : clock_under ? 2 : 1; }
static float small_high(float e) { static const float z[3] = STY_LIVE_SMALL_SIZES; return STY_LIVE_SMALL_HIGH * z[clock_size] * e; }
void him_clock_box(float e, float *w, float *h) { const float H = small_high(e); if (clock_hands) *w = *h = STY_LIVE_DIAL_R * H; else { *w = (2.4f + 2 * STY_LIVE_SMALL_GAP + STY_LIVE_SMALL_COLON) / 2 * H; *h = H / 2; } }
float him_clock_low(float e, him_has h) { if (clock_h < 0 || !clock_under) return 0; const float c = LV_MIN(e, (float)STY_LIVE_SMALL_UNIT); float w, hh; him_clock_box(c, &w, &hh); return him_bottom(h) * e + STY_LIVE_SMALL_UNDER * c + 2 * hh; }
static void clock_digit(him_pic *p, int n, float x, float y, float h) { const int a = CLOCK_PEN_FROM[n], c = CLOCK_PEN_FROM[n + 1] - a; float o[56][2]; for (int i = 0; i < c && i < 56; i++) { o[i][0] = x + CLOCK_PEN[a + i][0] * h; o[i][1] = y + CLOCK_PEN[a + i][1] * h; } him_line(p, o, LV_MIN(c, 56), STY_LIVE_SMALL_PEN * h, HIM_INK); }   /* the 8 has the most points, 50 */
static void clock_small(him_pic *p, float x, float y, float e) {   /* CLOCK_SMALL in js/clock-faces.js */
    const float h = small_high(e);
    if (clock_hands) {                                      /* a ring with two hands */
        const float r = STY_LIVE_DIAL_R * h, pen = STY_LIVE_DIAL_PEN * r, R = r - pen / 2, a[2] = { (clock_h % 12 + clock_m / 60.0f) / 12 * 2 * PI, clock_m / 60.0f * 2 * PI }, len[2] = { STY_LIVE_DIAL_HOUR * r, STY_LIVE_DIAL_MINUTE * r };
        float o[33][2]; for (int i = 0; i < 33; i++) { o[i][0] = x + R * cosf(i / 32.0f * 2 * PI); o[i][1] = y + R * sinf(i / 32.0f * 2 * PI); } him_line(p, o, 33, pen, HIM_INK);
        for (int i = 0; i < 2; i++) { const float l[2][2] = { { x, y }, { x + sinf(a[i]) * len[i], y - cosf(a[i]) * len[i] } }; him_line(p, l, 2, pen, HIM_INK); } him_disc(p, x, y, STY_LIVE_DIAL_HUB * r, HIM_INK); return;
    }
    const float w = .6f * h, gap = STY_LIVE_SMALL_GAP * h, mid = STY_LIVE_SMALL_COLON * h; const int n = clock_two || clock_h > 9 ? 2 : 1; const float left = x - ((n + 2) * w + n * gap + mid) / 2, edge = left + n * w + (n - 1) * gap;
    if (n > 1) clock_digit(p, clock_h / 10, left + w / 2, y, h); clock_digit(p, clock_h % 10, edge - w / 2, y, h); for (int s = -1; s <= 1; s += 2) him_disc(p, edge + mid / 2, y + s * .2f * h, STY_LIVE_SMALL_DOT * h, HIM_INK);
    clock_digit(p, clock_m / 10, edge + mid + w / 2, y, h); clock_digit(p, clock_m % 10, edge + mid + w * 1.5f + gap, y, h);
}
void him_face(him_pic *p, float cx, float cy, float e, const him_pose *q, him_has h, bool edge) {
    if (clock_h >= 0 && !clock_under) { clock_small(p, cx, cy, e); return; }
    if (clock_h >= 0 && !clock_away) { const float c = LV_MIN(e, (float)STY_LIVE_SMALL_UNIT); float w, hh; him_clock_box(c, &w, &hh); clock_small(p, cx, cy + him_bottom(h) * e + STY_LIVE_SMALL_UNDER * c + hh, c); }   /* the time right under him: one piece */
    for (int u = -1; u <= 1; u += 2) {
        const float t = one(u < 0 ? q->lid : q->lidR), shut = t * t * (3 - 2 * t), side = mixf(STY_LID_OPEN_Y, STY_LID_SIDE_Y, shut), mid = mixf(STY_LID_OPEN_Y, STY_LID_MIDDLE_Y, shut), ex = cx + u * STY_FACE_APART * e;
        if (edge && !h.brow && !h.lash && !h.nose && !h.mouth) him_disc(p, ex, cy, e * (1 + STY_FACE_EDGE), HIM_PAGE);
        if (its.kind >= 0) other_eye(p, u, ex, cy, e, shut, q->px * STY_FACE_LOOK / .28f, q->py * STY_FACE_LOOK / .28f); else one_eye(p, ex, cy, e, q, t, shut, side, mid);
        if (h.lash) lashes(p, ex, cy, e, u, shut, mid, (side - mid) / (STY_LID_REACH * STY_LID_REACH), q->lk);
        if (h.brow) {
            const float y = (h.lash ? STY_FACE_BROW_Y_LASH : STY_FACE_BROW_Y) - (u < 0 ? q->bl : q->br) * STY_FACE_BROW_LIFT + (t > .5f ? STY_FACE_BROW_SHUT_Y * LV_MIN(1, (t - .5f) * 4) : 0), i = -q->tilt * STY_FACE_BROW_TILT_IN, o = q->tilt * STY_FACE_BROW_TILT_OUT;
            const float a[2] = { -u * STY_FACE_BROW_IN_X, y + i }, b[2] = { 0, y - STY_FACE_BROW_ARCH + (i + o) / 3 }, c[2] = { u * STY_FACE_BROW_OUT_X, y + STY_FACE_BROW_OUT_Y + o };
            float l[13][2]; for (int k = 0; k < 13; k++) { const float w = k / 12.0f, v = 1 - w; l[k][0] = ex + e * (a[0] * v * v + 2 * b[0] * v * w + c[0] * w * w); l[k][1] = cy + e * (a[1] * v * v + 2 * b[1] * v * w + c[1] * w * w); }
            him_line(p, l, 13, STY_FACE_BROW_W * e, HIM_INK);
        }
    }
    if (h.nose) him_disc(p, cx, cy + STY_FACE_NOSE_Y * e, LV_MAX(0, STY_FACE_NOSE_R * e * q->nk), HIM_INK);
    if (h.mouth) him_mouth(p, cx, cy + (h.nose ? STY_FACE_MOUTH_Y_NOSE : STY_FACE_MOUTH_Y) * e, e, q, STY_FACE_MOUTH_W);
}

/* ---------- what he wears ---------- */
typedef struct { int8_t part, kind, tone, edge; int16_t first, n; float w; } layer;   /* shared/styles.js clothes, by the generator: every shape written out */
static const layer layers[] = STY_CLOTHES_LAYERS;
static const float spots[][3] = STY_CLOTHES_POINTS;         /* across, down, and from where: 0 his eyes, 1 his neck in units of the tie, 2 where the hat rests */
#define ROOT -2.2f                                          /* where his hair grows from */
void him_dress(him_pic *p, float cx, float y, float c, unsigned on, float ey, float e, him_has h, float raise, float grow) {
    const float rest = on & HIM_HAT ? him_seat(h, on) + raise : 0; float at[STY_CLOTHES_POINTS_MOST][2]; if (on & HIM_HAT && on & (HIM_HAIR | HIM_PHONES)) on |= HIM_UNDER_HAT | (on & HIM_HAIR ? HIM_BESIDE_HAT : 0);
    for (int i = 0; i < (int)(sizeof layers / sizeof *layers); i++) {
        const layer *l = &layers[i]; if (!(on & 1u << l->part)) continue; const bool hair = 1u << l->part == HIM_HAIR; if (hair && grow < .03f) continue;
        for (int k = 0; k < l->n; k++) {
            const float *q = spots[l->first + k], u = q[0], v = q[1], w = q[2]; const bool tie = w == 1;
            at[k][0] = cx + u * (tie ? c : hair ? (.5f + .5f * grow) * e : e); at[k][1] = tie ? y + v * c : ey + (hair ? ROOT - raise + (v - ROOT) * grow : v - (w == 2 ? rest : 0)) * e;
        }
        const int tone = 1u << l->part & (HIM_UNDER_HAT | HIM_BESIDE_HAT) ? HIM_BACK : l->tone == 1 ? HIM_PAGE : HIM_INK; const float shown = p->alpha; if (l->kind) { him_line(p, at, l->n, l->w * e, tone); continue; }
        if (l->tone == 2) p->alpha *= STY_CLOTHES_HALF;
        him_fill(p, at, l->n, tone); p->alpha = shown; if (l->edge >= 0) stroke(p, at, l->n, STY_CLOTHES_EDGE * e, STY_CLOTHES_EDGE * e, l->edge ? HIM_PAGE : HIM_INK, true);
    }
}
void him_dressed(him_pic *p, float cx, float ey, float e, unsigned on, him_has h, const him_pose *q) {   /* all he wears, where it belongs on him; the bow tie goes down for his mouth */
    const float lips = h.mouth && q ? (h.nose ? STY_FACE_MOUTH_Y_NOSE : STY_FACE_MOUTH_Y) + fabsf(q->mc) * STY_FACE_MOUTH_BEND / 2 + LV_MAX(0, q->mo) + STY_FACE_MOUTH_W / 2 : 0;
    him_dress(p, cx, ey + LV_MAX(him_neck(h), lips + STY_CLOTHES_TIE_FREE) * e, STY_CLOTHES_PX * e / 15, on, ey, e, h, h.brow && q ? (q->bl + q->br) / 2 * STY_FACE_BROW_LIFT : 0, 1);
}
