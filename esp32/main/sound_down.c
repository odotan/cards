#include "sound_down.h"
#include <math.h>
#define TAPS 48                                             /* at 48,000 a second: every other number is a 0 that was put between, so each result takes 24 of them */
static float fir[TAPS];
static void make(void) {
    float sum = 0; for (int i = 0; i < TAPS; i++) { const float t = i - (TAPS - 1) / 2.0f, x = 2 * (float)M_PI * 7200 / 48000 * t, wide = .54f - .46f * cosf(2 * (float)M_PI * i / (TAPS - 1)); fir[i] = sinf(x) / x * wide; sum += fir[i]; }
    for (int i = 0; i < TAPS; i++) fir[i] *= 2 / sum;
}
int sound_down(sound_way *w, const int32_t *in, int n, int16_t *out) {
    if (!w->on) { make(); w->on = true; w->dc = n ? in[0] : 0; } int k = 0;
    for (int i = 0; i < n; i++) {
        w->dc += (in[i] - w->dc) * (2 * (float)M_PI * 60 / SOUND_IN); w->at = (w->at + 1) % 24; w->had[w->at] = in[i] - w->dc;
        for (int half = 0; half < 2; half++) {              /* at 48,000: the number itself, then a 0; every third place is a number of 16,000 */
            if (w->step++ % 3) { if (w->step == 3) w->step = 0; continue; }
            float y = 0; for (int j = 0; j < 24; j++) y += fir[2 * j + half] * w->had[(w->at + 24 - j) % 24];
            const long v = lrintf(y); out[k++] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
        }
    }
    return k;
}
