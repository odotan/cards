/* circle-hold.js: a circle that is held to confirm something, one for the whole app: how long (shared/styles.js erase hold_s), how it empties when it is let go too early, and the ring round it.
   CIRCLE_HOLD.grown(part, held, dt)  how much of the ring is full after dt seconds more
   CIRCLE_HOLD.ring(x, cx, y, R, part, ink)  the ring round the circle whose middle is at cx, y; R: the screen's radius
   CIRCLE_HOLD.on(a, c, cx, y, R)  whether a finger at a, c is still on it. Plain script, no library. */
(() => {
  'use strict';
  const E = window.SHARED_STYLES.erase, G = E.ring, r = E.hold.r + G.out;
  window.CIRCLE_HOLD = {
    grown: (part, held, dt) => Math.max(0, Math.min(1, part + (held ? dt / E.hold_s : -dt / E.empty_s))),
    on: (a, c, cx, y, R) => Math.hypot(a - cx, c - y) < r * R,
    ring(x, cx, y, R, part, ink) {
      const a = x.globalAlpha; x.save(); x.lineWidth = G.w * R; x.lineCap = 'round'; x.strokeStyle = ink; x.globalAlpha = a * G.track; x.beginPath(); x.arc(cx, y, r * R, 0, 7); x.stroke();
      if (part > .004) { x.globalAlpha = a; x.beginPath(); x.arc(cx, y, r * R, -Math.PI / 2, (2 * part - .5) * Math.PI); x.stroke(); } x.restore();
    },
  };
})();
