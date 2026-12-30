#pragma once
#include <math.h>
#include <stdbool.h>
#include "styles_defaults.h"
/* spin_wheel.h: how the wheel of Spin a seed turns, with nothing drawn and nothing of the chip in it, so that tests/host/spin.c can flick it. Degrees, seconds; shared/styles.js spin.
   Under a finger it goes with the finger, and one that turns faster than the finger goes on by itself. Letting go throws it: the finger's speed over its last moments, more than once over when it was a flick, on top of
   what the wheel had when the finger came, so that one flick after another builds up. A short hit counts by its way, however few readings the touch chip gave of it. A finger that rests on it stops it. */
typedef struct { float a, t; } spin_at;
typedef struct { float ang, v, base, sum; bool down, turns, with; double moved, was; spin_at at[8]; int n; double t0; } spin_wheel;   /* with: it goes with the finger just now; v: its speed, base: what it had before this finger, sum: the way of the finger, at: its last places */
static inline float spin_cap(float v) { return fmaxf(-STY_SPIN_MOST, fminf(STY_SPIN_MOST, v)); }
static inline void spin_down(spin_wheel *w, double t) { w->down = true; w->with = false; w->base = w->v; w->sum = 0; w->t0 = w->moved = w->was = t; w->n = 1; w->at[0] = (spin_at){ 0, 0 }; }
static inline float spin_way(float x, float y, float dx, float dy) {   /* how far the wheel goes round for a finger at x, y from its middle that moves by dx, dy. Near the middle that would run away: there it is as at hub, and sideways pushes it too, like a hand flat on it */
    const float r = sqrtf(x * x + y * y), k = fmaxf(r, STY_SPIN_HUB); float d = (x * dy - y * dx) / (k * k); if (r < STY_SPIN_HUB) d += (1 - r / STY_SPIN_HUB) * dx / STY_SPIN_HUB; return d * 57.29578f;
}
static inline void spin_move(spin_wheel *w, float way, double t) {
    if (!w->down) return; const float dt = (float)(t - w->was); if (way == 0) return; w->was = w->moved = t; w->sum += way;
    if (w->n == 8) { for (int i = 1; i < 8; i++) w->at[i - 1] = w->at[i]; w->n = 7; } w->at[w->n++] = (spin_at){ w->sum, (float)(t - w->t0) };
    const float f = way / fmaxf(dt, .008f); if (fabsf(w->sum) < STY_SPIN_LEAST && !w->turns) return; w->turns = true;
    if (w->v == 0 || (f > 0) == (w->v > 0)) { if (w->with || fabsf(f) >= fabsf(w->v)) { w->with = true; w->ang += way; w->v = spin_cap(f); } }   /* it goes with the finger, exactly */
    else { w->with = false; w->v += (f - w->v) * (1 - expf(-fmaxf(dt, .008f) / STY_SPIN_AGAINST_S)); }   /* against it: slower, then round the other way */
}
static inline void spin_up(spin_wheel *w, double t) {
    if (!w->down) return; w->down = false; if (t - w->moved > STY_SPIN_LATE_S || fabsf(w->sum) < STY_SPIN_LEAST) return;
    const spin_at *const e = &w->at[w->n - 1], *b = e; while (b > w->at && e->t - b[-1].t <= STY_SPIN_WINDOW_S) b--; if (b == e && b > w->at) b--;
    const float f = (e->a - b->a) / fmaxf(e->t - b->t, STY_SPIN_SHORT_S), k = 1 + (STY_SPIN_FLICK - 1) * fmaxf(0, fminf(1, (fabsf(f) - STY_SPIN_FLICK_FROM) / (STY_SPIN_FLICK_FULL - STY_SPIN_FLICK_FROM)));
    if (f == 0) return; const bool same = w->base == 0 || (f > 0) == (w->base > 0); w->v = spin_cap((same ? w->base : w->v) + k * f); w->turns = true;
}
static inline bool spin_step(spin_wheel *w, float dt, double t) {   /* true: it came to rest just now */
    if (w->down) { if (t - w->moved > STY_SPIN_STILL_S) { const float k = powf(STY_SPIN_HELD, dt); w->base *= k; w->v = w->with ? 0 : w->v * k; } if (!w->with) w->ang += w->v * dt; return false; }
    if (!w->turns) return false; w->ang += w->v * dt; const float s = w->v > 0 ? 1 : -1; w->v -= s * (fabsf(w->v) * STY_SPIN_DRAG + STY_SPIN_RUB) * dt; if (w->v * s > STY_SPIN_REST) return false; w->v = 0; w->turns = false; return true;
}
