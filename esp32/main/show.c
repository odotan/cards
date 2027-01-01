/* show.c: see show.h. Move for move the web app's js/circle-show.js, where the words on every act stand; a change belongs there first, and tests/host/show compares the two
   step by step. Every moving number is a spring that is told where to go, and an act is a list of "go there, wait": a function that is left at every wait, Y(seconds), and
   entered again at the same spot, so what it keeps over a wait is in fr. u and v are in radii of his eye. */
#include <math.h>
#include <string.h>
#include "show.h"
#include "styles_defaults.h"
#define PI 3.14159265358979f
#define TAU (2 * PI)
#define CLOTHES_PX 17.5f                                    /* in the show his things are this big and stand this close, not as on the Face page (js/circle-show.js, CIRCLE_SHOW) */
#define CLOTHES_GAP 3.0f
#define PACE .035f                                          /* so much faster with every part */
#define PULL 1010.0f
#define HOLD .35f                                           /* how far under his ears he holds the headphones */
#define RIM STY_CLOTHES_HAT_GRIP
#define PALM 9.0f                                           /* a marble lies this much over the middle of his hand */
#define TIE_UNIT 42.0f                                      /* his bow tie: one unit in px, its height in units, the eye its lines are drawn for, its air under his eyes, his mouth and an open mouth */
#define TIE_H .95f
#define TIE_LINE_E 30.0f
#define TIE_AIR .3f
#define TIE_NEAR .1f
#define TIE_FREE .24f
#define LINE .19f                                           /* every line of him */
#define NEVER 1e9f

/* ---------------- springs: w how quick, z how much it swings past (1 is not at all) ---------------- */
typedef struct { float x, v, to, w, z; } spring;
static void set(spring *s, float x, float w, float z) { *s = (spring){ x, 0, x, w, z }; }
static void put(spring *s, float x) { s->x = s->to = x; }   /* there at once; its speed stays */
static void go(spring *s, float dt) {
    s->v += ((s->to - s->x) * s->w * s->w - 2 * s->z * s->w * s->v) * dt; s->x += s->v * dt;
    if (fabsf(s->v) < .004f && fabsf(s->to - s->x) < .0004f) { s->x = s->to; s->v = 0; }
}
#define F_N 15
#define B_N 15
static union { struct { spring lid, lidR, px, py, pr, tilt, mx, wave, bl, br, mw, mc, mo, lk, nk; }; spring all[F_N]; } F;   /* his face, as him_pose */
static union { struct { spring e, eye, neck, tie, oy, nod, lean, low, ox, shake, tx, ty, flap, turn, hair; }; spring all[B_N]; } B;   /* ox: aside; tx, ty, flap, turn: his bow tie away from its place, flying, and round; hair: how much of it is there */

/* ---------------- what there is ---------------- */
enum { P_EYES, P_BROW, P_MOUTH, P_LASH, P_NOSE, P_HAIR, P_HAND, P_TIE, P_EARS, P_HAT, P_PHONES, P_END, P_NONE };
enum { RISE, BROWS_IN, MOUTH_IN, LASH_IN, NOSE_IN, HAIR_IN, HANDS_IN, TIE_IN, HAT_ON, PHONES_ON, FINISH, REST, WAKE_SHORT, WAKE_LONG,
    ROLL, PEEK, CLOSE, DROWSE, MARBLE, WIGGLE, ANGRY, SURPRISE, CHAT, GUM, YAWN, SNEEZE, HELLO, PEEKABOO, JUGGLE, MIME, KNOCK, TIE, PROPEL, LIFT, TOSS, MAGIC, MUSIC, DANCE, BOUNCE, ACTS_N };
static struct { uint8_t part, act, beats; } STAGES[] = { { P_EYES, RISE, 2 }, { P_BROW, BROWS_IN, 2 }, { P_MOUTH, MOUTH_IN, 2 }, { P_LASH, LASH_IN, 1 }, { P_NOSE, NOSE_IN, 2 }, { P_HAIR, HAIR_IN, 2 }, { P_HAND, HANDS_IN, 3 },
    { P_TIE, TIE_IN, 3 }, { P_HAT, HAT_ON, 3 }, { P_PHONES, PHONES_ON, 4 }, { P_END, FINISH, 0 } };   /* the part, its entrance, how many bits he then plays */
#define LAST ((int)(sizeof STAGES / sizeof STAGES[0]) - 1)
/* the bits, and what he needs on for each; until: not any more once he has that, since a sleepy bit would slow the end down */
static const struct { uint8_t act, needs, until; } BITS[] = { { ROLL, P_EYES, P_HAT }, { PEEK, P_EYES, P_NONE }, { CLOSE, P_EYES, P_TIE }, { DROWSE, P_EYES, P_MOUTH }, { MARBLE, P_EYES, P_NONE },
    { WIGGLE, P_BROW, P_NONE }, { ANGRY, P_HAT, P_NONE }, { SURPRISE, P_BROW, P_NONE }, { CHAT, P_MOUTH, P_PHONES }, { GUM, P_MOUTH, P_NONE }, { YAWN, P_MOUTH, P_TIE },
    { SNEEZE, P_NOSE, P_NONE }, { HELLO, P_HAND, P_NONE }, { PEEKABOO, P_HAND, P_NONE }, { JUGGLE, P_HAND, P_NONE }, { MIME, P_HAND, P_NONE }, { KNOCK, P_HAND, P_NONE }, { TIE, P_TIE, P_NONE }, { PROPEL, P_TIE, P_NONE },
    { LIFT, P_HAT, P_NONE }, { TOSS, P_HAT, P_NONE }, { MAGIC, P_HAT, P_NONE }, { MUSIC, P_PHONES, P_NONE }, { DANCE, P_PHONES, P_NONE } };
#define BITS_N (int)(sizeof BITS / sizeof BITS[0])

typedef enum { OUT, FREE, HOME, JUGGLED, GONE } ball_is;    /* out: it falls away; free: inside the circle, off his eyes and off the others; home: to his nose's place; juggled */
#define INKED (-1)
typedef struct { float x, y, vx, vy, r, t, from[2]; int8_t c, i; uint8_t is; } marble;   /* c: which marble's colour, or his ink; i: its turn when he juggles */
#define SLOTS 40
#define COLOURS 5
static marble slot[SLOTS]; static uint8_t order[SLOTS]; static int balls, slot_next;   /* order: the ones there are, in the order they came; a slot is used again as late as can be, so that a pointer to a marble that has just gone still says where it was */
static struct { bool on; float x, y, vx, vy, r; int c, n; } ball;   /* the one that comes down on his head */
static struct { bool on; float r, to, v; int c; } bubble;
typedef struct { int n; float throwX, catchX, y, high, hold, fly, full, beat; } jug_t;   /* throwX, catchX: how far out a hand lets go and catches; y: how low; high: px a throw rises; hold: the share of the time a hand is full */
static jug_t JUG[2];
static struct { const jug_t *J; float t, end; marble *b[4]; int n; } juggle;   /* J: NULL when he does not */

/* A place that is asked for anew at every step: where he looks, where a hand goes */
typedef struct aim aim; struct aim { void (*f)(const aim *q, float o[2]); float a, b; const marble *m; };
typedef struct { int side; spring x, y, r, curl, point, k; aim at; float tight, sx, sy; } hand;   /* at.f: NULL when it is away */
static hand R, L;
static struct { bool on, up; float t; } arms;                 /* his arms, only while he stretches: up or going down again, since t */
#define EACH_HAND(H) for (hand *H = &R, *H##_ = &L; H; H = H##_, H##_ = NULL)
typedef enum { H_GONE, H_HAND, H_HEAD, H_AIR } hat_is;
static struct { hat_is is; float x, y, r, vx, vy, vr, off[3], tilt; hand *by; bool over; } hat;
static enum { PH_GONE, PH_HAND, PH_ON } phones;             /* gone until he puts them on, hand while he does */

static show_look style = { .size = 1 }; static unsigned may, got, own;      /* bits by part; own: what he has on from the first moment, Settings > Display > Screensaver */
static float day, dayTo, tm, wait, beatLen, zoom, spin, twirl, talk, sylAt, lipsAt, wanderAt, blinkAt, touched, wander[2], pulse[2];
static bool home, asleep, waking, loose, talking, beat, wave, lent_mouth, lent_hand;
static int outfit = -1;                                     /* which of his looks this show has: it goes on from one show to the next */
static int rounds, stage, beats, now, tap, lipsNow, recent[4], recents;
static aim look; static him_pose seen;                      /* look.f: NULL when he looks around by himself */
static float told; static bool measure(void); static bool rides(void) { return style.pic && bounce_on(); }   /* on his way across the glass; without pic it may be an avatar's (js/jspage.cpp) */               /* told: so long his story has gone on since he was last across the glass, in real seconds */
static bool playing;                                        /* an act is on */
static struct { int pc, i, n; float s; bool off; hand *who; marble *b; } fr;   /* what the act keeps over a wait */

static float cl(float v, float a, float b) { return v < a ? a : v > b ? b : v; }
static float one(float v) { return cl(v, 0, 1); }
static float big(float a, float b) { return a > b ? a : b; }
static float small(float a, float b) { return a < b ? a : b; }
static float rnd(float a, float b) { return a + style.random() * (b - a); }
static int pick(int n) { const int k = (int)(style.random() * n); return k < n ? k : n - 1; }
static float past(float v) { return v + copysignf(180 / style.size - 180, v); }   /* a place near the edge of the glass or outside it: smaller, he has further to go there */
static float side(void) { return pick(2) ? 1 : -1; }
static bool on(int part) { return got >> part & 1; }
static bool can(int part) { return may >> part & 1; }
static void have(int part, bool yes) { if (yes) got |= 1u << part; else got &= ~(1u << part); }

/* ---------------- where things are ---------------- */
static him_has h(void) { return (him_has){ on(P_BROW), on(P_LASH), on(P_NOSE), on(P_MOUTH) }; }
static float top(void) { return on(P_BROW) ? STY_FACE_TOPS_BROW : on(P_LASH) ? STY_FACE_TOPS_LASH : STY_FACE_TOPS_EYE; }
static float bottom(void) { return on(P_MOUTH) ? STY_FACE_BOTTOMS_MOUTH : on(P_NOSE) ? STY_FACE_BOTTOMS_NOSE : STY_FACE_BOTTOMS_EYE; }
static bool ears(void) { return on(P_PHONES) && phones != PH_GONE; }
static float crown(void) { return him_seat(h(), on(P_HAIR) ? HIM_HAIR : 0); }   /* where his hat's brim rests */
static float neckY(void) { return B.neck.x + B.oy.x; }
static float eyeY(void) { return B.eye.x + B.oy.x + B.nod.x; }
static float pivot(void) { return eyeY() + .25f * (neckY() - eyeY()); }   /* his head leans round a point just under his eyes, so that they stay in the middle */
static void turn(float x, float y, float o[2]) { const float c = cosf(B.lean.x), s = sinf(B.lean.x), n = pivot(); o[0] = B.ox.x + x * c - (y - n) * s; o[1] = n + x * s + (y - n) * c; }
static float phonesAt(void) { return ((R.y.x + L.y.x) / 2 - eyeY()) / B.e.x - HOLD; }
static float lift(void) { return on(P_BROW) ? (F.bl.x + F.br.x) / 2 * STY_FACE_BROW_LIFT : 0; }   /* his brows push his hat and his hair up */
static void seat(float o[3]) { turn(0, eyeY() - (crown() + lift() - B.low.x * (crown() + .1f)) * B.e.x, o); o[2] = B.lean.x + hat.tilt; }
/* Where a marble of radius r whose middle is at x comes to touch him: the height of its middle then. On his eyes that is their own edge; on what he wears, the top of it as it is drawn, leaning with his
   head (js/circle-show.js touch(), the numbers are shared/styles.js clothes.contact) */
static void nears(float *y, float x, float X, float Y, float q) { const float d = fabsf(x - X); if (d < q) *y = small(*y, Y - sqrtf(q * q - d * d)); }
static float touch(float x, float r) {
    static const float brow[] = STY_CONTACT_BROW, lash[] = STY_CONTACT_LASH, hair[] = STY_CONTACT_HAIR, band[] = STY_CONTACT_HEADPHONES, cap[] = STY_CONTACT_HAT; const float e = B.e.x, up = lift(); float y = 999, o[2];
    for (int u = -1; u < 2; u += 2) { turn(u * STY_FACE_APART * e, eyeY(), o); nears(&y, x, o[0], o[1], e + r); }
    if (on(P_HAT) && hat.is == H_HEAD) { const float c = cosf(hat.r), s = sinf(hat.r); for (int i = 0; i < (int)(sizeof cap / sizeof *cap); i++) if (cap[i] > -90) { const float u = STY_CONTACT_FROM + i * STY_CONTACT_STEP, v = cap[i]; nears(&y, x, hat.x + (u * c + v * s) * e, hat.y + (u * s - v * c) * e, r); } return y; }   /* under his cap neither his hair nor the headphones' band show */
    const struct { bool on; const float *top; float more; } has[] = { { on(P_LASH), lash, 0 }, { on(P_BROW), brow, up }, { on(P_HAIR), hair, up }, { ears(), band, 0 } };
    for (int k = 0; k < 4; k++) if (has[k].on) for (int i = 0; i < (int)(sizeof hair / sizeof *hair); i++) if (has[k].top[i] > -90) { turn((STY_CONTACT_FROM + i * STY_CONTACT_STEP) * e, eyeY() - (has[k].top[i] + has[k].more) * e, o); nears(&y, x, o[0], o[1], r); }
    return y;
}
static float mouthY(void) { return eyeY() + (on(P_NOSE) ? STY_FACE_MOUTH_Y_NOSE : STY_FACE_MOUTH_Y) * B.e.x; }
static float mouthLow(void) { return mouthY() + (fabsf(F.mc.x) * STY_FACE_MOUTH_BEND / 2 + big(0, F.mo.x) + STY_FACE_MOUTH_W / 2 + fabsf(sinf(B.lean.x)) * F.mw.x) * B.e.x; }   /* the lowest his mouth reaches now */
static float tieY(void) { const float at = B.tie.x + B.oy.x; return on(P_MOUTH) ? big(at, mouthLow() + TIE_FREE * B.e.x) : at; }
static void noseAt(float o[2]) { turn(0, eyeY() + 1.06f * B.e.x, o); }
static void fit(void) {   /* his eyes are in the exact middle all through the show, so he is as large as leaves room over them for all he has on and for lifting his hat, and under them for the rest */
    const float head = on(P_HAT) ? crown() + STY_CLOTHES_HAT_HIGH + STY_CLOTHES_HAT_LIFT : big(big(top(), ears() ? STY_CLOTHES_BAND : 0), on(P_HAIR) ? STY_CLOTHES_HAIR : 0);
    const float chin = (on(P_MOUTH) ? 3 + (on(P_NOSE) ? .22f : 0) : on(P_NOSE) ? 2.25f : 2.1f) + (on(P_MOUTH) ? TIE_NEAR : TIE_AIR);
    const float e = small(small(33, (ears() ? 173 : 167) / head), on(P_TIE) ? (160 - TIE_H * TIE_UNIT) / chin : 166 / bottom());
    B.e.to = e * zoom; B.eye.to = 0; B.neck.to = bottom() * e + CLOTHES_GAP * e / 15; B.tie.to = chin * e;
}

