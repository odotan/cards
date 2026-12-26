/* circle-globe.js: the color globe, Settings > Colors > My colors > the big color (task 17; Ofir 2026-12-26 09:24: "could I create like a sphere object that I can move around it like a globe, like I
   move around Google Earth... But for the colors", 19:20: "Yeah, build it"). Every color the screen has is somewhere in it:
     round the equator  the most vivid colors, each step along it looking about equally big
     north and south    toward white and toward black
     inward             the slider at the edge: at its top the surface, at its foot the gray core; a color keeps how light it looks on the way
   The surface is the whole outside of the red-green-blue cube, so with the way inward no color is left out. Numbers: shared/styles.js globe. The device draws the same in
   main/globe.c, from a table that its build makes with the first part of this very file (tools/globe_data.mjs). Plain script, no library. */
window.GLOBE = (() => {
  'use strict';
  const TAU = Math.PI * 2, HALF = Math.PI / 2, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v));
  const lin = v => v <= .04045 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4, unlin = v => v <= .0031308 ? 12.92 * v : 1.055 * v ** (1 / 2.4) - .055;
  function lab(c) {   // OKLab, where equal steps look equal; c: 0 to 1
    const [r, g, b] = c.map(lin), l = Math.cbrt(.4122214708 * r + .5363325363 * g + .0514459929 * b), m = Math.cbrt(.2119034982 * r + .6806995451 * g + .1073969566 * b), s = Math.cbrt(.0883024619 * r + .2817188376 * g + .6299787005 * b);
    return [.2104542553 * l + .793617785 * m - .0040720468 * s, 1.9779984951 * l - 2.428592205 * m + .4505937099 * s, .0259040371 * l + .7827717662 * m - .808675766 * s];
  }
  const grayOf = c => unlin(lab(c)[0] ** 3);   // the gray that looks as light as c
  const far = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]);
  // the most vivid color at h, 0 to 6: red, yellow, green, cyan, blue, magenta
  const pure = h => [0, 4, 2].map(o => { const k = ((h + o) % 6 + 6) % 6; return cl(Math.abs(k - 3) - 1); });
  // at way t: -1 black, 0 the vivid color, 1 white
  const along = (h, t) => pure(h).map(v => t < 0 ? v * (1 + t) : v + (1 - v) * t);
  // running sums of how far apart the colors look, turned into places: even(at) goes from a place to a share of the way
  function road(color, n) {
    const sum = [0]; let was = lab(color(0)); for (let i = 1; i <= n; i++) { const now = lab(color(i / n)); sum.push(sum[i - 1] + far(was, now)); was = now; }
    const all = sum[n];
    return {
      to(u) { const v = cl(u) * all; let a = 0, b = n; while (b - a > 1) { const m = a + b >> 1; if (sum[m] <= v) a = m; else b = m; } return (a + (v - sum[a]) / (sum[b] - sum[a] || 1)) / n; },   // share of the way that looks like u
      from(s) { const p = cl(s) * n, a = Math.min(n - 1, Math.floor(p)); return (sum[a] + (sum[a + 1] - sum[a]) * (p - a)) / all; },
    };
  }
  const round = road(s => pure(s * 6), 1536), HUES = 360, down = [], up = [];
  const ways = i => { i = (i % HUES + HUES) % HUES; down[i] ||= road(s => along(i / HUES * 6, -s), 64); up[i] ||= road(s => along(i / HUES * 6, s), 64); return [down[i], up[i]]; };
  // The outside of the cube has edges: at red, yellow, green, cyan, blue and magenta, and all along the equator. Going slower over them, soft of the way to a stop, hides the crease
  const soft = .75, slow = v => v + (v * v * (3 - 2 * v) - v) * soft, unslow = w => { let a = 0, b = 1; for (let i = 0; i < 40; i++) { const m = (a + b) / 2; if (slow(m) < w) a = m; else b = m; } return (a + b) / 2; };
  const slowIn = u => u + (u * u * (2 - u) - u) * soft;   // at the equator only; at the poles as before
  const corners = [0, 1, 2, 3, 4, 5, 6].map(i => round.from(i / 6)), between = (u, f) => { let i = 0; while (i < 5 && u >= corners[i + 1]) i++; const a = corners[i], w = corners[i + 1] - a; return a + f(cl((u - a) / w)) * w; };
  const hueAt = lon => round.to(between(((lon / TAU) % 1 + 1) % 1, slow)) * 6, lonAt = h => between(round.from(((h / 6) % 1 + 1) % 1), unslow) * TAU;
  function wayAt(h, lat) { const p = h / 6 * HUES, i = Math.floor(p), f = p - i, k = lat < 0 ? 0 : 1, u = slowIn(Math.abs(lat) / HALF), t = ways(i)[k].to(u) * (1 - f) + ways(i + 1)[k].to(u) * f; return k ? t : -t; }
  function latOf(h, t) { let a = -HALF, b = HALF; for (let i = 0; i < 40; i++) { const m = (a + b) / 2; if (wayAt(h, m) < t) a = m; else b = m; } return (a + b) / 2; }
  // ---------- a place to its color and back ----------
  function surface(lon, lat) { const h = hueAt(lon); return along(h, wayAt(h, lat)); }
  const mix = (c, g, vivid) => c.map(v => g + (v - g) * vivid);
  function colorAt(lon, lat, vivid) { const c = surface(lon, lat); return mix(c, grayOf(c), vivid).map(v => cl(v)); }
  function placeOf(p, lon0 = 0) {   // p: 0 to 1. A gray has no hue: it keeps lon0
    const least = Math.min(...p), most = Math.max(...p);
    if (most - least < .002) { const h = hueAt(lon0); let a = -HALF, b = HALF; for (let i = 0; i < 40; i++) { const m = (a + b) / 2; if (grayOf(surface(lon0, m)) < p[0]) a = m; else b = m; } return { lon: lon0, lat: (a + b) / 2, vivid: 0 }; }
    // out from a gray through p to the surface: the right gray is the one that looks as light as where that comes out. Too dark a gray comes out near white, too light a one near black
    let from = least, to = most, c = p, k = 1; const out = g => { k = Infinity; for (const v of p) { const d = v - g; if (Math.abs(d) > 1e-12) k = Math.min(k, d > 0 ? (1 - g) / d : g / -d); } c = p.map(v => cl(g + (v - g) * k)); };
    for (let i = 0; i < 48; i++) { const g = (from + to) / 2; out(g); if (grayOf(c) > g) from = g; else to = g; }
    const lo = Math.min(...c), hi = Math.max(...c), t = lo < 1 - hi ? hi - 1 : lo, v = c.map(q => (q - lo) / (hi - lo)), m = v.indexOf(1), h = m === 0 ? v[1] - v[2] : m === 1 ? 2 + v[2] - v[0] : 4 + v[0] - v[1], hh = (h + 6) % 6;
    return { lon: lonAt(hh), lat: latOf(hh, t), vivid: cl(1 / k) };
  }
  // ---------- the table: the surface once, folded flat (an octahedron opened into a square), so that a pixel needs no angle ----------
  // four bytes a place: red, green, blue, and the gray it goes to
  function table(T) {
    const out = new Uint8Array(T * T * 4);
    for (let j = 0, o = 0; j < T; j++) for (let i = 0; i < T; i++, o += 4) {
      let u = (i + .5) / T * 2 - 1, v = (j + .5) / T * 2 - 1; const y = 1 - Math.abs(u) - Math.abs(v); if (y < 0) { const a = (1 - Math.abs(v)) * Math.sign(u), b = (1 - Math.abs(u)) * Math.sign(v); u = a; v = b; }
      const c = surface(Math.atan2(u, v), Math.asin(y / Math.hypot(u, v, y))), g = grayOf(c); for (let k = 0; k < 3; k++) out[o + k] = Math.round(c[k] * 255); out[o + 3] = Math.round(g * 255);
    }
    return { T, px: out };
  }
  return { lab, unlin, grayOf, colorAt, placeOf, surface, table, HALF, TAU };
})();
/* The globe on its page. api: own() the color it starts from; give(color, writing) each new one; pen() the writing's color; calm(), awake(); px() pixels of the screen in one of the
   canvas; much() how strong Display > Dome is, 0 to 1; screen(), up() which page is up, for the keys */
