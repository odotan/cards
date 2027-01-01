#include "pin.h"
#include <math.h>
#include "rand.h"
#include "memzero.h"
#include "styles_defaults.h"
/* Which number falls when, where from and how big it is: drawn anew each time the page opens. The fall itself is circles.c's, the same as on every page */
static uint32_t any(void) { uint32_t v; random_buffer((uint8_t *)&v, sizeof v); return v; }
uint32_t pin_below(uint32_t n) { const uint32_t most = UINT32_MAX - UINT32_MAX % n; uint32_t v; do v = any(); while (v >= most); return v % n; }
static float between(float a, float b) { return a + (b - a) * (float)(any() >> 8) / 16777215.0f; }
void pin_deal_new(pin_deal *d, bool ok) {
    d->n = PIN_ERASE; for (int i = 0; i < d->n; i++) d->number[i] = (uint8_t)i;
    for (int i = PIN_ERASE - 1; i > 0; i--) { const uint32_t j = pin_below((uint32_t)i + 1); const uint8_t n = d->number[i]; d->number[i] = d->number[j]; d->number[j] = n; }
    for (int i = 0; i < d->n; i++) { d->r[i] = between(STY_PIN_LEAST, ok ? STY_PIN_MOST_OK : STY_PIN_MOST); d->in[i] = between(-STY_PIN_IN, STY_PIN_IN); }
}
/* Whole inside the glass, none on another, and none on the title, the dots, "Forgot?" or his eyes */
bool pin_pile_good(const float *x, const float *y, const float *r, int n) {
    for (int i = 0; i < n; i++) {
        if (sqrtf(x[i] * x[i] + y[i] * y[i]) + r[i] > 1.0f) return false; if (y[i] - r[i] < STY_PIN_LEVEL) return false;
        const float dx = fmaxf(fabsf(x[i]) - STY_PIN_HEAD_X, 0), dy = fmaxf(y[i] - STY_PIN_HEAD_Y, 0); if (dx * dx + dy * dy < r[i] * r[i]) return false;
        const float ex = fmaxf(fabsf(x[i]) - STY_PIN_EYES_X, 0), ey = fmaxf(y[i] - STY_PIN_EYES_Y, 0); if (ex * ex + ey * ey < r[i] * r[i]) return false;
        for (int j = i + 1; j < n; j++) if (sqrtf((x[i] - x[j]) * (x[i] - x[j]) + (y[i] - y[j]) * (y[i] - y[j])) < r[i] + r[j] - 0.004f) return false;
    }
    return true;
}
