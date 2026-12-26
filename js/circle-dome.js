// circle-dome.js - Display > Dome: circles that look curved, like a pin badge (Ofir 2026-12-26 02:54): the round screen round its rim, and
// each marble and coin (03:09). A point turned toward the light goes toward its own color's light tone, one turned away toward its deep
// tone, never toward black or white, which looked hollow on light screens (03:05). Numbers: shared/styles.js dome; the puck has the same
// in main/dome.c. Pictures are worked out once for each color and strength and kept.
(() => {
  const D = window.SHARED_STYLES.dome, SHEET = 540, KEEP = 14e6, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), hex = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
  const dots = (x, y) => { let v = 0; for (let b = 0; b < 3; b++) { const p = x >> b & 1, q = y >> b & 1; v = v << 2 | (q ? (p ? 1 : 3) : (p ? 2 : 0)); } return (v + .5) / 64; };   // mixes the two nearest shades, so that no bands show
  function curve(x, y, G) {   // x, y in radii from the middle, down being more: 1 where it faces the light, -1 away from it
    const L = Math.hypot(x, y), r = Math.min(1, L); if (r <= G.from) return 0;
    const u = (r - G.from) / (1 - G.from) * D.steep, round = (1 - Math.sqrt(1 - u * u)) / (1 - Math.sqrt(1 - D.steep ** 2)), face = (x * D.light[0] + y * D.light[1]) / L;
    return Math.exp(-(((r - G.shine) / G.width) ** 2)) * Math.max(0, face) ** D.tight * cl(u * 4) - round * (1 - face) / 2;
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
  function tone(c, light) {
    const [L, a, b] = lab(c), over = Math.max(0, L + D.up - D.top);
    if (light) { const to = Math.max(L, Math.min(D.top, L + D.up)), k = .4 + .6 * (L < 1 ? (1 - to) / (1 - L) : 0); return unlab(to, a * k, b * k); }
    const to = Math.max(.02, L - D.down[0] - D.down[1] * L - over * D.deeper), k = (to / (L || 1) + 1) / 2 * (1 + D.rich * L), top = Math.max(...c) || 1, [, A, B] = lab(c.map(v => v * (v / top) ** D.warm)), C = Math.hypot(a, b);
    const z = Math.max(C * k, Math.min(D.least, 5 * C) * cl((L - .5) / .3)) / (Math.hypot(A, B) || 1); return unlab(to, A * z, B * z);
  }
  // ---------- the pictures ----------
  const made = new Map(), curves = new Map(); let kept = 0;   // kept: how many pixels all the pictures have; the oldest go past KEEP
  function field(W, G) {   // G: glass, marble or coin
     const key = W + ' ' + G; let f = curves.get(key); if (!f) { f = new Float32Array(W * W); for (let y = 0, i = 0; y < W; y++) for (let x = 0; x < W; x++) f[i++] = curve((x + .5) / W * 2 - 1, (y + .5) / W * 2 - 1, D[G]); curves.set(key, f); } return f; }
  // The tones alone, as see-through as the curve is flat: the circle's own color shows under them. W: the whole circle's width; x0, y0, w: only that square of it
  function picture(W, color, k, G, x0, y0, w) {
    const key = [W, color, k, G, x0, y0, w].join(); let c = made.get(key); if (c) { made.delete(key); made.set(key, c); return c; }
    w = w || W; x0 = x0 || 0; y0 = y0 || 0; c = document.createElement('canvas'); c.width = c.height = w; const g = c.getContext('2d'), I = g.createImageData(w, w), d = I.data, f = field(W, G), own = hex(color), T = [tone(own, false), tone(own, true)], s = D.strengths[k];
    for (let y = 0, i = 0; y < w; y++) for (let x = 0; x < w; x++, i += 4) { const X = x + x0, Y = y + y0, q = X < 0 || Y < 0 || X >= W || Y >= W ? 0 : f[Y * W + X] * s; if (!q) continue; const t = T[q > 0 ? 1 : 0]; d[i] = t[0]; d[i + 1] = t[1]; d[i + 2] = t[2]; d[i + 3] = Math.floor(255 * Math.abs(q) + dots(X & 7, Y & 7)); }
    g.putImageData(I, 0, 0); made.set(key, c); kept += w * w; for (const [n, o] of made) { if (kept <= KEEP) break; made.delete(n); kept -= o.width * o.height; o.width = o.height = 0; } return c;
  }
  window.CIRCLE_DOME = {
    curve, tone,
    // the glass (its middle X, Y and radius R) over a circle at x, y of radius r and color c, once that is filled and before its writing
    // still: a small one that never moves, like My colors' ring of colors, has a small picture of its own part
    lay(g, X, Y, R, x, y, r, c, k, still) {
      if (R < 2 || Math.hypot(x - X, y - Y) + r < R * D.glass.from) return; g.save(); g.beginPath(); g.arc(x, y, r, 0, Math.PI * 2); g.clip(); const z = SHEET / (2 * R);
      if (still) { const x0 = Math.floor((x - r - X + R) * z), y0 = Math.floor((y - r - Y + R) * z), w = Math.ceil(2 * r * z) + 2; g.drawImage(picture(SHEET, c, k, 'glass', x0, y0, w), X - R + x0 / z, Y - R + y0 / z, w / z, w / z); }
      else g.drawImage(picture(SHEET, c, k, 'glass'), X - R, Y - R, 2 * R, 2 * R); g.restore();
    },
    // over a filled marble or coin; px: how many of the screen's own pixels it is across
    ball(g, x, y, r, c, k, px, coin) { const W = Math.min(SHEET, Math.max(64, Math.ceil(px / 64) * 64)); g.save(); g.beginPath(); g.arc(x, y, r, 0, Math.PI * 2); g.clip(); g.drawImage(picture(W, c, k, coin ? 'coin' : 'marble'), x - r, y - r, 2 * r, 2 * r); g.restore(); },
  };
})();
