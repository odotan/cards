/* circle-wake.js: what a touch brings up over his show: at the bottom, how to wake him. He goes on a little smaller above it, so nothing of it lies on him.
   Only a pull down from above ends the show: the page he came over comes down over him again, under the finger. Any other touch brings the words up, or keeps them up. The web app has no lights and no brightness: the phone has its own, and nothing here dims.
   Jonemo has both over the same show, main/ask.c.
   CIRCLE_WAKE(api): light, his show's (LIGHT in js/circle-show.js); words, shared/menu.js show; end(), it is over; pull(y), let(y, quick, lost): the page under the finger, quick in px a ms. All places are on a screen 360 across, from its middle: shared/styles.js show.ask. Plain script, no library. */
window.CIRCLE_WAKE = api => {
  'use strict';
  const A = window.SHARED_STYLES.show.ask, S = window.SHARED_STYLES.sheet, L = api.light, all = { k: 0, v: 0 }; let held = null, down = 0;   // all: how much of it is there; down: how far the finger has pulled
  const go = (s, to, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * A.pace * A.pace - 2 * A.pace * s.v) * dt / 4; s.k += s.v * dt / 4; } }, cl = v => Math.max(0, Math.min(1, v));
  return {
    get much() { return cl(all.k); }, probe: { held: () => held },
    // where he stands while the words are up: [x, y, how big]
    get room() { const m = cl(all.k); return [0, A.web[0] * m, 1 - (1 - A.web[1]) * m]; },
    down(x, y) { if (L.touch() === 'home') { held = null; api.end(); return; } held = { x, y, high: y < S.from * 180, t: performance.now() }; },
    move(x, y) { if (!held) return; L.stay(); if (held.high && !held.pulls && Math.hypot(x - held.x, y - held.y) > A.still) { held.high = y - held.y > S.slant * Math.hypot(x - held.x, y - held.y); held.pulls = held.high; held.y0 = y; } if (held.pulls) { down = Math.max(0, y - held.y); api.pull(y, y - held.y0); } },
    up(x, y, a, c, lost) { const h = held; held = null; if (h && h.pulls) api.let((y - h.y) / Math.max(20, performance.now() - h.t), lost); },
    step(dt) { if (held) L.stay(); else down += -down * Math.min(1, dt * 14); go(all, L.offer ? 1 : 0, dt); },
    draw(x, cx, cy, R, ink, font) {   // font(weight, px)
      const a0 = x.globalAlpha, a = cl(all.k) * (1 - cl(down / A.swipe)); if (a < .02) return;
      x.save(); x.translate(cx, cy); x.scale(R / 180, R / 180); x.globalAlpha = a0 * a; x.font = font('600', A.px); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(window.WORDS.say(api.words.wake), 0, A.hint_y); x.restore();
    } };
};
