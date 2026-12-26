/* globe.c - see globe.h */
#include <math.h>
#include "globe.h"
#include "styles_defaults.h"
#include "globe_table.h"
#include "boards.h"
#define Q 12
#define T GLOBE_T
#define HALF_PI 1.57079633f
#define C (DOME_W / 2)
_Static_assert(T == 128 || T == 256, "the table's size");
#define T_BITS (T == 256 ? 8 : 7)
/* ---------- a place to its color and back ---------- */
/* The table is the surface folded flat, an octahedron opened into a square; past one of its sides comes the same side again, the other way along. Each place: red, green, blue and the gray
   it goes to, red lowest, already in the sizes that the drawing wants, 0 to 248 and green 0 to 252 */
static uint32_t place(int i, int j) {
    if (i < 0) { i = -1 - i; j = T - 1 - j; } else if (i >= T) { i = 2 * T - 1 - i; j = T - 1 - j; }
    if (j < 0) { j = -1 - j; i = T - 1 - i; } else if (j >= T) { j = 2 * T - 1 - j; i = T - 1 - i; }
    return GLOBE_TABLE[j * T + i];
}
static void on_surface(float lon, float lat, float c[4]) {    /* red, green, blue and gray, 0 to 1, between the four places round it */
    const float vx = cosf(lat) * sinf(lon), vy = sinf(lat), vz = cosf(lat) * cosf(lon), n = 1 / (fabsf(vx) + fabsf(vy) + fabsf(vz)); float u = vx * n, v = vz * n;
    if (vy < 0) { const float a = (1 - fabsf(v)) * (u < 0 ? -1 : 1), b = (1 - fabsf(u)) * (v < 0 ? -1 : 1); u = a; v = b; }
    const float X = (u + 1) * T / 2 - 0.5f, Y = (v + 1) * T / 2 - 0.5f; const int i = (int)floorf(X), j = (int)floorf(Y); const float f = X - i, g = Y - j; static const float most[4] = { 248, 252, 248, 248 };
    const uint32_t p[4] = { place(i, j), place(i + 1, j), place(i, j + 1), place(i + 1, j + 1) }; const float w[4] = { (1 - f) * (1 - g), f * (1 - g), (1 - f) * g, f * g };
    for (int k = 0; k < 4; k++) { c[k] = 0; for (int q = 0; q < 4; q++) c[k] += w[q] * (float)(p[q] >> 8 * k & 255); c[k] /= most[k]; }
}
static uint32_t rgb_of(const float c[4], float vivid) {
    uint32_t o = 0; for (int k = 0; k < 3; k++) { const int v = (int)lrintf(255 * (c[3] + (c[k] - c[3]) * vivid)); o = o << 8 | (uint32_t)(v < 0 ? 0 : v > 255 ? 255 : v); } return o;
}
uint32_t globe_color(const globe_at *a) { float c[4]; on_surface(a->lon, a->lat, c); return rgb_of(c, a->vivid); }
static float off_by(const float p[3], const float c[4], float *vivid) {   /* how far p stays from the line from c in to its gray, and where along it that is */
    float dot = 0, len = 0, far = 0; for (int k = 0; k < 3; k++) { dot += (p[k] - c[3]) * (c[k] - c[3]); len += (c[k] - c[3]) * (c[k] - c[3]); } const float t = len > 1e-6f ? dot / len : 0; *vivid = t < 0 ? 0 : t > 1 ? 1 : t;
    for (int k = 0; k < 3; k++) { const float d = p[k] - c[3] - (c[k] - c[3]) * *vivid; far += d * d; } return far;
}
void globe_find(uint32_t rgb, globe_at *a) {
    const float p[3] = { (rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f }, top = fmaxf(p[0], fmaxf(p[1], p[2])), low = fminf(p[0], fminf(p[1], p[2])); float c[4], t;
    if (top - low < 0.012f) { float s = -HALF_PI, n = HALF_PI; for (int i = 0; i < 20; i++) { const float m = (s + n) / 2; on_surface(a->lon, m, c); if (c[3] < (top + low) / 2) s = m; else n = m; } a->lat = (s + n) / 2; a->vivid = 0; return; }
    float best = 9; int at = 0;                              /* the nearest place of the table, then nearer and nearer round it */
    for (int i = 0; i < T * T; i++) { const uint32_t q = GLOBE_TABLE[i]; const float s[4] = { (q & 255) / 248.0f, (q >> 8 & 255) / 252.0f, (q >> 16 & 255) / 248.0f, (q >> 24) / 248.0f }, d = off_by(p, s, &t); if (d < best) { best = d; at = i; } }
    float u = (at % T + 0.5f) / T * 2 - 1, v = (at / T + 0.5f) / T * 2 - 1; const float y = 1 - fabsf(u) - fabsf(v); if (y < 0) { const float b = (1 - fabsf(v)) * (u < 0 ? -1 : 1), d = (1 - fabsf(u)) * (v < 0 ? -1 : 1); u = b; v = d; }
    a->lon = atan2f(u, v); a->lat = asinf(y / sqrtf(u * u + v * v + y * y)); on_surface(a->lon, a->lat, c); best = off_by(p, c, &a->vivid);
    for (float step = 3.0f / T; step > 0.0005f; step *= 0.6f) {
        const globe_at m = *a; const float wide = step / fmaxf(0.2f, cosf(m.lat));
        for (int k = 0; k < 9; k++) { const float lon = m.lon + (k % 3 - 1) * wide, lat = fmaxf(-HALF_PI, fminf(HALF_PI, m.lat + (k / 3 - 1) * step)); on_surface(lon, lat, c); const float d = off_by(p, c, &t); if (d < best) { best = d; *a = (globe_at){ lon, lat, t }; } }
    }
}
float globe_size(const globe_at *a) { return STY_GLOBE_R * (STY_GLOBE_CORE + (1 - STY_GLOBE_CORE) * a->vivid); }
bool globe_under(const globe_at *a, float x, float y, globe_at *to) {
    const float R = globe_size(a), X = (x - STY_GLOBE_X) / R, Y = -(y - STY_GLOBE_Y) / R, d = X * X + Y * Y; if (d > 1) return false; const float Z = sqrtf(1 - d), ca = cosf(a->lat), sa = sinf(a->lat);
    to->lat = asinf(fmaxf(-1, fminf(1, Y * ca + Z * sa))); to->lon = a->lon + atan2f(X, Z * ca - Y * sa); to->vivid = a->vivid; return true;
}

/* ---------- the page ---------- */
static uint16_t to565(uint32_t c) { return (uint16_t)((c >> 19 & 31) << 11 | (c >> 10 & 63) << 5 | (c >> 3 & 31)); }
void globe_look(globe_view *g, const globe_at *a, uint32_t own, uint32_t ink, int dome) {
    const float R = globe_size(a) * C, sl = sinf(a->lon), cl = cosf(a->lon), sa = sinf(a->lat), ca = cosf(a->lat), cx = C + STY_GLOBE_X * C, cy = C + STY_GLOBE_Y * C;
    const float m[3][3] = { { cl, -sa * sl, ca * sl }, { 0, ca, sa }, { -sl, -sa * cl, ca * cl } };   /* from the glass (right, up, toward you) to the globe's own (x, up, z) */
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) g->m[i][k] = (int32_t)lrintf(m[i][k] * (k < 2 ? 65536 / R * 16 : 4096));
    g->cx2 = (int32_t)lrintf(2 * cx); g->cy2 = (int32_t)lrintf(2 * cy); g->R = R; g->vivid = (int)lrintf(a->vivid * 256);
    dome_rim_set(&g->rim, cx, cy, R, DOME_SCREEN, dome, 1); dome_rim_plain(&g->rim, STY_GLOBE_LIT, STY_GLOBE_DEEP);
    float c[4]; on_surface(a->lon, a->lat, c); static const float most[3] = { 31, 63, 31 }; for (int k = 0; k < 3; k++) { g->gray[k] = (int32_t)lrintf(c[3] * most[k] * 2048); g->way[k] = (int32_t)lrintf((c[k] - c[3]) * most[k] * 2048); }
    uint32_t line = 0; for (int k = 16; k >= 0; k -= 8) { const float o = (float)(own >> k & 255), i = (float)(ink >> k & 255); line |= (uint32_t)lrintf(o + (i - o) * STY_GLOBE_SLIDE_LINE_INK) << k; } g->ink = to565(ink); g->line = to565(line);
    const float at = (STY_GLOBE_SLIDE_TO + (STY_GLOBE_SLIDE_FROM - STY_GLOBE_SLIDE_TO) * a->vivid) * 0.0174533f; g->kx = C + STY_GLOBE_SLIDE_R * C * cosf(at); g->ky = C + STY_GLOBE_SLIDE_R * C * sinf(at);
}
#define SPREAD 0x07E0F81Fu
static inline uint16_t mixed(uint16_t a, uint16_t b, uint32_t n) { const uint32_t c = ((a | (uint32_t)a << 16) & SPREAD) * (32 - n) + ((b | (uint32_t)b << 16) & SPREAD) * n + 0x02008010u, d = c >> 5 & SPREAD; return (uint16_t)(d | d >> 16); }   /* n 32nds of b over a */
/* How much of a pixel a circle covers, in 32nds, without a root: L is four times the square of its distance from the middle */
typedef struct { int32_t r2, per; } round_t;
static round_t round_of(float r) { return (round_t){ (int32_t)lrintf(4 * r * r), (int32_t)lrintf(4 * 65536 / r) }; }
static inline int32_t inside(const round_t *q, int32_t L) { const int32_t d = L - q->r2, near = 33 * 4 * 65536 / q->per; if (d > near) return 0; if (d < -near) return 32; const int32_t n = 16 - ((d * q->per) >> 16); return n < 0 ? 0 : n > 32 ? 32 : n; }

