// sign_icons.mjs - writes core/sign_icons.h: the signs of the app's shared/styles.js sign_icons as lines from point to point, on a square of 24 times ten.
// Run: node tools/sign_icons.mjs /path/to/cards > core/sign_icons.h
import { createRequire } from 'module'; import { join, resolve } from 'path'; globalThis.window = {}; createRequire(import.meta.url)(resolve(join(process.argv[2], 'shared/styles.js')));
const I = window.SHARED_STYLES.sign_icons, names = Object.keys(I).filter(n => n !== 'note'), NEED = { M: 2, L: 2, H: 1, V: 1, A: 7, Z: 0 };
function arc(x0, y0, rx, ry, turn, large, sweep, x, y) {     // the end points as a middle and two angles, as in the SVG standard, for an arc that isn't turned
  if (turn) throw new Error('an arc that is turned'); const dx = (x0 - x) / 2, dy = (y0 - y) / 2, l = dx * dx / (rx * rx) + dy * dy / (ry * ry), s = Math.max(1, Math.sqrt(l)); rx *= s; ry *= s;
  const n = Math.max(0, (rx * rx * ry * ry - rx * rx * dy * dy - ry * ry * dx * dx) / (rx * rx * dy * dy + ry * ry * dx * dx)), f = (large === sweep ? -1 : 1) * Math.sqrt(n), a = f * rx * dy / ry, b = -f * ry * dx / rx, cx = a + (x0 + x) / 2, cy = b + (y0 + y) / 2;
  const t0 = Math.atan2((dy - b) / ry, (dx - a) / rx); let d = Math.atan2((-dy - b) / ry, (-dx - a) / rx) - t0; if (sweep && d < 0) d += 2 * Math.PI; if (!sweep && d > 0) d -= 2 * Math.PI;
  const m = Math.max(2, Math.ceil(Math.abs(d) * Math.max(rx, ry) / 1.6)); return Array.from({ length: m }, (_, i) => [cx + rx * Math.cos(t0 + d * (i + 1) / m), cy + ry * Math.sin(t0 + d * (i + 1) / m)]);
}
function lines(path) {
  const T = path.match(/[a-zA-Z]|-?\d*\.?\d+/g), out = []; let i = 0, c = '', x = 0, y = 0, now = null;
  while (i < T.length) {
    if (/[a-zA-Z]/.test(T[i])) c = T[i++]; const C = c.toUpperCase(), rel = c !== C, n = NEED[C]; if (n === undefined) throw new Error('a path with ' + c); const v = T.slice(i, i + n).map(Number); i += n;
    if (C === 'Z') { now.push(now[0]); [x, y] = now[0]; continue; } const X = rel ? x : 0, Y = rel ? y : 0, from = [x, y];
    if (C === 'H') x = X + v[0]; else if (C === 'V') y = Y + v[0]; else { x = X + v[n - 2]; y = Y + v[n - 1]; }
    if (C === 'M') { out.push(now = [[x, y]]); c = rel ? 'l' : 'L'; } else if (C === 'A') now.push(...arc(...from, v[0], v[1], v[2], v[3], v[4], x, y)); else now.push([x, y]);
  } return out;
}
const U = names.map(n => n.toUpperCase()), pts = names.map(n => lines(I[n]).flatMap(l => [...l.flat().map(v => Math.round(v * 10)), 255]).concat(255));
for (const [i, p] of pts.entries()) if (p.some(v => v < 0 || v > 255)) throw new Error(names[i] + ' goes outside');
console.log(`/* Made by tools/sign_icons.mjs from the app's shared/styles.js sign_icons. Each sign: points x, y on a square of 24, times ten; 255 ends a line, and a second one the sign */
#pragma once
#include <stdint.h>
typedef enum { SIGN_NONE, ${U.map(n => 'SIGN_' + n).join(', ')} } sign_icon;
${pts.map((p, i) => `static const uint8_t SIGN_${U[i]}_AT[] = { ${p.join(', ')} };`).join('\n')}
static const uint8_t *const SIGN_AT[] = { 0, ${U.map(n => 'SIGN_' + n + '_AT').join(', ')} };`);
