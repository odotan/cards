/* roll.c: see roll.h */
#include <math.h>
#include <string.h>
#include "roll.h"
#include "dome.h"
#include "esp_heap_caps.h"
#include "styles_defaults.h"
#define W_ 360
#define R_ 180.0f
static float clampf(float a, float v, float b) { return v < a ? a : v > b ? b : v; }

/* ---------- how it moves: v' = -(a + b v) ---------- */
static void slowing(float *a, float *b) { *b = STY_WHEEL_DRY / STY_WHEEL_SECONDS; *a = STY_WHEEL_HARD * *b / (expf(STY_WHEEL_DRY) - 1); }
static float goes(float v) { float a, b; slowing(&a, &b); v = fabsf(v); return v / b - a / b * logf(1 + v * b / a) / b; }   /* how far, before it stands still */
void roll_make(roll_t *r, float lo, float hi, float each) { *r = (roll_t){ .lo = lo, .hi = hi, .each = each, .rate = 1 }; }
static float past(const roll_t *r) { return r->at < r->lo ? r->at - r->lo : r->at > r->hi ? r->at - r->hi : 0; }
bool roll_turning(const roll_t *r) { return r->held || fabsf(r->v) > 1e-4f || r->eases || past(r) != 0; }
void roll_let_go(roll_t *r, float v) {
    r->held = false; r->v = clampf(-STY_WHEEL_FASTEST, v, STY_WHEEL_FASTEST); r->rate = 1; r->eases = false; if (!r->each) return;
    /* it slows a touch sooner or later than it would, so that it stops right on one: no step to be seen */
    const float sign = r->v < 0 ? -1 : r->v > 0 ? 1 : 0, far = goes(r->v) * sign, to = clampf(r->lo, roundf((r->at + far) / r->each) * r->each, r->hi), way = to - r->at;
    if (fabsf(far) > STY_WHEEL_LAND * r->each && way * far > 0) r->rate = far / way;
    else { r->to = clampf(r->lo, roundf((r->at + sign * fminf(fabsf(far), r->each * .5f)) / r->each) * r->each, r->hi); r->v = 0; r->eases = r->to != r->at; }
}
static void pull(roll_t *r, float by) { const float o = past(r); r->at += o * by > 0 ? by / 3 : by; }
void roll_step(roll_t *r, float dt) {
    if (r->held) { if (r->brake != 0) { r->at += r->brake * dt; r->brake *= expf(-STY_WHEEL_BRAKE * dt); if (fabsf(r->brake) < .02f) r->brake = 0; } return; }
    const float o = past(r);
    if (o != 0) {                                           /* at an end it gives a little and comes back */
        const float w = STY_WHEEL_SPRING; const int n = (int)fmaxf(1, ceilf(dt / .004f)); const float h = dt / n; r->eases = false; r->v = clampf(-6, r->v, 6);
        for (int i = 0; i < n; i++) { r->v += (-w * w * past(r) - 2 * w * r->v) * h; r->at += r->v * h; const float q = past(r); if (q == 0 || (fabsf(q) < 5e-4f && fabsf(r->v) < .01f)) { r->v = 0; r->at = o < 0 ? r->lo : r->hi; break; } }
        return;
    }
    if (r->eases) { const float d = r->to - r->at; if (fabsf(d) < 5e-4f) { r->at = r->to; r->eases = false; } else r->at += d * (1 - expf(-STY_WHEEL_EASE * dt)); return; }
    if (r->v == 0) return;
    float a, b; slowing(&a, &b); a *= r->rate; b *= r->rate; const float s = r->v < 0 ? -1 : 1, v = fabsf(r->v), left = logf(1 + v * b / a) / b, t = fminf(dt, left), e = expf(-b * t);
    r->at += s * ((v + a / b) * (1 - e) / b - a / b * t); r->v = t >= left ? 0 : s * ((v + a / b) * e - a / b); if (r->v == 0 && r->each) r->at = roundf(r->at / r->each) * r->each;
}