static void FAST_CODE globe_row(const globe_view *g, uint16_t *px, int y, int x1, int x2) {   /* px: the row's pixel 0 */
    const float R = g->R, fy = y + 0.5f - g->cy2 / 2.0f, out = (R + 0.5f) * (R + 0.5f) - fy * fy, in2 = (R - 0.5f) * (R - 0.5f) - fy * fy; if (out <= 0) return;
    const float h = sqrtf(out), i = in2 > 0 ? sqrtf(in2) : 0, cx = g->cx2 / 2.0f; int a = (int)ceilf(cx - h - 0.5f), b = (int)floorf(cx + h - 0.5f); const int c = in2 > 0 ? (int)ceilf(cx - i - 0.5f) : b + 1, d = in2 > 0 ? (int)floorf(cx + i - 0.5f) : a - 1;   /* from c to d it covers all of a pixel */
    a = a < x1 ? x1 : a; b = b > x2 ? x2 : b; if (a > b) return;
    const float fx = a + 0.5f - cx, per = 1024.0f * 65536 / (R * R); const round_t whole = round_of(R);
    int32_t q = (int32_t)((fx * fx + fy * fy) * per), dq = (int32_t)((2 * fx + 1) * per); const int32_t ddq = (int32_t)(2 * per);   /* the distance squared, step by step: 1024 * 65536 at the rim */
    int32_t X = (int32_t)(g->m[0][0] * fx - g->m[0][1] * fy), Y = (int32_t)(-g->m[1][1] * fy), Z = (int32_t)(g->m[2][0] * fx - g->m[2][1] * fy);   /* 20 bits after the point */
    const int32_t dX = g->m[0][0], dZ = g->m[2][0], zx = g->m[0][2], zy = g->m[1][2], zz = g->m[2][2], dy2 = 2 * y + 1 - g->cy2; const uint32_t v = (uint32_t)g->vivid, v1 = 256 - v; const uint8_t *const dot = GLOBE_DOTS[y & 7];
    for (int x = a; x <= b; x++, X += dX, Z += dZ, q += dq, dq += ddq) {
        const int32_t e = GLOBE_DEPTH[(q < 0 ? 0 : q < 1024 << 16 ? q : 1024 << 16) >> 16];
        const int32_t vx = (X + ((e * zx) >> 4)) >> 8, vy = (Y + ((e * zy) >> 4)) >> 8, vz = (Z + ((e * zz) >> 4)) >> 8;   /* 12 bits after the point, all three */
        const int32_t ax = vx < 0 ? -vx : vx, ay = vy < 0 ? -vy : vy, az = vz < 0 ? -vz : vz; int32_t n = (ax + ay + az - 4096) >> 2; n = n < 0 ? 0 : n > 768 ? 768 : n;
        const uint32_t one = GLOBE_ONE_OVER[n]; int32_t u = (int32_t)((uint32_t)ax * one >> 13), w = (int32_t)((uint32_t)az * one >> 13); if (u > 32767) u = 32767; if (w > 32767) w = 32767;   /* 0 to 32767 for 0 to 1 */
        if (vy < 0) { const int32_t t = 32767 - w; w = 32767 - u; u = t; }
        if (vx < 0) u = -u;
        if (vz < 0) w = -w;
        u = (u + 32768) >> (16 - T_BITS); w = (w + 32768) >> (16 - T_BITS);
        /* The table's red and blue go to 248 and its green to 252, so that with 8 more bits after the point the screen's own bits stand on top */
        const uint32_t p = GLOBE_TABLE[w << T_BITS | u], s = dot[x & 7], gray = (p >> 24) * v1, rb = (p & 0xFF00FF) * v + gray * 0x10001u + (s << 5 | 16) * 0x10001u, gg = (p >> 8 & 0xFF) * v + gray + (gray >> 6) + (s << 4 | 8);   /* p: red lowest */
        const uint16_t o = (uint16_t)((rb & 0xF800) | (gg >> 5 & 0x7E0) | rb >> 27);
        if (x >= c && x <= d) px[x] = o; else { const int32_t dx2 = 2 * x + 1 - g->cx2; px[x] = mixed(px[x], o, (uint32_t)inside(&whole, dx2 * dx2 + dy2 * dy2)); }
    }
}
static void FAST_CODE disc_row(uint16_t *px, int y, int x1, int x2, float cx, float cy, float r, float hole, uint16_t c) {   /* a filled circle, or with a hole a ring */
    const float dy = y + 0.5f - cy; if (fabsf(dy) > r + 1) return; int a = (int)(cx - r) - 1, b = (int)(cx + r) + 1; if (a < x1) a = x1; if (b > x2) b = x2;
    const round_t out = round_of(r), in = round_of(hole > 0 ? hole : 1); const int32_t X = (int32_t)lrintf(16 * cx), Y = (int32_t)lrintf(16 * dy), YY = Y * Y;
    for (int x = a; x <= b; x++) { const int32_t d = 16 * x + 8 - X, L = (d * d + YY) >> 6; int32_t n = inside(&out, L); if (n && hole > 0) n -= inside(&in, L); if (n > 0) px[x] = n == 32 ? c : mixed(px[x], c, (uint32_t)n); }
}
static void FAST_CODE slide_row(const globe_view *g, uint16_t *px, int y, int x1, int x2) {   /* the slider: an arc round the glass's middle with round ends, a line round it, gray at its foot and the vivid color at its top */
    const float r = STY_GLOBE_SLIDE_R * C, half = STY_GLOBE_SLIDE_W * C / 2, line = half + STY_GLOBE_SLIDE_LINE * C, to = STY_GLOBE_SLIDE_TO * 0.0174533f, ex = r * cosf(to), ey = r * sinf(to), dy = y + 0.5f - C; if (fabsf(dy) > ey + line + 1) return;
    const float ro = r + line + 1, ri = r - line - 1, i2 = ri * ri - dy * dy; int a = C + (int)(i2 > 0 ? sqrtf(i2) : 0) - 1, b = C + (int)sqrtf(ro * ro - dy * dy) + 1; const int end = C + (int)(ex - line) - 1; if (a < end) a = end; if (a < x1) a = x1; if (b > x2) b = x2;
    const round_t o1 = round_of(r + line), i1 = round_of(r - line), o0 = round_of(r + half), i0 = round_of(r - half), e1 = round_of(line), e0 = round_of(half); const int32_t YY = (2 * y + 1 - 2 * C) * (2 * y + 1 - 2 * C), ady = (int32_t)(fabsf(dy) * 1024), slope = (int32_t)(sinf(to) / cosf(to) * 512); const uint8_t *const dot = GLOBE_DOTS[y & 7];
    float t = 0.5f - dy / (2 * ey); t = t < 0 ? 0 : t > 1 ? 1 : t; int32_t c[3]; for (int k = 0; k < 3; k++) c[k] = g->gray[k] + (int32_t)((float)g->way[k] * t); const float ty = fabsf(dy) - ey; const int32_t TY = (int32_t)(4 * ty * ty);
    for (int x = a; x <= b; x++) {
        const int32_t d2 = 2 * x + 1 - 2 * C; int32_t n1, n0; if (d2 <= 0) continue;
        if (ady <= d2 * slope) { const int32_t L = d2 * d2 + YY; n1 = inside(&o1, L) - inside(&i1, L); n0 = n1 > 0 ? inside(&o0, L) - inside(&i0, L) : 0; }
        else { const float tx = d2 / 2.0f - ex; const int32_t L = (int32_t)(4 * tx * tx) + TY; n1 = inside(&e1, L); n0 = n1 > 0 ? inside(&e0, L) : 0; }   /* past its end: the round tip */
        if (n1 <= 0) continue;
        uint16_t p = n1 == 32 ? g->line : mixed(px[x], g->line, (uint32_t)n1);
        if (n0 > 0) { const int32_t s = dot[x & 7] * 32 + 16; int32_t q[3]; for (int k = 0; k < 3; k++) { const int32_t most = k == 1 ? 63 : 31; q[k] = (c[k] + s) >> 11; if (q[k] > most) q[k] = most; } const uint16_t o = (uint16_t)(q[0] << 11 | q[1] << 5 | q[2]); p = n0 == 32 ? o : mixed(p, o, (uint32_t)n0); }
        px[x] = p;
    }
}
void FAST_CODE globe_rows(const globe_view *g, uint16_t *px, int stride, int x1, int y1, int x2, int y2) {
    for (int y = y1; y <= y2; y++, px += stride) {
        uint16_t *const row = px - x1; globe_row(g, row, y, x1, x2); dome_rim_row(&g->rim, row, x1, x2, y);
        if (x2 > C) { slide_row(g, row, y, x1, x2); disc_row(row, y, x1, x2, g->kx, g->ky, STY_GLOBE_SLIDE_KNOB * C, 0, g->ink); }
        disc_row(row, y, x1, x2, g->cx2 / 2.0f, g->cy2 / 2.0f, (STY_GLOBE_RING_R + STY_GLOBE_RING_W / 2) * C, (STY_GLOBE_RING_R - STY_GLOBE_RING_W / 2) * C, g->ink);
    }
}
