/* dome.c - Display > Dome. The curve is one number a point, 1 where it faces the light to -1 away from it; a point goes that far,
   times the strength, toward its own colour's light or deep tone.
   The glass: the curve is one still picture of a byte a pixel, the top bit for toward the light, the rest 0 to 32, with an 8 by 8
   pattern of dots worked in so that no bands show in 16-bit colour. Each pixel looks up the tone of the colour under it, so the
   arc, the marbles and whatever slides in are each shaded in their own. A tone is worked out the first time its colour is seen.
   Most of the glass is never touched: first and last say which pixels of a row are left alone.
   Marbles and coins: a ready picture for each size and colour, drawn in place of the plain circle. The arcs, and the circles on the way from
   one screen to the next (film.c), are shaded as they are drawn. */
#include <math.h>
#include <stdbool.h>
#include <string.h>
#include "dome.h"
#include "styles_defaults.h"
#include "boards.h"
#include "esp_heap_caps.h"

static const uint8_t *the_map; static uint16_t *tones; static bool quiet;   /* quiet: the glass is drawn without its shade */
static int16_t first[DOME_W], last[DOME_W];                 /* the row's pixels from first to last are not touched */
static uint8_t dots[8][8];                                  /* 0 to 63 */
static const float strengths[4] = STY_CURVE_STRENGTHS;
static float much[2] = { 1, 1 }; static int much_n;         /* Settings > Colors > Shading: the dark side and the light side, 1 as they were */
void dome_much(int light, int dark) { const float l = light / 100.0f, d = dark / 100.0f; if (much[1] != l || much[0] != d) { much[1] = l; much[0] = d; much_n++; } }
int dome_much_n(void) { return much_n; }
static int curve_way; static uint32_t page_rgb; static bool page_in;
static bool goes_in(int look) { return curve_way == 1 || (curve_way == 2 && look == DOME_DARK); }
void dome_page(uint32_t rgb) { page_rgb = rgb; page_in = goes_in(curve_way == 2 ? dome_look(rgb) : DOME_PALE); }
void dome_curve(int way) { if (curve_way == way) return; curve_way = way; much_n++; dome_page(page_rgb); }
#define MAP_ROW(y) (page_in ? the_map + (DOME_W - 1 - (y)) * DOME_W + DOME_W - 1 : the_map + (y) * DOME_W)   /* the glass's row y; turned half round its pixels are read the other way, which MAP_WAY says */
#define MAP_WAY (page_in ? -1 : 1)

void dome_room(uint16_t *t) {
    tones = t;
    for (int y = 0; y < 8; y++) for (int x = 0; x < 8; x++) { int v = 0; for (int k = 0; k < 3; k++) { int p = x >> k & 1, q = y >> k & 1; v = v << 2 | (q ? (p ? 1 : 3) : (p ? 2 : 0)); } dots[y][x] = (uint8_t)v; }
}
/* ---------- the rounded edge ----------
   One edge for everything, STY_EDGE of each circle's own width, but never wider than
   STY_EDGE_MOST of the glass, or it would be nearly all of an arc that shows. Three looks: the screen's own rim, and pale
   and dark for every other circle, where a part of the highlight goes on round the edge, so that it shows at every angle. Pale and dark have one curve; only the light tone of a dark one goes further up from its colour.
   How bright the highlight is (gleam) and how far the edge has turned away (turn) depend only on how far into the edge a pixel is; to_light and off_light only
   on which way it faces. All four are worked out once. js/circle-dome.js is the same. */
