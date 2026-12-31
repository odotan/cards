/* bulb.c: see bulb.h */
#include <math.h>
#include "bulb.h"
#include "sign_icons.h"
#include "styles_defaults.h"
static struct { float k, left, t; bool lit, to, tapped, lock; } b = { .t = 9 };   /* k: how much of it is there, for so long yet; t: since it was tapped */
void bulb_comes(bool lit) { b.lit = b.to = lit; b.left = STY_BULB_STAY_S; b.t = 9; b.tapped = b.lock = false; }
void bulb_locks(void) { if (!b.lock) { b.k = 0; b.t = 9; b.tapped = false; } b.lock = true; b.left = .2f; }
bool bulb_is_lock(void) { return b.lock && bulb_there(); }
void bulb_flips(bool lit) { b.to = lit; b.left = STY_BULB_STAY_S; b.t = 0; b.tapped = true; }
void bulb_stays(void) { b.left = LV_MAX(b.left, .05f); }
void bulb_goes(void) { b.left = 0; }
void bulb_ends(void) { b.left = b.k = 0; b.lock = false; }
bool bulb_there(void) { return b.left > 0 || b.k > .02f; }
float bulb_much(void) { return b.k; }
bool bulb_lit(void) { return b.to; }
bool bulb_tapped(void) { return b.tapped; }
bool bulb_hit(float x, float y) { return b.left > 0 && !b.lock && fabsf(x) <= STY_BULB_TAP && y <= STY_BULB_Y + STY_BULB_TAP; }
bool bulb_step(float dt) {
    if (!bulb_there()) { b.k = 0; b.lock = false; return false; } const float k = b.k, t = b.t; b.left -= dt; b.t += dt; if (b.t >= STY_BULB_IN_S) b.lit = b.to;
    b.k = LV_CLAMP(0.0f, b.k + (b.left > 0 ? dt : -dt) / STY_BULB_FADE_S, 1.0f); return b.k != k || t < STY_BULB_IN_S + STY_BULB_OUT_S;
}
static void sign_draw(him_pic *p, int sign, bool full, float open, float y, float z, int ink, int page) {   /* open: of the lock, how far its bow is up */
    him_push(p); him_shift(p, 180, 180 + y); him_scale(p, z, z); him_shift(p, -12, -12);
    for (int turn = 0; turn < 2; turn++) {                  /* first wider, in the page's colour, so that it stands clear of what goes on behind it */
        const float w = STY_SIGNS_LINE + (turn ? 0 : 2 * STY_BULB_CLEAR); int k = 0;
        for (const uint8_t *s = SIGN_AT[sign]; *s != 255; s++, k++) { float o[48][2]; int n = 0; for (; *s != 255; s += 2) if (n < 48) { o[n][0] = s[0] / 10.0f; o[n++][1] = s[1] / 10.0f; } if (open > 0 && k == 1) { for (int i = 0; i < n; i++) o[i][1] -= STY_BULB_LOCK_UP * open; o[0][1] += STY_BULB_LOCK_UP * open; } if (!k && (full || !turn)) him_fill(p, o, n, turn ? ink : page); him_line(p, o, n, w, turn ? ink : page); }   /* the first line is the glass, or the lock's body, the second one its bow */
    }
    him_pop(p);
}
void bulb_draw(him_pic *p, int ink, int page) {
    if (b.k <= .02f) return; const float q = 1 - LV_CLAMP(0.0f, (b.t - STY_BULB_IN_S) / STY_BULB_OUT_S, 1.0f); him_alpha(p, b.k);
    if (b.lock) sign_draw(p, SIGN_LOCK, true, 0, STY_BULB_LOCK_Y, STY_BULB_LOCK / 24, ink, page); else sign_draw(p, b.lit ? SIGN_BULB_LIT : SIGN_BULB, b.lit, 0, STY_BULB_Y, STY_BULB_SIZE / 24 * (b.t < STY_BULB_IN_S ? 1 - .2f * b.t / STY_BULB_IN_S : 1 - .2f * q * q), ink, page);
    him_alpha(p, 1);
}
void lock_draw(him_pic *p, float open, int ink, int page) { sign_draw(p, SIGN_LOCK, true, open, STY_BULB_LOCK_Y, STY_BULB_LOCK / 24, ink, page); }
