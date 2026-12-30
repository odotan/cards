/* top_area.c: see top_area.h */
#include <math.h>
#include <string.h>
#include "top_area.h"
#include "dome.h"
#include "boards.h"
#include "styles_defaults.h"
#define R (STY_ARC_R * DOME_W / 2)
#define NIGHT 0x0883
static inline uint16_t mix(uint16_t a, uint16_t b, uint32_t w32) {
    const uint32_t p = (a | (uint32_t)a << 16) & 0x07E0F81F, q = (b | (uint32_t)b << 16) & 0x07E0F81F, m = (p + ((q - p) * w32 >> 5)) & 0x07E0F81F; return (uint16_t)(m | m >> 16);
}
int top_area_ends(float low) { return (int)ceilf(low + STY_TOP_SHADOW_W) + 1; }
float top_area_edge(float low) { const float v = (low - STY_TOP_FADE_FROM) / (STY_TOP_FADE_TO - STY_TOP_FADE_FROM), u = v < 0 ? 0 : v > 1 ? 1 : v; return 1 - u * u * (3 - 2 * u); }
static uint8_t dark[33];
void top_area_set(top_area *q, float low, float side, uint32_t c, uint32_t page, int strength) {
    if (!dark[32]) for (int i = 0; i <= 32; i++) dark[i] = (uint8_t)(32 * STY_TOP_SHADOW_DARK * powf(i / 32.0f, STY_TOP_SHADOW_POW) + .5f);
    uint32_t lean = 0; for (int k = 0; k < 24; k += 8) { const float a = c >> k & 255, b = page >> k & 255; lean |= (uint32_t)(a + (b - a) * STY_TOP_LEAN + .5f) << k; }
    if (low < 2 * STY_TOP_SHADOW_W) low = 1.5f * low - STY_TOP_SHADOW_W;   /* out of sight its shadow is too */
    q->cx = DOME_W / 2.0f + side; q->cy = low - R; q->low = low; q->far = strength ? STY_TOP_SHADOW_W : .5f; q->strength = strength; q->own = (uint16_t)((c >> 8 & 0xF800) | (c >> 5 & 0x7E0) | (c >> 3 & 31));
    dome_rim_set(&q->rim, q->cx, q->cy, R, dome_look(lean), strength, 1); dome_rim_wide(&q->rim, STY_TOP_EDGE, STY_TOP_MUCH * top_area_edge(low), lean);
}
void FAST_CODE top_area_row(const top_area *q, uint16_t *px, int x1, int x2, int y, const uint16_t *line) {
    if (y >= q->low + q->far + 1) return; const float far = q->far, cx = q->cx, Y = y + .5f - q->cy, o2 = (R + far) * (R + far) - Y * Y, i2 = (R - 1) * (R - 1) - Y * Y; if (o2 <= 0) return;
    const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : -1; int a = (int)floorf(cx - o), b = (int)ceilf(cx + o); if (a < x1) a = x1; if (b > x2) b = x2;
    const int in = i > 0 ? (int)ceilf(cx - i) : x2 + 1, out = i > 0 ? (int)floorf(cx + i) - 1 : x2;   /* from in to out all of it is the area's */
    for (int x = a; x <= b; x++) {
        if (x >= in && x <= out) { const int e = out < b ? out : b; if (line) memcpy(px + x, line + x, 2 * (size_t)(e - x + 1)); else for (int k = x; k <= e; k++) px[k] = q->own; x = e; continue; }
        const float X = x + .5f - cx, d = sqrtf(X * X + Y * Y) - R; uint16_t *const p = px + x;
        if (q->strength && d > -.5f && d < far) *p = mix(*p, NIGHT, dark[(int)(32 * (1 - (d > 0 ? d : 0) / far))]); if (d < .5f) *p = mix(*p, line ? line[x] : q->own, d <= -.5f ? 32 : (uint32_t)((.5f - d) * 32));
    }
    if (q->strength) dome_rim_row(&q->rim, px, x1, x2, y);
}
void top_area_rows(const top_area *q, uint16_t *px, int stride, int x1, int y1, int x2, int y2) { for (int y = y1; y <= y2 && y < q->low + q->far + 1; y++, px += stride) top_area_row(q, px - x1, x1, x2, y, NULL); }
