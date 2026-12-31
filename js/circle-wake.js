/* circle-wake.js: how a finger wakes him out of his show, and the line near the bottom that says it, where the finger starts. He goes on a little smaller over it, so nothing of it lies on him.
   The first finger, a tap or a swipe, only brings the line up, and it stays for a while; its words go after says_s. With it there a swipe up or down wakes him, and another tap sends it away again. Two quick taps wake him too, and so does one long pull down from above.
   On the puck main/wake.c does the same by the same rules, and a bulb stands at the top beside it: there the light dims, here the phone has its own.
   CIRCLE_WAKE(api): light, his show's (LIGHT in js/circle-show.js); words, shared/menu.js show; end(), it is over. All places are on a screen 360 across, from its middle: shared/styles.js show.wake. Plain script, no library. */
window.CIRCLE_WAKE = api => {
  'use strict';
  const A = window.SHARED_STYLES.show.wake, S = window.SHARED_STYLES.sheet, L = api.light, all = { k: 0, v: 0 }; let held = null, came = -1e9, again = false, says = 0;   // again: a first swipe brought it up; all: how much of it is there; came: when a finger brought it up
  const go = (s, to, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * A.pace * A.pace - 2 * A.pace * s.v) * dt / 4; s.k += s.v * dt / 4; } }, cl = v => Math.max(0, Math.min(1, v)), end = () => { held = null; api.end(); };
  return {
    get much() { return cl(all.k); }, probe: { held: () => held },
    // where he stands while the line is up: [x, y, how big]
    get room() { const low = 180 + (A.room - 180) * cl(all.k); return [0, (low - 180) / 2, (low + 180) / 360]; },
    down(x, y) { const was = L.offer || all.k > .1, t = performance.now(); if (L.touch() === 'home') { end(); return; } says = A.says_s; held = { x, y, was, twice: t - came < A.twice_ms, high: y < S.from * 180, t, far: 0 }; came = was ? -1e9 : t; if (!was) again = false; },
    move(x, y) {
      if (!held) return; L.stay(); const h = held, d = y - h.y, far = Math.hypot(x - h.x, d); h.far = Math.max(h.far, far); if (far <= A.still || Math.abs(d) <= (h.was ? A.slant : S.slant) * far) return; if (!h.was) again = true;
      if (h.was ? Math.abs(d) >= A.swipe : h.high && d > 0 && y > A.far) end();
    },
    up(x, y, a, c, lost) { this.move(x, y); const h = held; held = null; if (!h || lost || h.far > A.still || performance.now() - h.t >= 500) return; if (h.twice) end(); else if (h.was) L.offer = false; },
    step(dt) { if (held) L.stay(); says = Math.max(0, says - dt); go(all, L.offer ? 1 : 0, dt); },
    draw(x, cx, cy, R, ink, font) {   // font(weight, px)
      const a0 = x.globalAlpha, a = cl(all.k) * cl(says / A.says_fade_s); if (a < .02) return;
      x.save(); x.translate(cx, cy); x.scale(R / 180, R / 180); x.globalAlpha = a0 * a; x.font = font('600', A.px); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(window.WORDS.say(again ? api.words.wake_again : api.words.wake), 0, A.words_y); x.restore();
    } };
};
