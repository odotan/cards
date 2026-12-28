// circle-dome.js - Display > Dome: circles that look curved, like a pin badge (Ofir 2026-12-26 02:54): the round screen round its rim, and
// each marble and coin (03:09). A point turned toward the light goes toward its own color's light tone, one turned away toward its deep
// tone, never toward black or white, which looked hollow on light screens (03:05). Numbers: shared/styles.js dome; the puck has the same
// in main/dome.c. Pictures are worked out once for each color and strength and kept.
(() => {
  const D = window.SHARED_STYLES.dome, SHEET = 540, KEEP = 14e6, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), hex = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
  const dots = (x, y) => { let v = 0; for (let b = 0; b < 3; b++) { const p = x >> b & 1, q = y >> b & 1; v = v << 2 | (q ? (p ? 1 : 3) : (p ? 2 : 0)); } return (v + .5) / 64; };   // mixes the two nearest shades, so that no bands show
  // the highlight on a pale circle: all of it straight toward the light, a part of it on the rest of the half that is lit, none on the half that is turned away
  const lit = (face, all, toward) => { const t = cl((face - D.lit[0]) / (D.lit[1] - D.lit[0])); return t * t * (3 - 2 * t) * (all + (1 - all) * toward); };
  function curve(x, y, G) {   // x, y in radii from the middle, down being more: 1 where it faces the light, -1 away from it
    const L = Math.hypot(x, y), r = Math.min(1, L); if (r <= G.from) return 0;
    const u = (r - G.from) / (1 - G.from) * D.steep, round = (1 - Math.sqrt(1 - u * u)) / (1 - Math.sqrt(1 - D.steep ** 2)), face = (x * D.light[0] + y * D.light[1]) / L;
    const ring = Math.exp(-(((r - G.shine) / G.width) ** 2)) * cl(u * 4), toward = Math.max(0, face) ** (G.tight ?? D.tight), all = G.all || 0;
    // one curve for every circle, pale or dark (Ofir 2026-12-26 08:59, 09:03, on Game, iPod and Elasticity: "It doesn't have the right shading"): up to 1.1.430 a dark one had only
    // a thin ring all round. A dark color's light tone goes further up from it (dome.dark.up), so that its highlight is as easy to see as a pale one's
    return G.look !== 'screen' ? ring * lit(face, all, toward) - round * Math.max(0, (1 - face) / 2) ** D.away : ring * toward - round * (1 - face) / 2;
  }
  // ---------- the two tones of a color, worked out in OKLab, where equal steps look equal ----------
  const lin = v => (v /= 255) <= .04045 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4, unlin = v => 255 * (v <= .0031308 ? 12.92 * v : 1.055 * v ** (1 / 2.4) - .055);
  function lab(c) {
    const [r, g, b] = c.map(lin), l = Math.cbrt(.4122214708 * r + .5363325363 * g + .0514459929 * b), m = Math.cbrt(.2119034982 * r + .6806995451 * g + .1073969566 * b), s = Math.cbrt(.0883024619 * r + .2817188376 * g + .6299787005 * b);
    return [.2104542553 * l + .793617785 * m - .0040720468 * s, 1.9779984951 * l - 2.428592205 * m + .4505937099 * s, .0259040371 * l + .7827717662 * m - .808675766 * s];
  }
  function unlab(L, a, b) {   // a color the screen can't show loses color until it can
    for (let k = 1; ; k -= .05) {
      const l = (L + (.3963377774 * a + .2158037573 * b) * k) ** 3, m = (L - (.1055613458 * a + .0638541728 * b) * k) ** 3, s = (L - (.0894841775 * a + 1.291485548 * b) * k) ** 3;
      const q = [4.0767416621 * l - 3.3077115913 * m + .2309699292 * s, -1.2684380046 * l + 2.6097574011 * m - .3413193965 * s, -.0041960863 * l - .7034186147 * m + 1.707614701 * s];
      if (k <= 0 || q.every(v => v > -1e-4 && v < 1.0001)) return q.map(v => unlin(cl(v)));
    }
  }
  function tone(c, light, up = D.up) {
    const [L, a, b] = lab(c), over = Math.max(0, L + D.up - D.top);
    if (light) { const to = Math.max(L, Math.min(D.top, L + up)), k = .4 + .6 * (L < 1 ? (1 - to) / (1 - L) : 0); return unlab(to, a * k, b * k); }
    const to = Math.max(.02, L - D.down[0] - D.down[1] * L - over * D.deeper), k = (to / (L || 1) + 1) / 2 * (1 + D.rich * L), top = Math.max(...c) || 1, [, A, B] = lab(c.map(v => v * (v / top) ** D.warm)), C = Math.hypot(a, b);
    const z = Math.max(C * k, Math.min(D.least, 5 * C) * cl((L - .5) / .3)) / (Math.hypot(A, B) || 1); return unlab(to, A * z, B * z);
  }
  // every circle's edge, the screen's, a marble's, an edge circle's, an arc's and a coin's, is D.edge per cent of its own width (Ofir 2026-12-26 06:44: "let's make everything 7.5%. Everything").
  // The screen's own rim is lit from the top left; every other circle has one curve, and a dark one a lighter highlight. The highlight keeps its place in the edge
  const shapes = new Map(), kind = c => lab(hex(c))[0] < D.dark_below ? 'dark' : 'pale';
  // A big one's edge is no wider than edge_most of the screen, in steps, so that a circle that grows doesn't need a new picture in every frame
  const RIMS = [.127, .105, .087, .064, .045, .03, .02], rimOf = r => { const e = 2 * D.edge / 100, w = r > 0 ? D.edge_most / r : e; return w >= e ? e : RIMS.reduce((a, b) => Math.abs(b - w) < Math.abs(a - w) ? b : a, e); };
  function shape(G, small, e = 2 * D.edge / 100) {   // e: how wide the edge is, in its own radii
    const key = G + (small ? ' small' : '') + ' ' + e; let s = shapes.get(key); if (s) return s; const o = D[G], q = e / (1 - o.from); s = { ...o, key, look: G, from: 1 - e, shine: 1 - (1 - o.shine) * q, width: o.width * q, spots: small ? 3 : 1 }; shapes.set(key, s); return s;
  }
  // ---------- the pictures ----------
  const much = { light: 1, dark: 1, curve: 0 };   // Settings > Colors > Shading: the light side and the dark side, 1 as drawn here; curve: 0 every circle comes out towards you, 1 every one goes in, 2 the dark ones go in
  // One that goes in is the same picture turned half round: its light edge is at the bottom right (Ofir 2026-12-28: to try them going in, the dark ones one way and the light ones the other)
  const goesIn = c => much.curve === 1 || much.curve === 2 && kind(c) === 'dark', lie = (g, p, X, Y, R, c) => { if (!goesIn(c)) { g.drawImage(p, X - R, Y - R, 2 * R, 2 * R); return; } g.save(); g.translate(X, Y); g.rotate(Math.PI); g.drawImage(p, -R, -R, 2 * R, 2 * R); g.restore(); };
  const made = new Map(), curves = new Map(); let kept = 0;   // kept: how many pixels all the pictures have; the oldest go past KEEP
  function field(W, G) {   // G: a shape. A coin's edge can be a dot or two wide: each dot is then the middle of nine spots in it, or the highlight would break up
    const key = W + ' ' + G.key; let f = curves.get(key); if (f) return f; f = new Float32Array(W * W); const m = G.spots;
    for (let y = 0, i = 0; y < W; y++) for (let x = 0; x < W; x++, i++) { const X = (x + .5) / W * 2 - 1, Y = (y + .5) / W * 2 - 1; if (Math.hypot(X, Y) < G.from - 1.5 / W) continue; let v = 0; for (let j = 0; j < m * m; j++) v += curve(X + ((j % m + .5) / m - .5) * 2 / W, Y + ((Math.floor(j / m) + .5) / m - .5) * 2 / W, G); f[i] = v / m / m; }
    if (curves.size > 24) curves.delete(curves.keys().next().value); curves.set(key, f); return f;
  }
  // The tones alone, as see-through as the curve is flat: the circle's own color shows under them. W: the circle's width
  // live: a color that is another one in every frame (the color globe's page) has one picture, drawn over again, and keeps nothing
  let one = null; const spots = f => f.at = f.at || Uint32Array.from(f.keys()).filter(i => f[i]);
  function picture(W, color, k, G, live) {
    const key = [W, color, k, G.key, much.light, much.dark].join(); if (live && !made.has(key)) return liveOne(W, color, k, G, key); let c = made.get(key); if (c) { made.delete(key); made.set(key, c); return c; }
    c = document.createElement('canvas'); c.width = c.height = W; const g = c.getContext('2d'), I = g.createImageData(W, W), d = I.data, f = field(W, G), own = hex(color), T = [tone(own, false), tone(own, true, G.up)], s = D.strengths[k];
    for (let y = 0, i = 0; y < W; y++) for (let x = 0; x < W; x++, i += 4) { const v = f[y * W + x], q = v * s * (v > 0 ? much.light : much.dark); if (!q) continue; const t = T[q > 0 ? 1 : 0]; d[i] = t[0]; d[i + 1] = t[1]; d[i + 2] = t[2]; d[i + 3] = Math.floor(255 * Math.abs(q) + dots(x & 7, y & 7)); }
    g.putImageData(I, 0, 0); made.set(key, c); kept += W * W; for (const [n, o] of made) { if (kept <= KEEP) break; made.delete(n); kept -= o.width * o.height; o.width = o.height = 0; } return c;
  }
  function liveOne(W, color, k, G, key) {
    if (!one || one.W !== W) { const c = document.createElement('canvas'); c.width = c.height = W; const g = c.getContext('2d'); one = { W, c, g, I: g.createImageData(W, W), key: '' }; } if (one.key === key) return one.c;
    const f = field(W, G), at = spots(f), d = one.I.data, own = hex(color), low = tone(own, false), high = tone(own, true, G.up), up = 255 * D.strengths[k] * much.light, down = 255 * D.strengths[k] * much.dark; if (one.f !== f) { d.fill(0); one.f = f; }
    for (let j = 0; j < at.length; j++) { const p = at[j], v = f[p], t = v > 0 ? high : low, i = p * 4; d[i] = t[0]; d[i + 1] = t[1]; d[i + 2] = t[2]; d[i + 3] = Math.floor((v > 0 ? v * up : -v * down) + DOTS[(p / W & 7) << 3 | p % W & 7]); }
    one.key = key; one.g.putImageData(one.I, 0, 0); return one.c;
  }
  const DOTS = Float32Array.from({ length: 64 }, (q, i) => dots(i & 7, i >> 3));
  window.CIRCLE_DOME = {
    curve, tone, shape, kind, much, lab, unlab,
    // a round screen's own ground, its middle at X, Y, of radius R and color c, once it is filled and before anything is drawn on it. q: a code that is on it, or
    // nothing: its left, top, right and bottom in radii from the middle
    lay(g, X, Y, R, c, k, q, live) {
      if (R < 2) return; const G = shape('screen'), bands = q && Math.hypot(Math.max(-q[0], q[2]), Math.max(-q[1], q[3])) > G.from - D.code_soft ? 5 : 0, put = () => lie(g, picture(SHEET, c, k, G, live), X, Y, R, c);
      g.save(); g.beginPath(); g.arc(X, Y, R, 0, Math.PI * 2); g.clip(); if (!bands) put();
      // a wide edge stays off the code, and gets less and less in a band round it
      const box = m => { const a = X + (q[0] - m) * R, b = Y + (q[1] - m) * R, w = (q[2] - q[0] + 2 * m) * R, h = (q[3] - q[1] + 2 * m) * R; g.rect(a, b, w, h); }, a0 = g.globalAlpha;
      for (let i = 0; i < bands; i++) { g.save(); g.beginPath(); const far = j => D.code_clear + D.code_soft * j / bands; if (i === bands - 1) g.rect(X - 2 * R, Y - 2 * R, 4 * R, 4 * R); else box(far(i + 1)); box(far(i)); g.clip('evenodd'); g.globalAlpha = a0 * (i + 1) / bands; put(); g.restore(); }
      g.restore();
    },
    // over a filled circle at x, y of radius r and color c, at strength k. screen: it is the round screen itself. px: how many of the screen's own pixels a small one is across; none: a big one, or one that grows. R: the screen's radius
    edge(g, x, y, r, c, k, px, screen, R) { const W = px ? Math.min(SHEET, Math.max(64, Math.ceil(px / 64) * 64)) : SHEET; g.save(); g.beginPath(); g.arc(x, y, r, 0, Math.PI * 2); g.clip(); lie(g, picture(W, c, k, shape(screen ? 'screen' : kind(c), W < SHEET, screen ? undefined : rimOf(r / R))), x, y, r, c); g.restore(); },
  };
})();
