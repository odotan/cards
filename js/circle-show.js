/* circle-show.js - his screensaver show (Ofir 2026-12-26 07:11: "crazier and crazier"; 07:46: "the screensaver looks right now"). It is changed
   here, and its acts are the same as in the puck's main/show.c. CIRCLE_SHOW(o): o.pair the screen's two colors, dark first, o.fall_s the seconds a
   circle takes to fall, o.times when it starts, dims and goes off. It gives { show, light, lamp }: he, the rules of the light, and the switch that keeps it on. */
let outfit = -1;   // which of his looks this show has: it goes on from one show to the next
window.HIS_HAND = (() => {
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
  // the guide's hand (js/circle-guide.js hand()), pointing: x, y its middle, r its turn, U px to a unit
  const PT = window.SHARED_STYLES.hand;
  function pointing(x, H, ink, back) {   // a few freehand lines (shared/styles.js hand), smooth from point to point; the first is the hand itself, filled with the page's color
    const co = Math.cos(H.r), si = Math.sin(H.r); x.save(); x.lineCap = x.lineJoin = 'round'; x.strokeStyle = ink; x.fillStyle = back; x.lineWidth = PT.line * H.U;
    PT.point.forEach((line, n) => {
      const P = line.map(([u, v]) => [H.x + (u * H.side * co - v * si) * H.U, H.y + (u * H.side * si + v * co) * H.U]), p = i => P[Math.max(0, Math.min(P.length - 1, i))]; x.beginPath(); x.moveTo(...P[0]);
      for (let i = 0; i + 1 < P.length; i++) { const [a, b, c, d] = [p(i - 1), p(i), p(i + 1), p(i + 2)]; x.bezierCurveTo(b[0] + (c[0] - a[0]) / 6, b[1] + (c[1] - a[1]) / 6, c[0] - (d[0] - b[0]) / 6, c[1] - (d[1] - b[1]) / 6, ...c); }
      if (!n) x.fill(); x.stroke();
    }); x.restore();
  }
  return { HAND, trace, pointing };
})();
window.CIRCLE_SHOW = o => {
  const app = globalThis.window, s = app.SHARED_STYLES, pairs = app.SHARED_MENU.palette.pairs, names = ['Glacier', 'Burgundy', 'Lavender', 'Sage', 'Citrus'];
  const window = { BULB: app.BULB, SHARED_STYLES: { ...s, clothes: { ...s.clothes, px: 17.5, gap: 3 }, pair: o.pair, fall_s: o.fall_s, times: o.times, pairs, marbles: names.map(n => pairs[n][0]), deep: names.map(n => pairs[n][1]) } };
/* ---- the show ---- */
/* His screensaver show (Ofir 2026-12-26 07:11: "the eyes start up, but in the screensaver, things slowly get added... crazier and crazier"): he comes up as only
   his eyes, one part after another joins him, each with its own entrance, and between them he plays short bits with all he has by then, a little faster every
   time. When he has it all he dances until he bursts into marbles; they bounce, fall out, and only his eyes are left: from the start.
   Lengths are pixels of the 360 circle from its middle, down being more; u and v are in radii of his eye. Times are seconds.
   Every moving number is a spring that is told where to go, so a bit is only a list of "go there, wait": a table on the puck. */
// may(k): may this part come into the show; got: what he has on now, which FACE draws from too
window.SHOW = (FACE, may, got) => {
  const on = k => !!got[k], STAGES = [['eyes', 'rise', 2], ['brow', 'browsIn', 2], ['mouth', 'mouthIn', 2], ['lash', 'lashIn', 1], ['nose', 'noseIn', 2], ['hair', 'hairIn', 2], ['hand', 'handsIn', 3], ['tie', 'tieIn', 3], ['buds', 'budsIn', 2], ['hat', 'hatOn', 3], ['headphones', 'phonesOn', 4], ['end', 'finish', 0]], LAST = STAGES.length - 1;   // the part, its entrance, how many bits he then plays
  const PACE = .035;   // so much faster with every part
  const S = window.SHARED_STYLES, CL = S.clothes, LOOK = S.face.look, TAU = Math.PI * 2, MARBLES = S.marbles;
  let DARK = S.pair[0], INK = S.pair[1], day = 0, dayTo = 0, home = false, asleep = false, rounds = 0;   // day: 1 when his two colours are turned round (light mode); home: he is not in the show, only his eyes; rounds: shows played to the end
  const rgb = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), blend = (a, b, k) => { const p = rgb(a), q = rgb(b); return '#' + p.map((v, i) => Math.round(v + (q[i] - v) * k).toString(16).padStart(2, '0')).join(''); };
  const tone = c => day ? blend(c, S.deep[MARBLES.indexOf(c)] || c, day) : c;   // a marble's own dark colour on the light page, or it would hardly show
  const PULL = 1010, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), rnd = (a, b) => a + Math.random() * (b - a), pick = a => a[Math.floor(Math.random() * a.length)];
  /* ---- springs: w how quick, z how much it swings past (1 is not at all) ---- */
  const all = [], spring = (x, w, z) => { const s = { x, v: 0, to: x, w, z }; all.push(s); return s; };
  const go = (s, dt) => { s.v += ((s.to - s.x) * s.w * s.w - 2 * s.z * s.w * s.v) * dt; s.x += s.v * dt; if (Math.abs(s.v) < .004 && Math.abs(s.to - s.x) < .0004) { s.x = s.to; s.v = 0; } };
  const F = {}; for (const [k, v] of Object.entries(FACE.REST)) if (k !== 'tm') F[k] = spring(v, k === 'px' || k === 'py' ? 17 : k.startsWith('lid') ? 26 : 15, k.startsWith('b') ? .55 : k.startsWith('lid') ? 1 : .72);
  const B = { e: spring(30, 9, .8), eye: spring(-8, 9, .8), neck: spring(70, 9, .8), tie: spring(90, 9, .8), oy: spring(330, 8, .62), nod: spring(0, 15, .42), lean: spring(0, 9, .5), low: spring(0, 14, .6),
    ox: spring(0, 7, .8), shake: spring(0, 42, .16), tx: spring(0, 4.6, .8), ty: spring(0, 4.6, .8), flap: spring(0, 9, 1), turn: spring(0, 9, .4), hair: spring(1, 13, .3) };   // ox: aside; tx, ty, flap, turn: his bow tie away from its place, flying, and round; hair: how much of it is there
  F.lk = spring(1, 16, .45); F.nk = spring(1, 18, .32);   // how much of his lashes and his nose is there
  const hand = side => ({ side, x: spring(side * 110, 10.5, .74), y: spring(290, 10.5, .74), r: spring(0, 12, .6), curl: spring(.2, 18, .9), point: spring(0, 18, .9), k: spring(1, 15, .55), at: null, rot: 0, sx: 0, sy: 0 });
  const R = hand(1), L = hand(-1), hat = { is: 'gone', x: 0, y: 0, r: 0, v: { x: 0, y: 0, r: 0 }, by: null, off: null };
  // phones: 'gone' until he puts them on, 'hand' while he does.
  let phones = 'gone', stage = 0, beats = 0, zoom = 1, spin = 0, twirl = 0, loose = false, beatLen = .52, balls = [], bubble = null, juggle = null, arms = null, recent = [], pulse = [-9, -9], lipsAt = 0, lipsNow = null, tm = 0, bit = null, wait = 0, now = 'idle', last = '', look = { free: true, at: null }, wander = [0, 0], wanderAt = 0, blinkAt = 2, talk = 0, sylAt = 0, beat = 0, wave = 0, tap = 0, ball = null, touched = -99, held = false, talking = false, queue = null, paused = false;

  /* ---- where things are ---- */
  const h = () => FACE.has(), worn = () => on('tie'), ears = () => on('headphones') && phones !== 'gone';
  const crown = () => FACE.seat(h(), on('hair') ? ['hair'] : []), neckY = () => B.neck.x + B.oy.x * 1, eyeY = () => B.eye.x + B.oy.x + B.nod.x;
  const pivot = () => eyeY() + .25 * (neckY() - eyeY());   // his head leans round a point just under his eyes, so that they stay in the middle
  const turn = (x, y) => { const c = Math.cos(B.lean.x), s = Math.sin(B.lean.x), n = pivot(); return [B.ox.x + x * c - (y - n) * s, n + x * s + (y - n) * c]; };   
  const at = (u, v) => () => turn(u * B.e.x, eyeY() + v * B.e.x), chest = (u, v) => () => [B.ox.x + u * B.e.x, neckY() + v * B.e.x];
  const cup = v => () => [B.ox.x + 4.3 * B.e.x, Math.min(50, eyeY() + v * B.e.x)];   // by the foot of the right cup, clear of his eye
  const HOLD = .35, phonesAt = () => ((R.y.x + L.y.x) / 2 - eyeY()) / B.e.x - HOLD;   // how far under his ears he holds the headphones
  const lift = () => (F.bl.x + F.br.x) / 2 * S.face.brow.lift * (on('brow') ? 1 : 0);   // his brows push his hat and his hair up
  const seat = () => { const [x, y] = turn(0, eyeY() - (crown() + lift() - B.low.x * (crown() + .1)) * B.e.x); return [x, y, B.lean.x + (hat.tilt || 0)]; };
  /* Where a marble of radius r whose middle is at x comes to touch him: the height of its middle then. On his eyes that is their own edge; on what he wears, the top of it as it is drawn (shared/styles.js
     clothes.contact, made by phrase-to-seed-tools/puck12/contact-tops.mjs), leaning with his head (Ofir 2026-12-26 18:49: "it didn't actually hit his eyes, as if it bounced off something higher") */
  function touch(x, r) {
    const e = B.e.x, T = CL.contact; let y = 999; const near = (X, Y, q) => { const d = Math.abs(x - X); if (d < q) y = Math.min(y, Y - Math.sqrt(q * q - d * d)); }, over = (list, at) => list.forEach((v, i) => { if (v !== null) near(...at(T.from + i * T.step, v), r); });
    for (const u of [-1, 1]) near(...turn(u * S.face.apart * e, eyeY()), e + r);
    if (on('hat') && hat.is === 'head') { const c = Math.cos(hat.r), s = Math.sin(hat.r); over(T.hat, (u, v) => [hat.x + (u * c + v * s) * e, hat.y + (u * s - v * c) * e]); return y; }   // under his cap neither his hair nor the headphones' band show
    const up = lift(), head = more => (u, v) => turn(u * e, eyeY() - (v + more) * e); if (on('lash')) over(T.lash, head(0)); if (on('brow')) over(T.brow, head(up)); if (on('hair')) over(T.hair, head(up)); if (ears()) over(T.headphones, head(0)); return y;
  }
  const RIM = CL.hat.grip, brim = side => () => { const e = B.e.x, c = Math.cos(hat.r), s = Math.sin(hat.r); return [hat.x + side * RIM * e * c + .1 * e * s, hat.y + side * RIM * e * s - .02 * e]; };
  // the bow tie keeps one size, 20% more than at first, and hangs close under the lowest thing on his face (Ofir 06:39), with a little more air when that is
  // Closer still since 07:40 (a bit over half the gap there was): near; and his chin pushes it down, so that his mouth never comes nearer than free.
  // only his eyes or his nose (06:14: "too close to the eyes"). chin: where his face ends for it, in radii of an eye; unit: px; h: its height in units
  const TIE = { unit: 42, h: .95, line_e: 30, gap: .3, near: .1, free: .24, chin: { mouth: 3, nose: 2.25, eye: 2.1 } }, tieHome = () => B.tie.x + B.oy.x, tieY = () => on('mouth') ? Math.max(tieHome(), mouthLow() + TIE.free * B.e.x) : tieHome(), noseAt = () => turn(0, eyeY() + 1.06 * B.e.x), mouthY = () => eyeY() + (on('nose') ? S.face.mouth.y_nose : S.face.mouth.y) * B.e.x;
  // the lowest his mouth reaches now, its line included: open, smiling, nodding or aslant
  const mouthLow = () => { const M = S.face.mouth; return mouthY() + (Math.abs(F.mc.x) * M.bend / 2 + Math.max(0, F.mo.x) + M.w / 2 + Math.abs(Math.sin(B.lean.x)) * F.mw.x) * B.e.x; };
  function fit() {   // his eyes are in the exact middle all through the show (Ofir 07:41), so he is as large as leaves room over them for all he has on and for lifting his hat, and under them for the rest
    const f = h(), hatted = on('hat'), top = hatted ? crown() + CL.hat.high + CL.hat.lift : Math.max(FACE.top(f), ears() ? CL.band : 0, on('hair') ? CL.hair : 0);
    const chin = (f.mouth ? TIE.chin.mouth + (f.nose ? .22 : 0) : f.nose ? TIE.chin.nose : TIE.chin.eye) + (f.mouth ? TIE.near : TIE.gap);
    const e = Math.min(33, (ears() ? 173 : 167) / top, worn() ? (160 - TIE.h * TIE.unit) / chin : 166 / FACE.bottom(f)); B.e.to = e * zoom; B.eye.to = 0; B.neck.to = FACE.bottom(f) * e + CL.gap * e / 15; B.tie.to = chin * e;
  }

  /* ---- juggling: the marbles fall as in the rest of the app (Interaction > Fall time: from the top of the circle to its bottom), and the height of a throw then
     says how long it flies and how fast his hands go. Three go from hand to hand over his head; with his hat on there is no room for that, so he keeps two
     going on either side. throwX, catchX: how far out a hand lets go and catches; y: how low; high: px a throw rises; hold: the share of the time a hand is full */
  const FALL = 720 / S.fall_s ** 2;   // px a second squared
  const JUG = [{ n: 3, throwX: 119, catchX: 137, y: 92, high: 246, hold: .64 }, { n: 4, throwX: 104, catchX: 134, y: 96, high: 196, hold: .62 }].map(j => { const fly = 2 * Math.sqrt(2 * j.high / FALL), full = fly * j.hold * 2 / (j.n - 2 * j.hold); return { ...j, fly, full, beat: full / j.hold }; });
  // where hand H is now, and how it carries: from the catch it sinks, swings in and lifts to the throw; empty, it goes back out
  const swing = (J, side, q) => { const k = q * q * (3 - 2 * q); return [side * (J.catchX + (J.throwX - J.catchX) * k), J.y + 24 * Math.sin(Math.PI * Math.min(1, q * 1.02)) * (1 - .25 * q)]; };
  function jug(H) {
    const { J, t, end } = juggle, h = H.side > 0 ? 0 : 1, half = J.beat / 2, to = end < 1e9 ? end - 1 + Math.ceil(J.fly / half) : 1e9, k = Math.min(Math.floor((t / half - h) / 2) * 2 + h, to - ((to - h) % 2 + 2) % 2), s = t - k * half, empty = J.beat - J.full;
    if (k < 0) return [...swing(J, H.side, 1), 1]; if (s >= empty) return [...swing(J, H.side, cl((s - empty) / J.full)), 1]; const q = s / empty, e = q * q * (3 - 2 * q); return [H.side * (J.throwX + (J.catchX - J.throwX) * e), J.y - 7 * Math.sin(Math.PI * q), 0];
  }
  function jugBalls() {
    const { J, t, end } = juggle, half = J.beat / 2, held = { 1: 0, '-1': 0 };
    for (const b of juggle.balls) {
      let k = Math.floor((Math.min(t / half, end - 1e-6) - b.i) / J.n) * J.n + b.i; const s = t - k * half, from = k % 2 ? -1 : 1, to = J.n % 2 ? -from : from;
      if (k >= 0 && s < J.fly) { const u = s / J.fly; b.x = from * J.throwX + (to * J.catchX - from * J.throwX) * u; b.y = J.y - PALM - 4 * J.high * u * (1 - u); continue; }
      const side = k < 0 ? (b.i % 2 ? -1 : 1) : to, H = side > 0 ? R : L, n = held[side]++; b.x = H.x.x - side * (n ? 12 : 0) ; b.y = H.y.x - PALM - (n ? 9 : 0);   // in his hand
    }
  }
  const PALM = 9;   // the marble lies this much over the middle of his hand

  /* ---- the little language the bits are written in ---- */
  const face = o => { for (const k in o) F[k].to = o[k]; }, calm = () => { face({ pr: S.face.pupil, tilt: 0, mx: 0, lid: 0, lidR: 0, ...S.face.rest }); lips(); talk = 0; };
  // between his acts the mouth is now plain, now a smile and now and then a frown (Ofir 05:15: "the mouth sometimes smiles, obviously. And sometimes frowns"),
  // but never until he has everything on: the show must not start with a frown (Ofir 2026-12-27 01:57: "We can't start the animation with a frown"); nor does he look angry before he has his hat
  const [SMILE, FROWN] = S.face.self.faces.map(f => f[1]), LIPS = [{}, SMILE, SMILE, FROWN], lips = () => { let n; do n = pick(LIPS); while (n.mc < 0 && (n === lipsNow || stage < LAST)); lipsNow = n; face({ mw: S.face.rest.mw, mc: S.face.rest.mc, ...n }); lipsAt = tm + (n.mc < 0 ? rnd(1.6, 2.4) : rnd(2.4, 4.5)); };
  const hush = () => { talk = 0; talking = false; face({ mo: 0, mw: .85, mc: .6 }); };
  const see = p => { look = p ? { at: p } : { free: true }; }, YOU = () => [B.ox.x, eyeY() + 2];
  const to = (H, p, rot = 0, curl = .1, point = 0) => { H.at = p; H.r.to = rot * H.side; H.curl.to = curl; H.point.to = point; };
  const away = H => { H.at = null; H.curl.to = .2; H.point.to = 0; H.r.to = 0; }, grab = H => { const [hx, hy] = [H.x.x, H.y.x]; hat.off = [hat.x - hx, hat.y - hy, hat.r - H.r.x]; hat.by = H; hat.is = 'hand'; hat.over = false; };
  const wear = () => { hat.is = 'head'; hat.by = null; hat.v = { x: 0, y: 40, r: 0 }; };

  const blink = function* (n = 1, t = .11) { for (let i = 0; i < n; i++) { face({ lid: 1, lidR: 1 }); yield t; face({ lid: 0, lidR: 0 }); yield t; } };
  const lids = function* (a, b, t, only) { for (let i = 1; i <= 8; i++) { const v = a + (b - a) * i / 8; face(only ? { [only]: v } : { lid: v, lidR: v }); yield t / 8; } };   // slowly
  let waking = false, lent = {}; const armsAway = () => { if (!arms) return; arms = null; got.hand = lent.hand; for (const H of [R, L]) { away(H); H.y.x = H.y.to = 290; H.y.v = 0; } };
  const awake = () => { if (!waking) return; waking = false; armsAway(); got.mouth = lent.mouth; got.hand = lent.hand; for (const H of [R, L]) { away(H); if (!got.hand) { H.y.x = H.y.to = 290; H.y.v = 0; } } B.nod.to = 0; };
  const roll = (n = 1, r = 200) => { const t0 = tm; see(() => { const a = -Math.PI / 2 + (tm - t0) * 7.5 * n; return [B.ox.x + r * Math.cos(a), eyeY() + r * Math.sin(a)]; }); };
  const jump = (k, v) => { const d = v - B[k].x; B[k].x = v; if (hat.is === 'head') hat[k === 'ox' ? 'x' : 'y'] += d; };   // to another edge while he is out of sight
  const drop1 = (x, y, vx, vy, r, c, is = 'out') => { const b = { x, y, vx, vy, r, c, is }; balls.push(b); return b; }, spray = (x, y, n, c) => { for (let i = 0; i < n; i++) { const a = -Math.PI * (i + .5) / n; drop1(x, y, Math.cos(a) * rnd(120, 230), Math.sin(a) * rnd(180, 330), rnd(4, 8), c); } };
  const homing = (b, p, then) => { b.is = 'home'; b.p = p; b.then = then; b.t = 0; b.from = [b.x, b.y]; }, noseBack = () => { if (!may('nose')) return; got.nose = 1; F.nk.x = 2.3; F.nk.v = 0; F.nk.to = 1; B.nod.v += 120; };

  // two new faces (Ofir 04:51), to go beside shared/styles.js face.moods. tilt under 0 brings the inner ends of the brows down
  const NEW = { angry: { bl: .22, br: .22, tilt: -.95, pr: .36, mw: .6, mc: -.75, mo: 0 }, surprise: { bl: .95, br: .95, tilt: .1, pr: .32, mw: .34, mc: 0, mo: .46 } };

  /* ---- the bits ---- */
  const lifting = function* (trick) {   // he lifts his hat; as a trick, marbles jump out from under it
      const H = pick([R, L]), s = H.side; see(YOU); face({ bl: .3, br: .3 }); to(H, brim(s), -.12, .35); yield .62; H.curl.to = 1; yield .16; grab(H); hat.over = true; face({ mc: 1, mw: 1.05 });
      to(H, () => { const [x, y] = turn(0, eyeY() - B.nod.x - crown() * B.e.x); return [x + s * (RIM + .5) * B.e.x, y - .42 * B.e.x]; }, .24, 1); yield .42; B.lean.to = -.13 * s; B.nod.to = 11; face({ [s > 0 ? 'lid' : 'lidR']: 1 }); if (trick) { face({ lid: 0, lidR: 0, bl: .8, br: .8, mw: .5, mo: .3 }); let b; see(() => b ? [b.x, b.y] : YOU()); for (let i = 0; i < 6; i++) { const [x, y] = turn(0, eyeY() - crown() * .9 * B.e.x); b = drop1(x, y, (i % 2 ? 1 : -1) * rnd(50, 150), -rnd(300, 400), 12, MARBLES[i % MARBLES.length]); B.nod.v += 50; yield .2; } yield .5; see(YOU); } else yield .95; B.nod.to = 0; B.lean.to = 0; face({ lid: 0, lidR: 0 }); talk = .8; yield .55; hush();
      to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y - .02 * B.e.x]; }, 0, 1); yield .5; wear(); B.nod.v += 90; H.curl.to = .2; yield .22; away(H); yield .7; calm();
  };
  const BITS = {
    /* he wakes up (Ofir 08:32: "he kind of like looks tired and maybe kind of like does tired gestures and maybe stretches or yawns"). His mouth and hands are only
       lent to him for it: he starts and ends as only his eyes. A touch ends it at once (awake) */
    *wakeShort() { yield* lids(1, .5, .3); yield* lids(.5, 1, .22); yield .1; yield* lids(1, 0, .2); },
    *wakeLong() {
      B.nod.to = 9; see(() => [70, eyeY() + 40]); yield .06; yield* lids(1, .35, .28, 'lidR'); yield .16; see(() => [-90, eyeY() + 10]); yield .2; yield* lids(.35, .8, .14, 'lidR');   // one eye first, for a look round
      if (may('mouth')) got.mouth = 1; if (may('hand')) got.hand = 1; F.mw.x = F.mw.to = .12; F.mo.x = F.mo.to = 0; F.mc.x = F.mc.to = 0; face({ lid: 1, lidR: 1, mw: .36, mo: .4, mc: 0 }); B.nod.to = -11; if (got.hand) arms = { t: tm, up: true };
      yield .3; face({ mw: .72, mo: 1.02 }); yield .78; face({ mo: 0, mw: .16 }); if (arms) arms = { t: tm, up: false }; B.nod.to = 0; B.nod.v += 210; yield .4; got.mouth = lent.mouth; armsAway();
      face({ lid: .55, lidR: .55 }); for (const v of [3.1, -3.4, 3.2, -2.6]) { B.lean.v += v; yield .085; } face({ lid: 0, lidR: 0, pr: .34 }); see(YOU); yield .22; yield* blink(1, .07); face({ pr: S.face.pupil }); yield .12;   // he shakes it off
    },
    /* how each part comes in */
    *browsIn() {   // they fall from the sky, one after the other, and he tries them out
      for (const k of ['bl', 'br']) { F[k].x = F[k].to = 7; F[k].v = 0; } see(() => [-60, -330]); yield .7; got.brow = 1; for (const [k, l, i] of [['bl', 'lid', 0], ['br', 'lidR', 1]]) { F[k].to = .1; yield .24; pulse[i] = tm; B.nod.v += 130; yield .3; if (!i) { see(() => [60, -330]); yield .35; } }
      see(() => [-40, -300]); face({ bl: 1.1, br: 0 }); yield .4; see(() => [40, -300]); face({ bl: 0, br: 1.1 }); yield .4; for (let i = 0; i < 3; i++) { face({ bl: i % 2 ? 0 : .9, br: i % 2 ? .9 : 0 }); yield .2; } see(YOU); face({ bl: .8, br: .8, pr: .54 }); B.nod.v -= 150; yield .9; calm(); },
    *mouthIn() {   // a line draws itself from left to right, his eyes on its tip, and curls up into his first smile
      F.mc.x = F.mc.to = 0; F.mo.x = F.mo.to = 0; F.mw.x = F.mw.to = 0; F.mx.x = F.mx.to = -.95; got.mouth = 1; see(() => [(F.mx.x + F.mw.x) * 3.4 * B.e.x, mouthY() + 40]); face({ bl: .35, br: .35 }); yield .35;
      for (let i = 1; i <= 36; i++) { const k = i / 36; F.mw.x = F.mw.to = .95 * k; F.mx.x = F.mx.to = -.95 + .95 * k; yield .03; } yield .25; face({ mc: 1.05, mw: 1.05 }); B.nod.v -= 90; yield .5; see(YOU); face({ mo: .35 }); yield .6; talk = 1; yield 1.1; hush(); yield .5; calm(); },
    /* they flutter out, a little longer with every blink; he bats them and winks with them to show them off, and with the last wink they shrink away and stay away
       until his next show (Ofir 2026-12-26 15:34: "I'm not crazy about the eyelashes. They're too much... After he does that a few times, maybe we can get rid of the eyelashes") */
    *lashIn() {
      const brows = d => { const q = d * (S.face.brow.y - S.face.brow.y_lash) / S.face.brow.lift; F.bl.x += q; F.br.x += q; };   // his brows sit a little higher over lashes: no jump
      F.lk.x = F.lk.to = 0; got.lash = 1; brows(-1); see(YOU); face({ bl: .2, br: .2 }); yield .3; for (const k of [.4, .8, 1.35]) { face({ lid: 1, lidR: 1 }); yield .13; F.lk.to = k; face({ lid: 0, lidR: 0 }); yield .3; } F.lk.to = 1; see(() => [-260, eyeY() + 60]); face({ mc: 1, mw: .7, mx: -.15 }); yield .7; yield* blink(4, .075); see(YOU); yield .2;
      for (const u of [1, -1, 1]) { B.lean.to = .07 * u; B.nod.v += 50; F.lk.to = 1.35; face({ [u > 0 ? 'lidR' : 'lid']: 1, mx: .14 * u, [u > 0 ? 'br' : 'bl']: -.2 }); yield .36; F.lk.to = 1; face({ lid: 0, lidR: 0, bl: .2, br: .2 }); yield .3; }
      B.lean.to = -.09; B.nod.v += 60; F.lk.to = 1.5; face({ lid: 1, mx: -.14, bl: -.2 }); yield .26; F.lk.to = 0; yield .42; brows(1); got.lash = 0; F.lk.x = F.lk.to = 1; F.lk.v = 0; B.lean.to = 0; face({ lid: 0, mx: 0, bl: .9, br: .9, mw: .4, mc: 0, mo: .12 }); yield .25; see(() => [-120, -320]); yield .5; see(() => [120, -320]); yield .5; see(YOU); face({ bl: .3, br: .3, mc: 1, mw: 1, mo: 0 }); yield .7; calm(); },
    *noseIn() {   // a little marble bounces round him, and lands in the middle of his face
      const b = drop1(rnd(-60, 60), -200, pick([-1, 1]) * 190, 60, .225 * B.e.x, INK, 'free'); see(() => [b.x, b.y]); face({ bl: .5, br: .5, mo: .15, mw: .4, mc: 0 }); yield 2.6; homing(b, noseAt, noseBack); while (balls.includes(b)) yield .03;
      see(() => [0, eyeY() + 60]); face({ lid: .1, lidR: .1, bl: -.1, br: -.1, mo: 0 }); yield .7; for (let i = 0; i < 3; i++) { F.nk.v += 9; B.nod.v -= 70; yield .2; } see(YOU); face({ lid: 0, lidR: 0, bl: .4, br: .4, mc: 1, mw: 1 }); yield .8; calm(); },
    *hairIn() {   // it shoots up in three goes, he looks up at it and shakes it into place (Ofir 2026-12-26 15:35: "definitely give him hair")
      B.hair.x = B.hair.to = 0; B.hair.v = 0; got.hair = 1; see(() => [0, -330]); face({ bl: .5, br: .5, mw: .5, mc: 0 }); yield .6; for (const k of [.3, .62, 1]) { B.hair.to = k; B.nod.v -= 70; B.shake.v += 150; yield .3; } face({ mo: .3, mw: .6 }); see(() => [-150, -330]); yield .5; see(() => [150, -330]); yield .5;
      face({ mo: 0, lid: 1, lidR: 1 }); for (const v of [2.4, -2.6, 2.6, -2.4]) { B.lean.v += v; B.hair.v += v; yield .14; } B.lean.to = 0; yield .2; see(YOU); face({ lid: 0, lidR: 0, mc: 1, mw: 1.1, bl: .4, br: .4 }); B.nod.v -= 90; yield .9; calm(); },
    *handsIn() {   // one looks in from below, he gets a fright, then there are two, and they clap
      for (const H of [R, L]) { H.at = null; H.x.x = H.side * 100; H.y.x = 290; H.x.v = H.y.v = 0; H.r.x = 0; } got.hand = 1; see(YOU); to(R, () => [92, 92], -.1, .9); yield .8; see(() => [R.x.x, R.y.x]); yield .35; B.ox.to = -14; face({ bl: .9, br: .9, pr: .34, mw: .35, mo: .35, mc: 0 }); yield .45;
      for (let i = 0; i < 2; i++) { R.curl.to = 0; yield .24; R.curl.to = .9; yield .24; } R.curl.to = 0; B.ox.to = 0; face({ bl: .2, br: .6, pr: .45, mo: 0, mw: .5, mc: .3 }); yield .5; to(L, () => [-92, 92], -.1, .9); yield .5; see(() => [L.x.x, L.y.x]); L.curl.to = 0; yield .5; see(() => [R.x.x, R.y.x]); yield .35;
      see(YOU); face({ mc: 1, mw: 1.1, mo: .4, bl: .5, br: .5 }); const hit = u => { for (const H of [R, L]) to(H, () => [B.ox.x + H.side * u * B.e.x, 116], -.18, .05); }; for (let i = 0; i < 4; i++) { hit(2.1); yield .16; hit(.95); yield .15; B.nod.v -= 90; } to(R, at(3.6, .3), .2, 0); to(L, at(-3.6, .3), .2, 0); yield 1; away(R); away(L); face({ mo: 0 }); yield .5; calm(); },
    *tieIn() {   // it flies in like a butterfly, round his head, and sits down under his chin
      B.tx.x = 230; B.ty.x = -120; B.tx.v = B.ty.v = 0; B.flap.x = B.flap.to = 1; got.tie = 1; const go = (x, y) => { B.tx.to = x; B.ty.to = y; }; go(110, -110); see(() => [B.tx.x, tieY() + B.ty.x + 20]); face({ bl: .5, br: .5, mw: .5, mo: .12, mc: .2 }); yield .7; go(96, -215); yield .55; go(-20, -262); yield .55; go(-118, -180); yield .6; go(-86, -66); yield .5; go(40, -30); yield .45; go(0, 0); yield .75;
      B.flap.to = 0; B.turn.v = 3.4; B.nod.v += 90; yield .5; see(() => [0, tieY()]); yield .4; see(YOU); B.nod.to = -8; face({ mc: 1, mw: 1, mo: 0, bl: .5, br: .2 }); yield .9; B.nod.to = 0; calm(); },
    /* with only his eyes */
    *roll() { see(YOU); yield .2; roll(1); yield 1.75; roll(-1); yield 1.75; see(YOU); yield* blink(2); face({ pr: .54 }); yield .6; calm(); },
    *peek() {   // out on one side, back in on the other, and he looks round the edge first
      const s = pick([-1, 1]); see(() => [s * 400, 0]); yield .5; B.ox.to = s * 330; yield 1.1; jump('ox', -s * 330); B.ox.v = 0; B.ox.to = -s * 172; see(YOU); yield 1; see(() => [s * 400, -30]); yield .45; see(YOU); yield .35; B.ox.to = -s * 330; yield .7; B.ox.to = 0; B.ox.v = s * 500; face({ pr: .54, bl: .6, br: .6, mc: 1, mw: 1.05, mo: .3 }); yield 1.4; calm(); },
    *close() { see(YOU); face({ pr: .4 }); zoom = 2.15; yield .9; see(() => [-300, 40]); yield .7; see(() => [300, -40]); yield .7; see(YOU); face({ pr: .56 }); yield .5; yield* blink(2, .14); zoom = 1; B.nod.v -= 100; yield .9; calm(); },   // right up to the glass, to look at you
    *drowse() { see(() => [0, 160]); for (const k of [.45, .3, .62, .5, 1]) { face({ lid: k, lidR: k }); B.nod.to = k * 14; yield .6; } yield 1.1; B.nod.to = 0; B.nod.v = -260; face({ lid: 0, lidR: 0, pr: .32, bl: .8, br: .8 }); see(YOU); yield .5; see(() => [-250, 0]); yield .3; see(() => [250, 0]); yield .3; see(YOU); yield .4; calm(); },
    /* with his brows, his mouth and his nose */
    *wiggle() { see(YOU); for (let i = 0; i < 10; i++) { face(i % 2 ? { bl: -.15, br: 1 } : { bl: 1, br: -.15 }); B.lean.to = i % 2 ? .06 : -.06; yield Math.max(.11, .34 - i * .03); } B.lean.to = 0; face({ bl: 1, br: 1, pr: .54 }); yield .7; calm(); },
    *gum() {   // a bubble out of his mouth, and it bursts
      see(() => [B.ox.x, mouthY() + 30]); face({ mw: .28, mc: 0, mo: .1 }); bubble = { r: 0, to: 0, v: 0, c: pick(MARBLES) }; for (const k of [16, 30, 46]) { B.nod.v -= 60; bubble.to = k; face({ bl: k / 60, br: k / 60, pr: .45 + k / 500 }); yield .55; } yield .35; bubble.to = 54; yield .22; const [x, y] = [B.ox.x, mouthY() + 28], c = bubble.c; bubble = null; spray(x, y, 7, c); B.shake.v += 260; B.nod.v -= 220; face({ lid: 1, lidR: 1, mo: 0 }); yield .3; face({ lid: 0, lidR: 0, pr: .33, bl: .9, br: .9, mw: .3, mo: .3 }); see(YOU); yield .8; face({ mc: 1, mw: 1.1, mo: 0, bl: .3, br: .3, pr: .45 }); yield .8; calm(); },
    /* with his hands */
    *peekaboo() {
      see(YOU); for (const H of [R, L]) to(H, at(H.side * 1.2, .35), .02, .05); yield .42; face({ lid: 1, lidR: 1, mw: .6, mc: .4 }); yield .8; R.at = at(2.9, .9); face({ lidR: 0, br: .5 }); see(() => [250, 0]); yield .5; see(YOU); yield .45; R.at = at(1.2, .35); yield .2; face({ lidR: 1 }); yield .7; to(R, at(3.7, .1), .25, 0); to(L, at(-3.7, .1), .25, 0); face({ lid: 0, lidR: 0, bl: .9, br: .9, pr: .55, mc: 1, mw: 1.15, mo: .5 }); B.nod.v -= 240; yield 1.3; away(R); away(L); face({ mo: 0 }); yield .5; calm(); },
    // real juggling (Ofir 2026-12-26 07:32: "outside", "slightly slower", "make it look and feel realistic"): see jug() for where everything is
    *juggle() {
      const four = on('hat'), J = JUG[four ? 1 : 0], cs = [...MARBLES].sort(() => Math.random() - .5); zoom = four ? .84 : .8; see(YOU); face({ bl: .3, br: .3, mc: .8, mw: .9 });
      juggle = { J, t: -1.25, end: Infinity, balls: Array.from({ length: J.n }, (_, i) => ({ x: 0, y: 400, r: 12, c: cs[i], is: 'juggle', i })) }; balls.push(...juggle.balls);
      for (const H of [R, L]) { H.at = () => jug(H).slice(0, 2); H.r.to = .16 * H.side; H.curl.to = .3; H.point.to = 0; H.tight = .01; } loose = true; yield 1.15;
      see(() => { const b = juggle.balls.reduce((a, q) => q.y < a.y ? q : a); return [b.x * .8, b.y]; }); face({ mw: .5, mc: .2, mo: .08, bl: .5, br: .5 }); yield 3.6; face({ mc: .9, mw: .9, mo: 0 }); yield 3.2;
      juggle.end = Math.ceil(juggle.t / (J.beat / 2)); while (juggle.t < juggle.end * J.beat / 2 + J.fly + J.beat) yield .03;   // the last ones land in his hands
      see(YOU); face({ mc: 1, mw: 1.15, mo: .4, bl: .7, br: .7, pr: .52 }); B.nod.to = 7; yield .5; B.nod.to = 0; yield .7; for (const H of [R, L]) { H.tight = 0; away(H); } yield .7; juggle = null; balls = balls.filter(b => b.is !== 'juggle'); loose = false; zoom = 1; face({ mo: 0 }); yield .4; calm(); },
    /* he feels his way along a wall that nobody sees, pushes it, and it doesn't give (Ofir 2026-12-28 00:36: "how when mimes can like put their hands as if they're holding it against some kind of
       mirror or wall... like the putting his hands on the invisible wall"). A hand comes off the glass, goes to its place, and stops there dead: that makes the wall */
    *mime() {
      const flat = function* (H, x, y, r = 0) { H.k.to = .92; H.curl.to = .3; yield .1; to(H, () => [x, y], r, .3); see(() => [H.x.x, H.y.x]); yield .36; H.curl.to = 0; H.k.to = 1.32; H.k.v = 9; yield .13; H.x.v = H.y.v = 0; B.nod.v -= 40; yield .16; };
      see(YOU); face({ bl: .25, br: .25, mw: .45, mc: 0 }); yield .3; yield* flat(R, 98, 62, .06); face({ bl: .8, br: .8, pr: .36, mw: .32, mo: .2 }); see(YOU); yield .5; yield* flat(L, -98, 62, .06); face({ bl: .3, br: .3, mo: 0, pr: S.face.pupil }); see(YOU); yield .3;
      for (const [H, x, y, r] of [[R, 106, -34, .1], [L, -106, -34, .1], [R, 72, -104, -.1], [L, -72, -104, -.1]]) yield* flat(H, x, y, r);
      see(YOU); face({ mw: .5, mc: -.35, bl: -.1, br: .5 }); yield .6; for (const s of [1, -1]) { B.ox.to = 20 * s; yield* flat(s > 0 ? R : L, 112 * s, 12, .12); yield* flat(s > 0 ? L : R, -84 * s, 40, 0); } B.ox.to = 0;   // along it, one way and the other
      yield* flat(R, 88, 74, 0); yield* flat(L, -88, 74, 0); see(YOU); face({ ...NEW.angry, mw: .5 }); for (const H of [R, L]) H.k.to = 1.62; zoom = 1.12; for (let i = 0; i < 9; i++) { B.shake.v += 70; B.nod.v += i % 2 ? 30 : -30; yield .11; } zoom = 1; for (const H of [R, L]) H.k.to = 1.2; face({ lid: 1, lidR: 1, mo: .2, mw: .4, mc: 0, tilt: 0, bl: .2, br: .2 }); B.nod.to = 8; yield .5;   // he pushes, and gives up
      B.nod.to = 0; face({ lid: 0, lidR: 0, mo: 0, mw: 1.05, mc: 1, bl: .5, br: .5 }); see(YOU); for (const H of [R, L]) { H.k.to = 1; away(H); } yield 1; calm(); },
    *knock() {   // he raps on the glass, then lays his hand on it
      see(YOU); to(R, () => [96, 92], 0, 1); R.k.to = 1.45; yield .6; for (let i = 0; i < 3; i++) { R.k.v = 13; yield .1; B.shake.v += 330; yield .16; } face({ bl: .7, br: .2, mw: .5 }); yield .6; to(R, () => [102, 92], -.05, 0); R.k.to = 1.6; zoom = 1.08; face({ pr: .55, bl: .6, br: .6, mo: .2 }); yield 1.1; R.r.v += 5; yield .35; R.r.v -= 9; yield .7; R.k.to = 1; zoom = 1; away(R); face({ mo: 0, mc: 1, mw: 1 }); yield .7; calm(); },
    /* with his bow tie */
    *propel() {   // it turns into a propeller, carries him out at the top, and he drops back in
      see(() => [0, tieY() + 40]); face({ bl: .3, br: .3, mw: .4, mc: 0 }); for (let i = 1; i <= 12; i++) { spin = i * 2.4; yield .08; } face({ bl: .9, br: .9, pr: .34, mo: .4, mw: .4 }); see(() => [0, 300]); loose = true; for (const H of [R, L]) to(H, () => { const [x, y] = turn(H.side * 3.9 * B.e.x, eyeY() + (.4 + .9 * Math.sin(tm * 17 + H.side)) * B.e.x); return [x, y]; }, .3, 0); B.oy.to = -26; yield .8; B.oy.to = -400; yield 1.3; spin = 0; for (const H of [R, L]) { H.at = null; H.y.x = 290; H.y.v = 0; } loose = false;
      yield .6; jump('oy', -360); B.oy.v = 0; B.oy.to = 0; yield .34; B.shake.v += 380; if (hat.is === 'head') hat.v.y -= 700; face({ lid: 1, lidR: 1, mo: 0 }); yield .3; face({ lid: 0, lidR: 0, mw: .7, mc: -.4 }); roll(1.2); yield 1.3; see(YOU); yield* blink(2); face({ mc: 1, mw: 1 }); yield .5; calm(); },
    *rise() { B.oy.to = B.oy.x = 330; calm(); see(() => [0, 0]); yield .3; B.oy.to = 158 - B.eye.to; yield .9; see(() => [-300, 60]); yield .75; see(() => [300, 60]); yield .75; see(YOU); face({ bl: .5, br: .5 }); yield .55; B.oy.to = 330; yield .55; B.oy.to = 0; face({ bl: .3, br: .3, mc: 1, mw: 1 }); yield 1; calm(); },
    *hello() { see(YOU); face({ bl: .5, br: .5, pr: .52 }); B.nod.v -= 110; yield .5; face({ bl: .25, br: .25, mc: 1, mw: 1.05, mo: .2 }); to(R, ears() ? cup(2.2) : at(3.75, .1), .12, 0); yield .5; wave = 1; yield 1.7; wave = 0; talk = 1; yield .7; hush(); face({ mc: 1, mw: 1.05, mo: 0 }); away(R); yield .9; calm(); },
    *chat() {
      const H = pick([R, L]), O = H === R ? L : R; see(YOU); face({ bl: .15, br: .15 }); yield .3; talk = 1; to(H, chest(H.side * 3.3, .4), .5, .05); yield 1.1; to(H, chest(H.side * 3.7, -.35), .75, 0); yield .8;
      if (Math.random() < .6) { to(O, chest(O.side * 3.5, .1), .65, 0); yield .9; away(O); } hush(); see(() => [H.side * -260, -170]); face({ mx: -.35 * H.side, mc: .1, mw: .4, br: .45, bl: -.05 }); to(H, at(H.side * 1.9, 2.9), -.35, .75, 1); yield 1.2;
      see(YOU); face({ mx: 0, bl: .55, br: .55, pr: .55 }); B.nod.v -= 120; to(H, at(H.side * 3.3, -.5), .05, .85, 1); talk = 1; yield 1.5; hush(); away(H); yield .15;
      face({ mc: 1, mw: 1.15, mo: .45, bl: .3, br: .3, pr: .42 }); for (let i = 0; i < 4; i++) { B.nod.v -= 130; yield .21; } face({ mo: 0 }); yield .7; calm(); },
    // both hands bring the headphones up from below, over his head, and down onto it
    *phonesOn() {
      if (on('buds')) { see(() => [R.x.x, R.y.x]); face({ br: .4 }); for (const H of [R, L]) { H.x.x = H.side * 118; H.y.x = 285; H.x.v = H.y.v = 0; to(H, at(H.side * 3.35, .35), .05, .1); } yield .75; face({ lid: 1, lidR: 1 }); for (const H of [R, L]) H.curl.to = 1; yield .16; got.buds = 0; B.nod.v -= 90; face({ lid: 0, lidR: 0 }); away(R); away(L); yield .6; }   // his ear buds come out first: never both (Ofir 2026-12-26 19:14: "I just saw him put on headphones while he had earpods")
      got.headphones = 1; if (hat.is === 'head') { see(() => [0, -400]); B.nod.to = 12; yield .3; B.nod.to = 0; B.nod.v = -500; hat.is = 'air'; hat.v = { x: 0, y: -1180, r: TAU / 2.4 }; yield .25; }   // his cap goes up high, he puts them on meanwhile, and it comes down on top
      const grip = v => H => () => [H.side * 4.5 * B.e.x, eyeY() + (HOLD + v) * B.e.x]; see(() => [0, 200]); face({ br: .35 }); yield .35; for (const H of [R, L]) { H.x.x = H.side * 122; H.y.x = 300; H.x.v = H.y.v = 0; } phones = 'hand'; for (const H of [R, L]) to(H, grip(-1.15)(H), .1, 1);
      see(() => [0, eyeY() + (phonesAt() - 1.5) * B.e.x]); face({ bl: .5, br: .5, mc: 1, mw: 1 }); yield .95; for (const H of [R, L]) to(H, grip(0)(H), .1, 1); yield .42; phones = 'on'; B.nod.v += 150; face({ lid: 1, lidR: 1 }); yield .16; for (const H of [R, L]) H.curl.to = 0; yield .1; face({ lid: 0, lidR: 0, bl: .2, br: .2 }); see(YOU); yield .35; away(R); away(L); if (hat.is === 'air') { see(() => [hat.x, hat.y]); while (hat.is === 'air') yield .02; yield* blink(); see(YOU); face({ mc: 1, mw: 1.1, bl: .4, br: .4 }); } yield .8; calm(); },
    *budsIn() {   // a hand over each side of his head, a push, and there are his ears with the ear buds in; he tries them out (Ofir 2026-12-26 15:44: "Let's try like ear pods")
      see(() => [R.x.x, R.y.x]); face({ br: .4 }); for (const H of [R, L]) { H.x.x = H.side * 118; H.y.x = 285; H.x.v = H.y.v = 0; to(H, at(H.side * 3.35, .35), .05, .1); } yield .75; got.buds = 1; face({ lid: 1, lidR: 1, mw: .5, mc: .2 }); for (const H of [R, L]) H.k.v -= 6; B.nod.v += 130; yield .3; face({ lid: 0, lidR: 0, bl: .5, br: .5 }); see(YOU); away(R); away(L); yield .5;
      face({ mc: 1, mw: 1.05, bl: .2, br: .2 }); beatLen = .46; beat = 1; yield 2.6; beat = 0; beatLen = .52; B.lean.to = 0; B.nod.to = 0; yield .5; calm(); },
    *hatOn() {
      got.hat = 1;
      const H = R, s = H.side; see(() => [H.x.x, H.y.x - 40]); face({ br: .35 }); to(H, () => [s * 118, 285], -.15, 1); yield .3; hat.x = s * 118 - RIM * B.e.x * s; hat.y = 285; hat.r = 0; H.x.x = s * 118; H.y.x = 285; H.x.v = H.y.v = 0; grab(H); hat.off = [-s * RIM * B.e.x, -.05 * B.e.x, 0];
      to(H, at(s * 3.1, 4.45), .1, 1); see(() => [hat.x, hat.y - 20]); yield 1; face({ bl: .5, br: .5, mc: 1, mw: 1, pr: .54 }); to(H, at(s * 3.1, 4.1), -.14, 1); yield .45; to(H, at(s * 3.1, 4.45), .1, 1); yield .55; to(H, at(s * 4.3, .6), .5, 1); yield .3;
      see(() => [0, -400]); to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y - .95 * B.e.x]; }, 0, 1); yield .62; hat.over = true; to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y]; }, 0, 1); yield .26; wear(); B.nod.v += 170; face({ lid: 1, lidR: 1 }); yield .2; H.curl.to = 0; yield .1;
      face({ lid: 0, lidR: 0, bl: .2, br: .2 }); see(YOU); to(H, brim(s), -.12, .6); yield .3; for (const q of [-.13, .1, -.07]) { hat.tilt = q * s; H.r.v += q * 30; yield .24; } away(H); face({ mc: 1, mw: 1.05 }); hat.tilt = pick([-.08, .06, 0]); yield 1; calm(); },
    *lift() { yield* lifting(); },
    *magic() { yield* lifting(true); },
    *toss() {
      const H = R, s = 1; see(() => [hat.x, hat.y]); face({ bl: .4, br: .4 }); to(H, brim(s), -.12, .35); yield .6; H.curl.to = 1; yield .14; grab(H); to(H, at(s * 4.2, .4), .45, 1); yield .3; to(H, at(s * 3.1, 3.9), .05, 1); yield .45; to(H, at(s * 3.1, 4.9), .05, 1); face({ mw: .4, mc: 0 }); yield .4;
      to(H, at(s * 3.1, -.6), 0, .3); yield .13; hat.is = 'air'; hat.by = null; { const [x, y] = seat(), v = 850, T = (v + Math.sqrt(Math.max(0, v * v - 2 * PULL * (hat.y - y)))) / PULL; hat.v = { x: (x - hat.x) / T, y: -v, r: (-TAU - hat.r) / T }; } face({ mw: .3, mo: .3, pr: .4, bl: .6, br: .6 }); yield .3; away(H); while (hat.is === 'air') yield .02;
      face({ lid: 1, lidR: 1, mo: 0 }); yield .18; face({ lid: 0, lidR: 0, mc: 1, mw: 1.15, mo: .3, bl: .3, br: .3, pr: .45 }); see(YOU); yield 1.1; calm(); },
    *sneeze() {
      const off = on('nose') && Math.random() < .7; see(() => [0, eyeY() + 60]); face({ mw: .35, mc: -.2, bl: .1, br: .1 }); yield .5; F.nk.to = 1.5; for (const k of [.3, .6]) { face({ mo: k * .6, mw: .5, bl: k, br: k, tilt: .5 }); B.nod.to = -9 * k - 3; yield .42; face({ mo: k * .3 }); yield .2; } B.nod.to = -14; face({ lid: 1, lidR: 1, mo: .55, bl: .9, br: .9 }); yield .5;
      B.nod.to = 0; B.nod.v = 520; F.nk.to = 1; let fly = null; if (off) { const [x, y] = noseAt(); got.nose = 0; fly = drop1(x, y, pick([-1, 1]) * 260, 330, .225 * B.e.x, INK, 'free'); } face({ lid: 1, lidR: 1, mo: .12, mw: .55, bl: -.3, br: -.3, tilt: -.5 }); if (hat.is === 'head') { hat.is = 'air'; hat.v = { x: 0, y: -Math.min(330, Math.sqrt(2 * PULL * Math.max(10, hat.y + 174 - CL.hat.high * B.e.x))), r: .15 }; B.low.x = B.low.to = 1; while (hat.is === 'air') yield .02; B.nod.v += 80;
        face({ lid: 0, lidR: 0, mo: .22, mw: .25, mc: 0, bl: -.5, br: -.5, tilt: 0 }); see(YOU); yield 1.1; to(L, () => [hat.x - 2.05 * B.e.x, hat.y + .85 * B.e.x], -.12, .9, 1); yield .7; B.low.to = .42; face({ bl: .2, br: .2 }); L.y.v -= 160; see(() => [0, -400]); yield .55; B.low.to = 0; L.y.v -= 160; B.nod.v -= 60; yield .5; away(L); see(YOU); }
      else { yield .5; face({ lid: 0, lidR: 0, mo: .1, mw: .3, bl: .3, br: .3, tilt: 0 }); yield .7; }
      if (fly) { see(() => [fly.x, fly.y]); face({ bl: .7, br: .7, mw: .35, mo: .25, mc: 0 }); yield 1.7; homing(fly, noseAt, noseBack); while (balls.includes(fly)) yield .03; face({ mo: 0 }); yield* blink(); see(YOU); }   // his nose flew off, and comes back
      face({ mc: 1, mw: .95, mo: 0, bl: .35, br: .35 }); yield 1.2; calm(); },
    *marble() {
      ball = { x: rnd(-14, 14), y: -230, vx: 0, vy: 60, r: 17, c: pick(MARBLES), n: 0 }; see(() => [ball ? ball.x : 0, ball ? ball.y : 0]); face({ bl: .45, br: .45, pr: .54, mw: .3, mo: .16, mc: 0 }); let n = 0; while (ball) { if (ball.n > n) { n = ball.n; face({ lid: 1, lidR: 1 }); yield .12; face({ lid: 0, lidR: 0 }); } yield .03; }
      see(YOU); face({ mo: 0, bl: -.2, br: .6, mw: .5, mx: .15, mc: .1 }); yield .8; face({ mx: 0, mc: 1, mw: 1.1, bl: .3, br: .3 }); yield 1; calm(); },
    *tie() {
      // he takes it by both ends and it goes where his hands go, this way, that way and straight (Ofir 2026-12-28 00:35: "he kind of adjusts it with his hand, but his hand actually doesn't move it. So maybe we can get it to move it")
      const end = H => () => { const a = B.turn.x, u = H.side * 1.32 * TIE.unit; return [B.ox.x + B.tx.x + Math.cos(a) * u, tieY() + .48 * TIE.unit + B.ty.x + Math.sin(a) * u]; }, tilt = (a, x) => { B.turn.to = a; B.tx.to = x; };
      see(() => [0, tieY()]); B.nod.to = 5; face({ mc: 0, mw: .5 }); for (const H of [R, L]) to(H, end(H), -.75, .35); yield .7; for (const H of [R, L]) H.curl.to = .8; yield .2; for (const [a, x] of [[.34, 5], [-.3, -6], [.16, 3], [-.07, -1]]) { tilt(a, x); yield .4; } tilt(0, 0); yield .35; B.nod.to = -7; see(() => [-220, -60]); face({ bl: .45, br: .45, mc: .5, mw: .7 }); for (const H of [R, L]) H.curl.to = .2; yield .8; away(R); away(L); B.nod.to = 0; see(YOU); face({ mc: 1, mw: 1, lidR: 1 }); yield .45; face({ lidR: 0 }); yield .6; calm(); },
    *music() { beatLen = .52; see(() => [0, eyeY() + 90]); face({ mc: .9, mw: .8, bl: .15, br: .15 }); to(R, cup(1.8), -.12, 0); yield .4; beat = 1; yield 3.4; face({ lid: 1, lidR: 1, mw: 1 }); yield 1.6; beat = 0; B.lean.to = 0; B.nod.to = 0; away(R); face({ lid: 0, lidR: 0 }); see(YOU); yield .5; calm(); },
    *dance() {   // both hands up, faster and faster
      see(YOU); face({ mc: 1, mw: 1.1, mo: .3, bl: .4, br: .4 }); beat = 1; for (const H of [R, L]) to(H, () => at(H.side * 5.1, tap % 2 === (H.side > 0 ? 0 : 1) ? -.9 : 1.3)(), .15, 0); for (const k of [.5, .42, .34, .3]) { beatLen = k; yield k * 5; } beat = 0; beatLen = .52; B.lean.to = 0; if (hat.is === 'head') hat.v.y -= 500; face({ lid: 1, lidR: 1 }); yield .4; face({ lid: 0, lidR: 0 }); away(R); away(L); yield .6; calm(); },
    *finish() {   // the end: the dance runs away with him, he holds his breath, and everything he has bursts into marbles
      see(YOU); face({ mc: 1, mw: 1.15, mo: .4, bl: .5, br: .5 }); beat = 1; for (const H of [R, L]) to(H, () => at(H.side * 5.1, tap % 2 === (H.side > 0 ? 0 : 1) ? -1 : 1.2)(), .2, 0); for (const k of [.46, .38, .3, .24]) { beatLen = k; yield k * 4; } roll(1.4); if (on('tie')) spin = 16; for (const k of [.2, .17, .15, .13]) { beatLen = k; B.shake.v += 160; zoom += .02; yield k * 5; }
      beat = 0; beatLen = .52; spin = 0; B.lean.to = 0; see(YOU); face(NEW.surprise); face({ pr: .3 }); if (hat.is === 'head') hat.v.y -= 450; yield .8; zoom = .84; face({ lid: 1, lidR: 1, mw: .5, mo: 0, mc: -.5, tilt: -.5, bl: -.2, br: -.2 }); for (let i = 0; i < 5; i++) { B.shake.v += 110 + 40 * i; yield .11; }
      burst(); zoom = 1; B.e.v = 260; B.shake.v = 900; calm(); face({ lid: 1, lidR: 1 }); yield .22; face({ lid: 0, lidR: 0, pr: .32 }); let b = pick(balls); see(() => [b.x, b.y]); for (let i = 0; i < 7; i++) { yield 1.25; b = pick(balls); if (i === 1) face({ pr: S.face.pupil }); }
      for (const q of balls) if (q.is === 'free') q.is = 'out'; yield .3; b = balls.reduce((a, q) => q.y < a.y ? q : a, balls[0] || { x: 0, y: 300 }); while (balls.length) yield .05; see(() => [0, 260]); yield .8; see(() => [-200, 0]); yield .5; see(() => [200, 0]); yield .5; see(YOU); yield* blink(2); yield .8; calm(); },
    *yawn() { face({ mw: .5, bl: -.1, br: -.1 }); see(() => [0, 150]); yield .7; B.nod.to = -10; face({ lid: 1, lidR: 1, mw: .55, mo: .62, mc: 0, bl: .7, br: .7 }); yield .35; if (h().mouth) to(L, at(-.12, h().nose ? 2.35 : 2), -1.15, 1); yield 1.35; B.nod.to = 0; face({ mo: 0, mw: .5, lid: 0, lidR: 0, bl: -.1, br: -.1 }); away(L); yield .8; face({ lid: 1, lidR: 1 }); B.nod.to = 12; B.lean.to = .1; yield 1.7; B.nod.to = 0; B.nod.v = -170; B.lean.to = 0; face({ lid: 0, lidR: 0, bl: .6, br: .6, pr: .38, mw: .3, mo: .1 }); see(YOU); yield .7; calm(); yield .4; },
    *angry() { see(() => [150, eyeY() + 10]); face({ bl: .3, br: -.1, mw: .5, mc: 0 }); yield .7; see(YOU); face(NEW.angry); B.nod.to = 5; B.nod.v += 90; yield 1.1; for (const v of [2.2, -2.2, 2.2, -2.2]) { B.lean.v += v; yield .13; } yield .8; face({ mo: .16, mw: .7 }); yield .35; face({ mo: 0, mw: .6 }); yield .8;
      see(() => [-170, eyeY() - 40]); face({ tilt: -.3, br: .4, mw: .45, mc: -.2 }); B.nod.to = 0; yield .8; see(YOU); face({ tilt: 0, bl: .3, br: .3, pr: S.face.pupil, mw: 1, mc: 1 }); yield 1.1; calm(); },
    *surprise() { see(() => [-200, eyeY() + 30]); yield .7; see(YOU); face(NEW.surprise); B.nod.v -= 330; if (hat.is === 'head') hat.v.y -= 520; const by = u => () => [u * (ears() ? 4.4 : 3.8) * B.e.x, Math.min(48, eyeY() + 1.5 * B.e.x)]; to(R, by(1), .3, 0); to(L, by(-1), .3, 0); yield 1.7; face({ lid: 1, lidR: 1 }); yield .13; face({ lid: 0, lidR: 0 }); yield .7; away(R); away(L); face({ bl: .3, br: .3, tilt: 0, pr: S.face.pupil, mo: 0, mw: 1, mc: 1 }); B.nod.v += 60; yield 1.2; calm(); },
    *hatOff() { const H = R, s = 1; to(H, brim(s), -.12, .35); yield .55; H.curl.to = 1; yield .14; grab(H); see(() => [hat.x, hat.y]); to(H, at(s * 3.9, .2), .2, 1); yield .6; H.at = () => [s * 118, 300]; H.r.to = 0; yield .75; hat.is = 'gone'; hat.by = null; got.hat = 0; away(H); see(YOU); yield .3; calm(); },
    *rest() { const k = 1 - .068 * Math.min(stage, 10); see(null); calm(); if (on('headphones')) { beatLen = .52; beat = 1; } yield rnd(2, 3.4) * k; if (Math.random() < .5 * k) { face({ mw: .35, mx: pick([-.3, .3]), mc: .2 }); yield 1.2; calm(); } yield rnd(.4, 1) * k; if (beat) { beat = 0; B.lean.to = 0; B.nod.to = 0; } }   // a breath between two bits, shorter every time
  };
  // the bits, and what he needs on for each; until: not any more once he has that, since a sleepy bit would slow the end down
  const NEEDS = { roll: 'eyes', peek: 'eyes', close: 'eyes', drowse: 'eyes', marble: 'eyes', wiggle: 'brow', angry: 'hat', surprise: 'brow', chat: 'mouth', gum: 'mouth', yawn: 'mouth', sneeze: 'nose', hello: 'hand', peekaboo: 'hand', juggle: 'hand', mime: 'hand', knock: 'hand', tie: 'tie', propel: 'tie', lift: 'hat', toss: 'hat', magic: 'hat', music: 'headphones', dance: 'headphones' };
  const UNTIL = { drowse: 'mouth', yawn: 'tie', close: 'tie', roll: 'hat', chat: 'headphones' };
  function start(n) { now = n; bit = BITS[n](); wait = 0; }
  function choose() {   // the first bit after a part came in is one with that part; then any, but none of the last four
    const part = STAGES[stage][0], can = Object.keys(NEEDS).filter(n => (NEEDS[n] === 'eyes' || on(NEEDS[n])) && !on(UNTIL[n])), fresh = can.filter(n => !recent.includes(n)), mine = fresh.filter(n => NEEDS[n] === part);
    const n = pick(mine.length && (beats === STAGES[stage][2] || Math.random() < .4) ? mine : fresh.length ? fresh : can); recent = [...recent, n].slice(-4); return n;
  }
  // all six looks over three shows (Ofir 2026-12-26 16:06: cap or no cap, each with headphones, ear buds or neither): first the ear buds, the cap and the headphones, then
  // the headphones before the cap, then the cap with nothing on his ears
  const budless = i => may('headphones') && (outfit > 0 || i > STAGES.findIndex(q => q[0] === 'headphones'));   // he has no ear buds in: they are out for the headphones by then
  function dressUp() { outfit = (outfit + 1) % 3; const a = STAGES.findIndex(q => q[0] === 'hat' || q[0] === 'headphones'); if ((STAGES[a][0] === 'headphones') !== (outfit === 1)) STAGES.splice(a, 2, STAGES[a + 1], STAGES[a]); }
  function next() {
    if (queue) { const q = queue; queue = null; return start(q); }
    if (stage === LAST) { rounds++; dressUp(); clean(); stage = 0; beats = STAGES[0][2]; return start('rest'); }
    const lost = STAGES.slice(1, stage + 1).find(([k]) => k !== 'lash' && !(k === 'buds' && budless(stage + 1)) && may(k) && !on(k)); if (lost) return start(lost[1]);   // he was stopped while it came in, or it has just been allowed
    if (now !== 'rest' && beats) return start('rest');
    if (beats) { const n = choose(); beats--; if (stage > 8 && !['marble', 'juggle', 'propel', 'magic', 'toss'].includes(n) && Math.random() < .45) marbleIn(); return start(n); }   // near the end a marble comes down on him in the middle of it all
    do stage++; while (stage < LAST && (!may(STAGES[stage][0]) || on(STAGES[stage][0]) || STAGES[stage][0] === 'buds' && budless(stage))); beats = STAGES[stage][2]; start(STAGES[stage][1]);
  }
  const marbleIn = () => { ball = { x: rnd(-14, 14), y: -230, vx: 0, vy: 60, r: 17, c: pick(MARBLES), n: 0 }; };
  // his arms, only while he stretches: they come up from below, swing straight out to his sides and a little up, and tremble there (Ofir 2026-12-26 21:11: "you stretch them out kind of sideways at...
  // maybe 20 or 30 degree angle upwards"), and then they drop. An arm is the hand's own pencil line, carried on from the wrist to the shoulder. x, y: the shoulder, in radii of an eye from the middle of
  // his eyes; long: from there to the middle of the hand; w: half as thick; up, down: how far over straight out it ends and starts, in radians; rise: how far below it comes from, px; secs: how long it takes
  const ARM = { x: 1.05, y: 2.75, long: 2.95, w: .3, up: .436, down: -1.3, rise: 170, secs: .45 }, soft = k => { k = cl(k); return k * k * (3 - 2 * k); };
  function reach(H) { const q = soft((tm - arms.t) / ARM.secs), k = arms.up ? q : 1 - q, a = ARM.down + (ARM.up - ARM.down) * k, w = arms.up ? 1.4 * q * Math.sin(tm * 46 + H.side) : 0, e = B.e.x; H.sx = H.side * ARM.x * e; H.sy = ARM.y * e + ARM.rise * (1 - soft(k * 1.6));
    H.x.x = H.sx + H.side * Math.cos(a) * ARM.long * e + w; H.y.x = H.sy - Math.sin(a) * ARM.long * e + w; H.x.v = H.y.v = 0; H.r.x = H.side * (Math.PI / 2 - a); H.r.v = 0; H.curl.x = H.curl.to = 1; H.point.x = 0; }
  function clean() { for (const k in got) got[k] = 0; hat.is = 'gone'; hat.by = null; phones = 'gone'; for (const H of [R, L]) { H.at = null; H.y.x = H.y.to = 290; H.y.v = 0; } }
  function burst() {   // a marble for everything he has, thrown out from where it was
    const e = B.e.x, y = eyeY(), spots = [['brow', -1.2, -1.6], ['brow', 1.2, -1.6], ['nose', 0, 1.06], ['mouth', 0, 1.9], ['headphones', -2.95, 0], ['headphones', 2.95, 0], ['buds', -3, 0], ['buds', 3, 0], ['tie', 0, 3.4], ['hat', 0, -3], ['hair', 0, -3.6]].filter(([k]) => on(k)).map(([, u, v]) => turn(u * e, y + v * e)); if (on('hand')) spots.push([R.x.x, R.y.x], [L.x.x, L.y.x]); while (spots.length < 5) spots.push(turn(rnd(-2, 2) * e, y - 2 * e));
    clean(); spots.forEach(([x, q], i) => { const a = Math.atan2(q - y, x) + rnd(-.3, .3), v = rnd(330, 520); drop1(cl(x, -150, 150), cl(q, -150, 150), Math.cos(a) * v, Math.sin(a) * v, rnd(11, 17), MARBLES[i % MARBLES.length], 'free'); });
  }
  function drop() { awake(); bit = null; see(YOU); if (stage === LAST) { clean(); stage = 0; beats = STAGES[0][2]; } zoom = 1; spin = 0; if (juggle) { balls = balls.filter(b => b.is !== 'juggle' || (b.is = 'out', b.vx = b.vx || 0, b.vy = 0, true)); juggle = null; } R.tight = L.tight = 0; loose = false; bubble = null; beatLen = .52; for (const q of balls) q.is = 'out'; for (const k of ['ox', 'tx', 'ty', 'flap', 'turn']) B[k].to = 0; F.lk.to = F.nk.to = B.hair.to = 1; got.lash = 0; R.k.to = L.k.to = 1; if (phones === 'hand') phones = 'on'; else if (phones === 'gone') got.headphones = 0; talk = beat = wave = 0; away(R); away(L); B.nod.to = B.lean.to = B.low.to = 0; B.oy.to = 0; ball = ball && ball.n ? ball : null; if (hat.is === 'hand') { if (on('hat')) wear(); else hat.is = 'gone'; hat.by = null; } calm(); }

  function still() { fit(); for (const k of ['e', 'eye', 'neck', 'tie', 'oy', 'ox', 'tx', 'ty', 'flap', 'turn']) { B[k].x = B[k].to; B[k].v = 0; } if (on('hat')) { hat.is = 'head'; hat.by = null; hat.v = { x: 0, y: 0, r: 0 }; const q = seat(); [hat.x, hat.y, hat.r] = q; } }
  // straight to a stage: he has all that comes before it, and its part comes in now
  function goTo(i) { home = asleep = false; drop(); clean(); balls = []; ball = null; queue = null; touched = -99; held = false; recent = []; for (const [k] of STAGES.slice(1, i)) got[k] = k !== 'lash' && !(k === 'buds' && budless(i + 1)) && may(k) ? 1 : 0; phones = on('headphones') ? 'on' : 'gone'; F.lk.x = F.nk.x = B.hair.x = 1; stage = i; still(); beats = STAGES[i][2]; if (i && i < LAST && !may(STAGES[i][0])) { beats = 0; start('rest'); } else start(STAGES[i][1]); }

  /* ---- one step of time ---- */
  const G = 420;
  function roam(dt) {   // the marbles that are not on his head: free (inside the circle, off his eyes and off each other), home (to a place), juggle, out (they fall away)
    const e = B.e.x, y = eyeY();
    for (const b of balls) {
      if (b.is === 'juggle') continue;
      if (b.is === 'home') { b.t += dt; const k = cl(b.t / .55), [X, Y] = b.p(); b.x = b.from[0] + (X - b.from[0]) * k; b.y = b.from[1] + (Y - b.from[1]) * k - 120 * k * (1 - k); if (k === 1) { b.is = 'gone'; b.then(); } continue; }
      b.vy += (b.is === 'out' ? 900 : G) * dt; b.x += b.vx * dt; b.y += b.vy * dt; if (b.is === 'out') { if (b.y > 230) b.is = 'gone'; continue; }
      const off = (nx, ny, k) => { const v = b.vx * nx + b.vy * ny; if (v < 0) { b.vx -= (1 + k) * v * nx; b.vy -= (1 + k) * v * ny; } return v < -30; };
      const d = Math.hypot(b.x, b.y); if (d > 180 - b.r) { const nx = -b.x / d, ny = -b.y / d; b.x = -nx * (180 - b.r); b.y = -ny * (180 - b.r); off(nx, ny, .97); }
      [-1, 1].forEach((u, i) => { const [X, Y] = turn(u * S.face.apart * e, y), D = Math.hypot(b.x - X, b.y - Y); if (D < e + b.r && D > 1) { const nx = (b.x - X) / D, ny = (b.y - Y) / D; b.x = X + nx * (e + b.r); b.y = Y + ny * (e + b.r); if (off(nx, ny, .95) && tm - pulse[i] > .8) { pulse[i] = tm; B.nod.v -= ny * 50; } } });
    }
    for (let i = 0; i < balls.length; i++) for (let j = i + 1; j < balls.length; j++) { const a = balls[i], b = balls[j]; if (a.is !== 'free' || b.is !== 'free') continue; const dx = b.x - a.x, dy = b.y - a.y, d = Math.hypot(dx, dy), g = a.r + b.r - d; if (g <= 0 || d < .01) continue; const nx = dx / d, ny = dy / d, v = (b.vx - a.vx) * nx + (b.vy - a.vy) * ny; a.x -= nx * g / 2; a.y -= ny * g / 2; b.x += nx * g / 2; b.y += ny * g / 2; if (v < 0) { a.vx += v * nx; a.vy += v * ny; b.vx -= v * nx; b.vy -= v * ny; } }
    balls = balls.filter(b => b.is !== 'gone');
  }
  function step(dt) {
    if (day !== dayTo) { day += Math.sign(dayTo - day) * Math.min(Math.abs(dayTo - day), dt / .35); DARK = blend(S.pair[0], S.pair[1], day); INK = blend(S.pair[1], S.pair[0], day); }
    dt *= 1 + PACE * stage; tm += dt; fit(); if (asleep) F.lid.to = F.lidR.to = 1;
    if (held || tm - touched < 4) { if (!held && tm - touched >= 3.96) { touched = -99; see(null); calm(); } }
    else if (home && !waking || asleep) { }
    else if (bit) { wait -= dt; let n = 0; while (wait <= 0 && n++ < 4) { const r = bit.next(); if (r.done) { bit = null; if (waking) { awake(); see(null); calm(); } break; } wait += r.value; } }
    else next();
    if (look.free && !talk && now === 'rest' && tm > lipsAt) lips();
    if (look.free) { if (tm > wanderAt) { wander = [rnd(-.95, .95), rnd(-.75, .75)]; if (Math.random() < .25) wander = [0, .05]; wanderAt = tm + rnd(1, 2.8); } F.px.to = wander[0]; F.py.to = wander[1]; }
    else { const [x, y] = look.at(), dx = x - B.ox.x, dy = y - eyeY(), d = Math.hypot(dx, dy), f = d < 1 ? 0 : Math.min(1, d / 95) / d; F.px.to = dx * f; F.py.to = dy * f; }
    if (talk) { if (tm > sylAt) { const gap = Math.random() < .16; F.mo.to = gap ? .02 : rnd(.14, .5) * talk; F.mw.to = gap ? .7 : rnd(.45, .95); F.mc.to = rnd(.1, .7); sylAt = tm + (gap ? rnd(.2, .34) : rnd(.09, .17)); if (Math.random() < .3) { F.bl.to = rnd(0, .4); F.br.to = rnd(0, .4); B.nod.v += rnd(20, 55); } } talking = true; }
    else if (talking) { talking = false; F.mo.to = 0; }
    if (beat) { const b = tm / beatLen; if (Math.floor(b) !== tap) { tap = Math.floor(b); B.nod.v += 95; B.lean.to = (tap % 2 ? 1 : -1) * (now === 'finish' ? .13 : .085); if (now === 'music') R.curl.to = tap % 2 ? .3 : 0; } }
    for (const H of [R, L]) { let [x, y] = H.at ? H.at() : [H.side * 112, 290]; const far = Math.hypot(x, y); if (y < 190 && far > 132 && !loose) { x *= 132 / far; y *= 132 / far; } H.x.to = x; H.y.to = y;   // a hand stays whole inside the circle
      if (H === R && wave) H.r.to = .1 + .42 * Math.sin((tm - wave) * 12); }
    if (spin) twirl += spin * dt; else twirl += (Math.round(twirl / Math.PI) * Math.PI - twirl) * Math.min(1, 9 * dt);   // his bow tie as a rotor, flat again when it stops
    if (bubble) { bubble.v += ((bubble.to - bubble.r) * 160 - bubble.v * 14) * dt; bubble.r = Math.max(0, bubble.r + bubble.v * dt); }
    roam(dt);
    for (const s of all) go(s, dt);
    if (arms) { reach(R); reach(L); }
    if (juggle) { juggle.t += dt / (1 + PACE * stage); for (const H of [R, L]) if (H.tight) { H.tight = Math.min(60, H.tight + 45 * dt); const k = Math.min(1, H.tight * dt), [x, y] = jug(H); H.x.x += (x - H.x.x) * k; H.y.x += (y - H.y.x) * k; } jugBalls(); }   // real time, however fast the show has become
    if (hat.is === 'hand') { const H = hat.by; hat.r = H.r.x + hat.off[2]; hat.x = H.x.x + hat.off[0] * Math.cos(H.r.x) - hat.off[1] * Math.sin(H.r.x); hat.y = H.y.x + hat.off[0] * Math.sin(H.r.x) + hat.off[1] * Math.cos(H.r.x); }
    else if (hat.is === 'head') { const q = seat(); for (const [k, i, w, z] of [['x', 0, 30, .7], ['y', 1, 30, .5], ['r', 2, 20, .45]]) { hat.v[k] += ((q[i] - hat[k]) * w * w - 2 * z * w * hat.v[k]) * dt; hat[k] += hat.v[k] * dt; } }
    else if (hat.is === 'air') { hat.v.y += PULL * dt; hat.x += hat.v.x * dt; hat.y += hat.v.y * dt; hat.r += hat.v.r * dt; const q = seat(); if (hat.v.y > 0 && hat.y >= seat()[1]) { hat.r = q[2] + (Math.abs(hat.v.r) < 1 ? .1 : 0); hat.x = q[0]; hat.is = 'head'; hat.v = { x: 0, y: 160, r: 0 }; B.nod.v += 190; } }
    if (ball) { ball.vy += 760 * dt; ball.x += ball.vx * dt; ball.y += ball.vy * dt; const top = ball.vy > 0 && ball.n < 3 ? touch(ball.x, ball.r) : 999; if (ball.y > top) { ball.y = top; ball.n++; ball.vy = -[330, 260, 210][ball.n - 1]; ball.vx = ball.n > 2 ? pick([-1, 1]) * 185 : rnd(-6, 6); B.nod.v += 130; if (hat.is === 'head') hat.v.y += 110; } if (ball.y > 230 || Math.abs(ball.x) > 230) ball = null; }
    if (tm > blinkAt + .22) blinkAt = tm + rnd(2, 5.5);
  }

  /* ---- drawing ---- */
  const LINE = .19;   // every line of him, in radii of an eye; his brows are a little thicker, as in the app
  function line(x, pts, w, c) { x.beginPath(); pts.forEach((p, i) => i ? x.lineTo(...p) : x.moveTo(...p)); x.lineWidth = w; x.strokeStyle = c; x.stroke(); }
  function drawHat(x) {
    // the page's colour inside, so that nothing shows through, and none of it outside the line: what is behind runs right up to him (Ofir 06:39)
    const e = B.e.x; x.save(); x.translate(hat.x, hat.y); x.rotate(hat.r); FACE.dress(x, 0, 0, 0, ['hat'], INK, DARK, page(x), FACE.seat(h(), []) * e, e, h()); x.restore();
  }
  function underHat(x, parts) {   // his hair, and the headphones' band, are hidden above the peak, and his hair beside it while the cap sits on his head: only the fringe shows
    const e = B.e.x; if (hat.is === 'gone' || Math.abs(hat.x - turn(0, eyeY())[0]) > 1.3 * e || hat.y > eyeY() + .6 * e || hat.is !== 'head' && (parts[0] === 'beside_hat' || Math.abs(hat.r - B.lean.x) > .3)) return;
    x.save(); x.translate(hat.x, hat.y); x.rotate(hat.r); FACE.dress(x, 0, 0, 0, parts, INK, DARK, page(x), 0, e, h()); x.restore();
  }
  const { HAND, trace } = app.HIS_HAND;
  function drawHand(x, H) {
    if (!on('hand') || H.y.x > 262 && !loose && !arms) return; const e = B.e.x, s = H.side, k = HAND.k * e * H.k.x, r = H.r.x, c0 = cl((cl(H.curl.x) - .25) / .4), c = c0 * c0 * (3 - 2 * c0);
    const p = trace(c, cl(H.point.x)).map(([u, v]) => [H.x.x + (u * s * Math.cos(r) - v * Math.sin(r)) * k, H.y.x + (u * s * Math.sin(r) + v * Math.cos(r)) * k]);
    if (arms) { const a = Math.atan2(H.y.x - H.sy, H.x.x - H.sx), d = ARM.w * e * s, u = Math.sin(a) * d, v = Math.cos(a) * d; p.unshift([H.sx + u, H.sy - v]); p.push([H.sx - u, H.sy + v]); }
    x.save(); x.lineCap = x.lineJoin = 'round'; x.beginPath(); p.forEach((q, i) => x[i ? 'lineTo' : 'moveTo'](...q)); x.fillStyle = page(x); x.fill(); x.strokeStyle = INK; x.lineWidth = HAND.w * e * (1 + (H.k.x - 1) * .4); x.stroke(); x.restore();
  }
  // o, for the app: page(x) gives the screen's own ground, which is then under him already; place: { x, y, k } where he stands and how big, on his way in and out
  let page = () => DARK, seen = {};
  function draw(x, W, o = {}) {
    page = o.page || (() => DARK);
    const k = W / 360; x.setTransform(k, 0, 0, k, W / 2, W / 2); x.globalAlpha = 1; x.clearRect(-180, -180, 360, 360); x.save(); x.beginPath(); x.arc(0, 0, 180, 0, TAU); x.clip(); if (!o.page) { x.fillStyle = DARK; x.fillRect(-180, -180, 360, 360); } if (o.place) { x.translate(o.place.x, o.place.y); x.scale(o.place.k, o.place.k); } x.translate(B.shake.x, B.shake.x * .6);
    const e = B.e.x, c = CL.px * e / 15, q = {}; for (const n in F) q[n] = F[n].x; q.tm = tm; 
    for (const b of ['bl', 'br']) q[b] = Math.max(-.4, q[b]); q.mo = Math.max(0, q.mo); q.pr = Math.max(.2, q.pr); { const m = Math.hypot(q.px, q.py) * LOOK, room = .88 - q.pr; if (m > room) { q.px *= room / m; q.py *= room / m; } }   // his pupils stay inside, so the disc round them is never broken
    const b = tm > blinkAt ? Math.sin(cl((tm - blinkAt) / .22) * Math.PI) : 0; const hit = i => Math.sin(cl((tm - pulse[i]) / .2) * Math.PI); q.lid = cl(Math.max(q.lid, b, hit(0))); q.lidR = cl(Math.max(q.lidR, b, hit(1)));
    seen = q;
    const n = neckY(), y = eyeY(), wear = FACE.wears(), body = wear.filter(p => p === 'tie'), head = wear.filter(p => !body.includes(p) && (p !== 'headphones' || phones === 'on')); const ox = B.ox.x;
    const drawTie = () => { const m = tieY() + .48 * TIE.unit, f = B.flap.x; x.save(); x.translate(ox + B.tx.x, m + B.ty.x + 7 * f * Math.sin(tm * 13)); x.rotate(B.turn.x + f * .25 * Math.sin(tm * 5)); x.scale((1 - f * .75 * Math.abs(Math.sin(tm * 11))) * Math.max(.1, Math.abs(Math.cos(twirl))), 1); x.translate(0, -m); FACE.dress(x, 0, tieY(), TIE.unit, body, INK, DARK, page(x), y, TIE.line_e, h()); x.restore(); };
    if (body.length && B.flap.x < .05) drawTie();
    x.save(); x.translate(ox, pivot()); x.rotate(B.lean.x); x.translate(0, -pivot()); const lean = () => { x.save(); x.translate(ox, pivot()); x.rotate(B.lean.x); x.translate(0, -pivot()); }, over = parts => { x.restore(); underHat(x, parts); lean(); }, put = q => { if (head.includes(q)) FACE.dress(x, 0, n, c, [q], INK, DARK, page(x), y, e, h(), lift(), B.hair.x); };
    put('hair'); if (on('hat')) over(['beside_hat']); put('buds'); put('headphones'); if (on('hat')) over(['under_hat']); FACE.draw(x, 0, y, e, q, h(), INK, DARK, page(x)); if (phones === 'hand' && on('headphones')) FACE.dress(x, 0, n, c, ['headphones'], INK, DARK, page(x), y + phonesAt() * e, e, h()); x.restore();
    if (body.length && B.flap.x >= .05) drawTie(); if (bubble) { x.fillStyle = tone(bubble.c); x.beginPath(); x.arc(ox, mouthY() + bubble.r * .6, bubble.r, 0, TAU); x.fill(); }
    if (hat.is !== 'gone') drawHat(x); const dot = b => { x.fillStyle = tone(b.c); x.beginPath(); x.arc(b.x, b.y, b.r, 0, TAU); x.fill(); }; for (const b of balls) if (b.is !== 'juggle') { x.fillStyle = tone(b.c); x.beginPath(); x.arc(b.x, b.y, b.r, 0, TAU); x.fill(); } if (ball) { x.fillStyle = tone(ball.c); x.beginPath(); x.arc(ball.x, ball.y, ball.r, 0, TAU); x.fill(); }
    drawHand(x, L); drawHand(x, R); if (juggle) juggle.balls.forEach(dot); x.restore();   // what he juggles lies on his palms
  }
  return {
    // out of the app's screen and back into it, with the same eyes: the pose they have now, taken over from the app's; and settled: he is where he belongs, with nothing still on its way
    take(p) { for (const k in F) if (p[k] !== undefined) { F[k].x = p[k]; F[k].v = 0; } }, settled() { still(); }, get pose() { return seen; },
    step(dt) { if (!paused) for (let n = Math.max(1, Math.ceil(dt * 120)), i = 0; i < n; i++) step(dt / n); }, draw, start: () => goTo(0), goTo, STAGES, get stage() { return stage; }, get eye() { const [x, y] = turn(0, eyeY()); return [x, y, B.e.x]; }, get tieGap() { return tieY() + .02 * TIE.unit - mouthLow(); }, get got() { return got; }, get balls() { return balls.length; }, get flying() { return juggle ? juggle.balls.filter(b => b.y < 60).map(b => ({ x: b.x, y: b.y, r: b.r, head: Math.min(...[-1, 1].map(u => { const [X, Y] = turn(u * S.face.apart * B.e.x, eyeY()); return Math.hypot(b.x - X, b.y - Y) - b.r - B.e.x; })) })) : []; },
    touch(x, y) { if (!held) { held = true; drop(); F.bl.to = F.br.to = .35; F.pr.to = .5; B.nod.v -= 50; } touched = tm; see(() => [x, y]); }, release() { held = false; touched = tm; },
    // out of the show: only his eyes, as on Home; and into it from there, with his eyes already up
    rest() { if (home) return; drop(); clean(); balls = []; ball = null; queue = null; stage = 0; recent = []; F.lk.x = F.nk.x = B.hair.x = 1; home = true; asleep = false; if (!held) { see(null); calm(); } },
    begin() { if (!home) return; dressUp(); home = asleep = false; stage = 0; beats = STAGES[0][2]; start('rest'); }, get home() { return home; }, get rounds() { return rounds; },
    sleep(on) { if (on === asleep) return; asleep = on; if (on) { drop(); calm(); } else { F.lid.to = F.lidR.to = 0; if (!home) { beats = Math.max(beats, 1); } } },
    // from sleep to only his eyes on Home; long: he has really slept
    wake(long) { this.rest(); asleep = false; F.lid.x = F.lidR.x = F.lid.to = F.lidR.to = 1; lent = { mouth: got.mouth, hand: got.hand }; waking = true; touched = -99; held = false; start(long ? 'wakeLong' : 'wakeShort'); }, get waking() { return waking; },
    light(on, now) { dayTo = on ? 1 : 0; if (now) day = dayTo + (on ? -1e-6 : 1e-6); }, glance(x, y) { if (stage === LAST) return; drop(); touched = tm - 1.5; see(() => [x, y]); }, nod() { B.nod.v += 170; blinkAt = tm; },
    showBit(n, i) { goTo(i); drop(); if (i) got[STAGES[i][0]] = 1; start(n); },   // one bit at once, with all he has at that stage
    play(n) { drop(); touched = -99; held = false; start(n); },
    // a part that is switched off leaves at once; one that is switched on comes in by itself, when its turn has been
    changed(k) { if (may(k) || !on(k)) return; if (k === 'hat') { drop(); hat.is = 'head'; start('hatOff'); } else { got[k] = 0; if (k === 'headphones') phones = 'gone'; if (k === 'tie') spin = 0; } },
    settle() { goTo(LAST - 1); drop(); if (may('headphones')) { got.headphones = 1; got.buds = 0; } phones = on('headphones') ? 'on' : 'gone'; still(); see(YOU); beats = 0; }, pause(p) { paused = p; }, get now() { return now; }, get hat() { return hat.is; }, get done() { return !bit; }
  };
};

