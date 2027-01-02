/* circle-reset.js: Settings > Security > Reset. Switches for what goes, and one button; then a page that says what that means, and one with a short line and two circles that bounce about (js/roam.js), each to be held for a while; then a
   countdown that can be called off. Nothing is erased before it is over. Words and rows: shared/menu.js reset, numbers: shared/styles.js erase. Jonemo has the same in main/ui.c.
   js/circle.js calls window.CIRCLE_RESET(api) once; api.erase does the erasing. sure(title, says, then, one): the page with the two circles for anything else that has to be meant, held for less long; then() once both were held.
   one: the word of the only circle there; then() comes as the finger lifts from it, since a browser lets a page copy only at a touch. */
window.CIRCLE_RESET = api => {
  'use strict';
  const M = window.SHARED_MENU.screens.reset, E = window.SHARED_STYLES.erase, B = window.SHARED_STYLES.roam, H = window.CIRCLE_HOLD, T = M.words, ROWS = M.rows.filter(q => q.on.includes('web')), tr = window.WORDS.say;
  const on = {}, seen = {}; let dim = 0;                      // on: which switches are; seen: how far each one has slid; dim: how much of the button is lit
  let st = null;                                             // the page that asks: two: the circles, got: which are done, wait: how long the first still counts, on: the one under the finger, or -1, held for so many seconds; left: seconds of the countdown, null before it; part: of the ring round the one that calls it off
  let asks = null;                                           // what another page asks: { title, says, then, one }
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
  const start = () => { st = { part: 0, two: words().map((w, i) => window.ROAM.ball(...B.both.at[i], B.both.r[i], B.calm)), got: words().map(() => false), wait: 0, on: -1, held: 0, left: null, pressed: false, over: false, shown: 0 }; };
  function cancel() { api.said(LANG(T.cancel)); window.CLICK.play(); api.dropUnder(1); api.back(); }   // to the switches, past the page that says what goes
  const off = { grab: () => { st.pressed = true; return { move() {}, up(a, c, lost) { const { cx, cy, R } = api.circle(), on = !lost && st.pressed && H.on(a, c, cx, cy + E.hold.y * R, R); st.pressed = false; if (on) cancel(); } }; } };
  const words = () => asks && asks.one ? [asks.one] : [T.keep, T.keep], names = () => words().map((w, i) => i ? w + ' 2' : w), hold = () => B.both.hold_s[asks ? 1 : 0], signs = () => names().forEach((l, i) => { const b = api.balls().find(q => q.label === l); if (!b) return; b.icon = st.got[i] ? api.sign('check') : undefined; b.name = st.got[i] ? ' ' : LANG(words()[i]); });
  function got(i) {
    if (st.got[i] || st.left !== null) return; st.got[i] = st.two[i].still = true; st.on = -1; st.wait = B.both.stays_s; window.CLICK.play(); signs(); if (!st.got.every(Boolean)) return;
    if (asks) { if (!asks.one || !st.finger) sureOf(); return; }
    st.left = E.count_s; api.redraw();
  }
  const sureOf = () => { const { then } = asks; asks = null; st.over = true; then(); };
  const keep = i => ({ grab: () => { if (st.got[i] || st.on >= 0) return { move() {}, up() {} }; st.two[i].still = true; st.on = i; st.held = 0; st.finger = true; rounds(i); signs(); return { move() {}, up(a, c, lost) { if (!st) return; st.finger = false; if (asks && asks.one && st.got[i]) { if (!lost) sureOf(); return; } if (st.on !== i) return; st.two[i].still = false; st.on = -1; signs(); } }; } });
  // what the other one bounces off while one is held: the ring round the finger and, on it, the disc with the seconds left, where the page's words and his eyes leave room. Both grow, and push it away
  function rounds(i) {
    const b = st.two[i], O = B.both.out, L = api.busyAt();
    const a = window.ROAM.beside(b.x, b.y, O.r, O.disc, O.edge, L), still = (x, y, r) => ({ x, y, r, still: true }); st.out = [still(b.x, b.y, b.r), still(b.x + O.r * Math.cos(a), b.y + O.r * Math.sin(a), 0)];
  }
  const at = [[0, 0], [0, 0]], place = () => st.two.forEach((b, i) => { at[i][0] = b.x / 180; at[i][1] = b.y / 180; });
  function step() {
    const dt = Math.min(.05, api.dt()); if (!st || st.over || !api.up()) return; api.awake();
    if (st.left === null) {
      if (st.on >= 0) { st.held += dt; if (st.held >= hold()) { got(st.on); return; } signs(); }   // while one is held the other's time stands still
      else if (st.got.some(Boolean) && (st.wait -= dt) <= 0) { st.got.forEach((on, i) => { if (on) st.two[i].still = false; }); st.got = st.got.map(() => false); signs(); }
      const O = B.both.out, on = st.on >= 0; if (on) st.out.forEach((q, i) => { q.r = Math.min(i ? O.disc : O.r + O.w / 2, q.r + O.grows * dt); });
      window.ROAM.step(on ? [...st.two, ...st.out] : st.two, api.calm() ? 0 : dt, -180, 180); place(); return;
    }
    st.left = Math.max(0, st.left - dt); st.part = st.left / E.count_s; const n = Math.ceil(st.left); if (n && n !== st.shown) { st.shown = n; api.said(LANG(T.in) + ' ' + n); }
    if (!st.left) { st.over = true; api.erase(); }
  }
  function held(x, cx, cy, R) {                               // the ring round the finger, which fills up, and the seconds left
    const O = B.both.out, k = R / 180, [r, d] = st.out, { ink, paper } = api.theme(), a = x.globalAlpha, X = cx + r.x * k, Y = cy + r.y * k, part = Math.min(1, st.held / hold()), ring = (p, over) => { x.globalAlpha = a * over; x.beginPath(); if (p < 1) x.arc(X, Y, O.r * k, -Math.PI / 2, (2 * p - .5) * Math.PI); else x.arc(X, Y, O.r * k, 0, 7); x.stroke(); };
    x.save(); x.strokeStyle = x.fillStyle = ink; x.lineWidth = O.w * k; x.lineCap = 'round'; ring(1, O.track); ring(part, 1); x.beginPath(); x.arc(cx + d.x * k, cy + d.y * k, O.disc * k, 0, 7); x.fill();
    x.fillStyle = paper; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = api.font('600', O.px); x.fillText(String(Math.max(1, Math.ceil(hold() - st.held))), cx + d.x * k, cy + d.y * k); x.restore();
  }
  function ask(x, cx, cy, R) {
    step(); if (!st) return; const { ink } = api.theme(), a = x.globalAlpha;
    if (st.left === null) { if (st.on >= 0) held(x, cx, cy, R); return; }
    H.ring(x, cx, cy + E.hold.y * R, R, st.part, ink); x.save(); { x.globalAlpha = a; x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = api.font('600', E.count.px); x.fillText(LANG(T.in) + ' ' + Math.max(1, Math.ceil(st.left)), cx, cy + E.count.y * R);
      const px = E.count.lose_px, lh = 1.3 * px * R / 188; x.font = api.font('600', px); window.CIRCLE_ROWS.of(x, LANG(T.lose), { y: E.count.lose_y * R, lh, R, high: .38 * px * R / 188, most: E.count.lose_w * R }).forEach((t, i) => x.fillText(t, cx, cy + E.count.lose_y * R + i * lh)); }
    x.restore();
  }
  const both = (paper, ink) => names().map((label, i) => ({ label, name: LANG(words()[i]), rf: B.both.r[i] / 180, fix: at[i], still: true, pair: i ? [api.blend(paper, ink, .22), ink] : [ink, paper], dial: keep(i), glass: true, act: () => got(i) }));
  const sure = (title, says, then, one) => { asks = { title, says, then, one }; start(); api.open('sure'); };
  const S = {
    sure: () => { if (!st) start(); const [paper, ink] = api.pairNow(), a = asks || { title: '', says: '' }; place(); return { title: a.title, sub: a.says, mood: 'calm', paint: ask, leave: () => { st = null; }, balls: both(paper, ink) }; },
    reset: () => ({ zoom: 1.3, title: tr(M.title), paint: rows, grab, keys: () => ROWS.map(q => ({ label: q.label, act: () => flip(q) })),
      balls: [{ label: T.button, rf: E.button.r, pair: api.pairNow().slice().reverse(), into: api.pairNow(), dim: () => E.button.off + (1 - E.button.off) * dim, act: () => { if (some()) pinFirst(() => api.open('reset_warn')); } }] }),
    reset_warn: () => { const q = ROWS.find(q => on[q.id]) || ROWS[0]; return { zoom: 1.3, title: tr(q.ask), sub: tr(q.says) + api.also(), mood: 'calm', balls: [{ label: TEXT.common.next, rf: E.button.r, pair: api.pairNow().slice().reverse(), into: api.pairNow(), act: () => { asks = null; start(); api.open('reset_ask'); } }] }; },   // it stands still: the circles of the next page fly over its words
    reset_ask: () => {
      if (!st) start(); const q = ROWS.find(q => on[q.id]) || ROWS[0], [paper, ink] = api.pairNow(), counts = st.left !== null, busy = () => st && st.left !== null; place();
      return { zoom: 1.3, get title() { return busy() ? '' : tr(q.ask); }, get sub() { return busy() ? '' : tr(q.line); }, mood: 'calm', paint: ask, leave: () => { st = null; },
        balls: counts ? [{ label: T.cancel, rf: E.hold.r, fix: [0, E.hold.y], still: true, pair: [ink, paper], dial: off, act: cancel }]
          : both(paper, ink) };
    },
  };
  return { screens: S, sure, fresh: () => { for (const q of ROWS) { on[q.id] = false; seen[q.id] = 0; } dim = 0; }, probe: { at: () => st, on } };
};
