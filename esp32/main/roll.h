#pragma once
#include <stdbool.h>
#include <stdint.h>
/* roll.c: the pad in the bottom arc (Ofir 2026-12-26 16:23 to 16:51): how it moves, with the weight he asked for (10:30: "they spin fast, long and fast, or I can just touch it and move it
   manually"), how a finger on the arc is told apart, and its four arrows. Nothing in here knows a screen. The numbers are shared/styles.js arc_pad, and js/circle-roll.js does the same in the
   web app. Lengths are parts of the glass's radius, times are seconds. */
typedef struct { float at, v, lo, hi, each; bool held, eases; float rate, to, brake, before; uint32_t when; } roll_t;   /* at: how far it has come, to the left and up is on; lo, hi: the ends; each: how far apart things stand that it stops on, or 0; when: a finger came on it, ms */
void roll_make(roll_t *r, float lo, float hi, float each);
bool roll_turning(const roll_t *r);
void roll_step(roll_t *r, float dt);
void roll_let_go(roll_t *r, float v);                        /* v: the finger's speed when it let go */
bool roll_end(const roll_t *r, int s);                       /* is it at that end: -1 the first, 1 the last */
void roll_go(roll_t *r, int s, float page);                  /* a tap on an arrow: the next thing that way, or page further; at an end it only gives a little */

enum { ROLL_WAITS, ROLL_X, ROLL_Y, ROLL_UP, ROLL_NONE };     /* a finger on the arc: not told apart yet, moves what goes sideways, or up and down, swipes up where nothing goes that way, or goes where nothing moves */
typedef struct { float x0, y0, last, h[8][2]; uint32_t ht[8]; int hn, how; bool ran; } roll_finger;   /* h: where it was in the last 90 ms; ran: it stopped a moving pad, so it is no tap */
void roll_touch(roll_finger *g, roll_t *const ax[2], float x, float y, uint32_t ms);   /* ax: what moves sideways and what moves up and down, NULL where nothing does */
int roll_move(roll_finger *g, roll_t *const ax[2], float x, float y, uint32_t ms);     /* answers how */
bool roll_leave(roll_finger *g, roll_t *const ax[2], uint32_t ms);                     /* true: that was a tap */
bool pad_arrow(float x, float y, int *axis, int *way);       /* which arrow's part of the arc that is; false: the name's */

/* Its arrows, over the rows x1 to x2, y1 to y2 of the glass; px: the pixel x1, y1. top: where the arc's top is, in radii under the middle; opa: how much each one shows, left, right, up, down */
void pad_rows(uint16_t *px, int stride, int x1, int y1, int x2, int y2, uint32_t rgb, float top, const float opa[4]);
