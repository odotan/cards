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
typedef struct { float m[6]; uint32_t fill, line; float w, alpha, px; int cap, align, middle, weight; uint8_t *clip; int cx0, cy0, cx1, cy1; } State;
struct JsList { uint32_t *w; int n, room; }; static JsList lists[2];
static State st; JS_OUT static State stack[12]; static int depth; static uint16_t *pic; static int W, H;
static P2 *pt; static int npt, cpt; static struct { int at; bool shut; } sub[64]; static int nsub; static P2 last;   /* the path, already where it is on the screen */
static Edge *ed; static int ned, ced; js_canvas_text_t js_canvas_text; js_canvas_width_t js_canvas_width; int js_canvas_shapes;

static void js_canvas_on(uint16_t *p, int w, int h) { pic = p; W = w; H = h; if (depth) js_bad("save without restore"); while (depth) { free(st.clip); st = stack[--depth]; } free(st.clip); memset(&st, 0, sizeof st); st.m[0] = st.m[3] = 1; st.fill = st.line = 0xFF000000u; st.w = 1; st.alpha = 1; st.px = 10; st.weight = 400; st.cx1 = w; st.cy1 = h; npt = nsub = 0; js_canvas_shapes = 0; }
void js_canvas_free(void) { for (int i = 0; i < 2; i++) { free(lists[i].w); lists[i] = {}; } while (depth) { free(st.clip); st = stack[--depth]; } free(st.clip); st.clip = NULL; free(pt); free(ed); pt = NULL; ed = NULL; npt = cpt = ned = ced = 0; }

