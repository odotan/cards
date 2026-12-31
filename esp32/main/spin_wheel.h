#pragma once
#include <math.h>
#include <stdbool.h>
#include "styles_defaults.h"
/* spin_wheel.h: how the wheel of Spin a seed turns, with nothing drawn and nothing of the chip in it, so that tests/host/spin.c can flick it. Degrees, seconds; shared/styles.js spin.
   Under a finger it goes with the finger. A swipe throws it: least to top whole turns by how fast the finger was, and by chance up to one more, so that every number is as likely as any other wherever it began; it flies, slows down as something heavy does, and where it comes to rest the number
   counts. A finger put on it while it runs stops it at once, as on a little wheel in the hand, and where it stands then counts, unless that finger throws it again. What is no swipe is no spin: the wheel goes back to where it stood. */
typedef struct { float a, t; } spin_at;
typedef enum { SPIN_GOES, SPIN_STOPS, SPIN_BACK } spin_says; /* it came to rest just now, on a number; or it is back where it stood, and nothing counts */
typedef struct { float ang, v, base, sum, from; bool down, turns, with, thrown; double moved, was; spin_at at[8]; int n; double t0; } spin_wheel;   /* with: it goes with the finger just now; v: its speed, base: what it had before this finger, sum: the way of the finger, at: its last places; thrown: by a swipe since it last stood, from: where that was */
static inline float spin_far(float v) { return v / STY_SPIN_DRAG - STY_SPIN_RUB / (STY_SPIN_DRAG * STY_SPIN_DRAG) * logf(1 + STY_SPIN_DRAG * v / STY_SPIN_RUB); }   /* how far a wheel of that speed still goes */
static inline float spin_for(float far) { float a = 0, b = STY_SPIN_MOST; for (int i = 0; i < 24; i++) { const float m = (a + b) / 2; if (spin_far(m) < far) a = m; else b = m; } return b; }   /* and the speed for so far */
static inline float spin_cap(float v) { return fmaxf(-STY_SPIN_MOST, fminf(STY_SPIN_MOST, v)); }
static inline void spin_down(spin_wheel *w, double t) { if (w->turns && w->thrown) w->v = 0; if (!w->turns) w->from = w->ang; w->down = true; w->with = false; w->base = w->v; w->sum = 0; w->t0 = w->moved = w->was = t; w->n = 1; w->at[0] = (spin_at){ 0, 0 }; }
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
static inline void spin_up(spin_wheel *w, double t, float chance) {   /* chance: 0 to 1, any as likely as the next */
    if (!w->down) return; w->down = false; if (!w->thrown) w->v = 0; if (t - w->moved > STY_SPIN_LATE_S || fabsf(w->sum) < STY_SPIN_LEAST) return;
    const spin_at *const e = &w->at[w->n - 1], *b = e; while (b > w->at && e->t - b[-1].t <= STY_SPIN_WINDOW_S) b--; if (b == e && b > w->at) b--;
    const float f = (e->a - b->a) / fmaxf(e->t - b->t, STY_SPIN_SHORT_S), k = fmaxf(0, fminf(1, (fabsf(f) - STY_SPIN_PUSH) / (STY_SPIN_FULL - STY_SPIN_PUSH))); if (fabsf(f) < STY_SPIN_PUSH) return;
    const bool same = w->base != 0 && (f > 0) == (w->base > 0); const float far = 360 * (STY_SPIN_TURNS0 + (STY_SPIN_TURNS1 - STY_SPIN_TURNS0) * k + chance) + (same ? spin_far(fabsf(w->base)) : 0);
    w->v = (f > 0 ? 1 : -1) * spin_for(far); w->turns = w->thrown = true;
}
static inline spin_says spin_step(spin_wheel *w, float dt, double t) {
    if (w->down) { if (t - w->moved > STY_SPIN_STILL_S) { const float k = powf(STY_SPIN_HELD, dt); w->base *= k; w->v = w->with ? 0 : w->v * k; } if (!w->with) w->ang += w->v * dt; return SPIN_GOES; }
    if (!w->turns) return SPIN_GOES;
    if (!w->thrown) { w->ang += (w->from - w->ang) * (1 - expf(-dt / STY_SPIN_BACK_S)); if (fabsf(w->from - w->ang) > .3f) return SPIN_GOES; w->ang = w->from; w->v = 0; w->turns = false; return SPIN_BACK; }
    w->ang += w->v * dt; const float s = w->v > 0 ? 1 : -1; w->v -= s * (fabsf(w->v) * STY_SPIN_DRAG + STY_SPIN_RUB) * dt; if (w->v * s > STY_SPIN_REST) return SPIN_GOES; w->v = 0; w->turns = w->thrown = false; return SPIN_STOPS;
}
/* How it is seen. A wheel that turns by most of a turn from one picture to the next looks as if it stood, or went back: so while it flies it is drawn slower, by step degrees a picture and fast a second at most, however fast it is. What
   that leaves behind is caught up on the way down, while nobody can read a number yet, and where it stands is always where it really is */
typedef struct { float off, ang, step; } spin_sight;         /* off: how far the drawn wheel is from the real one; ang: as it is drawn, step: by how much it turned since the last picture */
static inline bool spin_seen(spin_sight *s, const spin_wheel *w, float dt) {   /* whether it still catches up */
    const float v = w->turns || w->down ? w->v : 0, a = fabsf(v), most = fminf(STY_SPIN_SEEN_FAST, STY_SPIN_SEEN_STEP / fmaxf(dt, .008f)), from = .6f * most; float go = a;
    if (!(w->down && w->with) && a > from) go = from + (most - from) * (1 - expf(-(a - from) / (most - from))); float to = (v < 0 ? -1 : 1) * go * dt; s->off = remainderf(s->off + to - v * dt, 360);
    if (a < most) { const bool soon = w->down || !w->turns; float k = s->off * (1 - expf(-dt / (soon ? STY_SPIN_SEEN_SOON_S : STY_SPIN_SEEN_CATCH_S))); if (!soon) k = fmaxf(-.35f * fabsf(to), fminf(.35f * fabsf(to), k)); s->off -= k; to -= k; if (fabsf(s->off) < .05f) s->off = 0; }
    s->ang = w->ang + s->off; s->step = to; return s->off != 0;
}
