// The rows of the puck (main/rows.c) against the web app's (js/circle-rows.js): the same breaks for the same words. node tests/host/rows/rows_test.mjs
import { execFileSync } from 'child_process'; import { writeFileSync, mkdtempSync } from 'fs'; import { tmpdir } from 'os'; import { dirname, join } from 'path'; import { fileURLToPath } from 'url'; import { createRequire } from 'module';
const P = join(dirname(fileURLToPath(import.meta.url)), '../../..'), A = join(P, '../phrase-to-seed'), T = mkdtempSync(join(tmpdir(), 'rows-')); globalThis.window = {}; const need = createRequire(import.meta.url); need(join(A, 'shared/styles.js')); need(join(A, 'js/circle-rows.js'));
writeFileSync(join(T, 't.c'), `#include "rows.c"
#include <stdio.h>
int main(void) { int n; rows_at o = { 0 }; float space, w[99]; while (scanf("%d %f %f %f %f %f %f", &n, &space, &o.y, &o.lh, &o.R, &o.high, &o.most) == 7) { for (int i = 0; i < n; i++) scanf("%f", w + i); uint8_t out[ROWS_MAX]; const int r = rows_fit(w, n, space, &o, out); for (int i = 0; i < r; i++) printf("%d ", out[i]); printf("\\n"); } }`);
execFileSync('gcc', ['-O2', '-I' + join(P, 'main'), '-I' + join(P, 'core'), join(T, 't.c'), '-lm', '-o', join(T, 't')]);
let seed = 7; const rnd = (a, b) => { seed = (seed * 1103515245 + 12345) % 2147483648; return a + seed / 2147483648 * (b - a); }, C = [];
for (let i = 0; i < 4000; i++) { const n = 1 + Math.floor(rnd(0, 30)); C.push({ w: Array.from({ length: n }, () => Math.round(rnd(8, 90))), space: 4, o: { y: Math.round(rnd(-140, 100)), lh: Math.round(rnd(14, 24)), R: 180, high: 6, most: Math.round(rnd(120, 280)) } }); }
const out = execFileSync(join(T, 't'), { input: C.map(c => [c.w.length, c.space, c.o.y, c.o.lh, c.o.R, c.o.high, c.o.most, ...c.w].join(' ')).join('\n') }).toString().trim().split('\n'); let bad = 0, none = 0;
C.forEach((c, i) => { const a = window.CIRCLE_ROWS.fit(c.w, c.space, c.o), b = out[i].trim().split(' ').map(Number); if (a.length > 23) return none++; if (a.join() !== b.join()) { if (!bad++) console.log(JSON.stringify(c), a.join(), b.join()); } });
console.log(`${C.length} texts, ${bad} broken differently`); process.exit(bad ? 1 : 0);
