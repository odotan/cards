/* node show_test.mjs [steps]: the web app's own js/circle-show.js and main/show.c play the same rounds with the same chance, and every number is compared at every step (60 a second); then what he is
   drawn with. show.c is built three times: as it is, with doubles in place of floats (then nothing but its moves can differ), and as it is with every check of the compiler on. */
import fs from 'fs'; import vm from 'vm'; import { execFileSync as run } from 'child_process'; import { fileURLToPath } from 'url';
const here = fileURLToPath(new URL('.', import.meta.url)), fw = here + '../../../', app = here + '../../../../phrase-to-seed/', T = '/tmp/show/', STEPS = +process.argv[2] || 30000, N = 200, STEP = .0167, read = f => fs.readFileSync(f, 'utf8');
fs.mkdirSync(T + 'dbl', { recursive: true });
/* sine, cosine, angle and distance as plain arithmetic, the same in both: two libraries differ in the last digit, and marbles that bounce make a billion times as much of it in ten seconds */
const SAME_C = `#include <math.h>
static double same_sin(double x) { x -= 6.283185307179586 * floor(x / 6.283185307179586 + .5); const double q = x * x; double s = 1; for (int k = 29; k > 1; k -= 2) s = 1 - s * q / (k * (k - 1)); return s * x; }
static double same_cos(double x) { x -= 6.283185307179586 * floor(x / 6.283185307179586 + .5); const double q = x * x; double s = 1; for (int k = 30; k > 1; k -= 2) s = 1 - s * q / (k * (k - 1)); return s; }
static double same_hypot(double a, double b) { return sqrt(a * a + b * b); }
static double same_atan2(double y, double x) { double lo = -3.141592653589793, hi = 3.141592653589793; if (y < 0) hi = 0; else lo = 0; for (int i = 0; i < 60; i++) { const double m = (lo + hi) / 2; if (((y < 0 ? -1 : 1) * (same_cos(m) * y - same_sin(m) * x) > 0) == (y >= 0)) lo = m; else hi = m; } return (lo + hi) / 2; }
#define sin same_sin
#define cos same_cos
#define hypot same_hypot
#define atan2 same_atan2
`;
/* the C */
const dbl = s => s.replace(/\bfloat\b/g, 'double').replace(/\b(\d+\.?\d*(?:e-?\d+)?|\.\d+)f\b/g, '$1').replace(/\b(sin|cos|sqrt|fabs|floor|ceil|round|hypot|atan2|fmod)f\b/g, '$1');
for (const f of ['main/show.c', 'main/show.h', 'main/him.h', 'core/styles_defaults.h']) fs.writeFileSync(T + 'dbl/' + f.split('/')[1], dbl(read(fw + f))); fs.writeFileSync(T + 'dbl/moves.c', SAME_C + dbl(read(here + 'moves.c')));
const SEAT = read(fw + 'main/him.c').match(/^float him_seat\(.*$/m)[0] + '\n'; fs.writeFileSync(T + 'seat.h', SEAT); fs.writeFileSync(T + 'dbl/seat.h', dbl(SEAT));
const PARTS = ['', 'brow', 'mouth', 'lash', 'nose', 'hair', 'hand', 'tie', 'buds', 'hat', 'headphones'], bits = (...k) => k.reduce((s, p) => s | 1 << PARTS.indexOf(p), 0), ALL = bits(...PARTS.slice(1));   // as P_... in show.c
const cc = (out, src, inc, c, ...more) => run('gcc', ['-std=gnu11', '-O2', '-Wall', '-Wextra', '-Wno-misleading-indentation', ...more, '-I' + inc, '-I' + T, '-I' + here, '-I' + fw + 'main', '-I' + fw + 'core', `-DSHOW_C="${c}"`, src, '-lm', '-o', T + out], { stdio: 'inherit' });
cc('flt', here + 'moves.c', here, fw + 'main/show.c'); cc('dbl/run', T + 'dbl/moves.c', T + 'dbl', T + 'dbl/show.c'); cc('san', here + 'moves.c', here, fw + 'main/show.c', '-g', '-fsanitize=address,undefined', '-fno-sanitize-recover=all');
run('gcc', ['-std=gnu11', '-Wall', '-Wextra', '-Wno-misleading-indentation', '-Wdouble-promotion', '-Wvla', '-Werror', '-c', '-I' + here, '-I' + fw + 'main', '-I' + fw + 'core', fw + 'main/show.c', '-o', T + 'show.o'], { stdio: 'inherit' });
/* the JS, with a shared chance, one shuffle and one clock */
let src = read(app + 'js/circle-show.js'); const swap = (a, b) => { if (!src.includes(a)) throw Error('not in circle-show.js any more: ' + a); src = src.replace(a, () => b); };
swap('[...MARBLES].sort(() => Math.random() - .5)', '(a => { for (let i = a.length - 1; i > 0; i--) { const j = Math.floor(Math.random() * (i + 1)); [a[i], a[j]] = [a[j], a[i]]; } return a; })([...MARBLES])');
swap('function start(n) {', 'function start(n) { if (tm >= 60) { const t = tm; tm = 0; lipsAt -= t; wanderAt -= t; blinkAt -= t; sylAt = Math.max(sylAt - t, -99); touched = -99; pulse = pulse.map(p => Math.max(p - t, -99)); }');
swap('    // out of the app\'s screen and back', `    probe() { const r = [], out = v => r.push(+v), skip = n => { while (n--) r.push(0); }; out(ACTS.indexOf(now)); out(stage); out(rounds); out(PARTS.reduce((s, k, i) => s | (got[k] ? 1 << i : 0), 0)); out(['gone', 'hand', 'head', 'air'].indexOf(hat.is)); out(['gone', 'hand', 'on'].indexOf(phones));
      out(balls.length); out(!!ball); out(!!bubble); out(!!juggle); out(day); out(tm); out(twirl % Math.PI); for (const k of ['lid', 'lidR', 'px', 'py', 'pr', 'tilt', 'mx', 'wave', 'bl', 'br', 'mw', 'mc', 'mo', 'lk', 'nk']) { out(F[k].x); out(F[k].v); out(F[k].to); } for (const k in B) { out(B[k].x); out(B[k].v); out(B[k].to); }
      for (const H of [R, L]) for (const k of ['x', 'y', 'r', 'curl', 'point', 'k']) out(H[k].x); if (hat.is !== 'gone') { out(hat.x); out(hat.y); out(hat.r); } else skip(3); if (ball) { out(ball.x); out(ball.y); } else skip(2); out(bubble ? bubble.r : 0); for (let j = 0; j < 20; j++) if (balls[j]) { out(balls[j].x); out(balls[j].y); } else skip(2); return r; },
    // out of the app's screen and back`);
swap('let outfit = -1;', ''); src = src.replaceAll('outfit', 'globalThis.OUTFIT');   // which look his next show has goes on from show to show: every run here begins with the first, as show.c does
src = src.replace('const window = {', 'const ACTS = globalThis.ACTS, PARTS = globalThis.PARTS; const window = {').replace('CIRCLE_FACE({', 'TEST_FACE({').replace("o.may || (() => true), got)", 'globalThis.MAY, got)');
const enumOf = read(fw + 'main/show.c').match(/enum \{ (RISE[^}]*)\}/)[1].split(/,\s*/).map(s => s.trim().toLowerCase()).slice(0, -1), other = { brows_in: 'browsIn', mouth_in: 'mouthIn', lash_in: 'lashIn', nose_in: 'noseIn', hair_in: 'hairIn', buds_in: 'budsIn', hands_in: 'handsIn', tie_in: 'tieIn', hat_on: 'hatOn', phones_on: 'phonesOn', wake_short: 'wakeShort', wake_long: 'wakeLong' }, ACTS = enumOf.map(n => other[n] || n);
let seed = 0; const chance = () => { seed = seed + 0x6D2B79F5 | 0; let t = Math.imul(seed ^ seed >>> 15, 1 | seed); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 8) / 16777216; };
const w = { console, ACTS, PARTS, document: { createElement: () => ({ getContext: () => ({}) }) } }; w.window = w; const ctx = vm.createContext(w); const J = vm.runInContext('Math', ctx), row = (x, k, end) => { const q = x * x; let s = 1; for (; k > 1; k -= 2) s = 1 - s * q / (k * (k - 1)); return end ? s * x : s; }, turned = x => x - 6.283185307179586 * Math.floor(x / 6.283185307179586 + .5);
J.random = chance; J.sin = x => row(turned(x), 29, true); J.cos = x => row(turned(x), 30, false); J.hypot = (a, b) => Math.sqrt(a * a + b * b); J.atan2 = (y, x) => { let lo = -Math.PI, hi = Math.PI; if (y < 0) hi = 0; else lo = 0; for (let i = 0; i < 60; i++) { const m = (lo + hi) / 2; if ((y < 0 ? -1 : 1) * (J.cos(m) * y - J.sin(m) * x) > 0 === (y >= 0)) lo = m; else hi = m; } return (lo + hi) / 2; };
for (const f of ['shared/styles.js', 'shared/menu.js', 'js/circle-dome.js', 'js/circle-bulb.js', 'js/circle-face.js']) vm.runInContext(read(app + f), ctx);
/* a canvas that writes down what it is told, as him.h's pencil: curves as the points show.c makes of them */
let shapes = []; const at = (m, x, y) => [m[0] * x + m[2] * y + m[4], m[1] * x + m[3] * y + m[5]], mask = h => ['brow', 'lash', 'nose', 'mouth'].reduce((s, k, i) => s | (h[k] ? 1 << i : 0), 0);
class pen {
  constructor() { this.m = [1, 0, 0, 1, 0, 0]; this.s = []; this.globalAlpha = 1; } mul(a, b, c, d, x, y) { const m = this.m; this.m = [m[0] * a + m[2] * b, m[1] * a + m[3] * b, m[0] * c + m[2] * d, m[1] * c + m[3] * d, m[0] * x + m[2] * y + m[4], m[1] * x + m[3] * y + m[5]]; }
  save() { this.s.push([this.m, this.fillStyle, this.strokeStyle, this.lineWidth, this.globalAlpha]); } restore() { [this.m, this.fillStyle, this.strokeStyle, this.lineWidth, this.globalAlpha] = this.s.pop(); } setTransform(...m) { this.m = m; } translate(x, y) { this.mul(1, 0, 0, 1, x, y); } rotate(a) { this.mul(Math.cos(a), Math.sin(a), -Math.sin(a), Math.cos(a), 0, 0); } scale(x, y) { this.mul(x, 0, 0, y, 0, 0); }
  clearRect() {} fillRect() {} clip() {} beginPath() { this.p = []; this.disc = null; } moveTo(x, y) { this.p.push([[x, y]]); } lineTo(x, y) { this.p.at(-1).push([x, y]); } closePath() { this.p.at(-1).push(this.p.at(-1)[0]); this.shut = true; }
  bezierCurveTo(a, b, c, d, e, f) { const q = this.p.at(-1), [x, y] = q.at(-1), n = w.CURVE; for (let i = 1; i <= n; i++) { const t = i / n, u = 1 - t; q.push([u ** 3 * x + 3 * u * u * t * a + 3 * u * t * t * c + t ** 3 * e, u ** 3 * y + 3 * u * u * t * b + 3 * u * t * t * d + t ** 3 * f]); } }
  quadraticCurveTo(a, b, e, f) { const q = this.p.at(-1), [x, y] = q.at(-1); for (let i = 1; i <= 12; i++) { const t = i / 12, u = 1 - t; q.push([u * u * x + 2 * u * t * a + t * t * e, u * u * y + 2 * u * t * b + t * t * f]); } }
  arc(x, y, r, a, b) { if (!this.p.length && b - a > 6.28) { this.disc = [x, y, r]; if (!w.LAMP) return; } const n = w.LAMP ? b - a > 6.28 ? 32 : r === 7 ? 13 : 16 : 0; if (!this.p.length) this.p.push([]); for (let i = r === 7 ? 1 : 0; i <= n; i++) this.p.at(-1).push([x + r * Math.cos((w.LAMP && n === 32 ? -Math.PI / 2 : a) + (b - a) * i / n), y + r * Math.sin((w.LAMP && n === 32 ? -Math.PI / 2 : a) + (b - a) * i / n)]); }
  out(what, c, lw) { const k = Math.sqrt(Math.abs(this.m[0] * this.m[3] - this.m[1] * this.m[2])), col = w.COLOUR(c); if (this.disc && !w.LAMP) { const [x, y, r] = this.disc; shapes.push(['disc', col, r * k, this.globalAlpha, ...at(this.m, x, y)]); return; } for (let q of this.p) { if (what === 'fill' && w.LAMP && q.length > 1 && q.at(-1) === q[0]) q = q.slice(0, -1); shapes.push([what, col, lw * k, this.globalAlpha, ...q.flatMap(p => at(this.m, ...p))]); } }
  fill() { this.out('fill', this.fillStyle, 0); } stroke() { this.out('line', this.strokeStyle, this.lineWidth); }
}
w.CURVE = 12; const POSE = 'lid lidR px py pr tilt mx wave tm bl br mw mc mo lk nk'.split(' ');
w.TEST_FACE = o => { const f = w.CIRCLE_FACE(o); return { ...f, draw: (x, cx, cy, e, p, h) => shapes.push(['face', mask(h), 0, ...x.m, cx, cy, e, ...POSE.map(k => p[k])]), dress: (x, cx, y, c, on, i, d, b, ey, e, h, raise = 0, grow = 1) => shapes.push(['dress', on.reduce((s, k) => s | { tie: 1, headphones: 2, hat: 4, hair: 8, buds: 16, under_hat: 32, beside_hat: 64 }[k], 0), mask(h), ...x.m, cx, y, c, ey, e, on.includes('hair') ? raise : 0, grow]) }; };   // raise: nothing but his hair and a hat on it goes by it
vm.runInContext(src, ctx); const names = ['Glacier', 'Burgundy', 'Lavender', 'Sage', 'Citrus'], pairs = w.SHARED_MENU.palette.pairs, PAIR = ['#1c2840', '#c8d3ea'];
w.COLOUR = c => c === PAIR[1] ? -1 : c === PAIR[0] ? -2 : names.findIndex(n => pairs[n][0] === c) + 1 || 99;
function web(parts, sd, steps, ev, draw) {
  w.OUTFIT = -1; seed = sd; shapes = []; w.MAY = k => PARTS.indexOf(k) < 0 || !!(parts >> PARTS.indexOf(k) & 1); const { show } = w.CIRCLE_SHOW({ pair: PAIR, fall_s: .5, times: { sleep_s: 0, dim_s: 0, off_s: 0 }}); let lit = false; const out = new Float64Array(steps * N), seen = new Set(), x = new pen(); show.rest(); show.begin();
  for (let i = 1; i <= steps; i++) {
    if (ev && i % 350 === 0) { const n = i / 350, j = Math.floor(n / 13) * 5; [null, () => show.glance(80, -60), () => show.nod(), () => show.sleep(true), () => show.sleep(false), () => show.wake(false), () => show.begin(), () => show.goTo(j % 10), () => show.light(lit = !lit, false), () => show.goTo(1 + (j + 3) % 9), () => show.glance(-50, 40), () => show.wake(true), () => show.begin()][n % 13]?.(); }
    show.step(STEP); seen.add(show.now); out.set(show.probe(), (i - 1) * N); if (draw && i % 97 === 0) { shapes.push(['at', i]); show.draw(x, 360, i % 2 ? { place: { x: 20, y: -30, k: .8 } } : {}); }
  }
  return { out, seen, rounds: show.rounds };
}
const label = ['act', 'stage', 'rounds', 'has', 'hat is', 'phones', 'balls', 'ball', 'bubble', 'juggles', 'day', 'tm', 'twirl']; for (const k of ['lid', 'lidR', 'px', 'py', 'pr', 'tilt', 'mx', 'wave', 'bl', 'br', 'mw', 'mc', 'mo', 'lk', 'nk', 'e', 'eye', 'neck', 'tie', 'oy', 'nod', 'lean', 'low', 'ox', 'shake', 'tx', 'ty', 'flap', 'turn', 'hair']) label.push(k, k + '.v', k + '.to'); for (const h of 'RL') for (const k of ['x', 'y', 'r', 'curl', 'point', 'k']) label.push(h + '.' + k); label.push('hat.x', 'hat.y', 'hat.r', 'ball.x', 'ball.y', 'bubble.r'); while (label.length < N) label.push('marble' + (label.length - 121 >> 1));
const load = f => new Float64Array(new Uint8Array(fs.readFileSync(f)).buffer), sets = { 'all parts': ALL, 'eyes and hand': bits('hand'), 'no hat': ALL - bits('hat'), 'no headphones': ALL - bits('headphones'), 'no mouth': ALL - bits('mouth'), 'no nose, no brows': ALL - bits('nose', 'brow'), 'no hair, no ear buds': ALL - bits('hair', 'buds') }, everything = new Set(); let bad = 0;
const far = (a, b, steps, most) => { let worst = 0, where = '', till = 0; for (let i = 0; i < steps; i++) { till = worst; for (let k = 0; k < N; k++) { let d = Math.abs(a[i * N + k] - b[i * N + k]); if (label[k] === 'twirl') d = Math.min(d, Math.abs(d - Math.PI)); if (label[k].endsWith('.v')) d /= 60; if (d > worst || d !== d) { worst = d; where = `${label[k]} at step ${i + 1} in ${ACTS[a[i * N]]}`; } } if (worst > most) return { worst, where, first: i + 1, till }; } return { worst, where }; };
const same = (p, q) => p && q && p.length === q.length && p.every((v, i) => typeof v === 'string' ? v === q[i] : Math.abs(v - q[i]) <= .002 + 1e-4 * Math.abs(v));
for (const [name, parts] of Object.entries(sets)) for (const [sd, ev] of [[1, 0], [77, 0], [2026, 1]]) {
  const a = web(parts, sd, STEPS, ev, true), said = shapes; for (const n of a.seen) everything.add(n); const args = [T + 'c.bin', parts, sd, STEPS, ev].map(String);
  run(T + 'dbl/run', [...args, T + 'shapes.txt']); const d = far(a.out, load(T + 'c.bin'), STEPS, 1e-3); run(T + 'flt', args); const f = far(a.out, load(T + 'c.bin'), STEPS, .5); if (d.first) bad++;
  const drawn = read(T + 'shapes.txt').trim().split('\n').map(l => l.split(' ').map((q, i) => i ? +q : q)); let off = 0, first = '';
  if (!ev) { if (drawn.length !== said.length) { off++; first = `${said.length} and ${drawn.length} shapes`; } for (let i = 0; i < said.length; i++) if (!same(said[i], drawn[i])) { off++; first ||= JSON.stringify([said[i], drawn[i]]).slice(0, 700); } } if (off) bad++;
  console.log(`${name}, seed ${sd}${ev ? ', touched and woken' : ''}: ${a.rounds} rounds; doubles ${d.first ? 'DIFFER ' : 'the same, at most '}${d.worst.toExponential(1)} (${d.where}); floats ${f.first ? `within ${f.till.toExponential(1)} until something begins a step sooner or later, at step ` + f.first : 'at most ' + f.worst.toExponential(1)} (${f.where})${ev ? '' : `; ${said.length} shapes, ${off} different ${first}`}`);
}
/* the light and its switch; not with both times 0: the web app has no switch then, and the puck still has dark mode to show */
const SWITCH_Y = w.SHARED_STYLES.picker.show.y;
w.LAMP = true; w.CURVE = 8; for (const [dim, off] of [[60, 120], [0, 90], [30, 0]]) {
  shapes = []; const o = { pair: PAIR, fall_s: .5, times: { sleep_s: 20, dim_s: dim, off_s: off } }; w.MAY = () => true; const { light: l, lamp } = w.CIRCLE_SHOW(o), x = new pen(), S = 700; x.translate(180, 180);
  for (let i = 1; i <= S * 60; i++) {
    l.tick(.0167); if (i % 1900 === 0) l.ended(); let t = -1, s = -1; if (i % 1000 === 0 || i % 1310 === 0 || i % 9000 === 30) t = ['', 'wake', 'offer', 'home'].indexOf(l.touch());
    if (i % 1000 === 100) { s = +!!(lamp.hit(4, i % 3000 === 100 ? SWITCH_Y - 60 : SWITCH_Y + 5)); if (s === 1) { l.keep(!l.kept); l.offer = true; } } if (i % 20000 === 0) { l.play(); l.hello(2.2, 5); }
    lamp.step(.0167); shapes.push(['light', l.level, +l.kept, +l.offer, +l.woken, l.shows, +l.playing, t, s, l.idle, l.dark]); if (i % 13 === 0) lamp.draw(x);
  }
  run(T + 'dbl/run', [T + 'lamp.txt', S, dim, off].map(String)); const c = read(T + 'lamp.txt').trim().split('\n').map(l => l.split(' ').map((q, i) => i ? +q : q)), i = shapes.findIndex((p, k) => !same(p, c[k])); if (i >= 0 || c.length !== shapes.length) bad++;
  console.log(`light, dims after ${dim}, off after ${off}: ${shapes.length} lines, ` + (i < 0 ? 'the same' : `DIFFERENT at ${i}: ${JSON.stringify([shapes[i], c[i]]).slice(0, 600)}`));
}
const never = ACTS.filter(n => !everything.has(n)); if (never.length) console.log('never played: ' + never.join(' '));
const rounds = run(T + 'san', [T + 'c.bin', ALL, 5, 220000, 0].map(String)) && load(T + 'c.bin')[(220000 - 1) * N + 2]; for (const [p, ev] of [[bits('hand'), 1], [ALL, 1], [ALL - bits('hat'), 1]]) run(T + 'san', [T + 'c.bin', p, 9, 60000, ev, T + 'shapes.txt'].map(String));
console.log(`with every check on: ${rounds} rounds and three with touches, clean`); process.exit(bad ? 1 : 0);
