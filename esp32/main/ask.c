/* ask.c: see ask.h. */
#include <math.h>
#include "ask.h"
#include "styles_defaults.h"
#define PI 3.14159265f
static struct { float k, v; } lamp, all, wheel;             /* how much of the bulb is there, of the rest, and of the carousel under it */
static struct { bool lit, to; float t; } is;                /* the bulb, and the seconds since it was pressed */
static struct { bool on, slide, bulb, low, swipes, moved; float x, y, v0, v; uint32_t t0; } held;
static float up, at, size;                                  /* up: how far the finger has moved up; at, size: where the arc's knob is drawn, and how big */
static float cl(float v) { return LV_CLAMP(0.0f, v, 1.0f); }
#define GO(s, to) for (int i = 0; i < 4; i++) { s.v += (((to) - s.k) * STY_ASK_PACE * STY_ASK_PACE - 2 * STY_ASK_PACE * s.v) * dt / 4; s.k += s.v * dt / 4; }
#define ARC_R (STY_ASK_ARC_R * 180)
static float arc_a(float v) { return (STY_ASK_ARC_FROM + (STY_ASK_ARC_TO - STY_ASK_ARC_FROM) * v) * PI / 180; }   /* the brightness lies along the top edge */
static float arc_v(float x, float y) { float a = atan2f(y, x) * 180 / PI; if (a < 90) a += 360; return cl((a - STY_ASK_ARC_FROM) / (STY_ASK_ARC_TO - STY_ASK_ARC_FROM)); }
static bool shows(const show_light *l) { return l->offer && !l->quiet; }
void ask_open(void) { lamp.k = lamp.v = all.k = all.v = wheel.k = wheel.v = up = 0; is.lit = is.to = false; is.t = 9; held.on = false; at = -1; size = STY_SLIDER_KNOB; }
bool ask_held(void) { return held.on; }
bool ask_slid(void) { return held.slide; }
float ask_bright(void) { return held.v; }
bool ask_shows(void) { return lamp.k > .02f || all.k > .02f; }
void ask_room(float *y, float *k) { const float m = cl(all.k); *y = STY_ASK_Y * m; *k = 1 - (1 - STY_ASK_SMALL) * m; }
static float there(void) { const float k = cl((cl(all.k) - .45f) / .55f); return k * k * (3 - 2 * k); }   /* what is on the arc comes when that is nearly down */
static float above(void) { return (1 - cl(all.k)) * (STY_ASK_LOW + 180); }   /* and comes down with it */
float ask_wheel(void) { return cl(wheel.k) * there(); }
ask_event ask_down(show_light *l, float x, float y, float bright) {
    const bool was = shows(l), slide = was && hypotf(x - ARC_R * cosf(arc_a(arc_v(x, y))), y - ARC_R * sinf(arc_a(arc_v(x, y)))) < STY_ASK_ARC_REACH * 180;
    if (light_touch(l) == SHOW_TOUCH_HOME) { held.on = false; return ASK_END; }
    held.on = true; held.slide = slide; held.bulb = was && !slide && fabsf(x) <= STY_SWITCH_TAP && fabsf(y - STY_ASK_BULB_Y) <= STY_SWITCH_TAP; held.low = y >= STY_ASK_FROM; held.swipes = held.moved = false;
    held.x = x; held.y = y; held.v0 = held.v = bright; held.t0 = lv_tick_get(); return ASK_NONE;
}
ask_event ask_move(show_light *l, float x, float y) {
    if (!held.on) return ASK_NONE; light_stay(l); const float far = hypotf(x - held.x, y - held.y);
    if (held.slide) { if (far > STY_SLIDER_STILL * 180) held.moved = true; if (!held.moved) return ASK_NONE; const float u = LV_CLAMP(ARC_R * cosf(arc_a(0)), ARC_R * cosf(arc_a(held.v0)) + x - held.x, ARC_R * cosf(arc_a(1))), v = arc_v(u, -sqrtf(ARC_R * ARC_R - u * u));   /* the knob stays under the finger */ if (fabsf(v - held.v) < .004f) return ASK_NONE; held.v = v; return ASK_BRIGHT; }
    if (far > STY_ASK_STILL) held.bulb = false; if (held.low && held.y - y > STY_ASK_STILL) held.swipes = true; up = held.swipes ? LV_MAX(0.0f, held.y - y) : 0; return ASK_NONE;
}
ask_event ask_up(show_light *l, float x, float y, bool lost) {
    if (!held.on) return ASK_NONE; held.on = false; const uint32_t ms = LV_MAX(lv_tick_elaps(held.t0), 20u); const float far = held.y - y;
    if (held.slide) { if (!lost && !held.moved && ms < 500) held.v = arc_v(held.x, held.y); return ASK_BRIGHT; }
    if (lost) return ASK_NONE; if (held.swipes && far > fabsf(x - held.x) * .6f && (far >= STY_ASK_SWIPE || (far >= STY_ASK_SWIPE / 3 && far / ms > STY_ASK_FLICK))) return ASK_END;
    if (!held.bulb) return ASK_NONE; light_keep(l, !l->kept); l->offer = true; return ASK_BULB;
}
bool ask_step(show_light *l, float dt, float bright) {
    const float was[] = { lamp.k, all.k, wheel.k, at, size, up, is.t < .3f, is.lit, held.on && held.slide };
    if (held.on) light_stay(l); if (!held.on || !held.swipes) up -= up * LV_MIN(1.0f, dt * 14);
    if (l->kept != is.to) { is.to = l->kept; is.t = 0; } is.t += dt; if (is.t >= .09f) is.lit = is.to;
    GO(all, shows(l) ? 1 : 0) GO(lamp, l->offer && (light_dims(l) || !l->quiet) ? 1 : 0) GO(wheel, shows(l) && !l->kept ? 1 : 0)
    const bool part = held.on && held.slide; const float f = LV_MIN(1.0f, dt * STY_SLIDER_PACE); if (at < 0 || part) at = bright; else at += (bright - at) * f; size += ((part ? STY_SLIDER_KNOB_HELD : STY_SLIDER_KNOB) - size) * f;
    const float now[] = { lamp.k, all.k, wheel.k, at, size, up, is.t < .3f, is.lit, part }; for (int i = 0; i < 9; i++) if (fabsf(now[i] - was[i]) > 1e-4f) return true; return is.t < .3f;
}
static float lifted(void) { return STY_ASK_LIFT * (1 - expf(-up / STY_ASK_LIFT)); }
ask_word ask_said(void) { return (ask_word){ 0, STY_ASK_SAY_Y - above(), held.on && held.slide ? 0 : there() }; }
ask_word ask_wake(void) { return (ask_word){ 0, STY_ASK_HINT_Y - lifted(), cl(all.k) * (1 - cl(up / STY_ASK_SWIPE)) }; }
ask_word ask_part(void) { return (ask_word){ 0, STY_ASK_SAY_Y - above(), held.on && held.slide ? there() : 0 }; }
/* the bulb's lines, more wider in colour c; lit: with five short rays round it, and nothing in it */
static void bulb(him_pic *p, float more, int c) {
    const float w = (STY_SWITCH_LINE / STY_SWITCH_ICON + more) / .8f;
    float o[64][2]; int n = him_curve(o, 20, (const float[2]){ -3.6f, 5.2f }, (const float[2]){ -3.6f, 2.6f }, (const float[2]){ -7, 1.4f }, (const float[2]){ -7, -3 }); for (int i = 1; i <= 13; i++, n++) { const float a = PI + PI * i / 13; o[n][0] = 7 * cosf(a); o[n][1] = -3 + 7 * sinf(a); } n += him_curve(o + n, 20, (const float[2]){ 7, -3 }, (const float[2]){ 7, 1.4f }, (const float[2]){ 3.6f, 2.6f }, (const float[2]){ 3.6f, 5.2f }); o[n][0] = o[0][0]; o[n++][1] = o[0][1];
    him_line(p, o, n, w, c); him_line(p, (const float[2][2]){ { -3, 9 }, { 3, 9 } }, 2, w, c); if (!is.lit) return;
    for (int i = 0; i < 5; i++) { const float a = PI * (1 + i / 4.0f), x = cosf(a), y = sinf(a); him_line(p, (const float[2][2]){ { 10.3f * x, -3 + 10.3f * y }, { 13 * x, -3 + 13 * y } }, 2, w, c); }
}
static void lamp_draw(him_pic *p, int line, int clear) {                         /* twice, first a little wider in the colour under it, so that it stands clear of what goes on behind it; pressed, it draws in, changes and comes back */
    const float q = 1 - cl((is.t - .09f) / .17f), z = (.6f + .4f * lamp.k) * STY_SWITCH_ICON * (is.t < .09f ? 1 - .2f * is.t / .09f : 1 - .2f * q * q); if (z <= .01f) return;
    him_push(p); him_shift(p, 0, STY_SWITCH_Y + (STY_ASK_BULB_Y - STY_SWITCH_Y) * cl(all.k)); him_scale(p, z, z); him_shift(p, 0, 1.9f); him_scale(p, .8f, .8f); bulb(p, 2 * STY_SWITCH_CLEAR / STY_SWITCH_ICON, clear); bulb(p, 0, line); him_pop(p);
}
static void sun(him_pic *p, int c0) {                              /* beside the low end of the arc */
    static const float S[5] = STY_ASK_SUN; const float x = ARC_R * cosf(S[0] * PI / 180), y = ARC_R * sinf(S[0] * PI / 180); float o[25][2]; for (int i = 0; i < 25; i++) { o[i][0] = x + S[1] * cosf(PI * i / 12); o[i][1] = y + S[1] * sinf(PI * i / 12); } him_line(p, o, 25, S[4], c0);
    for (int i = 0; i < 8; i++) { const float c = cosf(PI * i / 4), s = sinf(PI * i / 4); him_line(p, (const float[2][2]){ { x + S[2] * c, y + S[2] * s }, { x + S[3] * c, y + S[3] * s } }, 2, S[4], c0); }
}
void ask_draw(him_pic *p, lv_color_t ink, lv_color_t page, float much) {
    const float k = cl(all.k), m = there() * much; const int arc = lv_color_to_u16(ink), on = lv_color_to_u16(page), lone = lv_color_to_u16(lv_color_mix(page, ink, (lv_opa_t)(255 * LV_MIN(1.0f, k * 1.6f))));   /* the bulb by itself stands on the page; the arc comes up under it, and it takes that one's colours */
    him_push(p); him_shift(p, 180, 180); if (k > .004f) { const float r = STY_ARC_R * 180; him_alpha(p, much); him_disc(p, 0, STY_ASK_LOW - (STY_ASK_LOW + 182) * (1 - k) - r, r, arc); }
    if (lamp.k > .02f) { him_alpha(p, cl(lamp.k) * much); lamp_draw(p, lone, k > .3f ? arc : on); }
    if (m > .02f) {
        him_push(p); him_shift(p, 0, -above()); float o[41][2]; const float w = STY_SLIDER_LINE * 180, v = cl(at), a = arc_a(v); const int n = 1 + (int)(v * 39);
        for (int i = 0; i < 41; i++) { const float b = arc_a(i / 40.0f); o[i][0] = ARC_R * cosf(b); o[i][1] = ARC_R * sinf(b); } him_alpha(p, m * STY_SLIDER_FAINT); him_line(p, o, 41, w, on); him_alpha(p, m); sun(p, on);
        for (int i = 0; i <= n; i++) { const float b = arc_a(v * i / n); o[i][0] = ARC_R * cosf(b); o[i][1] = ARC_R * sinf(b); } him_alpha(p, m); him_line(p, o, n + 1, w, on); him_disc(p, ARC_R * cosf(a), ARC_R * sinf(a), size * 180, on); him_pop(p);
    }
    him_alpha(p, 1); him_pop(p);
}