window.CIRCLE_GLOBE = api => {
  'use strict';
  const G = window.GLOBE, DM = window.CIRCLE_DOME, GL = window.SHARED_STYLES.globe, S = GL.slide, RAD = Math.PI / 180, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), ease = t => t * t * (3 - 2 * t), hex = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16)), toHex = c => '#' + c.map(v => Math.round(cl(v, 0, 255)).toString(16).padStart(2, '0')).join('').toUpperCase();
  const at = { lon: 0, lat: 0, vivid: 1 }, spin = { lon: 0, lat: 0, to: null }; let rested = 0;   // rested: for how long nothing has moved
  // ---------- the writing on any color: a deep or a pale one of the same hue, whichever reads better, 7 to 1 where there is one ----------
  const lin = v => (v /= 255) <= .04045 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4, lum = c => .2126 * lin(c[0]) + .7152 * lin(c[1]) + .0722 * lin(c[2]), contrast = (a, b) => { const p = lum(a), q = lum(b); return (Math.max(p, q) + .05) / (Math.min(p, q) + .05); };
  function pen(c) { const [, a, b] = DM.lab(c), C = Math.hypot(a, b) || 1, some = (L, most) => L.map(v => DM.unlab(v, a * Math.min(most, C) / C, b * Math.min(most, C) / C)), deep = some([.3, .24, .18, .1], .05), pale = some([.9, .94, .97, .985], .035), set = contrast(c, deep[3]) >= contrast(c, pale[3]) ? deep : pale; return set.find(q => contrast(c, q) >= 7) || set[3]; }
  function keep() { const c = G.colorAt(at.lon, at.lat, at.vivid).map(v => Math.round(v * 255)); rested = 0; api.awake(); api.give(toHex(c), toHex(pen(c))); }
  function open() { spin.lon = spin.lat = 0; spin.to = null; Object.assign(at, G.placeOf(hex(api.own()).map(v => v / 255), at.lon)); table(); }
  // ---------- its picture ----------
  let tab = null; const table = () => tab = tab || G.table(256);
  const size = () => GL.r * (GL.core + (1 - GL.core) * at.vivid);
  // its own rim turns as the round screen's does (js/circle-dome.js curve), worked out once: straight toward the light, straight away from it, and how much of each a direction has
  let rim = null; function rimOf() {
    if (rim) return rim; const L = DM.shape('screen'), l = window.SHARED_STYLES.dome.light, N = 256, hi = new Float32Array(N + 1), low = new Float32Array(N + 1), to = new Float32Array(N + 1), off = new Float32Array(N + 1), n = Math.hypot(...l), way = (f, r) => { const s = Math.sqrt(Math.max(0, 1 - f * f)); return DM.curve((l[0] * f - l[1] * s) / n * r, (l[1] * f + l[0] * s) / n * r, L); };
    for (let i = 0; i <= N; i++) { const r = L.from + (1 - L.from) * i / N; hi[i] = Math.max(0, way(1, r)); low[i] = -Math.min(0, way(-1, r)); const f = i / N * 2 - 1; to[i] = Math.max(0, f) ** L.tight; off[i] = (1 - f) / 2; }
    return rim = { from: L.from, N, hi, low, to, off, light: l };
  }
  const cv = document.createElement('canvas'); let I = null, was = '';
  function picture(N, R) {   // N across, the globe of radius R in its middle, turned so that lon, lat faces you
    const key = [N, R, at.lon, at.lat, at.vivid, api.much(), DM.much.light, DM.much.dark].join(); if (key === was) return; was = key; if (cv.width !== N || !I) { cv.width = cv.height = N; I = cv.getContext('2d').createImageData(N, N); }
    const { T, px } = table(), H = T / 2, d = I.data, sl = Math.sin(at.lon), cL = Math.cos(at.lon), sa = Math.sin(at.lat), ca = Math.cos(at.lat), s = at.vivid, s1 = 1 - s, c = N / 2, L = rimOf(), most = L.from * L.from, up = api.much() * DM.much.light, down = api.much() * DM.much.dark, F = L.N / (1 - L.from); d.fill(0);
    for (let y = 0; y < N; y++) {
      const Y = -(y + .5 - c) / R, h = (R + .5) ** 2 - (Y * R) ** 2; if (h <= 0) continue; const w = Math.sqrt(h), x1 = Math.min(N - 1, Math.ceil(c + w));
      for (let x = Math.max(0, Math.floor(c - w)); x <= x1; x++) {
        const X = (x + .5 - c) / R, r2 = X * X + Y * Y; let cover = 1, r = 0; if (r2 > most) { r = Math.sqrt(r2); cover = (1 - r) * R + .5; if (cover <= 0) continue; if (cover > 1) cover = 1; }
        const Z = r2 < 1 ? Math.sqrt(1 - r2) : 0, vy = Y * ca + Z * sa, z1 = Z * ca - Y * sa, vx = X * cL + z1 * sl, vz = z1 * cL - X * sl, one = 1 / (Math.abs(vx) + Math.abs(vy) + Math.abs(vz)); let u = vx * one, v = vz * one; if (vy < 0) { const a = (1 - Math.abs(v)) * (u < 0 ? -1 : 1), b = (1 - Math.abs(u)) * (v < 0 ? -1 : 1); u = a; v = b; }
        const o = (Math.min(T - 1, (v + 1) * H | 0) * T + Math.min(T - 1, (u + 1) * H | 0)) * 4, g = px[o + 3] * s1, i = (y * N + x) * 4; let p = px[o] * s + g, q = px[o + 1] * s + g, e = px[o + 2] * s + g;
        if (r) { const n = Math.min(L.N, (r - L.from) * F | 0), f = ((X * L.light[0] - Y * L.light[1]) / r + 1) / 2 * L.N + .5 | 0, v = L.hi[n] * L.to[f] - L.low[n] * L.off[f], k = v * (v > 0 ? up : down); if (k > 0) { const m = Math.min(1, GL.lit * k); p += (255 - p) * m; q += (255 - q) * m; e += (255 - e) * m; } else if (k < 0) { const m = Math.max(0, 1 + GL.deep * k); p *= m; q *= m; e *= m; } }
        d[i] = p + .5; d[i + 1] = q + .5; d[i + 2] = e + .5; d[i + 3] = 255 * cover;
      }
    }
    cv.getContext('2d').putImageData(I, 0, 0);
  }
  const css = c => `rgb(${c.map(v => Math.round(v)).join()})`;
  const FAST = 440, FINE = 1200;   // how many pixels across it is while it moves, and once it rests
  function paint(g, cx, cy, R) {
    const own = hex(api.own()), ink = api.pen(), r = size() * R, X = cx + GL.x * R, Y = cy + GL.y * R, real = 2 * (r + 1) * api.px(), k = Math.min(1, (rested > .15 ? FINE : FAST) / real), N = Math.max(8, Math.ceil(real * k)), u = 2 * (r + 1) / real / k; picture(N, r / u); g.drawImage(cv, X - N * u / 2, Y - N * u / 2, N * u, N * u);
    const a0 = S.from * RAD, a1 = S.to * RAD, run = g.createLinearGradient(0, cy + S.r * R * Math.sin(a1), 0, cy + S.r * R * Math.sin(a0)), arc = () => { g.beginPath(); g.arc(cx, cy, S.r * R, a0, a1); g.stroke(); }; for (let i = 0; i <= 8; i++) run.addColorStop(i / 8, css(G.colorAt(at.lon, at.lat, i / 8).map(v => v * 255)));
    const pc = hex(ink); g.lineCap = 'round'; g.lineWidth = (S.w + 2 * S.line) * R; g.strokeStyle = css(own.map((v, i) => v + (pc[i] - v) * S.line_ink)); arc(); g.lineWidth = S.w * R; g.strokeStyle = run; arc(); g.lineCap = 'butt';
    const a = a1 + (a0 - a1) * at.vivid; g.fillStyle = ink; g.beginPath(); g.arc(cx + S.r * R * Math.cos(a), cy + S.r * R * Math.sin(a), S.knob * R, 0, G.TAU); g.fill();
    g.strokeStyle = ink; g.lineWidth = GL.ring.w * R; g.beginPath(); g.arc(X, Y, GL.ring.r * R, 0, G.TAU); g.stroke();
  }
  // ---------- a finger on it; x, y in radii from the middle of the round screen ----------
  function under(x, y) { const R = size(), X = (x - GL.x) / R, Y = -(y - GL.y) / R, d = X * X + Y * Y; if (d > 1) return null; const Z = Math.sqrt(1 - d), ca = Math.cos(at.lat), sa = Math.sin(at.lat); return { lat: Math.asin(cl(Y * ca + Z * sa, -1, 1)), lon: at.lon + Math.atan2(X, Z * ca - Y * sa) }; }
  function slideTo(x, y) { at.vivid = cl((S.to - Math.atan2(y, x) / RAD) / (S.to - S.from) * 1.05 - .025); keep(); }   // a little past either end still counts as the end
  function turn(dx, dy) { const R = size(); at.lon -= dx / R / Math.max(.35, Math.cos(at.lat)); at.lat = cl(at.lat + dy / R, -G.HALF, G.HALF); keep(); }
  function goTo(q) { spin.to = { ...q, t: api.calm() ? 1 : 0, from: { lon: at.lon, lat: at.lat } }; }
  function grab(a, c, cx, cy, R) {
    const to = (p, q) => [(p - cx) / R, (q - cy) / R]; let [x, y] = to(a, c); const angle = Math.atan2(y, x) / RAD, slide = Math.hypot(x, y) > S.near && Math.abs(angle) < S.reach; if (!slide && Math.hypot(x - GL.x, y - GL.y) > GL.r) return null;
    spin.lon = spin.lat = 0; spin.to = null; if (slide) { slideTo(x, y); return { move: (p, q) => slideTo(...to(p, q)), up() {} }; }
    const x0 = x, y0 = y, h = [[performance.now(), x, y]]; let far = 0;
    return {
      move(p, q) { const [X, Y] = to(p, q), n = performance.now(); far = Math.max(far, Math.hypot(X - x0, Y - y0)); if (far >= GL.tap) turn(X - x, Y - y); if (far >= GL.tap) { x = X; y = Y; } h.push([n, X, Y]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); },
      up(p, q, lost) {
        const n = performance.now(); if (lost) return; if (far < GL.tap) { const u = under(...to(p, q)); if (u) goTo(u); return; }
        const [t0, X0, Y0] = h[0], [t1, X1, Y1] = h[h.length - 1], s = (n - t0) / 1000; if (api.calm() || s < .01 || n - t1 > 80) return; spin.lon = cl((X1 - X0) / s, -GL.fastest, GL.fastest); spin.lat = cl((Y1 - Y0) / s, -GL.fastest, GL.fastest);   // it glides on, as a globe does
      },
    };
  }
  function step(raw) {
    const dt = Math.min(.05, raw); rested += dt;
    if (spin.to) { const q = spin.to; q.t = Math.min(1, q.t + dt * 1000 / GL.turn_ms); const k = ease(q.t); at.lon = q.from.lon + (q.lon - q.from.lon) * k; at.lat = q.from.lat + (q.lat - q.from.lat) * k; if (q.t >= 1) spin.to = null; keep(); }
    else if (spin.lon || spin.lat) { turn(spin.lon * dt, spin.lat * dt); spin.lon *= Math.exp(-GL.drag * dt); spin.lat *= Math.exp(-2 * GL.drag * dt); if (Math.hypot(spin.lon, spin.lat) < GL.still || Math.abs(at.lat) === G.HALF && Math.abs(spin.lon) < GL.still) spin.lon = spin.lat = 0; }
  }
  addEventListener('keydown', e => {   // with a keyboard: the arrows turn it, Page Up and Page Down move the slider
    if (api.screen() !== 'globe' || !api.up()) return; const d = { ArrowLeft: [.045, 0], ArrowRight: [-.045, 0], ArrowUp: [0, .045], ArrowDown: [0, -.045] }[e.key], v = { PageUp: .05, PageDown: -.05 }[e.key]; if (!d && !v) return; e.preventDefault(); spin.lon = spin.lat = 0; spin.to = null; if (d) turn(...d); else { at.vivid = cl(at.vivid + v); keep(); }
  });
  return { open, paint, grab, step, at: () => ({ ...at }), moving: () => !!(spin.to || spin.lon || spin.lat) };
};