/* ---------------- the places the acts name ---------------- */
#define PLACE(name) static void name(__attribute__((unused)) const aim *q, float o[2])
static aim A(void (*f)(const aim *, float *), float a, float b) { return (aim){ f, a, b, NULL }; }
PLACE(t_fix) { o[0] = q->a; o[1] = q->b; }
PLACE(t_you) { o[0] = B.ox.x; o[1] = eyeY() + 2; }
PLACE(t_level) { o[0] = q->a; o[1] = eyeY() + q->b; }       /* b under his eyes */
PLACE(t_at) { turn(q->a * B.e.x, eyeY() + q->b * B.e.x, o); }
PLACE(t_chest) { o[0] = B.ox.x + q->a * B.e.x; o[1] = neckY() + q->b * B.e.x; }
PLACE(t_cup) { o[0] = B.ox.x + 4.3f * B.e.x; o[1] = small(50, eyeY() + q->a * B.e.x); }   /* by the foot of the right cup, clear of his eye */
PLACE(t_brim) { const float e = B.e.x, c = cosf(hat.r), s = sinf(hat.r); o[0] = hat.x + q->a * RIM * e * c + .1f * e * s; o[1] = hat.y + q->a * RIM * e * s - .02f * e; }
PLACE(t_seat) { float p[3]; seat(p); o[0] = p[0] + q->a * RIM * B.e.x; o[1] = p[1] - q->b * B.e.x; }   /* a hand that holds the hat b over its place */
PLACE(t_lifted) { turn(0, eyeY() - B.nod.x - crown() * B.e.x, o); o[0] += q->a * (RIM + .5f) * B.e.x; o[1] -= .42f * B.e.x; }
PLACE(t_roll) { const float a = -PI / 2 + (tm - q->a) * 7.5f * q->b; o[0] = B.ox.x + 200 * cosf(a); o[1] = eyeY() + 200 * sinf(a); }
PLACE(t_marble) { o[0] = q->m->x; o[1] = q->m->y; }
PLACE(t_sprung) { if (fr.b) { o[0] = fr.b->x; o[1] = fr.b->y; } else t_you(q, o); }
PLACE(t_last) { o[0] = fr.b ? fr.b->x : 0; o[1] = fr.b ? fr.b->y : 300; }
PLACE(t_ball) { o[0] = ball.on ? ball.x : 0; o[1] = ball.on ? ball.y : 0; }
PLACE(t_hand) { const hand *H = q->a > 0 ? &R : &L; o[0] = H->x.x; o[1] = H->y.x + q->b; }
PLACE(t_hat) { o[0] = hat.x; o[1] = hat.y + q->b; }
PLACE(t_hat_pull) { o[0] = hat.x - 2.05f * B.e.x; o[1] = hat.y + .85f * B.e.x; }
PLACE(t_tie) { o[0] = q->a; o[1] = tieY() + q->b; }
PLACE(t_tie_end) { const float a = B.turn.x, u = q->a * 1.32f * TIE_UNIT; o[0] = B.ox.x + B.tx.x + cosf(a) * u; o[1] = tieY() + .48f * TIE_UNIT + B.ty.x + sinf(a) * u; }   /* one end of it, a: which hand */
PLACE(t_tie_fly) { o[0] = B.tx.x; o[1] = tieY() + B.ty.x + 20; }
PLACE(t_tip) { o[0] = (F.mx.x + F.mw.x) * 3.4f * B.e.x; o[1] = mouthY() + 40; }
PLACE(t_gum) { o[0] = B.ox.x; o[1] = mouthY() + 30; }
PLACE(t_clap) { o[0] = B.ox.x + q->a * q->b * B.e.x; o[1] = 116; }
PLACE(t_grip) { o[0] = q->a * 4.5f * B.e.x; o[1] = eyeY() + (HOLD + q->b) * B.e.x; }
PLACE(t_phones) { o[0] = 0; o[1] = eyeY() + (phonesAt() - 1.5f) * B.e.x; }
PLACE(t_flutter) { turn(q->a * 3.9f * B.e.x, eyeY() + (.4f + .9f * sinf(tm * 17 + q->a)) * B.e.x, o); }
PLACE(t_dance) { const bool up = tap % 2 == (q->a > 0 ? 0 : 1); turn(q->a * 5.1f * B.e.x, eyeY() + (q->b > 0 ? up ? -1.0f : 1.2f : up ? -.9f : 1.3f) * B.e.x, o); }   /* b: at the very end a little less */
PLACE(t_startled) { o[0] = q->a * (ears() ? 4.4f : 3.8f) * B.e.x; o[1] = small(48, eyeY() + 1.5f * B.e.x); }

/* ---------------- juggling: the marbles fall as in the rest of the app (Simulator > Gravity), and the height of a throw then says how long it flies and how fast his hands go ---------------- */
static void swing(const jug_t *J, float s, float q, float o[2]) { const float k = q * q * (3 - 2 * q); o[0] = s * (J->catchX + (J->throwX - J->catchX) * k); o[1] = J->y + 24 * sinf(PI * small(1, q * 1.02f)) * (1 - .25f * q); }   /* from the catch it sinks, swings in and lifts to the throw */
static float mod2(float v) { return v - 2 * floorf(v / 2); }
static void jug(const hand *H, float o[2]) {                /* where hand H is now; empty, it goes back out */
    const jug_t *J = juggle.J; const float n = H->side > 0 ? 0 : 1, half = J->beat / 2; float k = floorf((juggle.t / half - n) / 2) * 2 + n;
    if (juggle.end < NEVER) { const float to = juggle.end - 1 + ceilf(J->fly / half); k = small(k, to - mod2(to - n)); }
    const float s = juggle.t - k * half, empty = J->beat - J->full;
    if (k < 0) { swing(J, H->side, 1, o); return; }
    if (s >= empty) { swing(J, H->side, one((s - empty) / J->full), o); return; }
    const float q = s / empty, e = q * q * (3 - 2 * q); o[0] = H->side * (J->throwX + (J->catchX - J->throwX) * e); o[1] = J->y - 7 * sinf(PI * q);
}
static void jugBalls(void) {
    const jug_t *J = juggle.J; const float half = J->beat / 2, t = juggle.t, e = small(t / half, juggle.end - 1e-3f); int held[2] = { 0, 0 };
    for (int j = 0; j < juggle.n; j++) {
        marble *b = juggle.b[j]; const int k = (int)floorf((e - b->i) / J->n) * J->n + b->i; const float s = t - k * half, from = k % 2 ? -1 : 1, to = J->n % 2 ? -from : from;
        if (k >= 0 && s < J->fly) { const float u = s / J->fly; b->x = from * J->throwX + (to * J->catchX - from * J->throwX) * u; b->y = J->y - PALM - 4 * J->high * u * (1 - u); continue; }
        const float sd = k < 0 ? (b->i % 2 ? -1 : 1) : to; const hand *H = sd > 0 ? &R : &L; const int n = held[sd > 0]++; b->x = H->x.x - sd * (n ? 12 : 0); b->y = H->y.x - PALM - (n ? 9 : 0);   /* in his hand */
    }
}
PLACE(t_jug) { if (juggle.J) jug(q->a > 0 ? &R : &L, o); else o[0] = q->a * 112, o[1] = past(290); }
PLACE(t_highest) { const marble *b = juggle.b[0]; if (!juggle.J) { t_you(q, o); return; } for (int i = 1; i < juggle.n; i++) if (juggle.b[i]->y < b->y) b = juggle.b[i]; o[0] = b->x * .8f; o[1] = b->y; }

/* ---------------- the little language the acts are written in ---------------- */
static void lids(float v) { F.lid.to = F.lidR.to = v; }
static void brows(float v) { F.bl.to = F.br.to = v; }
static void lips(void) {   /* between his acts the mouth is now plain, now a smile and now and then a frown */
    static const float faces[STY_FACE_SELF_N][3] = STY_FACE_SELF; int n; do n = pick(4); while (n == 3 && (lipsNow == 3 || stage < LAST)); lipsNow = n;   /* never a frown before he has everything on */
    F.mw.to = n ? faces[n == 3][1] : STY_FACE_REST_MW; F.mc.to = n ? faces[n == 3][2] : STY_FACE_REST_MC; lipsAt = tm + (n == 3 ? rnd(1.6f, 2.4f) : rnd(2.4f, 4.5f));
}
static void calm(void) { F.pr.to = STY_FACE_PUPIL; F.tilt.to = F.mx.to = 0; lids(0); F.bl.to = STY_FACE_REST_BL; F.br.to = STY_FACE_REST_BR; F.mo.to = STY_FACE_REST_MO; lips(); talk = 0; }
static void hush(void) { talk = 0; talking = false; F.mo.to = 0; F.mw.to = .85f; F.mc.to = .6f; }
static void see(aim q) { look = q; }
static void see_you(void) { look = A(t_you, 0, 0); }
static void see_free(void) { look = (aim){ 0 }; }
static void see_to(float x, float y) { look = A(t_fix, x, y); }
static void see_level(float x, float y) { look = A(t_level, x, y); }
static void send(hand *H, aim p, float rot, float curl, float point) { H->at = p; H->r.to = rot * H->side; H->curl.to = curl; H->point.to = point; }
static void away(hand *H) { H->at = (aim){ 0 }; H->curl.to = .2f; H->point.to = 0; H->r.to = 0; }
static void below(hand *H) { put(&H->y, past(290)); H->y.v = 0; }
static void grab(hand *H) { hat.off[0] = hat.x - H->x.x; hat.off[1] = hat.y - H->y.x; hat.off[2] = hat.r - H->r.x; hat.by = H; hat.is = H_HAND; hat.over = false; }
static void hat_v(float x, float y, float r) { hat.vx = x; hat.vy = y; hat.vr = r; }
static void wear(void) { hat.is = H_HEAD; hat.by = NULL; hat_v(0, 40, 0); }
static void roll(float n) { look = A(t_roll, tm, n); }
static void jump(spring *s, float v) { const float d = v - s->x; s->x = v; if (hat.is == H_HEAD) { if (s == &B.ox) hat.x += d; else hat.y += d; } }   /* to another edge while he is out of sight */
static marble *drop1(float x, float y, float vx, float vy, float r, int c, ball_is is) {
    if (balls >= SLOTS) balls = SLOTS - 1;                  /* never so many: a dozen at the very most */
    for (bool used = true; used;) { slot_next = (slot_next + 1) % SLOTS; used = false; for (int i = 0; i < balls; i++) if (order[i] == slot_next) used = true; }
    marble *b = &slot[slot_next]; *b = (marble){ .x = x, .y = y, .vx = vx, .vy = vy, .r = r, .c = (int8_t)c, .is = is }; order[balls++] = (uint8_t)slot_next; return b;
}
static void spray(float x, float y, int n, int c) { for (int i = 0; i < n; i++) { const float a = -PI * (i + .5f) / n, vx = cosf(a) * rnd(120, 230), vy = sinf(a) * rnd(180, 330), r = rnd(4, 8); drop1(x, y, vx, vy, r, c, OUT); } }
static void homing(marble *b) { b->is = HOME; b->t = 0; b->from[0] = b->x; b->from[1] = b->y; }
static void sweep(ball_is what) { int n = 0; for (int i = 0; i < balls; i++) if (slot[order[i]].is != what) order[n++] = order[i]; balls = n; }
static bool there(const marble *b) { for (int i = 0; i < balls; i++) if (&slot[order[i]] == b) return true; return false; }
static void nose_back(void) { if (!can(P_NOSE)) return; have(P_NOSE, true); F.nk.x = 2.3f; F.nk.v = 0; F.nk.to = 1; B.nod.v += 120; }
static void arms_away(void) { if (!arms.on) return; arms.on = false; have(P_HAND, lent_hand); EACH_HAND(H) { away(H); below(H); } }
static void awake(void) {
    arms_away(); if (!waking) return; waking = false; have(P_MOUTH, lent_mouth); have(P_HAND, lent_hand); EACH_HAND(H) { away(H); if (!on(P_HAND)) below(H); } B.nod.to = 0;
}
/* his arms, only while he stretches: they come up from below, swing straight out to his sides and a little up, and tremble there, and then they drop. An arm has the hand's own line and lies behind it, from the shoulder (draw_hand). ARM_X, ARM_Y: the shoulder, in radii of an eye from the
   middle of his eyes; ARM_LONG: from there to the middle of the hand; ARM_W: half as thick; ARM_UP, ARM_DOWN: how far over straight out it ends and starts, in radians; ARM_RISE: how far below it comes from, px;
   ARM_S: how long it takes */