static P2 on(float x, float y) { return (P2){ st.m[0] * x + st.m[2] * y + st.m[4], st.m[1] * x + st.m[3] * y + st.m[5] }; }
static void put(P2 p) { if (npt == cpt) { const int c = cpt ? cpt * 2 : 512; P2 *n = (P2 *)BIG(c * sizeof *n); if (!n) { if (npt) pt[npt - 1] = last = p; return; } cpt = c; if (npt) memcpy(n, pt, npt * sizeof *n); free(pt); pt = n; } pt[npt++] = p; last = p; }
static void begin(P2 p) { if (nsub && sub[nsub - 1].at == npt - 1) npt--, nsub--; if (nsub < 64) { sub[nsub].at = npt; sub[nsub++].shut = false; } put(p); }
static void to(P2 p) { if (!nsub || sub[nsub - 1].shut) begin(nsub && sub[nsub - 1].at < npt ? pt[sub[nsub - 1].at] : p); put(p); }
static int bits(float l) { int n = (int)(sqrtf(l) * .9f) + 2; return n > 20 ? 20 : n; }
static void quad(P2 c, P2 e) { P2 a = last; int n = bits(hyp(c.x - a.x, c.y - a.y) + hyp(e.x - c.x, e.y - c.y)); for (int i = 1; i <= n; i++) { float t = (float)i / n, u = 1 - t; to((P2){ u * u * a.x + 2 * u * t * c.x + t * t * e.x, u * u * a.y + 2 * u * t * c.y + t * t * e.y }); } }
static void cube(P2 b, P2 c, P2 e) { P2 a = last; int n = bits(hyp(b.x - a.x, b.y - a.y) + hyp(c.x - b.x, c.y - b.y) + hyp(e.x - c.x, e.y - c.y)) + 2; for (int i = 1; i <= n; i++) { float t = (float)i / n, u = 1 - t, q = u * u * u, r = 3 * u * u * t, s = 3 * u * t * t, v = t * t * t; to((P2){ q * a.x + r * b.x + s * c.x + v * e.x, q * a.y + r * b.y + s * c.y + v * e.y }); } }
static float size(void) { return sqrtf(fabsf(st.m[0] * st.m[3] - st.m[1] * st.m[2])); }
static void ellipse(float x, float y, float a, float b, float turn, float a0, float a1, bool back) {
    float d = a1 - a0; if (!back) { if (d >= 2 * PI_) d = 2 * PI_; else { while (d < 0) d += 2 * PI_; } } else { if (d <= -2 * PI_) d = -2 * PI_; else while (d > 0) d -= 2 * PI_; }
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
const uint16_t *js_canvas_ground;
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
    if (!ned) return; Ink in; in.alpha = (argb >> 24) / 255.f * st.alpha; in.col = (uint16_t)((argb >> 8 & 0xF800) | (argb >> 5 & 0x7E0) | (argb >> 3 & 0x1F)); in.wide = (in.col | (uint32_t)in.col << 16) & 0x07E0F81Fu; js_canvas_shapes++; if (!mask && !pic) return;
    JS_OUT static int head[HMAX]; int top = H, end = 0;                           /* the edges that begin on each row */
    for (int i = 0; i < ned; i++) { const int y = ed[i].y0 < st.cy0 ? st.cy0 : (int)ed[i].y0; if (ed[i].y1 <= st.cy0 || y >= st.cy1) continue; if (y < top) { for (int k = y; k < (end ? top : y + 1); k++) head[k] = -1; top = y; if (!end) end = y + 1; } while (y >= end) head[end++] = -1; ed[i].next = head[y]; head[y] = i; }
    static struct { int e; int16_t a, b; } act[AMAX]; int na = 0;
    for (int y = top; y < st.cy1; y++) {
        if (y < end) for (int i = head[y]; i >= 0 && na < AMAX; i = ed[i].next) act[na++].e = i; if (!na) { if (y >= end) break; continue; }
        int k = 0; for (int i = 0; i < na; i++) {                          /* what each edge covers of this row, and between which points; kept in their order across, which hardly changes from row to row */
            const Edge *e = &ed[act[i].e]; const float a = mx(e->y0, (float)y), b = mn(e->y1, (float)(y + 1)); if (b <= a) continue; const float x0 = e->x0 + (a - e->y0) * e->k, x1 = e->x0 + (b - e->y0) * e->k; part(x0, x1, (b - a) * e->up);
            auto q = act[i]; const float l = mn(x0, x1), h = mx(x0, x1); q.a = (int16_t)(l <= 0 ? 0 : l >= W ? W : (int)l); q.b = (int16_t)((h <= 0 ? 0 : h >= W ? W : (int)h) + 2); int j = k++; while (j && act[j - 1].a > q.a) { act[j] = act[j - 1]; j--; } act[j] = q;
        }
        na = k; in.cl = st.clip ? st.clip + (y - st.cy0) * (st.cx1 - st.cx0) - st.cx0 : NULL; in.g = js_canvas_ground && !mask && (argb & 0xFFFFFF) == JS_CANVAS_GROUND ? js_canvas_ground + y * W : NULL; in.mask = mask ? mask + y * W : NULL; in.o = pic + y * W; float s = 0;
        for (int i = 0; i < na;) {
            int x = act[i].a, e = act[i].b; for (i++; i < na && act[i].a <= e; i++) if (act[i].b > e) e = act[i].b;
            for (; x < e; x++) { s += acc[x]; acc[x] = 0; if (x >= st.cx0 && x < st.cx1) dot(&in, x, s); } if (i < na) run(&in, x < st.cx0 ? st.cx0 : x, act[i].a < st.cx1 ? act[i].a : st.cx1, s); else if (fabsf(s) > .01f) run(&in, x < st.cx0 ? st.cx0 : x, st.cx1, s);
        }
        k = 0; for (int i = 0; i < na; i++) if (ed[act[i].e].y1 > y + 1) act[k++] = act[i]; na = k;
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
    float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f; for (int i = 0; i < npt; i++) { x0 = mn(x0, pt[i].x); y0 = mn(y0, pt[i].y); x1 = mx(x1, pt[i].x); y1 = mx(y1, pt[i].y); } if (x0 <= .5f && y0 <= .5f && x1 >= W - .5f && y1 >= H - .5f) return;   /* the whole round screen: the glass does that itself */
    int a = (int)mx(floorf(x0), (float)st.cx0), b = (int)mx(floorf(y0), (float)st.cy0), c = (int)mn(ceilf(x1), (float)st.cx1), d = (int)mn(ceilf(y1), (float)st.cy1); if (c <= a || d <= b) { st.cx1 = st.cx0; st.cy1 = st.cy0; return; }
    static uint8_t *full; static int fz; if (fz < W * H) { free(full); full = (uint8_t *)BIG(W * H); fz = full ? W * H : 0; if (!full) { npt = nsub = 0; return; } } for (int y = b; y < d; y++) memset(full + y * W + a, 0, c - a); fill_edges(); float al = st.alpha; st.alpha = 1; paint(0xFF000000u, full); st.alpha = al;
    uint8_t *n = (uint8_t *)BIG((c - a) * (d - b)); if (!n) return; for (int y = b; y < d; y++) memcpy(n + (y - b) * (c - a), full + y * W + a, c - a); free(st.clip); st.clip = n; st.cx0 = a; st.cy0 = b; st.cx1 = c; st.cy1 = d;
}
static void save(void) { if (depth >= 12) { js_bad("save"); return; } stack[depth++] = st; if (st.clip) { int z = (st.cx1 - st.cx0) * (st.cy1 - st.cy0); uint8_t *c = (uint8_t *)BIG(z); if (c) memcpy(c, st.clip, z); st.clip = c; } }
static void restore(void) { if (!depth) { js_bad("restore"); return; } free(st.clip); st = stack[--depth]; }
static void times(float a, float b, float c, float d, float e, float f) { float *m = st.m, n[6] = { m[0] * a + m[2] * b, m[1] * a + m[3] * b, m[0] * c + m[2] * d, m[1] * c + m[3] * d, m[0] * e + m[2] * f + m[4], m[1] * e + m[3] * f + m[5] }; memcpy(m, n, sizeof n); }

static void draw(int m, int n, const float *a, const char *t) {
    switch (m) {
    case M_beginPath: npt = nsub = 0; break; case M_closePath: shut(); break; case M_moveTo: begin(on(a[0], a[1])); break; case M_lineTo: to(on(a[0], a[1])); break;
    case M_quadraticCurveTo: quad(on(a[0], a[1]), on(a[2], a[3])); break; case M_bezierCurveTo: cube(on(a[0], a[1]), on(a[2], a[3]), on(a[4], a[5])); break;
    case M_arc: ellipse(a[0], a[1], a[2], a[2], 0, a[3], a[4], n > 5 && a[5] != 0); break; case M_ellipse: ellipse(a[0], a[1], a[2], a[3], a[4], a[5], a[6], n > 7 && a[7] != 0); break;
    case M_roundRect: box(a[0], a[1], a[2], a[3], a[4]); break; case M_rect: box(a[0], a[1], a[2], a[3], 0); break;
    case M_fill: fill_edges(); paint(st.fill, NULL); break; case M_stroke: stroke_edges(); paint(st.line, NULL); break; case M_clip: clip(); break;
    case M_save: save(); break; case M_restore: restore(); break; case M_translate: times(1, 0, 0, 1, a[0], a[1]); break; case M_scale: times(a[0], 0, 0, a[1], 0, 0); break; case M_rotate: { float c = cosf(a[0]), s = sinf(a[0]); times(c, s, -s, c, 0, 0); break; }
    case M_setTransform: for (int i = 0; i < 6; i++) st.m[i] = a[i]; break; case M_clearRect: break;
    case M_fillRect: { P2 *p = pt; int k = npt, q = nsub, c = cpt; P2 l = last; auto s0 = sub[0]; pt = NULL; npt = nsub = cpt = 0; box(a[0], a[1], a[2], a[3], 0); fill_edges(); paint(st.fill, NULL); free(pt); pt = p; npt = k; nsub = q; cpt = c; last = l; sub[0] = s0; break; }
    case M_fillText: if (js_canvas_text && t) { P2 p = on(a[1], a[2]); js_canvas_text(pic, W, H, t, p.x, p.y, st.px * size(), st.weight, st.align, st.middle, st.fill, st.alpha); } break;
    case SET_FILL: case SET_LINE: { uint32_t c; memcpy(&c, a, 4); *(m == SET_FILL ? &st.fill : &st.line) = c; break; } case SET_ALPHA: st.alpha = a[0]; break; case SET_WIDTH: st.w = a[0]; break; case SET_CAP: st.cap = (int)a[0]; break;
    case SET_FONT: st.px = a[0]; st.weight = (int)a[1]; break; case SET_ALIGN: st.align = (int)a[0]; break; case SET_MIDDLE: st.middle = (int)a[0]; break; }
}

/* ---- the script's side: what it calls is only written down, so that another core can draw it while the script goes on to the next picture ---- */
static int now_i; static struct { float alpha, w, px, size; int weight; } own, owns[12]; static int ownn;
static void note(int op, int n, const uint32_t *a) { JsList *l = &lists[now_i]; if (l->n + n + 1 > l->room) { const int r = l->room ? l->room * 2 : 8192; uint32_t *z = (uint32_t *)BIG(r * 4); if (!z) return; if (l->n) memcpy(z, l->w, l->n * 4); free(l->w); l->w = z; l->room = r; } l->w[l->n++] = (uint32_t)(op | n << 8); for (int i = 0; i < n; i++) l->w[l->n++] = a[i]; }
static void notef(int op, float a, float b = 0) { uint32_t w[2]; memcpy(w, &a, 4); memcpy(w + 1, &b, 4); note(op, 2, w); }
void js_canvas_drop(void) { for (JsList &l : lists) { free(l.w); l = {}; } }   /* what is written down names words of the script, so it goes with it */
void js_canvas_begin(void) { now_i ^= 1; lists[now_i].n = 0; ownn = 0; own = { 1, 1, 10, 1, 400 }; }
const JsList *js_canvas_list(void) { return &lists[now_i]; }
void js_canvas_play(const JsList *l, uint16_t *p, int w, int h) {
    js_canvas_on(p, w, h); for (int i = 0; i < l->n;) { const uint32_t q = l->w[i++]; const int op = q & 255, n = q >> 8; const char *t = NULL; float a[8] = { 0 }; if (op == M_fillText) { const Str *s; memcpy(&s, &l->w[i + 2], sizeof s); t = s->c; memcpy(a + 1, &l->w[i], 8); } else memcpy(a, &l->w[i], (n < 8 ? n : 8) * 4); draw(op, n, a, t); i += n; }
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
