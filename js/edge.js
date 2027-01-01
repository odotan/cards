/* edge.js: the one edge of the round screen, for everything that bounces off it or rests on it: how far out a ball may be, whether it is past that, and how it is turned back. main/edge.h is the same on Jonemo;
   where the edge is: shared/styles.js glass. Lengths are from the middle of the screen, whose radius is R: 1, 180 or pixels. How a thing goes on from there (straight, falling, squashed) is its own.
   EDGE.most(r, R)          how far from the middle a ball's own may be
   EDGE.past(x, y, r, R)    null, or how far past the edge a ball is, by, and the way out there, nx, ny
   EDGE.back(b, e, bounce)  what goes out there is turned back in, with bounce of its speed: 0 stops it, 1 keeps all of it. Plain script, no library. */
window.EDGE = (() => {
  'use strict';
  const at = window.SHARED_STYLES.glass.edge / 180, most = (r, R) => R * at - r;
  return {
    most, past: (x, y, r, R) => { const d = Math.hypot(x, y), by = d - most(r, R); return by > 0 && d > 0 ? { by, nx: x / d, ny: y / d } : null; },
    back: (b, e, bounce) => { const v = b.vx * e.nx + b.vy * e.ny; if (v > 0) { b.vx -= (1 + bounce) * v * e.nx; b.vy -= (1 + bounce) * v * e.ny; } },
  };
})();
