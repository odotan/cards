/* jscanvas.cpp: the web's canvas, as much of it as the pages in js/ draw with, straight into a 16-bit picture. Every shape is filled from its edges with soft borders: how much of each point
   it covers is added up along the row, so a thick line can be all its pieces at once without a seam. */
#include "jscanvas.h"
#include "js_methods.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "esp_heap_caps.h"
#ifdef ESP_PLATFORM
#define BIG(n) heap_caps_malloc(n, MALLOC_CAP_SPIRAM)
#else
extern int js_fail_at;
#define BIG(n) (js_fail_at && !--js_fail_at ? NULL : heap_caps_malloc(n, MALLOC_CAP_SPIRAM))
#endif
#define PI_ 3.14159265f
enum { SET_FILL = 240, SET_LINE, SET_ALPHA, SET_WIDTH, SET_CAP, SET_FONT, SET_ALIGN, SET_MIDDLE };   /* what is set, beside the methods (js_methods.h, fewer than these) */
typedef struct { float x, y; } P2;
typedef struct { float x0, y0, y1, k; int next; int8_t up; } Edge;          /* from the top down; k: across for each row; up: which way it went; next: the one after it that begins on the same row */
typedef struct { float m[6]; uint32_t fill, line; float w, alpha, px; int cap, align, middle, weight; uint8_t *clip; int cx0, cy0, cx1, cy1; uint32_t cut; int nth; } State;   /* cut, nth: which clip it is, for look_ */
struct JsList { uint32_t *w; int n, room; }; static JsList lists[2];
static State st; JS_OUT static State stack[12]; static int depth; static uint16_t *pic; static int W, H;
static void marks_free(void);
static P2 *pt; static int npt, cpt; static struct { int at; bool shut; } sub[64]; static int nsub; static P2 last;   /* the path, already where it is on the screen */
static Edge *ed; static int ned, ced; js_canvas_text_t js_canvas_text; js_canvas_width_t js_canvas_width; int js_canvas_shapes;

static void js_canvas_on(uint16_t *p, int w, int h) { pic = p; W = w; H = h; if (depth) js_bad("save without restore"); while (depth) { free(st.clip); st = stack[--depth]; } free(st.clip); memset(&st, 0, sizeof st); st.m[0] = st.m[3] = 1; st.fill = st.line = 0xFF000000u; st.w = 1; st.alpha = 1; st.px = 10; st.weight = 400; st.cx1 = w; st.cy1 = h; npt = nsub = 0; js_canvas_shapes = 0; }
void js_canvas_free(void) { for (int i = 0; i < 2; i++) { free(lists[i].w); lists[i] = {}; } while (depth) { free(st.clip); st = stack[--depth]; } free(st.clip); st.clip = NULL; free(pt); free(ed); pt = NULL; ed = NULL; npt = cpt = ned = ced = 0; marks_free(); }

/* ---- what is new in a picture ----
   Each of the page's pictures is drawn over an older one of its own. First the list is only looked through: every shape gets a number made of all that it is, and a box round it. Where the numbers are those of the older
   picture, nothing changed; the boxes of all others, old and new, say how far each row has to be drawn again (from_, to_), and only what reaches in there is drawn. The result is the same as drawing it all: hr/same.c */
