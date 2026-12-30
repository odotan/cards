/* circle-sim.js: Extras > Advanced > Simulator: every setting of how the circles move and lie, tried on real ones, as they are set.
   Where there is room beside the round screen all of them stand there, left of it; else one at a time stands over the circles, and a swipe on its name brings the next.
   window.CIRCLE_SIM(api) answers its screen. The settings are shared/menu.js screens.sim, the sizes shared/styles.js sim. Plain script, no library. */
window.CIRCLE_SIM = api => {
  'use strict';
  const tr = window.WORDS.say, Z = window.SHARED_STYLES.sim, T = window.SHARED_MENU.screens.sim, ROWS = T.rows.map(q => ({ ...q, ...api.rows[q.id] })), N = ROWS.length, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)); let at = 0, seen = 0, drag = null;
  const wide = () => { const { cx, R } = api.circle(), room = cx / R - 1; return room * R >= Z.beside_px ? room : 0; };
  const slide = (r, x, y, len) => ({ key: r.id, x, y, len, up: false, k: wide() ? Z.thin : 1, reach: Z.reach, get: r.get, set: r.set, steps: r.steps });
  const beside = room => { const len = Math.min(Z.beside_len, room - .24), x = -1 - room / 2, y = i => (i - (N - 1) / 2 - .5) * Z.beside_row; return { len, x, y, list: ROWS.map((r, i) => slide(r, x, y(i), len)) }; };
  const S = api.slider(() => { const room = wide(); return room ? beside(room).list : [slide(ROWS[at], Z.x, Z.y, Z.len)]; });
  function paint(x, cx, cy, R, ...m) {
    const room = wide(), say = (t, X, Y, px, w, al = 1, to = 'center') => { x.globalAlpha = al; x.font = api.font(w, px); x.textAlign = to; x.fillText(t, cx + X * R, cy + Y * R); x.globalAlpha = 1; };
    x.save(); x.textBaseline = 'middle'; x.fillStyle = api.pair()[1]; say(tr(T.title), 0, Z.title_y, Z.title_px, '600');
    if (room) { x.restore(); return; }
    seen += (at - seen) * Math.min(1, api.dt() * Z.pace); if (Math.abs(at - seen) < .002) seen = at; const off = seen + (drag ? drag.by : 0);
    ROWS.forEach((r, i) => { const d = i - off; if (Math.abs(d) < 1.6 && (Math.abs(d) < .5 || Z.x + d * Z.apart < Z.reset[0] - .2)) say(Math.abs(d) < .5 ? tr(r.label) + '  ' + r.text(r.get()) : tr(r.label), Z.x + d * Z.apart, Z.name_y, Z.name_px, '600', cl(1 - Math.abs(d) * Z.dim) * (Math.abs(d) < .5 ? 1 : .8)); });
    for (let i = 0; i < N; i++) { x.globalAlpha = i === at ? 1 : .35; x.beginPath(); x.arc(cx + (Z.x + (i - (N - 1) / 2) * Z.dot) * R, cy + Z.dots_y * R, Z.dot_r * R, 0, 7); x.fill(); } x.restore(); defaults(x, cx + Z.reset[0] * R, cy + Z.reset[1] * R, R, api.pair()[1]); S.paint(x, cx, cy, R, ...m);
  }
  function defaults(x, X, Y, R, ink) { api.sign(X, Y - Z.sign_up * R, Z.sign * R, ink); x.save(); x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = api.font('600', Z.sign_px); x.fillText(tr(T.reset), X, Y + Z.sign_word * R); x.restore(); }
  const resetAt = room => room ? [beside(room).x, beside(room).y(N - 1) + Z.beside_reset] : Z.reset;
  function besides(x, cx, cy, R) {   // on the page itself, left of the round screen
    const room = wide(); if (!room) return; const B = beside(room), ink = api.outside(), say = (t, X, Y, w, to, al) => { x.globalAlpha = al; x.font = api.font(w, Math.min(Z.px, B.len * R * Z.beside_fit)); x.textAlign = to; x.fillText(t, cx + X * R, cy + Y * R); };
    x.save(); x.textBaseline = 'middle'; x.fillStyle = ink; ROWS.forEach((r, i) => { const Y = B.y(i) - Z.beside_word; const [a, b] = LANG.rtl ? [1, -1] : [-1, 1], side = v => v < 0 ? 'left' : 'right'; say(tr(r.label), B.x + a * B.len / 2, Y, '600', side(a), 1); say(r.text(r.get()), B.x + b * B.len / 2, Y, '500', side(b), .8); }); x.restore(); api.paintIn(ink, () => S.paint(x, cx, cy, R)); const [X, Y] = resetAt(room); defaults(x, cx + X * R, cy + Y * R, R, ink);
  }
  function grab(a, c) {
    const { cx, cy, R } = api.circle(), Y = (c - cy) / R, [rx, ry] = resetAt(wide()); if (Math.hypot((a - cx) / R - rx, Y - ry) < Z.sign_reach) return { up: (p, q, lost) => { if (!lost && Math.hypot(p - a, q - c) < Z.sign_reach * R) reset(); } }; const low = Y > Z.y + Z.reach && Y < Z.dots_y + Z.dots_touch; if (!wide() && (Y < (Z.name_y + Z.y) / 2 + .02 && Y > Z.title_y || low)) {
      drag = { by: 0 }; return { move: p => { drag.by = -(p - a) / R / Z.apart; api.awake(); }, up: (p, q, lost) => { const by = drag ? drag.by : 0; drag = null; if (lost) return; seen += by; at = cl(Math.abs(by) < .06 ? low ? Math.round(((a - cx) / R - Z.x) / Z.dot + (N - 1) / 2) : at + (Math.abs((a - cx) / R - Z.x) < Z.apart * .5 ? 0 : Math.sign((a - cx) / R - Z.x)) : Math.round(at + by + Math.sign(by) * .3), 0, N - 1); api.awake(); } }; }
    return S.grab(a, c);
  }
  const reset = () => { ROWS.forEach(r => r.back && r.back()); api.awake(); };
  return { reset, screens: { sim: () => ({ map: true, title: '', no_eyes: true, clear: wide() ? Z.clear_beside : Z.clear, inside: Z.inside[wide() ? 1 : 0], tick: raw => { S.tick(raw); api.tick(); }, leave: () => { S.leave(); drag = null; api.enter(); }, paint, besides, grab, balls: api.balls(T.demo, wide) }) }, probe: { get at() { return at; }, set at(v) { at = seen = v; } } };
};
