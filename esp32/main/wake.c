/* wake.c: see wake.h */
#include <math.h>
#include "wake.h"
#include "lvgl.h"
#include "styles_defaults.h"
static struct { float k, v; } all;                          /* how much of it is there */
static bool itself;                                         /* the line came with no finger: then the first one counts as if it weren't there */
static struct { bool on, was, twice, high; float x, y, far; uint32_t t; } held;   /* was: the line was there when the finger came; twice: that was a moment ago, and brought it; high: it came down in the upper half */
static uint32_t came; static float says;                    /* when a finger brought it up, 0: not lately */
void wake_open(void) { all.k = all.v = 0; held.on = itself = false; came = 0; says = 0; }
float wake_much(void) { return LV_CLAMP(0.0f, all.k, 1.0f); }
float wake_says(void) { return LV_MAX(0.0f, 2 * wake_much() - 1) * LV_CLAMP(0.0f, says / STY_WAKE_SAYS_FADE_S, 1.0f); }
bool wake_told(void) { return held.on || says > STY_WAKE_SAYS_FADE_S; }
void wake_comes(show_light *l) { if (l->offer) return; itself = l->offer = true; l->left = l->stay_s; says = STY_WAKE_SAYS_S; }
bool wake_down(show_light *l, float x, float y) {
    const bool self = itself; if (self) itself = l->offer = false; const bool was = !self && (l->offer || all.k > .1f); const uint32_t t = lv_tick_get(); if (light_touch(l) == SHOW_TOUCH_HOME) { held.on = false; return true; }
    says = STY_WAKE_SAYS_S; held.on = true; held.was = was; held.twice = came && t - came < STY_WAKE_TWICE_MS; held.high = y < STY_SHEET_FROM * 180; held.x = x; held.y = y; held.far = 0; held.t = t; came = was ? 0 : LV_MAX(t, 1u); return false;
}
bool wake_move(show_light *l, float x, float y) {
    if (!held.on) return false; light_stay(l); const float d = y - held.y, far = hypotf(x - held.x, d); held.far = LV_MAX(held.far, far); const bool up = d < 0 || held.was;   /* up at any time, down only once the line is there */
    if (far <= STY_WAKE_STILL || fabsf(d) <= (up ? STY_WAKE_SLANT : STY_SHEET_SLANT) * far || (up ? fabsf(d) < STY_WAKE_SWIPE : !(held.high && y > STY_WAKE_FAR))) return false; held.on = false; return true;
}
bool wake_up(show_light *l, float x, float y, bool lost) {
    if (wake_move(l, x, y)) return true; if (!held.on) return false; held.on = false; if (lost || held.far > STY_WAKE_STILL || lv_tick_elaps(held.t) >= 500) return false; if (held.twice) return true; if (held.was) l->offer = false; return false;
}
void wake_step(show_light *l, float dt) {
    if (held.on) light_stay(l); if (says > 0) says = LV_MAX(0.0f, says - dt); for (int i = 0; i < 4; i++) { all.v += (((l->offer ? 1 : 0) - all.k) * STY_WAKE_PACE * STY_WAKE_PACE - 2 * STY_WAKE_PACE * all.v) * dt / 4; all.k += all.v * dt / 4; } if (all.k < .002f && !l->offer) all.k = all.v = 0;
}