#define ARM_X 1.05f
#define ARM_Y 2.75f
#define ARM_LONG 2.95f
#define ARM_W .3f
#define ARM_UP .436f
#define ARM_DOWN -1.3f
#define ARM_RISE 170.0f
#define ARM_S .45f
static float soft(float k) { k = one(k); return k * k * (3 - 2 * k); }
static void reach(hand *H) {
    const float q = soft((tm - arms.t) / ARM_S), k = arms.up ? q : 1 - q, a = ARM_DOWN + (ARM_UP - (ARM_DOWN)) * k, w = arms.up ? 1.4f * q * sinf(tm * 46 + H->side) : 0, e = B.e.x; H->sx = H->side * ARM_X * e; H->sy = ARM_Y * e + ARM_RISE * (1 - soft(k * 1.6f));
    H->x.x = H->sx + H->side * cosf(a) * ARM_LONG * e + w; H->y.x = H->sy - sinf(a) * ARM_LONG * e + w; H->x.v = H->y.v = 0; H->r.x = H->side * (PI / 2 - a); H->r.v = 0; H->curl.x = H->curl.to = 1; H->point.x = 0;
}
static void dress(unsigned parts) {                         /* he has exactly these on, now */
    got = parts; if (!on(P_HAT)) hat.is = H_GONE; else if (hat.is != H_HEAD) { float q[3]; hat.is = H_HEAD; hat_v(0, 0, 0); seat(q); hat.x = q[0]; hat.y = q[1]; hat.r = q[2]; } hat.by = NULL; phones = on(P_PHONES) ? PH_ON : PH_GONE;
}
static void clean(void) { dress(own); EACH_HAND(H) { H->at = (aim){ 0 }; below(H); } }   /* what the show brought is gone, what is his own stays */
static void startled(void) { F.bl.to = F.br.to = .95f; F.tilt.to = .1f; F.pr.to = .32f; F.mw.to = .34f; F.mc.to = 0; F.mo.to = .46f; }
static void marble_in(void) { const float x = rnd(-14, 14); const int c = pick(COLOURS); ball.on = true; ball.x = x; ball.y = past(-230); ball.vx = 0; ball.vy = 60 + 3.5f * past(0);   /* from further up it comes faster, so it is there in time */ ball.r = 17; ball.c = c; ball.n = 0; }
static void burst(void) {   /* a marble for everything the show gave him, thrown out from where it was */
    static const struct { uint8_t part; float u, v; } from[] = { { P_BROW, -1.2f, -1.6f }, { P_BROW, 1.2f, -1.6f }, { P_NOSE, 0, 1.06f }, { P_MOUTH, 0, 1.9f },
        { P_PHONES, -2.95f, 0 }, { P_PHONES, 2.95f, 0 }, { P_TIE, 0, 3.4f }, { P_HAT, 0, -3 }, { P_HAIR, 0, -3.6f } };
    const float e = B.e.x, y = eyeY(); float at[16][2]; int n = 0;
    for (size_t i = 0; i < sizeof from / sizeof from[0]; i++) if (on(from[i].part) && !(own >> from[i].part & 1)) turn(from[i].u * e, y + from[i].v * e, at[n++]);
    if (on(P_HAND)) EACH_HAND(H) { at[n][0] = H->x.x; at[n++][1] = H->y.x; }
    while (n < 5) { const float u = rnd(-2, 2) * e; turn(u, y - 2 * e, at[n++]); }
    clean();
    for (int i = 0; i < n; i++) { const float a = atan2f(at[i][1] - y, at[i][0]) + rnd(-.3f, .3f), v = rnd(330, 520), r = rnd(11, 17); drop1(cl(at[i][0], -150, 150), cl(at[i][1], -150, 150), cosf(a) * v, sinf(a) * v, r, i % COLOURS, FREE); }
}

/* ---------------- the acts ---------------- */
#define ACT(name) static float name(void)
#define BEGIN switch (fr.pc) { case 0:
#define END } return -1                                     /* over */
#define Y(t) YIELD(t, __COUNTER__ + 1)
#define YIELD(t, n) do { fr.pc = n; return (t); case n:; } while (0)
#define BLINK(n, t) for (fr.i = 0; fr.i < (n); fr.i++) { lids(1); Y(t); lids(0); Y(t); }
#define LIDS(a, b, t) for (fr.i = 1; fr.i <= 8; fr.i++) { lids((a) + ((b) - (a)) * fr.i / 8); Y((t) / 8); }   /* slowly */
#define LID_RIGHT(a, b, t) for (fr.i = 1; fr.i <= 8; fr.i++) { F.lidR.to = (a) + ((b) - (a)) * fr.i / 8; Y((t) / 8); }
#define EACH(...) (const float[]){ __VA_ARGS__ }[fr.i]
#define TIMES(k) for (fr.i = 0; fr.i < (k); fr.i++)

static float lifting(bool trick) {                          /* he lifts his hat; as a trick, marbles jump out from under it */
    #define H fr.who
    BEGIN
    H = pick(2) ? &L : &R; fr.s = H->side; see_you(); brows(.3f); send(H, A(t_brim, fr.s, 0), -.12f, .35f, 0); Y(.62f); H->curl.to = 1; Y(.16f); grab(H); hat.over = true; F.mc.to = 1; F.mw.to = 1.05f;
    send(H, A(t_lifted, fr.s, 0), .24f, 1, 0); Y(.42f); B.lean.to = -.13f * fr.s; B.nod.to = 11; if (fr.s > 0) F.lid.to = 1; else F.lidR.to = 1;
    if (trick) {
        lids(0); brows(.8f); F.mw.to = .5f; F.mo.to = .3f; fr.b = NULL; see(A(t_sprung, 0, 0));
        for (fr.n = 0; fr.n < 6; fr.n++) { { float o[2]; turn(0, eyeY() - crown() * .9f * B.e.x, o); const float vx = (fr.n % 2 ? 1 : -1) * rnd(50, 150), vy = -rnd(300, 400); fr.b = drop1(o[0], o[1], vx, vy, 12, fr.n % COLOURS, OUT); } B.nod.v += 50; Y(.2f); }
        Y(.5f); see_you();
    } else Y(.95f);
    B.nod.to = 0; B.lean.to = 0; lids(0); talk = .8f; Y(.55f); hush();
    send(H, A(t_seat, fr.s, .02f), 0, 1, 0); Y(.5f); wear(); B.nod.v += 90; H->curl.to = .2f; Y(.22f); away(H); Y(.7f); calm();
    END;
    #undef H
}
ACT(a_lift) { return lifting(false); }
ACT(a_magic) { return lifting(true); }
/* he wakes up. His mouth and hands are only lent to him for it: he starts and ends as only his eyes. A touch ends it at once (awake) */
ACT(a_wake_short) { BEGIN LIDS(1.0f, .5f, .3f) LIDS(.5f, 1.0f, .22f) Y(.1f); LIDS(1.0f, .0f, .2f) END; }
ACT(a_wake_long) {
    BEGIN
    B.nod.to = 9; see_level(70, 40); Y(.06f); LID_RIGHT(1.0f, .35f, .28f) Y(.16f); see_level(-90, 10); Y(.2f); LID_RIGHT(.35f, .8f, .14f)   /* one eye first, for a look round */
    if (can(P_MOUTH)) have(P_MOUTH, true); if (can(P_HAND)) have(P_HAND, true); put(&F.mw, .12f); put(&F.mo, 0); put(&F.mc, 0); lids(1); F.mw.to = .36f; F.mo.to = .4f; F.mc.to = 0; B.nod.to = -11;
    arms.on = arms.up = on(P_HAND); arms.t = tm;
    Y(.3f); F.mw.to = .72f; F.mo.to = 1.02f; Y(.78f); F.mo.to = 0; F.mw.to = .16f; arms.up = false; arms.t = tm; B.nod.to = 0; B.nod.v += 210; Y(.4f); have(P_MOUTH, lent_mouth); if (lent_mouth) { F.mw.to = .95f; F.mc.to = .48f; } arms_away();
    lids(.55f); TIMES(4) { B.lean.v += EACH(3.1f, -3.4f, 3.2f, -2.6f); Y(.085f); } lids(0); F.pr.to = .34f; see_you(); Y(.22f); BLINK(1, .07f) F.pr.to = STY_FACE_PUPIL; Y(.12f);   /* he shakes it off */
    END;
}
/* how each part comes in */
ACT(a_brows_in) {                                           /* they fall from the sky, one after the other, and he tries them out */
    BEGIN
    put(&F.bl, 7); put(&F.br, 7); F.bl.v = F.br.v = 0; see_to(-60, -330); Y(.7f); have(P_BROW, true);
    TIMES(2) { (fr.i ? &F.br : &F.bl)->to = .1f; Y(.24f); pulse[fr.i] = tm; B.nod.v += 130; Y(.3f); if (!fr.i) { see_to(60, -330); Y(.35f); } }
    see_to(-40, -300); F.bl.to = 1.1f; F.br.to = 0; Y(.4f); see_to(40, -300); F.bl.to = 0; F.br.to = 1.1f; Y(.4f); TIMES(3) { F.bl.to = fr.i % 2 ? 0 : .9f; F.br.to = fr.i % 2 ? .9f : 0; Y(.2f); }
    see_you(); brows(.8f); F.pr.to = .54f; B.nod.v -= 150; Y(.9f); calm();
    END;
}
ACT(a_mouth_in) {                                           /* a line draws itself from left to right, his eyes on its tip, and curls up into his first smile */
    BEGIN
    put(&F.mc, 0); put(&F.mo, 0); put(&F.mw, 0); put(&F.mx, -.95f); have(P_MOUTH, true); see(A(t_tip, 0, 0)); brows(.35f); Y(.35f);
    for (fr.i = 1; fr.i <= 36; fr.i++) { put(&F.mw, .95f * (fr.i / 36.0f)); put(&F.mx, -.95f + .95f * (fr.i / 36.0f)); Y(.03f); }
    Y(.25f); F.mc.to = F.mw.to = 1.05f; B.nod.v -= 90; Y(.5f); see_you(); F.mo.to = .35f; Y(.6f); talk = 1; Y(1.1f); hush(); Y(.5f); calm();
    END;
}
/* they flutter out, a little longer with every blink; he bats them and winks with them to show them off, and with the last wink they shrink away and stay away until his
   next show */
