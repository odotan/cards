/* bulb.c: see bulb.h */
#include <math.h>
#include "bulb.h"
#include "sign_icons.h"
#include "styles_defaults.h"
static struct { float k, left, w, says, t; bool lit, to, tapped; } b = { .t = 9 };   /* k: how much of it is there, for so long yet; w: of its words, for so long yet; t: since it was tapped */
void bulb_comes(bool lit, bool says) { b.lit = b.to = lit; b.left = STY_BULB_STAY_S; b.says = says ? STY_BULB_STAY_S : 0; b.t = 9; b.tapped = false; }
void bulb_flips(bool lit) { b.to = lit; b.left = b.says = STY_BULB_STAY_S; b.t = 0; b.tapped = true; }
void bulb_stays(void) { b.left = LV_MAX(b.left, .05f); }
void bulb_goes(void) { b.left = b.says = 0; }
void bulb_ends(void) { b.left = b.says = b.k = b.w = 0; }
bool bulb_there(void) { return b.left > 0 || b.k > .02f; }
float bulb_much(void) { return b.k; }
float bulb_says(void) { return b.w; }
bool bulb_lit(void) { return b.to; }
bool bulb_tapped(void) { return b.tapped; }
bool bulb_hit(float x, float y) { return b.left > 0 && fabsf(x) <= STY_BULB_TAP && y <= STY_BULB_Y + STY_BULB_TAP; }
static float fade(float k, bool in, float dt) { return LV_CLAMP(0.0f, k + (in ? dt : -dt) / STY_BULB_FADE_S, 1.0f); }
bool bulb_step(float dt) {
    if (!bulb_there()) { b.k = b.w = 0; return false; } const float k = b.k, w = b.w, t = b.t; b.left -= dt; b.says -= dt; b.t += dt; if (b.t >= STY_BULB_IN_S) b.lit = b.to;
    b.k = fade(b.k, b.left > 0, dt); b.w = LV_MIN(b.k, fade(b.w, b.says > 0, dt)); return b.k != k || b.w != w || t < STY_BULB_IN_S + STY_BULB_OUT_S;
}
void bulb_draw(him_pic *p, int ink, int page) {
    if (b.k <= .02f) return; const float q = 1 - LV_CLAMP(0.0f, (b.t - STY_BULB_IN_S) / STY_BULB_OUT_S, 1.0f), z = STY_BULB_SIZE / 24 * (b.t < STY_BULB_IN_S ? 1 - .2f * b.t / STY_BULB_IN_S : 1 - .2f * q * q);
    him_push(p); him_alpha(p, b.k); him_shift(p, 180, 180 + STY_BULB_Y); him_scale(p, z, z); him_shift(p, -12, -12);
    for (int turn = 0; turn < 2; turn++) {                  /* first wider, in the page's colour, so that it stands clear of what goes on behind it */
        const float w = STY_SIGNS_LINE + (turn ? 0 : 2 * STY_BULB_CLEAR); bool first = true;
        for (const uint8_t *s = SIGN_AT[b.lit ? SIGN_BULB_LIT : SIGN_BULB]; *s != 255; s++, first = false) { float o[48][2]; int n = 0; for (; *s != 255; s += 2) if (n < 48) { o[n][0] = s[0] / 10.0f; o[n++][1] = s[1] / 10.0f; } if (first && (b.lit || !turn)) him_fill(p, o, n, turn ? ink : page); him_line(p, o, n, w, turn ? ink : page); }   /* the first line is the glass */
    }
    him_alpha(p, 1); him_pop(p);
}
