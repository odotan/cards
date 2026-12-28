/* swap.c - see swap.h. Whole numbers wherever there is one sum for every pixel, so that both boards can draw it: a row is a few straight runs, and only the ends of them are blended. */
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "boards.h"
#include "styles_defaults.h"
#include "swap.h"
static const char *const NAMES[] = STY_TRAY_NAMES; static const uint8_t COINS[] = STY_TRAY_COINS; static const uint32_t UNITS[] = STY_TRAY_UNITS; static const uint16_t STEPS[] = STY_TRAY_STEPS;
_Static_assert(sizeof NAMES / sizeof *NAMES == SWAP_PEOPLE && SWAP_PEOPLE <= 127 && SWAP_SLOTS <= 127, "shared/styles.js swap: too many for swap.h");
#define TAU 6.2831853f
static int mod(int a, int n) { return (a % n + n) % n; }
const char *swap_name(int p) { return NAMES[p]; }
int swap_coin(int c) { return COINS[c]; }
void swap_make(swap_wheel *w, int id, int n) { memset(w, 0, sizeof *w); w->id = (uint8_t)id; w->n = (uint8_t)n; w->clicks = 1; memset(w->who, -1, sizeof w->who); memset(w->coin, -1, sizeof w->coin); }
int swap_in(const swap_wheel *w, int slot) { int k = 0; for (int p = 0; p < SWAP_PEOPLE; p++) k += w->who[p] == slot; return k; }
bool swap_sits(const swap_wheel *w, int p) { return w->who[p] >= 0 && w->who[p] < w->n; }
void swap_set_slots(swap_wheel *w, int n) { w->n = (uint8_t)(n < STY_TRAY_LEAST ? STY_TRAY_LEAST : n > STY_TRAY_MOST ? STY_TRAY_MOST : n); }
int swap_clicks(const swap_wheel *w) { return w->clicks < w->n ? w->clicks : w->n - 1; }
void swap_seat(swap_wheel *w, int p, int slot) {
    const int was = w->who[p], from = swap_sits(w, p) ? was : -1; if (from == slot && slot >= 0) return; if (from < 0 && was >= w->n && swap_in(w, was) == 1) w->coin[was] = -1;
    w->who[p] = (int8_t)slot; if (from < 0 || swap_in(w, from)) return;
    if (slot < 0) w->coin[from] = -1; else if (w->coin[slot] < 0) { w->coin[slot] = w->coin[from]; w->step[slot] = w->step[from]; w->coin[from] = -1; }
}
int swap_emptiest(const swap_wheel *w) { int best = 0, least = 1000; for (int i = 0; i < w->n; i++) { const int k = swap_in(w, i); if (k < least) { least = k; best = i; } } return best; }
int swap_from(int n, int slot, int clicks) { return mod(slot - clicks, n); }
void swap_landed(swap_wheel *w, int clicks) {
    int8_t c[SWAP_SLOTS]; uint8_t s[SWAP_SLOTS]; memcpy(c, w->coin, sizeof c); memcpy(s, w->step, sizeof s);
    for (int i = 0; i < w->n; i++) { const int f = swap_from(w->n, i, clicks); w->coin[i] = c[f]; w->step[i] = s[f]; }
}
void swap_amount(int c, int step, int people, char *b, size_t size) {
    const uint64_t q = (uint64_t)UNITS[c] * STEPS[step], k = (uint64_t)(people < 1 ? 1 : people); uint64_t d = 1; while (q >= k * d * 1000) d *= 10;
    const uint64_t v = (2 * q + k * d) / (2 * k * d) * d; const uint32_t whole = (uint32_t)(v / 10000000), low = (uint32_t)(v % 10000000); char f[8]; snprintf(f, sizeof f, "%07u", (unsigned)low); int n = 7; while (n && f[n - 1] == '0') f[--n] = 0;
    snprintf(b, size, n ? "%u.%s" : "%u", (unsigned)whole, f);
}
static int draw(int n, uint32_t (*bits)(void)) { const uint32_t top = (uint32_t)(0x100000000ull / (uint32_t)n * (uint32_t)n - 1); uint32_t v; do v = bits(); while (v > top); return (int)(v % (uint32_t)n); }   /* 0 to n - 1, each as likely as any other */
int swap_any(int n, uint32_t (*bits)(void)) { static const int t[2] = STY_TRAY_ANY_TURNS; const int r = draw(n, bits); return t[0] * n + r + n * draw(t[1] - t[0] + (r ? 0 : 1), bits); }
int swap_swiped(float v, int n, uint32_t (*bits)(void)) { const int far = (int)lrintf(fabsf(v) * STY_TRAY_TURNS_PER_SPEED * n); return (far > n ? far : n) + draw(n, bits); }
float swap_time(int c) { const float t = 1 + 1.05f * logf(1 + (float)c); return c == 1 ? STY_TRAY_ONE_MS / 1000 : t > STY_TRAY_MOST_MS / 1000 ? STY_TRAY_MOST_MS / 1000 : t; }
float swap_free_time(float c, float v) { static const float s[2] = STY_TRAY_SWIPE_S; const float t = 2.7f * c / fabsf(v); return t < s[0] ? s[0] : t > s[1] ? s[1] : t; }
static float low(float u) { const float a = powf(1 - u, 2.7f); return -10 * (u * a / 2.7f + a * (1 - u) / 9.99f); }
static float ran(float u) {                                 /* how far it has come when u of the time is over: its speed grows for a tenth of it, then falls as (1 - u) to the 1.7 */
    static float A, B; if (!B) { A = low(.1f) - low(0); B = powf(.9f, 2.7f); } return (u < .1f ? low(u) - low(0) : A + (B - powf(1 - u, 2.7f)) / 2.7f) / (A + B / 2.7f);
}
float swap_at(float p0, float p1, float t, float T, bool free) { const float u = t / T, d = p1 - p0; return u >= 1 ? p1 : p0 + d * (free ? 1 - powf(1 - u, 2.7f) : fabsf(d) <= 1.01f ? u * u * (3 - 2 * u) : ran(u)); }
uint32_t swap_hue(int i, int n, bool ink) {
    static const float light[2] = STY_TRAY_LIGHT, pen[2] = STY_TRAY_INK; const float h = (float)i / n * TAU + STY_TRAY_HUE_FROM, c = ink ? pen[1] : STY_TRAY_CHROMA; return dome_lch(ink ? pen[0] : light[i & 1], c * cosf(h), c * sinf(h));
}

