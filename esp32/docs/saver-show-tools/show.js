/* His screensaver show: a hat, two hands, and short bits he plays in changing order.
   Lengths are pixels of the 360 circle from its middle, down being more; u and v are in radii of his eye. Times are seconds.
   Every moving number is a spring that is told where to go, so a bit is only a list of "go there, wait": a table on the puck. */
window.SHOW = (FACE, on, setOn) => {
  const S = window.SHARED_STYLES, CL = S.clothes, LOOK = S.face.look, TAU = Math.PI * 2, DARK = S.pair[0], INK = S.pair[1], MARBLES = S.marbles;
  const PULL = 1010, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), rnd = (a, b) => a + Math.random() * (b - a), pick = a => a[Math.floor(Math.random() * a.length)];
  /* ---- springs: w how quick, z how much it swings past (1 is not at all) ---- */
  const all = [], spring = (x, w, z) => { const s = { x, v: 0, to: x, w, z }; all.push(s); return s; };
  const go = (s, dt) => { s.v += ((s.to - s.x) * s.w * s.w - 2 * s.z * s.w * s.v) * dt; s.x += s.v * dt; if (Math.abs(s.v) < .004 && Math.abs(s.to - s.x) < .0004) { s.x = s.to; s.v = 0; } };
  const F = {}; for (const [k, v] of Object.entries(FACE.REST)) if (k !== 'tm') F[k] = spring(v, k === 'px' || k === 'py' ? 17 : k.startsWith('lid') ? 26 : 15, k.startsWith('b') ? .55 : k.startsWith('lid') ? 1 : .72);
  const B = { e: spring(30, 9, .8), eye: spring(-8, 9, .8), neck: spring(70, 9, .8), oy: spring(330, 8, .62), nod: spring(0, 15, .42), lean: spring(0, 9, .5), low: spring(0, 14, .6) };
  const hand = side => ({ side, x: spring(side * 110, 10.5, .74), y: spring(290, 10.5, .74), r: spring(0, 12, .6), curl: spring(.2, 18, .9), point: spring(0, 18, .9), at: null, rot: 0 });
  const R = hand(1), L = hand(-1), hat = { is: 'gone', x: 0, y: 0, r: 0, v: { x: 0, y: 0, r: 0 }, by: null, off: null };
  let lipsAt = 0, lipsNow = null, tm = 0, bit = null, wait = 0, now = 'idle', last = '', look = { free: true, at: null }, wander = [0, 0], wanderAt = 0, blinkAt = 2, talk = 0, sylAt = 0, beat = 0, wave = 0, tap = 0, ball = null, touched = -99, held = false, talking = false, queue = null, paused = false;

  /* ---- where things are ---- */
  const h = () => FACE.has(), worn = () => on('tie'), ears = () => on('headphones');
  const crown = () => ears() ? FACE.top(h()) + .92 : on('brow') ? 2.4 : on('lash') ? 1.78 : 1.4, neckY = () => B.neck.x + B.oy.x * 1, eyeY = () => B.eye.x + B.oy.x + B.nod.x;
  const turn = (x, y) => { const c = Math.cos(B.lean.x), s = Math.sin(B.lean.x), n = neckY(); return [x * c - (y - n) * s, n + x * s + (y - n) * c]; };   // his head leans round his neck
  const at = (u, v) => () => turn(u * B.e.x, eyeY() + v * B.e.x), chest = (u, v) => () => [u * B.e.x, neckY() + v * B.e.x];
  const cup = v => () => [4.05 * B.e.x, Math.min(50, eyeY() + v * B.e.x)];   // by the foot of the right cup, clear of his eye
  const lift = () => (F.bl.x + F.br.x) / 2 * S.face.brow.lift * (on('brow') && !ears() ? 1 : 0);   // with the headphones on, the hat rests on their band, clear of it (Ofir 06:13), whatever his brows do
  const seat = () => { const [x, y] = turn(0, eyeY() - (crown() + lift() - (ears() ? 0 : B.low.x) * (crown() + .1)) * B.e.x); return [x, y, B.lean.x + (hat.tilt || 0)]; };
  const RIM = 2.55, brim = side => () => { const e = B.e.x, c = Math.cos(hat.r), s = Math.sin(hat.r); return [hat.x + side * RIM * e * c + .1 * e * s, hat.y + side * RIM * e * s - .02 * e]; };
  // the bow tie has one place, near the bottom, and one size, whatever else he has on (Ofir 06:14); its unit is that of a 30 px eye
  const TIE = { y: 124, e: 30 }, tieY = () => TIE.y + B.oy.x;
  function fit() {   // his size and his place: the largest that fits between the top of the circle and the bow tie, in the middle of that room
    const top = FACE.top(h()) + (on('hat') ? ears() ? 2.85 : 1.95 : ears() ? CL.crown : 0), up = on('hat') ? .95 : 0, bot = FACE.bottom(h()), from = -166, room = (worn() ? TIE.y - 12 : 166) - from;   // up: to lift his hat
    const e = cl(room / (top + up + bot), 25, 33); B.e.to = e; B.eye.to = from + top * e + Math.max(up * e, (room - (top + bot) * e) / 2); B.neck.to = B.eye.to + bot * e + CL.gap * e / 15;
  }

  /* ---- the little language the bits are written in ---- */
  const face = o => { for (const k in o) F[k].to = o[k]; }, calm = () => { face({ pr: S.face.pupil, tilt: 0, mx: 0, lid: 0, lidR: 0, ...S.face.rest }); lips(); talk = 0; };
  // between his acts the mouth is now plain, now a smile and now and then a frown (Ofir 05:15: "the mouth sometimes smiles, obviously. And sometimes frowns")
  const [SMILE, FROWN] = S.face.self.faces.map(f => f[1]), LIPS = [{}, SMILE, SMILE, FROWN], lips = () => { let n; do n = pick(LIPS); while (n === lipsNow && n.mc < 0); lipsNow = n; face({ mw: S.face.rest.mw, mc: S.face.rest.mc, ...n }); lipsAt = tm + (n.mc < 0 ? rnd(1.6, 2.4) : rnd(2.4, 4.5)); };
  const hush = () => { talk = 0; talking = false; face({ mo: 0, mw: .85, mc: .6 }); };
  const see = p => { look = p ? { at: p } : { free: true }; }, YOU = () => [0, eyeY() + 2];
  const to = (H, p, rot = 0, curl = .1, point = 0) => { H.at = p; H.r.to = rot * H.side; H.curl.to = curl; H.point.to = point; };
  const away = H => { H.at = null; H.curl.to = .2; H.point.to = 0; H.r.to = 0; }, grab = H => { const [hx, hy] = [H.x.x, H.y.x]; hat.off = [hat.x - hx, hat.y - hy, hat.r - H.r.x]; hat.by = H; hat.is = 'hand'; };
  const wear = () => { hat.is = 'head'; hat.by = null; hat.v = { x: 0, y: 40, r: 0 }; };

  // two new faces (Ofir 04:51), to go beside shared/styles.js face.moods. tilt under 0 brings the inner ends of the brows down
  const NEW = { angry: { bl: .22, br: .22, tilt: -.95, pr: .36, mw: .6, mc: -.75, mo: 0 }, surprise: { bl: .95, br: .95, tilt: .1, pr: .32, mw: .34, mc: 0, mo: .46 } };

  /* ---- the bits ---- */
  const BITS = {
    *rise() { B.oy.to = B.oy.x = 330; calm(); see(() => [0, 0]); yield .3; B.oy.to = 158 - B.eye.to; yield .9; see(() => [-300, 60]); yield .75; see(() => [300, 60]); yield .75; see(YOU); face({ bl: .5, br: .5 }); yield .55; B.oy.to = 330; yield .55; B.oy.to = 0; face({ bl: .3, br: .3, mc: 1, mw: 1 }); yield 1; calm(); },
    *hello() { see(YOU); face({ bl: .5, br: .5, pr: .52 }); B.nod.v -= 110; yield .5; face({ bl: .25, br: .25, mc: 1, mw: 1.05, mo: .2 }); to(R, ears() ? cup(2) : at(3.75, .1), .12, 0); yield .5; wave = 1; yield 1.7; wave = 0; talk = 1; yield .7; hush(); face({ mc: 1, mw: 1.05, mo: 0 }); away(R); yield .9; calm(); },
    *chat() {
      const H = pick([R, L]), O = H === R ? L : R; see(YOU); face({ bl: .15, br: .15 }); yield .3; talk = 1; to(H, chest(H.side * 3.3, .4), .5, .05); yield 1.1; to(H, chest(H.side * 3.7, -.35), .75, 0); yield .8;
      if (Math.random() < .6) { to(O, chest(O.side * 3.5, .1), .65, 0); yield .9; away(O); } hush(); see(() => [H.side * -260, -170]); face({ mx: -.35 * H.side, mc: -.1, mw: .4, br: .45, bl: -.05 }); to(H, at(H.side * 1.9, 2.9), -.35, .75, 1); yield 1.2;
      see(YOU); face({ mx: 0, bl: .55, br: .55, pr: .55 }); B.nod.v -= 120; to(H, at(H.side * 3.3, -.5), .05, .85, 1); talk = 1; yield 1.5; hush(); away(H); yield .15;
      face({ mc: 1, mw: 1.15, mo: .45, bl: .3, br: .3, pr: .42 }); for (let i = 0; i < 4; i++) { B.nod.v -= 130; yield .21; } face({ mo: 0 }); yield .7; calm(); },
    *hatOn() {
      const H = R, s = H.side; see(() => [H.x.x, H.y.x - 40]); face({ br: .35 }); to(H, () => [s * 118, 285], -.15, 1); yield .3; hat.x = s * 118 - RIM * B.e.x * s; hat.y = 285; hat.r = 0; H.x.x = s * 118; H.y.x = 285; H.x.v = H.y.v = 0; grab(H); hat.off = [-s * RIM * B.e.x, -.05 * B.e.x, 0];
      to(H, at(s * 3.1, 4.45), .1, 1); see(() => [hat.x, hat.y - 20]); yield 1; face({ bl: .5, br: .5, mc: 1, mw: 1, pr: .54 }); to(H, at(s * 3.1, 4.1), -.14, 1); yield .45; to(H, at(s * 3.1, 4.45), .1, 1); yield .55; to(H, at(s * 4.3, .6), .5, 1); yield .3;
      see(() => [0, -400]); to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y - .95 * B.e.x]; }, 0, 1); yield .62; to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y]; }, 0, 1); yield .26; wear(); B.nod.v += 170; face({ lid: 1, lidR: 1 }); yield .2; H.curl.to = 0; yield .1;
      face({ lid: 0, lidR: 0, bl: .2, br: .2 }); see(YOU); to(H, brim(s), -.12, .6); yield .3; for (const q of [-.13, .1, -.07]) { hat.tilt = q * s; H.r.v += q * 30; yield .24; } away(H); face({ mc: 1, mw: 1.05 }); hat.tilt = pick([-.08, .06, 0]); yield 1; calm(); },
    *lift() {
      const H = pick([R, L]), s = H.side; see(YOU); face({ bl: .3, br: .3 }); to(H, brim(s), -.12, .35); yield .62; H.curl.to = 1; yield .16; grab(H); face({ mc: 1, mw: 1.05 });
      to(H, () => { const [x, y] = turn(0, eyeY() - B.nod.x - crown() * B.e.x); return [x + s * (RIM + .5) * B.e.x, y - (ears() ? .28 : .42) * B.e.x]; }, .24, 1); yield .42; B.lean.to = -.13 * s; B.nod.to = 11; face({ [s > 0 ? 'lid' : 'lidR']: 1 }); yield .95; B.nod.to = 0; B.lean.to = 0; face({ lid: 0, lidR: 0 }); talk = .8; yield .55; hush();
      to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y - .02 * B.e.x]; }, 0, 1); yield .5; wear(); B.nod.v += 90; H.curl.to = .2; yield .22; away(H); yield .7; calm(); },
    *toss() {
      const H = R, s = 1; see(() => [hat.x, hat.y]); face({ bl: .4, br: .4 }); to(H, brim(s), -.12, .35); yield .6; H.curl.to = 1; yield .14; grab(H); to(H, at(s * 4.2, .4), .45, 1); yield .3; to(H, at(s * 3.1, 3.9), .05, 1); yield .45; to(H, at(s * 3.1, 4.9), .05, 1); face({ mw: .4, mc: 0 }); yield .4;
      to(H, at(s * 3.1, -.6), 0, .3); yield .13; hat.is = 'air'; hat.by = null; { const [x, y] = seat(), v = 850, T = (v + Math.sqrt(Math.max(0, v * v - 2 * PULL * (hat.y - y)))) / PULL; hat.v = { x: (x - hat.x) / T, y: -v, r: (-TAU - hat.r) / T }; } face({ mw: .3, mo: .3, pr: .4, bl: .6, br: .6 }); yield .3; away(H); while (hat.is === 'air') yield .02;
      face({ lid: 1, lidR: 1, mo: 0 }); yield .18; face({ lid: 0, lidR: 0, mc: 1, mw: 1.15, mo: .3, bl: .3, br: .3, pr: .45 }); see(YOU); yield 1.1; calm(); },
    *sneeze() {
      see(() => [0, eyeY() + 60]); face({ mw: .35, mc: -.2, bl: .1, br: .1 }); yield .5; for (const k of [.3, .6]) { face({ mo: k * .6, mw: .5, bl: k, br: k, tilt: .5 }); B.nod.to = -9 * k - 3; yield .42; face({ mo: k * .3 }); yield .2; } B.nod.to = -14; face({ lid: 1, lidR: 1, mo: .55, bl: .9, br: .9 }); yield .5;
      B.nod.to = 0; B.nod.v = 520; face({ lid: 1, lidR: 1, mo: .12, mw: .55, bl: -.3, br: -.3, tilt: -.5 }); if (hat.is === 'head') { hat.is = 'air'; hat.v = { x: 0, y: -Math.min(330, Math.sqrt(2 * PULL * Math.max(10, hat.y + 174 - 1.95 * B.e.x))), r: .15 }; B.low.x = B.low.to = 1; while (hat.is === 'air') yield .02; B.nod.v += 80;
        face({ lid: 0, lidR: 0, mo: .22, mw: .25, mc: 0, bl: -.5, br: -.5, tilt: 0 }); see(YOU); yield 1.1; to(L, () => [hat.x - 2.05 * B.e.x, hat.y + .85 * B.e.x], -.12, .9, 1); yield .7; B.low.to = .42; face({ bl: .2, br: .2 }); L.y.v -= 160; see(() => [0, -400]); yield .55; B.low.to = 0; L.y.v -= 160; B.nod.v -= 60; yield .5; away(L); see(YOU); }
      else { yield .5; face({ lid: 0, lidR: 0, mo: .1, mw: .3, bl: .3, br: .3, tilt: 0 }); yield .7; }
      face({ mc: 1, mw: .95, mo: 0, bl: .35, br: .35 }); yield 1.2; calm(); },
    *marble() {
      ball = { x: rnd(-14, 14), y: -230, vx: 0, vy: 60, r: 17, c: pick(MARBLES), n: 0 }; see(() => [ball ? ball.x : 0, ball ? ball.y : 0]); face({ bl: .45, br: .45, pr: .54, mw: .3, mo: .16, mc: 0 }); let n = 0; while (ball) { if (ball.n > n) { n = ball.n; face({ lid: 1, lidR: 1 }); yield .12; face({ lid: 0, lidR: 0 }); } yield .03; }
      see(YOU); face({ mo: 0, bl: -.2, br: .6, mw: .5, mx: .15, mc: .1 }); yield .8; face({ mx: 0, mc: 1, mw: 1.1, bl: .3, br: .3 }); yield 1; calm(); },
    *tie() {
      see(() => [0, tieY()]); B.nod.to = 5; face({ mc: 0, mw: .5 }); to(R, () => [50, tieY() - 3], -1, .75); yield .75; for (const q of [.1, -.1, .06]) { B.lean.to = q; R.x.v += q * 900; yield .24; } B.lean.to = 0; B.nod.to = -7; see(() => [-220, -60]); face({ bl: .45, br: .45, mc: .5, mw: .7 }); R.y.v -= 120; yield .8; away(R); B.nod.to = 0; see(YOU); face({ mc: 1, mw: 1, lidR: 1 }); yield .45; face({ lidR: 0 }); yield .6; calm(); },
    *music() { see(() => [0, eyeY() + 90]); face({ mc: .9, mw: .8, bl: .15, br: .15 }); to(R, cup(1.55), -.12, 0); yield .4; beat = 1; yield 3.4; face({ lid: 1, lidR: 1, mw: 1 }); yield 1.6; beat = 0; B.lean.to = 0; B.nod.to = 0; away(R); face({ lid: 0, lidR: 0 }); see(YOU); yield .5; calm(); },
    *yawn() { face({ mw: .5, bl: -.1, br: -.1 }); see(() => [0, 150]); yield .7; B.nod.to = -10; face({ lid: 1, lidR: 1, mw: .55, mo: .62, mc: 0, bl: .7, br: .7 }); yield .35; to(L, at(-.55, h().nose ? 2.35 : 2), -.75, .12); yield 1.35; B.nod.to = 0; face({ mo: 0, mw: .5, lid: 0, lidR: 0, bl: -.1, br: -.1 }); away(L); yield .8; face({ lid: 1, lidR: 1 }); B.nod.to = 12; B.lean.to = .1; yield 1.7; B.nod.to = 0; B.nod.v = -170; B.lean.to = 0; face({ lid: 0, lidR: 0, bl: .6, br: .6, pr: .38, mw: .3, mo: .1 }); see(YOU); yield .7; calm(); yield .4; },
    *angry() { see(() => [150, eyeY() + 10]); face({ bl: .3, br: -.1, mw: .5, mc: 0 }); yield .7; see(YOU); face(NEW.angry); B.nod.to = 5; B.nod.v += 90; yield 1.1; for (const v of [2.2, -2.2, 2.2, -2.2]) { B.lean.v += v; yield .13; } yield .8; face({ mo: .16, mw: .7 }); yield .35; face({ mo: 0, mw: .6 }); yield .8;
      see(() => [-170, eyeY() - 40]); face({ tilt: -.3, br: .4, mw: .45, mc: -.2 }); B.nod.to = 0; yield .8; see(YOU); face({ tilt: 0, bl: .3, br: .3, pr: S.face.pupil, mw: 1, mc: 1 }); yield 1.1; calm(); },
    *surprise() { see(() => [-200, eyeY() + 30]); yield .7; see(YOU); face(NEW.surprise); B.nod.v -= 330; if (hat.is === 'head') hat.v.y -= 520; const by = u => () => [u * (ears() ? 4.4 : 3.8) * B.e.x, Math.min(48, eyeY() + 1.5 * B.e.x)]; to(R, by(1), .3, 0); to(L, by(-1), .3, 0); yield 1.7; face({ lid: 1, lidR: 1 }); yield .13; face({ lid: 0, lidR: 0 }); yield .7; away(R); away(L); face({ bl: .3, br: .3, tilt: 0, pr: S.face.pupil, mo: 0, mw: 1, mc: 1 }); B.nod.v += 60; yield 1.2; calm(); },
    *hatOff() { const H = R, s = 1; to(H, brim(s), -.12, .35); yield .55; H.curl.to = 1; yield .14; grab(H); see(() => [hat.x, hat.y]); to(H, at(s * 3.9, .2), .2, 1); yield .6; H.at = () => [s * 118, 300]; H.r.to = 0; yield .75; hat.is = 'gone'; hat.by = null; away(H); see(YOU); yield .3; calm(); },
    *rest() { see(null); calm(); yield rnd(2.2, 4); if (Math.random() < .5) { face({ mw: .35, mx: pick([-.3, .3]), mc: .2 }); yield 1.4; calm(); } yield rnd(.8, 1.8); }
  };
  const NEEDS = { lift: 'hat', toss: 'hat', hatOn: 'hat', tie: 'tie', music: 'ears', chat: 'mouth', angry: 'brow', surprise: 'brow' };
  function start(n) { now = n; bit = BITS[n](); wait = 0; }
  const FIRST = ['hello', 'chat', 'hatOn', 'lift', 'rest']; let first = 0, deck = [];
  function next() {
    if (queue) { const q = queue; queue = null; return start(q); }
    if (on('hat') && hat.is === 'gone' && first >= FIRST.length) return start('hatOn'); if (!on('hat') && hat.is === 'head') return start('hatOff');
    while (first < FIRST.length) { const n = FIRST[first++]; if (on('hat') || (n !== 'hatOn' && n !== 'lift')) return start(n); }
    if (now !== 'rest') return start('rest');   // a calm pause between any two
    if (!deck.length) { deck = ['hello', 'chat', 'sneeze', 'marble', 'yawn', 'chat', 'surprise', ...(on('brow') ? ['angry'] : []), ...(on('hat') ? ['lift', 'toss', 'lift'] : []), ...(on('tie') ? ['tie'] : []), ...(ears() ? ['music'] : [])]; for (let i = deck.length; i-- > 1;) { const j = Math.floor(Math.random() * (i + 1)); [deck[i], deck[j]] = [deck[j], deck[i]]; } }
    let n = deck.pop(); if (n === last && deck.length) { deck.unshift(n); n = deck.pop(); } last = n; if ((n === 'lift' || n === 'toss') && !on('hat') || n === 'tie' && !on('tie') || n === 'angry' && !on('brow') || n === 'music' && !ears()) return next(); start(n);
  }
  function drop() { bit = null; talk = beat = wave = 0; away(R); away(L); B.nod.to = B.lean.to = B.low.to = 0; B.oy.to = 0; ball = ball && ball.n ? ball : null; if (hat.is === 'hand') { if (on('hat')) wear(); else hat.is = 'gone'; hat.by = null; } calm(); }

  /* ---- one step of time ---- */
  function step(dt) {
    tm += dt; fit();
    if (held || tm - touched < 4) { if (!held && tm - touched >= 3.96) { touched = -99; see(null); calm(); } }
    else if (bit) { wait -= dt; let n = 0; while (wait <= 0 && n++ < 4) { const r = bit.next(); if (r.done) { bit = null; break; } wait += r.value; } }
    else next();
    if (look.free && !talk && now === 'rest' && tm > lipsAt) lips();
    if (look.free) { if (tm > wanderAt) { wander = [rnd(-.95, .95), rnd(-.75, .75)]; if (Math.random() < .25) wander = [0, .05]; wanderAt = tm + rnd(1, 2.8); } F.px.to = wander[0]; F.py.to = wander[1]; }
    else { const [x, y] = look.at(), dx = x, dy = y - eyeY(), d = Math.hypot(dx, dy), f = d < 1 ? 0 : Math.min(1, d / 95) / d; F.px.to = dx * f; F.py.to = dy * f; }
    if (talk) { if (tm > sylAt) { const gap = Math.random() < .16; F.mo.to = gap ? .02 : rnd(.14, .5) * talk; F.mw.to = gap ? .7 : rnd(.45, .95); F.mc.to = rnd(.1, .7); sylAt = tm + (gap ? rnd(.2, .34) : rnd(.09, .17)); if (Math.random() < .3) { F.bl.to = rnd(0, .4); F.br.to = rnd(0, .4); B.nod.v += rnd(20, 55); } } talking = true; }
    else if (talking) { talking = false; F.mo.to = 0; }
    if (beat) { const b = tm / .52; if (Math.floor(b) !== tap) { tap = Math.floor(b); B.nod.v += 95; B.lean.to = (tap % 2 ? 1 : -1) * .085; R.curl.to = tap % 2 ? .3 : 0; } }
    for (const H of [R, L]) { let [x, y] = H.at ? H.at() : [H.side * 112, 290]; const far = Math.hypot(x, y); if (y < 190 && far > 132) { x *= 132 / far; y *= 132 / far; } H.x.to = x; H.y.to = y;   // a hand stays whole inside the circle
      if (H === R && wave) H.r.to = .1 + .42 * Math.sin((tm - wave) * 12); }
    for (const s of all) go(s, dt);
    if (hat.is === 'hand') { const H = hat.by; hat.r = H.r.x + hat.off[2]; hat.x = H.x.x + hat.off[0] * Math.cos(H.r.x) - hat.off[1] * Math.sin(H.r.x); hat.y = H.y.x + hat.off[0] * Math.sin(H.r.x) + hat.off[1] * Math.cos(H.r.x); }
    else if (hat.is === 'head') { const q = seat(); for (const [k, i, w, z] of [['x', 0, 30, .7], ['y', 1, 30, .5], ['r', 2, 20, .45]]) { hat.v[k] += ((q[i] - hat[k]) * w * w - 2 * z * w * hat.v[k]) * dt; hat[k] += hat.v[k] * dt; } }
    else if (hat.is === 'air') { hat.v.y += PULL * dt; hat.x += hat.v.x * dt; hat.y += hat.v.y * dt; hat.r += hat.v.r * dt; const q = seat(); if (hat.v.y > 0 && hat.y >= q[1]) { hat.r = q[2] + (Math.abs(hat.v.r) < 1 ? .1 : 0); hat.x = q[0]; hat.is = 'head'; hat.v = { x: 0, y: 160, r: 0 }; B.nod.v += 190; } }
    if (ball) { const top = on('hat') && hat.is === 'head' ? hat.y - 1.95 * B.e.x : turn(0, eyeY() - (crown() - .1) * B.e.x)[1]; ball.vy += 760 * dt; ball.x += ball.vx * dt; ball.y += ball.vy * dt; if (ball.vy > 0 && ball.n < 3 && ball.y + ball.r > top) { ball.y = top - ball.r; ball.n++; ball.vy = -[330, 260, 210][ball.n - 1]; ball.vx = ball.n > 2 ? pick([-1, 1]) * 185 : rnd(-6, 6); B.nod.v += 130; if (hat.is === 'head') hat.v.y += 110; } if (ball.y > 230 || Math.abs(ball.x) > 230) ball = null; }
    if (tm > blinkAt + .22) blinkAt = tm + rnd(2, 5.5);
  }

  /* ---- drawing ---- */
  const LINE = .19;   // every line of him, in radii of an eye; his brows are a little thicker, as in the app
  function line(x, pts, w, c) { x.beginPath(); pts.forEach((p, i) => i ? x.lineTo(...p) : x.moveTo(...p)); x.lineWidth = w; x.strokeStyle = c; x.stroke(); }
  function drawHat(x) {
    const e = B.e.x; x.save(); x.translate(hat.x, hat.y); x.rotate(hat.r); x.scale(e, e); x.lineJoin = x.lineCap = 'round';
    const dome = () => { x.beginPath(); x.moveTo(-1.72, -.06); x.bezierCurveTo(-1.62, -.7, -1.7, -1.85, 0, -1.85); x.bezierCurveTo(1.7, -1.85, 1.62, -.7, 1.72, -.06); }, rim = () => { x.beginPath(); x.moveTo(-2.52, -.2); x.quadraticCurveTo(0, .32, 2.52, -.2); };
    // the page's colour first, all of it, so that nothing shows through; then the lines
    x.strokeStyle = x.fillStyle = DARK; x.lineWidth = .36; dome(); x.fill(); x.stroke(); rim(); x.lineWidth = .4; x.stroke();
    x.strokeStyle = INK; x.lineWidth = LINE; dome(); x.stroke(); rim(); x.stroke(); x.restore();
  }
  // a hand is one pencil line traced round it on paper (Ofir 06:12: "one stroke all the way around until my thumb"), open at the wrist: up the thumb's side,
  // round the thumb and three fingers and down again. What is inside it hides what is behind. In HAND.k radii of an eye from its middle, his own side
  // being less; a finger is where it starts, its angle and its length, open and then folded
  const HAND = { k: 1.12, w: .17, wrist: [[-.3, 1.1], [.36, 1.1]], thumb: [[-.4, .5, -52, .62, .165], [-.42, .42, -30, .34, .165]],
    fingers: [[[-.4, -.1, -13, .8, .165], [-.32, -.02, -5, .12, .2]], [[.08, -.17, 2, .92, .165], [.08, -.06, 1, .12, .2]], [[.54, -.03, 17, .7, .165], [.46, .04, 7, .12, .2]]] };
  function trace(c, P) {   // c: how far the hand is shut; P: how far the first finger points all the same
    const mix = (a, b, q) => a + (b - a) * q, D = Math.PI / 180, out = [HAND.wrist[0]], bend = (a, p, q, b) => { for (let i = 1; i < 9; i++) { const t = i / 9, u = 1 - t; out.push([0, 1].map(m => u * u * u * a[m] + 3 * u * u * t * p[m] + 3 * u * t * t * q[m] + t * t * t * b[m])); } out.push(b); };
    const parts = [HAND.thumb, ...HAND.fingers].map(([o, f], i) => { const q = i === 1 ? c * (1 - P) : c, [u, v, a, l, r] = o.map((n, m) => mix(n, f[m], q)); return { u, v, l, r, x: Math.sin(a * D), y: -Math.cos(a * D) }; });
    const at = (p, s, t) => [p.u + p.x * t - s * p.r * p.y, p.v + p.y * t + s * p.r * p.x], back = (b, p, g) => [b[0] - p.x * g, b[1] - p.y * g];
    parts.forEach((p, i) => { const A = out[out.length - 1], B = at(p, -1, i === 1 ? .12 : .1), g = i === 1 ? .2 : .13;
      bend(A, i ? back(A, parts[i - 1], g) : [A[0] + .02, A[1] - .3], back(B, p, i ? g : .25), B);
      const t = at(p, 0, p.l); for (let k = 0; k <= 10; k++) { const n = (180 - k * 18) * D; out.push([t[0] + p.r * (Math.sin(n) * p.x - Math.cos(n) * p.y), t[1] + p.r * (Math.cos(n) * p.x + Math.sin(n) * p.y)]); }
      out.push(at(p, 1, i === 3 ? .05 : i ? .1 : mix(.3, .24, c))); });
    const E = out[out.length - 1], W = HAND.wrist[1]; bend(E, back(E, parts[3], .35), [W[0] + .02, W[1] - .35], W); return out;
  }
  function drawHand(x, H) {
    if (H.y.x > 262) return; const e = B.e.x, s = H.side, k = HAND.k * e, r = H.r.x, c0 = cl((cl(H.curl.x) - .25) / .4), c = c0 * c0 * (3 - 2 * c0);
    const p = trace(c, cl(H.point.x)).map(([u, v]) => [H.x.x + (u * s * Math.cos(r) - v * Math.sin(r)) * k, H.y.x + (u * s * Math.sin(r) + v * Math.cos(r)) * k]);
    x.save(); x.lineCap = x.lineJoin = 'round'; x.beginPath(); p.forEach((q, i) => x[i ? 'lineTo' : 'moveTo'](...q)); x.strokeStyle = x.fillStyle = DARK; x.lineWidth = (HAND.w + .3) * e; x.stroke(); x.fill(); x.strokeStyle = INK; x.lineWidth = HAND.w * e; x.stroke(); x.restore();
  }
  function draw(x, W) {
    const k = W / 360; x.setTransform(k, 0, 0, k, W / 2, W / 2); x.globalAlpha = 1; x.clearRect(-180, -180, 360, 360); x.save(); x.beginPath(); x.arc(0, 0, 180, 0, TAU); x.clip(); x.fillStyle = DARK; x.fillRect(-180, -180, 360, 360);
    const e = B.e.x, c = CL.px * e / 15, q = {}; for (const n in F) q[n] = F[n].x; q.tm = tm; q.mo = Math.max(0, q.mo); q.pr = Math.max(.2, q.pr); { const m = Math.hypot(q.px, q.py) * LOOK, room = .88 - q.pr; if (m > room) { q.px *= room / m; q.py *= room / m; } }   // his pupils stay inside, so the disc round them is never broken
    const b = tm > blinkAt ? Math.sin(cl((tm - blinkAt) / .22) * Math.PI) : 0; q.lid = cl(Math.max(q.lid, b)); q.lidR = cl(Math.max(q.lidR, b));
    const n = neckY(), y = eyeY(), wear = FACE.wears(), body = wear.filter(p => p === 'tie'), head = wear.filter(p => !body.includes(p)); if (body.length) FACE.dress(x, 0, tieY(), CL.px * TIE.e / 15, body, INK, DARK, DARK, y, TIE.e, h());
    x.save(); x.translate(0, n); x.rotate(B.lean.x); x.translate(0, -n); if (head.length) FACE.dress(x, 0, n, c, head, INK, DARK, DARK, y, e, h()); FACE.draw(x, 0, y, e, q, h(), INK, DARK, DARK); x.restore();
    if (hat.is !== 'gone') drawHat(x); if (ball) { x.fillStyle = DARK; x.beginPath(); x.arc(ball.x, ball.y, ball.r + 2, 0, TAU); x.fill(); x.fillStyle = ball.c; x.beginPath(); x.arc(ball.x, ball.y, ball.r, 0, TAU); x.fill(); }
    drawHand(x, L); drawHand(x, R); x.restore();
  }
  return {
    step(dt) { if (!paused) for (let n = Math.max(1, Math.ceil(dt * 120)), i = 0; i < n; i++) step(dt / n); }, draw, start: () => start('rise'),
    touch(x, y) { if (!held) { held = true; drop(); F.bl.to = F.br.to = .35; F.pr.to = .5; B.nod.v -= 50; } touched = tm; see(() => [x, y]); }, release() { held = false; touched = tm; },
    play(n) { const need = NEEDS[n]; if (need === 'ears') { if (!ears()) setOn('headphones'); } else if (need && !on(need)) setOn(need); touched = -99; held = false; first = 99; if (hat.is === 'air') hat.is = 'head'; drop(); if ((n === 'lift' || n === 'toss') && hat.is !== 'head') { queue = n; start('hatOn'); } else if (n === 'hatOn' && hat.is === 'head') { queue = n; start('hatOff'); } else start(n); },
    changed(k) { if (k === 'hat') { if (on('hat') && hat.is === 'gone') { drop(); start('hatOn'); } else if (!on('hat') && hat.is !== 'gone') { drop(); hat.is = 'head'; start('hatOff'); } } else if (!bit || now === 'rest') { const down = k === 'tie'; start('rest'); see(down ? chest(0, 2) : YOU); wait = 1; } },
    settle() { B.oy.x = B.oy.to = 0; fit(); for (const s of [B.e, B.eye, B.neck]) s.x = s.to; if (on('hat')) { hat.is = 'head'; const q = seat(); [hat.x, hat.y, hat.r] = q; } calm(); see(YOU); }, pause(p) { paused = p; }, get now() { return now; }, get hat() { return hat.is; }, get done() { return !bit; }
  };
};