static void lash_brows(float d) { const float q = d * (STY_FACE_BROW_Y - (STY_FACE_BROW_Y_LASH)) / STY_FACE_BROW_LIFT; F.bl.x += q; F.br.x += q; }   /* his brows sit a little higher over lashes: no jump */
ACT(a_lash_in) {
    BEGIN
    put(&F.lk, 0); have(P_LASH, true); lash_brows(-1); see_you(); brows(.2f); Y(.3f); TIMES(3) { lids(1); Y(.13f); F.lk.to = EACH(.4f, .8f, 1.35f); lids(0); Y(.3f); } F.lk.to = 1; see_level(-260, 60); F.mc.to = 1; F.mw.to = .7f; F.mx.to = -.15f; Y(.7f);
    BLINK(4, .075f) see_you(); Y(.2f);
    TIMES(3) { fr.s = fr.i == 1 ? -1 : 1; B.lean.to = .07f * fr.s; B.nod.v += 50; F.lk.to = 1.35f; (fr.s > 0 ? &F.lidR : &F.lid)->to = 1; (fr.s > 0 ? &F.br : &F.bl)->to = -.2f; F.mx.to = .14f * fr.s; Y(.36f); F.lk.to = 1; lids(0); brows(.2f); Y(.3f); }
    B.lean.to = -.09f; B.nod.v += 60; F.lk.to = 1.5f; F.lid.to = 1; F.mx.to = -.14f; F.bl.to = -.2f; Y(.26f); F.lk.to = 0; Y(.42f); lash_brows(1); have(P_LASH, false); put(&F.lk, 1); F.lk.v = 0; B.lean.to = 0; F.lid.to = 0; F.mx.to = 0; brows(.9f); F.mw.to = .4f; F.mc.to = 0; F.mo.to = .12f; Y(.25f);
    see_to(-120, -320); Y(.5f); see_to(120, -320); Y(.5f); see_you(); brows(.3f); F.mc.to = 1; F.mw.to = 1; F.mo.to = 0; Y(.7f); calm();
    END;
}
ACT(a_nose_in) {                                            /* a little marble bounces round him, and lands in the middle of his face */
    BEGIN
    { const float x = rnd(-60, 60), vx = side() * 190; fr.b = drop1(x, past(-200), vx, 60, .225f * B.e.x, INKED, FREE); look = (aim){ t_marble, 0, 0, fr.b }; } brows(.5f); F.mo.to = .15f; F.mw.to = .4f; F.mc.to = 0; Y(2.6f); homing(fr.b); while (there(fr.b)) Y(.03f);
    see_level(0, 60); lids(.1f); brows(-.1f); F.mo.to = 0; Y(.7f); TIMES(3) { F.nk.v += 9; B.nod.v -= 70; Y(.2f); } see_you(); lids(0); brows(.4f); F.mc.to = F.mw.to = 1; Y(.8f); calm();
    END;
}
ACT(a_hair_in) {                                            /* it shoots up in three goes, he looks up at it and shakes it into place */
    BEGIN
    put(&B.hair, 0); B.hair.v = 0; have(P_HAIR, true); see_to(0, -330); brows(.5f); F.mw.to = .5f; F.mc.to = 0; Y(.6f); TIMES(3) { B.hair.to = EACH(.3f, .62f, 1); B.nod.v -= 70; B.shake.v += 150; Y(.3f); } F.mo.to = .3f; F.mw.to = .6f; see_to(-150, -330); Y(.5f); see_to(150, -330); Y(.5f);
    F.mo.to = 0; lids(1); TIMES(4) { { const float v = EACH(2.4f, -2.6f, 2.6f, -2.4f); B.lean.v += v; B.hair.v += v; } Y(.14f); } B.lean.to = 0; Y(.2f); see_you(); lids(0); F.mc.to = 1; F.mw.to = 1.1f; brows(.4f); B.nod.v -= 90; Y(.9f); calm();
    END;
}
ACT(a_hands_in) {                                           /* one looks in from below, he gets a fright, then there are two, and they clap */
    BEGIN
    EACH_HAND(H) { H->at = (aim){ 0 }; H->x.x = H->side * 100; H->y.x = past(290); H->x.v = H->y.v = 0; H->r.x = 0; } have(P_HAND, true); see_you(); send(&R, A(t_fix, 92, 92), -.1f, .9f, 0); Y(.8f); see(A(t_hand, 1, 0)); Y(.35f);
    B.ox.to = -14; brows(.9f); F.pr.to = .34f; F.mw.to = .35f; F.mo.to = .35f; F.mc.to = 0; Y(.45f);
    TIMES(2) { R.curl.to = 0; Y(.24f); R.curl.to = .9f; Y(.24f); } R.curl.to = 0; B.ox.to = 0; F.bl.to = .2f; F.br.to = .6f; F.pr.to = .45f; F.mo.to = 0; F.mw.to = .5f; F.mc.to = .3f; Y(.5f);
    send(&L, A(t_fix, -92, 92), -.1f, .9f, 0); Y(.5f); see(A(t_hand, -1, 0)); L.curl.to = 0; Y(.5f); see(A(t_hand, 1, 0)); Y(.35f);
    see_you(); F.mc.to = 1; F.mw.to = 1.1f; F.mo.to = .4f; brows(.5f); TIMES(4) { EACH_HAND(H) send(H, A(t_clap, H->side, 2.1f), -.18f, .05f, 0); Y(.16f); EACH_HAND(H) send(H, A(t_clap, H->side, .95f), -.18f, .05f, 0); Y(.15f); B.nod.v -= 90; }
    send(&R, A(t_at, 3.6f, .3f), .2f, 0, 0); send(&L, A(t_at, -3.6f, .3f), .2f, 0, 0); Y(1); away(&R); away(&L); F.mo.to = 0; Y(.5f); calm();
    END;
}
static void tie_to(float x, float y) { B.tx.to = x; B.ty.to = y; }
ACT(a_tie_in) {                                             /* it flies in like a butterfly, round his head, and sits down under his chin */
    BEGIN
    B.tx.x = past(230); B.ty.x = -120; B.tx.v = B.ty.v = 0; put(&B.flap, 1); have(P_TIE, true); tie_to(110, -110); see(A(t_tie_fly, 0, 0)); brows(.5f); F.mw.to = .5f; F.mo.to = .12f; F.mc.to = .2f; Y(.7f); tie_to(96, -215); Y(.55f); tie_to(-20, -262); Y(.55f);
    tie_to(-118, -180); Y(.6f); tie_to(-86, -66); Y(.5f); tie_to(40, -30); Y(.45f); tie_to(0, 0); Y(.75f);
    B.flap.to = 0; B.turn.v = 3.4f; B.nod.v += 90; Y(.5f); see(A(t_tie, 0, 0)); Y(.4f); see_you(); B.nod.to = -8; F.mc.to = F.mw.to = 1; F.mo.to = 0; F.bl.to = .5f; F.br.to = .2f; Y(.9f); B.nod.to = 0; calm();
    END;
}
/* with only his eyes */
ACT(a_bounce) { BEGIN see_you(); calm(); Y(.8f); if (!measure()) return -1; while (rides()) Y(.03f); calm(); Y(.4f); END; }   /* small, across the glass and off its edge (bounce.c) */
ACT(a_roll) { BEGIN see_you(); Y(.2f); roll(1); Y(1.75f); roll(-1); Y(1.75f); see_you(); BLINK(2, .11f) F.pr.to = .54f; Y(.6f); calm(); END; }
ACT(a_peek) {                                               /* out on one side, back in on the other, and he looks round the edge first */
    #define s fr.s
    BEGIN
    s = side(); see_to(s * 400, 0); Y(.5f); B.ox.to = past(s * 330); Y(1.1f); jump(&B.ox, past(-s * 330)); B.ox.v = 0; B.ox.to = past(-s * 172); see_you(); Y(1); see_to(s * 400, -30); Y(.45f); see_you(); Y(.35f); B.ox.to = past(-s * 330); Y(.7f); B.ox.to = 0; B.ox.v = s * 500;
    F.pr.to = .54f; brows(.6f); F.mc.to = 1; F.mw.to = 1.05f; F.mo.to = .3f; Y(1.4f); calm();
    END;
    #undef s
}
ACT(a_close) { BEGIN see_you(); F.pr.to = .4f; zoom = 1.9f; Y(.9f); see_to(-300, 40); Y(.7f); see_to(300, -40); Y(.7f); see_you(); F.pr.to = .56f; Y(.5f); BLINK(2, .14f) zoom = 1; B.nod.v -= 100; Y(.9f); calm(); END; }   /* right up to the glass, to look at you */
ACT(a_drowse) {
    BEGIN
    see_to(0, 160); TIMES(5) { { const float k = EACH(.45f, .3f, .62f, .5f, 1); lids(k); B.nod.to = k * 14; } Y(.6f); } Y(1.1f); B.nod.to = 0; B.nod.v = -260; lids(0); F.pr.to = .32f; brows(.8f); see_you(); Y(.5f); see_to(-250, 0); Y(.3f); see_to(250, 0); Y(.3f); see_you(); Y(.4f); calm();
    END;
}
/* with his brows, his mouth and his nose */
ACT(a_wiggle) {
    BEGIN
    see_you(); TIMES(10) { F.bl.to = fr.i % 2 ? -.15f : 1; F.br.to = fr.i % 2 ? 1 : -.15f; B.lean.to = fr.i % 2 ? .06f : -.06f; Y(big(.11f, .34f - fr.i * .03f)); } B.lean.to = 0; brows(1); F.pr.to = .54f; Y(.7f); calm();
    END;
}
ACT(a_gum) {                                                /* a bubble out of his mouth, and it bursts */
    BEGIN
    see(A(t_gum, 0, 0)); F.mw.to = .28f; F.mc.to = 0; F.mo.to = .1f; bubble.on = true; bubble.r = bubble.to = bubble.v = 0; bubble.c = pick(COLOURS); TIMES(3) { { const float k = EACH(16, 30, 46); B.nod.v -= 60; bubble.to = k; brows(k / 60); F.pr.to = .45f + k / 500; } Y(.55f); }
    Y(.35f); bubble.to = 54; Y(.22f); bubble.on = false; spray(B.ox.x, mouthY() + 28, 7, bubble.c); B.shake.v += 260; B.nod.v -= 220; lids(1); F.mo.to = 0; Y(.3f); lids(0); F.pr.to = .33f; brows(.9f); F.mw.to = .3f; F.mo.to = .3f; see_you(); Y(.8f);
    F.mc.to = 1; F.mw.to = 1.1f; F.mo.to = 0; brows(.3f); F.pr.to = .45f; Y(.8f); calm();
    END;
}
/* with his hands */
ACT(a_peekaboo) {
    BEGIN
    see_you(); EACH_HAND(H) send(H, A(t_at, H->side * 1.2f, .35f), .02f, .05f, 0); Y(.42f); lids(1); F.mw.to = .6f; F.mc.to = .4f; Y(.8f); R.at = A(t_at, 2.9f, .9f); F.lidR.to = 0; F.br.to = .5f; see_to(250, 0); Y(.5f); see_you(); Y(.45f); R.at = A(t_at, 1.2f, .35f); Y(.2f); F.lidR.to = 1; Y(.7f);
    send(&R, A(t_at, 3.7f, .1f), .25f, 0, 0); send(&L, A(t_at, -3.7f, .1f), .25f, 0, 0); lids(0); brows(.9f); F.pr.to = .55f; F.mc.to = 1; F.mw.to = 1.15f; F.mo.to = .5f; B.nod.v -= 240; Y(1.3f); away(&R); away(&L); F.mo.to = 0; Y(.5f); calm();
    END;
}
/* three go from hand to hand over his head; with his hat on there is no room for that, so he keeps two going on either side */
ACT(a_juggle) {
    BEGIN
    {
        const bool four = on(P_HAT); int c[COLOURS] = { 0, 1, 2, 3, 4 }; for (int i = COLOURS - 1; i > 0; i--) { const int j = pick(i + 1), w = c[i]; c[i] = c[j]; c[j] = w; }
        zoom = four ? .84f : .8f; see_you(); brows(.3f); F.mc.to = .8f; F.mw.to = .9f; juggle.J = &JUG[four]; juggle.t = -1.25f; juggle.end = 2 * NEVER; juggle.n = JUG[four].n;
        for (int i = 0; i < juggle.n; i++) { juggle.b[i] = drop1(0, 400, 0, 0, 12, c[i], JUGGLED); juggle.b[i]->i = (int8_t)i; }
    }
    EACH_HAND(H) { H->at = A(t_jug, H->side, 0); H->r.to = .16f * H->side; H->curl.to = .3f; H->point.to = 0; H->tight = .01f; } loose = true; Y(1.15f);
    see(A(t_highest, 0, 0)); F.mw.to = .5f; F.mc.to = .2f; F.mo.to = .08f; brows(.5f); Y(3.6f); F.mc.to = F.mw.to = .9f; F.mo.to = 0; Y(3.2f);
    juggle.end = ceilf(juggle.t / (juggle.J->beat / 2)); while (juggle.t < juggle.end * juggle.J->beat / 2 + juggle.J->fly + juggle.J->beat) Y(.03f);   /* the last ones land in his hands */
    see_you(); F.mc.to = 1; F.mw.to = 1.15f; F.mo.to = .4f; brows(.7f); F.pr.to = .52f; B.nod.to = 7; Y(.5f); B.nod.to = 0; Y(.7f); EACH_HAND(H) { H->tight = 0; away(H); } Y(.7f); juggle.J = NULL; sweep(JUGGLED); loose = false; zoom = 1; F.mo.to = 0; Y(.4f); calm();
    END;
}
ACT(a_knock) {                                              /* he raps on the glass, then lays his hand on it */
    BEGIN
    see_you(); send(&R, A(t_fix, 96, 92), 0, 1, 0); R.k.to = 1.45f; Y(.6f); TIMES(3) { R.k.v = 13; Y(.1f); B.shake.v += 330; Y(.16f); } F.bl.to = .7f; F.br.to = .2f; F.mw.to = .5f; Y(.6f); send(&R, A(t_fix, 102, 92), -.05f, 0, 0); R.k.to = 1.6f; zoom = 1.08f;
    F.pr.to = .55f; brows(.6f); F.mo.to = .2f; Y(1.1f); R.r.v += 5; Y(.35f); R.r.v -= 9; Y(.7f); R.k.to = 1; zoom = 1; away(&R); F.mo.to = 0; F.mc.to = F.mw.to = 1; Y(.7f); calm();
    END;
}
/* with his bow tie */
ACT(a_propel) {                                             /* it turns into a propeller, carries him out at the top, and he drops back in */
    BEGIN
    see(A(t_tie, 0, 40)); brows(.3f); F.mw.to = .4f; F.mc.to = 0; for (fr.i = 1; fr.i <= 12; fr.i++) { spin = fr.i * 2.4f; Y(.08f); } brows(.9f); F.pr.to = .34f; F.mo.to = .4f; F.mw.to = .4f; see_to(0, 300); loose = true; EACH_HAND(H) send(H, A(t_flutter, H->side, 0), .3f, 0, 0);
    B.oy.to = -26; Y(.8f); B.oy.to = past(-400); Y(1.3f); spin = 0; EACH_HAND(H) { H->at = (aim){ 0 }; H->y.x = past(290); H->y.v = 0; } loose = false;
    Y(.6f); jump(&B.oy, past(-360)); B.oy.v = 0; B.oy.to = 0; Y(.34f); B.shake.v += 380; if (hat.is == H_HEAD) hat.vy -= 700; lids(1); F.mo.to = 0; Y(.3f); lids(0); F.mw.to = .7f; F.mc.to = -.4f; roll(1.2f); Y(1.3f); see_you(); BLINK(2, .11f) F.mc.to = F.mw.to = 1; Y(.5f); calm();
    END;
}
ACT(a_rise) {
    BEGIN
    put(&B.oy, past(330)); calm(); see_to(0, 0); Y(.3f); B.oy.to = past(158) - B.eye.to; Y(.9f); see_to(-300, 60); Y(.75f); see_to(300, 60); Y(.75f); see_you(); brows(.5f); Y(.55f); B.oy.to = past(330); Y(.55f); B.oy.to = 0; brows(.3f); F.mc.to = F.mw.to = 1; Y(1); calm();
    END;
}
ACT(a_hello) {
    BEGIN
    see_you(); brows(.5f); F.pr.to = .52f; B.nod.v -= 110; Y(.5f); brows(.25f); F.mc.to = 1; F.mw.to = 1.05f; F.mo.to = .2f; send(&R, ears() ? A(t_cup, 2.2f, 0) : A(t_at, 3.75f, .1f), .12f, 0, 0); Y(.5f); wave = true; Y(1.7f); wave = false; talk = 1; Y(.7f); hush();
    F.mc.to = 1; F.mw.to = 1.05f; F.mo.to = 0; away(&R); Y(.9f); calm();
    END;
}
ACT(a_chat) {
    #define H fr.who
    #define O (fr.who == &R ? &L : &R)
    BEGIN
    H = pick(2) ? &L : &R; see_you(); brows(.15f); Y(.3f); talk = 1; send(H, A(t_chest, H->side * 3.3f, .4f), .5f, .05f, 0); Y(1.1f); send(H, A(t_chest, H->side * 3.7f, -.35f), .75f, 0, 0); Y(.8f);
    if (style.random() < .6f) { send(O, A(t_chest, O->side * 3.5f, .1f), .65f, 0, 0); Y(.9f); away(O); } hush(); see_to(H->side * -260, -170); F.mx.to = -.35f * H->side; F.mc.to = .1f; F.mw.to = .4f; F.br.to = .45f; F.bl.to = -.05f; send(H, A(t_at, H->side * 1.9f, 2.9f), -.35f, .75f, 1); Y(1.2f);
    see_you(); F.mx.to = 0; brows(.55f); F.pr.to = .55f; B.nod.v -= 120; send(H, A(t_at, H->side * 3.3f, -.5f), .05f, .85f, 1); talk = 1; Y(1.5f); hush(); away(H); Y(.15f);
    F.mc.to = 1; F.mw.to = 1.15f; F.mo.to = .45f; brows(.3f); F.pr.to = .42f; TIMES(4) { B.nod.v -= 130; Y(.21f); } F.mo.to = 0; Y(.7f); calm();
    END;
    #undef O
    #undef H
}
ACT(a_phones_on) {                                          /* both hands bring the headphones up from below, over his head, and down onto it */
    BEGIN
    have(P_PHONES, true); if (hat.is == H_HEAD) { see_to(0, -400); B.nod.to = 12; Y(.3f); B.nod.to = 0; B.nod.v = -500; hat.is = H_AIR; hat_v(0, -1180, TAU / 2.4f); Y(.25f); }   /* his cap goes up high, he puts them on meanwhile, and it comes down on top */
    see_to(0, 200); F.br.to = .35f; Y(.35f); EACH_HAND(H) { H->x.x = H->side * 122; H->y.x = 300; H->x.v = H->y.v = 0; } phones = PH_HAND; EACH_HAND(H) send(H, A(t_grip, H->side, -1.15f), .1f, 1, 0);
    see(A(t_phones, 0, 0)); brows(.5f); F.mc.to = F.mw.to = 1; Y(.95f); EACH_HAND(H) send(H, A(t_grip, H->side, 0), .1f, 1, 0); Y(.42f); phones = PH_ON; B.nod.v += 150; lids(1); Y(.16f); EACH_HAND(H) H->curl.to = 0; Y(.1f); lids(0); brows(.2f); see_you(); Y(.35f); away(&R); away(&L);
    if (hat.is == H_AIR) { see(A(t_hat, 0, 0)); while (hat.is == H_AIR) Y(.02f); BLINK(1, .11f) see_you(); F.mc.to = 1; F.mw.to = 1.1f; brows(.4f); } Y(.8f); calm();
    END;
}
ACT(a_hat_on) {
    BEGIN
    have(P_HAT, true); see(A(t_hand, 1, -40)); F.br.to = .35f; send(&R, A(t_fix, 118, 285), -.15f, 1, 0); Y(.3f); hat.x = 118 - RIM * B.e.x; hat.y = 285; hat.r = 0; R.x.x = 118; R.y.x = 285; R.x.v = R.y.v = 0; grab(&R); hat.off[0] = -RIM * B.e.x; hat.off[1] = -.05f * B.e.x; hat.off[2] = 0;
    send(&R, A(t_at, 3.1f, 4.45f), .1f, 1, 0); see(A(t_hat, 0, -20)); Y(1); brows(.5f); F.mc.to = F.mw.to = 1; F.pr.to = .54f; send(&R, A(t_at, 3.1f, 4.1f), -.14f, 1, 0); Y(.45f); send(&R, A(t_at, 3.1f, 4.45f), .1f, 1, 0); Y(.55f); send(&R, A(t_at, 4.3f, .6f), .5f, 1, 0); Y(.3f);
    see_to(0, -400); send(&R, A(t_seat, 1, .95f), 0, 1, 0); Y(.62f); hat.over = true; send(&R, A(t_seat, 1, 0), 0, 1, 0); Y(.26f); wear(); B.nod.v += 170; lids(1); Y(.2f); R.curl.to = 0; Y(.1f);
    lids(0); brows(.2f); see_you(); send(&R, A(t_brim, 1, 0), -.12f, .6f, 0); Y(.3f); TIMES(3) { { const float q = EACH(-.13f, .1f, -.07f); hat.tilt = q; R.r.v += q * 30; } Y(.24f); } away(&R); F.mc.to = 1; F.mw.to = 1.05f; { const int k = pick(3); hat.tilt = k == 0 ? -.08f : k == 1 ? .06f : 0; } Y(1); calm();
    END;
}
ACT(a_toss) {
    BEGIN
    see(A(t_hat, 0, 0)); brows(.4f); send(&R, A(t_brim, 1, 0), -.12f, .35f, 0); Y(.6f); R.curl.to = 1; Y(.14f); grab(&R); send(&R, A(t_at, 4.2f, .4f), .45f, 1, 0); Y(.3f); send(&R, A(t_at, 3.1f, 3.9f), .05f, 1, 0); Y(.45f); send(&R, A(t_at, 3.1f, 4.9f), .05f, 1, 0); F.mw.to = .4f; F.mc.to = 0; Y(.4f);
    send(&R, A(t_at, 3.1f, -.6f), 0, .3f, 0); Y(.13f); hat.is = H_AIR; hat.by = NULL; { float q[3]; seat(q); const float v = 850, T = (v + sqrtf(big(0, v * v - 2 * PULL * (hat.y - q[1])))) / PULL; hat_v((q[0] - hat.x) / T, -v, (-TAU - hat.r) / T); }
    F.mw.to = .3f; F.mo.to = .3f; F.pr.to = .4f; brows(.6f); Y(.3f); away(&R); while (hat.is == H_AIR) Y(.02f);
    lids(1); F.mo.to = 0; Y(.18f); lids(0); F.mc.to = 1; F.mw.to = 1.15f; F.mo.to = .3f; brows(.3f); F.pr.to = .45f; see_you(); Y(1.1f); calm();
    END;
}
ACT(a_sneeze) {
    BEGIN
    fr.off = on(P_NOSE) && style.random() < .7f; see_level(0, 60); F.mw.to = .35f; F.mc.to = -.2f; brows(.1f); Y(.5f); F.nk.to = 1.5f;
    TIMES(2) { { const float k = EACH(.3f, .6f); F.mo.to = k * .6f; F.mw.to = .5f; brows(k); F.tilt.to = .5f; B.nod.to = -9 * k - 3; } Y(.42f); F.mo.to = EACH(.3f, .6f) * .3f; Y(.2f); } B.nod.to = -14; lids(1); F.mo.to = .55f; brows(.9f); Y(.5f);
    B.nod.to = 0; B.nod.v = 520; F.nk.to = 1; fr.b = NULL; if (fr.off) { float o[2]; noseAt(o); have(P_NOSE, false); fr.b = drop1(o[0], o[1], side() * 260, 330, .225f * B.e.x, INKED, FREE); } lids(1); F.mo.to = .12f; F.mw.to = .55f; brows(-.3f); F.tilt.to = -.5f;
    if (hat.is == H_HEAD) {
        hat.is = H_AIR; hat_v(0, -small(330, sqrtf(2 * PULL * big(10, hat.y + 174 - STY_CLOTHES_HAT_HIGH * B.e.x))), .15f); put(&B.low, 1); while (hat.is == H_AIR) Y(.02f); B.nod.v += 80;
        lids(0); F.mo.to = .22f; F.mw.to = .25f; F.mc.to = 0; brows(-.5f); F.tilt.to = 0; see_you(); Y(1.1f); send(&L, A(t_hat_pull, 0, 0), -.12f, .9f, 1); Y(.7f); B.low.to = .42f; brows(.2f); L.y.v -= 160; see_to(0, -400); Y(.55f); B.low.to = 0; L.y.v -= 160; B.nod.v -= 60; Y(.5f); away(&L); see_you();
    } else { Y(.5f); lids(0); F.mo.to = .1f; F.mw.to = .3f; brows(.3f); F.tilt.to = 0; Y(.7f); }
    if (fr.b) { look = (aim){ t_marble, 0, 0, fr.b }; brows(.7f); F.mw.to = .35f; F.mo.to = .25f; F.mc.to = 0; Y(1.7f); homing(fr.b); while (there(fr.b)) Y(.03f); F.mo.to = 0; BLINK(1, .11f) see_you(); }   /* his nose flew off, and comes back */
    F.mc.to = 1; F.mw.to = .95f; F.mo.to = 0; brows(.35f); Y(1.2f); calm();
    END;
}
ACT(a_marble) {
    BEGIN
    marble_in(); see(A(t_ball, 0, 0)); brows(.45f); F.pr.to = .54f; F.mw.to = .3f; F.mo.to = .16f; F.mc.to = 0; fr.n = 0; while (ball.on) { if (ball.n > fr.n) { fr.n = ball.n; lids(1); Y(.12f); lids(0); } Y(.03f); }
    see_you(); F.mo.to = 0; F.bl.to = -.2f; F.br.to = .6f; F.mw.to = .5f; F.mx.to = .15f; F.mc.to = .1f; Y(.8f); F.mx.to = 0; F.mc.to = 1; F.mw.to = 1.1f; brows(.3f); Y(1); calm();
    END;
}
ACT(a_tie) {                                                /* he takes it by both ends and it goes where his hands go, this way, that way and straight */
    BEGIN
    see(A(t_tie, 0, 0)); B.nod.to = 5; F.mc.to = 0; F.mw.to = .5f; EACH_HAND(H) send(H, A(t_tie_end, H->side, 0), -.75f, .35f, 0); Y(.7f); EACH_HAND(H) H->curl.to = .8f; Y(.2f);
    TIMES(4) { B.turn.to = EACH(.34f, -.3f, .16f, -.07f); B.tx.to = EACH(5, -6, 3, -1); Y(.4f); } B.turn.to = B.tx.to = 0; Y(.35f); B.nod.to = -7; see_to(-220, -60); brows(.45f); F.mc.to = .5f; F.mw.to = .7f; EACH_HAND(H) H->curl.to = .2f; Y(.8f);
    away(&R); away(&L); B.nod.to = 0; see_you(); F.mc.to = F.mw.to = 1; F.lidR.to = 1; Y(.45f); F.lidR.to = 0; Y(.6f); calm();
    END;
}
/* he feels his way along a wall that nobody sees, pushes it, and it doesn't give. A hand comes off the glass, goes to its place, and stops there dead: that makes the wall */
ACT(a_mime) {
    static const struct { int8_t s; int16_t x, y; float r; } AT[14] = { { 1, 98, 62, .06f }, { -1, -98, 62, .06f }, { 1, 106, -34, .1f }, { -1, -106, -34, .1f }, { 1, 72, -104, -.1f }, { -1, -72, -104, -.1f }, { 1, 112, 12, .12f }, { -1, -84, 40, 0 }, { -1, -112, 12, .12f }, { 1, 84, 40, 0 }, { 1, 88, 74, 0 }, { -1, -88, 74, 0 } };
    #define H fr.who
    BEGIN
    see_you(); brows(.25f); F.mw.to = .45f; F.mc.to = 0; Y(.3f);
    for (fr.n = 0; fr.n < 12; fr.n++) {
        if (fr.n == 1) { brows(.8f); F.pr.to = .36f; F.mw.to = .32f; F.mo.to = .2f; see_you(); Y(.5f); }
        if (fr.n == 2) { brows(.3f); F.mo.to = 0; F.pr.to = STY_FACE_PUPIL; see_you(); Y(.3f); }
        if (fr.n == 6) { see_you(); F.mw.to = .5f; F.mc.to = -.35f; F.bl.to = -.1f; F.br.to = .5f; Y(.6f); }
        if (fr.n >= 6) B.ox.to = fr.n < 8 ? 20 : fr.n < 10 ? -20 : 0;   /* along it, one way and the other */
        H = AT[fr.n].s > 0 ? &R : &L; H->k.to = .92f; H->curl.to = .3f; Y(.1f); send(H, A(t_fix, AT[fr.n].x, AT[fr.n].y), AT[fr.n].r, .3f, 0); see(A(t_hand, AT[fr.n].s, 0)); Y(.36f); H->curl.to = 0; H->k.to = 1.32f; H->k.v = 9; Y(.13f); H->x.v = H->y.v = 0; B.nod.v -= 40; Y(.16f);
    }
    see_you(); brows(.22f); F.tilt.to = -.95f; F.pr.to = .36f; F.mw.to = .5f; F.mc.to = -.75f; F.mo.to = 0; EACH_HAND(Q) Q->k.to = 1.62f; zoom = 1.12f; TIMES(9) { B.shake.v += 70; B.nod.v += fr.i % 2 ? 30 : -30; Y(.11f); }
    zoom = 1; EACH_HAND(Q) Q->k.to = 1.2f; lids(1); F.mo.to = .2f; F.mw.to = .4f; F.mc.to = 0; F.tilt.to = 0; brows(.2f); B.nod.to = 8; Y(.5f);   /* he pushes, and gives up */
    B.nod.to = 0; lids(0); F.mo.to = 0; F.mw.to = 1.05f; F.mc.to = 1; brows(.5f); see_you(); EACH_HAND(Q) { Q->k.to = 1; away(Q); } Y(1); calm();
    END;
    #undef H
}
ACT(a_music) {
    BEGIN
    beatLen = .52f; see_level(0, 90); F.mc.to = .9f; F.mw.to = .8f; brows(.15f); send(&R, A(t_cup, 1.8f, 0), -.12f, 0, 0); Y(.4f); beat = true; Y(3.4f); lids(1); F.mw.to = 1; Y(1.6f); beat = false; B.lean.to = 0; B.nod.to = 0; away(&R); lids(0); see_you(); Y(.5f); calm();
    END;
}
ACT(a_dance) {                                              /* both hands up, faster and faster */
    BEGIN
    see_you(); F.mc.to = 1; F.mw.to = 1.1f; F.mo.to = .3f; brows(.4f); beat = true; EACH_HAND(H) send(H, A(t_dance, H->side, 0), .15f, 0, 0); TIMES(4) { beatLen = EACH(.5f, .42f, .34f, .3f); Y(beatLen * 5); }
    beat = false; beatLen = .52f; B.lean.to = 0; if (hat.is == H_HEAD) hat.vy -= 500; lids(1); Y(.4f); lids(0); away(&R); away(&L); Y(.6f); calm();
    END;
}
ACT(a_finish) {                                             /* the end: the dance runs away with him, he holds his breath, and everything he has bursts into marbles */
    BEGIN
    see_you(); F.mc.to = 1; F.mw.to = 1.15f; F.mo.to = .4f; brows(.5f); beat = true; EACH_HAND(H) send(H, A(t_dance, H->side, 1), .2f, 0, 0); TIMES(4) { beatLen = EACH(.46f, .38f, .3f, .24f); Y(beatLen * 4); } roll(1.4f); if (on(P_TIE)) spin = 16;
    TIMES(4) { beatLen = EACH(.2f, .17f, .15f, .13f); B.shake.v += 160; zoom += .02f; Y(beatLen * 5); }
    beat = false; beatLen = .52f; spin = 0; B.lean.to = 0; see_you(); startled(); F.pr.to = .3f; if (hat.is == H_HEAD) hat.vy -= 450; Y(.8f); zoom = .84f; lids(1); F.mw.to = .5f; F.mo.to = 0; F.mc.to = -.5f; F.tilt.to = -.5f; brows(-.2f); TIMES(5) { B.shake.v += 110 + 40 * fr.i; Y(.11f); }
    burst(); zoom = 1; B.e.v = 260; B.shake.v = 900; calm(); lids(1); Y(.22f); lids(0); F.pr.to = .32f; fr.b = balls ? &slot[order[pick(balls)]] : NULL; see(A(t_last, 0, 0)); TIMES(7) { Y(1.25f); fr.b = balls ? &slot[order[pick(balls)]] : NULL; if (fr.i == 1) F.pr.to = STY_FACE_PUPIL; }
    for (int i = 0; i < balls; i++) if (slot[order[i]].is == FREE) slot[order[i]].is = OUT;
    Y(.3f); fr.b = NULL; for (int i = 0; i < balls; i++) if (!fr.b || slot[order[i]].y < fr.b->y) fr.b = &slot[order[i]];
    while (balls) Y(.05f); see_to(0, 260); Y(.8f); see_to(-200, 0); Y(.5f); see_to(200, 0); Y(.5f); see_you(); BLINK(2, .11f) Y(.8f); calm();
    END;
}
ACT(a_yawn) {
    BEGIN
    F.mw.to = .5f; brows(-.1f); see_to(0, 150); Y(.7f); B.nod.to = -10; lids(1); F.mw.to = .55f; F.mo.to = .62f; F.mc.to = 0; brows(.7f); Y(.35f); if (on(P_MOUTH)) send(&L, A(t_at, -.12f, on(P_NOSE) ? 2.35f : 2), -1.15f, 1, 0); Y(1.35f); B.nod.to = 0; F.mo.to = 0; F.mw.to = .5f; lids(0); brows(-.1f); away(&L); Y(.8f);
    lids(1); B.nod.to = 12; B.lean.to = .1f; Y(1.7f); B.nod.to = 0; B.nod.v = -170; B.lean.to = 0; lids(0); brows(.6f); F.pr.to = .38f; F.mw.to = .3f; F.mo.to = .1f; see_you(); Y(.7f); calm(); Y(.4f);
    END;
}
ACT(a_angry) {
    BEGIN
    see_level(150, 10); F.bl.to = .3f; F.br.to = -.1f; F.mw.to = .5f; F.mc.to = 0; Y(.7f); see_you(); brows(.22f); F.tilt.to = -.95f; F.pr.to = .36f; F.mw.to = .6f; F.mc.to = -.75f; F.mo.to = 0; B.nod.to = 5; B.nod.v += 90; Y(1.1f); TIMES(4) { B.lean.v += fr.i % 2 ? -2.2f : 2.2f; Y(.13f); }
    Y(.8f); F.mo.to = .16f; F.mw.to = .7f; Y(.35f); F.mo.to = 0; F.mw.to = .6f; Y(.8f);
    see_level(-170, -40); F.tilt.to = -.3f; F.br.to = .4f; F.mw.to = .45f; F.mc.to = -.2f; B.nod.to = 0; Y(.8f); see_you(); F.tilt.to = 0; brows(.3f); F.pr.to = STY_FACE_PUPIL; F.mw.to = F.mc.to = 1; Y(1.1f); calm();
    END;
}
ACT(a_surprise) {
    BEGIN
    see_level(-200, 30); Y(.7f); see_you(); startled(); B.nod.v -= 330; if (hat.is == H_HEAD) hat.vy -= 520; send(&R, A(t_startled, 1, 0), .3f, 0, 0); send(&L, A(t_startled, -1, 0), .3f, 0, 0); Y(1.7f); lids(1); Y(.13f); lids(0); Y(.7f); away(&R); away(&L);
    brows(.3f); F.tilt.to = 0; F.pr.to = STY_FACE_PUPIL; F.mo.to = 0; F.mw.to = F.mc.to = 1; B.nod.v += 60; Y(1.2f); calm();
    END;
}
ACT(a_rest) {                                               /* a breath between two bits, shorter every time */
    #define k fr.s
    BEGIN
    k = 1 - .068f * LV_MIN(stage, 10); see_free(); calm(); if (on(P_PHONES)) { beatLen = .52f; beat = true; } Y(rnd(2, 3.4f) * k); if (style.random() < .5f * k) { F.mw.to = .35f; F.mx.to = side() * .3f; F.mc.to = .2f; Y(1.2f); calm(); } Y(rnd(.4f, 1) * k); if (beat) { beat = false; B.lean.to = 0; B.nod.to = 0; }
    END;
    #undef k
}
static float (*const ACTS[ACTS_N])(void) = { [RISE] = a_rise, [BROWS_IN] = a_brows_in, [MOUTH_IN] = a_mouth_in, [LASH_IN] = a_lash_in, [NOSE_IN] = a_nose_in, [HAIR_IN] = a_hair_in, [HANDS_IN] = a_hands_in, [TIE_IN] = a_tie_in, [HAT_ON] = a_hat_on, [PHONES_ON] = a_phones_on, [FINISH] = a_finish, [REST] = a_rest,
    [WAKE_SHORT] = a_wake_short, [WAKE_LONG] = a_wake_long, [ROLL] = a_roll, [PEEK] = a_peek, [CLOSE] = a_close, [DROWSE] = a_drowse, [MARBLE] = a_marble, [WIGGLE] = a_wiggle, [ANGRY] = a_angry, [SURPRISE] = a_surprise, [CHAT] = a_chat, [GUM] = a_gum, [YAWN] = a_yawn,
    [SNEEZE] = a_sneeze, [HELLO] = a_hello, [PEEKABOO] = a_peekaboo, [JUGGLE] = a_juggle, [MIME] = a_mime, [KNOCK] = a_knock, [TIE] = a_tie, [PROPEL] = a_propel, [LIFT] = a_lift, [TOSS] = a_toss, [MAGIC] = a_magic, [MUSIC] = a_music, [DANCE] = a_dance, [BOUNCE] = a_bounce };