#define SHAPES 900                                                         /* more than an avatar with everything on has; past it all is drawn */
#define CLIPS 64
static struct { int16_t under; bool used; } cuts[CLIPS]; static int ncuts;   /* a clip that nothing drawn anew lies under isn't made at all; under: the one it is made in */
typedef struct { uint32_t is; int16_t x0, y0, x1, y1; } Mark;
typedef struct { const uint16_t *of; Mark *m; int n; } Marks; static Marks marks[4]; static Mark *fresh_marks; static int16_t *at_cut; static int nfresh, path_, shape_;   /* the last one is the picture before this, whichever it was drawn on */
static uint8_t *wanted; static bool looks, skips; static uint32_t is_; static float bx0, by0, bx1, by1;   /* wanted: a bit for each path, its shapes reach in; 2: a clip is made of it */
JS_OUT static int16_t from_[480], to_[480]; static int first_, last_row; static JsBox newest;
static inline uint32_t mixed(uint32_t h, uint32_t v) { h = (h ^ v) * 0x9E3779B1u; return h ^ h >> 15; }
static inline uint32_t mixedf(uint32_t h, float f) { uint32_t v; memcpy(&v, &f, 4); return mixed(h, v); }
static void box_none(void) { bx0 = by0 = 1e9f; bx1 = by1 = -1e9f; }
static inline void look_at(P2 p, float r = 0) { is_ = mixedf(mixedf(is_, p.x), p.y); if (p.x - r < bx0) bx0 = p.x - r; if (p.x + r > bx1) bx1 = p.x + r; if (p.y - r < by0) by0 = p.y - r; if (p.y + r > by1) by1 = p.y + r; }
static void look_shape(uint32_t is, float more) {
    if (nfresh >= SHAPES) { nfresh = SHAPES + 1; return; } const auto in = [](float v, int most) { return (int16_t)(v > 0 ? v < most ? v : most : 0); };   /* not a number: 0 */
    at_cut[nfresh] = (int16_t)st.nth; fresh_marks[nfresh++] = (Mark){ is, in(floorf(bx0 - more), W), in(floorf(by0 - more), H), in(ceilf(bx1 + more), W), in(ceilf(by1 + more), H) };
}
static void again_(const Mark *m) { for (int y = m->y0; y < m->y1; y++) { if (m->x0 < from_[y]) from_[y] = m->x0; if (m->x1 > to_[y]) to_[y] = m->x1; } }
static bool reaches(const Mark *m) { for (int y = m->y0 > first_ ? m->y0 : first_; y < m->y1 && y < last_row; y++) if (m->x0 < to_[y] && m->x1 > from_[y]) return true; return false; }
/* what differs between two pictures: the same place in the order, or, where one has more shapes, all between what they have in common at the start and at the end */
template <class F> static void differ(const Marks *a, const Mark *b, int nb, F f) {
    int i = 0, k = 0; const int na = a->n; if (na == nb) { for (i = 0; i < nb; i++) if (a->m[i].is != b[i].is) { f(&a->m[i]); f(&b[i]); } return; }
    while (i < na && i < nb && a->m[i].is == b[i].is) i++; while (k < na - i && k < nb - i && a->m[na - 1 - k].is == b[nb - 1 - k].is) k++; for (int j = i; j < na - k; j++) f(&a->m[j]); for (int j = i; j < nb - k; j++) f(&b[j]);
}
static P2 on(float x, float y) { return (P2){ st.m[0] * x + st.m[2] * y + st.m[4], st.m[1] * x + st.m[3] * y + st.m[5] }; }
static void put(P2 p) { if (!(fabsf(p.x) < 1e5f && fabsf(p.y) < 1e5f)) p = npt ? last : (P2){ 0, 0 }; if (npt == cpt) { const int c = cpt ? cpt * 2 : 512; P2 *n = (P2 *)BIG(c * sizeof *n); if (!n) { if (npt) pt[npt - 1] = last = p; return; } cpt = c; if (npt) memcpy(n, pt, npt * sizeof *n); free(pt); pt = n; } pt[npt++] = p; last = p; }
static void begin(P2 p) { if (nsub && sub[nsub - 1].at == npt - 1) npt--, nsub--; if (nsub < 64) { sub[nsub].at = npt; sub[nsub++].shut = false; } put(p); }
static void to(P2 p) { if (!nsub || sub[nsub - 1].shut) begin(nsub && sub[nsub - 1].at < npt ? pt[sub[nsub - 1].at] : p); put(p); }
static int bits(float l) { if (!(l < 1e5f)) return 2; int n = (int)(sqrtf(l) * .9f) + 2; return n > 20 ? 20 : n; }
static void quad(P2 c, P2 e) { P2 a = last; int n = bits(hyp(c.x - a.x, c.y - a.y) + hyp(e.x - c.x, e.y - c.y)); for (int i = 1; i <= n; i++) { float t = (float)i / n, u = 1 - t; to((P2){ u * u * a.x + 2 * u * t * c.x + t * t * e.x, u * u * a.y + 2 * u * t * c.y + t * t * e.y }); } }
static void cube(P2 b, P2 c, P2 e) { P2 a = last; int n = bits(hyp(b.x - a.x, b.y - a.y) + hyp(c.x - b.x, c.y - b.y) + hyp(e.x - c.x, e.y - c.y)) + 2; for (int i = 1; i <= n; i++) { float t = (float)i / n, u = 1 - t, q = u * u * u, r = 3 * u * u * t, s = 3 * u * t * t, v = t * t * t; to((P2){ q * a.x + r * b.x + s * c.x + v * e.x, q * a.y + r * b.y + s * c.y + v * e.y }); } }
static float size(void) { return sqrtf(fabsf(st.m[0] * st.m[3] - st.m[1] * st.m[2])); }
static void ellipse(float x, float y, float a, float b, float turn, float a0, float a1, bool back) {
    if (!(fabsf(a0) < 1e4f && fabsf(a1) < 1e4f && a < 1e5f && b < 1e5f)) return; float d = a1 - a0; if (!back) { if (d >= 2 * PI_) d = 2 * PI_; else { while (d < 0) d += 2 * PI_; } } else { if (d <= -2 * PI_) d = -2 * PI_; else while (d > 0) d -= 2 * PI_; }
    float r = mx(a, b) * size(); int n = (int)(sqrtf(r) * 5.f * fabsf(d) / (2 * PI_)) + 4; if (n > 72) n = 72; float ct = cosf(turn), s = sinf(turn);
    for (int i = 0; i <= n; i++) { float t = a0 + d * i / n, u = cosf(t) * a, v = sinf(t) * b; P2 p = on(x + u * ct - v * s, y + u * s + v * ct); if (!i && (!nsub || sub[nsub - 1].shut)) begin(p); else to(p); }
}
static void shut(void) { if (nsub) sub[nsub - 1].shut = true; }
static void box(float x, float y, float w, float h, float r) {
    r = mn(r, mn(fabsf(w), fabsf(h)) / 2); if (r <= 0) { begin(on(x, y)); to(on(x + w, y)); to(on(x + w, y + h)); to(on(x, y + h)); shut(); return; }
    begin(on(x + r, y)); to(on(x + w - r, y)); ellipse(x + w - r, y + r, r, r, 0, -PI_ / 2, 0, false); ellipse(x + w - r, y + h - r, r, r, 0, 0, PI_ / 2, false); ellipse(x + r, y + h - r, r, r, 0, PI_ / 2, PI_, false); ellipse(x + r, y + r, r, r, 0, PI_, 1.5f * PI_, false); shut();
}

