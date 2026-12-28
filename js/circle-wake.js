/* circle-wake.js: what a touch brings up over his show: at the bottom, how to wake him. He goes on a little smaller above it, so nothing of it lies on him.
   Only a swipe up from the bottom ends the show; any other touch brings the words up, or keeps them up. The web app has no lights and no brightness: the phone has its own, and nothing here dims.
   Jonemo has both over the same show, main/ask.c.
   CIRCLE_WAKE(api): light, his show's (LIGHT in js/circle-show.js); words, shared/menu.js show; end(), it is over. All places are on a screen 360 across, from its middle: shared/styles.js show.ask. Plain script, no library. */
window.CIRCLE_WAKE = api => {
  'use strict';
  const A = window.SHARED_STYLES.show.ask, L = api.light, all = { k: 0, v: 0 }; let held = null, up = 0;   // all: how much of it is there; up: how far the finger has moved up
  const go = (s, to, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * A.pace * A.pace - 2 * A.pace * s.v) * dt / 4; s.k += s.v * dt / 4; } }, cl = v => Math.max(0, Math.min(1, v));
  return {
    get much() { return cl(all.k); }, get lift() { return cl(up / A.swipe); }, probe: { held: () => held },
    // where he stands while the words are up: [x, y, how big]
    get room() { const m = cl(all.k); return [0, A.web[0] * m, 1 - (1 - A.web[1]) * m]; },
    down(x, y) { if (L.touch() === 'home') { held = null; api.end(); return; } held = { x, y, low: y >= A.from, t: performance.now() }; },
    move(x, y) { if (!held) return; L.stay(); if (held.low && held.y - y > A.still) held.swipes = true; up = held.swipes ? Math.max(0, held.y - y) : 0; },
    up(x, y, a, c, lost) {
      const h = held; held = null; if (!h || lost || !h.swipes) return; const far = h.y - y, quick = far / Math.max(20, performance.now() - h.t);
      if (far > Math.abs(x - h.x) * .6 && (far >= A.swipe || far >= A.swipe / 3 && quick > A.flick)) api.end();
    },
    step(dt) { if (held) L.stay(); if (!held || !held.swipes) up += -up * Math.min(1, dt * 14); go(all, L.offer ? 1 : 0, dt); },
    draw(x, cx, cy, R, ink, font) {   // font(weight, px)
      const a0 = x.globalAlpha, a = cl(all.k) * (1 - cl(up / A.swipe)); if (a < .02) return;
      x.save(); x.translate(cx, cy); x.scale(R / 180, R / 180); x.globalAlpha = a0 * a; x.font = font('600', A.px); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(window.WORDS.say(api.words.wake), 0, A.hint_y - A.lift * (1 - Math.exp(-up / A.lift))); x.restore();
    } };
};