/* ---------- the finger: told apart once, as soon as it has moved, and it stays that ---------- */
static void seen(roll_finger *g, float x, float y, uint32_t ms) {
    if (g->hn == 8) { memmove(g->h, g->h + 1, 7 * sizeof g->h[0]); memmove(g->ht, g->ht + 1, 7 * sizeof g->ht[0]); g->hn--; }
    g->h[g->hn][0] = x; g->h[g->hn][1] = y; g->ht[g->hn++] = ms;
    while (g->hn > 2 && ms - g->ht[0] > 90) { memmove(g->h, g->h + 1, (g->hn - 1) * sizeof g->h[0]); memmove(g->ht, g->ht + 1, (g->hn - 1) * sizeof g->ht[0]); g->hn--; }
}
void roll_touch(roll_finger *g, roll_t *r, float x, float y, uint32_t ms) {
    *g = (roll_finger){ .x0 = x, .y0 = y, .last = x, .ran = r && fabsf(r->v) > .3f }; seen(g, x, y, ms);
    if (r) { r->before = r->v; r->when = ms; r->held = true; r->brake = r->v; r->v = 0; r->eases = false; }
}
int roll_move(roll_finger *g, roll_t *r, float x, float y, uint32_t ms) {
    seen(g, x, y, ms); const float dx = x - g->x0, dy = y - g->y0, d = hypotf(dx, dy);
    if (g->how == ROLL_WAITS && d > STY_WHEEL_START) { g->how = -dy > STY_WHEEL_UP * fabsf(dx) ? ROLL_UP : r ? ROLL_TURNS : ROLL_NONE; g->last = g->x0 + dx * STY_WHEEL_START / d; if (r && g->how == ROLL_UP) r->brake = 0; }   /* only the way it took to be told apart is lost */
    if (g->how == ROLL_TURNS) { pull(r, g->last - x); g->last = x; }
    return g->how;
}
bool roll_leave(roll_finger *g, roll_t *r, uint32_t ms) {
    if (r) {
        float v = 0; const int l = g->hn - 1;
        if (g->how == ROLL_TURNS) { v = ms - g->ht[l] > 80 ? 0 : -(g->h[l][0] - g->h[0][0]) / fmaxf(.016f, (g->ht[l] - g->ht[0]) / 1000.0f); if (v * r->before > 0 && ms - r->when < STY_WHEEL_CATCH_S * 1000) v += STY_WHEEL_ADDS * r->before; }   /* a flick the same way, soon enough: it adds up */
        roll_let_go(r, fabsf(v) < .15f ? 0 : v);
    }
    return g->how == ROLL_WAITS && !g->ran;
}

/* ---------- its metal ----------
   The drum stands behind the glass with its axle upright, so that its teeth are far apart in the middle and close together at both ends. One strip of light, worked out
   for each picture, serves every row of it; what a dot of the wheel is on that strip never changes, so it is worked out once. */
