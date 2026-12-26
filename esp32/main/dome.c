/* dome.c - Display > Dome. The curve is one number a point, 1 where it faces the light to -1 away from it; a point goes that far,
   times the strength, toward its own colour's light or deep tone.
   The glass: the curve is one still picture of a byte a pixel, the top bit for toward the light, the rest 0 to 32, with an 8 by 8
   pattern of dots worked in so that no bands show in 16-bit colour. Each pixel looks up the tone of the colour under it, so the
   arc, the marbles and whatever slides in are each shaded in their own. A tone is worked out the first time its colour is seen.
   Most of the glass is never touched: first and last say which pixels of a row are left alone.
   Marbles and coins: a ready picture for each size and colour, drawn in place of the plain circle. */
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include "dome.h"
#include "styles_defaults.h"
#ifdef ESP_PLATFORM
#include "esp_attr.h"
#else
#define IRAM_ATTR
#endif

static const uint8_t *the_map; static uint16_t *tones; static int8_t *bend; static bool bent; static int coin_w, coin_edge;   /* coin_w, coin_edge: what the coins' curve was worked out for */
static int16_t first[DOME_W], last[DOME_W];                 /* the row's pixels from first to last are not touched */
static uint8_t dots[8][8];                                  /* 0 to 63 */
static const float strengths[4] = STY_CURVE_STRENGTHS;

void dome_room(uint16_t *t, int8_t *b) {
    tones = t; bend = b; bent = false; coin_w = 0;
    for (int y = 0; y < 8; y++) for (int x = 0; x < 8; x++) { int v = 0; for (int k = 0; k < 3; k++) { int p = x >> k & 1, q = y >> k & 1; v = v << 2 | (q ? (p ? 1 : 3) : (p ? 2 : 0)); } dots[y][x] = (uint8_t)v; }
}
typedef struct { float from, shine, width; } edge_shape;
static edge_shape rounded(float from, float shine, float width, int edge) {   /* with an edge of so many hundredths of a per cent of the width; the highlight keeps its place in it */
    const float e = 2 * edge / 10000.0f, q = e / (1 - from); return (edge_shape){ 1 - e, 1 - (1 - shine) * q, width * q };
}
static float curve(float x, float y, const edge_shape *g) {   /* x, y: in radii from the middle, down being more */
    const float L = sqrtf(x * x + y * y), r = L < 1 ? L : 1; if (r <= g->from) return 0;
    const float u = (r - g->from) / (1 - g->from) * STY_CURVE_STEEP, round = (1 - sqrtf(1 - u * u)) / (1 - sqrtf(1 - STY_CURVE_STEEP * STY_CURVE_STEEP)), face = (x * STY_CURVE_LIGHT_X + y * STY_CURVE_LIGHT_Y) / L;   /* face: 1 toward the light, -1 away from it */
    float lit = 0; const float z = (r - g->shine) / g->width;
    if (face > 0 && z * z < 12) { lit = expf(-z * z) * (u * 4 < 1 ? u * 4 : 1); for (int i = 0; i < STY_CURVE_TIGHT; i++) lit *= face; }
    return lit - round * (1 - face) / 2;
}

