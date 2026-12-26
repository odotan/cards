// globe_data.mjs - writes core/globe_table.h, the colors of the globe's surface, with the web app's own js/circle-globe.js, so that both globes have the same color in the same place (main/globe.c).
// Run: node tools/globe_data.mjs /path/to/cards > core/globe_table.h
import fs from 'fs'; import path from 'path'; import crypto from 'crypto'; import vm from 'vm';
const T = 128, src = fs.readFileSync(path.join(process.argv[2], 'js', 'circle-globe.js'), 'utf8'), end = src.indexOf('/* The globe on its page');   // the first part: the colors alone
if (end < 0) throw new Error('js/circle-globe.js has no "The globe on its page"');
const window = {}; vm.runInNewContext(src.slice(0, end), { window }); const { px } = window.GLOBE.table(T), o = [], up = (v, most) => Math.round(v * most / 255);
o.push("/* globe_table.h - made by tools/globe_data.mjs with the app's js/circle-globe.js. Do not edit by hand. */", `/* SHA-256 of the part of js/circle-globe.js that made it: ${crypto.createHash('sha256').update(src.slice(0, end)).digest('hex')} */`, '#pragma once', '#include <stdint.h>', `#define GLOBE_T ${T}`,
  '/* red, green, blue and the gray each goes to, red lowest: 0 to 248, green 0 to 252 */', 'static const uint32_t GLOBE_TABLE[GLOBE_T * GLOBE_T] = {');
for (let i = 0; i < T * T; i += 16) o.push(Array.from({ length: 16 }, (q, k) => { const p = (i + k) * 4; return '0x' + ((up(px[p + 3], 248) << 24 | up(px[p + 2], 248) << 16 | up(px[p + 1], 252) << 8 | up(px[p], 248)) >>> 0).toString(16).toUpperCase(); }).join(',') + ',');
o.push('};');
const list = (type, name, of, n, f) => { o.push(`static const ${type} ${name}${of} = {`); for (let i = 0; i < n; i += 32) o.push(Array.from({ length: Math.min(32, n - i) }, (q, k) => f(i + k)).join(',') + ','); o.push('};'); };
o.push('/* how near a point of a globe is, by how far out it is squared, both 1 at most: 4096 for 1. In the chip\'s program and not worked out at the start, since the inside memory is short */'); list('uint16_t', 'GLOBE_DEPTH', '[1025]', 1025, i => Math.round(Math.sqrt(1 - i / 1024) * 4096));
o.push('/* 65535 / sum, for sums of 1 to 1.75 */'); list('uint16_t', 'GLOBE_ONE_OVER', '[769]', 769, i => Math.round(65535 / (1 + (i + .5) / 1024)));
const dot = (x, y) => { let v = 0; for (let k = 0; k < 3; k++) { const p = x >> k & 1, q = y >> k & 1; v = v << 2 | (q ? (p ? 1 : 3) : (p ? 2 : 0)); } return v; };
o.push('/* the pattern of dots that makes more shades out of the few the screen has, 0 to 63 */', 'static const uint8_t GLOBE_DOTS[8][8] = { ' + Array.from({ length: 8 }, (q, y) => '{ ' + Array.from({ length: 8 }, (q, x) => dot(x, y)).join(', ') + ' }').join(', ') + ' };');
console.log(o.join('\n'));
