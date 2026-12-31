/* avatar-stage.js: an avatar by himself, with no words and no finger (task 27): all of him, going through his moves one after another, for the screensaver, or only his head, for the small picture on Settings > Avatar.
   AVATAR_LIFE is what every avatar on a screen does by himself, in the avatar maker (js/avatar-round.js) too: he blinks, looks about, and does a move again and again.
   window.AVATAR_STAGE(opt) answers { step, paint }: points are from the top left of a square of 360, as in AVATAR_SCREEN. Plain script, no library. */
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

  // Which of the boxes he has anything for, as one number like on
  window.AVATAR_HAS = av => { let n = 0, bit = 1; for (const id of BOXES) { if (av[id].s !== P.of(id, NOTHING[id] || 'None')) n += bit; bit *= 2; } return n; };

  // opt: avatar, his own; who: 1 him, 2 somebody new; parts: which boxes are on; head: only his head
  window.AVATAR_STAGE = opt => {
    let B = null, cam = null, turn = 0, left = 0; const life = alive(), DANCES = M.list.filter(m => m.group === 'Dance' && m.id !== 'prance'), JUMPS = M.list.filter(m => m.group === 'Jump');
    function put(av) { const l = less(av, opt.parts); if (B) B.set(l.av); else B = Y.make(l.av); B.hide = l.hide; }
    function next() {   // dance, prance, jump, and around again; of his head alone, somebody new now and then
      if (opt.head) { left = 4; if (opt.who === 2 && turn) put(P.random(1 + any(999999))); turn++; return; }
      const k = turn % 3, l = k ? JUMPS : DANCES; turn++; left = k === 1 ? 6 : 8; start(B, k === 1 ? M.get('prance') : l[any(l.length)]);
    }
    put(opt.who === 2 ? P.random(1 + any(999999)) : opt.avatar); B.play(idle); B.step(.05); if (!opt.head) left = 1.2;
    return {
      step(dt) {
        dt = Math.min(.05, dt); left -= dt; if (left < 0) next(); B.step(dt); life.step(B, dt, null);
        const to = opt.head ? V.camera(B, ['hat', 1.75], R, R, R + .06 * R) : V.camera(B, ['all'], .86 * R, R, .95 * R, 1), k = Math.min(1, dt * 5); if (!cam) cam = { ...to }; else { cam.S = mix(cam.S, to.S, k); cam.x = mix(cam.x, to.x, k); cam.y = mix(cam.y, to.y, k); }
      },
      paint(g, y, k) {   // on his own light page; y, k: how far under the middle and how big he is, while something stands beside him
        if (!cam) return; g.save(); g.beginPath(); g.arc(R, R, R, 0, 7); g.clip(); g.fillStyle = V.LIGHT; g.fillRect(0, 0, 2 * R, 2 * R); g.translate(R, R + y); g.scale(k, k); g.translate(-R, -R); V.draw(g, B, cam, null); g.restore();
      },
    };
  };
})();