/* ---- from edges to a picture ---- */
static void edge(P2 a, P2 b) {
    if (a.y == b.y) return; if (ned == ced) { const int c = ced ? ced * 2 : 512; Edge *n = (Edge *)BIG(c * sizeof *n); if (!n) return; ced = c; if (ned) memcpy(n, ed, ned * sizeof *n); free(ed); ed = n; }
    bool up = a.y > b.y; if (up) { P2 t = a; a = b; b = t; } if (b.y <= 0 || a.y >= H) return; ed[ned++] = (Edge){ a.x, a.y, b.y, (b.x - a.x) / (b.y - a.y), 0, (int8_t)(up ? -1 : 1) };
}
#define WMAX 480                                                           /* the widest and tallest picture, and how many edges one row can have */
#define HMAX 480
#define AMAX 512
static float acc[WMAX + 3];                                                /* what is covered: at each point, how much more than at the one before */
static inline void part(float x0, float x1, float h) {                     /* a piece of an edge inside one row, h high (with its sign): from x0 to x1 across */
    if (x0 > x1) { float t = x0; x0 = x1; x1 = t; } if (x1 <= 0) { acc[0] += h; return; } if (x0 >= W) return;
    if (x0 < 0) { float k = -x0 / (x1 - x0); acc[0] += h * k; h -= h * k; x0 = 0; } if (x1 > W) { float k = (W - x0) / (x1 - x0); h *= k; x1 = W; }
    int i = (int)x0, j = (int)x1; if (i == j) { float m = (x0 + x1) / 2 - i; acc[i] += h * (1 - m); acc[i + 1] += h * m; return; }
    float s = h / (x1 - x0), f = i + 1 - x0, a = .5f * s * f * f; acc[i] += a; if (j == i + 1) { float g = x1 - j, b = .5f * s * g * g; acc[i + 1] += h - a - b; acc[i + 2] += b; return; }
    acc[i + 1] += s * (1.5f - (x0 - i)) - a; for (int k = i + 2; k < j; k++) acc[k] += s; float g = x1 - j, b = .5f * s * g * g, all = a + (s * (1.5f - (x0 - i)) - a) + s * (j - i - 2); acc[j] += h - all - b; acc[j + 1] += b;
}
static inline uint16_t blend(uint16_t d, uint32_t c, int a) { uint32_t x = (d | (uint32_t)d << 16) & 0x07E0F81Fu; a = (a + 4) >> 3; return (uint16_t)((x = (x + (((c - x) * a) >> 5)) & 0x07E0F81Fu) | x >> 16); }
const uint16_t *js_canvas_ground; uint32_t js_canvas_ink[2], js_canvas_paper; bool js_canvas_pair;
static inline uint32_t wide_(uint16_t c) { return (c | (uint32_t)c << 16) & 0x07E0F81Fu; }
typedef struct { const uint8_t *cl; const uint16_t *g; uint8_t *mask; uint16_t *o; uint32_t wide; uint16_t col; float alpha; } Ink;
static inline void dot(const Ink *k, int x, float c) {
    c = fabsf(c); if (c < .004f) return; if (c > 1) c = 1; if (k->cl) c = c * k->cl[x] / 255.f; if (k->mask) { k->mask[x] = (uint8_t)(c * 255); return; }
    const int a = (int)(c * k->alpha * 256 + .5f); if (k->g) { if (a > 3) k->o[x] = a >= 252 ? k->g[x] : blend(k->o[x], wide_(k->g[x]), a); return; } if (a >= 252) k->o[x] = k->col; else if (a > 3) k->o[x] = blend(k->o[x], k->wide, a);
}
static inline void run(const Ink *k, int x, int e, float c) {               /* covered the same from x up to e: the inside of a shape, and most of what is painted */
    if (k->cl || k->mask) { for (; x < e; x++) dot(k, x, c); return; } c = fabsf(c); if (c < .004f) return; if (c > 1) c = 1; const int a = (int)(c * k->alpha * 256 + .5f); uint16_t *o = k->o + x, *z = k->o + e;
    if (k->g) { if (a >= 252) { if (e > x) memcpy(o, k->g + x, (size_t)(e - x) * 2); } else for (; a > 3 && x < e; x++) k->o[x] = blend(k->o[x], wide_(k->g[x]), a); return; }
    if (a >= 252) { if (((uintptr_t)o & 2) && o < z) *o++ = k->col; const uint32_t two = k->col | (uint32_t)k->col << 16; for (; o + 1 < z; o += 2) *(uint32_t *)o = two; if (o < z) *o = k->col; } else if (a > 3) for (; o < z; o++) *o = blend(*o, k->wide, a);
}
static void paint(uint32_t argb, uint8_t *mask) {                          /* all edges at hand, in one colour; or into a mask */
    if (!ned) return; if ((js_canvas_ground || js_canvas_pair) && !mask) { const uint32_t c = argb & 0xFFFFFF; if (c == JS_CANVAS_GROUND && !js_canvas_ground) argb = (argb & 0xFF000000u) | js_canvas_paper; else if (c == JS_CANVAS_INK || c == JS_CANVAS_HALF) argb = (argb & 0xFF000000u) | js_canvas_ink[c == JS_CANVAS_HALF]; }
    Ink in; in.alpha = (argb >> 24) / 255.f * st.alpha; in.col = (uint16_t)((argb >> 8 & 0xF800) | (argb >> 5 & 0x7E0) | (argb >> 3 & 0x1F)); in.wide = (in.col | (uint32_t)in.col << 16) & 0x07E0F81Fu; js_canvas_shapes++; if (!mask && !pic) return; const int cy0 = mask || st.cy0 > first_ ? st.cy0 : first_, cy1 = mask || st.cy1 < last_row ? st.cy1 : last_row; if (cy0 >= cy1) return;
    JS_OUT static int head[HMAX]; int top = H, end = 0;                           /* the edges that begin on each row */
    for (int i = 0; i < ned; i++) { const int y = ed[i].y0 < cy0 ? cy0 : (int)ed[i].y0; if (ed[i].y1 <= cy0 || y >= cy1) continue; if (y < top) { for (int k = y; k < (end ? top : y + 1); k++) head[k] = -1; top = y; if (!end) end = y + 1; } while (y >= end) head[end++] = -1; ed[i].next = head[y]; head[y] = i; }
    JS_OUT static struct Live { float x, x0, y0, y1, k, up; int16_t a, b; } act[AMAX]; int na = 0; const bool plain = !mask && !st.clip && in.alpha >= .996f && !(js_canvas_ground && (argb & 0xFFFFFF) == JS_CANVAS_GROUND);   /* those that cross this row; x: where it comes into the row; a, b: the points it covers there */
    const auto ends = [&](int y) { int k = 0; const float low = (float)(y + 1); for (int i = 0; i < na; i++) if (act[i].y1 > low) { if (k != i) act[k] = act[i]; k++; } na = k; };
    for (int y = top; y < cy1; y++) {
        if (y < end) for (int i = head[y]; i >= 0 && na < AMAX; i = ed[i].next) { const Edge *e = &ed[i]; Live *q = &act[na++]; q->x0 = e->x0; q->y0 = e->y0; q->y1 = e->y1; q->k = e->k; q->up = e->up; q->x = e->y0 < y ? e->x0 + (y - e->y0) * e->k : e->x0; } if (!na) { if (y >= end) break; continue; }
        const int cx0 = mask || st.cx0 > from_[y] ? st.cx0 : from_[y], cx1 = mask || st.cx1 < to_[y] ? st.cx1 : to_[y]; const float low = (float)(y + 1); if (cx0 >= cx1) { for (int i = 0; i < na; i++) if (act[i].y1 > low) act[i].x = act[i].x0 + (low - act[i].y0) * act[i].k; ends(y); continue; }   /* nothing new on this row */
        for (int i = 0; i < na; i++) {                          /* what each edge covers of this row, and between which points; kept in their order across, which hardly changes from row to row */
            Live *q = &act[i]; const float x0 = q->x, x1 = q->x0 + (mn(q->y1, low) - q->y0) * q->k; part(x0, x1, (mn(q->y1, low) - mx(q->y0, (float)y)) * q->up); q->x = x1;
            const float l = mn(x0, x1), h = mx(x0, x1); q->a = (int16_t)(l <= 0 ? 0 : l >= W ? W : (int)l); q->b = (int16_t)((h <= 0 ? 0 : h >= W ? W : (int)h) + 2); if (i && act[i - 1].a > q->a) { const Live t = *q; int j = i; do act[j] = act[j - 1]; while (--j && act[j - 1].a > t.a); act[j] = t; }
        }
        in.cl = st.clip ? st.clip + (y - st.cy0) * (st.cx1 - st.cx0) - st.cx0 : NULL; in.g = js_canvas_ground && !mask && (argb & 0xFFFFFF) == JS_CANVAS_GROUND ? js_canvas_ground + y * W : NULL; in.mask = mask ? mask + y * W : NULL; in.o = pic + y * W; float s = 0;
        for (int i = 0; i < na;) {
            int x = act[i].a, e = act[i].b; for (i++; i < na && act[i].a <= e; i++) if (act[i].b > e) e = act[i].b;
            for (; x < e && x < cx0; x++) { s += acc[x]; acc[x] = 0; }
            if (plain) for (; x < e && x < cx1; x++) { const float v = acc[x]; if (v != 0) { s += v; acc[x] = 0; } const float c = fabsf(s); if (c >= .984f) in.o[x] = in.col; else if (c > .0125f) in.o[x] = blend(in.o[x], in.wide, (int)(c * 256 + .5f)); }
            for (; x < e; x++) { s += acc[x]; acc[x] = 0; if (x < cx1) dot(&in, x, s); }
            if (i < na) run(&in, x < cx0 ? cx0 : x, act[i].a < cx1 ? act[i].a : cx1, s); else if (fabsf(s) > .01f) run(&in, x < cx0 ? cx0 : x, cx1, s);
        }
        ends(y);
    }
}
static void fill_edges(void) { ned = 0; for (int i = 0; i < nsub; i++) { int a = sub[i].at, b = i + 1 < nsub ? sub[i + 1].at : npt; for (int k = a + 1; k < b; k++) edge(pt[k - 1], pt[k]); if (b - a > 1) edge(pt[b - 1], pt[a]); } }
static void round_(P2 c, const P2 *ring, int n, bool flip) { for (int i = 0; i < n; i++) { P2 a = { c.x + ring[i].x, c.y + ring[i].y }, b = { c.x + ring[(i + 1) % n].x, c.y + ring[(i + 1) % n].y }; if (flip) edge(b, a); else edge(a, b); } }
static bool flip;                                                          /* the ground is mirrored: every edge goes the other way */
static inline void side_(P2 a, P2 b) { if (flip) edge(b, a); else edge(a, b); }
static float half[33];                                                     /* cos over half a turn */
static void cap_(P2 c, P2 a, P2 f, int k) {                                /* half a round of the pen: from c + a over c + f to c - a, in k steps */
    P2 was = { c.x + a.x, c.y + a.y }; for (int i = 1; i <= k; i++) { const int t = i * (32 / k); const float x = half[t], y = half[t > 16 ? t - 16 : 16 - t]; const P2 now = { c.x + x * a.x + y * f.x, c.y + x * a.y + y * f.y }; side_(was, now); was = now; }
}
static void stroke_edges(void) {                                           /* the pen is round, and as flat as the ground it draws on. A line is drawn round its outside, as one shape for as long as it bends only slightly; a sharp corner ends that, and gets a round of the pen */
    ned = 0; const float *m = st.m; float det = m[0] * m[3] - m[1] * m[2], r = st.w / 2; if (fabsf(det) < 1e-9f || r <= 0) return; flip = det < 0; if (!half[0]) for (int i = 0; i <= 32; i++) half[i] = cosf(PI_ * i / 32);
    const float dev = r * size(); const int half_n = dev < 1.5f ? 4 : dev < 9 ? 8 : dev < 45 ? 16 : 32; int n = (int)(sqrtf(dev) * 4) + 4; if (n > 40) n = 40; P2 ring[40]; bool made = false;
    auto corner = [&](P2 p) { if (!made) { made = true; for (int i = 0; i < n; i++) { float a = 2 * PI_ * i / n, x = cosf(a) * r, y = sinf(a) * r; ring[i] = (P2){ m[0] * x + m[2] * y, m[1] * x + m[3] * y }; } } round_(p, ring, n, flip); };
    for (int i = 0; i < nsub; i++) {
        const int a = sub[i].at, b = i + 1 < nsub ? sub[i + 1].at : npt, cnt = b - a; const bool loop = sub[i].shut, cap = st.cap == 1 && !loop; P2 was = { 0, 0 }, o0 = was, f0 = was, L = was, R = was, end = was; bool have = false;
        for (int k = 0; k < cnt - (loop ? 0 : 1); k++) {
            const P2 p = pt[a + k], q = pt[a + (k + 1) % cnt]; const float dx = q.x - p.x, dy = q.y - p.y; if (dx * dx + dy * dy < 1e-6f) continue; float ux = (m[3] * dx - m[2] * dy) / det, uy = (-m[1] * dx + m[0] * dy) / det; const float l = r / hyp(ux, uy); ux *= l; uy *= l;
            const P2 o = { -m[0] * uy + m[2] * ux, -m[1] * uy + m[3] * ux }, f = { m[0] * ux + m[2] * uy, m[1] * ux + m[3] * uy };
            if (have && fabsf(was.x * uy - was.y * ux) < .35f * r * r && was.x * ux + was.y * uy > 0) { const P2 c = { (o0.x + o.x) / 2, (o0.y + o.y) / 2 }, l1 = { p.x - c.x, p.y - c.y }, r1 = { p.x + c.x, p.y + c.y }; side_(L, l1); side_(r1, R); L = l1; R = r1; }
            else {
                if (have) { const P2 l1 = { p.x - o0.x, p.y - o0.y }, r1 = { p.x + o0.x, p.y + o0.y }; side_(L, l1); side_(l1, r1); side_(r1, R); corner(p); } else if (loop) corner(p);
                L = (P2){ p.x - o.x, p.y - o.y }; R = (P2){ p.x + o.x, p.y + o.y }; if (!have && cap) cap_(p, o, (P2){ -f.x, -f.y }, half_n); else side_(R, L);
            }
            was = (P2){ ux, uy }; o0 = o; f0 = f; end = q; have = true;
        }
        if (have) { const P2 l1 = { end.x - o0.x, end.y - o0.y }, r1 = { end.x + o0.x, end.y + o0.y }; side_(L, l1); side_(r1, R); if (cap) cap_(end, (P2){ -o0.x, -o0.y }, f0, half_n); else side_(l1, r1); } else if (cnt && st.cap == 1) corner(pt[a]);
    }
}
static void clip(void) {
    if (looks) st.cut = mixed(st.cut, is_); const int nth = ++ncuts; if (looks && nth < CLIPS) cuts[nth] = { (int16_t)st.nth, false }; st.nth = nth < CLIPS ? nth : 0; if (looks || (nth < CLIPS && !cuts[nth].used)) return;
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f; for (int i = 0; i < npt; i++) { x0 = mn(x0, pt[i].x); y0 = mn(y0, pt[i].y); x1 = mx(x1, pt[i].x); y1 = mx(y1, pt[i].y); } if (x0 <= .5f && y0 <= .5f && x1 >= W - .5f && y1 >= H - .5f) return;   /* the whole round screen: the glass does that itself */
    int a = (int)mx(floorf(x0), (float)st.cx0), b = (int)mx(floorf(y0), (float)st.cy0), c = (int)mn(ceilf(x1), (float)st.cx1), d = (int)mn(ceilf(y1), (float)st.cy1); if (c <= a || d <= b) { st.cx1 = st.cx0; st.cy1 = st.cy0; return; }
    static uint8_t *full; static int fz; if (fz < W * H) { free(full); full = (uint8_t *)BIG(W * H); fz = full ? W * H : 0; if (!full) { npt = nsub = 0; return; } } for (int y = b; y < d; y++) memset(full + y * W + a, 0, c - a); fill_edges(); float al = st.alpha; st.alpha = 1; paint(0xFF000000u, full); st.alpha = al;
    uint8_t *n = (uint8_t *)BIG((c - a) * (d - b)); if (!n) return; for (int y = b; y < d; y++) memcpy(n + (y - b) * (c - a), full + y * W + a, c - a); free(st.clip); st.clip = n; st.cx0 = a; st.cy0 = b; st.cx1 = c; st.cy1 = d;
}
static void save(void) { if (depth >= 12) { js_bad("save"); return; } stack[depth++] = st; if (st.clip) { int z = (st.cx1 - st.cx0) * (st.cy1 - st.cy0); uint8_t *c = (uint8_t *)BIG(z); if (c) memcpy(c, st.clip, z); st.clip = c; } }
static void restore(void) { if (!depth) { js_bad("restore"); return; } free(st.clip); st = stack[--depth]; }
static void times(float a, float b, float c, float d, float e, float f) { float *m = st.m, n[6] = { m[0] * a + m[2] * b, m[1] * a + m[3] * b, m[0] * c + m[2] * d, m[1] * c + m[3] * d, m[0] * e + m[2] * f + m[4], m[1] * e + m[3] * f + m[5] }; memcpy(m, n, sizeof n); }

