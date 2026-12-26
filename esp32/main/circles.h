#pragma once
#include <stdbool.h>
#include <stdint.h>
/* circles.c: where the circles of a screen stand, and how they fall there (Ofir 2026-12-26 02:43 to 03:46: the map of circles; the numbers are
   shared/styles.js map, the working code docs/connected-circles-map-preview.html). Lengths are in radii of the glass, from its middle, y down.
   Nothing has a fixed place: the ones that peek in from the edge come in first and roll along it, then the ones inside fall between them, always
   the same way, so a screen's circles always end in the same places. */
#define CIRCLES_MAX 18
typedef struct { float r, d; float x, y; bool above; } circle_at;        /* r: its radius; d: how far it peeks in from the edge, 0 for one that lies inside; x, y: its place, worked out here; above: it is the circle above this one, and shows as the arc at the top */
typedef struct { int n, steps, every; float *xy; const int16_t *ready; } circle_fall;   /* the way they fell: steps pictures of n places, worked out just now, or ready in the flash in 8192ths */
static inline bool fall_there(const circle_fall *f) { return (f->xy || f->ready) && f->steps > 1; }
static inline float fall_at(const circle_fall *f, int step, int k, int axis) { const int i = (step * f->n + k) * 2 + axis; return f->xy ? f->xy[i] : f->ready[i] / 8192.0f; }   /* axis: 0 across, 1 down */
void circles_edge(float mul, int size, float *r, float *d);  /* an edge circle of the weight mul, with Settings > Edge circles at size 0 to 2 */
void circles_settle(circle_at *c, int n, circle_fall *f);   /* f: may be NULL; f->xy stays its own: read it, don't free it */
bool circles_soon(const circle_at *c, int n);               /* false: not now, it is still at the one before. The same, ahead of time and beside everything else: circles_settle then has it at once */
