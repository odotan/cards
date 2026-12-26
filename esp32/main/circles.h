#pragma once
#include <stdbool.h>
/* circles.c: where the circles of a screen stand, and how they fall there (Ofir 2026-12-26 02:43 to 03:46: the map of circles; the numbers are
   shared/styles.js map, the working code docs/connected-circles-map-preview.html). Lengths are in radii of the glass, from its middle, y down.
   Nothing has a fixed place: the ones that peek in from the edge come in first and roll along it, then the ones inside fall between them, always
   the same way, so a screen's circles always end in the same places. */
#define CIRCLES_MAX 18
typedef struct { float r, d; float x, y; } circle_at;        /* r: its radius; d: how far it peeks in from the edge, 0 for one that lies inside; x, y: its place, worked out here */
typedef struct { float ux, uy, peek; bool on; } circle_way;  /* where the circle that this screen was opened from stands: the side of its arc; peek: how far that comes in; on: there is one */
typedef struct { int n, steps, every; float *xy; } circle_fall;   /* the way they fell: steps pictures of n places */
void circles_edge(float mul, int size, float *r, float *d);  /* an edge circle of the weight mul, with Settings > Edge circles at size 0 to 2 */
void circles_arc(const circle_way *w, float *x, float *y);   /* the middle of the arc back */
void circles_settle(circle_at *c, int n, const circle_way *w, circle_fall *f);   /* f: may be NULL; f->xy is made here, for the caller to free */
