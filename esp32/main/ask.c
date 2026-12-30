/* ask.c: see ask.h. */
#include <math.h>
#include "ask.h"
#include "boardver.h"
#include "styles_defaults.h"
#define PI 3.14159265f
static struct { float k, v; } all;                          /* how far down the area is, 1 where it stops by itself */
static struct { bool on, slide, moved, off; float x, y, v0, v; uint32_t t0; } held;   /* slide: on the slider, moved: and it is the light that it moves; off: a tap or a push that sends the area away */
static float side;                                          /* how far to the side it hangs */
static float at, size;                                      /* where the knob is drawn, and how big */
static bool hung, base;                                     /* a finger has the area; it lies there, as Settings */
static int net;
static float cl(float v) { return LV_CLAMP(0.0f, v, 1.0f); }
#define GO(s, to) for (int i = 0; i < 4; i++) { s.v += (((to) - s.k) * STY_ASK_PACE * STY_ASK_PACE - 2 * STY_ASK_PACE * s.v) * dt / 4; s.k += s.v * dt / 4; }
static float from(void) { return net ? STY_ASK_NET_FROM : STY_ASK_FROM; }
static float to(void) { return net ? STY_ASK_NET_TO : STY_ASK_TO; }
static float row(void) { return ask_edge() - STY_ASK_UP - 180; }   /* the slider's height */
static float at_x(float v) { return from() + (to() - from()) * v; }
static float x_at(float x) { return cl((x - from()) / (to() - from())); }
static const show_light *whose;                              /* who has them */
void ask_close(const show_light *l) { if (whose != l) return; whose = NULL; all.k = all.v = 0; held.on = held.slide = hung = base = false; side = 0; }
bool ask_mine(const show_light *l) { return whose == l; }
bool ask_free(void) { return !whose; }
void ask_open(const show_light *l, bool lies) { whose = l; base = lies; all.v = 0; all.k = base; held.on = held.slide = hung = false; at = -1; size = STY_ASK_KNOB; side = 0; }
bool ask_held(void) { return held.on; }
bool ask_slid(void) { return held.on && held.slide && held.moved; }
float ask_bright(void) { const int v = (int)lrintf(held.v * 100); return bright_caught(v) ? bright_near(v) / 100.0f : held.v; }   /* the knob stays at the middle too, until the finger is past it */
bool ask_shows(void) { return all.k > .004f; }
void ask_hang(float edge) { hung = edge >= 0; all.v = 0; if (hung) all.k = edge / ASK_EDGE; }
void ask_sway(float x) { side = x; }
float ask_side(void) { return side; }
float ask_edge(void) { return base ? ASK_DOWN : all.k * ASK_EDGE; }
void ask_net(int is) { net = is; }
bool ask_on(float x, float y) { const float X = LV_CLAMP(from(), x, to()); return hypotf(x - X, y - row()) < STY_ASK_REACH; }
ask_event ask_down(show_light *l, float x, float y, float bright) {
    if (!ask_mine(l)) return ASK_NONE; const bool was = l->offer;
    light_touch(l); held.on = true; held.slide = was && ask_on(x, y); held.moved = false; held.t0 = lv_tick_get();
    held.off = was && !base && y + 180 > LV_MIN(ask_edge(), ASK_EDGE); held.x = x; held.y = y; held.v0 = held.v = bright; return ASK_NONE;
}
ask_event ask_move(show_light *l, float x, float y) {
    if (!held.on || !ask_mine(l)) return ASK_NONE; light_stay(l); const float dx = x - held.x, dy = y - held.y, far = hypotf(dx, dy);
    if (held.slide) {                                       /* more sideways than up or down, and the light has the finger until it is let go; else the area has it */
        if (!held.moved) { if (far < STY_ASK_START * 180) return ASK_NONE; if (fabsf(dy) >= STY_SHEET_SLANT * far) { held.slide = false; return ASK_NONE; } held.moved = true; }
        held.v = x_at(at_x(held.v0) + dx); return ASK_BRIGHT;
    }
    if (far > STY_ASK_STILL) held.off = !base && -dy > .7f * far && ask_shows(); return ASK_NONE;   /* pushed up again, like a finger under it: it goes */
}
ask_event ask_up(show_light *l, float x, float y, bool lost) {
    if (!held.on || !ask_mine(l)) return ASK_NONE;
    held.on = false; const uint32_t ms = LV_MAX(lv_tick_elaps(held.t0), 20u);
    if (held.slide) { if (held.moved) return ASK_BRIGHT; if (lost || ms >= 500) return ASK_NONE; held.v = x_at(held.x); return ASK_BRIGHT; }
    if (held.off && !lost) { l->offer = false; l->left = 0; } return ASK_NONE;
}
bool ask_step(show_light *l, float dt, float bright) {
    if (!ask_mine(l)) return false; const float was[] = { all.k, at, size };
    if (held.on) light_stay(l); if (!hung && !base) { GO(all, l->offer ? 1 : 0) if (all.k < .002f && !l->offer) all.k = all.v = 0; }
    const bool part = ask_slid(); const float f = LV_MIN(1.0f, dt * STY_SLIDER_PACE); if (at < 0 || part) at = bright; else at += (bright - at) * f; size += ((held.on && held.slide ? STY_ASK_KNOB_HELD : STY_ASK_KNOB) - size) * f;
    const float now[] = { all.k, at, size }; for (int i = 0; i < 3; i++) if (fabsf(now[i] - was[i]) > 1e-4f) return true; return false;
}
static void sun(him_pic *p, float x, float y, float z, int c) {    /* on the knob, z times its size */
    static const float S[4] = STY_ASK_SUN; float o[17][2]; for (int i = 0; i < 17; i++) { o[i][0] = x + z * S[0] * cosf(PI * i / 8); o[i][1] = y + z * S[0] * sinf(PI * i / 8); } him_line(p, o, 17, z * S[3], c);
    for (int i = 0; i < 8; i++) { const float u = cosf(PI * i / 4), v = sinf(PI * i / 4); him_line(p, (const float[2][2]){ { x + z * S[1] * u, y + z * S[1] * v }, { x + z * S[2] * u, y + z * S[2] * v } }, 2, z * S[3], c); }
}
static void bow(him_pic *p, float x, float y, float r, float half, float line, int c, bool up) {   /* a piece of a circle round x, y, over it or under it */
    enum { N = 12 }; float o[N + 1][2]; for (int i = 0; i <= N; i++) { const float t = half * (2.0f * i / N - 1); o[i][0] = x + r * sinf(t); o[i][1] = y + (up ? -r : r) * cosf(t); } him_line(p, o, N + 1, line, c);
}
void ask_draw(him_pic *p, lv_color_t ink, lv_color_t page) {
    if (!ask_shows()) return; const int on = lv_color_to_u16(ink), under = lv_color_to_u16(page); const float Y = row(), x = at_x(cl(at)), R = STY_ARC_R * 180;
    him_push(p); him_shift(p, 180 + side, 180);
    him_alpha(p, STY_SLIDER_FAINT); him_line(p, (const float[2][2]){ { from(), Y }, { to(), Y } }, 2, STY_ASK_LINE, on);
    him_alpha(p, STY_ASK_HINT_INK); bow(p, 0, ask_edge() - 180 - R, R - STY_ASK_HINT_UP, STY_ASK_HINT_HALF / R, STY_ASK_HINT_LINE, on, false);
    if (net) { static const float N[4] = STY_ASK_NET_R; const float y = Y + STY_ASK_NET_Y; him_alpha(p, net > 1 ? 1 : STY_ASK_NET_FAINT); him_disc(p, STY_ASK_NET_X, y, N[0], on); for (int i = 1; i < 4; i++) bow(p, STY_ASK_NET_X, y, N[i], STY_ASK_NET_HALF_DEG * PI / 180, STY_ASK_NET_LINE, on, true); }
    him_alpha(p, 1); him_line(p, (const float[2][2]){ { from(), Y }, { x, Y } }, 2, STY_ASK_LINE, on); him_disc(p, x, Y, size, on); sun(p, x, Y, size / STY_ASK_KNOB, under);
    him_pop(p);
}
