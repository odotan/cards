#pragma once
#include <stdbool.h>
#include <stdint.h>
/* circles.c: where the circles of a screen stand, and how they fall there: the map of circles. The numbers are shared/styles.js map and edges; js/circle-map.js is the
   web app's. Lengths are in radii of the glass, from its middle, y down. Nothing has a fixed place: the ones that peek in from the edge come in first and roll along
   it, then the ones inside fall between them, always the same way, so a screen's circles always end in the same places. */
#define CIRCLES_MAX 18
typedef struct { float r, d, edge; float x, y; bool above, bare; } circle_at;  /* bare, on the first one: the page has no bottom arc, as Home; edge: the weight of one that peeks in from the edge, 0 for one that lies inside: r and d are worked out from it. r: its radius; d: how far it peeks in from the edge, 0 for one that lies inside; x, y: its place, worked out here; above: it is the circle above this one, and shows as the arc at the top; with d, it is a floor instead, its top that far under the middle */
typedef struct { int n, steps, every; float *xy; const int16_t *ready; bool over; } circle_fall;   /* the way they fell: steps pictures of n places, worked out just now, or ready in the flash in 8192ths. over: shown the other way round, left for right */
static inline bool fall_there(const circle_fall *f) { return (f->xy || f->ready) && f->steps > 1; }
static inline float fall_at(const circle_fall *f, int step, int k, int axis) { const int i = (step * f->n + k) * 2 + axis; const float v = f->xy ? f->xy[i] : f->ready[i] / 8192.0f; return f->over && !axis ? -v : v; }   /* axis: 0 across, 1 down */
/* What General > Advanced > Testing > Simulator sets for every screen, 0 to 100 each: how big the ones at the edge are, how far in they come and how far apart they stand; how far apart any two lie; how hard the ones inside
   draw each other, and from how far. turned: left and right the other way round, for a left hand. floor: the home bar is solid, and they rest on it */
typedef struct { int size, deep, edge_gap, gap, attract, reach, turned, floor; } circles_set;
#define CIRCLES_SET { SET_DEF_EDGE_SIZE, SET_DEF_EDGE_DEEP, SET_DEF_EDGE_GAP, SET_DEF_GAP, SET_DEF_ATTRACT, SET_DEF_REACH, SET_DEF_HAND, !SET_DEF_BAR_LOOK }
void circles_look(const circles_set *v);
float circles_gap(void);                                    /* between any two, in radii */
float circles_drawn(float apart);                           /* how fast two of them so far apart, surface to surface, speed towards each other, in radii a second squared; 0: not at all */
float circles_open(circle_at *c, int n);                    /* how much of the glass the ones at the edge leave open, 0 to 1 */
void circles_settle(circle_at *c, int n, circle_fall *f);   /* f: may be NULL; f->xy stays its own: read it, don't free it */
void circles_deal(circle_at *c, int n, const float *in, const circle_at *stand, int m, circle_fall *f);   /* once only, and never kept: each comes in at in[i], in radians from the top, and falls onto the m that stand at their x, y; free f->xy with heap_caps_free */
float circles_floor(float x, float y, float r, float gap, float up, float *ux, float *uy);   /* the home bar is a floor (shared/styles.js home_bar): how far a circle there lies in it, 0 or less if it doesn't, and which way is out. up: 1 where it lies, on the way to 0 it sinks out of the glass, as it does while it rests. js/circle-map.js floor() */
float circles_rest(float x, float r, bool bar);            /* how low the middle of a circle comes to rest, x beside the glass's: at the foot of the glass, or on the home bar where there is one. js/circle-map.js restAt() */
bool circles_soon(const circle_at *c, int n);               /* false: not now, it is still at the one before. The same, ahead of time and beside everything else: circles_settle then has it at once */
