/* circle-wake.js: what a touch brings up over his show: at the top, where the page is pulled down, how to wake him. He goes on a little smaller under it, so nothing of it lies on him.
   The first finger, a tap or a swipe, only brings the words up, and they stay for a while. With them there a swipe up or down wakes him, and another tap sends them away again. Two quick taps wake him too, and so does one long pull down from above.
   The web app has no lights and no brightness: the phone has its own, and nothing here dims. Jonemo has both over the same show, by the same rules: main/ask.c.
   CIRCLE_WAKE(api): light, his show's (LIGHT in js/circle-show.js); words, shared/menu.js show; end(), it is over. All places are on a screen 360 across, from its middle: shared/styles.js show.ask. Plain script, no library. */
window.CIRCLE_WAKE = api => {
  'use strict';
  const A = window.SHARED_STYLES.show.ask, S = window.SHARED_STYLES.sheet, L = api.light, all = { k: 0, v: 0 }; let held = null, came = -1e9, again = false;   // again: a first swipe brought it up; all: how much of it is there; came: when a finger brought it up
  const go = (s, to, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * A.pace * A.pace - 2 * A.pace * s.v) * dt / 4; s.k += s.v * dt / 4; } }, cl = v => Math.max(0, Math.min(1, v)), end = () => { held = null; api.end(); };
  return {
    get much() { return cl(all.k); }, probe: { held: () => held },
    // where he stands while the words are up: [x, y, how big]
    get room() { const m = cl(all.k); return [0, A.web[0] * m, 1 - (1 - A.web[1]) * m]; },
    down(x, y) { const was = L.offer || all.k > .1, t = performance.now(); if (L.touch() === 'home') { end(); return; } held = { x, y, was, twice: t - came < A.twice_ms, high: y < S.from * 180, t, far: 0 }; came = was ? -1e9 : t; if (!was) again = false; },
    move(x, y) {
      if (!held) return; L.stay(); const h = held, d = y - h.y, far = Math.hypot(x - h.x, d); h.far = Math.max(h.far, far); if (far <= A.still || Math.abs(d) <= (h.was ? A.slant : S.slant) * far) return; if (!h.was) again = true;
      if (h.was ? Math.abs(d) >= A.swipe : h.high && d > 0 && y > A.far) end();
    },
    up(x, y, a, c, lost) { this.move(x, y); const h = held; held = null; if (!h || lost || h.far > A.still || performance.now() - h.t >= 500) return; if (h.twice) end(); else if (h.was) L.offer = false; },
    step(dt) { if (held) L.stay(); go(all, L.offer ? 1 : 0, dt); },
    draw(x, cx, cy, R, ink, font) {   // font(weight, px)
      const a0 = x.globalAlpha, a = cl(all.k); if (a < .02) return;
      x.save(); x.translate(cx, cy); x.scale(R / 180, R / 180); x.globalAlpha = a0 * a; x.font = font('600', A.px); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(window.WORDS.say(again ? api.words.wake_again : api.words.wake), 0, A.web[2]); x.restore();
    } };
};