static const struct { float from, shine, width, all; int tight; } looks[3] = STY_EDGE_LOOKS;
#define RAMP 128
#define FACES 256
static float gleam[3][RAMP + 1], turn_[RAMP + 1], to_light[3][FACES + 1], off_light[3][FACES + 1]; static bool ramped;
#define FACE(f) ((int)((f) * (FACES / 2) + (FACES / 2 + 0.5f)))
static void at_depth(int look, float t, float *a, float *b) {   /* t: how far into the edge, 1 at the rim */
    if (t > 1) t = 1;
    *a = *b = 0; if (t <= 0) return;
    const float wide = 1 - looks[look].from, z = (t - 1 + (1 - looks[look].shine) / wide) / (looks[look].width / wide), u = t * STY_CURVE_STEEP;
    *b = (1 - sqrtf(1 - u * u)) / (1 - sqrtf(1 - STY_CURVE_STEEP * STY_CURVE_STEEP)); if (z * z < 16) *a = expf(-z * z) * (u * 4 < 1 ? u * 4 : 1);
}
static void ramp_all(void) {
    if (ramped) return;
    for (int g = 0; g < 3; g++) {
        for (int k = 0; k <= RAMP; k++) at_depth(g, k / (float)RAMP, &gleam[g][k], &turn_[k]);
        for (int k = 0; k <= FACES; k++) {
            const float face = k * 2.0f / FACES - 1, to = powf(face > 0 ? face : 0, looks[g].tight), all = looks[g].all, half = (1 - face) / 2; float t = (face - STY_EDGE_LIT_FROM) / (STY_EDGE_LIT_TO - STY_EDGE_LIT_FROM); t = t < 0 ? 0 : t > 1 ? 1 : t;
            to_light[g][k] = g == DOME_SCREEN ? to : t * t * (3 - 2 * t) * (all + (1 - all) * to); off_light[g][k] = g == DOME_SCREEN ? half : powf(half, STY_EDGE_AWAY);
        }
    }
    ramped = true;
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
enum { DEEP, LIT, LIT_DARK };                                /* a colour's tones: away from the light, toward it, and toward it on a dark circle, where it goes further up */
static void tone(const float c[3], int which, float o[3]) {   /* c, o: 0 to 1 */
    float v[3]; lab(c, v); const float L = v[0], a = v[1], b = v[2], over = fmaxf(0, L + STY_CURVE_UP - STY_CURVE_TOP);
    if (which) { const float to = fmaxf(L, fminf(STY_CURVE_TOP, L + (which == LIT_DARK ? STY_CURVE_UP_DARK : STY_CURVE_UP))), k = 0.4f + 0.6f * (L < 1 ? (1 - to) / (1 - L) : 0); unlab(to, a * k, b * k, o); return; }
    const float to = fmaxf(0.02f, L - STY_CURVE_DOWN - STY_CURVE_DOWN_L * L - over * STY_CURVE_DEEPER), k = (to / (L > 0 ? L : 1) + 1) / 2 * (1 + STY_CURVE_RICH * L);
    float top = fmaxf(c[0], fmaxf(c[1], c[2])), w[3], q[3]; if (top <= 0) top = 1;
    for (int i = 0; i < 3; i++) w[i] = c[i] * powf(c[i] / top, STY_CURVE_WARM);
    lab(w, q); const float C = sqrtf(a * a + b * b), Q = sqrtf(q[1] * q[1] + q[2] * q[2]), z = Q > 0 ? fmaxf(C * k, fminf(STY_CURVE_LEAST, 5 * C) * clamp1((L - 0.5f) / 0.3f)) / Q : 0;
    unlab(to, q[1] * z, q[2] * z, o);
}
static __attribute__((noinline)) uint16_t new_tone(uint16_t c, int which) {
    const float in[3] = { (c >> 11) / 31.0f, (c >> 5 & 63) / 63.0f, (c & 31) / 31.0f }; float o[3]; tone(in, which, o);
    uint16_t t = (uint16_t)((int)(o[0] * 31 + 0.5f) << 11 | (int)(o[1] * 63 + 0.5f) << 5 | (int)(o[2] * 31 + 0.5f)); if (!t) t = 1;   /* 0 says not worked out yet: the darkest blue instead */
    return tones[which * 65536 + c] = t;
}
uint32_t dome_light(uint32_t rgb, float k) {               /* a colour k of the way to its own light tone */
    const float in[3] = { (rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f }; float o[3]; tone(in, LIT, o); uint32_t c = 0;
    for (int i = 0; i < 3; i++) c = c << 8 | (uint32_t)((in[i] + (o[i] - in[i]) * k) * 255 + 0.5f);
    return c;
}
uint32_t dome_lch(float L, float a, float b) { float o[3]; unlab(L, a, b, o); uint32_t c = 0; for (int i = 0; i < 3; i++) c = c << 8 | (uint32_t)(o[i] * 255 + 0.5f); return c; }
uint32_t dome_deep(uint32_t rgb) {
    const float in[3] = { (rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f }; float o[3]; tone(in, DEEP, o); uint32_t c = 0;
    for (int i = 0; i < 3; i++) c = c << 8 | (uint32_t)(o[i] * 255 + 0.5f);
    return c;
}
static float lum(const float c[3]) { return 0.2126f * lin(c[0]) + 0.7152f * lin(c[1]) + 0.0722f * lin(c[2]); }
static float contrast(float a, float b) { return a > b ? (a + 0.05f) / (b + 0.05f) : (b + 0.05f) / (a + 0.05f); }
uint32_t dome_ink(uint32_t rgb) {
    static const float deep[4] = { 0.3f, 0.24f, 0.18f, 0.1f }, pale[4] = { 0.9f, 0.94f, 0.97f, 0.985f }; const float in[3] = { (rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f }; float v[3], o[3], end[3]; lab(in, v);
    const float C = sqrtf(v[1] * v[1] + v[2] * v[2]), l = lum(in), kd = C > 0.05f ? 0.05f / C : 1, kp = C > 0.035f ? 0.035f / C : 1; unlab(deep[3], v[1] * kd, v[2] * kd, o); unlab(pale[3], v[1] * kp, v[2] * kp, end);
    const bool dark = contrast(l, lum(o)) >= contrast(l, lum(end)); const float k = dark ? kd : kp; for (int i = 0; i < 4; i++) { unlab((dark ? deep : pale)[i], v[1] * k, v[2] * k, o); if (contrast(l, lum(o)) >= 7) break; }
    uint32_t c = 0; for (int i = 0; i < 3; i++) c = c << 8 | (uint32_t)(o[i] * 255 + 0.5f); return c;
}
static inline uint32_t tone_of(uint16_t c, int which) { const uint16_t t = tones[which * 65536 + c]; return t ? t : new_tone(c, which); }

/* ---------- the glass ---------- */
void dome_quiet(bool on) { quiet = on; }
void dome_use(const uint8_t *map) { the_map = map; }
static float glass_at(int x, int y) {                         /* how far that dot of the glass is on its way to its lighter tone, or below 0 to its darker one, at 100 and 100; 0 where it is flat */
    const float X = (x + 0.5f) / (DOME_W / 2) - 1, Y = (y + 0.5f) / (DOME_W / 2) - 1, L = sqrtf(X * X + Y * Y), at = fminf(1, (L - 1 + 2 * STY_EDGE) / (2 * STY_EDGE)) * RAMP; const int i = at < RAMP ? (int)at : RAMP - 1, f = FACE((X * STY_CURVE_LIGHT_X + Y * STY_CURVE_LIGHT_Y) / L);
    const float w = at - i, a = gleam[DOME_SCREEN][i] + (gleam[DOME_SCREEN][i + 1] - gleam[DOME_SCREEN][i]) * w, b = turn_[i] + (turn_[i + 1] - turn_[i]) * w; return a * to_light[DOME_SCREEN][f] - b * off_light[DOME_SCREEN][f];   /* between two steps of the table: worked out anew for every dot the map took 125 ms */
}
static int16_t *kept; static int kept_k, kept_rows;          /* those of the dots beside the flat middle, row after row, times 8192; for which strength; how many rows it has */
static int beside(int y) { return last[y] < 0 ? DOME_W : first[y] + DOME_W - 1 - last[y]; }   /* how many a row has of them */
static int before(int y) { int n = 0; while (y > 0) n += beside(--y); return n; }
void dome_drop(void) { heap_caps_free(kept); kept = NULL; kept_rows = 0; }
bool dome_keep(int strength, int y1, int y2) {
    if (!the_map || strength < 1 || strength > 3) return false;
    if (kept && kept_k != strength) dome_drop();
    if (!kept) { kept = heap_caps_malloc(before(DOME_W) * sizeof *kept, OUTSIDE_MEM); if (!kept) return false; kept_k = strength; kept_rows = 0; }
    if (y1 > kept_rows) y1 = kept_rows; if (y2 > DOME_W - 1) y2 = DOME_W - 1;
    int16_t *o = kept + before(y1); for (int y = y1; y <= y2; y++) for (int x = 0; x < DOME_W; x++) { if (x == first[y]) { x = last[y]; continue; } *o++ = (int16_t)lrintf(fmaxf(-3.9f, fminf(3.9f, glass_at(x, y) * strengths[strength])) * 8192); }
    if (y2 + 1 > kept_rows) kept_rows = y2 + 1; return kept_rows == DOME_W;
}
bool dome_rows(uint8_t *map, int strength, int y1, int y2) {
    if (!map || !kept || kept_k != strength || kept_rows != DOME_W) return false;
    const int up = (int)lrintf(much[1] * 256), down = (int)lrintf(much[0] * 256); const int16_t *v = kept + before(y1);   /* a dot's way in 32nds, 8 bits after the point, is v * amount / 256 / 256 * 32 */
    for (int y = y1; y <= y2; y++) { uint8_t *const row = map + y * DOME_W; const uint8_t *const dot = dots[y & 7];
        for (int x = 0; x < DOME_W; x++) { if (x == first[y]) { x = last[y]; continue; } const int q = *v++, far = (q > 0 ? q * up : -q * down) >> 8; int n = (far + dot[x & 7] * 4 + 2) >> 8; if (n > 32) n = 32; row[x] = n ? (uint8_t)((q > 0 ? 128 : 0) | n) : 0; }
    }
    return true;
}
void dome_make(uint8_t *map, int strength) {
    if (dome_rows(map, strength, 0, DOME_W - 1)) { the_map = map; return; }
    the_map = NULL; if (!map || !tones || strength < 1 || strength > 3) return;
    ramp_all(); memset(map, 0, DOME_W * DOME_W);
    for (int y = 0; y < DOME_W; y++) {
        first[y] = DOME_W; last[y] = -1;
        for (int x = 0; x < DOME_W; x++) {
            const float X = (x + 0.5f) / (DOME_W / 2) - 1, Y = (y + 0.5f) / (DOME_W / 2) - 1; if (X * X + Y * Y <= (1 - 2 * STY_EDGE) * (1 - 2 * STY_EDGE)) { if (x < first[y]) first[y] = x; last[y] = x; continue; }
            float v = glass_at(x, y) * strengths[strength]; v *= much[v > 0];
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
static void FAST_CODE row(uint16_t *px, const uint8_t *m, int way, int x1, int x2, const uint32_t *b) {   /* the glass's pixels x1 to x2; px and m start at x1 */
    uint32_t had = ~0u, t = 0;                              /* the last colour and way, and its tone: colours come in runs */
    for (int x = x1; x <= x2; x++, px++, m += way) if (*m) { const uint32_t c = *px, now = c << 1 | *m >> 7; if (now != had) { had = now; t = tone_of((uint16_t)c, *m >> 7); } *px = under(c, t, *m & 127, b[x & 7]); }
}
void FAST_CODE dome_lay(uint16_t *px, int stride, int x1, int y1, int x2, int y2) {
    if (!the_map || quiet) return;
    if (x1 < 0) { px -= x1; x1 = 0; } if (y1 < 0) { px -= y1 * stride; y1 = 0; } if (x2 >= DOME_W) x2 = DOME_W - 1; if (y2 >= DOME_W) y2 = DOME_W - 1;
    for (int y = y1; y <= y2; y++, px += stride) {
        const int f = first[y] <= last[y] ? first[y] : DOME_W, l = first[y] <= last[y] ? last[y] : DOME_W; const uint8_t *const m = MAP_ROW(y); const int way = MAP_WAY; if (x1 >= f && x2 <= l) continue;
        uint32_t b[8]; for (int x = 0; x < 8; x++) b[x] = step_dots(x, y);
        if (x1 < f) row(px, m + way * x1, way, x1, x2 < f ? x2 : f - 1, b);
        if (x2 > l) { const int s = x1 > l ? x1 : l + 1; row(px + (s - x1), m + way * s, way, s, x2, b); }
    }
}

/* The same over what was drawn on the ground since: only the pixels that aren't as they were (was: row by row what lay there, its own stride) */
void FAST_CODE dome_over(uint16_t *px, int stride, const uint16_t *was, int was_stride, int x1, int y1, int x2, int y2) {
    if (!the_map) return;
    for (int y = y1; y <= y2; y++, px += stride, was += was_stride) {
        const int f = first[y] <= last[y] ? first[y] : DOME_W, l = first[y] <= last[y] ? last[y] : DOME_W; const uint8_t *const m = MAP_ROW(y); const int way = MAP_WAY; uint32_t had = ~0u, t = 0, b[8]; if (x1 >= f && x2 <= l) continue;
        for (int x = 0; x < 8; x++) b[x] = step_dots(x, y);
        for (int x = x1; x <= x2; x++) {
            if (x == f && l < DOME_W) { x = l; continue; } const int i = x - x1; const uint32_t v = m[way * x]; if (px[i] == was[i] || !v) continue;
            const uint32_t c = px[i], now = c << 1 | v >> 7; if (now != had) { had = now; t = tone_of((uint16_t)c, v >> 7); } px[i] = under(c, t, v & 127, b[x & 7]);
        }
    }
}

/* ---------- the rounded edge of one circle ----------
   In its own two tones: an arc, the circle that grows into the next screen, or the screen's own rim while it comes or goes. */
int dome_look(uint32_t rgb) {
    static uint32_t of = ~0u; static int look; if (rgb == of) return look; of = rgb;   /* asked for again with every picture */
    const float c[3] = { (rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f }; float o[3]; lab(c, o); return look = o[0] < STY_CURVE_DARK_BELOW ? DOME_DARK : DOME_PALE;
}
void dome_rim_set(dome_rim *q, float cx, float cy, float R, int look, int strength, float k) {
    ramp_all(); const float most = STY_EDGE_MOST * DOME_W / 2, own = 2 * STY_EDGE * R, wide = look != DOME_SCREEN && own > most ? most : own, in = R - wide;
    q->cx = cx; q->cy = cy; q->in2 = in * in; q->out2 = (R + 0.5f) * (R + 0.5f); q->rim2 = (R - 0.5f) * (R - 0.5f); q->per = 1 / (R * R - in * in); q->one = 1 / R; q->wide = wide / R; q->bow = wide / (2 * in); q->look = look;
    q->part = k > 1 ? 1 : k; q->k = !tones || strength < 1 || strength > 3 || k <= 0 ? 0 : strengths[strength] * 32 * (k > 1 ? 1 : k); q->plain = false;
    q->deep = q->k * much[0]; q->k *= much[1]; q->side = look != DOME_SCREEN && goes_in(look) ? -1 : 1;
}
void dome_rim_plain(dome_rim *q, float lit, float deep) { q->k *= lit; q->deep *= deep; q->plain = true; }
static void FAST_CODE glass_row(uint16_t *px, int x1, int x2, int y, int k) {   /* the glass's own rim out of its picture, k 256ths of it; px: the row's pixel 0 */
    if (x1 < 0) x1 = 0;
    if (x2 >= DOME_W) x2 = DOME_W - 1;
    const uint8_t *const m = MAP_ROW(y), *const dot = dots[y & 7]; const int way = MAP_WAY; const int f = first[y] <= last[y] ? first[y] : DOME_W, l = first[y] <= last[y] ? last[y] : DOME_W; uint32_t had = ~0u, t = 0, b[8]; for (int x = 0; x < 8; x++) b[x] = step_dots(x, y);
    for (int x = x1; x <= x2; x++) {
        if (x >= f && x < l) { x = l; continue; }
        const uint32_t v = m[way * x]; if (!v) continue;
        const uint32_t n = ((v & 127) * k + dot[x & 7] * 4) >> 8; if (!n) continue;
        const uint32_t c = px[x], now = c << 1 | v >> 7; if (now != had) { had = now; t = tone_of((uint16_t)c, v >> 7); } px[x] = under(c, t, n, b[x & 7]);
    }
}
void FAST_CODE dome_rim_row(const dome_rim *q, uint16_t *px, int x1, int x2, int y) {
    if (!q->plain && q->look == DOME_SCREEN && the_map && y >= 0 && y < DOME_W) { if (q->part > 0) glass_row(px, x1, x2, y, (int)(q->part * 256)); return; }
    if (q->k + q->deep <= 0) return;
    const float Y = y + 0.5f - q->cy, YY = Y * Y, o2 = q->out2 - YY, i2 = q->in2 - YY, in2 = q->in2, out2 = q->out2, rim2 = q->rim2, per = q->per, one = q->one, cx = q->cx, K = q->k, D = q->deep, wide = q->wide, bow = q->bow; if (o2 <= 0 || K + D <= 0) return;
    const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : 0, lit_y = Y * STY_CURVE_LIGHT_Y * q->side, lit_x = STY_CURVE_LIGHT_X * q->side, left = cx - o, right = cx + o;
    const int a = left < x1 ? x1 : (int)left, b = right > x2 ? x2 : (int)right, c = i2 > 0 ? (int)(cx - i + 4096) - 4096 + 1 : x2 + 1, d = i2 > 0 ? (int)(cx + i + 4096) - 4096 - 1 : x2 + 1;   /* from c to d nothing is curved */
    const float *const hi = gleam[q->look], *const to = to_light[q->look], *const off = off_light[q->look]; const uint8_t *const dot = dots[y & 7]; const int lit = q->look == DOME_DARK ? LIT_DARK : LIT; uint32_t was = ~0u, t = 0;
    for (int x = a; x <= b; x++) {
        if (x >= c && x < d) { x = d; if (x > b) break; }
        const float X = x + 0.5f - cx, L2 = X * X + YY; if (L2 <= in2 || L2 >= out2) continue;
        float s = (L2 - in2) * per; if (s > 1) s = 1;
        s += bow * s * (1 - s);                             /* how far into the edge it is, without a root: s goes with the square of the distance, bow puts that right */
        const float far = (1 - s) * wide, face = (X * lit_x + lit_y) * one * (1 + far + far * far); int f = FACE(face); if (f < 0) f = 0; else if (f > FACES) f = FACES;
        const int at = (int)(s * RAMP + 0.5f); float v = hi[at] * to[f] - turn_[at] * off[f]; v *= v > 0 ? K : D; if (L2 > rim2) v *= (out2 - L2) * one * 0.5f;   /* softly out over its last pixel */
        const bool up = v > 0; int n = (int)((up ? v : -v) + (dot[x & 7] + 0.5f) * (1 / 64.0f)); if (!n) continue; if (n > 32) n = 32;
        const uint32_t own = px[x], now = own << 1 | up; if (q->plain) t = up ? 0xFFFF : 0; else if (now != was) { was = now; t = tone_of((uint16_t)own, up ? lit : DEEP); }
        px[x] = under(own, t, n, step_dots(x, y));
    }
}

/* ---------- a marble or a coin ---------- */
/* Its picture (dome_ball, full across) as a circle w across with its corner at x0, y0: the nearest point of it for each pixel, and a rim of its own that stays
   smooth at any size. Row by row: what is all inside is copied, only the rim's few pixels are worked out. */
void FAST_CODE dome_put(uint16_t *px, int stride, int x1, int y1, int x2, int y2, const uint16_t *pic, int full, int x0, int y0, int w, int opa) {
    const float R = w / 2.0f; const uint32_t step = ((uint32_t)full << 16) / (uint32_t)w, o32 = (uint32_t)(opa * 32 + 127) / 255; if (!o32) return;
    const int ya = y1 > y0 ? y1 : y0, yb = y2 < y0 + w - 1 ? y2 : y0 + w - 1; px += (ya - y1) * stride;
    for (int y = ya; y <= yb; y++, px += stride) {
        const float Y = y - y0 + 0.5f - R, h2 = (R + 0.5f) * (R + 0.5f) - Y * Y, i2 = (R - 0.5f) * (R - 0.5f) - Y * Y; if (h2 <= 0) continue;
        const float h = sqrtf(h2), in = i2 > 0 ? sqrtf(i2) : 0; const uint16_t *const p = pic + (((uint32_t)(y - y0) * step + step / 2) >> 16) * full;
        int a = (int)(R - h), b = (int)(R + h) + 1, c = i2 > 0 ? (int)(R - in) + 1 : b + 1, d = i2 > 0 ? (int)(R + in) - 1 : a - 1;   /* in the circle's own pixels: from a to b something of it, from c to d all of it */
        uint16_t *const q = px + (x0 - x1);
        if (a < x1 - x0) a = x1 - x0;
        if (a < 0) a = 0;
        if (b > x2 - x0) b = x2 - x0;
        if (b > w - 1) b = w - 1;
        for (int x = a; x <= b; x++) {
            if (x >= c && x <= d) {
                const int e = d < b ? d : b;
                if (o32 == 32) { if (full == w) memcpy(q + x, p + x, 2 * (size_t)(e - x + 1)); else { uint32_t u = (uint32_t)x * step + step / 2; for (; x <= e; x++, u += step) q[x] = p[u >> 16]; } x = e; continue; }
            }
            uint32_t n = o32; if (x < c || x > d) { const float X = x + 0.5f - R, cover = R + 0.5f - sqrtf(X * X + Y * Y); if (cover <= 0) continue; if (cover < 1) n = (uint32_t)(cover * (float)o32 + 0.5f); }
            q[x] = under(q[x], p[((uint32_t)x * step + step / 2) >> 16], n, 0x02008010u);
        }
    }
}
/* Its curve is worked out once for a size, each step the mean over a pixel's width, or a thin highlight would break into dots; so a picture of any size takes
   a few thousandths of a second (up to 1.1.425 every pixel's curve was worked out from nine spots in it, 200 for a big coin). */
static struct { int w, look; float from, per, hi[RAMP + 1], low[RAMP + 1], per_r[RAMP + 1]; } bends[4]; static int bends_at;   /* in steps of the distance squared; per_r: one over the distance */
static int bend_of(int w, int look) {
    for (int i = 0; i < 4; i++) if (bends[i].w == w && bends[i].look == look) return i;
    ramp_all(); const int i = bends_at++ & 3; const float px = 2.0f / w, edge = 2 * STY_EDGE, from = fmaxf(0, 1 - edge - px), to = 1 + px, all = to * to - from * from; bends[i].w = w; bends[i].look = look; bends[i].from = from; bends[i].per = RAMP / all;
    for (int k = 0; k <= RAMP; k++) {
        const float mid = sqrtf(from * from + all * k / RAMP); float hi = 0, low = 0; for (int q = -2; q <= 2; q++) { float a, b; at_depth(look, (mid + q * px / 5 - 1 + edge) / edge, &a, &b); hi += a; low += b; }
        bends[i].hi[k] = hi / 5; bends[i].low[k] = low / 5; bends[i].per_r[k] = 1 / mid;
    }
    return i;
}
bool dome_ball(uint8_t *out, int w, uint32_t rgb, int strength) {
    if (!tones || strength < 1 || strength > 3) return false;
    const int look = dome_look(rgb), at = bend_of(w, look); const float *const hi = bends[at].hi, *const low = bends[at].low, *const per_r = bends[at].per_r, *const to = to_light[look], *const off = off_light[look]; const float R = w / 2.0f, one = 1 / R, from = bends[at].from * R, from2 = from * from, per = bends[at].per * one * one, side = goes_in(look) ? -one : one, lx = STY_CURVE_LIGHT_X * side, ly = STY_CURVE_LIGHT_Y * side;
    const float c[3] = { (rgb >> 16 & 255) / 255.0f, (rgb >> 8 & 255) / 255.0f, (rgb & 255) / 255.0f }; float t[2][3]; tone(c, DEEP, t[0]); tone(c, look == DOME_DARK ? LIT_DARK : LIT, t[1]);
    static const int most[3] = { 31, 63, 31 }; int32_t own[3], way[2][3];   /* in 2048ths of a step of the screen's colour */
    for (int i = 0; i < 3; i++) { own[i] = (int32_t)(c[i] * most[i] * 2048); for (int k = 0; k < 2; k++) way[k][i] = (int32_t)lrintf((t[k][i] - c[i]) * most[i] * 2048 / 127 * strengths[strength]); }
    #define BALL_PX(k, far, d) ({ int r = (own[0] + (k)[0] * (far) + (d)) >> 11, g = (own[1] + (k)[1] * (far) + (d)) >> 11, b = (own[2] + (k)[2] * (far) + (d)) >> 11; if (r > 31) r = 31; if (g > 63) g = 63; if (b > 31) b = 31; if (r < 0) r = 0; if (g < 0) g = 0; if (b < 0) b = 0; (uint16_t)(r << 11 | g << 5 | b); })
    uint16_t *px = (uint16_t *)out; uint8_t *cover = out + 2 * w * w;
    for (int y = 0; y < w; y++, px += w, cover += w) {
        const float Y = y + 0.5f - R, YY = Y * Y, f2 = from2 - YY, i2 = (R - 1) * (R - 1) - YY, lit_y = Y * ly; const uint8_t *const dot = dots[y & 7]; uint16_t flat[8]; for (int x = 0; x < 8; x++) flat[x] = BALL_PX(way[0], 0, dot[x] * 32 + 16);
        const int a = f2 > 0 ? (int)(R - sqrtf(f2)) + 1 : w, b = f2 > 0 ? w - 1 - a : -1, in = i2 > 0 ? (int)(R - sqrtf(i2)) + 1 : w;   /* from a to b nothing is curved; from in to its other side the circle covers all of a pixel */
        for (int x = 0; x < w; x++) {
            if (x == a && b >= a) { memset(cover + a, 255, b - a + 1); for (; x <= b; x++) px[x] = flat[x & 7]; x = b; continue; }
            const float X = x + 0.5f - R, L2 = X * X + YY; cover[x] = x >= in && x < w - in ? 255 : (uint8_t)(255 * clamp1(R + 0.5f - sqrtf(L2)));   /* a colour outside the circle too: dome_put takes the nearest one for its own rim */
            int i = (int)((L2 - from2) * per + 0.5f); if (i > RAMP) i = RAMP; if (i <= 0) { px[x] = flat[x & 7]; continue; }
            int f = FACE((X * lx + lit_y) * per_r[i]); if (f < 0) f = 0; else if (f > FACES) f = FACES;
            const float v = 127 * (hi[i] * to[f] - low[i] * off[f]); const bool up = v > 0; int far = (int)((up ? v * much[1] : -v * much[0]) + 0.5f); if (far > 127) far = 127; px[x] = BALL_PX(way[up], far, dot[x & 7] * 32 + 16);
        }
    }
    return true;
}