/* ---------------- which act comes next ---------------- */
static void rebase(void) {                                  /* the clock starts again from 0 between two acts, so that a float is exact however long he plays */
    if (tm < 60) return; const float t = tm; tm = 0; lipsAt -= t; wanderAt -= t; blinkAt -= t; sylAt = big(sylAt - t, -99); touched = -99; for (int i = 0; i < 2; i++) pulse[i] = big(pulse[i] - t, -99);
}
static void start(int act) { rebase(); now = act; memset(&fr, 0, sizeof fr); playing = true; wait = 0; }
static bool is_recent(int act) { for (int i = 0; i < recents; i++) if (recent[i] == act) return true; return false; }
static int choose(void) {                                   /* the first bit after a part came in is one with that part; then any, but none of the last four */
    uint8_t all[BITS_N], fresh[BITS_N], mine[BITS_N]; int a = 0, f = 0, m = 0;
    for (int i = 0; i < BITS_N; i++) {
        const int act = BITS[i].act, need = BITS[i].needs; if ((need != P_EYES && !on(need)) || (BITS[i].until != P_NONE && on(BITS[i].until))) continue;
        all[a++] = (uint8_t)act; if (is_recent(act)) continue; fresh[f++] = (uint8_t)act; if (need == STAGES[stage].part) mine[m++] = (uint8_t)act;
    }
    const uint8_t *from = f ? fresh : all; int n = f ? f : a; if (m && (beats == STAGES[stage].beats || style.random() < .4f)) { from = mine; n = m; }
    const int act = from[pick(n)]; if (recents == 4) memmove(recent, recent + 1, 3 * sizeof recent[0]); else recents++; recent[recents - 1] = act; return act;
}
/* his looks over three shows: first the cap and the headphones, then
   the headphones before the cap, then the cap with nothing on his ears */
