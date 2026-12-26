  /* His lashes and his nose, as Ofir picked them (2026-12-26 06:49: "eyelashes B", "make them shorter", less "prominent"; 06:50: "I like the A nose"; 06:52: perfectly round, "the circular").
     07:08: "short, open, and short, closed": the open ones stand out as little as the shut ones. A lash is a round brush along a curve, in radii of an eye. It grows from the lid's edge, so it goes down with it */
  const LASH = { at: [.1, .5, .92], len: [.2, .26, .31], open: [.16, .19, .21], r: [.06, .032], turn: [.72, 1], line: .1 };
  const NOSE = { y: 1.06, r: .225 };
  const curve = (p, n) => Array.from({ length: n + 1 }, (_, i) => { const t = i / n, v = 1 - t; return [0, 1].map(m => p[0][m] * v * v + 2 * p[1][m] * v * t + p[2][m] * t * t); });
  function lashes(x, at, e, u, shut, lidY, grow) {   // grow: how much of them is out; at(u, v): a point from the eye's middle; u: which side is outward; shut: 0 to 1; lidY(q): the lid's edge
    // they stand up on the lid for as long as his eye is open at all; when it falls shut they draw in and come out again downwards, never lying across the edge
    const s = Math.max(0, Math.min(1, (shut - LASH.turn[0]) / (LASH.turn[1] - LASH.turn[0]))), down = s > .5, k = Math.abs(2 * s - 1) * Math.max(0, grow); if (k < .08) return;
    LASH.at.forEach((q, i) => { const X = mx(Math.sin(q), q * .95, shut), m = [X, Math.max(-Math.sqrt(Math.max(0, 1 - X * X)), lidY(X))], l = (down ? LASH.len[i] + LASH.line : LASH.open[i]) * k;
      const d = down ? [(.05 + .35 * q) * l, .95 * l] : [Math.sin(q) * l, -Math.cos(q) * l], a = [m[0] + d[0] * .75, m[1] + d[1] * .75];
      const line = curve([m, a, [a[0] + d[0] * .05 + (down ? .15 : .3) * l, a[1] + d[1] * .05 - (down ? 0 : .25) * l]], 36);
      x.beginPath(); line.forEach((p, j) => { const [X, Y] = at(u * p[0], p[1]), r = mx(LASH.r[0], LASH.r[1], j / 36) * e; x.moveTo(X + r, Y); x.arc(X, Y, r, 0, TAU); }); x.fill(); });
  }
  function nose(x, to, e, grow) { const [X, Y] = to(0, NOSE.y); x.beginPath(); x.arc(X, Y, Math.max(0, NOSE.r * e * grow), 0, TAU); x.fill(); }
