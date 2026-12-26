/* The screen's light while the screensaver plays (Ofir 2026-12-26 08:21, 08:22: "keep the lights on for the rest of the show"). One set of rules for the
   puck and the web app; it draws nothing. Every time counts from the last touch, as in Settings > Screensaver. level: 0 lit, 1 dimmed, 2 off. */
window.LIGHT = T => {   // T: sleep_s, dim_s, off_s in seconds, 0 being never
  const L = { idle: 0, level: 0, kept: false, once: true, dark: 0, offer: false, shows: 0,   // kept: the lights stay on for the rest of the show; once: the screen goes off only after a whole show; offer: the arc with the switch is up; dark: how long the screen has been off
    get playing() { return T.sleep_s > 0 && L.idle >= T.sleep_s || L.woken; }, woken: false,
    // a touch: 'wake' is a touch on a dark screen: he wakes up on Home; 'home' ends the show, 'offer' only brings the light back and shows the switch, '' is a touch outside the show
    touch() {
      if (L.level === 2) { L.idle = L.level = L.shows = 0; L.kept = L.offer = L.woken = false; return 'wake'; }
      const was = L.playing, quiet = L.level > 0 || L.kept && !L.offer; L.idle = 0; L.level = 0; L.shows = 0;
      if (!was) return ''; if (quiet) { L.woken = true; L.offer = true; return 'offer'; }
      L.woken = L.offer = L.kept = false; return 'home';
    },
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
/* The switch: the app's own bottom arc, in Citrus, over the show for a few seconds. */
window.SWITCH = (S, L, isLight = () => false) => {   // isLight: light mode, where the arc wears its inverse
  const TAU = Math.PI * 2, R = 250, TOP = 78, FONT = 'Montserrat, Inter, system-ui, sans-serif', up = { k: 0, v: 0 }, flip = { k: 0, v: 0 };   // up: the arc is there; flip: the switch is on
  let FILL, INK;
  const mix = (c, w, k) => 'rgb(' + [1, 3, 5].map(i => Math.round(parseInt(c.slice(i, i + 2), 16) * (1 - k) + w * k)).join() + ')', go = (s, to, w, z, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * w * w - 2 * z * w * s.v) * dt / 4; s.k += s.v * dt / 4; } };
  const line = (x, f) => { x.beginPath(); f(); x.stroke(); };
  const bulb = (x, on) => { line(x, () => { x.moveTo(-3.6, 5.2); x.bezierCurveTo(-3.6, 2.6, -7, 1.4, -7, -3); x.arc(0, -3, 7, Math.PI, TAU); x.bezierCurveTo(7, 1.4, 3.6, 2.6, 3.6, 5.2); x.closePath(); if (on) x.fill(); }); line(x, () => { x.moveTo(-3, 9); x.lineTo(3, 9); });
    if (on) for (let i = 0; i < 5; i++) { const a = Math.PI + i * Math.PI / 4; line(x, () => { x.moveTo(Math.cos(a) * 11, -3 + Math.sin(a) * 11); x.lineTo(Math.cos(a) * 14, -3 + Math.sin(a) * 14); }); } };
  const sw = (x, k) => { const w = 42, h = 24, q = Math.max(0, Math.min(1, k)); x.beginPath(); x.roundRect(-w / 2, -h / 2, w, h, h / 2); x.save(); x.globalAlpha = q; x.fill(); x.restore(); x.stroke(); x.save(); x.fillStyle = q > .5 ? FILL : INK; x.beginPath(); x.arc((q - .5) * (w - h), 0, 7.5, 0, TAU); x.fill(); x.restore(); };
  return {
    step(dt) { go(up, L.offer ? 1 : 0, 14, .82, dt); go(flip, L.kept ? 1 : 0, 26, .85, dt); },
    hit: (x, y) => L.offer && Math.hypot(x, y - TOP - R) < R,
    draw(x) {
      if (up.k < .01) return; [FILL, INK] = isLight() ? [...S.pairs.Citrus].reverse() : S.pairs.Citrus; x.save(); x.beginPath(); x.arc(0, 0, 180, 0, TAU); x.clip(); x.translate(0, TOP + 100 * (1 - up.k)); x.beginPath(); x.arc(0, R, R, 0, TAU);
      const g = x.createLinearGradient(0, 0, 0, 94); g.addColorStop(0, mix(FILL, 255, isLight() ? .1 : .3)); g.addColorStop(1, mix(FILL, 0, .08)); x.fillStyle = g; x.fill();
      x.strokeStyle = x.fillStyle = INK; x.lineWidth = 2; x.lineCap = x.lineJoin = 'round'; x.save(); x.translate(-31, 24); bulb(x, L.kept); x.restore(); x.save(); x.translate(15, 22); sw(x, flip.k); x.restore();
      x.textAlign = 'center'; x.font = '500 15px ' + FONT; x.fillText(L.kept ? 'The lights stay on' : 'Keep the lights on', 0, 51); x.font = '500 13px ' + FONT; x.fillText(L.kept ? 'until the show ends' : 'for the rest of the show', 0, 68); x.restore();
    } };
};