static void dress_up(void) { int a = 0; outfit = (outfit + 1) % 3; while (STAGES[a].part != P_HAT && STAGES[a].part != P_PHONES) a++; if ((STAGES[a].part == P_PHONES) != (outfit == 1)) { __typeof__(STAGES[0]) t = STAGES[a]; STAGES[a] = STAGES[a + 1]; STAGES[a + 1] = t; }; }
static void next(void) {
    if (rides()) return;
    if (stage == LAST) { rounds++; dress_up(); clean(); stage = 0; beats = STAGES[0].beats; start(REST); return; }
    if (told >= STY_BOUNCE_EACH_S && style.pic) { told = 0; start(BOUNCE); return; }   /* some of his story, then across the glass, and on with it */
    for (int i = 1; i <= stage; i++) if (STAGES[i].part != P_LASH && can(STAGES[i].part) && !on(STAGES[i].part)) { start(STAGES[i].act); return; }   /* he was stopped while it came in, or it has just been allowed */
    if (now != REST && beats) { start(REST); return; }
    if (beats) { const int n = choose(); beats--; if (stage > 7 && n != MARBLE && n != JUGGLE && n != PROPEL && n != MAGIC && n != TOSS && style.random() < .45f) marble_in(); start(n); return; }   /* near the end a marble comes down on him in the middle of it all */
    do stage++; while (stage < LAST && !can(STAGES[stage].part)); beats = STAGES[stage].beats; start(stage < LAST && on(STAGES[stage].part) ? REST : STAGES[stage].act);   /* what he has on already needs no entrance: its bits come all the same */
}
static void drop(void) {                                    /* whatever he does ends now */
    awake(); if (rides()) bounce_end(); playing = false; see_you(); if (stage == LAST) { clean(); stage = 0; beats = STAGES[0].beats; } zoom = 1; spin = 0; if (juggle.J) { for (int i = 0; i < juggle.n; i++) juggle.b[i]->vy = 0; juggle.J = NULL; } R.tight = L.tight = 0; loose = false; bubble.on = false; beatLen = .52f;
    for (int i = 0; i < balls; i++) slot[order[i]].is = OUT;
    B.ox.to = B.tx.to = B.ty.to = B.flap.to = B.turn.to = 0; F.lk.to = F.nk.to = B.hair.to = 1; have(P_LASH, own >> P_LASH & 1); R.k.to = L.k.to = 1; if (phones == PH_HAND) phones = PH_ON; else if (phones == PH_GONE) have(P_PHONES, false); talk = 0; beat = wave = false; away(&R); away(&L); B.nod.to = B.lean.to = B.low.to = 0; B.oy.to = 0; if (!ball.n) ball.on = false;
    if (hat.is == H_HAND) { if (on(P_HAT)) wear(); else hat.is = H_GONE; hat.by = NULL; } calm();
}
/* into the bounce: he stands still from there on, or his outline would not fit, and only his face moves */
static void stands(void) { spring *const s[] = { &B.ox, &B.oy, &B.nod, &B.lean, &B.low, &B.shake, &B.tx, &B.ty, &B.flap, &B.turn }; for (int i = 0; i < 10; i++) s[i]->x = s[i]->to = s[i]->v = 0; if (hat.is == H_HEAD) { float q[3]; seat(q); hat.x = q[0]; hat.y = q[1]; hat.r = q[2]; hat_v(0, 0, 0); } }
static void still(void) { fit(); spring *const s[] = { &B.e, &B.eye, &B.neck, &B.tie, &B.oy, &B.ox, &B.tx, &B.ty, &B.flap, &B.turn }; for (int i = 0; i < 10; i++) { s[i]->x = s[i]->to; s[i]->v = 0; } if (on(P_HAT)) { float q[3]; hat.is = H_HEAD; hat.by = NULL; hat_v(0, 0, 0); seat(q); hat.x = q[0]; hat.y = q[1]; hat.r = q[2]; } }

/* ---------------- one step of time ---------------- */
static bool off(marble *b, float nx, float ny, float k) { const float v = b->vx * nx + b->vy * ny; if (v < 0) { b->vx -= (1 + k) * v * nx; b->vy -= (1 + k) * v * ny; } return v < -30; }
static void roam(float dt) {                                /* the marbles that are not on his head */
    const float e = B.e.x, y = eyeY();
    for (int j = 0; j < balls; j++) {
        marble *b = &slot[order[j]]; if (b->is == JUGGLED) continue;
        if (b->is == HOME) { float p[2]; b->t += dt; const float k = one(b->t / .55f); noseAt(p); b->x = b->from[0] + (p[0] - b->from[0]) * k; b->y = b->from[1] + (p[1] - b->from[1]) * k - 120 * k * (1 - k); if (k >= 1) { b->is = GONE; nose_back(); } continue; }
        b->vy += (b->is == OUT ? 900 : 420) * dt; b->x += b->vx * dt; b->y += b->vy * dt; if (b->is == OUT) { if (b->y > past(230)) b->is = GONE; continue; }
        const float d = hypotf(b->x, b->y), rim = past(180) - b->r; if (d > rim) { const float nx = -b->x / d, ny = -b->y / d; b->x = -nx * rim; b->y = -ny * rim; off(b, nx, ny, .97f); }
        for (int i = 0; i < 2; i++) {
            float p[2]; turn((i ? 1 : -1) * STY_FACE_APART * e, y, p); const float D = hypotf(b->x - p[0], b->y - p[1]); if (D >= e + b->r || D <= 1) continue;
            const float nx = (b->x - p[0]) / D, ny = (b->y - p[1]) / D; b->x = p[0] + nx * (e + b->r); b->y = p[1] + ny * (e + b->r); if (off(b, nx, ny, .95f) && tm - pulse[i] > .8f) { pulse[i] = tm; B.nod.v -= ny * 50; }
        }
    }
    for (int i = 0; i < balls; i++) for (int j = i + 1; j < balls; j++) {
        marble *a = &slot[order[i]], *b = &slot[order[j]]; if (a->is != FREE || b->is != FREE) continue; const float dx = b->x - a->x, dy = b->y - a->y, d = hypotf(dx, dy), g = a->r + b->r - d; if (g <= 0 || d < .01f) continue;
        const float nx = dx / d, ny = dy / d, v = (b->vx - a->vx) * nx + (b->vy - a->vy) * ny; a->x -= nx * g / 2; a->y -= ny * g / 2; b->x += nx * g / 2; b->y += ny * g / 2; if (v < 0) { a->vx += v * nx; a->vy += v * ny; b->vx -= v * nx; b->vy -= v * ny; }
    }
    sweep(GONE);
}
static void head_spring(float *x, float *v, float to, float w, float z, float dt) { *v += ((to - *x) * w * w - 2 * z * w * *v) * dt; *x += *v * dt; }
/* On his way across the glass: every touch of the edge startles him, and in between, once each and in any order, he winks at you, yawns and blows a bubble of gum, which bursts by itself or at the edge.
   What needs room or his hands stays at full size. His outline is taken anew as long as his face moves (show_step), so what sticks out touches the edge and is never cut. */
