/* top_area.c: see top_area.h */
#include <math.h>
#include "top_area.h"
#include "dome.h"
#include "styles_defaults.h"
#define R (STY_ARC_R * DOME_W / 2)
#define NIGHT 0x0883
static inline uint16_t mix(uint16_t a, uint16_t b, uint32_t w32) {
    const uint32_t p = (a | (uint32_t)a << 16) & 0x07E0F81F, q = (b | (uint32_t)b << 16) & 0x07E0F81F, m = (p + ((q - p) * w32 >> 5)) & 0x07E0F81F; return (uint16_t)(m | m >> 16);
}
int top_area_ends(float low) { return (int)ceilf(low + STY_TOP_SHADOW_W) + 1; }
void top_area_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2, float low, uint32_t c, uint32_t page, int strength) {
    static uint8_t dark[33]; if (!dark[32]) for (int i = 0; i <= 32; i++) dark[i] = (uint8_t)(32 * STY_TOP_SHADOW_DARK * powf(i / 32.0f, STY_TOP_SHADOW_POW) + .5f);
    const float cx = DOME_W / 2.0f, cy = low - R, far = strength ? STY_TOP_SHADOW_W : .5f; const uint16_t own = (uint16_t)((c >> 8 & 0xF800) | (c >> 5 & 0x7E0) | (c >> 3 & 31)); uint32_t lean = 0;
    for (int k = 0; k < 24; k += 8) { const float a = c >> k & 255, b = page >> k & 255; lean |= (uint32_t)(a + (b - a) * STY_TOP_LEAN + .5f) << k; }
    dome_rim q; dome_rim_set(&q, cx, cy, R, dome_look(lean), strength, 1); dome_rim_wide(&q, STY_TOP_EDGE, STY_TOP_MUCH, lean);
    for (int y = y1; y <= y2 && y < low + far + 1; y++, px += stride) {
        const float Y = y + .5f - cy, o2 = (R + far) * (R + far) - Y * Y, i2 = (R - 1) * (R - 1) - Y * Y; if (o2 <= 0) continue;
        const float o = sqrtf(o2), i = i2 > 0 ? sqrtf(i2) : -1; int a = (int)floorf(cx - o), b = (int)ceilf(cx + o); if (a < x1) a = x1; if (b > x2) b = x2;
        const int in = i > 0 ? (int)ceilf(cx - i) : x2 + 1, out = i > 0 ? (int)floorf(cx + i) - 1 : x2;   /* from in to out all of it is the area's */
        for (int x = a; x <= b; x++) {
            uint16_t *const p = px + x - x1; if (x >= in && x <= out) { *p = own; continue; } const float X = x + .5f - cx, d = sqrtf(X * X + Y * Y) - R;
            if (strength && d > -.5f && d < far) *p = mix(*p, NIGHT, dark[(int)(32 * (1 - (d > 0 ? d : 0) / far))]); if (d < .5f) *p = mix(*p, own, d <= -.5f ? 32 : (uint32_t)((.5f - d) * 32));
        }
        if (strength) dome_rim_row(&q, px - x1, x1, x2, y);
    }
}
