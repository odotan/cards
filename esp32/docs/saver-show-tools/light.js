/* The screen's light while the screensaver plays (Ofir 2026-12-26 08:21, 08:22: "keep the lights on for the rest of the show"). One set of rules for the
   puck and the web app; it draws nothing. Every time counts from the last touch, as in Settings > Screensaver. level: 0 lit, 1 dimmed, 2 off. */
window.LIGHT = T => {   // T: sleep_s, dim_s, off_s in seconds, 0 being never
  const L = { idle: 0, level: 0, kept: false, once: true, dark: 0, offer: false, shows: 0,   // kept: the lights stay on for the rest of the show; once: the screen goes off only after a whole show; offer: the arc with the switch is up; dark: how long the screen has been off
    get playing() { return T.sleep_s > 0 && L.idle >= T.sleep_s || L.woken; }, woken: false,
    // a touch: 'wake' is a touch on a dark screen: he wakes up on Home; 'offer' brings the light back and both switches up, and he carries on, however bright it was; 'home', a touch while they are up,
    // ends the show; '' is a touch outside the show (Ofir 2026-12-25 11:33: "First tap puts back the light. Second tap stops the screensaver"; 2026-12-26 09:39, of the switch: "it doesn't appear")
    touch() {
      if (L.level === 2) { L.idle = L.level = L.shows = 0; L.kept = L.offer = L.woken = false; return 'wake'; }
      const was = L.playing, up = L.offer; L.idle = 0; L.level = 0; L.shows = 0; if (!was) return '';
      if (!up) { L.woken = L.offer = true; return 'offer'; } L.woken = L.offer = L.kept = false; return 'home';
    },
    stay() { L.idle = 0; L.level = 0; L.woken = L.offer = true; },   // the other switch was pressed: the show goes on and the switches stay up a while
    keep(on) { L.kept = on; L.idle = 0; L.level = 0; L.woken = true; },
    ended() { L.shows++; if (L.kept) { L.kept = false; L.idle = 0; L.woken = true; } },   // the show has come to its end: the usual times again
    sleep(s) { L.level = 2; L.dark = s; L.idle = Math.max(L.idle, T.off_s); L.offer = L.kept = false; },   // the page's own button
    play() { L.idle = 0; L.level = 0; L.woken = true; L.offer = false; L.shows = 0; },
    tick(dt) {
      if (L.level < 2) { L.idle += dt; L.dark = 0; } else L.dark += dt; if (L.offer && L.idle > 6) L.offer = false;
      const off = T.off_s > 0 && L.idle >= T.off_s && (!L.once || L.shows > 0 || !L.playing), dim = T.dim_s > 0 && L.idle >= T.dim_s;
      L.level = L.kept ? 0 : off || L.level === 2 ? 2 : dim ? 1 : 0;
    } };
  return L;
};
/* The two switches over the show: round buttons side by side, low in the middle, as the one that turns the camera round on the scan screen (Ofir 2026-12-26 09:42: "they should just pop up,
   they should just be like the camera switching icons, that same interface"). A bulb: the lights stay on for the rest of the show; a moon: dark mode. Each is on or off by itself: on, it stands in
   the picker's gray circle; off, it is the bare icon. Sizes and colors: shared/styles.js picker, and picker.show for where they stand, on a screen 360 across, from its middle. */
window.SWITCH = (S, L, isLight = () => false, isDark = () => true) => {   // isLight: he is on a light page; isDark: dark mode is on
  const TAU = Math.PI * 2, P = S.picker, W = P.show, up = { k: 0, v: 0 }, one = on => ({ k: on ? 1 : 0, v: 0 }), kept = one(false), night = one(isDark());   // up: they are there; kept, night: each is on
  const go = (s, to, w, z, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * w * w - 2 * z * w * s.v) * dt / 4; s.k += s.v * dt / 4; } };
  const bulb = x => { x.beginPath(); x.scale(W.icon, W.icon); x.moveTo(-3.6, 5.2); x.bezierCurveTo(-3.6, 2.6, -7, 1.4, -7, -3); x.arc(0, -3, 7, Math.PI, TAU); x.bezierCurveTo(7, 1.4, 3.6, 2.6, 3.6, 5.2); x.closePath(); x.moveTo(-3, 9); x.lineTo(3, 9); x.scale(1 / W.icon, 1 / W.icon); };
  const moon = x => { x.beginPath(); x.scale(W.icon, W.icon); x.arc(0, 0, 9, -1.25, 2.82, false); x.bezierCurveTo(-3.5, 6.5, 6.8, -.5, 2.84, -8.54); x.closePath(); x.scale(1 / W.icon, 1 / W.icon); };
  function button(x, at, icon, k) {
    const [dark, light] = S.pair, q = Math.max(0, Math.min(1, k)), page = isLight() ? light : dark, ink = isLight() ? dark : light; x.save(); x.translate(at, W.y); x.scale(up.k, up.k); x.lineCap = x.lineJoin = 'round';
    if (q < 1) { x.save(); icon(x); x.strokeStyle = page; x.lineWidth = W.line + W.clear; x.globalAlpha *= 1 - q; x.stroke(); x.restore(); }   // off, it keeps clear of what goes on behind it
    if (q > .01) { x.beginPath(); x.arc(0, 0, (P.off.size + (P.on.size - P.off.size) * k) / 2, 0, TAU); x.save(); x.globalAlpha *= q; x.fillStyle = P.on.background; x.fill(); x.restore(); }
    icon(x); x.strokeStyle = q > .5 ? light : ink; x.lineWidth = W.line; x.stroke(); x.restore();
  }
  return {
    step(dt) { go(up, L.offer ? 1 : 0, 20, .72, dt); go(kept, L.kept ? 1 : 0, 26, .8, dt); go(night, isDark() ? 1 : 0, 26, .8, dt); },
    hit: (x, y) => !L.offer || Math.abs(y - W.y) > W.tap || Math.abs(x) > W.x + W.tap ? '' : x < 0 ? 'lights' : 'dark',
    draw(x) { if (up.k < .02) return; const a = x.globalAlpha; x.globalAlpha = a * Math.min(1, up.k); button(x, -W.x, bulb, kept.k); button(x, W.x, moon, night.k); x.globalAlpha = a; },
  };
};
