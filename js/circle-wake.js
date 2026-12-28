/* circle-wake.js: what a touch brings up over his show, one part with the same rules as on Jonemo (main/show.c): the bulb at the top, a slider for the brightness at the right, and at the bottom
   his smile with how to wake him. Nothing of it lies on him: he goes on a little smaller in the middle while it is up.
   Only a swipe up from the bottom ends the show. A tap on the bulb keeps the lights on, or no longer; the slider changes the brightness right there; any other tap brings all this up, or keeps it up.
   CIRCLE_WAKE(api): light, his show's (LIGHT in js/circle-show.js); slider(list), a page of js/circle-slider.js; bright(), bright(v), from 0 to 1; words, shared/menu.js show; on(kept), after a tap on the bulb;
   nod(); end(), it is over. All places are on a screen 360 across, from its middle: shared/styles.js show.ask and picker.show. Plain script, no library. */
window.CIRCLE_WAKE = api => {
  'use strict';
  const A = window.SHARED_STYLES.show.ask, B = window.SHARED_STYLES.picker.show, L = api.light, bulb = { k: 0, v: 0 }, all = { k: 0, v: 0 }, is = { lit: false, to: false, t: 9 }, said = { text: '', t: 99 }; let held = null, up = 0;   // bulb: how much of it is there, all: of the rest; up: how far the finger has his smile
  const go = (s, to, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * A.pace * A.pace - 2 * A.pace * s.v) * dt / 4; s.k += s.v * dt / 4; } }, cl = v => Math.max(0, Math.min(1, v));
  const row = api.slider(() => [{ key: 'bright', x: A.slide[0], y: A.slide[1], len: A.slide[2], up: true, side: true, get: () => api.bright(), set: v => api.bright(v), text: v => Math.round(v * 100) + '%' }]);
  const shows = () => L.offer && !L.quiet;
  function tapBulb() { L.keep(!L.kept); L.offer = true; said.text = api.words[L.kept ? 'on' : 'off']; said.t = 0; api.nod(); api.on(L.kept, said.text); }
  return {
    get much() { return cl(all.k); }, get lift() { return cl(up / A.swipe); }, probe: { held: () => held, said },
    // where he stands while all this is up: [x, y, how big]
    get room() { const m = cl(all.k); return [0, A.y * m, 1 - (1 - A.small) * m]; },
    down(x, y, a, c) {
      const was = shows(); if (was) { const s = row.grab(a, c); if (s) { L.touch(); held = { s }; return; } } const on = was && Math.abs(x) <= B.tap && Math.abs(y - B.y) <= B.tap;
      if (L.touch() === 'home') { held = null; api.end(); return; } held = { x, y, on, low: y >= A.from, t: performance.now() };
    },
    move(x, y, a, c) {
      if (!held) return; L.stay(); if (held.s) { held.s.move(a, c); return; } if (Math.hypot(x - held.x, y - held.y) > A.still) held.on = false;
      if (held.low && held.y - y > A.still) held.swipes = true; up = held.swipes ? Math.max(0, held.y - y) : 0;
    },
    up(x, y, a, c, lost) {
      const h = held; held = null; if (!h) return; if (h.s) { h.s.up(a, c, lost); return; } const far = h.y - y, quick = far / Math.max(20, performance.now() - h.t);
      if (!lost && h.swipes && far > Math.abs(x - h.x) * .6 && (far >= A.swipe || far >= A.swipe / 3 && quick > A.flick)) { api.end(); return; } if (!lost && h.on) tapBulb();
    },
    step(dt) {
      if (held) L.stay(); if (!held || !held.swipes) up += -up * Math.min(1, dt * 14);
      if (L.kept !== is.to) { is.to = L.kept; is.t = 0; } is.t += dt; if (is.t * 1000 >= window.BULB.turn) is.lit = is.to; said.t += dt;
      go(all, shows() ? 1 : 0, dt); go(bulb, L.offer && (L.kept || L.fresh || said.t < A.gone_s) ? 1 : 0, dt);
    },
    draw(x, cx, cy, R, ink, page, font) {   // font(weight, px); in the page's own two colors
      const a0 = x.globalAlpha, m = cl(all.k), b = cl(bulb.k), k = R / 180, word = (t, y, a, w) => { if (a < .02 || !t) return; x.globalAlpha = a0 * a; x.font = font(w, A.px); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(t, 0, y); };
      if (m > .02) { x.globalAlpha = a0 * m; row.paint(x, cx, cy, R); }
      x.save(); x.translate(cx, cy); x.scale(k, k);
      if (b > .02) { const z = (.6 + .4 * b) * B.icon * window.BULB.size(is.t * 1000); x.globalAlpha = a0 * b; for (const [c, more] of [[page, 2 * B.clear / B.icon], [ink, 0]]) { x.save(); x.translate(0, B.y); x.scale(z, z); x.strokeStyle = c; window.BULB.draw(x, is.lit, B.line / B.icon, more); x.restore(); } }
      const t = said.t; word(said.text, A.say_y, cl(t / .15) * cl((A.say_s + .5 - t) / .5) * m, '600'); const lift = A.lift * (1 - Math.exp(-up / A.lift)); word(api.words.wake, A.hint_y - lift, m * (1 - cl(up / A.swipe)), '600');
      if (m > .02) { x.globalAlpha = a0 * m; x.translate(0, -lift); api.smile(x, ink); } x.restore(); x.globalAlpha = a0;
    } };
};