static int16_t *at_path;                                                   /* of each shape: which path it is made of; -1: of none */
static bool own_shape(void) { const int i = shape_++; return i >= nfresh || nfresh > SHAPES || reaches(&fresh_marks[i]); }   /* for a shape without a path */
static void draw(int m, int n, const float *a, const char *t) {
    if (skips) switch (m) { case M_closePath: case M_moveTo: case M_lineTo: case M_quadraticCurveTo: case M_bezierCurveTo: case M_arc: case M_ellipse: case M_roundRect: case M_rect: return; case M_fill: case M_stroke: shape_++; return; }
    switch (m) {
    case M_beginPath: npt = nsub = 0; path_++; skips = path_ < SHAPES && !wanted[path_]; break; case M_closePath: shut(); break; case M_moveTo: begin(on(a[0], a[1])); break; case M_lineTo: to(on(a[0], a[1])); break;
    case M_quadraticCurveTo: quad(on(a[0], a[1]), on(a[2], a[3])); break; case M_bezierCurveTo: cube(on(a[0], a[1]), on(a[2], a[3]), on(a[4], a[5])); break;
    case M_arc: ellipse(a[0], a[1], a[2], a[2], 0, a[3], a[4], n > 5 && a[5] != 0); break; case M_ellipse: ellipse(a[0], a[1], a[2], a[3], a[4], a[5], a[6], n > 7 && a[7] != 0); break;
    case M_roundRect: box(a[0], a[1], a[2], a[3], a[4]); break; case M_rect: box(a[0], a[1], a[2], a[3], 0); break;
    case M_fill: if (own_shape()) { fill_edges(); paint(st.fill, NULL); } break; case M_stroke: if (own_shape()) { stroke_edges(); paint(st.line, NULL); } break;
    case M_save: save(); break; case M_restore: restore(); break; case M_translate: times(1, 0, 0, 1, a[0], a[1]); break; case M_scale: times(a[0], 0, 0, a[1], 0, 0); break; case M_rotate: { float c = cosf(a[0]), s = sinf(a[0]); times(c, s, -s, c, 0, 0); break; }
    case M_setTransform: for (int i = 0; i < 6; i++) st.m[i] = a[i]; break; case M_clip: clip(); break; case M_clearRect: break;
    case M_fillRect: if (own_shape()) { P2 *p = pt; int k = npt, q = nsub, c = cpt; P2 l = last; auto s0 = sub[0]; pt = NULL; npt = nsub = cpt = 0; box(a[0], a[1], a[2], a[3], 0); fill_edges(); paint(st.fill, NULL); free(pt); pt = p; npt = k; nsub = q; cpt = c; last = l; sub[0] = s0; break; }
    case M_fillText: if (js_canvas_text && t && own_shape()) { P2 p = on(a[1], a[2]); js_canvas_text(pic, W, H, t, p.x, p.y, st.px * size(), st.weight, st.align, st.middle, st.fill, st.alpha); } break;
    case SET_FILL: case SET_LINE: { uint32_t c; memcpy(&c, a, 4); *(m == SET_FILL ? &st.fill : &st.line) = c; break; } case SET_ALPHA: st.alpha = a[0]; break; case SET_WIDTH: st.w = a[0]; break; case SET_CAP: st.cap = (int)a[0]; break;
    case SET_FONT: st.px = a[0]; st.weight = (int)a[1]; break; case SET_ALIGN: st.align = (int)a[0]; break; case SET_MIDDLE: st.middle = (int)a[0]; break; }
}
/* one line of the list, only looked at: the path's points, as they are on the screen, make its number and its box */
static void look_(int m, int n, const float *a, const char *t) {
    const float *const q = st.m, wide = hyp(q[0], q[1]) + hyp(q[2], q[3]); is_ = mixed(is_, (uint32_t)m); const auto pen = [&] { return mixedf(st.cut, st.alpha); };
    switch (m) {
    case M_beginPath: is_ = 77; box_none(); if (path_ < SHAPES) wanted[++path_] = 0; break; case M_closePath: break; case M_moveTo: case M_lineTo: look_at(on(a[0], a[1])); break;
    case M_quadraticCurveTo: look_at(on(a[0], a[1])); look_at(on(a[2], a[3])); break; case M_bezierCurveTo: look_at(on(a[0], a[1])); look_at(on(a[2], a[3])); look_at(on(a[4], a[5])); break;
    case M_arc: case M_ellipse: { for (int i = 2; i < 8; i++) is_ = mixedf(is_, a[i]); for (int i = 0; i < 4; i++) is_ = mixedf(is_, q[i]); look_at(on(a[0], a[1]), (m == M_arc ? a[2] : mx(a[2], a[3])) * wide); break; }
    case M_roundRect: case M_rect: is_ = mixedf(is_, a[4]); look_at(on(a[0], a[1])); look_at(on(a[0] + a[2], a[1])); look_at(on(a[0] + a[2], a[1] + a[3])); look_at(on(a[0], a[1] + a[3])); break;
    case M_fill: look_shape(mixed(mixed(is_, st.fill), pen()), 1); if (nfresh <= SHAPES) at_path[nfresh - 1] = (int16_t)path_; break;
    case M_stroke: { uint32_t h = mixedf(mixed(mixed(is_, st.line), pen()), st.w); h = mixed(h, (uint32_t)st.cap); for (int i = 0; i < 4; i++) h = mixedf(h, q[i]); look_shape(h, st.w / 2 * wide + 1); if (nfresh <= SHAPES) at_path[nfresh - 1] = (int16_t)path_; break; }
    case M_clip: clip(); wanted[path_] |= 2; break; case M_clearRect: break;
    case M_fillRect: { const uint32_t was = is_; const float b[4] = { bx0, by0, bx1, by1 }; is_ = 78; box_none(); look_at(on(a[0], a[1])); look_at(on(a[0] + a[2], a[1])); look_at(on(a[0] + a[2], a[1] + a[3])); look_at(on(a[0], a[1] + a[3])); look_shape(mixed(mixed(is_, st.fill), pen()), 1); if (nfresh <= SHAPES) at_path[nfresh - 1] = -1; is_ = was; bx0 = b[0]; by0 = b[1]; bx1 = b[2]; by1 = b[3]; break; }
    case M_fillText: if (js_canvas_text && t) { const uint32_t was = is_; const float b[4] = { bx0, by0, bx1, by1 }, px = st.px * size(), w = js_canvas_width ? js_canvas_width(t, px, st.weight) + px : W; is_ = mixed(79, (uint32_t)(uintptr_t)t); box_none(); look_at(on(a[1], a[2]), mx(w, px * 1.5f)); by0 = mx(by0, on(a[1], a[2]).y - px * 1.6f); by1 = mn(by1, on(a[1], a[2]).y + px * 1.6f);
        is_ = mixedf(mixed(mixed(is_, st.fill), pen()), px); is_ = mixed(is_, (uint32_t)(st.weight | st.align << 12 | st.middle << 16)); look_shape(is_, 1); if (nfresh <= SHAPES) at_path[nfresh - 1] = -1; is_ = was; bx0 = b[0]; by0 = b[1]; bx1 = b[2]; by1 = b[3]; } break;
    default: draw(m, n, a, t); }
}

