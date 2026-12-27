/* line_in.h - what the three parts of the fellow who is one line share: line.c moves and draws him, line_poem.c writes his poems,
   line_vm.c plays the acting of shared/line-story.js. Nobody else needs this; the page in ui.c uses line.h. */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <math.h>
#ifdef LINE_EXACT                                           /* only for the test that holds this next to js/line.js: with numbers as fine as JavaScript's the two must agree */
typedef double real;
#define F1(n) n
#else
typedef float real;
#define F1(n) n##f
#endif
#if defined ESP_PLATFORM && !CONFIG_SPIRAM && !defined LINE_WHOLE
#define LINE_WHOLE                                          /* the small chip has no fractions in its hardware: the line's swing goes in whole numbers there */
#endif
#ifdef LINE_WHOLE
typedef int32_t swung;                                      /* in 16384ths */
#define SWUNG(v) ((real)(v) * (R1 / 16384))
#define SWING(v) ((swung)((v) * 16384))
#define R1 ((real)1)
#else
typedef float swung;
#define SWUNG(v) ((real)(v))
#define SWING(v) ((swung)(v))
#endif
#define SIN F1(sin)
#define COS F1(cos)
#define SQRT F1(sqrt)
#define ABS F1(fabs)
#define EXP F1(exp)
#define POW F1(pow)
#define ATAN2 F1(atan2)
#define FLOOR F1(floor)
#define PI_ ((real)3.14159265358979323846)
#define TAU_ ((real)6.28318530717958647692)

/* ---------- values, as the acting knows them ---------- */
enum { T_UNDEF, T_NULL, T_BOOL, T_NUM, T_STR, T_FN, T_SOBJ, T_SARR, T_NATIVE,        /* what stays in the flash: a word by its number, a function, an object, a list */
       T_HIM, T_FACE, T_HAND, T_FOOT, T_SPRING, T_NODE, T_AIR, T_CUT, T_BE, T_W, T_LINE, T_HANDS, T_FEET, T_PROPS, T_AIRS, T_KIDS,
       T_ARR, T_OBJ, T_KEEP, T_GEN, T_JOB };                                         /* these are counted, and given back when nobody has them any more */
typedef struct { uint8_t t; uint16_t k; union { real f; int32_t i; void *p; }; } line_val;   /* k: its name inside an object; how many there are, at the head of a list */
typedef struct { uint32_t at; uint8_t params, locals, stack, gen, keeps; } line_fn;
typedef struct { uint16_t name; char set; uint8_t eyes; uint16_t at, n; real eye[4], top[2], back[2], left, right, high; } line_glyph;   /* a drawing: at, n: its points; how far it goes to each side and up */

typedef struct { real x, y; } pt;
typedef struct { real x, v, to, w, z; } spring;
typedef struct node { const line_glyph *g; spring k, dx, dy, rot, flip, tall; real x, vx, goal, speed, gait, pivot, low; pt seat, at, crest; bool has_seat, at_top, sleep, wink, blind, glide, roll, hill;
                      uint8_t nk; struct node *kid[6], *load, *want, *got; } node;   /* goal: not a number while it goes nowhere */
typedef struct { const line_glyph *g; real x, vx; spring k, y, sway; bool gone; } air;
typedef struct { real side, x, y, from, to, p; spring tip, kx, ky; bool down; } foot;
typedef struct { real side, len; spring x, y, open, point, a, bend; line_val at; bool world; node *hold; } hand;
typedef struct { real x; spring gap, droop; } line_cut;
typedef struct { spring lidL, lidR, low, slant, sizeL, sizeR, smile, deep, open, px, py, pr; } line_face;
typedef struct { real x, y, r; bool shut; } mark;
typedef struct { real x, y, vx, vy, life, age; } dash;
typedef struct { real x, y, a, v; } flake;
typedef struct { pt pupil, a, b, m; real r; bool shut, glad; } eye;
typedef struct { real away, fin, reach; } fin_t;
typedef struct { real x, v, go, dir, y, vy, gait, pace, bounce, push, stretch, puff; spring turn, size, hip, hx, top, tall, wide, crouch, flat, lean; spring *hover; node *perch, *hat, *be; spring *beq; bool on, up, stare; } line_him;   /* push: not a number while nobody pushes */