/* ---- the light ---- */
/* The screen's light while the screensaver plays (Ofir 2026-12-26 08:21, 08:22: "keep the lights on for the rest of the show"). One set of rules for the
   puck and the web app; it draws nothing. Every time counts from the last touch, as in Settings > Screensaver. level: 0 lit, 1 dimmed, 2 off. */
window.LIGHT = T => {   // T: sleep_s, dim_s, off_s in seconds, 0 being never
  const L = { get dims() { return T.dim_s > 0 || T.off_s > 0; }, idle: 0, level: 0, kept: false, dark: 0, offer: false, shows: 0,   // kept: the lights stay on for the rest of the show; without that it dims and goes off at its own seconds, also in the middle of the show (Ofir 2026-12-26 21:19: "goes dark uh, 40"); offer: the arc with the switch is up; dark: how long the screen has been off
    left: 0, wait: 0, up: 0,   // up: how long the show has been on; left: how long the switch stays up; wait: until it shows itself for the first time
    get playing() { return T.sleep_s > 0 && L.idle >= T.sleep_s || L.woken; }, woken: false,
    // a touch: 'wake' is a touch on a dark screen: he wakes up on Home; 'offer' brings the light back and both switches up, and he carries on, however bright it was; 'home', a touch while they are up,
    // ends the show, and so does any touch in its first sure_s (Ofir 2026-12-28 05:19: "in the first 2 seconds, should just cancel the screensaver immediately, regardless of where you tap"); '' is a touch outside the show (Ofir 2026-12-25 11:33: "First tap puts back the light. Second tap stops the screensaver"; 2026-12-26 09:39, of the switch: "it doesn't appear")
    touch() {
      if (L.level === 2) { L.idle = L.level = L.shows = 0; L.kept = L.offer = L.woken = false; L.wait = 0; return 'wake'; }
      const was = L.playing, up = L.offer; L.idle = 0; L.level = 0; L.shows = 0; if (!was) return '';
      L.wait = 0; if (!up && L.dims && L.up >= (T.sure_s || 0)) { L.woken = L.offer = true; L.left = 6; return 'offer'; } L.woken = L.offer = L.kept = false; return 'home';
    },
    // the show begins with the light on, and says so once: the bulb fades in, lit, with a line of what a tap does, and goes again (Ofir 2026-12-27 01:53: "let's have the light on by default when you
    // start the animation, and at some point it should just fade in to show you that the light is on"). wait, stay: seconds
    hello(wait, stay) { L.kept = true; L.wait = wait; L.stay = stay; },
    keep(on) { L.kept = on; L.idle = 0; L.level = 0; L.woken = true; L.left = 6; L.wait = 0; },
    ended() { L.shows++; if (L.kept) { L.kept = false; L.idle = 0; L.woken = true; } },   // the show has come to its end: the usual times again
    sleep(s) { L.wait = 0; L.level = 2; L.dark = s; L.idle = Math.max(L.idle, T.off_s); L.offer = L.kept = false; },   // the page's own button
    play() { L.up = 0; L.idle = 0; L.level = 0; L.woken = true; L.offer = false; L.shows = 0; },
    tick(dt) {
      L.up = L.playing ? L.up + dt : 0; if (L.level < 2) { L.idle += dt; L.dark = 0; } else L.dark += dt; if (L.wait > 0 && (L.wait -= dt) <= 0) { L.offer = true; L.left = L.stay; } if (L.offer && (L.left -= dt) <= 0) L.offer = false;
      const off = T.off_s > 0 && L.idle >= T.off_s, dim = T.dim_s > 0 && L.idle >= T.dim_s;
      L.level = L.kept ? 0 : off || L.level === 2 ? 2 : dim ? 1 : 0;
    } };
  return L;
};
/* The switch over the show: an icon low in the middle (Ofir 2026-12-26 09:42). A bulb: the lights stay on for the rest of the show, and then it is lit:
   the same bulb with five short rays round it (10:13: "when it's selected, the light should be on. And it's the same bulb icon"), and nothing in it since 1.1.450 (15:13).
   Dark mode is in Settings alone (10:48: "the dark mode button shouldn't even be on this"). The icon alone says what is on, with no
   circle behind it (10:16: "there's a double circle there"). Sizes: shared/styles.js picker.show, for where they stand on a screen 360 across, from its middle. */
