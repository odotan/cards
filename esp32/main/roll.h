#pragma once
#include <stdbool.h>
#include <stdint.h>
/* roll.c: the wheel in the bottom arc (Ofir 2026-12-26 10:30: "like a scroll wheel on a mouse... made from this heavy metallic thing, so they have
   inertia"): how it moves, how a finger on the arc is told apart, and its metal. Nothing in here knows a screen. The numbers are shared/styles.js
   arc_wheel, and js/circle-roll.js does the same in the web app. Lengths are parts of the glass's radius, times are seconds. */
typedef struct { float at, v, lo, hi, each; bool held, eases; float rate, to, brake, before; uint32_t when; } roll_t;   /* at: how far it has come, to the left is on; lo, hi: the ends; each: how far apart things stand that it stops on, or 0; when: a finger came on it, ms */
void roll_make(roll_t *r, float lo, float hi, float each);
bool roll_turning(const roll_t *r);
void roll_step(roll_t *r, float dt);
void roll_let_go(roll_t *r, float v);                        /* v: the finger's speed when it let go */

enum { ROLL_WAITS, ROLL_TURNS, ROLL_UP, ROLL_NONE };         /* a finger on the arc: not told apart yet, turns the wheel, swipes up, or sideways where there is no wheel */
typedef struct { float x0, y0, last, h[8][2]; uint32_t ht[8]; int hn, how; bool ran; } roll_finger;   /* h: where it was in the last 90 ms; ran: it stopped a turning wheel, so it is no tap */
void roll_touch(roll_finger *g, roll_t *r, float x, float y, uint32_t ms);
int roll_move(roll_finger *g, roll_t *r, float x, float y, uint32_t ms);   /* answers how */
bool roll_leave(roll_finger *g, roll_t *r, uint32_t ms);     /* true: that was a tap */

/* Its metal, over the arc's rows x1 to x2, y1 to y2 of the glass; px: the pixel x1, y1. from, at: where it stood a picture ago and stands now, so that a fast one
   blurs; rgb: the arc's own colour; dy: how far below its place the arc is; opa: 0 to 1; plain: with Flat look */
bool metal_room(void);                                      /* false: no memory for it, and the arc stays without */
void metal_ready(float from, float at);                      /* once a picture, before its rows */
void metal_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2, uint32_t rgb, float dy, float opa, bool plain);
void metal_colour(uint32_t rgb, bool plain);                 /* its tones for that colour, ahead of metal_rows, which may run on both cores */
extern int metal_top, metal_low;                             /* the rows it is on */