#define STRIP 256
#define LUT 256
typedef struct { uint8_t at, add, on, slot, lip; } dot_t;     /* its place on the strip; its row's shade, 128 none; how much of it is metal, the dark slot, the slot's lit lip */
int metal_top, metal_low; static dot_t *dots; static int16_t (*rows)[2]; static float (*still)[5]; static float strip[STRIP]; static uint8_t shade[STRIP];   /* rows: each one's first and last dot */
static float hash[64];
static float edge(float p, float soft) { return clampf(0, p / soft + .5f, 1); }
bool metal_room(void) {
    if (dots) return true;
    const float cy = STY_ARC_TOP + STY_ARC_R, ro = cy - STY_ARC_TOP - STY_WHEEL_INSET, ri = cy - STY_WHEEL_LOW, g = STY_WHEEL_SLOT;   /* the wheel between the two circles round the arc's middle */
    const float low = fminf(1, cy - sqrtf(fmaxf(0, (ri - g) * (ri - g) - 1))), mid = (ro + ri) / 2, half = (ro - ri) / 2 + g;
    metal_top = (int)floorf((cy - ro - 2 * g + 1) * R_); metal_low = (int)fminf(W_ - 1, ceilf((ri - g <= 1 ? 1 + 1 : low + 1) * R_)); const int h = metal_low - metal_top + 1;
    dots = heap_caps_malloc(h * W_ * sizeof *dots, MALLOC_CAP_SPIRAM); rows = heap_caps_malloc(h * sizeof *rows, MALLOC_CAP_SPIRAM); still = heap_caps_malloc(STRIP * sizeof *still, MALLOC_CAP_SPIRAM);
    if (!dots || !rows || !still) { heap_caps_free(dots); heap_caps_free(rows); heap_caps_free(still); dots = NULL; rows = NULL; still = NULL; return false; }
    for (int y = 0; y < h; y++) { rows[y][0] = W_; rows[y][1] = -1;
        for (int x = 0; x < W_; x++) {
            dot_t *o = &dots[y * W_ + x]; *o = (dot_t){ .add = 128 }; const float X = (x + .5f) / R_ - 1, Y = (y + metal_top + .5f) / R_ - 1, r = hypotf(X, cy - Y), u = atan2f(X, cy - Y) * ro / STY_WHEEL_DRUM; if (X * X + Y * Y > 1.02f) continue;
            #define RING(m, w) (clampf(0, ((w) - fabsf(r - (m))) * R_ + .5f, 1))
            o->lip = (uint8_t)(255 * RING(mid - g * .45f, half) + .5f); o->slot = (uint8_t)(255 * RING(mid, half) + .5f); if (fabsf(u) < 1) o->on = (uint8_t)(255 * RING(mid, half - g) + .5f);
            #undef RING
            if (!o->lip && !o->slot) continue; if (x < rows[y][0]) rows[y][0] = x; rows[y][1] = x;
            o->at = (uint8_t)clampf(0, (u + 1) / 2 * STRIP, STRIP - 1); const float c = clampf(-1, (ro - r) / (ro - ri) * 2 - 1, 1), round = powf(fabsf(c), 5); o->add = (uint8_t)lrintf(128 + 100 * ((c < 0 ? .3f : -.62f) * round - .1f * c));   /* its two rims are rounded: the upper one catches the light */
        }
    }
    for (int i = 0; i < STRIP; i++) {
        const float u = (i + .5f) / STRIP * 2 - 1, th = asinf(u), face = fmaxf(0, cosf(th + .38f)), s1 = (th + .34f) / .34f, s2 = (th - .82f) / .2f, shine = expf(-s1 * s1);
        still[i][0] = th; still[i][1] = 2.0f / STRIP / fmaxf(.12f, cosf(th)) / (STY_WHEEL_TEETH / STY_WHEEL_DRUM);   /* how much of a tooth one dot is */
        still[i][2] = -.62f + .95f * face + .55f * shine + .22f * expf(-s2 * s2) - .5f * powf(fabsf(u), 6); still[i][3] = -.95f + .25f * shine; still[i][4] = .35f + .65f * face;   /* a tooth's top, a groove, how much its two edges stand out */
    }
    for (int i = 0; i < 64; i++) { const float v = (float)(sin(i * 127.1 + 3.7) * 43758.5453); hash[i] = (v - floorf(v)) * 2 - 1; }
    return true;
}
void metal_ready(float from, float at) {
    if (!dots) return; if (fabsf(at - from) > 1.2f) from = at;
    const float pitch = STY_WHEEL_TEETH / STY_WHEEL_DRUM, way = at - from, first = fmodf(from, 64 * STY_WHEEL_TEETH); const int K = (int)fminf(8, 1 + ceilf(fabsf(way) / STY_WHEEL_TEETH * 6));   /* the teeth are smeared over the way it went, as the eye sees a fast wheel */
    for (int i = 0; i < STRIP; i++) {
        const float *q = still[i], wide = q[1], soft = fmaxf(.06f, wide), lip = fmaxf(.09f, wide), fade = fminf(1, .5f / wide), rim = q[4] * fade; float v = 0;
        for (int k = 0; k < K; k++) {
            const float p = (q[0] + (K == 1 ? first + way : first + way * (k + .5f) / K) / STY_WHEEL_DRUM) / pitch, i0 = floorf(p), f = p - i0, g = edge(f - (1 - STY_WHEEL_GROOVE), soft) * edge(1 - f, soft) * fade;   /* g: in the groove */
            v += (q[2] + hash[(int)i0 & 63] * .07f) * (1 - g) + q[3] * g + (.42f * fmaxf(0, 1 - fabsf(f - .07f) / lip) - .3f * fmaxf(0, 1 - fabsf(f - (1 - STY_WHEEL_GROOVE - .05f)) / lip)) * rim * (1 - g);
        }
        strip[i] = v / K; shade[i] = (uint8_t)clampf(0, (strip[i] + 1.3f) * 100, 255);   /* hundredths, 130 none */
    }
}
/* Its tones are made of the arc's own colour, its deep tone and its light tone twice over, so that it is metal and never white */
typedef struct { uint32_t key, used; uint8_t t[LUT][3]; uint8_t deep[3], light[3]; } metal_t; static metal_t *metals; static uint32_t metal_n;
static void rgb_of(uint32_t c, float o[3]) { o[0] = c >> 16 & 255; o[1] = c >> 8 & 255; o[2] = c & 255; }
static const metal_t *metal_of(uint32_t rgb, bool plain) {
    const uint32_t key = (rgb & 0xFFFFFF) | (plain ? 2u : 1u) << 24; if (!metals) { metals = heap_caps_calloc(3, sizeof *metals, MALLOC_CAP_SPIRAM); if (!metals) return NULL; }
    metal_t *m = &metals[0]; for (int i = 0; i < 3; i++) if (metals[i].key == key) { metals[i].used = ++metal_n; return &metals[i]; } else if (metals[i].used < m->used) m = &metals[i];
    const bool dark = dome_look(rgb) == DOME_DARK; const uint32_t d1 = dome_deep(rgb), l1 = dome_light(rgb, 1), l2 = dome_light(l1, 1), d2 = dome_deep(d1); float c[7][3], p[6]; int n = 0;
    #define STOP(at, col, k) do { p[n] = at; rgb_of(col, c[n]); for (int j = 0; j < 3; j++) c[n][j] *= k; n++; } while (0)
    if (dark) { STOP(-1, d2, .55f); STOP(-.45f, d1, 1); STOP(0, rgb, 1); STOP(.35f, l1, 1); STOP(.75f, l2, 1); STOP(1.1f, dome_light(l2, 1), 1); }
    else { STOP(-1, dome_deep(d2), .8f); STOP(-.4f, dome_deep(d2), 1); STOP(0, d2, 1); STOP(.4f, d1, 1); STOP(.8f, rgb, 1); STOP(1.1f, dome_light(rgb, .45f), 1); }
    #undef STOP
    for (int i = 0; i < LUT; i++) { float v = i / (LUT - 1.0f) * 2.1f - 1; if (plain) v = v < -.45f ? (dark ? -.6f : -.2f) : (dark ? .35f : .4f); int k = 0; while (k < 4 && v > p[k + 1]) k++; const float t = clampf(0, (v - p[k]) / (p[k + 1] - p[k]), 1); for (int j = 0; j < 3; j++) m->t[i][j] = (uint8_t)(c[k][j] + (c[k + 1][j] - c[k][j]) * t); }
    float q[3]; rgb_of(d2, q); for (int j = 0; j < 3; j++) m->deep[j] = (uint8_t)(q[j] * (dark ? .6f : .85f)); rgb_of(plain ? rgb : l1, q); for (int j = 0; j < 3; j++) m->light[j] = (uint8_t)q[j];
    m->key = key; m->used = ++metal_n; return m;
}
void metal_colour(uint32_t rgb, bool plain) { metal_of(rgb, plain); }
void metal_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2, uint32_t rgb, float dy, float opa, bool plain) {
    if (!dots || opa <= 0) return; const metal_t *m = metal_of(rgb, plain); if (!m) return; const int d = (int)lrintf(dy), o_ = (int)(256 * clampf(0, opa, 1)); static const uint8_t grain[4][4] = { { 0, 8, 2, 10 }, { 12, 4, 14, 6 }, { 3, 11, 1, 9 }, { 15, 7, 13, 5 } };   /* 16-bit colour in dots, so that no bands show */
    for (int y = y1 > metal_top + d ? y1 : metal_top + d; y <= y2 && y <= metal_low + d; y++) {
        const int r = y - d - metal_top, a = x1 > rows[r][0] ? x1 : rows[r][0], b = x2 < rows[r][1] ? x2 : rows[r][1]; uint16_t *p = px + (y - y1) * stride - x1; const dot_t *q = dots + r * W_;
        for (int x = a; x <= b; x++) {
            const dot_t *o = &q[x]; if (!o->lip && !o->slot) continue; const uint32_t was = p[x]; int c[3] = { (was >> 11) * 255 / 31, (was >> 5 & 63) * 255 / 63, (was & 31) * 255 / 31 };
            const int i = (int)clampf(0, (shade[o->at] + o->add - 158) * (LUT / 210.0f), LUT - 1), g = grain[y & 3][x & 3];   /* 158: 130 and 128 less the 100 that -1 is */
            for (int j = 0; j < 3; j++) { int v = c[j]; v += (m->light[j] - v) * o->lip / 255; v += (m->deep[j] - v) * o->slot / 255; v += (m->t[i][j] - v) * o->on / 255; c[j] += (v - c[j]) * o_ / 256; }
            const int R = (c[0] * 2 + g) >> 4, G = (c[1] * 4 + g) >> 4, B = (c[2] * 2 + g) >> 4; p[x] = (uint16_t)((R > 31 ? 31 : R) << 11 | (G > 63 ? 63 : G) << 5 | (B > 31 ? 31 : B));
        }
    }
}
