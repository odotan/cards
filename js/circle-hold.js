/* circle-hold.js: a circle that is held to confirm something, one for the whole app: how long (shared/styles.js erase hold_s), how it empties when it is let go too early, and the ring round it.
   CIRCLE_HOLD.grown(part, held, dt)  how much of the ring is full after dt seconds more
   CIRCLE_HOLD.ring(x, cx, y, R, part, ink)  the ring round the circle whose middle is at cx, y; R: the screen's radius; at: how far out, where the circle has another size than the usual
   CIRCLE_HOLD.on(a, c, cx, y, R)  whether a finger at a, c is still on it
   CIRCLE_HOLD.says(x, cx, cy, R, part, held, ink, font)  in the upper half, clear of the finger: how much longer, then that it may be let go; what it is for starts when the finger has lifted. It returns what it says, or ''. Plain script, no library. */
(() => {
  'use strict';
  const E = window.SHARED_STYLES.erase, G = E.ring, r = E.hold.r + G.out;
  window.CIRCLE_HOLD = {
    grown: (part, held, dt) => Math.max(0, Math.min(1, part + (held ? dt / E.hold_s : -dt / E.empty_s))),
    on: (a, c, cx, y, R) => Math.hypot(a - cx, c - y) < r * R,
    says(x, cx, cy, R, part, held, ink, font) {
      if (!held) return ''; const S = E.says, full = part >= 1, t = LANG(full ? TEXT.common.let_go_now : TEXT.common.keep_holding), put = (w, y, px) => { x.font = font('600', px); x.fillText(w, cx, cy + y * R); };
      x.save(); x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; put(t, full ? S.let_y : S.y, S.px); if (!full) put(String(Math.max(1, Math.ceil((1 - part) * E.hold_s))), S.left_y, S.left_px); x.restore(); return t;
    },
    ring(x, cx, y, R, part, ink, at = r) {
      const a = x.globalAlpha; x.save(); x.lineWidth = G.w * R; x.lineCap = 'round'; x.strokeStyle = ink; x.globalAlpha = a * G.track; x.beginPath(); x.arc(cx, y, at * R, 0, 7); x.stroke();
      if (part > .004) { x.globalAlpha = a; x.beginPath(); if (part < 1) x.arc(cx, y, at * R, -Math.PI / 2, (2 * part - .5) * Math.PI); else x.arc(cx, y, at * R, 0, 7); x.stroke(); } x.restore();
    },
  };
})();
