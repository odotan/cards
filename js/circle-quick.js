/* circle-quick.js: the quick button at the top of Home, a part for things you want at hand (Ofir 2026-12-28 00:33 to 00:35: "in the middle top we should have that icon for a few seconds... a message that kind of
   disappears, that fades in and out, that says tap here to change colors... and hold for additional settings"; "an interface component where there's an icon, you tap the icon, there's an area around it that grows
   or shows more icons, and then it disappears. If you don't do anything, it disappears").
   Once in a visit it comes by itself, when he has spoken and his smile has gone down; after that a touch at the top of Home brings it. A tap on the sign inverts the colors. Held, a circle comes down from the
   top, as the bottom arc turned over, with the other choices on it: slide to one and let go, or let go and tap one. Left alone it goes.
   CIRCLE_QUICK(api) answers { step, paint, grab, probe }. Sizes and times: shared/styles.js quick; words and choices: shared/menu.js quick. Plain script, no library. */
window.CIRCLE_QUICK = api => {
  'use strict';
  const S = window.SHARED_STYLES.quick, T = window.SHARED_MENU.quick, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), soft = t => { t = cl(t); return t * t * (3 - 2 * t); };
  const q = { came: false, on: false, left: 0, much: 0, open: false, grown: 0, over: -1, held: null, pressed: -1 }, spots = T.items.map((_, i) => [(i - (T.items.length - 1) / 2) * S.apart, S.items_y + S.sag * Math.abs(i - (T.items.length - 1) / 2) ** 2]);
  const show = s => { q.on = true; q.left = s; }, close = () => { q.on = q.open = false; q.over = -1; }, at = (X, Y) => spots.findIndex(([x, y]) => Math.hypot(X - x, Y - y) < S.item_r * 1.15);
  function step(raw) {
    const here = api.home(); if (!here) { if (q.on) close(); } else if (!q.came && api.rest()) { q.came = true; show(S.show_s); }
    if (q.held && !q.open && performance.now() - q.held.t > S.hold_ms && q.held.far < S.still) { q.open = q.on = true; q.held.by = true; }
    if (q.on && !q.held && (q.left -= raw) <= 0) close();
    for (const [k, on, pace] of [['much', q.on, S.fade], ['grown', q.open, S.grow]]) { const d = (on ? 1 : 0) - q[k]; q[k] = api.calm() || Math.abs(d) < .004 ? +on : q[k] + d * Math.min(1, raw * pace); }
    if (q.much > 0 && q.on) api.awake();
  }
  function paint(x, cx, cy, R) {
    if (q.much <= 0 && q.grown <= 0) return; const [bg, ink] = api.pair(), g = soft(q.grown), a0 = x.globalAlpha; x.save(); x.translate(cx, cy); x.textAlign = 'center'; x.textBaseline = 'middle';
    if (g > 0) {
      const A = api.arc, low = (S.closed + (S.low - S.closed) * g) * R, r = A.r * R; x.save(); x.beginPath(); x.arc(0, 0, R, 0, 7); x.clip(); x.fillStyle = ink; x.beginPath(); x.arc(0, low - r, r, 0, 7); x.fill();
      T.items.forEach((t, i) => {
        const [X, Y] = spots[i], k = soft((g - .35) / .6), on = q.over === i; if (k <= 0) return; x.globalAlpha = a0 * k; x.beginPath(); x.arc(X * R, (Y - (1 - k) * .3) * R, S.item_r * (on ? 1.1 : 1) * R, 0, 7); x.fillStyle = bg; x.fill(); x.fillStyle = ink; x.font = api.font('600', S.item_px);
        const sign = t.id === 'invert', y = (Y - (1 - k) * .3) * R; t.words.forEach((w, j) => x.fillText(w, X * R, y + (j - (t.words.length - 1) / 2 - (sign ? .75 : 0)) * S.item_px * 1.15 * api.k())); if (sign) api.sign(x, X * R, y + S.item_px * .55 * api.k(), ink);
      }); x.restore();
    }
    const h = q.much * (1 - soft(g * 2)); if (h > 0) { x.globalAlpha = a0 * h; api.sign(x, 0, S.y * R, ink, S.sign); x.fillStyle = ink; x.font = api.font('500', S.px); T.say.forEach((w, i) => x.fillText(w, 0, (S.words_y + i * S.line) * R)); }
    x.restore(); x.globalAlpha = a0;
  }
  function pick(i) { const t = T.items[i]; close(); api.go(t.id); }
  function grab(a, c) {   // null: the finger is for something else
    if (!api.home()) return null; const { cx, cy, R } = api.circle(), X = (a - cx) / R, Y = (c - cy) / R; if (Math.hypot(X, Y) > 1) return null;
    const top = q.open ? Y < S.low + .05 : Y < S.touch[1] && Math.abs(X) < S.touch[0]; if (!top) { if (q.open) { close(); return { move() {}, up() {} }; } return null; }
    const was = q.on && q.much > .5, h = q.held = { t: performance.now(), far: 0, by: false }; q.left = S.again_s;
    return { move: (p, w) => { h.far = Math.max(h.far, Math.hypot(p - a, w - c) / R); if (q.open) q.over = at((p - cx) / R, (w - cy) / R); },
      up: (p, w, lost) => { q.held = null; const i = at((p - cx) / R, (w - cy) / R); q.over = -1; if (lost) return; if (q.open) { if (h.by && h.far <= S.still) q.left = S.again_s; else if (i >= 0) pick(i); else if (!h.by) close(); else q.left = S.again_s; return; } if (h.far > S.still) return; if (was) { q.left = S.after_s; api.go('invert'); } else show(S.again_s); } };
  }
  return { step, paint, grab, probe: q };
};
