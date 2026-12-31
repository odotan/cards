/* circle-reset.js: Settings > General > Reset. Switches for what goes, and one button; then a page that says what that means, with a button to hold until its ring is full; then a countdown that
   can be called off. Nothing is erased before it is over. Words and rows: shared/menu.js reset, numbers: shared/styles.js erase. Jonemo has the same in main/ui.c.
   js/circle.js calls window.CIRCLE_RESET(api) once; api.erase does the erasing. */
window.CIRCLE_RESET = api => {
  'use strict';
  const M = window.SHARED_MENU.screens.reset, E = window.SHARED_STYLES.erase, H = window.CIRCLE_HOLD, T = M.words, ROWS = M.rows.filter(q => q.on.includes('web')), tr = window.WORDS.say;
  const on = {}, seen = {}; let dim = 0;                      // on: which switches are; seen: how far each one has slid; dim: how much of the button is lit
  let st = null;                                             // the page with the button: part of its ring, held: a finger or a key is on it, let: it was held to the end and let go, left: seconds of the countdown, null before it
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

  // ---------- held, and then the countdown ----------
  const start = () => { st = { part: 0, held: false, let: false, left: null, pressed: false, over: false, shown: 0 }; }, onIt = (a, c) => { const { cx, cy, R } = api.circle(); return H.on(a, c, cx, cy + E.hold.y * R, R); };
  function hold() { return { move(a, c) { if (!onIt(a, c) && st.held) { st.held = false; st.part = Math.min(st.part, .99); } }, up(a, c, lost) { const on = !lost && onIt(a, c), over = st.left !== null && st.pressed && on; if (st.left === null && st.held && st.part >= 1) { if (on) st.let = true; else st.part = .99; } st.held = st.pressed = false; if (over) cancel(); } }; }
  function cancel() { api.said(LANG(T.cancel)); window.CLICK.play(); api.back(); }
  const button = { get grab() { return () => { st.pressed = st.left !== null; if (st.left === null) st.held = true; return hold(); }; } };   // a press that began before the countdown never calls it off
  function key() { if (st.left !== null) cancel(); else if (st.part >= 1) st.let = true; else st.held = !st.held; }   // from the keyboard one press starts it and another stops it
  function step() {
    const dt = Math.min(.05, api.dt()); if (!st || st.over || !api.up()) return; api.awake();
    if (st.left === null) {
      const was = st.part; if (!st.let) { st.part = H.grown(st.part, st.held, dt); if (was < 1 && st.part >= 1) { window.CLICK.play(); api.said(LANG(TEXT.common.let_go_now)); } return; }
      st.left = E.count_s; st.held = false; api.rename(T.hold, T.cancel); return;
    }
    st.left = Math.max(0, st.left - dt); st.part = st.left / E.count_s; const n = Math.ceil(st.left); if (n && n !== st.shown) { st.shown = n; api.said(LANG(T.in) + ' ' + n); }
    if (!st.left) { st.over = true; api.erase(); }
  }
  function ask(x, cx, cy, R) {
    step(); if (!st) return; const { ink } = api.theme(), a = x.globalAlpha; H.ring(x, cx, cy + E.hold.y * R, R, st.part, ink); if (st.left === null) H.says(x, cx, cy, R, st.part, st.held, ink, api.font); x.save();
    if (st.left !== null) { x.globalAlpha = a; x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = api.font('600', E.count.px); x.fillText(LANG(T.in) + ' ' + Math.max(1, Math.ceil(st.left)), cx, cy + E.count.y * R);
      const px = E.count.lose_px, lh = 1.3 * px * R / 188; x.font = api.font('600', px); window.CIRCLE_ROWS.of(x, LANG(T.lose), { y: E.count.lose_y * R, lh, R, high: .38 * px * R / 188, most: E.count.lose_w * R }).forEach((t, i) => x.fillText(t, cx, cy + E.count.lose_y * R + i * lh)); }
    x.restore();
  }
  const S = {
    reset: () => ({ zoom: 1.3, title: tr(M.title), paint: rows, grab, keys: () => ROWS.map(q => ({ label: q.label, act: () => flip(q) })),
      balls: [{ label: T.button, rf: E.button.r, fix: [0, E.button.y], still: true, pair: api.pairNow().slice().reverse(), into: api.pairNow(), dim: () => E.button.off + (1 - E.button.off) * dim, act: () => { if (some()) pinFirst(() => { start(); api.open('reset_ask'); }); } }] }),
    reset_ask: () => { if (!st) start(); const q = ROWS.find(q => on[q.id]) || ROWS[0]; return { zoom: 1.3, get title() { return st && (st.held || st.left !== null) ? '' : tr(q.ask); }, get sub() { return st && (st.held || st.left !== null) ? '' : tr(q.says) + api.also(); }, mood: 'calm', paint: ask, leave: () => { st = null; },
      balls: [{ label: T.hold, name: LANG(T.hold, { n: E.hold_s }).replace(/(\d) /, '$1\u00a0'), rf: E.hold.r, fix: [0, E.hold.y], still: true, pair: api.pairNow().slice().reverse(), dial: button, act: key }] }; },
  };
  return { screens: S, fresh: () => { for (const q of ROWS) { on[q.id] = false; seen[q.id] = 0; } dim = 0; }, probe: { at: () => st, on } };
};
