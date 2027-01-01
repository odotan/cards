/* circle-tour.js: What is Jonemo?, the guide on the first page: a few scenes, each a moving picture with a sentence under it. What is in them is shared/tour.js, the device plays the same in main/tour.c.
   It comes by itself once, when nobody touches the first page for a while, and by the line there at any time; About has the same line (opens), with a wallet open too, and from there it leads back to About. A swipe to the side turns to another scene, a tap ends it; only the words with a line under them open a page to read, and the way back from there leads to the same scene.
   js/circle.js calls window.CIRCLE_TOUR(api) once; screens: tour and term; line: what the first page shows; step: once a frame there. */
window.CIRCLE_TOUR = api => {
  'use strict';
  const T = window.SHARED_TOUR, N = T.scenes.length, ST = window.SHARED_STYLES, A = ST.about, P = ST.long_page, L = ST.scroll_text.read, RO = window.CIRCLE_SCROLL(api).make(), RD = window.SCROLL_TEXT.reader(RO), tr = window.WORDS.say, soft = t => t * t * (3 - 2 * t), DEG = Math.PI / 180;
  const q = { i: 0, t: 0, in: 0, from: -1, was: 0, came: false, page: '', link: null, line: null, left: false, seen: 1 };   // seen: how much of the line on the first page is there: it makes room for his mouth while he says something
  // where something is at t, from its list of [seconds, ...]: between two of them softly
  function at(list, t, rest) {
    let b = list.findIndex(p => p[0] > t); if (b < 0) b = list.length; const p = list[Math.max(0, b - 1)], n = list[Math.min(b, list.length - 1)], u = n[0] > p[0] ? soft(Math.min(1, Math.max(0, (t - p[0]) / (n[0] - p[0])))) : 1, of = (l, i) => l[i + 1] === undefined ? rest[i] : l[i + 1];
    return rest.map((_, i) => of(p, i) + (of(n, i) - of(p, i)) * u);
  }
  const WHERE = [180, 180, 1, 1];
  function shapes(x, list, c) {
    for (const s of list) { const col = c[s[s.length - 1]], run = (w, color) => { x.strokeStyle = color; x.lineWidth = w; x.lineCap = x.lineJoin = 'round'; x.beginPath(); };
      if (s[0] === 'c') { x.fillStyle = col; x.beginPath(); x.arc(s[1], s[2], s[3], 0, 7); x.fill(); }
      else if (s[0] === 'l') { run(s[1], c[s[2]]); for (let i = 3; i < s.length; i += 2) x.lineTo(s[i], s[i + 1]); x.stroke(); }
      else if (s[0] === 'b') { x.fillStyle = col; x.beginPath(); x.roundRect(s[1], s[2], s[3], s[4], s[5]); x.fill(); }
      else if (s[0] === 'a') { run(s[6], col); x.arc(s[1], s[2], s[3], s[4] * DEG, s[5] * DEG); x.stroke(); }
      else if (s[0] === 'q') { x.fillStyle = c[1]; const u = s[3]; x.beginPath(); T.code.forEach((row, j) => { for (let i = 0; i < row.length; i++) if (row[i] === '1') { let e = i; while (row[e + 1] === '1') e++; x.rect(s[1] + i * u, s[2] + j * u, (e - i + 1) * u + .05, u + .05); i = e; } }); x.fill(); } }
  }
  function art(x, scene, t, c, a0) {
    const m = scene.move || [0, 0, 1];
    for (const o of scene.art) {
      const s = o.loop ? t % o.loop : t, [X, Y, k, a] = at(o.at, o.eyes ? t : s, WHERE); if (a <= .01 || k <= .01) continue; const K = k * m[2]; x.save(); x.globalAlpha = a0 * a; x.translate(180 + (X - 180) * m[2] + m[0], 140 + (Y - 140) * m[2] + m[1]);
      if (o.text) { x.font = api.font('500', o.px); x.fillStyle = c[o.ink === undefined ? 1 : o.ink]; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(o.text, 0, 0); x.restore(); continue; }
      x.scale(K, K); if (o.pic) shapes(x, T.pics[o.pic], c);
      if (o.ring) { const [r, w] = o.ring, [v] = at(o.fill, t, [0]); x.lineWidth = w; x.strokeStyle = c[2]; x.beginPath(); x.arc(0, 0, r, 0, 7); x.stroke(); if (v > 0) { x.strokeStyle = c[1]; x.lineCap = 'round'; x.beginPath(); x.arc(0, 0, r, -Math.PI / 2, (2 * v - .5) * Math.PI); x.stroke(); } }
      if (o.eyes) { const r = o.eyes, [lx, ly] = at(o.look, s, [0, 0]), blink = o.shut !== undefined && t > o.shut || (t + .4) % 3.7 < .13; for (const e of [-1, 1]) { const ex = e * r * 1.13; x.beginPath();
        if (blink) { x.strokeStyle = c[1]; x.lineWidth = Math.max(2 / K, r * .16); x.lineCap = 'round'; x.arc(ex, -r * .2, r * .8, 20 * DEG, 160 * DEG); x.stroke(); continue; }
        x.fillStyle = c[3]; x.arc(ex, 0, r, 0, 7); x.fill(); if (c[3] !== c[1]) { x.strokeStyle = c[1]; x.lineWidth = 1.6 / K; x.stroke(); } x.fillStyle = c[4]; x.beginPath(); x.arc(ex + lx * r * .46, ly * r * .46, r * .45, 0, 7); x.fill(); } }
      x.restore();
    }
  }
  const lum = h => { const n = parseInt(h.slice(1), 16); return .3 * (n >> 16) + .59 * (n >> 8 & 255) + .11 * (n & 255); };
  function colors() { const { paper, ink } = api.theme(), light = lum(paper) > lum(ink); return [paper, ink, api.mix(api.hx(paper), api.hx(ink), .35), light ? paper : ink, light ? ink : paper]; }   // the last two: his eyes, the ball in the lighter one always
  // the rows of a scene, as they are written in English, and in another language broken anew
  function rowsOf(x, s) { const say = s.say.join(' '), l = tr(say); return l === say ? s.say : window.CIRCLE_ROWS.of(x, l, { y: T.rows.low - 180 - (s.say.length - 1) * T.rows.step, lh: T.rows.step, R: 180, high: T.rows.px * .4, most: 324 }); }
  function words(x, s, ink, a, mine) {
    x.font = api.font('500', T.rows.px); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.globalAlpha = a; const rows = rowsOf(x, s), link = s.link && tr(s.link.text); if (mine) q.link = null;
    rows.forEach((l, i) => { const y = T.rows.low - (rows.length - 1 - i) * T.rows.step; x.fillText(l, 180, y); const at = link ? l.indexOf(link) : -1; if (at < 0) return; const w = x.measureText(l).width, w0 = x.measureText(l.slice(0, at)).width, w1 = x.measureText(link).width, X = LANG.rtl ? 180 + w / 2 - w0 - w1 : 180 - w / 2 + w0; x.fillRect(X, y + A.under, w1, Math.max(1, A.line)); if (mine) q.link = { x: X + w1 / 2, y, w: w1 / 2 }; });
  }
  function start(i = 0) { Object.assign(q, { i, t: 0, in: 0, from: -1, was: 0 }); tell(); }
  function tell() { api.said(tr(T.scenes[q.i].say.join(' '))); }
  function turn(d) { const i = q.i + d; if (i < 0) return; if (i >= N) { end(); return; } Object.assign(q, { from: q.i, was: q.t, i, t: 0, in: 0 }); tell(); }
  function end() { if (!q.left && api.screen() === 'tour') { q.left = true; api.back(); } }
  function tick(dt) { if (q.left) return; api.awake(); q.t += dt; q.in = api.calm() ? 1 : Math.min(1, q.in + dt / T.fade_s); if (q.t >= T.scenes[q.i].s) turn(1); }
  function paint(x, cx, cy, R) {
    const c = colors(), a0 = x.globalAlpha, draw = (i, t, a) => { if (a <= 0) return; art(x, T.scenes[i], t, c, a0 * a); words(x, T.scenes[i], c[1], a0 * a, i === q.i); }; x.translate(cx - R, cy - R); x.scale(R / 180, R / 180);
    const u = q.in * 2; if (u < 1 && q.from >= 0) draw(q.from, q.was, 1 - u); else draw(q.i, q.t, q.from < 0 ? q.in : u - 1); if (u < 1 && q.from >= 0) q.link = null;
  }
  const inGlass = (a, c) => { const { cx, cy, R } = api.circle(); return [(a - cx) / R * 180 + 180, (c - cy) / R * 180 + 180]; }, onLink = (a, c) => { const [X, Y] = inGlass(a, c), l = q.link; return l && Math.abs(Y - l.y) < A.touch && Math.abs(X - l.x) < l.w + A.touch / 2; };
  const reads = () => { q.page = T.scenes[q.i].link.opens; q.t = Math.min(q.t, T.scenes[q.i].s - 6); RO.reset(); window.CLICK.play(); api.said(tr(T.pages[q.page].text)); api.open('term'); };
  const grab = (a, c) => { let b = a, d = c; return { move(X, Y) { b = X; d = Y; }, up(X, Y, lost) { if (lost) return; if (X !== undefined) { b = X; d = Y; } const { R } = api.circle(), dx = (b - a) / R * 180, dy = (d - c) / R * 180; if (Math.abs(dx) > T.swipe && Math.abs(dx) > Math.abs(dy)) { turn(dx < 0 ? 1 : -1); return; } if (Math.hypot(dx, dy) > T.swipe) return; if (onLink(a, c)) reads(); else end(); } }; };
  const read = (x, cx, cy, R) => { const k = R / 180, ink = api.theme().ink, p = T.pages[q.page]; if (!p) return; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.font = api.font('600', P.title_px * k); x.fillText(tr(p.title), cx, cy + A.top * R);
    RD.draw(x, [tr(p.text)], { cx, top: cy + P.top * R, low: cy + P.low * R, w: window.SCROLL_TEXT.wide(90 * (P.top + P.low), L.step) * k, step: L.step * k, font: api.font('400', L.px * k), ink }); };
  const opens = () => { start(); q.left = false; api.open('tour'); };
  // the line on the first page, and the wait there
  const line = (x, cx, cy, R) => { const k = R / 180, l = T.line, y = cy + l.y * k + api.lower(), a0 = x.globalAlpha; if (q.seen <= 0) { q.line = null; return; } x.font = api.font('500', l.px * k); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.theme().ink; const t = tr(l.text), w = x.measureText(t).width; x.globalAlpha = a0 * q.seen; x.fillText(t, cx, y); x.fillRect(cx - w / 2, y + A.under * k, w, Math.max(1, A.line * k)); x.globalAlpha = a0; q.line = { x: cx, y, w: w / 2 + A.touch * k }; };
  const onLine = (a, c) => { const { R } = api.circle(); return q.line && Math.abs(c - q.line.y) < A.touch * R / 180 && Math.abs(a - q.line.x) < q.line.w; };
  const home = { paint: line, spot: (a, c) => onLine(a, c) ? { move() {}, up(b, d, lost) { if (!lost && onLine(b === undefined ? a : b, d === undefined ? c : d)) { q.came = true; window.CLICK.play(); opens(); } } } : null, tick: dt => { q.seen = Math.max(0, Math.min(1, q.seen + (api.speaks() ? -dt : dt) / .25)); if (!q.came && api.here() && api.idle() >= T.line.wait_s) { q.came = true; opens(); } }, keys: () => [{ label: T.line.text, act: () => { q.came = true; opens(); } }] };
  return { home, start, opens, probe: q, circle: () => api.circle(), screens: {
    tour: () => ({ map: true, title: '', full: true, no_eyes: true, paint, grab, tick, balls: [], keys: () => [{ label: 'Next', act: () => turn(1) }] }),
    term: () => ({ map: true, clear: P.low, title: '', paint: read, grab: (a, c) => RO.grab(a, c), turns: R => ({ y: { at: RO.y / R, lo: 0, hi: RO.max / R, page: RO.page / R, to: v => RO.at(v * R) } }), balls: [] }) } };
};
