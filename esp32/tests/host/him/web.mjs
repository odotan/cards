/* node web.mjs poses.txt out.rgb: the web app's own js/circle-face.js draws them (@napi-rs/canvas from NODE_PATH's folder, third argument) */
import fs from 'fs'; import vm from 'vm'; import { createRequire } from 'module';
const { createCanvas } = createRequire(process.argv[4] + '/')('@napi-rs/canvas'), root = new URL('../../../../phrase-to-seed/', import.meta.url), w = { Math, console, document: { createElement: () => createCanvas(8, 8) } }; w.window = w; const ctx = vm.createContext(w);
for (const f of ['shared/styles.js', 'js/circle-dome.js', 'js/circle-face.js']) vm.runInContext(fs.readFileSync(new URL(f, root), 'utf8'), ctx);
let on = new Set(), edge = false; const FACE = w.CIRCLE_FACE({ on: k => on.has(k), get edge() { return edge; } }), keys = 'lid lidR px py pr tilt mx wave tm bl br mw mc mo lk nk'.split(' ');
const five = h => { const v = parseInt(h, 16), a = v >> 19 & 31, b = v >> 10 & 63, c = v >> 3 & 31; return '#' + [a << 3 | a >> 2, b << 2 | b >> 4, c << 3 | c >> 2].map(q => q.toString(16).padStart(2, '0')).join(''); }, all = [];
for (const line of fs.readFileSync(process.argv[2], 'utf8').trim().split('\n')) {
  const [, i, p, face, wear, ed, cx, ey, e, turn, alpha, ...q] = line.split(' '), n = +face, m = +wear, h = { brow: !!(n & 1), lash: !!(n & 2), nose: !!(n & 4), mouth: !!(n & 8) }, wears = ['tie', 'headphones', 'hat'].filter((_, k) => m >> k & 1), pose = Object.fromEntries(keys.map((k, j) => [k, +q[j]])), ink = five(i), page = five(p);
  on = new Set(wears); edge = +ed > 0; const draw = x => { x.translate(+cx, +ey); x.rotate(+turn); x.translate(-cx, -ey); if (m) FACE.dressed(x, +cx, +ey, +e, wears, ink, page, page, h, pose); FACE.draw(x, +cx, +ey, +e, pose, h, ink, page, page); };
  const c = createCanvas(360, 360), x = c.getContext('2d'); x.fillStyle = page; x.fillRect(0, 0, 360, 360); x.globalAlpha = +alpha; draw(x);
  const d = x.getImageData(0, 0, 360, 360).data, o = Buffer.alloc(360 * 360 * 3); for (let j = 0, k = 0; j < d.length; j += 4) { o[k++] = d[j]; o[k++] = d[j + 1]; o[k++] = d[j + 2]; } all.push(o);
}
fs.writeFileSync(process.argv[3], Buffer.concat(all));