enum { LN = 95, NODES = 26, PROPS = 10, AIRS = 5, LOOSE = 8, FXS = 32, FLAKES = 64, MARKS = 16, CORES = 44, JOBS = 12, LINES = 20, TEXT = 68, BODY = 860, POINTS = 1560, HILL = 200, MORE = 180, BANDS = 15, BAND = 24, CHUNK = 8 };
typedef struct { int16_t x0, y0, x1, y1, r; } bar;           /* a short piece of line with round ends, in 16ths; a dot has no length */
typedef struct { char text[TEXT]; uint16_t act; uint8_t way; real hold; } line_text;
typedef struct line_state {
    real t, rest, blink, blink_at, wide, cam, drops; swung D[LN], V[LN]; int hz;
    line_him him; foot ft[2]; hand h[2]; line_face face; spring shake, drop; struct { spring *s; real x, w, z; } core[CORES]; int cores;
    node nodes[NODES]; int nn; node *props[PROPS]; int np; air airs[AIRS]; int na; spring loose[LOOSE]; int nl; line_cut cut; bool is_cut; dash fx[FXS]; int nf; flake flakes[FLAKES]; int nfl; uint16_t weather; line_val look;
    struct { real hm, bx, by, a, z, t, due; spring *head, *all; node *n; pt g[HILL]; } hill;
    mark marks[MARKS]; int nm; pt body[BODY]; int nb; pt eyes; bool seen; eye eye[2]; int neyes, split, npts, late;
    fin_t fin[53]; bar more[MORE]; int nmore; int16_t band[BANDS][2], was[BANDS][2]; uint8_t *cover; uint16_t roots[64];   /* fin: the fingers of an open hand; more: what is drawn beside the stroke; band: how far the picture reaches in every BAND rows, was: the one before */
    int16_t (*pts)[2];                                      /* the picture: the points of the one stroke, in 16ths; what comes from split on is a second piece */
#ifdef LINE_EXACT
    pt exact[POINTS];
#endif
    uint16_t kind, last[5]; int nlast, nlines, now; line_text line[LINES]; line_val cast;   /* the poem; now: the line he is at, -1 for none */
    line_val glob[8]; struct line_job *jobs[JOBS]; int nj; uint8_t *heap; size_t heap_size, heap_at, heap_most; void *spare[40]; const char *broken; int most_nodes, most_pts, most_body, most_props, most_jobs, most_fx, most_loose, most_marks;
} line_state;
extern line_state *ln;

uint32_t line_random(int who);                              /* 0: his poems, 1: his moves. The chip's own noise; never anything that has to do with a phrase or a seed */
real line_rnd(real a, real b);                              /* for his moves */
void line_break(const char *why);                           /* something does not fit: this story ends, a new one starts */

/* line_vm.c */
line_val v_num(real f), v_str(int i), v_bool(bool b), v_ptr(int t, void *p);
real v_real(line_val v); bool v_true(line_val v); void v_keep(line_val v), v_drop(line_val v);
line_val vm_call(line_val f, const line_val *a, int n);     /* what it gives back is the caller's to drop */
bool vm_point(line_val f, const pt *a, pt *out);            /* a list of two numbers, or a function that gives one */
line_val vm_get(line_val o, int name); bool vm_set(line_val o, int name, line_val v); int vm_len(line_val l); line_val vm_at(line_val l, int i);   /* vm_get, vm_at: to drop */
const char *vm_word(int i); int vm_word_at(const char *s, int n); const int16_t *vm_points(const line_glyph *g); const line_glyph *vm_glyph(char set, int name); bool vm_is(char set, int name);
int vm_name(line_val o, int i);                             /* the name of an object's i-th thing, 0 past the last */
line_val vm_plots(void), vm_things(void), vm_animals(void);
void vm_reset(void), vm_story(void), vm_work(real dt);

/* line_poem.c */
line_val line_pick(line_val l); bool line_poem(int kind);   /* kind: the word for it, or 0 for any */

/* line.c */
real cl(real v, real a, real b), mx(real a, real b, real t), line_ground(real x);
void man_put(hand *h, line_val at, line_val o), man_free(hand *h), man_mood(int name, line_val o), man_jump(real v), man_push(real x, real v, real wide), man_place(real x), man_mount(node *n), man_unmount(void), man_turn(node *n), man_hump(node *n, real hm, real bx, real by, spring *head, spring *all);
node *man_node(char set, int name, real x, real k, line_val o); spring *man_spring(real x, real w, real z); line_cut *man_snap(real x); air *man_sky(int name, real x, char set, real y, real k);
void man_dash(real x, real y, real vx, real vy, real life), man_burst(real x, real y, int n, real v, real a0, real a1, real r, real life);
