/* circle-reset.js: Settings > General > Reset. Switches for what goes, and one button; then a page that says what that means, with two circles that bounce about (js/roam.js), each to be held for a while; then a
   countdown that can be called off. Nothing is erased before it is over. Words and rows: shared/menu.js reset, numbers: shared/styles.js erase. Jonemo has the same in main/ui.c.
   js/circle.js calls window.CIRCLE_RESET(api) once; api.erase does the erasing. */
window.CIRCLE_RESET = api => {
  'use strict';
  const M = window.SHARED_MENU.screens.reset, E = window.SHARED_STYLES.erase, B = window.SHARED_STYLES.roam, H = window.CIRCLE_HOLD, T = M.words, ROWS = M.rows.filter(q => q.on.includes('web')), tr = window.WORDS.say;
  const on = {}, seen = {}; let dim = 0;                      // on: which switches are; seen: how far each one has slid; dim: how much of the button is lit
  let st = null;                                             // the page that asks: two: the circles, got: which are done, wait: how long the first still counts, on: the one under the finger, or -1, held for so many seconds; left: seconds of the countdown, null before it; part: of the ring round the one that calls it off
  const some = () => ROWS.some(q => on[q.id]), near = (a, b, pace) => api.calm() ? b : a + (b - a) * Math.min(1, api.dt() * pace);
  const pinFirst = then => then();                           // the place of the PIN code: one that is set is asked for before anything here goes on
  const rowY = (i, cy, R) => cy + (E.rows.y + (i + (2 - ROWS.length) / 2) * E.rows.step) * R;   // one alone stands halfway between where two do
  function flip(q) { on[q.id] = !on[q.id]; window.CLICK.play(); api.said(LANG(on[q.id] ? TEXT.pages.name_on : TEXT.pages.name_off, { name: tr(q.label) })); }
  function rows(x, cx, cy, R) {
    const k = api.k(), { ink, paper } = api.theme(), to = LANG.rtl ? -1 : 1, room = (E.rows.x[1] - E.rows.x[0]) * R - 34 * E.rows.switch * R / 188;
    dim = near(dim, some() ? 1 : 0, 12); x.textBaseline = 'middle'; x.textAlign = LANG.rtl ? 'right' : 'left';
    ROWS.forEach((q, i) => {
      const y = rowY(i, cy, R); seen[q.id] = near(seen[q.id] || 0, on[q.id] ? 1 : 0, 14); x.fillStyle = ink; let px = E.rows.px; x.font = api.font('500', px); const t = tr(q.label), w = x.measureText(t).width; if (w > room) x.font = api.font('500', px * room / w);
      x.fillText(t, cx + to * E.rows.x[0] * R, y); api.toggle(cx + to * E.rows.x[1] * R, y, E.rows.switch * R / 188, seen[q.id], ink, paper);
    }); x.textAlign = 'center';
  }
  const grab = (a, c) => { const { cx, cy, R } = api.circle(), at = (X, Y) => ROWS.findIndex((q, i) => Math.abs(Y - rowY(i, cy, R)) < E.rows.step * R / 2 && Math.abs(X - cx) < .85 * R), i = at(a, c); return i < 0 ? null : { move() {}, up(X, Y, lost) { if (!lost && at(X, Y) === i) flip(ROWS[i]); } }; };

  // ---------- both held, one after the other, and then the countdown ----------
  const start = () => { st = { part: 0, two: B.both.r.map((r, i) => window.ROAM.ball(...B.both.at[i], r, B.calm)), got: [false, false], wait: 0, on: -1, held: 0, left: null, pressed: false, over: false, shown: 0 }; };
  function cancel() { api.said(LANG(T.cancel)); window.CLICK.play(); api.back(); }
  const off = { grab: () => { st.pressed = true; return { move() {}, up(a, c, lost) { const { cx, cy, R } = api.circle(), on = !lost && st.pressed && H.on(a, c, cx, cy + E.hold.y * R, R); st.pressed = false; if (on) cancel(); } }; } };
  const names = [T.keep, T.keep + ' 2'], HOLD = B.both.hold_s[0], signs = () => names.forEach((l, i) => { const b = api.balls().find(q => q.label === l); if (!b) return; b.icon = st.got[i] ? api.sign('check') : undefined; b.name = st.got[i] ? ' ' : LANG(T.keep); });
  function got(i) {
    if (st.got[i] || st.left !== null) return; st.got[i] = st.two[i].still = true; st.on = -1; st.wait = B.both.stays_s; window.CLICK.play(); signs(); if (!st.got.every(Boolean)) return;
    st.left = E.count_s; api.redraw();
  }
  const keep = i => ({ grab: () => { if (st.got[i] || st.on >= 0) return { move() {}, up() {} }; st.two[i].still = true; st.on = i; st.held = 0; signs(); return { move() {}, up() { if (!st || st.on !== i) return; st.two[i].still = false; st.on = -1; signs(); } }; } });
  const at = [[0, 0], [0, 0]], place = () => st.two.forEach((b, i) => { at[i][0] = b.x / 180; at[i][1] = b.y / 180; });
  const says = (cy, R) => (api.headEnd() - cy) * 180 / R + 43;   // the middle of the row that says to hold them
  function step(cy, R) {
    const dt = Math.min(.05, api.dt()); if (!st || st.over || !api.up()) return; api.awake();
    if (st.left === null) {
      if (st.on >= 0) { st.held += dt; if (st.held >= HOLD) { got(st.on); return; } signs(); }   // while one is held the other's time stands still
      else if (st.got.some(Boolean) && (st.wait -= dt) <= 0) { st.got.forEach((on, i) => { if (on) st.two[i].still = false; }); st.got = [false, false]; signs(); }
      window.ROAM.step(st.two, api.calm() ? 0 : dt, -B.rim, B.rim); place(); return;
    }
    st.left = Math.max(0, st.left - dt); st.part = st.left / E.count_s; const n = Math.ceil(st.left); if (n && n !== st.shown) { st.shown = n; api.said(LANG(T.in) + ' ' + n); }
    if (!st.left) { st.over = true; api.erase(); }
  }
  // while one is held: a ring round the finger that fills up, and the seconds left on the side where the finger isn't; nothing else shows
  function held(x, cx, cy, R, ink) {
    const O = B.both.out, k = R / 180, b = st.two[st.on], side = b.y < 0 ? 1 : -1, off = O.w / 2 + O.gap + O.high / 2, at = side * Math.min(side * b.y + O.r[1] + off, O.most), r = Math.max(O.r[0], Math.min(O.r[1], side * (at - b.y) - off)), a = x.globalAlpha, X = cx + b.x * k, Y = cy + b.y * k;
    const ring = part => { x.beginPath(); if (part < 1) x.arc(X, Y, r * k, -Math.PI / 2, (2 * part - .5) * Math.PI); else x.arc(X, Y, r * k, 0, 7); x.stroke(); }; x.save(); x.strokeStyle = x.fillStyle = ink; x.lineWidth = O.w * k; x.lineCap = 'round'; x.globalAlpha = a * O.track; ring(1); x.globalAlpha = a; ring(Math.min(1, st.held / HOLD));
    x.textAlign = 'center'; x.textBaseline = 'middle'; for (const [t, px, y] of [[LANG(TEXT.common.keep_holding), O.keep_px, O.keep_y], [String(Math.max(1, Math.ceil(HOLD - st.held))), O.count_px, O.count_y]]) { x.font = api.font('600', px); x.fillText(t, cx, cy + (at + y) * k); } x.restore();
  }
  function ask(x, cx, cy, R) {
    step(cy, R); if (!st) return; const { ink } = api.theme(), a = x.globalAlpha;
    if (st.on >= 0) { held(x, cx, cy, R, ink); return; }
    if (st.left === null) { x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = api.font('600', B.both.says_px); const L = LANG(T.both, { n: HOLD }).split('\n').flatMap(t => api.even(t, 1.5 * R)), y = cy + says(cy, R) * R / 180, row = B.both.says_px * 1.25 * api.k(); L.forEach((t, i) => x.fillText(t, cx, y + i * row)); return; }
    H.ring(x, cx, cy + E.hold.y * R, R, st.part, ink); x.save(); { x.globalAlpha = a; x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = api.font('600', E.count.px); x.fillText(LANG(T.in) + ' ' + Math.max(1, Math.ceil(st.left)), cx, cy + E.count.y * R);
      const px = E.count.lose_px, lh = 1.3 * px * R / 188; x.font = api.font('600', px); window.CIRCLE_ROWS.of(x, LANG(T.lose), { y: E.count.lose_y * R, lh, R, high: .38 * px * R / 188, most: E.count.lose_w * R }).forEach((t, i) => x.fillText(t, cx, cy + E.count.lose_y * R + i * lh)); }
    x.restore();
  }
  const S = {
    reset: () => ({ zoom: 1.3, title: tr(M.title), paint: rows, grab, keys: () => ROWS.map(q => ({ label: q.label, act: () => flip(q) })),
      balls: [{ label: T.button, rf: E.button.r, pair: api.pairNow().slice().reverse(), into: api.pairNow(), dim: () => E.button.off + (1 - E.button.off) * dim, act: () => { if (some()) pinFirst(() => { start(); api.open('reset_ask'); }); } }] }),
    reset_ask: () => {
      if (!st) start(); const q = ROWS.find(q => on[q.id]) || ROWS[0], [paper, ink] = api.pairNow(), counts = st.left !== null, busy = () => st && (st.left !== null || st.on >= 0); place();
      return { zoom: 1.3, get title() { return busy() ? '' : tr(q.ask); }, get sub() { return busy() ? '' : tr(q.says) + api.also(); }, get mood() { return st && st.on >= 0 ? undefined : 'calm'; }, get no_eyes() { return !!st && st.on >= 0; }, paint: ask, leave: () => { st = null; },
        balls: counts ? [{ label: T.cancel, rf: E.hold.r, fix: [0, E.hold.y], still: true, pair: [ink, paper], dial: off, act: cancel }]
          : names.map((label, i) => ({ label, name: LANG(T.keep), rf: B.both.r[i] / 180, fix: at[i], still: true, pair: i ? [api.blend(paper, ink, .22), ink] : [ink, paper], dim: () => st && st.on >= 0 && st.on !== i ? 0 : 1, dial: keep(i), act: () => got(i) })) };
    },
  };
  return { screens: S, fresh: () => { for (const q of ROWS) { on[q.id] = false; seen[q.id] = 0; } dim = 0; }, probe: { at: () => st, on } };
};
