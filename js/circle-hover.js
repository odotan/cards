/* circle-hover.js: where his two eyes stand on a screen that has no face of its own. They have three places: near the top on the middle line, at the right on the middle line, and the very middle; a page has one of them as its own. They are as big as the room lets them be and never over a word: they get smaller first,
   then take the next of the three that is free, then stand on a circle; where that has no room they are wherever there is some.
   The puck does the same in main/ui.c, his eyes on every screen; the numbers are shared/styles.js hover, for a round screen 360 across, from its middle. Plain script, no library.
   CIRCLE_HOVER.look(draw): draw(canvas context, n) puts what may not be covered on an empty picture n across; what comes back knows where it is free.
   CIRCLE_HOVER.find(seen, circles, now): the best place { x, y, r, on }, on being the circle they stand on or -1, or null; now: where they are, which is kept while it is free; own: the page's own place, 'top', 'right' or 'middle'. */
window.CIRCLE_HOVER = (() => {
  'use strict';
  const H = window.SHARED_STYLES.hover, APART = window.SHARED_STYLES.face.apart || 1.1, N = 180, U = N / 360, half = r => (APART + 1) * r; let g = null; const cv = document.createElement('canvas');
  function look(draw) {
    if (!g) { cv.width = cv.height = N; g = cv.getContext('2d', { willReadFrequently: true }); } g.setTransform(1, 0, 0, 1, 0, 0); g.globalAlpha = 1; g.clearRect(0, 0, N, N); draw(g, N);
    const d = g.getImageData(0, 0, N, N).data, s = new Int32Array((N + 1) * (N + 1)); for (let y = 0; y < N; y++) for (let x = 0, row = 0; x < N; x++) { if (d[(y * N + x) * 4 + 3] > 40) row++; s[(y + 1) * (N + 1) + x + 1] = s[y * (N + 1) + x + 1] + row; } return s;
  }
  const lim = v => Math.max(0, Math.min(N, v));
  function clear(s, x, y, w, h) { const a = lim(Math.floor((x - w + 180) * U)), b = lim(Math.ceil((x + w + 180) * U)), t = lim(Math.floor((y - h + 180) * U)), l = lim(Math.ceil((y + h + 180) * U)), q = N + 1; return s[l * q + b] - s[t * q + b] - s[l * q + a] + s[t * q + a] === 0; }
  let shape = null;   // what stands there: shape(r) says half as wide, how far up and how far down from the middle of his eyes; round: only his two eyes, whose corners are free
  const boxOf = r => shape ? shape(r) : { w: half(r), up: r, down: r, round: true };
  function free(s, circles, x, Y, r, over) {   // how much air there is round them, at the most H.air, or less than 0; and the circle under them
    const B = boxOf(r), w = B.w, h = (B.up + B.down) / 2, y = Y + (B.down - B.up) / 2, cw = B.round ? r * .3 : 0, ch = B.round ? r * .2 : 0; let m = Math.min(H.air, H.rim - Math.hypot(Math.abs(x) + w - cw, Math.abs(y) + h - ch)), on = -1; if (m < 0 || !clear(s, x, y, w + H.off, h + H.off)) return [-1, -1];
    for (let i = 0; i < circles.length && m >= 0; i++) { const c = circles[i], dx = Math.abs(c.x - x), dy = Math.abs(c.y - y), out = Math.hypot(Math.max(0, dx - w), Math.max(0, dy - h)) - c.r - 2, into = c.r - 9 - Math.hypot(dx + w - cw, dy + h - ch); if (over && into > 0) { on = i; m = Math.min(m, into); } else m = Math.min(m, out); }
    if (m > 0) for (let a = H.air; a > 0; a--) if (clear(s, x, y, w + H.off + a, h + H.off + a)) { m = Math.min(m, a); return [m, on]; } return [Math.min(m, 0), on];
  }
  function find(s, circles, now, own = 'top', what = null) {
    shape = what;
    const stays = (from, r, over) => now && now.r >= r - 1 && now.r <= from && (now.on < 0 || over) && (([m, on]) => m >= 0 && on === now.on)(free(s, circles, now.x, now.y, now.r, over));
    const line = ([from, to, over, low], mine) => { for (let r = from; r >= to; r--) {   // near the top, on the middle line
      if (mine && stays(from, r, over)) return now;
      let best = -1, at = null; for (let y = -180 + boxOf(r).up + 4; y <= low; y += 2) { const [m, on] = free(s, circles, 0, y, r, over); if (m < 0) continue; const v = m - (y + 180) * .1 + 30; if (v > best) { best = v; at = { x: 0, y, r, on }; } }
      if (at) return at; } return null; };
    const spot = name => { const [x, y] = H.places[name]; for (let r = H.places_r[0]; r >= H.places_r[1]; r--) if (free(s, circles, x, y, r, false)[0] >= 0) return { x, y, r, on: -1 }; return null; };
    for (const name of [own, ...['top', 'right', 'middle'].filter(n => n !== own)]) { const at = name === 'top' ? line(H.tries[0], own === 'top') : spot(name); if (at) return at; }
    for (const t of H.tries.slice(1)) { const at = line(t, true); if (at) return at; }
    if (now && now.r <= H.any[0] && now.on < 0 && free(s, circles, now.x, now.y, now.r, false)[0] >= 0) return now;
    for (let r = H.any[0]; r >= H.any[1]; r--) {   // the best place anywhere, near the top and the middle where it can be
      let best = -1e9, at = null; for (let y = -180 + boxOf(r).up + 4; y < 180 - boxOf(r).down; y += 3) for (let x = 0; x < 180; x += 4) for (const q of x ? [x, -x] : [0]) { const [m] = free(s, circles, q, y, r, false); if (m < 0) continue; const v = m * 6 - x * .5 - (y + 180) * .25; if (v > best) { best = v; at = { x: q, y, r, on: -1 }; } }
      if (at) return at;
    }
    return null;
  }
  return { look, find };
})();