/* ---------- the picture ---------- */
static inline uint16_t blend(uint32_t c, uint32_t t, uint32_t n) {   /* n 32nds of the way from c to t */
    c = (c | c << 16) & 0x07E0F81Fu; t = (t | t << 16) & 0x07E0F81Fu; c = (c * (32 - n) + t * n) >> 5 & 0x07E0F81Fu; return (uint16_t)(c | c >> 16);
}
void FAST_CODE swap_disc_row(float cx, float cy, float r, uint16_t *px, int x1, int x2, int y, uint16_t c) {
    const float dy = y + .5f - cy, h = (r + .5f) * (r + .5f) - dy * dy; if (h <= 0) return; const float w = sqrtf(h); int a = (int)ceilf(cx - w - .5f), b = (int)floorf(cx + w - .5f); if (a < x1) a = x1; if (b > x2) b = x2; if (a > b) return;
    const int X0 = 1 - (int)lrintf(2 * cx), Y = (int)lrintf(2 * dy), out = (int)((2 * r + 1) * (2 * r + 1)), in = (int)((2 * r - 1) * (2 * r - 1)), R = (int)(8 * r) + 1;
    for (int k = 0; k < 2; k++) for (int x = k ? b : a; k ? x >= a : x <= b; x += k ? -1 : 1) { const int X = 2 * x + X0, D = X * X + Y * Y; if (D <= in) { if (k) b = x; else a = x; break; } if (!k || x > a) px[x] = blend(px[x], c, (uint32_t)((out - D) * 32 / R) > 32 ? 32 : (uint32_t)((out - D) * 32 / R)); if (!k && x == b) return; }
    for (int x = a; x <= b; x++) px[x] = c;
}
void swap_ring_set(swap_ring *q, float cx, float cy, float r0, float r1, float slots, float turn, const uint16_t *color, swap_ray *room, int dome) {
    const int n = (int)ceilf(slots); *q = (swap_ring){ .cx = cx, .cy = roundf(2 * cy) / 2, .r0 = r0, .r1 = r1, .n = n, .turn = turn, .step = TAU / slots, .color = color, .ray = room }; q->seams = q->step * r1 > 5;
    dome_rim_set(&q->rim, cx, q->cy, r1, DOME_PALE, dome, 1); if (dome < 1) q->rim.k = 0;
    const float from = turn - q->step / 2 - TAU / 4;
    for (int down = 0; down < 2; down++) {
        const int at = q->rays;
        for (int i = 0; i < n; i++) {
            const float a = from + i * q->step, s = sinf(a), c = cosf(a), t = fabsf(s); const bool flat = t < .03f; if (!flat && (s > 0) != down) continue;   /* one that lies nearly flat is a line in both halves */
            const float x = cx + c * r1, y = q->cy + s * r1, X = cx + c * r0, Y = q->cy + s * r0; if ((x < -20 && X < -20) || (x > 380 && X > 380) || (y < -20 && Y < -20) || (y > 380 && Y > 380)) continue;   /* out of view */
            const swap_ray r = { .k = t < 1e-3f || (s > 0) != down ? ((c > 0) == down ? 1e3f : -1e3f) : c / s, .s = t, .z = s, .flat = flat, .right = c > 0, .slot = (int16_t)i };
            int k = q->rays++; while (k > at && (q->ray[k - 1].k > r.k) == down && q->ray[k - 1].k != r.k) { q->ray[k] = q->ray[k - 1]; k--; } q->ray[k] = r;   /* from left to right */
        }
        if (!down) q->ups = q->rays;
    }
}
static int slot_at(const swap_ring *q, float dx, float dy) { const float a = (atan2f(dy, dx) + TAU / 4 - q->turn) / TAU + .5f * q->step / TAU, s = (a - floorf(a)) * TAU / q->step; return s >= q->n ? q->n - 1 : (int)s; }
static void FAST_CODE part(const swap_ring *q, uint16_t *px, int a, int b, float dy, const float *cross, const swap_ray *ray, int n, bool up) {   /* pixels a to b of one run of it, across the slots */
    if (a > b) return; int k = 0; while (k < n && cross[k] <= a + .5f) k++;
    int s = k > 0 ? (up ? ray[k - 1].slot : mod(ray[k - 1].slot - 1, q->n)) : k < n ? (up ? mod(ray[k].slot - 1, q->n) : ray[k].slot) : slot_at(q, a + .5f - q->cx, dy);
    for (int x = a; x <= b;) { int e = b; if (k < n && cross[k] < b + .5f) { e = (int)ceilf(cross[k] - .5f) - 1; if (e < x - 1) e = x - 1; } const uint16_t c = q->color[s]; for (; x <= e; x++) px[x] = c; if (k >= n || cross[k] >= b + .5f) break; s = up ? ray[k].slot : mod(ray[k].slot - 1, q->n); k++; }
}
void FAST_CODE swap_ring_row(const swap_ring *q, uint16_t *px, int x1, int x2, int y, uint16_t ground) {
    const float dy = y + .5f - q->cy, y2 = dy * dy, h1 = (q->r1 + .5f) * (q->r1 + .5f) - y2; if (h1 <= 0) return; const float w1 = sqrtf(h1), h0 = (q->r0 - .5f) * (q->r0 - .5f) - y2, w0 = h0 > 0 ? sqrtf(h0) : -1;
    const bool up = dy < 0; const swap_ray *const ray = up ? q->ray : q->ray + q->ups; const int n = up ? q->ups : q->rays - q->ups; float cross[SWAP_RAYS(SWAP_SLOTS)]; for (int i = 0; i < n; i++) cross[i] = q->cx + dy * ray[i].k;
    int run[2][2], runs = 0; { const int l = (int)ceilf(q->cx - w1 - .5f), r = (int)floorf(q->cx + w1 - .5f); if (w0 < 0) { run[0][0] = l; run[0][1] = r; runs = 1; } else { run[0][0] = l; run[0][1] = (int)floorf(q->cx - w0 - .5f); run[1][0] = (int)ceilf(q->cx + w0 - .5f); run[1][1] = r; runs = 2; } }
    const int X0 = 1 - (int)lrintf(2 * q->cx), Y = (int)lrintf(2 * dy), Y2 = Y * Y, o1 = (int)((2 * q->r1 + 1) * (2 * q->r1 + 1)), i1 = (int)((2 * q->r1 - 1) * (2 * q->r1 - 1)), o0 = (int)((2 * q->r0 + 1) * (2 * q->r0 + 1)), i0 = (int)((2 * q->r0 - 1) * (2 * q->r0 - 1)), R1 = (int)(8 * q->r1) + 1, R0 = (int)(8 * q->r0) + 1;
    for (int j = 0; j < runs; j++) {
        const int a = run[j][0] < x1 ? x1 : run[j][0], b = run[j][1] > x2 ? x2 : run[j][1]; if (a > b) continue; part(q, px, a, b, dy, cross, ray, n, up);
        if (q->seams) {                                      /* a line of the ground between two slots */
            const float half = STY_TRAY_SEAM * 180;
            for (int i = 0; i < n; i++) {
                const float reach = ray[i].flat ? 1e3f : (half + .5f) / ray[i].s; int f = (int)ceilf(cross[i] - reach - .5f), l = (int)floorf(cross[i] + reach - .5f); if (ray[i].flat) { f = ray[i].right ? (int)q->cx : a; l = ray[i].right ? b : (int)q->cx; } if (f < a) f = a; if (l > b) l = b;
                for (int x = f; x <= l; x++) { const float d = ray[i].flat ? fabsf((x + .5f - q->cx) * ray[i].z - (ray[i].right ? dy : -dy)) : fabsf(x + .5f - cross[i]) * ray[i].s, t = half + .5f - d; if (t > 0) px[x] = blend(px[x], ground, t >= 1 ? 32 : (uint32_t)(t * 32)); }
            }
        }
        dome_rim_row(&q->rim, px, a, b, y);
        int at = a; for (int k = 0; k < 2; k++) for (int x = k ? b : a; k ? x > at : x <= b; x += k ? -1 : 1) {   /* its own two edges, from either end */
            const int X = 2 * x + X0, D = X * X + Y2; if (!k) at = x; if (D <= i1 && D >= o0) break;
            int in = D > i1 ? (o1 - D) * 32 / R1 : 32; if (D < o0) { const int v = (D - i0) * 32 / R0; if (v < in) in = v; } if (in < 32) px[x] = blend(ground, px[x], in < 0 ? 0 : (uint32_t)in);
        }
    }
}
