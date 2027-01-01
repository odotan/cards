/* roam.js: circles that must not be hit by chance: they go across the screen's circle like balls, straight on, until they bounce off its edge, off the words over them or off each other, each time a little another way and at
   another pace. Jonemo has the same in main/roam.c, from the same numbers, shared/styles.js roam. Lengths are px of the 360 glass from its middle, times are seconds. It draws nothing.
   ROAM.ball(x, y, r, much)     one that starts there, some way or other; much: how fast, beside the usual. Its still: a finger is on it, or it is done with; gone: it isn't there
   ROAM.step(L, dt, top, low)   between top and low they stay
   ROAM.beside(x, y, out, r, edge, L)   the way, in radians, in which a disc of radius r stands best, out from x, y: on the glass, clear of the boxes L ([left, top, right, bottom]), rather over a finger than under it. Plain script, no library. */
window.ROAM = (() => {
  'use strict';
  const S = window.SHARED_STYLES.roam, rnd = (a, b) => a + (b - a) * Math.random(), goes = (b, way) => { const v = b.much * rnd(...S.speed); b.vx = v * Math.cos(way); b.vy = v * Math.sin(way); };
  function off(b, nx, ny) {                                   // nx, ny: the way back in from what it touches. Never along the edge, where it would hang
    const q = b.vx * nx + b.vy * ny; if (q >= 0) return; const out = Math.atan2(ny, nx); let to = Math.atan2(b.vy - 2 * q * ny, b.vx - 2 * q * nx) + rnd(-S.turn, S.turn) - out;
    to -= Math.round(to / (2 * Math.PI)) * 2 * Math.PI; goes(b, out + Math.max(-S.widest, Math.min(S.widest, to)));
  }
  function inside(b, top, low) {
    const d = Math.hypot(b.x, b.y), R = S.rim - b.r; if (d > R && d > 0) { const nx = -b.x / d, ny = -b.y / d; b.x = -nx * R; b.y = -ny * R; off(b, nx, ny); }
    if (b.y + b.r > low) { b.y = low - b.r; off(b, 0, -1); } if (b.y - b.r < top) { b.y = top + b.r; off(b, 0, 1); }
  }
  function beside(x, y, out, r, edge, L) {
    let best = Infinity, got = -Math.PI / 2;
    for (let i = 0; i < 48; i++) {
      const u = Math.floor((i + 1) / 2) * (i & 1 ? 1 : -1) * 2 * Math.PI / 48, a = -Math.PI / 2 + u, X = x + out * Math.cos(a), Y = y + out * Math.sin(a); let bad = .1 * Math.abs(u) / Math.PI + .6 * Math.max(0, Math.sin(a)) + 20 * Math.max(0, Math.hypot(X, Y) + r - edge) / r;
      for (const [x0, y0, x1, y1] of L) bad += 2 * Math.max(0, r + 2 - Math.hypot(Math.max(0, x0 - X, X - x1), Math.max(0, y0 - Y, Y - y1))) / r; if (bad < best) { best = bad; got = a; }
    }
    return got;
  }
  return {
    beside, ball: (x, y, r, much) => { const b = { x, y, r, much, still: false }; goes(b, rnd(0, 2 * Math.PI)); return b; },
    step(L, dt, top, low) {
      for (const b of L) if (!b.still && !b.gone) { b.x += b.vx * dt; b.y += b.vy * dt; inside(b, top, low); }
      L.forEach((p, i) => L.slice(i + 1).forEach(q => {
        if (p.gone || q.gone) return; const dx = q.x - p.x, dy = q.y - p.y, d = Math.hypot(dx, dy), n = p.r + q.r + S.gap - d; if (n <= 0 || !d) return;
        for (const [b, s] of [[p, -1], [q, 1]]) if (!b.still) { const much = p.still || q.still ? 1 : .5, nx = s * dx / d, ny = s * dy / d; b.x += nx * n * much; b.y += ny * n * much; off(b, nx, ny); inside(b, top, low); }
      }));
    },
  };
})();
