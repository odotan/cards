/* bulb.c: see bulb.h */
#include <math.h>
#include "bulb.h"
#include "sign_icons.h"
#include "signs.h"
#include "styles_defaults.h"
#define STAYS .2f                                           /* whoever wants one of them there asks for it at every step */
static struct { float k, left, t; bool lit, to; float lock, locked, y, low; } b = { .t = 9, .y = STY_BULB_Y, .low = STY_BULB_LOCK_LOW };   /* k: how much of the bulb is there, for so long yet; t: since it was tapped; lock, locked: the same of the lock */
void bulb_place(bool clock) { b.y = clock ? STY_BULB_CLOCK_Y : STY_BULB_Y; b.low = STY_BULB_LOCK_LOW - (clock ? STY_WAKE_CLOCK_UP : 0); }
float bulb_y(void) { return b.y; }
float bulb_low(void) { return b.low; }
void bulb_comes(bool lit) { b.lit = b.to = lit; b.left = STAYS; b.t = 9; }
void bulb_locks(void) { b.locked = STAYS; }
void bulb_flips(bool lit) { b.to = lit; b.left = STAYS; b.t = 0; }
void bulb_stays(void) { b.left = LV_MAX(b.left, STAYS); }
void bulb_goes(void) { b.left = b.locked = 0; }
void bulb_ends(void) { b.left = b.k = b.locked = b.lock = 0; }
bool bulb_up(void) { return b.left > 0 || b.k > .02f; }
bool bulb_there(void) { return bulb_up() || b.locked > 0 || b.lock > .02f; }
bool bulb_rests(void) { return (b.left > 0 ? b.k >= 1 && b.t >= STY_BULB_IN_S + STY_BULB_OUT_S : b.k <= 0) && b.lock == (b.locked > 0 ? 1 : 0); }
float bulb_lock(void) { return b.lock; }
bool bulb_hit(float x, float y) { return b.left > 0 && fabsf(x) <= STY_BULB_TAP && y <= b.y + STY_BULB_TAP; }
static float fades(float k, float left, float dt) { k = LV_CLAMP(0.0f, k + (left > 0 ? dt : -dt) / STY_BULB_FADE_S, 1.0f); return k <= .02f && left <= 0 ? 0 : k; }
void bulb_step(float dt) { b.left -= dt; b.locked -= dt; b.t += dt; if (b.t >= STY_BULB_IN_S) b.lit = b.to; b.k = fades(b.k, b.left, dt); b.lock = fades(b.lock, b.locked, dt); }
static void sign_him(him_pic *p, int sign, bool full, float open, float y, float z, int ink, int page) {   /* open: of the lock, how far */
    him_push(p); him_shift(p, 180, 180 + y); him_scale(p, z, z); him_shift(p, -12, -12);
    for (int turn = 0; turn < 2; turn++) {                  /* first wider, in the page's colour, so that it stands clear of what goes on behind it */
        const float w = STY_SIGNS_LINE + (turn ? 0 : 2 * STY_BULB_CLEAR); int k = 0;
        for (const uint8_t *s = SIGN_AT[sign]; *s != 255; s++, k++) { float o[48][2]; int n = 0; for (; *s != 255; s += 2) if (n < 48) { o[n][0] = s[0] / 10.0f; o[n++][1] = s[1] / 10.0f; } for (int i = 0; i < n; i++) lock_at(k > 0, open, &o[i][0], &o[i][1]); if (!k && (full || !turn)) him_fill(p, o, n, turn ? ink : page); him_line(p, o, n, w, turn ? ink : page); }   /* the first line is the glass, or the lock's body, the second one its bow */
    }
    him_pop(p);
}
void bulb_draw(him_pic *p, int ink, int page) {
    if (b.lock > .02f) { him_alpha(p, b.lock); sign_him(p, SIGN_LOCK, true, 0, b.low, STY_BULB_LOCK / 24, ink, page); }
    if (b.k > .02f) { const float q = 1 - LV_CLAMP(0.0f, (b.t - STY_BULB_IN_S) / STY_BULB_OUT_S, 1.0f); him_alpha(p, b.k); sign_him(p, b.lit ? SIGN_BULB_LIT : SIGN_BULB, b.lit, 0, b.y, STY_BULB_SIZE / 24 * (b.t < STY_BULB_IN_S ? 1 - .2f * b.t / STY_BULB_IN_S : 1 - .2f * q * q), ink, page); }
    him_alpha(p, 1);
}
void lock_draw(him_pic *p, float open, int ink, int page) { sign_him(p, SIGN_LOCK, true, open, STY_BULB_LOCK_Y, STY_BULB_LOCK / 24, ink, page); }
