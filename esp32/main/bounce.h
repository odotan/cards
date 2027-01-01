#pragma once
#include <stdbool.h>
/* bounce.c: he gets small, goes his way across the glass like a ball on a pool table, and bounces off its edge with whatever part of him really touches it, which gives there like rubber; then he comes back to the
   middle. The web app's js/bounce.js, from the same numbers, shared/styles.js show.bounce. Points are pixels of the 360 glass from its middle, times are seconds. One at a time; it draws nothing. */
#define BOUNCE_N 64
typedef struct { float x, y, a, k; } bounce_place;           /* where his own middle is, how far he is turned, how big he is beside his usual size */
bool bounce_start(const float reach[2 * BOUNCE_N], float mid, float base, float (*random)(void));   /* reach: how far he goes from his own middle in so many directions, at full size, and the angle of each such point (him_reach); mid: how far under the middle of the glass that is, at full size too; base: how big he is before and after it, against that: under 1 he keeps that size all the way */
void bounce_step(float dt);
void bounce_shape(const float reach[2 * BOUNCE_N]);              /* his outline has changed on the way: his face moves there */
void bounce_end(void); void bounce_off(void);                /* a touch: he comes back at once; gone without a way back */
bool bounce_on(void); const bounce_place *bounce_at(void); float bounce_mid(void), bounce_far(void);   /* far: how far he goes from his middle now, at most */
float bounce_since(void); void bounce_toward(float o[2]);    /* since the last bump; where he goes, as he sees it, turned as he is */
/* The dent: every point of the glass asks where on him it comes from. bounce_ready: once before a picture; false: there is none, he is drawn as he is. bounce_from: X, Y a point of the glass, o: from his middle, undented; how much of it is there, 0 past the edge; then only reads */
void bounce_in(float o[2]);                                  /* so far inwards he has to be drawn, so that none of him is past the edge */
bool bounce_ready(void); float bounce_from(float X, float Y, float o[2]);
