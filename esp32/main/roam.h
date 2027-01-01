#pragma once
#include <stdbool.h>
/* roam.c: a circle that must not be hit by chance goes across the glass like a ball: straight on, until it bounces off the glass's edge, off the words over it or off another ball, each time a little another way and at another
   pace. The web app's js/roam.js, from the same numbers, shared/styles.js roam. Points are pixels of the 360 glass from its middle, times are seconds. It draws nothing. */
typedef struct { float x, y, vx, vy, r, much; bool still, gone; } roam_ball;   /* still: a finger is on it, or it is done with; gone: it isn't there */
void roam_put(roam_ball *b, float x, float y, float r, float much);  /* it starts there, some way or other. much: how fast, beside the usual */
void roam_step(roam_ball *b, int n, float dt, float top, float low);   /* top, low: between them they stay */
typedef struct { float x0, y0, x1, y1; } roam_box;
float roam_beside(float x, float y, float out, float r, float edge, const roam_box *b, int n);   /* which way, in radians, a disc of r stands best whose middle is out from x, y: inside edge, over as little of the boxes as can be, and not under the hand, which comes from below */
void roam_away(roam_ball *b, float top, float low);          /* somewhere else, a good way from where it was */