enum { WINKS, YAWNS, BLOWS, PASSES };
static struct { uint8_t does[PASSES], n, at; bool on; float t, w; } pass;   /* which are left from at on; on: one is under way; t: since the last touch, or since he set out; w: that of the step before */
static void pass_begin(void) { pass.n = pass.at = 0; pass.on = false; pass.t = 0; pass.w = 9; pass.does[pass.n++] = WINKS; if (on(P_MOUTH)) { pass.does[pass.n++] = YAWNS; pass.does[pass.n++] = BLOWS; } for (int i = pass.n - 1; i > 0; i--) { const int j = pick(i + 1); const uint8_t d = pass.does[i]; pass.does[i] = pass.does[j]; pass.does[j] = d; } }
static void passes(float dt) {
    float o[2]; bounce_toward(o); const float w = bounce_since(); const bool goes = o[0] != 0 || o[1] != 0; if (w < pass.w || !goes) { if (pass.on) pass.at++; pass.on = false; pass.t = 0; bubble.on = false; } else pass.t += dt; pass.w = w;
    F.px.to = o[0] * .63f; F.py.to = o[1] * .63f; F.pr.to = STY_FACE_PUPIL; F.mx.to = 0; lids(0); brows(0); F.mw.to = .9f; F.mc.to = .8f; F.mo.to = 0;
    if (w < .7f) { F.pr.to = .34f; brows(.9f); F.mw.to = .4f; F.mc.to = 0; F.mo.to = .34f; return; }   /* startled */
    const float u = pass.t - (w < 9 ? .95f : .4f); if (!goes || u < 0 || pass.at >= pass.n) return; const int is = pass.does[pass.at]; static const float lasts[PASSES] = { .6f, 1.35f, 1.5f }; if (u >= lasts[is]) { pass.at = pass.on ? pass.at + 1 : pass.at; pass.on = false; pass.t = -99; return; }
    pass.on = true;
    if (is == WINKS) { F.px.to = F.py.to = 0; F.lidR.to = u < .42f; F.br.to = -.2f; F.bl.to = .4f; F.mx.to = .14f; F.mc.to = F.mw.to = 1; }
    else if (is == YAWNS) { const bool wide = u > .2f && u < 1; lids(wide ? .9f : .5f); brows(wide ? .6f : .2f); F.mw.to = wide ? .72f : .4f; F.mo.to = wide ? .95f : .2f; F.mc.to = 0; }
    else if (u < 1.2f && !(bounce_in(o), o[0] != 0 || o[1] != 0)) { if (!bubble.on) { bubble.on = true; bubble.r = bubble.v = 0; bubble.c = pick(COLOURS); } bubble.to = u < .35f ? 14 : u < .75f ? 26 : u < 1.05f ? 38 : 46; F.px.to = 0; F.py.to = .6f; brows(u * .5f); F.pr.to = STY_FACE_PUPIL + u * .05f; F.mw.to = .28f; F.mc.to = 0; F.mo.to = .1f; }
    else { bubble.on = false; if (u < 1.2f) pass.t += 1.2f - u; lids(u < 1.32f); F.pr.to = .34f; brows(.9f); F.mw.to = F.mo.to = .3f; F.mc.to = 0; }
}
static void step(float dt) {
    if (day != dayTo) { const float left = fabsf(dayTo - day); day = left <= dt / .35f ? dayTo : day + (dayTo > day ? dt : -dt) / .35f; }
    dt *= 1 + PACE * stage; tm += dt; fit(); if (asleep) lids(1);
    if (tm - touched < 4) { if (tm - touched >= 3.96f) { touched = -99; see_free(); calm(); } }
    else if ((home && !waking) || asleep) { }
    else if (playing) { wait -= dt; for (int n = 0; wait <= 0 && n < 4; n++) { const float t = ACTS[now](); if (t < 0) { playing = false; if (waking) { awake(); see_free(); calm(); } break; } wait += t; } }
    else next();
    if (!look.f && talk <= 0 && now == REST && tm > lipsAt) lips();
    if (!look.f) { if (tm > wanderAt) { wander[0] = rnd(-.95f, .95f); wander[1] = rnd(-.75f, .75f); if (style.random() < .25f) { wander[0] = 0; wander[1] = .05f; } wanderAt = tm + rnd(1, 2.8f); } F.px.to = wander[0]; F.py.to = wander[1]; }
    else { float o[2]; look.f(&look, o); const float dx = o[0] - B.ox.x, dy = o[1] - eyeY(), d = hypotf(dx, dy), f = d < 1 ? 0 : small(1, d / 95) / d; F.px.to = dx * f; F.py.to = dy * f; }
    if (rides()) passes(dt / (1 + PACE * stage));
    if (talk > 0) {
        if (tm > sylAt) {
            const bool gap = style.random() < .16f; F.mo.to = gap ? .02f : rnd(.14f, .5f) * talk; F.mw.to = gap ? .7f : rnd(.45f, .95f); F.mc.to = rnd(.1f, .7f); sylAt = tm + (gap ? rnd(.2f, .34f) : rnd(.09f, .17f));
            if (style.random() < .3f) { F.bl.to = rnd(0, .4f); F.br.to = rnd(0, .4f); B.nod.v += rnd(20, 55); }
        }
        talking = true;
    } else if (talking) { talking = false; F.mo.to = 0; }
    if (beat) { const int b = (int)floorf(tm / beatLen); if (b != tap) { tap = b; B.nod.v += 95; B.lean.to = (tap % 2 ? 1 : -1) * (now == FINISH ? .13f : .085f); if (now == MUSIC) R.curl.to = tap % 2 ? .3f : 0; } }
    EACH_HAND(H) {
        float o[2] = { H->side * 112, past(290) }; if (H->at.f) H->at.f(&H->at, o); const float far = hypotf(o[0], o[1]); if (o[1] < 190 && far > 132 && !loose) { o[0] *= 132 / far; o[1] *= 132 / far; } H->x.to = o[0]; H->y.to = o[1];   /* a hand stays whole inside the circle */
        if (H == &R && wave) H->r.to = .1f + .42f * sinf((tm - 1) * 12);
    }
    if (spin > 0) twirl += spin * dt; else twirl += (roundf(twirl / PI) * PI - twirl) * small(1, 9 * dt);   /* his bow tie as a rotor, flat again when it stops */
    if (spin <= 0 && twirl > 8 * PI) twirl -= 8 * PI;
    if (bubble.on) { bubble.v += ((bubble.to - bubble.r) * 160 - bubble.v * 14) * dt; bubble.r = big(0, bubble.r + bubble.v * dt); }
    roam(dt);
    for (int i = 0; i < F_N; i++) go(&F.all[i], dt);
    for (int i = 0; i < B_N; i++) go(&B.all[i], dt);
    if (rides()) { stands(); bounce_step(dt / (1 + PACE * stage)); }
    EACH_HAND(H) { go(&H->x, dt); go(&H->y, dt); go(&H->r, dt); go(&H->curl, dt); go(&H->point, dt); go(&H->k, dt); }
    if (arms.on) EACH_HAND(H) reach(H);
    if (juggle.J) { juggle.t += dt / (1 + PACE * stage); EACH_HAND(H) if (H->tight > 0) { float o[2]; H->tight = small(60, H->tight + 45 * dt); const float k = small(1, H->tight * dt); jug(H, o); H->x.x += (o[0] - H->x.x) * k; H->y.x += (o[1] - H->y.x) * k; } jugBalls(); }   /* real time, however fast the show has become */
    float q[3]; seat(q);
    if (hat.is == H_HAND) { const hand *H = hat.by; const float c = cosf(H->r.x), s = sinf(H->r.x); hat.r = H->r.x + hat.off[2]; hat.x = H->x.x + hat.off[0] * c - hat.off[1] * s; hat.y = H->y.x + hat.off[0] * s + hat.off[1] * c; }
    else if (hat.is == H_HEAD) { head_spring(&hat.x, &hat.vx, q[0], 30, .7f, dt); head_spring(&hat.y, &hat.vy, q[1], 30, .5f, dt); head_spring(&hat.r, &hat.vr, q[2], 20, .45f, dt); }
    else if (hat.is == H_AIR) {
        hat.vy += PULL * dt; hat.x += hat.vx * dt; hat.y += hat.vy * dt; hat.r += hat.vr * dt;
        if (hat.vy > 0 && hat.y >= q[1]) { hat.r = q[2] + (fabsf(hat.vr) < 1 ? .1f : 0); hat.x = q[0]; hat.is = H_HEAD; hat_v(0, 160, 0); B.nod.v += 190; }
    }
    if (ball.on) {
        ball.vy += 760 * dt; ball.x += ball.vx * dt; ball.y += ball.vy * dt;
        const float t = ball.vy > 0 && ball.n < 3 ? touch(ball.x, ball.r) : 999; if (ball.y > t) { static const float up[] = { 330, 260, 210 }; ball.y = t; ball.vy = -up[ball.n++]; ball.vx = ball.n > 2 ? side() * 185 : rnd(-6, 6); B.nod.v += 130; if (hat.is == H_HEAD) hat.vy += 110; }
        if (ball.y > past(230) || fabsf(ball.x) > past(230)) ball.on = false;
    }
    if (tm > blinkAt + .22f) blinkAt = tm + rnd(2, 5.5f);
}

/* ---------------- drawing ---------------- */
static int tone(int c) {                                    /* a marble's own dark colour on the light page, or it would hardly show */
    if (c < 0) return HIM_INK; const uint16_t a = style.marbles[c], b = style.deep[c]; if (day <= 0) return a; if (day >= 1) return b;
    const int k = (int)(day * 32), r = (a >> 11) + (((b >> 11) - (a >> 11)) * k >> 5), g = (a >> 5 & 63) + (((b >> 5 & 63) - (a >> 5 & 63)) * k >> 5), l = (a & 31) + (((b & 31) - (a & 31)) * k >> 5); return r << 11 | g << 5 | l;
}
static int cubic(float (*o)[2], int n, float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3) {   /* n points after the first one, which is not among them */
    for (int i = 1; i <= n; i++) { const float t = (float)i / n, u = 1 - t, a = u * u * u, b = 3 * u * u * t, c = 3 * u * t * t, d = t * t * t; o[i - 1][0] = a * x0 + b * x1 + c * x2 + d * x3; o[i - 1][1] = a * y0 + b * y1 + c * y2 + d * y3; }
    return n;
}
static void hat_there(him_pic *p) { him_push(p); him_shift(p, hat.x, hat.y); him_turn(p, hat.r); }
static void draw_hat(him_pic *p) { hat_there(p); him_dress(p, 0, 0, 0, HIM_HAT, him_seat(h(), 0) * B.e.x, B.e.x, h(), 0, 1); him_pop(p); }   /* the page's colour inside, so that nothing shows through, and none of it outside the line: what is behind runs right up to him */
static void under_hat(him_pic *p, unsigned part) {          /* his hair, and the headphones' band, are hidden above the peak, and his hair beside it while the cap sits on his head: only the fringe shows */
    float o[2]; turn(0, eyeY(), o); if (hat.is == H_GONE || fabsf(hat.x - o[0]) > 1.3f * B.e.x || hat.y > eyeY() + .6f * B.e.x || (hat.is != H_HEAD && (part == HIM_BESIDE_HAT || fabsf(hat.r - B.lean.x) > .3f))) return;
    hat_there(p); him_dress(p, 0, 0, 0, part, 0, B.e.x, h(), 0, 1); him_pop(p);
}
/* His one hand (shared/styles.js hand), in his show, in the guide and on the swap tray: the same outline in three poses, smooth from point to point and filled with the page's colour. HIS_HAND in js/circle-show.js.
   x, y: its middle; turn; side; U: px to a unit; shut: how far it is; point: how far the first finger points all the same; line: how thick beside the usual */
void show_hand(him_pic *p, float x, float y, float turn, int side, float U, float shut, float point, float line) {
    static const float POSE[3][STY_HAND_LONG][2] = { STY_HAND_OPEN, STY_HAND_SHUT, STY_HAND_POINT }, FOLD[2][2][2] = STY_HAND_FOLDS; const float co = cosf(turn), si = sinf(turn), c = one(shut), f = one(point), w = STY_HAND_LINE * U * line; float q[STY_HAND_LONG][2], o[4 * STY_HAND_LONG][2]; const int n = STY_HAND_LONG;
    #define AT(to, u, v) do { const float u_ = (u) * side, v_ = (v); (to)[0] = x + (u_ * co - v_ * si) * U; (to)[1] = y + (u_ * si + v_ * co) * U; } while (0)
    for (int i = 0; i < n; i++) { float m[2]; for (int k = 0; k < 2; k++) m[k] = POSE[0][i][k] + (POSE[1][i][k] + (POSE[2][i][k] - POSE[1][i][k]) * f - POSE[0][i][k]) * c; AT(q[i], m[0], m[1]); }
    int m = 1; o[0][0] = q[0][0]; o[0][1] = q[0][1];
    for (int i = 0; i + 1 < n; i++) { const float *a = q[LV_MAX(0, i - 1)], *b = q[i], *e = q[i + 1], *d = q[LV_MIN(n - 1, i + 2)]; m += cubic(o + m, 4, b[0], b[1], b[0] + (e[0] - a[0]) / 6, b[1] + (e[1] - a[1]) / 6, e[0] - (d[0] - b[0]) / 6, e[1] - (d[1] - b[1]) / 6, e[0], e[1]); }
    him_fill(p, o, m, HIM_PAGE); him_line(p, o, m, w, HIM_INK);
    const float fold = one(2 * c - 1); if (fold > 0) for (int k = 0; k < 2; k++) { const float *a = FOLD[k][0], *b = FOLD[k][1]; float l[2][2]; AT(l[0], a[0], a[1]); AT(l[1], a[0] + (b[0] - a[0]) * fold, a[1] + (b[1] - a[1]) * fold); him_line(p, l, 2, w, HIM_INK); }
    #undef AT
}
static void draw_hand(him_pic *p, const hand *H) {
    if (!on(P_HAND) || (H->y.x > past(262) && !loose && !arms.on)) return; const float e = B.e.x, c0 = one((one(H->curl.x) - .25f) / .4f), U = STY_HAND_SIZE * e * H->k.x;
    if (arms.on) { const float a = atan2f(H->y.x - H->sy, H->x.x - H->sx), d = ARM_W * e, u = sinf(a) * d, v = cosf(a) * d; const float o[4][2] = { { H->sx + u, H->sy - v }, { H->x.x + u, H->y.x - v }, { H->x.x - u, H->y.x + v }, { H->sx - u, H->sy + v } }; him_fill(p, o, 4, HIM_PAGE); him_line(p, o, 4, STY_HAND_LINE * U, HIM_INK); }
    show_hand(p, H->x.x, H->y.x, H->r.x, H->side, U, c0 * c0 * (3 - 2 * c0), H->point.x, (1 + (H->k.x - 1) * .4f) / H->k.x);
}
static void draw_tie(him_pic *p) {
    const float m = tieY() + .48f * TIE_UNIT, f = B.flap.x; him_push(p); him_shift(p, B.ox.x + B.tx.x, m + B.ty.x + 7 * f * sinf(tm * 13)); him_turn(p, B.turn.x + f * .25f * sinf(tm * 5)); him_scale(p, (1 - f * .75f * fabsf(sinf(tm * 11))) * big(.1f, fabsf(cosf(twirl))), 1);
    him_shift(p, 0, -m); him_dress(p, 0, tieY(), TIE_UNIT, HIM_TIE, eyeY(), TIE_LINE_E, h(), 0, 1); him_pop(p);
}
static float hit(int i) { return sinf(one((tm - pulse[i]) / .2f) * PI); }
static void pose(him_pose *q) {
    *q = (him_pose){ .lid = F.lid.x, .lidR = F.lidR.x, .px = F.px.x, .py = F.py.x, .pr = F.pr.x, .tilt = F.tilt.x, .mx = F.mx.x, .wave = F.wave.x, .tm = tm, .bl = F.bl.x, .br = F.br.x, .mw = F.mw.x, .mc = F.mc.x, .mo = F.mo.x, .lk = F.lk.x, .nk = F.nk.x };
    q->bl = big(-.4f, q->bl); q->br = big(-.4f, q->br); q->mo = big(0, q->mo); q->pr = big(.2f, q->pr); { const float m = hypotf(q->px, q->py) * STY_FACE_LOOK, room = .88f - q->pr; if (m > room) { q->px *= room / m; q->py *= room / m; } }   /* his pupils stay inside, so the disc round them is never broken */
    const float b = tm > blinkAt && !rides() ? sinf(one((tm - blinkAt) / .22f) * PI) : 0; q->lid = one(big(big(q->lid, b), hit(0))); q->lidR = one(big(big(q->lidR, b), hit(1)));
}
static void whole(him_pic *p, bool solid) {                  /* all of him, without his hands and the marbles. solid: nothing that stands behind him shows between his parts */
    const float e = B.e.x, c = CLOTHES_PX * e / 15, n = neckY(), ey = eyeY(), ox = B.ox.x; const bool flying = B.flap.x >= .05f; if (solid) him_body_open(p);
    if (on(P_TIE) && !flying) draw_tie(p); him_body_skip(p);   /* his tie is filled itself: round it nothing is hidden */
    enum { ON_TOP = 1, BESIDE = 2 };
    #define LEAN him_push(p); him_shift(p, ox, pivot()); him_turn(p, B.lean.x); him_shift(p, 0, -pivot())
    LEAN; if (on(P_HAIR)) { him_dress(p, 0, n, c, HIM_HAIR, ey, e, h(), lift(), B.hair.x); if (hat.is == H_HEAD) him_body_skip(p); else him_body_take(p, ON_TOP); }   /* under the cap it goes no further than the cap */
    if (on(P_HAT)) { him_pop(p); under_hat(p, HIM_BESIDE_HAT); LEAN; }
    if (on(P_EARS)) { him_dress(p, 0, n, c, HIM_EARS, ey, e, h(), 0, 1); him_body_take(p, BESIDE); }
    if (on(P_PHONES) && phones == PH_ON) him_dress(p, 0, n, c, HIM_PHONES, ey, e, h(), 0, 1); him_body_take(p, BESIDE);
    if (on(P_HAT)) { him_pop(p); under_hat(p, HIM_UNDER_HAT); LEAN; }
    #undef LEAN
    him_face(p, 0, ey, e, &seen, h(), false); him_body_take(p, ON_TOP | BESIDE); if (phones == PH_HAND && on(P_PHONES)) him_dress(p, 0, n, c, HIM_PHONES, ey + phonesAt() * e, e, h(), 0, 1); him_pop(p);
    if (on(P_TIE) && flying) draw_tie(p);
    if (bubble.on) him_disc(p, ox, mouthY() + bubble.r * .6f, bubble.r, tone(bubble.c));
    him_body_skip(p); if (hat.is != H_GONE) draw_hat(p);
    if (hat.is == H_HEAD) him_body_take(p, ON_TOP); if (solid) him_body_shut(p);
}
static bool outline(float *mid, float *reach) {             /* as he stands there now, upright and at full size */
    pose(&seen); him_begin(style.pic, style.light, style.dark); him_push(style.pic); him_shift(style.pic, 180, 180); whole(style.pic, false); him_pop(style.pic); return him_reach(style.pic, 180, mid, reach, BOUNCE_N);
}
static bool measure(void) { float mid = 0, reach[2 * BOUNCE_N]; if (!style.pic) return false; stands(); pass_begin(); return outline(&mid, reach) && bounce_start(reach, mid - 180, style.size, style.random); }   /* and off he goes */
void show_at(him_pic *p, float x, float y, float k) { const bounce_place *const q = bounce_at(); pose(&seen); him_push(p); him_shift(p, x, y); him_turn(p, q->a); him_scale(p, q->k * k, q->k * k); him_shift(p, 0, -bounce_mid()); whole(p, style.solid); him_pop(p); }
void show_draw(him_pic *p, bool placed, float x, float y, float k) {
    if (rides()) { const bounce_place *const q = bounce_at(); if (!placed) { x = y = 0; k = 1; } show_at(p, 180 + x + q->x * k, 180 + y + q->y * k, k); return; }
    pose(&seen); him_push(p); him_shift(p, 180, 180); if (placed) { him_shift(p, x, y); him_scale(p, k, k); } him_scale(p, style.size, style.size); him_shift(p, B.shake.x, B.shake.x * .6f); whole(p, style.solid);
    for (int i = 0; i < balls; i++) { const marble *b = &slot[order[i]]; if (b->is != JUGGLED) him_disc(p, b->x, b->y, b->r, tone(b->c)); }
    if (ball.on) him_disc(p, ball.x, ball.y, ball.r, tone(ball.c));
    draw_hand(p, &L); draw_hand(p, &R); if (juggle.J) for (int i = 0; i < juggle.n; i++) him_disc(p, juggle.b[i]->x, juggle.b[i]->y, juggle.b[i]->r, tone(juggle.b[i]->c));   /* what he juggles lies on his palms */
    him_pop(p);
}

