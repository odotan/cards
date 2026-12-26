// The bulb of the web app (js/circle-bulb.js, shared/styles.js mode_icon) as two small pictures for the puck, lit and not: only how much ink each pixel has, tinted on the screen.
// node tools/bulb_data.mjs <web app folder> <folder with node_modules/@napi-rs/canvas> > core/bulb_data.h
import { createRequire } from 'module'; import { join } from 'path';
const [app, mods] = process.argv.slice(2), { createCanvas } = createRequire(mods + '/')('@napi-rs/canvas'); globalThis.window = {}; const need = createRequire(import.meta.url); need(join(app, 'shared/styles.js')); need(join(app, 'js/circle-bulb.js'));
const M = window.SHARED_STYLES.mode_icon, B = window.BULB, S = 26; if (M.is !== 'bulb') throw new Error('mode_icon.is is not the bulb');
const pic = lit => { const c = createCanvas(S, S), x = c.getContext('2d'); x.translate(S / 2, S / 2 + 1); x.scale(M.bulb.size * 1.08, M.bulb.size * 1.08); x.strokeStyle = '#000'; B.draw(x, lit, M.bulb.line); return Array.from(x.getImageData(0, 0, S, S).data).filter((_, i) => i % 4 === 3); };
const rows = a => Array.from({ length: S }, (_, r) => a.slice(r * S, r * S + S).join(',')).join(',\n');
console.log(`/* Made by tools/bulb_data.mjs from the web app's js/circle-bulb.js. The bulb: lit in light mode. */
#pragma once
#define BULB_PX ${S}
#define BULB_IN_MS ${B.turn}   /* after a press it draws in this long, then changes, */
#define BULB_OUT_MS ${B.all - B.turn}   /* and comes back this long */
#define BULB_SMALL ${B.size(B.turn - .01).toFixed(2)}f
static const uint8_t bulb_px[2][BULB_PX * BULB_PX] = { {
${rows(pic(false))} }, {
${rows(pic(true))} } };`);
