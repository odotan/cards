#pragma once
#include <stdbool.h>
#include <stdint.h>
/* circles.c: where the circles of a screen stand, and how they fall there: the map of circles. The numbers are shared/styles.js map and edges; js/circle-map.js is the
   web app's. Lengths are in radii of the glass, from its middle, y down. Nothing has a fixed place: the ones that peek in from the edge come in first and roll along
   it, then the ones inside fall between them, always the same way, so a screen's circles always end in the same places. */
#define CIRCLES_MAX 18
typedef struct { float r, d, edge; float x, y; bool above; float own[3]; } circle_at;  /* own: one at the edge with a place of its own (shared/menu.js cheeks): its radius, at the size the slider starts with, and its middle; own[0] 0: it finds its place */  /* edge: the weight of one that peeks in from the edge, 0 for one that lies inside: r and d are worked out from it. r: its radius; d: how far it peeks in from the edge, 0 for one that lies inside; x, y: its place, worked out here; above: it is the circle above this one, and shows as the arc at the top */
typedef struct { int n, steps, every; float *xy; const int16_t *ready; } circle_fall;   /* the way they fell: steps pictures of n places, worked out just now, or ready in the flash in 8192ths */
static inline bool fall_there(const circle_fall *f) { return (f->xy || f->ready) && f->steps > 1; }
static inline float fall_at(const circle_fall *f, int step, int k, int axis) { const int i = (step * f->n + k) * 2 + axis; return f->xy ? f->xy[i] : f->ready[i] / 8192.0f; }   /* axis: 0 across, 1 down */
void circles_look(int size, int gap, bool turned);          /* Settings > Edge circles, 0 to 100 each: how big the ones at the edge are, and how far apart; turned: left and right the other way round, for a left hand */
float circles_open(circle_at *c, int n);                    /* how much of the glass the ones at the edge leave open, 0 to 1 */
void circles_settle(circle_at *c, int n, circle_fall *f);   /* f: may be NULL; f->xy stays its own: read it, don't free it */
bool circles_soon(const circle_at *c, int n);               /* false: not now, it is still at the one before. The same, ahead of time and beside everything else: circles_settle then has it at once */
