/* clock-faces.js: the time on the screensaver (Settings > Display > Screensaver), in five ways, with whoever was chosen there in it:
   0 his two hands show it, 1 a plain clock with bars, 2 two circles go round, 3 digits as big as the glass lets them be, 4 he juggles the digits.
   window.CLOCK_SMALL is the time in small digits, where his eyes stand on a page.
   window.CLOCK_FACE(opt) answers { step, paint }: 0, 0 is the middle of the glass and its radius 180. The web app and the device run the same lines (esp32/tools/js_pages.mjs). Plain script, no library. */
(() => {
  'use strict';
  const DARK = '#1C2841', LIGHT = '#C8D3EB', HALF = '#7A859D', PT = window.SHARED_STYLES.hand, TAU = 2 * Math.PI;
  // DARK: the page, a step beside the base blue; LIGHT: what is written on it, a step beside the base light blue; HALF: quieter. On the device they are the page he comes over, with its shade, and its own second color (main/js/jscanvas.h)
  const cl = v => Math.max(0, Math.min(1, v)), mix = (a, b, k) => a + (b - a) * k, ease = v => { const k = cl(v); return k * k * (3 - 2 * k); }, px = (a, r) => Math.sin(a) * r, py = (a, r) => -Math.cos(a) * r;

  /* The digits, each one pen line in a box of 60 by 100: where it starts, then a corner (two numbers) or a curve (six) each, and nothing in the last where it closes */
  const DIGITS = [
    [[30, 0], [52, 0, 60, 22, 60, 50], [60, 78, 52, 100, 30, 100], [8, 100, 0, 78, 0, 50], [0, 22, 8, 0, 30, 0], []],
    [[13, 19], [36, 0], [36, 100]],
    [[3, 26], [5, 9, 16, 0, 30, 0], [46, 0, 57, 11, 57, 27], [57, 41, 48, 52, 34, 66], [2, 100], [60, 100]],
    [[4, 16], [9, 5, 18, 0, 30, 0], [45, 0, 55, 10, 55, 24], [55, 38, 45, 47, 26, 47], [47, 47, 59, 57, 59, 73], [59, 89, 46, 100, 29, 100], [15, 100, 5, 93, 0, 81]],
    [[44, 100], [44, 0], [0, 70], [62, 70]],
    [[54, 0], [11, 0], [7, 45], [14, 38, 22, 35, 31, 35], [48, 35, 60, 48, 60, 67], [60, 87, 47, 100, 29, 100], [15, 100, 5, 93, 0, 82]],
    [[46, 0], [22, 17, 1, 41, 1, 68], [1, 87, 13, 100, 30, 100], [47, 100, 59, 87, 59, 69], [59, 51, 47, 39, 31, 39], [18, 39, 6, 47, 2, 61]],
    [[1, 0], [59, 0], [22, 100]],
    [[30, 47], [15, 47, 5, 37, 5, 24], [5, 10, 15, 0, 30, 0], [45, 0, 55, 10, 55, 24], [55, 37, 45, 47, 30, 47], [13, 47, 1, 57, 1, 73], [1, 89, 13, 100, 30, 100], [47, 100, 59, 89, 59, 73], [59, 57, 47, 47, 30, 47], []],
    [[14, 100], [38, 83, 59, 59, 59, 32], [59, 13, 47, 0, 30, 0], [13, 0, 1, 13, 1, 31], [1, 49, 13, 61, 29, 61], [42, 61, 54, 53, 58, 39]]
  ];
  window.CLOCK_DIGITS = DIGITS;
  // digit n with its middle at x, y: h how high, pen how thick, turned by r, sx: how wide it shows (a coin that turns over); rim: another line round it in the ground's color
  function digit(g, n, x, y, h, pen, ink, r, sx, rim) {
    const k = h / 100; g.save(); g.translate(x, y); if (r) g.rotate(r); g.scale(k * Math.max(.04, sx), k); g.translate(-30, -50); g.lineCap = g.lineJoin = 'round';
    g.beginPath(); DIGITS[n].forEach((q, i) => { if (!i) g.moveTo(q[0], q[1]); else if (q.length === 2) g.lineTo(q[0], q[1]); else if (q.length === 6) g.bezierCurveTo(q[0], q[1], q[2], q[3], q[4], q[5]); else g.closePath(); });
    if (rim) { g.strokeStyle = DARK; g.lineWidth = (pen + 9) / k; g.stroke(); } g.strokeStyle = ink; g.lineWidth = pen / k; g.stroke(); g.restore();
  }
  function number(g, v, two, x, y, h, pen, gap, ink) { const wide = h * .6 + gap, both = two || v > 9; if (both) digit(g, Math.floor(v / 10), x - wide / 2, y, h, pen, ink, 0, 1, false); digit(g, v % 10, both ? x + wide / 2 : x, y, h, pen, ink, 0, 1, false); }
  const disc = (g, x, y, r, c) => { if (r <= 0) return; g.fillStyle = c; g.beginPath(); g.arc(x, y, r, 0, TAU); g.fill(); };
  const bar = (g, a, r0, r1, pen, c) => { g.strokeStyle = c; g.lineWidth = pen; g.lineCap = 'round'; g.beginPath(); g.moveTo(px(a, r0), py(a, r0)); g.lineTo(px(a, r1), py(a, r1)); g.stroke(); };
  const ring = (g, x, y, r, w, c) => { g.strokeStyle = c; g.lineWidth = w; g.beginPath(); g.arc(x, y, r, 0, TAU); g.stroke(); };
  const part = (g, a, f) => { const was = g.globalAlpha; g.globalAlpha = was * a; f(); g.globalAlpha = was; };

  /* The time, small, in place of two eyes of radius e with their middle at x, y, or right under them: shared/styles.js live.small. T: t: hours, minutes, and whether one digit has a 0 before it;
     hands: a ring with two hands in place of the digits; size: which of sizes */
  const SMALL = () => window.SHARED_STYLES.live.small, smallHigh = (T, e) => SMALL().high * SMALL().sizes[T.size] * e;
  window.CLOCK_SMALL = (g, T, x, y, e, ink) => {
    const Z = SMALL(), t = T.t, h = smallHigh(T, e);
    if (T.hands) { const d = Z.dial, r = d.r * h, pen = d.pen * r; g.save(); g.translate(x, y); ring(g, 0, 0, r - pen / 2, pen, ink); bar(g, (t[0] % 12 + t[1] / 60) / 12 * TAU, 0, d.hour * r, pen, ink); bar(g, t[1] / 60 * TAU, 0, d.minute * r, pen, ink); disc(g, 0, 0, d.hub * r, ink); g.restore(); return; }
    const w = .6 * h, D = t[0] > 9 || t[2] ? [Math.floor(t[0] / 10), t[0] % 10] : [t[0]], gap = Z.gap * h, mid = Z.colon * h, step = w + gap, all = (D.length + 2) * w + D.length * gap + mid; let at = x - all / 2 + w / 2;
    for (const n of D) { digit(g, n, at, y, h, Z.pen * h, ink, 0, 1, false); at += step; } const edge = at - gap - w / 2; for (const s of [-1, 1]) disc(g, edge + mid / 2, y + s * .2 * h, Z.dot * h, ink);
    for (const [n, i] of [[Math.floor(t[1] / 10), 0], [t[1] % 10, 1]]) digit(g, n, edge + mid + w / 2 + i * step, y, h, Z.pen * h, ink, 0, 1, false);
  };
  window.CLOCK_SMALL.box = (T, e) => { const Z = SMALL(), h = smallHigh(T, e); return T.hands ? [Z.dial.r * h, Z.dial.r * h] : [(2.4 + 2 * Z.gap + Z.colon) / 2 * h, h / 2]; };   // half as wide and half as high as it can be

  /* The seconds, one way for all five: 1 a ball, 2 a ring that fills up, 3 a thin line from the middle, which begins at from. glide: they go evenly, or else they jump. s: with its fraction */
  const EDGE = 172.5, BALL = 5.5, ball = (g, a, r) => { if (r > 0) { disc(g, px(a, EDGE), py(a, EDGE), r + 3.5, DARK); disc(g, px(a, EDGE), py(a, EDGE), r, LIGHT); } };
  let moves = null;   // moves(from): a device that draws gliding seconds itself, anew in each of its own pictures, says yes: then only what stands still of them is here
  function seconds(g, how, glide, s, from) {
    if (how && glide && moves && moves(from)) { if (how === 2) part(g, .16, () => ring(g, 0, 0, 174, 6, LIGHT)); return; }
    const n = Math.floor(s), f = s - n, a = n / 60 * TAU;
    if (how === 1 && !glide) { if (f < .22) ball(g, a - TAU / 60, BALL * (1 - ease(f / .22))); ball(g, a, BALL * (f < .22 ? ease(f / .22) * 1.15 : mix(1.15, 1, ease((f - .22) / .15)))); }
    if (how === 1 && glide) ball(g, s / 60 * TAU, BALL);
    if (how === 2) { const to = glide ? s : n ? n - 1 + ease(f / .22) : 0; part(g, .16, () => ring(g, 0, 0, 174, 6, LIGHT)); g.lineWidth = 6; g.lineCap = 'round'; g.strokeStyle = LIGHT; const top = -TAU / 4; if (s < .8) { g.beginPath(); g.arc(0, 0, 174, ease(s / .8) * TAU + top, TAU + top); g.stroke(); } g.beginPath(); g.arc(0, 0, 174, top, Math.max(.001, to / 60 * TAU) + top); g.stroke(); }
    if (how === 3 && glide) bar(g, s / 60 * TAU, from, 168, 2.6, LIGHT); if (how === 3 && !glide) { const k = f < .14 ? ease(f / .14) * 1.12 : 1 + .12 * Math.exp(-(f - .14) * 22) * Math.cos((f - .14) * 40); bar(g, (n - 1 + k) / 60 * TAU, from, 168, 2.6, LIGHT); }
  }

  /* opt: face; seconds(): how, 0 none; glide(); hour(), minute(), second(): the time now, the seconds with their fraction, so that the hand stands right however long a picture takes; half: the hours go to 12; who: { him(g, x, y, k, p): him as he is, k times his size in his show, p: where he looks and more, middle(g, r, x, y): what of him stands in a round place of radius r and looks there }, or null for nobody */
  window.CLOCK_FACE = opt => {
    moves = opt.moves || null;
    const { who } = opt, hand = (g, H, ink, back) => window.HIS_HAND.draw(g, H, ink, back); let h = opt.hour(), m = opt.minute(), at = opt.second(), turn = 1, old = [0, 0, 0, 0], t = 0, hour = -9; const J = { T: 1.25, fly: .74, X: [-113, -41, 41, 113], Y: [0, -45, -45, 0], up: 74, at: [0, .5, .75, .25] };
    const shown = q => opt.half ? (q % 12 || 12) : q, four = () => { const H = shown(h); return [Math.floor(H / 10), H % 10, Math.floor(m / 10), m % 10]; }, col = four().map(v => ({ n: -1, was: v, v }));
    const dial = () => { const M = m - 1 + ease(turn); return { M: M / 60 * TAU, H: (h % 12 + M / 60) / 12 * TAU }; };

    /* 0: the big hand, filled and near him, is the hour, the small one, a line, out at the edge, the minutes. The finger lies on the line from the middle, so the hand sits a little beside it */
    function arm(g, a, tip, U, full) {
      const side = Math.sin(a) >= -1e-6 ? 1 : -1, off = .17 * U * side, line = full ? 1.9 : 1.1, x = px(a, tip - 1.2 * U) + off * Math.cos(a), y = py(a, tip - 1.2 * U) + off * Math.sin(a), H = w => ({ x, y, r: a, side, U, shut: 1, point: 1, line: w });
      hand(g, H(line + 69.6 / U), DARK, DARK); hand(g, H(line), LIGHT, full ? LIGHT : DARK); if (!full) return;
      g.save(); g.translate(x, y); g.rotate(a); g.scale(side * U, U); g.strokeStyle = DARK; g.lineWidth = .1; g.lineCap = 'round'; for (const [p, q] of PT.folds) { g.beginPath(); g.moveTo(p[0], p[1]); g.lineTo(q[0], q[1]); g.stroke(); } g.beginPath(); g.moveTo(-.29, .06); g.lineTo(-.155, .19); g.stroke(); g.restore();
    }
    function hands(g, s) {
      const T = dial(), quiet = opt.seconds(), glide = opt.glide(); if (quiet > 1) seconds(g, quiet, glide, s, who ? 74 : 12);
      for (let i = 0; i < 12; i++) disc(g, px(i * TAU / 12, 174.5), py(i * TAU / 12, 174.5), i % 3 ? 2.6 : quiet ? (quiet === 2 ? 2.9 : 4) : 5, i % 3 || quiet ? HALF : LIGHT);
      if (who) who.him(g, 0, 5, .44, { px: px(T.M, .8), py: py(T.M, .8), mc: .8, mw: .9 }); else disc(g, 0, 0, 7, LIGHT); arm(g, T.M, 165, 23.5, false); arm(g, T.H, 125, 29.5, true); if (quiet === 1) seconds(g, quiet, glide, s, 0);
    }
    // 1
    function bars(g, s) {
      const T = dial(); for (let i = 0; i < 60; i++) if (i % 5) disc(g, px(i * TAU / 60, 171), py(i * TAU / 60, 171), 1.4, HALF); else if (i % 15) bar(g, i * TAU / 60, 147, 160, 6, LIGHT); else number(g, i / 5 || 12, false, px(i * TAU / 60, 149), py(i * TAU / 60, 149), 27, 5.4, 5, LIGHT);
      seconds(g, opt.seconds(), opt.glide(), s, 43); bar(g, T.M, 43, 121, 17, DARK); bar(g, T.M, 43, 121, 9, LIGHT); bar(g, T.H, 43, 82, 27, DARK); bar(g, T.H, 43, 82, 19, LIGHT); if (who) who.middle(g, 40, 15, px(T.M, 1), py(T.M, 1)); else disc(g, 0, 0, 9, LIGHT);
    }
    // 2: the big one is the hour and says which, the small one the minutes
    function rolling(g, s) {
      const T = dial(); part(g, .2, () => { ring(g, 0, 0, 72, 3, LIGHT); ring(g, 0, 0, 138, 3, LIGHT); }); for (let i = 0; i < 12; i++) disc(g, px(i * TAU / 12, 138), py(i * TAU / 12, 138), i % 3 ? 3 : 5.5, HALF); seconds(g, opt.seconds(), opt.glide(), s, 43);
      const X = px(T.H, 72), Y = py(T.H, 72), x = px(T.M, 138), y = py(T.M, 138); disc(g, X, Y, 40, DARK); disc(g, X, Y, 36, LIGHT); number(g, shown(h), false, X, Y, 34, 7, 8, DARK); disc(g, x, y, 34, DARK); ring(g, x, y, 28.3, 3.5, LIGHT); number(g, m, true, x, y, 25, 5, 6, LIGHT);
      if (who) who.middle(g, 32, 11.5, px(T.M, 1), py(T.M, 1));
    }
    // 3: the hours thick, the minutes thin. A digit that changes turns over like a coin
    function big(g, s) {
      const now = four(), half = turn < .5; seconds(g, opt.seconds(), opt.glide(), s, 148); const wide = turn < 1 ? Math.abs(Math.cos(ease(turn) * Math.PI)) : 1, one = opt.half && now[0] === 0 && (!half || old[0] === 0);
      now.forEach((v, i) => { if (one && !i) return; digit(g, half ? old[i] : v, one && i === 1 ? 0 : i % 2 ? 46 : -46, i < 2 ? -90 : 90, 88, i < 2 ? 19 : 10, LIGHT, 0, old[i] === v ? 1 : wide, false); }); if (who) who.middle(g, 40, 23.5, .3, -.2); else { disc(g, -16, 0, 8, LIGHT); disc(g, 16, 0, 8, LIGHT); }
    }
    /* 4: every digit goes up and down in its own column, so the four always stand in their order. Each hand has two columns, and serves them in turn. A digit that changes turns over at the top of its throw; at a full hour all four stay up for a round, both his hands go wide, and they turn over together */
    function column(i, target) {
      const { T, fly } = J, q = col[i]; let n = Math.floor(t / T - J.at[i]), u = t / T - J.at[i] - n, y = J.Y[i], r = 0, sx = 1; if (n === hour + 1 && u + 1 < 1 + fly) { n = hour; u += 1; } const up = n === hour, k = u / (up ? 1 + fly : fly), air = k < 1 && n >= 0;
      if (n > q.n) { q.n = n; q.was = q.v; if (!(n < hour)) q.v = target; } let v = q.v;
      if (air) {
        const p = up ? k < .21 ? k / .42 : k > .79 ? .5 + (k - .79) / .42 : .5 : k, over = up ? cl((t / T - hour - 1.12) / .24) : cl((k - .36) / .28); y -= J.up * 4 * p * (1 - p); r = (i % 2 ? 1 : -1) * .16 * Math.sin(k * TAU) * (up ? .5 : 1); if (up && p === .5) y += 3 * Math.sin(t * 9 + i);
        if (q.v !== q.was) { sx = Math.abs(Math.cos(over * Math.PI)); if (over < .5) v = q.was; }
      } else if (n >= 0) y += 9 * Math.sin(Math.PI * (u - fly) / (1 - fly));
      return { x: J.X[i], y, r, sx, v, air, top: air ? 1 - Math.abs(y - (J.Y[i] - J.up)) / J.up : 0 };
    }
    function juggles(g, s) {
      const { T, fly } = J, now = four(), D = now.map((v, i) => column(i, v)), hold = 1 - fly; seconds(g, opt.seconds(), opt.glide(), s, 148); let lx = 0, ly = 0, sum = 0, wide = 0; for (const d of D) { const w = Math.max(.05, d.top) ** 3; lx += d.x * w; ly += w; sum += w; }
      const H = [-1, 1].map(e => {
        const a = e < 0 ? 0 : 3, b = e < 0 ? 1 : 2, n = Math.floor(t / T - J.at[a]), u = t / T - J.at[a] - n, Y = i => D[i].air ? J.Y[i] : D[i].y, way = (i, j, k) => [mix(D[i].x, D[j].x, ease(k)), mix(Y(i), Y(j), ease(k)) + 10 * Math.sin(Math.PI * k)];
        const p = u < .5 - hold ? way(a, b, u / (.5 - hold)) : u < .5 ? [D[b].x, Y(b)] : u < fly ? way(b, a, (u - .5) / (fly - .5)) : [D[a].x, Y(a)], free = t / T - (hour + J.at[a] + .5), k = hour >= 0 ? ease(Math.min(cl(free / .22), cl((fly + .5 - free) / .2))) : 0; if (e < 0) wide = k;
        return { x: mix(p[0], e * 132, k), y: mix(p[1] + 51, 62, k), r: k * e * (.3 + .16 * Math.sin(t * 14)), side: e, U: 27, shut: 0, point: 0 };
      });
      const tap = t / T * 4 % 1; who.him(g, 0, 92, .47, { px: Math.max(-1, Math.min(1, lx / sum / 85)) * .75, py: -.85 + .1 * wide, lean: .045 * Math.sin(t / T * TAU * 2) * (1 - wide), nod: 5 * Math.exp(-tap * 5) * (1 - wide), bl: mix(.35, .95, wide), br: mix(.35, .95, wide), mw: mix(.85, .75, wide), mc: mix(.75, .6, wide), mo: .5 * wide });
      for (let i = 0; i < 2; i++) disc(g, 0, -92 + i * 30 - 5 * Math.abs(Math.sin((t / T + i * .25) * TAU)), 6.5, LIGHT); for (const q of H) hand(g, q, LIGHT, DARK); for (const d of D) digit(g, d.v, d.x, d.y, 66, 13, LIGHT, d.r, d.sx, true);
    }
    return {
      step(dt) {
        t += dt; turn = Math.min(1, turn + dt * 2); at = opt.second();
        const H = opt.hour(), M = opt.minute(); if (H !== h || M !== m) { old = four(); h = H; m = M; turn = 0; if (!M && opt.face === 4) hour = Math.floor(t / J.T) + 1; }
      },
      paint(g) { const s = at, f = opt.face; if (f === 0) hands(g, s); else if (f === 1) bars(g, s); else if (f === 2) rolling(g, s); else if (f === 3 || !who) big(g, s); else juggles(g, s); },
    };
  };
})();
