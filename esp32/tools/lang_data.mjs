// lang_data.mjs <app dir> [--left xx]: core/lang_data.h, every text of the device in the other languages. The English texts are the keys, as on the web, read out of the files that the other tools made in core/, so a new one can't be forgotten.
// A translation comes from lang/device/xx.js, for what only the device says or where it has less room, and else from lang/xx.js, the web app's. A text without one stays English, and so does one whose English changed since: nobody has to translate with every change. What is missing is listed, language by language, in lang/device/missing.txt, for when they are all filled in at once; --left xx lists it for one.
import fs from 'fs'; import zlib from 'zlib'; import path from 'path'; import { join } from './arabic.mjs';
const ROOT = process.argv[2], left = process.argv[3] === '--left' ? process.argv[4] : null, at = f => fs.readFileSync(path.join(ROOT, f), 'utf8'), core = f => at('esp32/core/' + f + '.h');
const NUMBERS = new Set(['n', 'all', 'h', 'min', 'days', 'most', 'whole', 'tenth']);
export const plain = t => { const s = t.replace(/[\u2018\u2019\u05F3]/g, "'").replace(/[\u201c\u201d\u201e\u05F4]/g, '"').replace(/\u2026/g, '...').replace(/\u2013/g, '-'); return /\{\w+\}/.test(s) ? s.replace(/%/g, '%%').replace(/\{(\w+)\}/g, (q, k) => NUMBERS.has(k) ? '%d' : '%s') : s; };   // as the device has it
// ---- the English texts ----
const texts = new Map(), add = (t, from) => { if (/\p{L}{2}/u.test(t) && !texts.has(t)) texts.set(t, from); }, strings = s => [...s.matchAll(/"((?:[^"\\]|\\.)*)"/g)].map(m => JSON.parse(m[0]));
const SAME = new Set(at('lang/device/same.txt').split('\n').filter(Boolean).map(l => JSON.parse('"' + l + '"')));   // names, and what is no text
for (const l of core('words_data').split('\n')) if (/^#define W_(?!LINE_)/.test(l)) strings(l).forEach(t => add(t, 'words'));   // the sayings of LINE go into English rhymes
for (const l of core('menu_defaults').split('\n')) {
  if (/^(\/\*|typedef|#include|#define MENU_(PALETTE_SETS|COPY_ACTS)|static const char \*const MENU_NO_BACK)/.test(l)) continue;
  const m = l.replace(/\.under = "[^"]*"/g, '').replace(/\/\*.*?\*\//g, '');
  if (/^static const menu_look MENU_I_/.test(m)) for (const q of m.matchAll(/\{ "[a-z_0-9]+", ("(?:[^"\\]|\\.)*"[\s\S]*?)(?=\}, \{ "[a-z_0-9]+", "|\} \};)/g)) strings(q[1]).forEach(t => add(t, 'menu'));
  else if (/MENU_SCREENS\[\]|MENU_CHECKS_/.test(m)) for (const q of m.matchAll(/\{ "[a-z_0-9]*", ("[^"]*"(?:, "[^"]*")?)/g)) add(strings(q[1]).at(-1), 'menu');
  else strings(m).forEach(t => add(t, 'menu'));
}
for (const l of core('reading_data').split('\n')) if (!l.startsWith('#include')) strings(l).forEach(t => add(t, 'reading'));
for (const l of core('news_data').split('\n')) strings(l).slice(1).forEach(t => add(t, 'news'));
{ const w = {}; new Function('window', at('shared/guide.js'))(w); const G = w.SHARED_GUIDE, g = core('guide_data'), rows = [...g.matchAll(/\{ \{ ("(?:[^"\\]|\\.)*"), ("(?:[^"\\]|\\.)*") \}/g)]; if (rows.length < 30) throw new Error('the lines of guide_data.h look different now'); for (const r of rows) add([r[1], r[2]].map(s => JSON.parse(s)).join(' ').trim(), 'guide'); add(JSON.parse(/GD_SETTING_LABEL (".*")/.exec(g)[1]), 'guide'); }
{ const A = { window: {} }, run = f => new Function('window', at('js/' + f + '.js'))(A.window); run('avatar-parts'); run('avatar-moves'); const P = A.window.AVATAR_PARTS; for (const p of P.PARTS) { add(p.name, 'avatar'); if (p.colorName) add(p.colorName, 'avatar'); } Object.values(P.ATTR).forEach(t => add(t, 'avatar')); for (const p of P.PARTS) for (const t of p.styles) add(t, 'avatar'); for (const m of A.window.AVATAR_MOVES.list) add(m.name, 'avatar'); { const w = {}; new Function('window', at('shared/menu.js'))(w); const all = o => Object.values(o).forEach(t => typeof t === 'string' ? add(t, 'avatar') : all(t)); all(w.SHARED_MENU.screens.avatar.words); } }
for (const f of fs.readdirSync(path.join(ROOT, 'esp32/main'))) if (/\.(c|inc)$/.test(f)) for (const m of at('esp32/main/' + f).matchAll(/\bLT\(("(?:[^"\\]|\\.)*")\)/g)) add(JSON.parse(m[1]), 'main');
for (const t of SAME) texts.delete(t);
// ---- the other languages ----
const L = (() => { const src = at('lang/lang.js'), m = /const ALL = (\{[^}]*\})/.exec(src); return Object.entries(new Function('return ' + m[1])()); })(), CHOOSE = new Function('return ' + /const CHOOSE = (\{[^}]*\})/.exec(at('js/circle-language.js'))[1])();
const read = f => { let w = {}; if (fs.existsSync(path.join(ROOT, f))) new Function('LANG', at(f))({ words: q => { w = q; } }); return w; }, kinds = s => (s.match(/%[-0-9.*]*[a-z%]/g) || []).join(' '), flat = t => t.replace(/\n/g, ' ');
const hash = t => { let h = 0x811c9dc5; for (const b of Buffer.from(t)) h = Math.imul(h ^ b, 0x01000193) >>> 0; return h; };
const keys = [...texts.keys()].map(t => [hash(t), t]).sort((a, b) => a[0] - b[0]); keys.forEach((k, i) => { if (i && keys[i - 1][0] === k[0]) throw new Error('the same number for two texts: ' + k[1]); });
const packs = [], lacks = [], RIGHT = ['he', 'ar'];
for (const [code, name] of L.slice(1)) {
  const own = new Map(Object.entries(read(`lang/device/${code}.js`)).map(([k, v]) => [plain(k), plain(v)])), web = new Map(Object.entries(read(`lang/${code}.js`)).flatMap(([k, v]) => [[plain(k), plain(v)]])); if (!own.size && left !== code) continue;
  const say = t => own.get(t) ?? (t.includes('\n') ? undefined : web.get(t)), gone = [], odd = [];
  const out = keys.map(([, t]) => { const s = say(t); if (!s) gone.push(t); else if (kinds(s) !== kinds(t)) { odd.push(t); return ''; } return s || ''; });
  const extra = [...own.keys()].filter(t => !texts.has(t));
  if (left === code) { for (const t of gone) console.log(`${texts.get(t)}\t${JSON.stringify(t)}${t.includes('\n') && web.get(flat(t)) ? '\t' + web.get(flat(t)) : ''}`); for (const t of odd) console.log(`ODD PLACES\t${JSON.stringify(t)}\t${say(t)}`); for (const t of extra) console.log(`NOT USED\t${JSON.stringify(t)}`); process.exit(); }
  lacks.push(`${name} (${code}): ${gone.length + odd.length}`, ...gone.concat(odd).map(t => JSON.stringify(t)), '');
  if (RIGHT.includes(code)) out.forEach((s, i) => {   // a text that only begins with a word in our letters, or may, runs from right to left too: a sign that is never seen stands before it
    if (!/[\u0590-\u06FF]/.test(s)) return; if (code === 'ar') s = join(s.replace(/ ?\u2014 ?/g, ' - ').replace(/[\u00AB\u00BB]/g, '"')); const first = s.search(/[A-Za-z\u0590-\u06FF]/); out[i] = s.charCodeAt(first) < 128 ? '\u202E' + s : s;
  });
  const raw = Buffer.from(out.join('\0') + '\0'), small = zlib.deflateRawSync(raw, { level: 9 }); packs.push({ code, name: code === 'ar' ? join(name) : name, raw: raw.length, small, right: RIGHT.includes(code), choose: code === 'ar' ? join(CHOOSE[code]) : CHOOSE[code] });
}
if (left) process.exit();
const o = ['/* lang_data.h - made by tools/lang_data.mjs from lang/ and the texts in core/. Do not edit by hand. */', '#pragma once', '#include <stdint.h>', '#include <stdbool.h>', `#define LANG_TEXTS ${keys.length}`, '/* FNV-1a of each English text, in order; a pack has the texts in the same order, each with its 0, deflated */'];
o.push('static const uint32_t LANG_KEYS[LANG_TEXTS] = {'); for (let i = 0; i < keys.length; i += 12) o.push('    ' + keys.slice(i, i + 12).map(k => '0x' + k[0].toString(16)).join(', ') + ','); o.push('};');
for (const p of packs) { o.push(`static const uint8_t LANG_PACK_${p.code}[] = {`); for (let i = 0; i < p.small.length; i += 32) o.push('    ' + [...p.small.subarray(i, i + 32)].join(',') + ','); o.push('};'); }
o.push('typedef struct { const char *code, *name, *choose; const uint8_t *pack; uint32_t small, size; bool right; } lang_pack;   /* choose: the word of the area at the bottom while it stands in front; right: from right to left */', `#define LANGS_N ${packs.length + 1}`, 'static const lang_pack LANGS[LANGS_N] = {', `    { "en", ${JSON.stringify(L[0][1])}, "Choose", 0, 0, 0, false },`, ...packs.map(p => `    { "${p.code}", ${JSON.stringify(p.name)}, ${JSON.stringify(p.choose)}, LANG_PACK_${p.code}, ${p.small.length}, ${p.raw}, ${p.right} },`), '};');
fs.writeFileSync(path.join(ROOT, 'lang/device/missing.txt'), 'Texts of the device that have no translation yet and show in English. Made by esp32/tools/lang_data.mjs\n\n' + lacks.join('\n'));
console.log(o.join('\n')); for (const p of packs) console.error(`${p.code}: ${p.raw} bytes, ${p.small.length} packed`);
