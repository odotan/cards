/* ask.c: see ask.h. */
#include <math.h>
#include "ask.h"
#include "styles_defaults.h"
#define PI 3.14159265f
static struct { float k, v; } lamp, all;                    /* how much of the bulb is there, and of the rest */
static struct { bool lit, to; float t; } is;                /* the bulb, and the seconds since it was pressed */
static struct { bool on, slide, bulb, low, swipes, moved; float x, y, v0, v; uint32_t t0; } held;
static float up, said_t, at, size; static bool part;        /* up: how far the finger has his smile; at, size: where the slider's knob is drawn, and how big; part: its per cent are there */
static const float SLIDE[3] = STY_ASK_SLIDE;
static float cl(float v) { return LV_CLAMP(0.0f, v, 1.0f); }
#define GO(s, to) for (int i = 0; i < 4; i++) { s.v += (((to) - s.k) * STY_ASK_PACE * STY_ASK_PACE - 2 * STY_ASK_PACE * s.v) * dt / 4; s.k += s.v * dt / 4; }
static bool shows(const show_light *l) { return l->offer && !l->quiet; }
void ask_open(void) { lamp.k = lamp.v = all.k = all.v = up = 0; is.lit = is.to = false; is.t = 9; said_t = 99; held.on = part = false; at = -1; size = STY_SLIDER_KNOB; }
bool ask_held(void) { return held.on; }
float ask_bright(void) { return held.v; }
bool ask_shows(void) { return lamp.k > .02f || all.k > .02f; }
void ask_room(float *y, float *k) { const float m = cl(all.k); *y = STY_ASK_Y * m; *k = 1 - (1 - STY_ASK_SMALL) * m; }
ask_event ask_down(show_light *l, float x, float y, float bright) {
    const bool was = shows(l), slide = was && fabsf(x - SLIDE[0] * 180) < STY_SLIDER_REACH * 180 && fabsf(y - SLIDE[1] * 180) < (SLIDE[2] / 2 + STY_SLIDER_REACH / 2) * 180;
    if (light_touch(l) == SHOW_TOUCH_HOME) { held.on = false; return ASK_END; }
    held.on = true; held.slide = slide; held.bulb = was && !slide && light_dims(l) && fabsf(x) <= STY_SWITCH_TAP && fabsf(y - STY_SWITCH_Y) <= STY_SWITCH_TAP; held.low = y >= STY_ASK_FROM; held.swipes = held.moved = false;
    held.x = x; held.y = y; held.v0 = held.v = bright; held.t0 = lv_tick_get(); return ASK_NONE;
}
ask_event ask_move(show_light *l, float x, float y) {
    if (!held.on) return ASK_NONE; light_stay(l); const float far = hypotf(x - held.x, y - held.y);
    if (held.slide) { if (far > STY_SLIDER_STILL * 180) held.moved = true; if (!held.moved) return ASK_NONE; const float v = cl(held.v0 + (held.y - y) / (SLIDE[2] * 180)); if (fabsf(v - held.v) < .004f) return ASK_NONE; held.v = v; return ASK_BRIGHT; }
    if (far > STY_ASK_STILL) held.bulb = false; if (held.low && held.y - y > STY_ASK_STILL) held.swipes = true; up = held.swipes ? LV_MAX(0.0f, held.y - y) : 0; return ASK_NONE;
}
ask_event ask_up(show_light *l, float x, float y, bool lost) {
    if (!held.on) return ASK_NONE; held.on = false; const uint32_t ms = LV_MAX(lv_tick_elaps(held.t0), 20u); const float far = held.y - y;
    if (held.slide) { if (!lost && !held.moved && ms < 500) held.v = cl(.5f - (held.y - SLIDE[1] * 180) / (SLIDE[2] * 180)); return ASK_BRIGHT; }
    if (lost) return ASK_NONE; if (held.swipes && far > fabsf(x - held.x) * .6f && (far >= STY_ASK_SWIPE || (far >= STY_ASK_SWIPE / 3 && far / ms > STY_ASK_FLICK))) return ASK_END;
    if (!held.bulb) return ASK_NONE; light_keep(l, !l->kept); l->offer = true; said_t = 0; return ASK_BULB;
}
void ask_step(show_light *l, float dt, float bright) {
    if (held.on) light_stay(l); if (!held.on || !held.swipes) up -= up * LV_MIN(1.0f, dt * 14);
    if (l->kept != is.to) { is.to = l->kept; is.t = 0; } is.t += dt; if (is.t >= .09f) is.lit = is.to; said_t += dt;
    GO(all, shows(l) ? 1 : 0) GO(lamp, l->offer && light_dims(l) && (l->kept || l->fresh || said_t < STY_ASK_GONE_S) ? 1 : 0)
    part = held.on && held.slide; const float f = LV_MIN(1.0f, dt * STY_SLIDER_PACE); if (at < 0 || part) at = bright; else at += (bright - at) * f; size += ((part ? STY_SLIDER_KNOB_HELD : STY_SLIDER_KNOB) - size) * f;
}
static float lifted(void) { return STY_ASK_LIFT * (1 - expf(-up / STY_ASK_LIFT)); }
ask_word ask_said(void) { return (ask_word){ 0, STY_ASK_SAY_Y, cl(said_t / .15f) * cl((STY_ASK_SAY_S + .5f - said_t) / .5f) * cl(all.k) }; }
ask_word ask_wake(void) { return (ask_word){ 0, STY_ASK_HINT_Y - lifted(), cl(all.k) * (1 - cl(up / STY_ASK_SWIPE)) }; }
ask_word ask_part(void) { return (ask_word){ (SLIDE[0] - STY_SLIDER_WORD_GAP * 1.7f) * 180, (SLIDE[1] + (.5f - at) * SLIDE[2]) * 180, part ? cl(all.k) : 0 }; }
/* the bulb's lines, more wider in colour c; lit: with five short rays round it, and nothing in it */
static void bulb(him_pic *p, float more, int c) {
    const float w = (STY_SWITCH_LINE / STY_SWITCH_ICON + more) / .8f;
    float o[64][2]; int n = him_curve(o, 20, (const float[2]){ -3.6f, 5.2f }, (const float[2]){ -3.6f, 2.6f }, (const float[2]){ -7, 1.4f }, (const float[2]){ -7, -3 }); for (int i = 1; i <= 13; i++, n++) { const float a = PI + PI * i / 13; o[n][0] = 7 * cosf(a); o[n][1] = -3 + 7 * sinf(a); } n += him_curve(o + n, 20, (const float[2]){ 7, -3 }, (const float[2]){ 7, 1.4f }, (const float[2]){ 3.6f, 2.6f }, (const float[2]){ 3.6f, 5.2f }); o[n][0] = o[0][0]; o[n++][1] = o[0][1];
    him_line(p, o, n, w, c); him_line(p, (const float[2][2]){ { -3, 9 }, { 3, 9 } }, 2, w, c); if (!is.lit) return;
    for (int i = 0; i < 5; i++) { const float a = PI * (1 + i / 4.0f), x = cosf(a), y = sinf(a); him_line(p, (const float[2][2]){ { 10.3f * x, -3 + 10.3f * y }, { 13 * x, -3 + 13 * y } }, 2, w, c); }
}
static void lamp_draw(him_pic *p) {                         /* twice, first a little wider in the page's colour, so that it stands clear of what goes on behind it; pressed, it draws in, changes and comes back */
    const float q = 1 - cl((is.t - .09f) / .17f), z = (.6f + .4f * lamp.k) * STY_SWITCH_ICON * (is.t < .09f ? 1 - .2f * is.t / .09f : 1 - .2f * q * q); if (z <= .01f) return;
    him_push(p); him_shift(p, 0, STY_SWITCH_Y); him_scale(p, z, z); him_shift(p, 0, 1.9f); him_scale(p, .8f, .8f); bulb(p, 2 * STY_SWITCH_CLEAR / STY_SWITCH_ICON, HIM_PAGE); bulb(p, 0, HIM_INK); him_pop(p);
}
void ask_draw(him_pic *p, float much) {
    him_push(p); him_shift(p, 180, 180); if (lamp.k > .02f) { him_alpha(p, cl(lamp.k) * much); lamp_draw(p); }
    const float m = cl(all.k) * much; if (m > .02f) {
        const float x = SLIDE[0] * 180, low = (SLIDE[1] + SLIDE[2] / 2) * 180, top = (SLIDE[1] - SLIDE[2] / 2) * 180, y = low + (top - low) * cl(at), w = STY_SLIDER_LINE * 180;
        him_alpha(p, m * STY_SLIDER_FAINT); him_line(p, (const float[2][2]){ { x, y }, { x, top } }, 2, w, HIM_INK); him_alpha(p, m); him_line(p, (const float[2][2]){ { x, low }, { x, y } }, 2, w, HIM_INK); him_disc(p, x, y, size * 180, HIM_INK);
        float o[13][2]; const float r = STY_SMILE_R * 180, half = STY_SMILE_HALF * PI / 180, up_y = lifted(); for (int i = 0; i < 13; i++) { const float a = half * (i / 6.0f - 1); o[i][0] = r * sinf(a); o[i][1] = r * cosf(a) - up_y; } him_line(p, o, 13, STY_SMILE_LINE * 180, HIM_INK);
    }
    him_alpha(p, 1); him_pop(p);
}
