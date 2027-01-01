// tour_data.mjs - writes core/tour_data.h from the app's shared/tour.js: the guide What is Jonemo?, its pictures, scenes and page to read. main/tour.c draws them.
// Run: node tools/tour_data.mjs /path/to/phrase-to-seed > core/tour_data.h
import fs from 'fs'; import crypto from 'crypto';
const src = fs.readFileSync(process.argv[2] + '/shared/tour.js', 'utf8'), m = src.match(/\/\* SHARED-TOUR-JSON \*\/\s*window\.SHARED_TOUR\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-TOUR-JSON \*\//); if (!m) throw new Error('no SHARED-TOUR-JSON block');
const T = JSON.parse(m[1]), N = [], f = v => { const t = String(Math.round(v * 1000) / 1000); return (/[.e]/.test(t) ? t : t + '.0') + 'f'; }, q = s => { if (/[^\x20-\x7e]/.test(s)) throw new Error('a letter the fonts lack: ' + s); return JSON.stringify(s); };
const nums = l => { const at = N.length; N.push(...l); return at; }, shapes = [], pics = [], names = Object.keys(T.pics), items = [], scenes = [], KINDS = 'clbaq', FONTS = [14, 16, 18, 20, 22, 24, 28];
for (const [name, list] of Object.entries(T.pics)) {   // reach: how far from its middle a picture goes, for what has to be drawn again when it moves
  const first = shapes.length; let reach = 0; const far = (...v) => { reach = Math.max(reach, ...v.map(Math.abs)); };
  for (const s of list) { const k = s[0], kind = KINDS.indexOf(k); if (kind < 0) throw new Error(name + ': ' + k);
    if (k === 'c') { far(Math.abs(s[1]) + s[3], Math.abs(s[2]) + s[3]); shapes.push([kind, s[4], nums(s.slice(1, 4)), 3]); } else if (k === 'l') { s.slice(3).forEach(v => far(Math.abs(v) + s[1])); shapes.push([kind, s[2], nums([s[1], ...s.slice(3)]), s.length - 2]); }
    else if (k === 'b') { far(s[1], s[2], s[1] + s[3], s[2] + s[4]); shapes.push([kind, s[6], nums(s.slice(1, 6)), 5]); } else if (k === 'a') { far(Math.abs(s[1]) + s[3] + s[6], Math.abs(s[2]) + s[3] + s[6]); shapes.push([kind, s[7], nums(s.slice(1, 7)), 6]); } else { far(s[1], s[2]); shapes.push([kind, 1, nums(s.slice(1, 4)), 3]); } }
  pics.push([first, shapes.length - first, reach]);
}
const WHERE = [180, 180, 1, 1], keys = (list, rest) => [nums(list.flatMap(p => [p[0], ...rest.map((d, i) => p[i + 1] === undefined ? d : p[i + 1])])), list.length];
for (const s of T.scenes) {
  const first = items.length; for (const o of s.art) { if (o.text && !FONTS.includes(o.px)) throw new Error('no letters of ' + o.px); if (o.pic && !names.includes(o.pic)) throw new Error('no picture ' + o.pic);
    const at = keys(o.at, WHERE), other = o.ring ? keys(o.fill, [0]) : o.eyes ? keys(o.look, [0, 0]) : [0, 0]; items.push(`{ ${o.pic ? names.indexOf(o.pic) : -1}, ${o.ink === undefined ? 1 : o.ink}, ${o.text ? q(o.text) : 'NULL'}, ${o.text ? `&lv_font_montserrat_${o.px}` : 'NULL'}, ${f(o.ring ? o.ring[0] : o.eyes || 0)}, ${f(o.ring ? o.ring[1] : 0)}, ${o.eyes ? 'true' : 'false'}, ${f(o.loop || 0)}, ${f(o.shut === undefined ? 1e6 : o.shut)}, ${at}, ${other} }`); }
  if (s.say.length > 7) throw new Error('more than seven rows'); scenes.push(`{ { ${s.say.map(q)} }, ${s.say.length}, ${q(s.say.join(' '))}, ${f(s.s)}, { ${(s.move || [0, 0, 1]).map(f)} }, ${s.link ? q(s.link.text) : 'NULL'}, ${s.link ? Object.keys(T.pages).indexOf(s.link.opens) : -1}, ${first}, ${items.length - first} }`);
}
const o = ["/* tour_data.h - made by tools/tour_data.mjs from the app's shared/tour.js. Do not edit by hand. */", `/* SHA-256 of shared/tour.js: ${crypto.createHash('sha256').update(src).digest('hex')} */`, '#pragma once', '#include "tour.h"',
  `#define TOUR_LINE ${q(T.line.text)}`, `#define TOUR_LINE_Y ${T.line.y}`, `#define TOUR_LINE_CLEAR ${T.line.clear}`, `#define TOUR_LINE_FONT (&lv_font_montserrat_${T.line.px})`, `#define TOUR_WAIT_MS ${T.line.wait_s * 1000}`, `#define TOUR_FADE_S ${f(T.fade_s)}`, `#define TOUR_SWIPE ${T.swipe}`, `#define TOUR_FONT (&lv_font_montserrat_${T.rows.px})`, `#define TOUR_STEP ${T.rows.step}`, `#define TOUR_LOW ${T.rows.low}`, `#define TOUR_SCENES ${T.scenes.length}`];
o.push(`static const float TOUR_N[] = { ${N.map(f).join(', ')} };`, `static const tour_shape TOUR_SHAPE[] = { ${shapes.map(s => `{ ${s} }`).join(', ')} };`, `static const tour_pic TOUR_PIC[] = { ${pics.map(p => `{ ${p[0]}, ${p[1]}, ${f(p[2])} }`).join(', ')} };`, `static const uint32_t TOUR_CODE[] = { ${T.code.map(r => '0x' + parseInt(r, 2).toString(16)).join(', ')} };`, `#define TOUR_CODE_N ${T.code.length}`,
  `static const tour_item TOUR_ITEM[] = {\n    ${items.join(',\n    ')} };`, `static const tour_scene TOUR_SCENE[] = {\n    ${scenes.join(',\n    ')} };`, `static const struct { const char *title, *text; } TOUR_PAGE[] = { ${Object.values(T.pages).map(p => `{ ${q(p.title)}, ${q(p.text)} }`).join(', ')} };`);
console.log(o.join('\n'));
