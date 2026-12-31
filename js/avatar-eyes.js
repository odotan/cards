/* avatar-eyes.js: the eyes of the avatar he made, small and in the colors of the page they stand on, where Jonemo's own eyes are otherwise (js/circle-face.js draw). The fifteen kinds of js/avatar-parts.js eyes; js/avatar-draw.js eye() has
   them large, on his face. The device draws the same from esp32/main/him.c other_eye(). Plain script, no library.
   x: a canvas; K: { s: which kind, c: their color, size: 0 to 1 }; m: -1 the left one, 1 the right one; cx, cy, e: its middle and its radius; shut: 0 to 1; px, py: where it looks; ink, dark: the page's two colors, back: its own fill there */
window.AVATAR_EYE = (x, K, m, cx, cy, e, shut, px, py, ink, dark, back) => {
  'use strict';
  const L = h => { const v = parseInt(h.slice(1), 16); return ((v >> 16) * .3 + (v >> 8 & 255) * .59 + (v & 255) * .11) / 255; }, TAU = 2 * Math.PI, c = K.c, page = back || dark, day = L(dark) > L(ink), light = day ? dark : ink, deep = day ? ink : dark, near = Math.abs(L(c) - L(dark)) < .2;   // near: its color can hardly be told from the page, so it gets a line round it
  let kind = K.s; if (kind === 10) { if (m > 0) shut = 1; kind = 1; } const k = e * (.88 + .16 * K.size) * ([0, 0, .86, 0, 0, 0, 0, 0, 0, .88, 0, .88][kind] || 1), u = px * .28, v = py * .28;
  const disc = (a, b, r, q) => { x.beginPath(); x.arc(a, b, r, 0, TAU); x.fillStyle = q; x.fill(); }, line = (w, q, p) => { x.beginPath(); x.moveTo(p[0], p[1]); if (p.length === 6) x.quadraticCurveTo(p[2], p[3], p[4], p[5]); else x.lineTo(p[2], p[3]); x.lineWidth = w; x.strokeStyle = q; x.stroke(); };
  const ball = r => { if (day) { disc(0, 0, r, ink); disc(0, 0, r - .1, light); } else disc(0, 0, r, light); }, poly = (pts, q, w) => { x.beginPath(); pts.forEach(([a, b], i) => { if (i) x.lineTo(a, b); else x.moveTo(a, b); }); x.closePath(); if (w) { x.lineWidth = w; x.strokeStyle = q; x.stroke(); } else { x.fillStyle = q; x.fill(); } };
  const curve = (a, p, b, n) => { const o = []; for (let i = 0; i < n; i++) { const t = i / n, w = 1 - t; o.push([a[0] * w * w + 2 * p[0] * w * t + b[0] * t * t, a[1] * w * w + 2 * p[1] * w * t + b[1] * t * t]); } return o; };
  x.save(); x.translate(cx, cy); x.scale(k, k); x.lineCap = x.lineJoin = 'round';
  if (kind === 7) line(.3, ink, [-.9, .35, 0, -1.15, .9, .35]);
  else if (shut > .75) line(.24, ink, [-.9, 0, 0, .75, .9, 0]);
  else {
    x.save(); x.scale(1, 1 - shut * .9);
    if (kind === 0) { if (near) disc(0, 0, 1.08, ink); disc(0, 0, near ? .94 : 1, c); disc(u, v, .44, L(c) < .55 ? light : deep); }
    else if (kind === 6) { if (near) ball(.86); disc(u, v, .55, c); }
    else if (kind === 13) { if (near) disc(0, 0, 1.08, ink); disc(0, 0, near ? .94 : 1, c); for (const [a, b] of [[-.28, -.28], [.28, -.28], [-.28, .28], [.28, .28]]) disc(a, b, .16, L(c) < .55 ? light : deep); }
    else if (kind === 9 || kind === 11) {
      const o = []; if (kind === 9) for (let i = 0; i < 10; i++) { const a = i / 10 * TAU - TAU / 4, q = i % 2 ? .585 : 1.3; o.push([Math.cos(a) * q, Math.sin(a) * q]); }
      else for (let i = 0; i < 28; i++) { const t = i % 14 / 14, w = 1 - t, r = 1.25, one = i < 14, p = one ? [[0, .9], [-1.5, -.1], [-.8, -1.15], [0, -.42]] : [[0, -.42], [.8, -1.15], [1.5, -.1], [0, .9]], z = n => (p[0][n] * w * w * w + 3 * p[1][n] * w * w * t + 3 * p[2][n] * w * t * t + p[3][n] * t * t * t) * r; o.push([z(0), z(1)]); }
      if (near) poly(o, ink, .42); poly(o, c); if (kind === 9) poly(o, c, .2);
    } else if (kind === 12) { ball(1); x.beginPath(); for (let i = 0; i <= 40; i++) { const a = i / 40 * 2.3 * TAU, q = .8 * i / 40; if (i) x.lineTo(Math.cos(a) * q, Math.sin(a) * q); else x.moveTo(0, 0); } x.lineWidth = .17; x.strokeStyle = Math.abs(L(c) - L(light)) < .2 ? deep : c; x.stroke(); }
    else if (kind === 3 || kind === 8) { const o = curve([-1.15, m * .22], [-.1, -1.25], [1.15, -m * .22], 14).concat(curve([1.15, -m * .22], [.1, 1.1], [-1.15, m * .22], 14)); if (day || near && kind === 8) poly(o, ink, .2); poly(o, kind === 8 ? c : light); if (kind === 8) { const s = []; for (let i = 0; i < 20; i++) s.push([u + .16 * Math.cos(i / 20 * TAU), v * .3 + .46 * Math.sin(i / 20 * TAU)]); poly(s, L(c) < .3 ? light : deep); } else { disc(u, v * .35, .5, c); if (L(c) > .25) disc(u, v * .35, .26, deep); } }
    else { const R = kind === 2 ? 1.28 : 1; ball(R); disc(u, v, kind === 2 ? .92 : .62, c); if (L(c) > .25) disc(u, v, kind === 2 ? .5 : .32, deep); disc(u - .22 * R, v - .26 * R, .17 * R, light); }
    x.restore();
    if (kind === 4) for (const [a, l] of [[-.45, .42], [-.85, .46], [-1.25, .4]]) { const q = m > 0 ? a : TAU / 2 - a, C = Math.cos(q), S = Math.sin(q); line(.17, ink, [C * 1.02, S * 1.02, C * (1.02 + l), S * (1.02 + l) - .06]); }
    if (kind === 3) line(.16, ink, [-1.12, m * .2, -.05, -1.22, 1.12, -m * .2]); if (kind === 4) line(.16, ink, [-1.12, -.05, -.05, -1.95, 1.12, -.05]);
    if (kind === 14) { poly([[-1.15 * m, -.2], [-1.15 * m, -1.2], [1.15 * m, -1.2], [1.15 * m, -.75]], page); line(.17, ink, [-1.1 * m, -.15, 1.1 * m, -.72]); }
    if (kind === 5) { const o = []; for (let i = 0; i <= 20; i++) o.push([-1.08 * Math.cos(i / 20 * TAU / 2), -1.08 * Math.sin(i / 20 * TAU / 2)]); poly(o, page); line(.15, ink, [-1.02, 0, 1.02, 0]); }
  }
  x.restore();
};
