/* circle-wake.js: what a touch brings up over his show: at the top, where the page is pulled down, how to wake him. He goes on a little smaller under it, so nothing of it lies on him.
   Only a pull down from above ends the show: he is awake, and what a pull always brings comes with the finger. Any other touch brings the words up, and the next one sends them away again. The web app has no lights and no brightness: the phone has its own, and nothing here dims.
   Jonemo has both over the same show, main/ask.c.
   CIRCLE_WAKE(api): light, his show's (LIGHT in js/circle-show.js); words, shared/menu.js show; end(), it is over; pull(x0, y0, x, y), a finger that came down at x0, y0 pulls, and is the page's from then on. All places are on a screen 360 across, from its middle: shared/styles.js show.ask. Plain script, no library. */
window.CIRCLE_WAKE = api => {
  'use strict';
  const A = window.SHARED_STYLES.show.ask, S = window.SHARED_STYLES.sheet, L = api.light, all = { k: 0, v: 0 }; let held = null;   // all: how much of it is there
  const go = (s, to, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * A.pace * A.pace - 2 * A.pace * s.v) * dt / 4; s.k += s.v * dt / 4; } }, cl = v => Math.max(0, Math.min(1, v));
  return {
    get much() { return cl(all.k); }, probe: { held: () => held },
    // where he stands while the words are up: [x, y, how big]
    get room() { const m = cl(all.k); return [0, A.web[0] * m, 1 - (1 - A.web[1]) * m]; },
    down(x, y) { const was = L.offer; if (L.touch() === 'home') { held = null; api.end(); return; } held = { x, y, was, high: y < S.from * 180, t: performance.now() }; },
    move(x, y) { if (!held) return; L.stay(); const h = held, L1 = Math.hypot(x - h.x, y - h.y); if (h.high && L1 > A.still) { h.high = y - h.y > S.slant * L1; if (h.high && L1 > window.SHARED_STYLES.map.finger.start * 180 + 1) { held = null; api.pull(h.x, h.y, x, y); } } },
    up(x, y, a, c, lost) { const h = held; held = null; if (h && h.was && !lost) L.offer = false; },
    step(dt) { if (held) L.stay(); go(all, L.offer ? 1 : 0, dt); },
    draw(x, cx, cy, R, ink, font) {   // font(weight, px)
      const a0 = x.globalAlpha, a = cl(all.k); if (a < .02) return;
      x.save(); x.translate(cx, cy); x.scale(R / 180, R / 180); x.globalAlpha = a0 * a; x.font = font('600', A.px); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(window.WORDS.say(api.words.wake), 0, A.web[2]); x.restore();
    } };
};