/* ---- the script's side: what it calls is only written down, so that another core can draw it while the script goes on to the next picture ---- */
static int now_i; static struct { float alpha, w, px, size; int weight; } own, owns[12]; static int ownn;
static void note(int op, int n, const uint32_t *a) { JsList *l = &lists[now_i]; if (l->n + n + 1 > l->room) { const int r = l->room ? l->room * 2 : 8192; uint32_t *z = (uint32_t *)BIG(r * 4); if (!z) return; if (l->n) memcpy(z, l->w, l->n * 4); free(l->w); l->w = z; l->room = r; } l->w[l->n++] = (uint32_t)(op | n << 8); for (int i = 0; i < n; i++) l->w[l->n++] = a[i]; }
static void notef(int op, float a, float b = 0) { uint32_t w[2]; memcpy(w, &a, 4); memcpy(w + 1, &b, 4); note(op, 2, w); }
void js_canvas_drop(void) { for (JsList &l : lists) { free(l.w); l = {}; } for (Marks &q : marks) q.n = -1; }   /* what is written down names words of the script, so it goes with it */
void js_canvas_begin(void) { now_i ^= 1; lists[now_i].n = 0; ownn = 0; own = { 1, 1, 10, 1, 400 }; }
const JsList *js_canvas_list(void) { return &lists[now_i]; }
const int16_t *js_canvas_from = from_, *js_canvas_to = to_;
JsBox js_canvas_new(void) { return newest; }
void js_canvas_spoiled(const uint16_t *p) { for (Marks &q : marks) if (q.of == p) q.n = -1; marks[3].n = -1; newest = (JsBox){ 0, 0, W, H }; }
static void marks_free(void) { for (Marks &q : marks) { free(q.m); q = {}; } free(fresh_marks); free(wanted); free(at_path); free(at_cut); at_cut = NULL; fresh_marks = NULL; wanted = NULL; at_path = NULL; }
static bool marks_made(void) { if (fresh_marks) return true; fresh_marks = (Mark *)BIG(SHAPES * sizeof(Mark)); wanted = (uint8_t *)BIG(SHAPES + 2); at_path = (int16_t *)BIG(SHAPES * 2); at_cut = (int16_t *)BIG(SHAPES * 2); bool ok = fresh_marks && wanted && at_path && at_cut; for (Marks &q : marks) { q = {}; q.n = -1; q.m = (Mark *)BIG(SHAPES * sizeof(Mark)); ok = ok && q.m; } if (!ok) marks_free(); return ok; }
template <class F> static void each_line(const JsList *l, F f) { for (int i = 0; i < l->n;) { const uint32_t q = l->w[i++]; const int op = q & 255, n = q >> 8; const char *t = NULL; float a[8] = { 0 }; if (op == M_fillText) { const Str *s; memcpy(&s, &l->w[i + 2], sizeof s); t = s->c; memcpy(a + 1, &l->w[i], 8); } else memcpy(a, &l->w[i], (n < 8 ? n : 8) * 4); f(op, n, a, t); i += n; } }
void js_canvas_words(void (*f)(const Str *)) { for (const JsList &l : lists) for (int i = 0; i < l.n;) { const uint32_t q = l.w[i++]; if ((q & 255) == M_fillText) { const Str *s; memcpy(&s, &l.w[i + 2], sizeof s); f(s); } i += q >> 8; } }
bool js_canvas_all;
static void play_all(int w, int h) { for (int y = 0; y < h; y++) { from_[y] = 0; to_[y] = (int16_t)w; } first_ = 0; last_row = h; }
void js_canvas_play(const JsList *l, uint16_t *p, int w, int h) {
    js_canvas_on(p, w, h); newest = (JsBox){ 0, 0, w, h }; play_all(w, h); skips = false; nfresh = SHAPES + 1; path_ = SHAPES; ncuts = CLIPS; shape_ = 0; if (!marks_made()) { each_line(l, draw); return; }
    nfresh = path_ = ncuts = 0; wanted[0] = 2; is_ = 77; box_none(); looks = true; each_line(l, look_); looks = false; js_canvas_on(p, w, h); Marks *own = NULL; for (int i = 0; i < 3 && !own; i++) if (marks[i].of == p) own = &marks[i]; for (int i = 0; i < 3 && !own; i++) if (!marks[i].of) own = &marks[i];
    if (nfresh > SHAPES || path_ >= SHAPES || !own) { if (own) own->n = -1; marks[3].n = -1; skips = false; nfresh = SHAPES + 1; path_ = SHAPES; ncuts = CLIPS; shape_ = 0; each_line(l, draw); return; }
    if (js_canvas_all) { memset(wanted, 3, SHAPES + 2); for (auto &c : cuts) c.used = true; path_ = shape_ = ncuts = 0; skips = false; play_all(w, h); each_line(l, draw); return; }
    if (own->of == p && own->n >= 0) {
        for (int y = 0; y < h; y++) { from_[y] = (int16_t)w; to_[y] = 0; } differ(own, fresh_marks, nfresh, again_); first_ = h; last_row = 0; for (int y = 0; y < h; y++) if (from_[y] < to_[y]) { if (first_ == h) first_ = y; last_row = y + 1; }
    }
    for (int i = 0; i < nfresh; i++) if (((at_path[i] >= 0 && !(wanted[at_path[i]] & 1)) || (at_cut[i] && !cuts[at_cut[i]].used)) && reaches(&fresh_marks[i])) { if (at_path[i] >= 0) wanted[at_path[i]] |= 1; for (int c = at_path[i] >= 0 ? at_cut[i] : 0; c && !cuts[c].used; c = cuts[c].under) cuts[c].used = true; }
    if (marks[3].n >= 0) { JsBox b = { w, h, 0, 0 }; differ(&marks[3], fresh_marks, nfresh, [&](const Mark *m) { if (m->x0 >= m->x1 || m->y0 >= m->y1) return; if (m->x0 < b.x0) b.x0 = m->x0; if (m->y0 < b.y0) b.y0 = m->y0; if (m->x1 > b.x1) b.x1 = m->x1; if (m->y1 > b.y1) b.y1 = m->y1; }); newest = b; }
    path_ = shape_ = ncuts = 0; skips = false; if (first_ < last_row) each_line(l, draw);
    own->of = p; memcpy(own->m, fresh_marks, nfresh * sizeof *fresh_marks); own->n = nfresh; memcpy(marks[3].m, fresh_marks, nfresh * sizeof *fresh_marks); marks[3].n = nfresh;
}
V js_ctx_call(int m, int n, const V *v) {
#ifdef JS_LOG
    js_log(m, n, v);
#endif
    float a[8] = { 0 }; if (n > 8) n = 8; for (int i = 0; i < n; i++) a[i] = v[i].t == T_NUM ? v[i].f : v[i].t == T_BOOL ? (float)v[i].b : 0;
    switch (m) {
    case M_measureText: { static const Str *k[1]; k[0] = js_str("width"); const V w = N(js_canvas_width && v[0].t == T_STR ? js_canvas_width(v[0].s->c, own.px * own.size, own.weight) / mx(own.size, 1e-3f) : 0); return js_objlit(k, &w, 1); }
    case M_fillText: if (v[0].t == T_STR) { uint32_t w[4]; const Str *s = v[0].s; memcpy(w, a + 1, 8); memcpy(w + 2, &s, sizeof s); note(m, 2 + sizeof s / 4, w); } return UNDEF;
    case M_save: if (ownn < 12) owns[ownn++] = own; break; case M_restore: if (ownn) own = owns[--ownn]; break; case M_scale: own.size *= sqrtf(fabsf(a[0] * a[1])); break; case M_setTransform: own.size = sqrtf(fabsf(a[0] * a[3] - a[1] * a[2])); break; case M_clearRect: return UNDEF;
    case M_beginPath: case M_closePath: case M_moveTo: case M_lineTo: case M_quadraticCurveTo: case M_bezierCurveTo: case M_arc: case M_ellipse: case M_roundRect: case M_rect: case M_fill: case M_stroke: case M_clip: case M_translate: case M_rotate: case M_fillRect: break;
    default: js_bad("the canvas can't do that"); return UNDEF; }
    uint32_t w[8]; memcpy(w, a, sizeof w); note(m, n, w); return UNDEF;
}
V js_ctx_get(const Str *k) { if (!strcmp(k->c, "globalAlpha")) return N(own.alpha); if (!strcmp(k->c, "lineWidth")) return N(own.w); return UNDEF; }
void js_ctx_set(const Str *k, V v) {
#ifdef JS_LOG
    js_logset(k, v);
#endif
    const char *c = k->c, *t = v.t == T_STR ? v.s->c : ""; switch (c[0]) {
    case 'f': if (c[1] == 'i') { const uint32_t q = v.t == T_STR ? js_rgb(v.s) : 0; if (q) note(SET_FILL, 1, &q); } else if (*t) {
        own.weight = 400; if (*t >= '0' && *t <= '9') { char *e; float f = strtof(t, &e); if (e[0] == ' ' && e[1] >= '0' && e[1] <= '9') { own.weight = (int)f; f = strtof(e, NULL); } own.px = f; } notef(SET_FONT, own.px, own.weight); } break;
    case 's': { const uint32_t q = v.t == T_STR ? js_rgb(v.s) : 0; if (q) note(SET_LINE, 1, &q); break; } case 'g': own.alpha = num(v); notef(SET_ALPHA, own.alpha); break;
    case 'l': if (c[4] == 'W') { own.w = num(v); notef(SET_WIDTH, own.w); } else if (c[4] == 'C') notef(SET_CAP, t[0] == 'r'); break;
    case 't': if (c[4] == 'A') notef(SET_ALIGN, t[0] == 'c' ? 1 : t[0] == 'r' || t[0] == 'e' ? 2 : 0); else notef(SET_MIDDLE, t[0] == 'm'); break; }
}
