/* edge.h: the one edge of the glass, for everything that bounces off it or rests on it: how far out a ball may be, whether it is past that, and how it is turned back. js/edge.js is the same in the web app; where the edge is: shared/styles.js glass.
   Lengths are from the middle of the glass, whose radius is R: 1, 180 or pixels. How a thing goes on from there (straight, falling, squashed) is its own */
#pragma once
#include <math.h>
#include "styles_defaults.h"
static inline float edge_most(float r, float R) { return R * (STY_GLASS_EDGE / 180) - r; }   /* how far from the middle a ball's own may be */
/* How far past the edge a ball is, 0 if it isn't; nx, ny: the way out, there where it touches */
static inline float edge_past(float x, float y, float r, float R, float *nx, float *ny) {
    const float d2 = x * x + y * y, m = edge_most(r, R); if (d2 <= 0 || (m > 0 && d2 <= m * m)) return 0; const float d = sqrtf(d2); *nx = x / d; *ny = y / d; return d - m;
}
/* What goes out there is turned back in, with bounce of its speed: 0 stops it, 1 keeps all of it */
static inline void edge_back(float *vx, float *vy, float nx, float ny, float bounce) { const float v = *vx * nx + *vy * ny; if (v > 0) { *vx -= (1 + bounce) * v * nx; *vy -= (1 + bounce) * v * ny; } }
