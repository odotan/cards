/* avatar-stage.js: an avatar by himself, with no words and no finger (task 27): all of him, going through his moves one after another, for the screensaver, or only his head, for the small picture on Settings > Display > Screensaver.
   AVATAR_LIFE is what every avatar on a screen does by himself, in the avatar maker (js/avatar-round.js) too: he blinks, looks about, and does a move again and again.
   window.AVATAR_STAGE(opt) answers { step, paint }, with the clock too (js/clock-faces.js) when it is on: points are from the top left of a square of 360, as in AVATAR_SCREEN. Plain script, no library. */
(() => {
  'use strict';
  const P = window.AVATAR_PARTS, Y = window.AVATAR_BODY, V = window.AVATAR_DRAW, M = window.AVATAR_MOVES, R = 180, { mix } = Y, any = n => Math.floor(Math.random() * n);

  const idle = M.get('idle'), rest = { ...idle, loop: 0, keys: [idle.keys[0], { ...idle.keys[1], t: .5 }] }, again = m => () => ({ move: rest, then: () => ({ move: m, then: again(m) }) });
  const start = (B, m) => { B.play(m, m.loop || m.stay ? null : again(m)); };   // a move that ends is done again, with a breath between
  function alive() {   // his eyes: at says where he looks, or null while nobody tells him
    let blink = 2, clock = 0; return { step(B, dt, at) { clock += dt; blink -= dt; if (blink < -.13) blink = 1.6 + Math.random() * 3; B.blink = blink < 0 ? 1 : 0; const to = at || [Math.sin(clock / 1.9) * .7, Math.sin(clock / 2.7) * .3], was = B.look || [0, 0]; B.look = [mix(was[0], to[0], .12), mix(was[1], to[1], .12)]; } };
  }
  window.AVATAR_LIFE = { start, alive };

  /* What is left of him with some of the boxes of Settings > Display > Screensaver > Parts off: on has a bit for each of BOXES, in that order. A part with a style for nothing gets that, the others are not drawn */
  const BOXES = ['hair', 'brows', 'nose', 'mouth', 'beard', 'marks', 'ears', 'glasses', 'phones', 'hat', 'shirt', 'neck', 'hands', 'pants', 'shoes', 'hold'], NOTHING = { hair: 'Bald', shoes: 'Barefoot' };
  function less(av, on) {
    const a = P.copy(av), hide = {}; let left = on; for (const id of BOXES) { const yes = left % 2; left = Math.floor(left / 2); if (yes) continue; const s = P.of(id, NOTHING[id] || 'None'); if (s >= 0) a[id].s = s; else hide[id] = 1; }
    return { av: a, hide };
  }

  // Which of the boxes he has anything for, as one number like on
  window.AVATAR_HAS = av => { let n = 0, bit = 1; for (const id of BOXES) { if (av[id].s !== P.of(id, NOTHING[id] || 'None')) n += bit; bit *= 2; } return n; };

  /* Who stands in the clock (js/clock-faces.js): Jonemo, FACE being js/circle-face.js, or an avatar's head, alive */
  const E = 30, LINES = [V.LIGHT, V.DARK], PAGE = '#1C2841';   // E: an eye's radius when Jonemo is as large as in his show; PAGE: the clock's page, on the device with its shade (main/js/jscanvas.h)
  function jonemo(FACE) {
    const life = alive(), B = { look: [0, 0], blink: 0 }, eyes = (g, x, y, r, lx, ly) => FACE.draw(g, x, y, r, { ...FACE.REST, px: lx, py: ly, lid: B.blink, lidR: B.blink }, {}, LINES[0], LINES[1], PAGE);
    return {
      step(dt) { life.step(B, dt, null); }, middle(g, r, eye, lx, ly) { eyes(g, 0, 0, eye, lx, ly); },
      him(g, x, y, k, p) {
        const e = E * k, on = FACE.wears(), has = FACE.has(), q = { ...FACE.REST, ...p, lid: B.blink, lidR: B.blink }; g.save(); g.translate(x, y + (p.nod || 0)); if (p.lean) g.rotate(p.lean);
        if (on.length) FACE.dressed(g, 0, 0, e, on, LINES[0], LINES[1], PAGE, has, q); FACE.draw(g, 0, 0, e, q, has, LINES[0], LINES[1], PAGE); g.restore();
      },
    };
  }
  function other(B) {
    const life = alive(); let at = null; const head = (g, x, y, r) => { g.save(); g.beginPath(); g.arc(x, y, r, 0, 7); g.clip(); V.draw(g, B, V.camera(B, ['head', 1.22], r, x, y), null); g.restore(); };
    return { step(dt) { B.step(dt); life.step(B, dt, at); }, middle(g, r, eye, lx, ly) { at = [lx, ly]; head(g, 0, 0, r); }, him(g, x, y, k, p) { at = [p.px, p.py]; head(g, x, y + (p.nod || 0), k * 150); } };
  }

  /* opt: avatar, his own; who: 0 Jonemo, 1 the avatar, 2 somebody new, under 0 nobody; parts: which boxes are on; head: only his head, small;
     clock: 0 none, 1 with hands, 2 with digits, 3 any of them, and seconds, half, hour(), minute(), second() as js/clock-faces.js has them; FACE: for Jonemo, js/circle-face.js; glass(g): what else lies over the clock, the web app's shade */
  const MOVES_S = 23, CLOCK_S = 20, ALONE_S = 60, OPENS_S = .7;   // so long the moves, then the clock, which opens like a circle; Jonemo and nobody have only the clock here: his show is not from this page. With nobody there one clock follows the other
  // the full hour is near, or has just been: whoever is there juggles it, and the clock stays for it
  const HOUR_NEAR = window.HOUR_NEAR = (minute, second) => minute === 59 && second >= 46 || minute === 0 && second < 7;
  /* Across the glass, like Jonemo (js/bounce.js): first only his head is there, in a circle, then it gets small and bounces off the edge. trip: 0 none, 1 he comes close, 2 on his way, 3 all of him comes back; close: how far the circle has closed round his head.
     While he is on his way he stands still, or his outline would not fit, and only his face moves. opt.ride: { go(him), on(), step(dt), end(), u(), v(), since(), paint(g, him) }, him(g) being his head round 0, 0 */
  const HEAD = .8 * R, VIEW = ['head', 1.25], TRIP_S = 1.4, soft = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); };
  window.AVATAR_STAGE = opt => {
    let B = null, cam = null, turn = 0, left = 0, clock = null, stands = null, open = 0, held = 0, was = null, over = 1, juggled = false, no = any(3), trip = 0, tt = 0, close = 0; const life = alive(), moves = opt.who > 0 && !opt.head, DANCES = M.list.filter(m => m.group === 'Dance' && m.id !== 'prance'), JUMPS = M.list.filter(m => m.group === 'Jump');
    function put(av) { const l = less(av, opt.parts); if (B) B.set(l.av); else B = Y.make(l.av); B.hide = l.hide; }
    const him = g => { g.save(); g.beginPath(); g.arc(0, 0, HEAD, 0, 7); g.clip(); V.draw(g, B, V.camera(B, VIEW, HEAD, 0, 0), null); g.restore(); };
    function next() {   // dance, prance, jump, across the glass, and around again; of his head alone, somebody new now and then
      if (opt.head) { left = 4; if (opt.who === 2 && turn) put(P.random(1 + any(999999))); turn++; return; }
      const k = turn % 4, l = k ? JUMPS : DANCES; turn++; if (k === 3) { trip = 1; tt = 0; B.play(idle); return; } left = k === 1 ? 6 : 8; start(B, k === 1 ? M.get('prance') : l[any(l.length)]);
    }
    function tell() {   // another clock each time; at a full hour he juggles it
      no++; const near = HOUR_NEAR(opt.minute(), opt.second()), digits = opt.clock === 2 || opt.clock === 3 && no % 5 > 2, face = near && stands ? 4 : digits ? (opt.clock === 2 ? no % 3 === 2 : no % 5 === 4) && stands ? 4 : 3 : no % (opt.clock === 3 ? 5 : 3);
      clock = window.CLOCK_FACE({ face, seconds: opt.seconds, half: opt.half, hour: opt.hour, minute: opt.minute, second: opt.second, who: stands }); held = 0; juggled = face === 4;
    }
    function change() { was = clock; tell(); over = 0; }   // over the one there is now

    if (opt.who > 0) { put(opt.who === 2 ? P.random(1 + any(999999)) : opt.avatar); B.play(idle); B.step(.05); if (!opt.head) left = 1.2; }
    if (opt.clock) { stands = opt.who < 0 ? null : opt.who ? other(B) : jonemo(opt.FACE); if (!moves) { tell(); open = 1; } }
    return {
      step(dt) {
        dt = Math.min(.05, dt); held += dt; over = Math.min(1, over + dt / OPENS_S); if (over >= 1) was = null; const hour = opt.clock > 0 && !opt.head && HOUR_NEAR(opt.minute(), opt.second());
        if (clock && !was) { if (hour && stands && !juggled || opt.who < 0 && opt.clock !== 2 && held > ALONE_S) change(); }
        if (moves && opt.clock) { if (hour && trip === 2) opt.ride.end(); if (!clock && !trip && (held > MOVES_S || hour)) { B.play(idle); tell(); } if (clock && held > CLOCK_S && !hour) { open -= dt / OPENS_S; if (open <= 0) { open = 0; clock = null; held = left = 0; } } else if (clock) open = Math.min(1, open + dt / OPENS_S); }
        if (clock) { clock.step(dt); if (was) was.step(dt); if (stands) stands.step(dt); } if (opt.who <= 0 || clock) return;
        if (trip === 2) { opt.ride.step(dt); const n = Math.min(1, dt * 12), was = B.look || [0, 0]; B.look = [mix(was[0], opt.ride.u(), n), mix(was[1], opt.ride.v(), n)]; B.blink = opt.ride.since() < .24 ? 1 : 0; if (!opt.ride.on()) { trip = 3; tt = 0; } return; }
        if (trip) { tt += dt; const p = soft(tt / TRIP_S); close = trip === 1 ? p : 1 - p; if (tt > TRIP_S + .3) { if (trip === 1) { trip = 2; B.blink = 0; opt.ride.go(him); return; } trip = 0; left = .5; } } else { left -= dt; if (left < 0) next(); }
        B.step(dt); life.step(B, dt, null);
        const to = trip === 1 ? V.camera(B, VIEW, HEAD, R, R) : opt.head ? V.camera(B, ['hat', 1.75], R, R, R + .06 * R) : V.camera(B, ['all'], .86 * R, R, .95 * R, 1), k = Math.min(1, dt * 5); if (!cam) cam = { ...to }; else { cam.S = mix(cam.S, to.S, k); cam.x = mix(cam.x, to.x, k); cam.y = mix(cam.y, to.y, k); }
      },
      paint(g, y, k) {   // y, k: how far under the middle and how big all of it is, while something stands beside it
        const o = open * open * (3 - 2 * open); g.save(); g.beginPath(); g.arc(R, R, R, 0, 7); g.clip();
        if (o < 1 && cam) { g.fillStyle = V.LIGHT; g.fillRect(0, 0, 2 * R, 2 * R); g.save(); g.translate(R, R + y); g.scale(k, k); if (trip === 2) opt.ride.paint(g, him); else { if (close > 0) { g.beginPath(); g.arc(0, 0, mix(1.5 * R, HEAD, close), 0, 7); g.clip(); } g.translate(-R, -R); V.draw(g, B, cam, null); } g.restore(); }
        if (clock) { if (o < 1) { g.beginPath(); g.arc(R, R, Math.max(1, R * o), 0, 7); g.clip(); } g.fillStyle = PAGE; g.fillRect(0, 0, 2 * R, 2 * R); const it = c => { g.save(); g.translate(R, R + y); g.scale(k, k); c.paint(g); g.restore(); }; if (was) { it(was); g.beginPath(); g.arc(R, R, Math.max(1, R * over * over * (3 - 2 * over)), 0, 7); g.clip(); g.fillRect(0, 0, 2 * R, 2 * R); } it(clock); if (opt.glass) opt.glass(g); }
        g.restore();
      },
      dark: () => open > .5,   // what is there now is the clock, on its dark page
    };
  };
})();
