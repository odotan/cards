// The sign for Home in the bottom arc (the web app's js/circle-home.js, shared/styles.js bottom_arc.home_icon) as two small pictures for the puck: alone in the arc, and under a wheel. Only how much ink each pixel has.
// node tools/home_data.mjs <web app folder> <folder with node_modules/@napi-rs/canvas> > core/home_data.h
import { createRequire } from 'module'; import { join } from 'path';
const [app, mods] = process.argv.slice(2), { createCanvas } = createRequire(mods + '/')('@napi-rs/canvas'); globalThis.window = {}; const need = createRequire(import.meta.url); need(join(app, 'shared/styles.js')); need(join(app, 'js/circle-home.js'));
const I = window.HOME_ICON(window.SHARED_STYLES.bottom_arc.home_icon), out = ["/* Made by tools/home_data.mjs from the web app's js/circle-home.js: the sign for Home in the bottom arc, alone there and under a wheel. */", '#pragma once'], w = [], h = [], y = [];
[0, 1].forEach(k => { const p = I.place(k), W = 2 * Math.ceil(p.w / 2) + 2, H = 2 * Math.ceil(p.h / 2) + 2, c = createCanvas(W, H), x = c.getContext('2d'); x.translate(W / 2, H / 2); x.fillStyle = x.strokeStyle = '#000'; I.draw(x, k); w.push(W); h.push(H); y.push(p.y.toFixed(4) + 'f');
  const a = Array.from(x.getImageData(0, 0, W, H).data).filter((_, i) => i % 4 === 3); out.push(`static const uint8_t home_px_${k}[${W} * ${H}] = {`, Array.from({ length: H }, (_, i) => a.slice(i * W, i * W + W).join(',')).join(',\n'), '};'); });
[['W', w], ['H', h], ['Y', y]].forEach(([n, v]) => v.forEach((q, k) => out.push(`#define HOME_${n}_${k} ${q}`)));
console.log(out.join('\n'));
