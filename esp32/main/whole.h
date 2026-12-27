/* whole.h - sums in whole numbers for a chip that has no other kind (the C3): there each sum with a point in it takes about a hundred steps, in whole numbers a few.
   A fix is a number in 65536ths. */
#pragma once
#include <stdint.h>
typedef int32_t fix;
#define FIX1 65536
static inline fix fix_of(float v) { return (fix)(v < 0 ? v * FIX1 - .5f : v * FIX1 + .5f); }
static inline fix fmul(fix a, fix b) { return (fix)(((int64_t)a * b) >> 16); }
static inline uint32_t root32(uint32_t v) {                 /* the whole part of the root */
    uint32_t r = 0, b = 1u << 30; while (b > v) b >>= 2;
    for (; b; b >>= 2) if (v >= r + b) { v -= r + b; r = (r >> 1) + b; } else r >>= 1;
    return r;
}
static inline fix root_of(int64_t v) {                      /* v: a square, in 65536ths of 65536ths; good to 1 part in 32768 */
    if (v <= 0) return 0; const uint32_t hi = (uint32_t)(v >> 32); if (!hi) return (fix)root32((uint32_t)v);
    const int s = (33 - __builtin_clz(hi)) & ~1; return (fix)(root32((uint32_t)(v >> s)) << (s / 2));
}
static inline int fix_down(fix v) { return v >> 16; }
static inline int fix_up(fix v) { return (v + FIX1 - 1) >> 16; }
