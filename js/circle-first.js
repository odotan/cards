/* circle-first.js: how the first screen comes in, right after the opening (Ofir 2026-12-28 00:29: "The eyes should come in, and then his smile should come in underneath him, and pretty close to his
   eyes... then the two circles... then he says, hey, tap a circle to start... And then he points... his smile moves to the bottom of the page where it is right now... his eyes should stay in the
   center"; 05:03: the circles "should emerge from where the animation happens in the center and kind of like grow to be circles and slide in until they stick out"). The opening's first ball rolls to
   the middle and splits into his two eyes, the small ones go in behind it, his smile comes, and Home's circles come out from behind him and grow until they stick out over the edge. Then he speaks, with
   his smile under his eyes, until he gets to the smile itself: it drops to the bottom, where it stays. This file keeps the time and says where all that is; js/circle.js draws it, with his own eyes,
   smile and circles. Lengths are px of a circle 360 wide, from its middle. The times are shared/styles.js first */
(() => {
  'use strict';
  const F = window.SHARED_STYLES.first, soft = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); }, lerp = (a, b, t) => a + (b - a) * t;
  // from: the opening's balls as it left them, { main: { x, y, r }, balls: [{ x, y, r, out }] }; eye(): { x, y, e, apart }, where his eyes are to be: e the radius of one, apart how far each is from their middle
  window.CIRCLE_FIRST = (from, eye) => {
    let t = 0; const at = k => (t - F.at[k][0]) / (F.at[k][1] - F.at[k][0]), main = { ...from.main }, small = from.balls.filter(b => b.out).map(b => ({ ...b }));
    return {
      step(raw) { t += Math.min(.05, raw) * 1000; },
      get discs() {                                        // until his eyes open: [x, y, r, which small ball, or -1 for the light one]
        const q = eye(), g = soft(at('gather')), s = soft(at('split')), out = []; if (g < 1) small.forEach((b, i) => out.push([lerp(b.x, q.x, g), lerp(b.y, q.y, g), b.r * (1 - .7 * g), i]));
        const r = lerp(main.r, q.e, soft(at('gather')) * .5 + s * .5); for (const side of s > 0 ? [-1, 1] : [0]) out.push([lerp(main.x, q.x, g) + side * q.apart * s, lerp(main.y, q.y, g), r, -1]); return out;
      },
      get eyes() { return at('split') >= 1; }, get pupils() { return soft(at('look')); }, get smile() { return at('smile') <= 0 ? 0 : soft(at('smile')); },
      get circles() { return t >= F.at.circles; }, done: false,
    };
  };
})();
