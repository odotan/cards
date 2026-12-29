/* ask.c: see ask.h. */
#include <math.h>
#include "ask.h"
#include "boardver.h"
#include "styles_defaults.h"
#define PI 3.14159265f
static struct { float k, v; } lamp, all, wheel;             /* how much of the bulb is there while it is alone; how far down the sheet is, 1 where it stops by itself; how much of the carousel shows */
static struct { bool lit, to; float t; } is;                /* the bulb, and the seconds since it was pressed */
static struct { bool on, slide, bulb, moved, off; float x, y, v0, v; uint32_t t0; } held;
static float side;                                          /* how far to the side it hangs */
static float at, size;                                      /* where the arc's knob is drawn, and how big */
static bool hung, base, alone;                              /* a finger has the sheet; it lies there, as Settings; the bulb was there before it, by itself in the middle */
static float cl(float v) { return LV_CLAMP(0.0f, v, 1.0f); }
#define GO(s, to) for (int i = 0; i < 4; i++) { s.v += (((to) - s.k) * STY_ASK_PACE * STY_ASK_PACE - 2 * STY_ASK_PACE * s.v) * dt / 4; s.k += s.v * dt / 4; }
#define ARC_R (STY_ASK_ARC_R * 180)
#define ARC_Y STY_ASK_ARC_Y                                  /* the middle of the brightness' circle */
static float arc_a(float v) { return (STY_ASK_ARC_FROM + (STY_ASK_ARC_TO - STY_ASK_ARC_FROM) * v) * PI / 180; }   /* the brightness is a flat arch */
static float arc_v(float x, float y) { float a = atan2f(y, x) * 180 / PI; if (a < 90) a += 360; return cl((a - STY_ASK_ARC_FROM) / (STY_ASK_ARC_TO - STY_ASK_ARC_FROM)); }
static bool shows(const show_light *l) { return l->offer && !l->quiet; }
static const show_light *whose;                              /* who has them */
void ask_close(const show_light *l) { if (whose != l) return; whose = NULL; lamp.k = lamp.v = all.k = all.v = wheel.k = wheel.v = 0; held.on = held.slide = hung = base = alone = false; side = 0; }
bool ask_mine(const show_light *l) { return whose == l; }
bool ask_free(void) { return !whose; }
void ask_open(const show_light *l, bool lies) { whose = l; base = lies; lamp.k = lamp.v = all.v = wheel.v = 0; all.k = lies; wheel.k = !l->kept; is.lit = is.to = l->kept; is.t = 9; held.on = held.slide = hung = alone = false; at = -1; size = STY_ASK_KNOB; side = 0; }
bool ask_held(void) { return held.on; }
bool ask_slid(void) { return held.on && held.slide; }
float ask_bright(void) { const int v = (int)lrintf(held.v * 100); return bright_caught(v) ? bright_near(v) / 100.0f : held.v; }   /* the knob stays at the middle too, until the finger is past it */
bool ask_shows(void) { return lamp.k > .02f || all.k > .004f; }
void ask_hang(float edge) { hung = edge >= 0; all.v = 0; if (hung) all.k = edge / ASK_EDGE; }
void ask_sway(float x) { side = x; }
float ask_side(void) { return side; }
float ask_edge(void) { return all.k * ASK_EDGE; }
float ask_off(void) { return base ? 180 - STY_ASK_LOW : (all.k - 1) * ASK_EDGE; }
int ask_dy(void) { return base ? 0 : LV_CLAMP(-360, (int)lrintf(ask_edge()) - 360, 0); }
void ask_room(float *y, float *k) { const float m = cl(all.k); *y = STY_ASK_Y * m; *k = 1 - (1 - STY_ASK_SMALL) * m; }
static bool there(void) { return all.k > .004f; }
float ask_wheel(void) { return there() ? cl(wheel.k) : 0; }
ask_event ask_down(show_light *l, float x, float y, float bright) {
    if (!ask_mine(l)) return ASK_NONE;
    const float Y = y - ask_off(); const bool was = shows(l), lamp_ = was && hypotf(x - STY_ASK_BULB_X, Y - STY_ASK_BULB_Y) <= STY_SWITCH_TAP / 2, slide = was && !lamp_ && hypotf(x - ARC_R * cosf(arc_a(arc_v(x, Y - ARC_Y))), Y - ARC_Y - ARC_R * sinf(arc_a(arc_v(x, Y - ARC_Y)))) < STY_ASK_ARC_REACH * 180;
    if (light_touch(l) == SHOW_TOUCH_HOME) { held.on = false; return ASK_END; }
    held.on = true; held.slide = slide; held.bulb = was && !slide && fabsf(x - STY_ASK_BULB_X) <= STY_SWITCH_TAP && fabsf(Y - STY_ASK_BULB_Y) <= STY_SWITCH_TAP; held.moved = false; held.off = was && !base && y + 180 > ask_edge();
    held.x = x; held.y = y; held.v0 = held.v = bright; held.t0 = lv_tick_get(); return ASK_NONE;
}
ask_event ask_move(show_light *l, float x, float y) {
    if (!held.on || !ask_mine(l)) return ASK_NONE; light_stay(l); const float far = hypotf(x - held.x, y - held.y);
    if (held.slide) { if (far > STY_SLIDER_STILL * 180) held.moved = true; if (!held.moved) return ASK_NONE; const float u = LV_CLAMP(ARC_R * cosf(arc_a(0)), ARC_R * cosf(arc_a(held.v0)) + x - held.x, ARC_R * cosf(arc_a(1))), v = arc_v(u, -sqrtf(ARC_R * ARC_R - u * u));   /* the knob stays under the finger */ if (fabsf(v - held.v) < .004f) return ASK_NONE; held.v = v; return ASK_BRIGHT; }
    if (far > STY_ASK_STILL) { held.bulb = false; held.off = !base && held.y - y > .7f * far && there(); } return ASK_NONE;   /* pushed up again, like a finger under it: it goes */
}
ask_event ask_up(show_light *l, float x, float y, bool lost) {
    if (!held.on || !ask_mine(l)) return ASK_NONE; held.on = false; const uint32_t ms = LV_MAX(lv_tick_elaps(held.t0), 20u);
    if (held.slide) { if (!lost && !held.moved && ms < 500) held.v = arc_v(held.x, held.y - ask_off() - ARC_Y); return ASK_BRIGHT; }
    if (held.off && !lost) { l->offer = false; l->left = 0; return ASK_NONE; } if (lost || !held.bulb) return ASK_NONE; light_keep(l, !l->kept); l->offer = true; return ASK_BULB;
}
bool ask_step(show_light *l, float dt, float bright) {
    if (!ask_mine(l)) return false;
    const float was[] = { lamp.k, all.k, wheel.k, at, size, is.t < .3f, is.lit, held.on && held.slide };
    if (held.on) light_stay(l);
    if (l->kept != is.to) { is.to = l->kept; is.t = 0; } is.t += dt; if (is.t >= .09f) is.lit = is.to;
    if (!there() && !shows(l)) alone = lamp.k > .02f || l->offer; if (!hung && !base) { GO(all, shows(l) ? 1 : 0) if (all.k < .002f && !shows(l)) all.k = all.v = 0; }
    GO(lamp, l->offer && (light_dims(l) || !l->quiet) ? 1 : 0) GO(wheel, l->kept ? 0 : 1)
    const bool part = held.on && held.slide; const float f = LV_MIN(1.0f, dt * STY_SLIDER_PACE); if (at < 0 || part) at = bright; else at += (bright - at) * f; size += ((part ? STY_ASK_KNOB_HELD : STY_ASK_KNOB) - size) * f;
    const float now[] = { lamp.k, all.k, wheel.k, at, size, is.t < .3f, is.lit, part }; for (int i = 0; i < 8; i++) if (fabsf(now[i] - was[i]) > 1e-4f) return true; return is.t < .3f;
}
ask_word ask_said(bool kept) { return (ask_word){ side + (kept ? 0 : STY_ASK_SAY_X), STY_ASK_ROW_Y + ask_off(), there() && !(held.on && held.slide), true }; }
ask_word ask_part(void) { return (ask_word){ side, STY_ASK_ROW_Y + ask_off(), there() && held.on && held.slide, true }; }
ask_word ask_unit(void) { return (ask_word){ side + STY_ASK_UNIT_X, STY_ASK_ROW_Y + ask_off(), held.on && held.slide ? 0 : ask_wheel() }; }
/* the bulb's lines, more wider in colour c; lit: filled, with five short rays round it */
static void bulb(him_pic *p, float more, int c) {
    const float w = (STY_SWITCH_LINE / STY_SWITCH_ICON + more) / .8f;
    float o[64][2]; int n = him_curve(o, 20, (const float[2]){ -3.6f, 5.2f }, (const float[2]){ -3.6f, 2.6f }, (const float[2]){ -7, 1.4f }, (const float[2]){ -7, -3 }); for (int i = 1; i <= 13; i++, n++) { const float a = PI + PI * i / 13; o[n][0] = 7 * cosf(a); o[n][1] = -3 + 7 * sinf(a); } n += him_curve(o + n, 20, (const float[2]){ 7, -3 }, (const float[2]){ 7, 1.4f }, (const float[2]){ 3.6f, 2.6f }, (const float[2]){ 3.6f, 5.2f }); o[n][0] = o[0][0]; o[n++][1] = o[0][1];
    if (is.lit && more <= 0) him_fill(p, o, n, c); him_line(p, o, n, w, c); him_line(p, (const float[2][2]){ { -3, 9 }, { 3, 9 } }, 2, w, c); if (!is.lit) return;
    for (int i = 0; i < 5; i++) { const float a = PI * (1 + i / 4.0f), x = cosf(a), y = sinf(a); him_line(p, (const float[2][2]){ { 10.3f * x, -3 + 10.3f * y }, { 13 * x, -3 + 13 * y } }, 2, w, c); }
}
static void lamp_draw(him_pic *p, int line, int clear, float much) {   /* twice, first a little wider in the colour under it, so that it stands clear of what goes on behind it; pressed, it draws in, changes and comes back. much: from its place alone to the one on the sheet */
    const float q = 1 - cl((is.t - .09f) / .17f), z = (.6f + .4f * (alone ? LV_MAX(cl(lamp.k), much) : 1)) * STY_SWITCH_ICON * (is.t < .09f ? 1 - .2f * is.t / .09f : 1 - .2f * q * q); if (z <= .01f) return;
    him_push(p); him_shift(p, STY_ASK_BULB_X * much, STY_SWITCH_Y + (STY_ASK_BULB_Y + ask_off() - STY_SWITCH_Y) * much); him_scale(p, z, z); him_shift(p, 0, 1.9f); him_scale(p, .8f, .8f); bulb(p, 2 * STY_SWITCH_CLEAR / STY_SWITCH_ICON, clear); bulb(p, 0, line); him_pop(p);
}
static void sun(him_pic *p, float x, float y, float z, int c) {    /* on the knob, z times its size */
    static const float S[4] = STY_ASK_SUN; float o[17][2]; for (int i = 0; i < 17; i++) { o[i][0] = x + z * S[0] * cosf(PI * i / 8); o[i][1] = y + z * S[0] * sinf(PI * i / 8); } him_line(p, o, 17, z * S[3], c);
    for (int i = 0; i < 8; i++) { const float u = cosf(PI * i / 4), v = sinf(PI * i / 4); him_line(p, (const float[2][2]){ { x + z * S[1] * u, y + z * S[1] * v }, { x + z * S[2] * u, y + z * S[2] * v } }, 2, z * S[3], c); }
}
void ask_draw(him_pic *p, lv_color_t ink, lv_color_t page) {
    const float k = cl(all.k), m = alone ? k : 1; const int on = lv_color_to_u16(ink), under = lv_color_to_u16(page), lone = lv_color_to_u16(lv_color_mix(ink, page, (lv_opa_t)(255 * LV_MIN(1.0f, k * 1.6f))));   /* the bulb by itself stands on the page; the sheet comes down under it, and it takes that one's colours */
    him_push(p); him_shift(p, 180 + side, 180);
    if (alone ? lamp.k > .02f : there()) { him_alpha(p, alone ? cl(lamp.k) : 1); lamp_draw(p, alone ? lone : on, !alone || k > .3f ? under : on, m); }
    if (there()) {
        him_push(p); him_shift(p, 0, ask_off()); float o[41][2]; const float w = STY_SLIDER_LINE * 180, v = cl(at), a = arc_a(v); const int n = 1 + (int)(v * 39);
        for (int i = 0; i < 41; i++) { const float b = arc_a(i / 40.0f); o[i][0] = ARC_R * cosf(b); o[i][1] = ARC_Y + ARC_R * sinf(b); } him_alpha(p, STY_SLIDER_FAINT); him_line(p, o, 41, w, on);
        if (!base) { enum { N = 12 }; float q[N + 1][2]; for (int i = 0; i <= N; i++) { const float t = STY_BAR_HALF * (2.0f * i / N - 1); q[i][0] = 180 * STY_BAR_R * sinf(t); q[i][1] = STY_ASK_LOW - 180 + 180 * STY_BAR_R * cosf(t); } him_line(p, q, N + 1, 180 * STY_BAR_LINE, lv_color_to_u16(lv_color_mix(ink, page, (lv_opa_t)(255 * STY_BAR_INK)))); }   /* the home bar of the page it is the foot of */
        him_alpha(p, 1); const float x = ARC_R * cosf(a), y = ARC_Y + ARC_R * sinf(a);
        for (int i = 0; i <= n; i++) { const float b = arc_a(v * i / n); o[i][0] = ARC_R * cosf(b); o[i][1] = ARC_Y + ARC_R * sinf(b); } him_line(p, o, n + 1, w, on); him_disc(p, x, y, size * 180, on); sun(p, x, y, size / STY_ASK_KNOB, under); him_pop(p);
    }
    him_alpha(p, 1); him_pop(p);
}