window.SWITCH = (S, L, isLight = () => false) => {   // isLight: he is on a light page
  const W = S.picker.show, up = { k: 0, v: 0 }, is = { lit: false, to: false, t: 9 };   // up: it is there; is: lit or not, and the seconds since it was pressed
  const go = (s, to, w, z, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * w * w - 2 * z * w * s.v) * dt / 4; s.k += s.v * dt / 4; } };
  function button(x) {   // pressed, it draws in, changes and comes back
    const [dark, light] = S.pair, page = isLight() ? light : dark, ink = isLight() ? dark : light, z = (.6 + .4 * up.k) * W.icon * window.BULB.size(is.t * 1000);   // its lines, twice, first a little wider in the page's color, so that it stands clear of what goes on behind it
    for (const [c, more] of [[page, 2 * W.clear / W.icon], [ink, 0]]) { x.save(); x.translate(0, W.y); x.scale(z, z); x.strokeStyle = c; window.BULB.draw(x, is.lit, W.line / W.icon, more); x.restore(); }
  }
  return {   // L.dims: with no time to dim or go dark, as on the web, the lights have nothing to be kept from: the bulb still says that they are on, but it is no switch
    get much() { return Math.min(1, up.k); },   // how much of it shows, for its words
    step(dt) { go(up, L.offer ? 1 : 0, L.offer && L.idle < 6 ? 20 : 6, L.offer && L.idle < 6 ? .72 : 1, dt); if (L.kept !== is.to) { is.to = L.kept; is.t = 0; } is.t += dt; if (is.t * 1000 >= window.BULB.turn) is.lit = is.to; },
    hit: (x, y) => L.offer && L.dims && Math.abs(y - W.y) <= W.tap && Math.abs(x) <= W.tap ? 'lights' : '',
    draw(x) { if (up.k < .02) return; const a = x.globalAlpha; x.globalAlpha = a * Math.min(1, up.k); button(x); x.globalAlpha = a; },
  };
};

  const got = {}, face = app.CIRCLE_FACE({ on: k => k !== 'hat' && !!got[k], edge: false });   // the hat goes from hand to hand here, so the show draws it itself
  const show = window.SHOW(face, o.may || (() => true), got), light = window.LIGHT(o.times);
  return { show, light, lamp: window.SWITCH(window.SHARED_STYLES, light, () => !!o.day), turn(on) { o.day = on; show.light(on, true); } };   // turn: the page under him changes to light or dark
};