/* ---------- the two tones of a colour, worked out in OKLab, where equal steps look equal ---------- */
static float lin(float v) { return v <= 0.04045f ? v / 12.92f : powf((v + 0.055f) / 1.055f, 2.4f); }
static float unlin(float v) { return v <= 0.0031308f ? 12.92f * v : 1.055f * powf(v, 1 / 2.4f) - 0.055f; }
static void lab(const float c[3], float o[3]) {
    const float r = lin(c[0]), g = lin(c[1]), b = lin(c[2]);
    const float l = cbrtf(0.4122214708f * r + 0.5363325363f * g + 0.0514459929f * b), m = cbrtf(0.2119034982f * r + 0.6806995451f * g + 0.1073969566f * b), s = cbrtf(0.0883024619f * r + 0.2817188376f * g + 0.6299787005f * b);
    o[0] = 0.2104542553f * l + 0.793617785f * m - 0.0040720468f * s; o[1] = 1.9779984951f * l - 2.428592205f * m + 0.4505937099f * s; o[2] = 0.0259040371f * l + 0.7827717662f * m - 0.808675766f * s;
}
static void unlab(float L, float a, float b, float o[3]) {  /* a colour the screen can't show loses colour until it can */
    for (float k = 1; ; k -= 0.05f) {
        float l = L + (0.3963377774f * a + 0.2158037573f * b) * k, m = L - (0.1055613458f * a + 0.0638541728f * b) * k, s = L - (0.0894841775f * a + 1.291485548f * b) * k; l *= l * l; m *= m * m; s *= s * s;
        o[0] = 4.0767416621f * l - 3.3077115913f * m + 0.2309699292f * s; o[1] = -1.2684380046f * l + 2.6097574011f * m - 0.3413193965f * s; o[2] = -0.0041960863f * l - 0.7034186147f * m + 1.707614701f * s;
        bool fits = k <= 0; if (!fits) { fits = true; for (int i = 0; i < 3; i++) fits &= o[i] > -1e-4f && o[i] < 1.0001f; }
        if (fits) { for (int i = 0; i < 3; i++) o[i] = unlin(o[i] < 0 ? 0 : o[i] > 1 ? 1 : o[i]); return; }
    }
}
static float clamp1(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
static void tone(const float c[3], bool light, float o[3]) {   /* c, o: 0 to 1 */
    float v[3]; lab(c, v); const float L = v[0], a = v[1], b = v[2], over = fmaxf(0, L + STY_CURVE_UP - STY_CURVE_TOP);
    if (light) { const float to = fmaxf(L, fminf(STY_CURVE_TOP, L + STY_CURVE_UP)), k = 0.4f + 0.6f * (L < 1 ? (1 - to) / (1 - L) : 0); unlab(to, a * k, b * k, o); return; }
    const float to = fmaxf(0.02f, L - STY_CURVE_DOWN - STY_CURVE_DOWN_L * L - over * STY_CURVE_DEEPER), k = (to / (L > 0 ? L : 1) + 1) / 2 * (1 + STY_CURVE_RICH * L);
    float top = fmaxf(c[0], fmaxf(c[1], c[2])), w[3], q[3]; if (top <= 0) top = 1;
    for (int i = 0; i < 3; i++) w[i] = c[i] * powf(c[i] / top, STY_CURVE_WARM);
    lab(w, q); const float C = sqrtf(a * a + b * b), Q = sqrtf(q[1] * q[1] + q[2] * q[2]), z = Q > 0 ? fmaxf(C * k, fminf(STY_CURVE_LEAST, 5 * C) * clamp1((L - 0.5f) / 0.3f)) / Q : 0;
    unlab(to, q[1] * z, q[2] * z, o);
}
static __attribute__((noinline)) uint16_t new_tone(uint16_t c, int light) {
    const float in[3] = { (c >> 11) / 31.0f, (c >> 5 & 63) / 63.0f, (c & 31) / 31.0f }; float o[3]; tone(in, light, o);
    uint16_t t = (uint16_t)((int)(o[0] * 31 + 0.5f) << 11 | (int)(o[1] * 63 + 0.5f) << 5 | (int)(o[2] * 31 + 0.5f)); if (!t) t = 1;   /* 0 says not worked out yet: the darkest blue instead */
    return tones[(light ? 65536 : 0) + c] = t;
}
static inline uint32_t tone_of(uint16_t c, int light) { const uint16_t t = tones[(light ? 65536 : 0) + c]; return t ? t : new_tone(c, light); }

/* ---------- the glass ---------- */
void dome_make(uint8_t *map, int strength, int edge, const int *code) {
    the_map = NULL; if (!map || !tones || strength < 1 || strength > 3) return;
    memset(map, 0, DOME_W * DOME_W);
    const edge_shape g = rounded(STY_GLASS_FROM, STY_GLASS_SHINE, STY_GLASS_WIDTH, edge); const float R = DOME_W / 2;
    for (int y = 0; y < DOME_W; y++) {
        first[y] = DOME_W; last[y] = -1;
        for (int x = 0; x < DOME_W; x++) {
            const float X = (x + 0.5f) / (DOME_W / 2) - 1, Y = (y + 0.5f) / (DOME_W / 2) - 1; if (X * X + Y * Y <= g.from * g.from) { if (x < first[y]) first[y] = x; last[y] = x; continue; }
            float v = curve(X, Y, &g) * strengths[strength];
            if (code) { const float dx = fmaxf(code[0] - x, x - code[2]), dy = fmaxf(code[1] - y, y - code[3]), far = (fmaxf(dx, dy) / R - STY_CURVE_CODE_CLEAR) / STY_CURVE_CODE_SOFT; if (far < 1) v *= far > 0 ? far : 0; }   /* not over a code, and softly less round it */
            int n = (int)(32 * fabsf(v) + (dots[y & 7][x & 7] + 0.5f) / 64); if (n > 32) n = 32;
            map[y * DOME_W + x] = n ? (uint8_t)((v > 0 ? 128 : 0) | n) : 0;
        }
    }
    the_map = map;
}
#define SPREAD 0x07E0F81Fu
static inline uint32_t step_dots(int x, int y) { const uint32_t b = dots[(x + 3) & 7][(y + 5) & 7] >> 1; return b | b << 11 | b << 21; }   /* the dots for the last step, turned so that they don't fall on the first ones */
static inline uint16_t under(uint32_t c, uint32_t t, uint32_t n, uint32_t b) {   /* the pixel's three colours at once; n: how many 32nds of the way to its tone */
    c = ((c | c << 16) & SPREAD) * (32 - n) + ((t | t << 16) & SPREAD) * n + b; c = c >> 5 & SPREAD; return (uint16_t)(c | c >> 16);
}
static struct { int x1, y1, x2, y2; uint16_t ink, ink2; } keep = { 0, 0, -1, -1, 0, 0 };
void dome_keep(int x1, int y1, int x2, int y2, uint16_t ink, uint16_t ink2) { keep.x1 = x1; keep.y1 = y1; keep.x2 = x2; keep.y2 = y2; keep.ink = ink; keep.ink2 = ink2; }
static inline bool kept(uint16_t v, int x) { return x >= keep.x1 && x <= keep.x2 && (v == keep.ink || v == keep.ink2); }
uint16_t dome_one(uint16_t v, int x, int y) {
    if (!the_map || (x >= first[y] && x <= last[y]) || (y >= keep.y1 && y <= keep.y2 && kept(v, x))) return v;
    const uint32_t m = the_map[y * DOME_W + x]; return m ? under(v, tone_of(v, m >> 7), m & 127, step_dots(x, y)) : v;
}
static void IRAM_ATTR row(uint16_t *px, const uint8_t *m, int x1, int x2, const uint32_t *b, bool write) {   /* the glass's pixels x1 to x2; px and m start at x1 */
    uint32_t had = ~0u, t = 0;                              /* the last colour and way, and its tone: colours come in runs */
    for (int x = x1; x <= x2; x++, px++, m++) if (*m && !(write && kept(*px, x))) { const uint32_t c = *px, now = c << 1 | *m >> 7; if (now != had) { had = now; t = tone_of((uint16_t)c, *m >> 7); } *px = under(c, t, *m & 127, b[x & 7]); }
}
void IRAM_ATTR dome_lay(uint16_t *px, int x1, int y1, int x2, int y2) {
    if (!the_map) return;
    const int w = x2 - x1 + 1;
    for (int y = y1; y <= y2; y++, px += w) {
        const int f = first[y] <= last[y] ? first[y] : DOME_W, l = first[y] <= last[y] ? last[y] : DOME_W; const uint8_t *m = the_map + y * DOME_W; if (x1 >= f && x2 <= l) continue;
        const bool write = y >= keep.y1 && y <= keep.y2; uint32_t b[8]; for (int x = 0; x < 8; x++) b[x] = step_dots(x, y);
        if (x1 < f) row(px, m + x1, x1, x2 < f ? x2 : f - 1, b, write);
        if (x2 > l) { const int s = x1 > l ? x1 : l + 1; row(px + (s - x1), m + s, s, x2, b, write); }
    }
}

/* ---------- an arc's own rounded edge ----------
   Ofir 2026-12-26 04:31, of outside, inside and both: "Both". The arc is a part of a neighbour's big circle: its rim is shaded with the glass, and its
   edge inside the screen here, as the rim of that circle, in its own two tones. The curve is worked out once for each distance from its middle. */
#define RAMP 128
void dome_edge(uint16_t *px, int stride, int x1, int y1, int x2, int y2, float cx, float cy, float R, int strength, int edge, float k) {
    if (!tones || strength < 1 || strength > 3 || k <= 0 || edge <= 0) return;
    static float lit[RAMP + 1], dim[RAMP + 1]; static int had; const edge_shape g = rounded(STY_GLASS_FROM, STY_GLASS_SHINE, STY_GLASS_WIDTH, edge);
    if (had != edge) { had = edge; for (int i = 0; i <= RAMP; i++) { const float r = g.from + (1 - g.from) * i / RAMP; dim[i] = -curve(r * STY_CURVE_LIGHT_X, r * STY_CURVE_LIGHT_Y, &g); lit[i] = -dim[i]; dim[i] = -curve(-r * STY_CURVE_LIGHT_X, -r * STY_CURVE_LIGHT_Y, &g); } }   /* straight toward the light, and straight away from it */
    const float in = R * g.from, per = RAMP / (R - in); k *= strengths[strength] * 32;
    for (int y = y1; y <= y2; y++, px += stride) {
        const float Y = y + 0.5f - cy, o2 = (R + 0.5f) * (R + 0.5f) - Y * Y, i2 = in * in - Y * Y; if (o2 <= 0) continue;
        const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : 0; int a = (int)floorf(cx - o), b = (int)ceilf(cx + o); const int c = (int)ceilf(cx - i), d = (int)floorf(cx + i) - 1; if (a < x1) a = x1; if (b > x2) b = x2;
        uint32_t was = ~0u, t = 0;
        for (int x = a; x <= b; x++) {
            if (x >= c && x < d) { x = d; if (x > b) break; }
            const float X = x + 0.5f - cx, L = sqrtf(X * X + Y * Y); float at = (L - in) * per; if (at <= 0 || L >= R + 0.5f) continue;
            float cover = R + 0.5f - L; if (cover > 1) cover = 1; if (at > RAMP) at = RAMP;
            const float face = (X * STY_CURVE_LIGHT_X + Y * STY_CURVE_LIGHT_Y) / L; float p = face > 0 ? lit[(int)at] : 0; if (p > 0) for (int q = 0; q < STY_CURVE_TIGHT; q++) p *= face;
            const float v = (p - dim[(int)at] * (1 - face) / 2) * k * cover; int n = (int)(fabsf(v) + (dots[y & 7][x & 7] + 0.5f) / 64); if (!n) continue; if (n > 32) n = 32;
            const uint32_t own = px[x - x1], now = own << 1 | (v > 0); if (now != was) { was = now; t = tone_of((uint16_t)own, v > 0); }
            px[x - x1] = under(own, t, n, step_dots(x, y));
        }
    }
}

/* ---------- a marble or a coin ---------- */
/* The curve once for all marbles, at one size; the coins', whose edge can be a pixel or two wide, at the very size they are drawn,
   each pixel's from nine spots in it, or the highlight would break into dots. All the coins of a screen are of one size. */
bool dome_ball(uint8_t *out, int w, uint32_t rgb, int strength, int edge) {
    if (!bend || strength < 1 || strength > 3) return false;
    int8_t *const curved = bend + (edge ? DOME_BEND * DOME_BEND : 0); const int n = edge ? (w < DOME_BEND ? w : DOME_BEND) : DOME_BEND, m = edge ? 3 : 1;
    if (edge ? coin_w != w || coin_edge != edge : !bent) {
        const edge_shape g = edge ? rounded(STY_MARBLE_FROM, STY_MARBLE_SHINE, STY_MARBLE_WIDTH, edge) : (edge_shape){ STY_MARBLE_FROM, STY_MARBLE_SHINE, STY_MARBLE_WIDTH };
        const float flat = g.from - 1.5f / n;               /* nothing of such a pixel is curved */
        for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) {
            const float X = (x + 0.5f) * 2 / n - 1, Y = (y + 0.5f) * 2 / n - 1; float v = 0;
            if (flat <= 0 || X * X + Y * Y > flat * flat) for (int i = 0; i < m * m; i++) v += curve(X + ((i % m + 0.5f) / m - 0.5f) * 2 / n, Y + ((i / m + 0.5f) / m - 0.5f) * 2 / n, &g);
            curved[y * n + x] = (int8_t)lrintf(127 * v / (m * m));
        }
        if (edge) { coin_w = w; coin_edge = edge; } else bent = true;
    }
    const float c[3] = { (rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f }; float t[2][3]; tone(c, false, t[0]); tone(c, true, t[1]);
    static const int most[3] = { 31, 63, 31 }; int32_t own[3], way[2][3];   /* in 2048ths of a step of the screen's colour */
    for (int i = 0; i < 3; i++) { own[i] = (int32_t)(c[i] * most[i] * 2048); for (int k = 0; k < 2; k++) way[k][i] = (int32_t)lrintf((t[k][i] - c[i]) * most[i] * 2048 / 127 * strengths[strength]); }
    uint16_t *px = (uint16_t *)out; uint8_t *cover = out + 2 * w * w; const int step = (n << 8) / w; const float R = w / 2.0f;
    for (int y = 0; y < w; y++) {
        const int8_t *q = curved + ((y * step + step / 2) >> 8) * n; const float Y = y + 0.5f - R, half = R * R - Y * Y > 0 ? sqrtf(R * R - Y * Y) : 0, inner = (R - 1) * (R - 1) - Y * Y > 0 ? sqrtf((R - 1) * (R - 1) - Y * Y) : 0;
        const int from = (int)(R - half) - 1, in1 = (int)ceilf(R - inner), in2 = (int)(R + inner) - 1;   /* from in1 to in2 the circle covers all of a pixel */
        for (int x = 0; x < w; x++) {
            uint8_t a = 255; if (x < in1 || x > in2) { const float X = x + 0.5f - R; a = x < from || x > w - 1 - from ? 0 : (uint8_t)(255 * clamp1(R + 0.5f - sqrtf(X * X + Y * Y))); }
            *cover++ = a; if (!a) { *px++ = 0; continue; }
            const int v = q[(x * step + step / 2) >> 8], far = v < 0 ? -v : v, d = dots[y & 7][x & 7] * 32 + 16; const int32_t *k = way[v > 0];
            int r = (own[0] + k[0] * far + d) >> 11, g = (own[1] + k[1] * far + d) >> 11, b = (own[2] + k[2] * far + d) >> 11; if (r > 31) r = 31; if (g > 63) g = 63; if (b > 31) b = 31; if (r < 0) r = 0; if (g < 0) g = 0; if (b < 0) b = 0;
            *px++ = (uint16_t)(r << 11 | g << 5 | b);
        }
    }
    return true;
}
