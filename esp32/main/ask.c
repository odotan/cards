/* ask.c: see ask.h. */
#include <math.h>
#include "ask.h"
#include "boardver.h"
#include "styles_defaults.h"
#define PI 3.14159265f
static struct { float k, v; } all;                          /* how far down the sheet is, 1 where it stops by itself */
static float always;                                        /* how far the carousel has turned from its last number to Never */
static struct { bool on, slide, moved, off, was, twice, high, pulls; float x, y, v0, v, from, at, top; uint32_t t0; } held;   /* off: a tap or a push that sends it away; was: it was there when the finger came, on its way back up too; twice: the finger was there a moment ago, and brought it; high, pulls: it came down in the upper half, and has the sheet's edge; from, at: that edge and the finger when it took it; top: the furthest down it was */
static bool again;                                           /* and that finger was a swipe already */
static uint32_t came;                                       /* when a finger brought it up over his show, 0: not lately */
static float side;                                          /* how far to the side it hangs */
static float at, size;                                      /* where the arc's knob is drawn, and how big */
static bool hung, base, over;                               /* a finger has the sheet; it lies there, as Settings; it is over his show */
static float cl(float v) { return LV_CLAMP(0.0f, v, 1.0f); }
#define GO(s, to) for (int i = 0; i < 4; i++) { s.v += (((to) - s.k) * STY_ASK_PACE * STY_ASK_PACE - 2 * STY_ASK_PACE * s.v) * dt / 4; s.k += s.v * dt / 4; }
#define ARC_R (STY_ASK_ARC_R * 180)
#define ARC_Y STY_ASK_ARC_Y                                  /* the middle of the brightness' circle */
static float arc_a(float v) { return (STY_ASK_ARC_FROM + (STY_ASK_ARC_TO - STY_ASK_ARC_FROM) * v) * PI / 180; }   /* the brightness is a flat arch */
static float arc_v(float x, float y) { float a = atan2f(y, x) * 180 / PI; if (a < 90) a += 360; return cl((a - STY_ASK_ARC_FROM) / (STY_ASK_ARC_TO - STY_ASK_ARC_FROM)); }
static const show_light *whose;                              /* who has them */
void ask_close(const show_light *l) { if (whose != l) return; whose = NULL; all.k = all.v = 0; held.on = held.slide = hung = base = over = false; side = 0; }
bool ask_mine(const show_light *l) { return whose == l; }
bool ask_free(void) { return !whose; }
void ask_open(const show_light *l, ask_place where) { whose = l; base = where == ASK_FOOT; over = where == ASK_SHOW; came = 0; again = false; all.v = 0; all.k = base; held.on = held.slide = hung = false; at = -1; size = STY_ASK_KNOB; side = 0; }
bool ask_held(void) { return held.on; }
bool ask_slid(void) { return held.on && held.slide; }
float ask_bright(void) { const int v = (int)lrintf(held.v * 100); return bright_caught(v) ? bright_near(v) / 100.0f : held.v; }   /* the knob stays at the middle too, until the finger is past it */
bool ask_shows(void) { return all.k > .004f; }
void ask_hang(float edge) { hung = edge >= 0; all.v = 0; if (hung) all.k = edge / ASK_EDGE; }
void ask_sway(float x) { side = x; }
float ask_side(void) { return side; }
float ask_edge(void) { return all.k * ASK_EDGE; }
float ask_off(void) { return base ? 180 - STY_ASK_LOW : (all.k - 1) * ASK_EDGE; }
int ask_dy(void) { return base ? 0 : LV_CLAMP(-360, (int)lrintf(ask_edge()) - 360, 0); }
void ask_room(float *y, float *k) { const float m = cl(all.k); *y = STY_ASK_Y * m; *k = 1 - (1 - STY_ASK_SMALL) * m; }
static bool there(void) { return all.k > .004f; }
void ask_always(float much) { always = cl(much); }
float ask_wheel(void) { return there(); }
ask_event ask_down(show_light *l, float x, float y, float bright) {
    if (!ask_mine(l)) return ASK_NONE;
    const float Y = y - ask_off(); const bool was = l->offer || (over && all.k > .1f), slide = was && hypotf(x - ARC_R * cosf(arc_a(arc_v(x, Y - ARC_Y))), Y - ARC_Y - ARC_R * sinf(arc_a(arc_v(x, Y - ARC_Y)))) < STY_ASK_ARC_REACH * 180;
    if (light_touch(l) == SHOW_TOUCH_HOME) { held.on = false; return ASK_END; }
    held.on = true; held.slide = slide; held.moved = held.pulls = false; held.was = was; held.t0 = lv_tick_get(); held.twice = over && came && held.t0 - came < STY_ASK_TWICE_MS; came = over && !was ? LV_MAX(held.t0, 1u) : 0; if (!was) again = false;
    held.off = was && !base && y + 180 > LV_MIN(ask_edge(), ASK_EDGE); held.high = over && y < STY_SHEET_FROM * 180; held.x = x; held.y = y; held.v0 = held.v = bright; return ASK_NONE;
}
void ask_beside(void) { held.slide = held.off = false; }
static ask_event over_moves(float x, float y, float far) {  /* over his show the first finger that goes up or down only brings all this, from above right under it, and it stays; the next one wakes him, and so does a long pull */
    const float dy = y - held.y; if (far > STY_ASK_STILL) held.off = false;
    if (held.pulls) {
        const float d = y - held.at, e = LV_MAX(0.0f, d > 0 ? held.from + d + (LV_MAX(held.from + d, y + 180) - held.from - d) * cl(d / (STY_SHEET_CATCH * 180)) : held.from + d); held.top = LV_MAX(held.top, y); ask_hang(LV_MIN(e, ASK_EDGE + .12f * LV_MAX(0.0f, e - ASK_EDGE)));
        if (y > STY_ASK_FAR) { ask_hang(-1); held.on = false; return ASK_END; } return ASK_NONE;
    }
    if (far <= STY_ASK_STILL || fabsf(dy) <= (held.was ? STY_ASK_SLANT : STY_SHEET_SLANT) * far) return ASK_NONE;
    if (held.was) { if (fabsf(dy) < STY_ASK_SWIPE) return ASK_NONE; held.on = false; return ASK_END; } again = true;
    if (held.high && dy > 0) { held.pulls = true; held.from = ask_edge(); held.at = held.top = y; } return ASK_NONE;
}
ask_event ask_move(show_light *l, float x, float y) {
    if (!held.on || !ask_mine(l)) return ASK_NONE; light_stay(l); const float far = hypotf(x - held.x, y - held.y);
    if (over && held.slide && !held.moved && far > STY_SLIDER_STILL * 180 && fabsf(y - held.y) > STY_SHEET_SLANT * far) held.slide = false;   /* up or down from the arc is a swipe like any other */
    if (held.slide && !(held.twice && far <= STY_SLIDER_STILL * 180)) { if (far > STY_SLIDER_STILL * 180) held.moved = true; if (!held.moved) return ASK_NONE; const float u = LV_CLAMP(ARC_R * cosf(arc_a(0)), ARC_R * cosf(arc_a(held.v0)) + x - held.x, ARC_R * cosf(arc_a(1))), v = arc_v(u, -sqrtf(ARC_R * ARC_R - u * u));   /* the knob stays under the finger */ if (fabsf(v - held.v) < .004f) return ASK_NONE; held.v = v; return ASK_BRIGHT; }
    if (over) return over_moves(x, y, far);
    if (far > STY_ASK_STILL) held.off = !base && held.y - y > .7f * far && there(); return ASK_NONE;   /* pushed up again, like a finger under it: it goes */
}
ask_event ask_up(show_light *l, float x, float y, bool lost) {
    if (!held.on || !ask_mine(l)) return ASK_NONE; if (over && ask_move(l, x, y) == ASK_END) return ASK_END;   /* a quick swipe is only a first and a last point */
    held.on = false; const uint32_t ms = LV_MAX(lv_tick_elaps(held.t0), 20u); const bool tap = ms < 500 && hypotf(x - held.x, y - held.y) <= STY_ASK_STILL;
    if (held.pulls) { ask_hang(-1); held.off = held.top - y > STY_ASK_SWIPE; }   /* pushed back up */
    else if (held.twice && tap && !lost && !held.moved) return ASK_END;
    else if (held.slide) { if (!lost && !held.moved && ms < 500) held.v = arc_v(held.x, held.y - ask_off() - ARC_Y); return ASK_BRIGHT; }
    if (held.off && !lost) { l->offer = false; l->left = 0; } return ASK_NONE;
}
bool ask_twice(void) { return over && came && lv_tick_elaps(came) < STY_ASK_TWICE_MS; }
bool ask_again(void) { return again; }
bool ask_step(show_light *l, float dt, float bright) {
    if (!ask_mine(l)) return false;
    const float was[] = { all.k, at, size, held.on && held.slide }; static float turned; const bool turns = turned != always; turned = always;
    if (held.on) light_stay(l); if (!hung && !base) { GO(all, l->offer ? 1 : 0) if (all.k < .002f && !l->offer) all.k = all.v = 0; }
    const bool part = held.on && held.slide; const float f = LV_MIN(1.0f, dt * STY_SLIDER_PACE); if (at < 0 || part) at = bright; else at += (bright - at) * f; size += ((part ? STY_ASK_KNOB_HELD : STY_ASK_KNOB) - size) * f;
    const float now[] = { all.k, at, size, part }; for (int i = 0; i < 4; i++) if (fabsf(now[i] - was[i]) > 1e-4f) return true; return turns;
}
static float row_at(void) { return STY_ASK_ROW_Y + ask_off(); }
static float row_ink(void) { return there() && !(held.on && held.slide) ? 1 : 0; }
ask_word ask_dims(void) { return (ask_word){ side + STY_ASK_SAY_X, row_at(), row_ink(), true }; }
ask_word ask_unit(void) { return (ask_word){ side + STY_ASK_UNIT_X, row_at(), row_ink() * (1 - always) * STY_CAR_UNIT_INK }; }
ask_word ask_wake(void) { return (ask_word){ 0, STY_ASK_WAKE_Y, over ? cl(2 * all.k - 1) : 0, true }; }
ask_word ask_part(void) { return (ask_word){ side, row_at(), there() && held.on && held.slide, true }; }
static void sun(him_pic *p, float x, float y, float z, int c) {    /* on the knob, z times its size */
    static const float S[4] = STY_ASK_SUN; float o[17][2]; for (int i = 0; i < 17; i++) { o[i][0] = x + z * S[0] * cosf(PI * i / 8); o[i][1] = y + z * S[0] * sinf(PI * i / 8); } him_line(p, o, 17, z * S[3], c);
    for (int i = 0; i < 8; i++) { const float u = cosf(PI * i / 4), v = sinf(PI * i / 4); him_line(p, (const float[2][2]){ { x + z * S[1] * u, y + z * S[1] * v }, { x + z * S[2] * u, y + z * S[2] * v } }, 2, z * S[3], c); }
}
void ask_draw(him_pic *p, lv_color_t ink, lv_color_t page) {
    const int on = lv_color_to_u16(ink), under = lv_color_to_u16(page);
    him_push(p); him_shift(p, 180 + side, 180);
    if (there()) {
        him_push(p); him_shift(p, 0, ask_off()); float o[41][2]; const float w = STY_SLIDER_LINE * 180, v = cl(at), a = arc_a(v); const int n = 1 + (int)(v * 39);
        for (int i = 0; i < 41; i++) { const float b = arc_a(i / 40.0f); o[i][0] = ARC_R * cosf(b); o[i][1] = ARC_Y + ARC_R * sinf(b); } him_alpha(p, STY_SLIDER_FAINT); him_line(p, o, 41, w, on);
        if (!base) { enum { N = 12 }; float q[N + 1][2]; for (int i = 0; i <= N; i++) { const float t = STY_BAR_HALF * (2.0f * i / N - 1); q[i][0] = 180 * STY_BAR_R * sinf(t); q[i][1] = STY_ASK_LOW - 180 + 180 * STY_BAR_R * cosf(t); } him_line(p, q, N + 1, 180 * STY_BAR_LINE, lv_color_to_u16(lv_color_mix(ink, page, (lv_opa_t)(255 * STY_BAR_INK)))); }   /* the home bar of the page it is the foot of */
        him_alpha(p, 1); const float x = ARC_R * cosf(a), y = ARC_Y + ARC_R * sinf(a);
        for (int i = 0; i <= n; i++) { const float b = arc_a(v * i / n); o[i][0] = ARC_R * cosf(b); o[i][1] = ARC_Y + ARC_R * sinf(b); } him_line(p, o, n + 1, w, on); him_disc(p, x, y, size * 180, on); sun(p, x, y, size / STY_ASK_KNOB, under); him_pop(p);
    }
    him_alpha(p, 1); him_pop(p);
}
