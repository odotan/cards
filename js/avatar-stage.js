/* avatar-stage.js: an avatar by himself, with no words and no finger (task 27): all of him, going through his moves one after another, for the screensaver and the live pages of Settings > Avatar, which show the same full size.
   AVATAR_LIFE is what every avatar on a screen does by himself, in the avatar maker (js/avatar-round.js) too: he blinks, looks about, and does a move again and again.
   window.AVATAR_STAGE(opt) answers { step, paint }, or him in a clock (js/clock-faces.js), or the clock alone: points are from the top left of a square of 360, as in AVATAR_SCREEN. Plain script, no library. */
(() => {
  'use strict';
  const P = window.AVATAR_PARTS, Y = window.AVATAR_BODY, V = window.AVATAR_DRAW, M = window.AVATAR_MOVES, R = 180, { mix } = Y, any = n => Math.floor(Math.random() * n);

  const idle = M.get('idle'), rest = { ...idle, loop: 0, keys: [idle.keys[0], { ...idle.keys[1], t: .5 }] }, again = m => () => ({ move: rest, then: () => ({ move: m, then: again(m) }) });
  const start = (B, m) => { B.play(m, m.loop || m.stay ? null : again(m)); };   // a move that ends is done again, with a breath between
  function alive() {   // his eyes: at says where he looks, or null while nobody tells him
    let blink = 2, clock = 0; return { step(B, dt, at) { clock += dt; blink -= dt; if (blink < -.13) blink = 1.6 + Math.random() * 3; B.blink = blink < 0 ? 1 : 0; const to = at || [Math.sin(clock / 1.9) * .7, Math.sin(clock / 2.7) * .3], was = B.look || [0, 0]; B.look = [mix(was[0], to[0], .12), mix(was[1], to[1], .12)]; } };
  }
  window.AVATAR_LIFE = { start, alive };

  /* What is left of him with some of the boxes of Settings > Avatar > Parts off: on has a bit for each of BOXES, in that order. A part with a style for nothing gets that, the others are not drawn */
  const BOXES = ['hair', 'brows', 'nose', 'mouth', 'beard', 'marks', 'ears', 'glasses', 'phones', 'hat', 'shirt', 'neck', 'hands', 'pants', 'shoes', 'hold'], NOTHING = { hair: 'Bald', shoes: 'Barefoot' };
  function less(av, on) {
    const a = P.copy(av), hide = {}; let left = on; for (const id of BOXES) { const yes = left % 2; left = Math.floor(left / 2); if (yes) continue; const s = P.of(id, NOTHING[id] || 'None'); if (s >= 0) a[id].s = s; else hide[id] = 1; }
    return { av: a, hide };
  }

  // Which of the boxes he has anything for, as one number like on, and over those bits what he wears at his neck
  window.AVATAR_HAS = av => { let n = 0, bit = 1; for (const id of BOXES) { if (av[id].s !== P.of(id, NOTHING[id] || 'None')) n += bit; bit *= 2; } return n + bit * av.neck.s; };

  /* Who stands in the clock (js/clock-faces.js): Jonemo, FACE being js/circle-face.js, or an avatar's head, alive */
  const E = 30, PAGE = '#1C2841', LINES = ['#C8D3EB', PAGE];   // E: an eye's radius when Jonemo is as large as in his show; PAGE: the clock's page, LINES: his two colors, which are the page's own on the device (main/js/jscanvas.h)
  function jonemo(FACE) {
    const H = window.SHARED_STYLES.live.hands, life = alive(), B = { look: [0, 0], blink: 0 }; let t = 0; const eyes = (g, x, y, r, lx, ly) => FACE.draw(g, x, y, r, { ...FACE.REST, px: lx, py: ly, lid: B.blink, lidR: B.blink }, {}, LINES[0], LINES[1], PAGE);
    const him = (g, x, y, k, p) => {
      const e = E * k, on = FACE.wears(), has = FACE.has(), q = { ...FACE.REST, ...p, lid: B.blink, lidR: B.blink }; g.save(); g.translate(x, y + (p.nod || 0)); if (p.lean) g.rotate(p.lean);
      if (on.length) FACE.dressed(g, 0, 0, e, on, LINES[0], LINES[1], PAGE, has, q); FACE.draw(g, 0, 0, e, q, has, LINES[0], LINES[1], PAGE); g.restore();
    };
    return {
      step(dt) { t += dt; life.step(B, dt, null); }, middle(g, r, eye, lx, ly) { eyes(g, 0, 0, eye, lx, ly); },
      alone(g) {
        const on = FACE.wears(), has = FACE.has(), a = FACE.up(has, on), b = FACE.down(has, on), hands = FACE.hands(), far = FACE.out(on) + H.beside, k = Math.min(1, .8 * R / Math.max(a, b) / E, 1.5 * R / (a + b) / E, hands ? H.room * R / far / E : 1), e = E * k, y = (a - b) / 2 * e; him(g, 0, y, k, { px: B.look[0], py: B.look[1] });
        if (hands) for (const side of [-1, 1]) window.HIS_HAND.draw(g, { x: side * far * e, y: y + (H.low + .12 * Math.sin(t * 1.7 + side)) * e, r: side * .1 * Math.sin(t * 1.3), side, U: window.HIS_HAND.size * e, shut: 0, point: 0 }, LINES[0], LINES[1]);
      },
      him,
    };
  }
  function other(B) {
    const life = alive(); let at = null; const head = (g, x, y, r) => { g.save(); g.beginPath(); g.arc(x, y, r, 0, 7); g.clip(); V.draw(g, B, V.camera(B, ['head', 1.22], r, x, y), null); g.restore(); };
    return { step(dt) { B.step(dt); life.step(B, dt, at); }, middle(g, r, eye, lx, ly) { at = [lx, ly]; head(g, 0, 0, r); }, him(g, x, y, k, p) { at = [p.px, p.py]; head(g, x, y + (p.nod || 0), k * 150); } };
  }

  /* opt: avatar, his own; who: 0 Jonemo, 1 the avatar, 2 somebody new, under 0 nobody; parts: which boxes are on; clock: 0 none, 1 to 5 that one of js/clock-faces.js, 6 any of them, another one each minute: whoever it is stands in it;
     seconds(), glide(), half, hour(), minute(), second() as js/clock-faces.js has them; FACE: for Jonemo, js/circle-face.js; bare: only the clock, with no page of its own under it; glass(g): what else lies over the dark page and its clock, the web app's shade; whoever is there stands in front of it. On the screensaver Jonemo without a clock has a show of his own: here he only stands and looks about */
  const FACE_S = 60, OPENS_S = .7;   // so long one clock, then the next opens over it like a circle
  // the full hour is near, or has just been: whoever is there juggles it, and the clock stays for it
  const HOUR_NEAR = window.HOUR_NEAR = (minute, second) => minute === 59 && second >= 46 || minute === 0 && second < 7;
  /* Across the glass, like Jonemo (js/bounce.js): first only his head is there, in a circle, then it gets small and bounces off the edge. trip: 0 none, 1 he comes close, 2 on his way, 3 all of him comes back; close: how far the circle has closed round his head.
     While he is on his way he stands still, or his outline would not fit, and only his face moves. Over a clock his head stands in front of it, FRONT of that size all the time, and goes across from time to time; his outline is taken before the clock opens (seen: 0 not asked for, 1 on that picture, 2 done). opt.juggles(yes): who it is juggles the digits from now on, and stands low. opt.ride: see(him, base) takes the outline and keeps it, go(him, base), on(), step(dt), stop(), u(), v(), since(), paint(g, him) }, him(g) being his head round 0, 0 */
  const HEAD = .8 * R, VIEW = ['head', 1.25], TRIP_S = 1.4, FRONT = window.SHARED_STYLES.live.front, soft = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); };
  window.AVATAR_STAGE = opt => {
    let B = null, cam = null, turn = 0, left = 1.2, clock = null, stands = null, held = 0, was = null, over = 1, juggled = false, no = any(5), trip = 0, tt = 0, close = 0, front = false, known = false, seen = 0; const life = alive(), DANCES = M.list.filter(m => m.group === 'Dance' && m.id !== 'prance'), JUMPS = M.list.filter(m => m.group === 'Jump');
    let whole = null; function put(av) { whole = av; const l = less(av, opt.parts); if (B) B.set(l.av); else B = Y.make(l.av); B.hide = l.hide; }
    const him = g => { g.save(); g.beginPath(); g.arc(0, 0, HEAD, 0, 7); g.clip(); V.draw(g, B, V.camera(B, VIEW, HEAD, 0, 0), null); g.restore(); };
    function next() {   // dance, prance, jump, across the glass, and around again
      const k = turn % 4, l = k ? JUMPS : DANCES; turn++; if (k === 3) { trip = 1; tt = 0; B.play(idle); return; } left = k === 1 ? 6 : 8; start(B, k === 1 ? M.get('prance') : l[any(l.length)]);
    }
    function tell() {   // another clock each time; at a full hour he juggles it
      no++; const near = HOUR_NEAR(opt.minute(), opt.second()), face = near && stands ? 4 : Math.min(opt.clock > 5 ? no % 5 : opt.clock - 1, stands ? 4 : 3);   // nobody there, nobody juggles
      juggled = face === 4; if (opt.juggles) opt.juggles(juggled ? 1 : 0); front = opt.who > 0 && !juggled; if (!front && trip) { opt.ride.stop(); trip = 0; }   // who juggles stands in the clock
      clock = window.CLOCK_FACE({ face, seconds: opt.seconds, glide: opt.glide, half: opt.half, hour: opt.hour, minute: opt.minute, second: opt.second, moves: opt.moves, who: front ? null : stands }); held = 0;
    }
    function before(dt) {   // his head in front of the clock: he looks about, and across the glass he goes, as big as he is
      const s = Math.min(1, dt * 12), at = B.look || [0, 0]; if (trip === 2) opt.ride.step(dt); if (trip === 2 && !opt.ride.on()) { trip = 0; left = FRONT.stays_s; }
      if (trip === 2) { B.look = [mix(at[0], opt.ride.u(), s), mix(at[1], opt.ride.v(), s)]; B.blink = opt.ride.since() < .24 ? 1 : 0; return; }
      B.step(dt); life.step(B, dt, null); left -= dt; if (left < 0 && seen === 2) { trip = 2; B.blink = 0; opt.ride.go(him, FRONT.size); }
    }
    function change() { was = clock; tell(); over = 0; }   // over the one there is now

    if (opt.who > 0) { put(opt.who === 2 ? P.random(1 + any(999999)) : opt.avatar); B.play(idle); B.step(.05); }
    if (opt.who >= 0 && (opt.clock || !opt.who)) stands = opt.who ? other(B) : jonemo(opt.FACE); if (opt.clock) tell(); if (front) { over = 0; left = FRONT.stays_s / 2; } const dark = opt.who <= 0 || !!opt.clock;
    return {
      step(dt) {
        dt = Math.min(.05, dt);
        if (dark) {
          if (front && !seen) { opt.ride.see(him, FRONT.size); seen = 1; return; } if (seen === 1) { if (opt.ride.seen()) seen = 2; else return; }
          held += dt; over = Math.min(1, over + dt / OPENS_S); if (over >= 1) was = null; if (front) before(dt); else if (stands) stands.step(dt); if (!clock) return;
          const hour = HOUR_NEAR(opt.minute(), opt.second()); if (!was && (hour ? stands && !juggled : held > FACE_S && (opt.clock > 5 || juggled && opt.clock !== 5))) change(); clock.step(dt); if (was) was.step(dt); return;
        }
        if (trip === 2) { opt.ride.step(dt); const n = Math.min(1, dt * 12), was = B.look || [0, 0]; B.look = [mix(was[0], opt.ride.u(), n), mix(was[1], opt.ride.v(), n)]; B.blink = opt.ride.since() < .24 ? 1 : 0; if (!opt.ride.on()) { trip = 3; tt = 0; } return; }
        if (trip) { tt += dt; const p = soft(tt / TRIP_S); close = trip === 1 ? p : 1 - p; if (tt > TRIP_S + .3) { if (trip === 1) { trip = 2; B.blink = 0; opt.ride.go(him, 1); return; } trip = 0; left = .5; } } else { left -= dt; if (left < 0) next(); }
        B.step(dt); life.step(B, dt, null);
        const to = trip === 1 ? V.camera(B, VIEW, HEAD, R, R) : V.camera(B, ['all'], .86 * R, R, .95 * R, 1), k = Math.min(1, dt * 5); if (!cam) cam = { ...to }; else { cam.S = mix(cam.S, to.S, k); cam.x = mix(cam.x, to.x, k); cam.y = mix(cam.y, to.y, k); }
      },
      put(parts) { if (opt.parts === parts) return; opt.parts = parts; if (B) put(whole); },   // other boxes are on: he has it at once
      paint(g, x, y, k) {   // x, y, k: how far beside and under the middle and how big all of it is, while something stands beside it
        g.save(); g.beginPath(); g.arc(R, R, R, 0, 7); g.clip(); const page = () => { if (opt.bare) { g.clearRect(0, 0, 2 * R, 2 * R); return; } g.fillStyle = dark ? PAGE : V.LIGHT; g.fillRect(0, 0, 2 * R, 2 * R); }; page(); const it = f => { g.save(); g.translate(R + x, R + y); g.scale(k, k); f(); g.restore(); };
        if (!dark) { if (cam) it(() => { if (trip === 2) opt.ride.paint(g, him); else { if (close > 0) { g.beginPath(); g.arc(0, 0, mix(1.5 * R, HEAD, close), 0, 7); g.clip(); } g.translate(-R, -R); V.draw(g, B, cam, null); } }); g.restore(); return; }
        const head = () => it(() => { if (trip === 2) opt.ride.paint(g, him); else { g.scale(FRONT.size, FRONT.size); him(g); } }); if (seen === 1) { head(); g.restore(); return; }
        g.save(); if (over < 1) { if (was) it(() => was.paint(g)); g.beginPath(); g.arc(R, R, Math.max(1, R * over * over * (3 - 2 * over)), 0, 7); g.clip(); page(); } if (clock) it(() => clock.paint(g)); g.restore(); if (opt.glass && !opt.bare) opt.glass(g); if (!clock && stands) it(() => stands.alone(g)); if (front) head(); g.restore();
      },
      dark: () => dark, end: () => { opt.ride.stop(); },   // dark: it stands on the dark page of a clock and of Jonemo
    };
  };
})();