/* ---------------- told from outside ---------------- */
static void new_hand(hand *H, int s) { memset(H, 0, sizeof *H); H->side = s; set(&H->x, s * 110, 10.5f, .74f); set(&H->y, past(290), 10.5f, .74f); set(&H->r, 0, 12, .6f); set(&H->curl, .2f, 18, .9f); set(&H->point, 0, 18, .9f); set(&H->k, 1, 15, .55f); }
static void to_rest(void) {                                 /* as he is before his show: his eyes and what is his own */
    awake(); if (home) return; drop(); clean(); balls = 0; ball.on = false; stage = 0; recents = 0; F.lk.x = F.nk.x = B.hair.x = 1; home = true; asleep = false; see_free(); calm();
}
static unsigned parts_of(him_has f, unsigned wear) {
    return (f.brow ? 1u << P_BROW : 0) | (f.mouth ? 1u << P_MOUTH : 0) | (f.lash ? 1u << P_LASH : 0) | (f.nose ? 1u << P_NOSE : 0)
        | (wear & HIM_TIE ? 1u << P_TIE : 0) | (wear & HIM_HAT ? 1u << P_HAT : 0) | (wear & HIM_HAIR ? 1u << P_HAIR : 0) | (wear & HIM_EARS ? 1u << P_EARS : 0) | (wear & HIM_PHONES ? 1u << P_PHONES : 0);
}
void show_open(show_parts parts, const show_look *l) {
    awake(); style = *l; if (!(style.size > 0)) style.size = 1; told = 0; bounce_off(); got = 0; own = parts_of(parts.face, parts.wear); may = 1u << P_EYES | own | (parts.hand ? 1u << P_HAND : 0);
    set(&F.lid, 0, 26, 1); set(&F.lidR, 0, 26, 1); set(&F.px, 0, 17, .72f); set(&F.py, 0, 17, .72f); set(&F.pr, STY_FACE_PUPIL, 15, .72f); set(&F.tilt, 0, 15, .72f); set(&F.mx, 0, 15, .72f); set(&F.wave, 0, 15, .72f);
    set(&F.bl, STY_FACE_REST_BL, 15, .55f); set(&F.br, STY_FACE_REST_BR, 15, .55f); set(&F.mw, STY_FACE_REST_MW, 15, .72f); set(&F.mc, STY_FACE_REST_MC, 15, .72f); set(&F.mo, STY_FACE_REST_MO, 15, .72f); set(&F.lk, 1, 16, .45f); set(&F.nk, 1, 18, .32f);   /* lk, nk: how much of his lashes and his nose is there */
    set(&B.e, 30, 9, .8f); set(&B.eye, -8, 9, .8f); set(&B.neck, 70, 9, .8f); set(&B.tie, 90, 9, .8f); set(&B.oy, past(330), 8, .62f); set(&B.nod, 0, 15, .42f); set(&B.lean, 0, 9, .5f); set(&B.low, 0, 14, .6f);
    set(&B.ox, 0, 7, .8f); set(&B.shake, 0, 42, .16f); set(&B.tx, 0, 4.6f, .8f); set(&B.ty, 0, 4.6f, .8f); set(&B.flap, 0, 9, 1); set(&B.turn, 0, 9, .4f); set(&B.hair, 1, 13, .3f);
    new_hand(&R, 1); new_hand(&L, -1); memset(&hat, 0, sizeof hat); phones = PH_GONE; balls = slot_next = 0; ball.on = false; ball.n = 0; bubble.on = false; juggle.J = NULL;
    const float fall = 720 / (style.fall_s * style.fall_s); JUG[0] = (jug_t){ 3, 119, 137, 92, 246, .64f, 0, 0, 0 }; JUG[1] = (jug_t){ 4, 104, 134, 96, 196, .62f, 0, 0, 0 };   /* px a second squared */
    for (int i = 0; i < 2; i++) { jug_t *j = &JUG[i]; j->fly = 2 * sqrtf(2 * j->high / fall); j->full = j->fly * j->hold * 2 / (j->n - 2 * j->hold); j->beat = j->full / j->hold; }
    dayTo = day = style.day ? 1 : 0; tm = wait = spin = twirl = talk = sylAt = lipsAt = wanderAt = 0; beatLen = .52f; zoom = 1; blinkAt = 2; touched = -99; pulse[0] = pulse[1] = -9; wander[0] = wander[1] = 0;
    home = asleep = waking = loose = talking = beat = wave = playing = false; rounds = stage = beats = tap = recents = 0; now = -1; lipsNow = -1; memset(&fr, 0, sizeof fr); see_free(); to_rest(); pose(&seen);
}
void show_begin(void) { if (!home) return; dress_up(); home = asleep = false; stage = 0; beats = STAGES[0].beats; start(REST); }
void show_goto(int i) {                                     /* he has all that comes before it, and its part comes in now */
    i = LV_CLAMP(0, i, LAST); home = asleep = false; told = 0; drop(); bounce_off(); clean(); balls = 0; ball.on = false; touched = -99; recents = 0; for (int k = 1; k < i; k++) if (STAGES[k].part != P_LASH && can(STAGES[k].part)) have(STAGES[k].part, true); phones = on(P_PHONES) ? PH_ON : PH_GONE; F.lk.x = F.nk.x = B.hair.x = 1; stage = i; still();
    beats = STAGES[i].beats; if (i && i < LAST && !can(STAGES[i].part)) { beats = 0; start(REST); } else start(i && i < LAST && on(STAGES[i].part) ? REST : STAGES[i].act);
}
int show_stage(const char *part) { static const char *const names[] = { "eyes", "brow", "mouth", "lash", "nose", "hair", "hand", "tie", "ears", "hat", "headphones", "end" }; for (int i = 0; i <= LAST; i++) if (!strcmp(part, names[STAGES[i].part])) return i; return 0; }
void show_take(const him_pose *p) {
    const float v[F_N] = { p->lid, p->lidR, p->px, p->py, p->pr, p->tilt, p->mx, p->wave, p->bl, p->br, p->mw, p->mc, p->mo, p->lk, p->nk }; for (int i = 0; i < F_N; i++) { F.all[i].x = v[i]; F.all[i].v = 0; }
}
void show_settled(void) { still(); }
#define SETTLES_S 2                                         /* so long after a touch his face still moves */
void show_step(float dt) { if (dt <= 0) return; if (dt > .05f) dt = .05f; if (!home && !asleep && !rides()) told += dt; int n = (int)ceilf(dt * 120); if (n < 1) n = 1; for (int i = 0; i < n; i++) step(dt / n);
    if (rides() && (bounce_since() < SETTLES_S || pass.on)) { float mid = 180 + bounce_mid(), reach[2 * BOUNCE_N]; if (outline(&mid, reach)) bounce_shape(reach); }   /* his brows and his mouth move at a touch, and what is drawn has to reach the edge, not what he was before */
}
void show_eye(float *x, float *y, float *e) {
    float o[2]; turn(0, eyeY(), o); *x = o[0]; *y = o[1]; *e = B.e.x; if (!rides()) { *x *= style.size; *y *= style.size; *e *= style.size; return; } const bounce_place *const q = bounce_at(); const float v = (*y - bounce_mid()) * q->k; *x = q->x - sinf(q->a) * v; *y = q->y + cosf(q->a) * v; *e *= q->k;
}
float show_tilt(void) { return rides() ? bounce_at()->a : 0; }
void show_land(void) { if (rides()) bounce_end(); }
void show_pose(him_pose *p) { *p = seen; }
void show_glance(float x, float y) { if (stage == LAST) return; drop(); touched = tm - 1.5f; see_to(x, y); }
void show_nod(void) { B.nod.v += 170; blinkAt = tm; }
void show_sleep(bool yes) { if (yes == asleep) return; asleep = yes; if (yes) { drop(); calm(); } else { lids(0); if (!home) beats = LV_MAX(beats, 1); } }
void show_wake(bool slept, him_has face, unsigned wear) { to_rest(); asleep = false; dress(parts_of(face, wear)); put(&F.lid, 1); put(&F.lidR, 1); lent_mouth = on(P_MOUTH); lent_hand = on(P_HAND); waking = true; touched = -99; start(slept ? WAKE_LONG : WAKE_SHORT); }   /* slept: he has really slept; face, wear: what the screen he wakes up on has him with */
bool show_waking(void) { return waking; }
void show_day(bool yes, bool at_once) { dayTo = yes ? 1 : 0; style.day = yes; if (at_once) day = dayTo; }
int show_rounds(void) { return rounds; }

/* ---------------- the light ---------------- */
void light_init(show_light *l, float sleep_s, float dim_s, float off_s) { *l = (show_light){ .sleep_s = sleep_s, .dim_s = dim_s, .off_s = off_s, .stay_s = STY_WAKE_STAY_S }; }
bool light_dims(const show_light *l) { return l->dim_s > 0 || l->off_s > 0; }
bool light_playing(const show_light *l) { return (l->sleep_s > 0 && l->idle >= l->sleep_s) || l->woken; }
int light_touch(show_light *l) {                            /* a touch brings the light back and all of ask.c up, and he carries on, however dark it was; in the show's first sure_s it ends it */
    if (l->level == 2) l->slept = l->dark; const bool was = light_playing(l) || l->level == 2, early = l->level < 2 && !l->offer && l->up < l->sure_s; l->idle = 0; l->level = l->shows = 0; if (!was) return SHOW_TOUCH_NONE;
    if (early) { l->woken = l->offer = l->kept = false; return SHOW_TOUCH_HOME; } l->kept = l->mine; l->woken = l->offer = true; l->left = l->stay_s; return SHOW_TOUCH_OFFER;
}
void light_stay(show_light *l) { l->idle = 0; l->left = l->stay_s; }   /* a finger is on it */
void light_keep(show_light *l, bool yes) { l->kept = l->mine = yes; l->idle = 0; l->level = 0; l->woken = true; l->left = l->stay_s; }
void light_ended(show_light *l) { l->shows++; if (l->kept && !l->mine && light_dims(l)) { l->kept = false; l->idle = 0; l->woken = true; } }   /* the show has come to its end: the usual times again */
void light_play(show_light *l) { l->up = 0; l->idle = 0; l->level = 0; l->woken = true; l->offer = false; l->shows = 0; }
void light_tick(show_light *l, float dt) {
    l->up = light_playing(l) ? l->up + dt : 0; if (l->level < 2) { l->idle += dt; l->dark = 0; } else l->dark += dt; if (l->offer && (l->left -= dt) <= 0) l->offer = false;
    const bool gone = l->off_s > 0 && l->idle >= l->off_s, dim = l->dim_s > 0 && l->idle >= l->dim_s; l->level = l->kept ? 0 : l->low ? dim ? 1 : 0 : gone || l->level == 2 ? 2 : dim ? 1 : 0;
}
