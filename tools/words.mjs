// Checks that no text of a screen is written into the code: node tools/words.mjs
// Every sentence and name stands in shared/ (words.js, menu.js, guide.js, reading.js), in ordinary letters; the code only names it: TEXT.group.name in js/, W_GROUP_NAME in esp32/ (tools/words_data.mjs).
import { readFileSync, readdirSync } from 'fs';
const file = f => readFileSync(new URL('../' + f, import.meta.url), 'utf8'), dir = d => readdirSync(new URL('../' + d, import.meta.url)), w = {}; new Function('window', file('shared/words.js'))(w);
let bad = 0; const say = t => { bad++; console.log('  ' + t); }, line = (s, at) => s.slice(0, at).split('\n').length, used = new Set();
// what looks like a text and is none: names of colors, keys and faults, codes, test wallets, what only the developer's console shows
const NONE = [/^use strict$/, /^(Enter|Escape|Tab|Top|Bottom|\w+Error|BarcodeDetector|Open Color|Maya|Tray )$/, /^(Glacier|Burgundy|Deep Blue|Lavender|Sage|Citrus|Indigo|Silver|Starlight)$/, /sans-serif|monospace|[{};<>=]|^[.#]|^shared\//, /^(Jonemo ?|Hello Jonemo|Bitcoin|Litecoin|Dogecoin|Dash|Ethereum|Ethereum m\/.*|Bitcoin m\/.*)$/, /^(Correct horse|unfold old|abandon abandon|Hidden wallet test|abstract ivory)/,
  /^( has nothing to do on the web|Circle view failed \(| at the edge |no network in a video|no sign called )$/, /^(Front camera\. |Camera |\. Browser lets the page set: |exposure not adjustable here, darkening in software, |no code|the whole picture|seen, not read yet|unknown kind of address)$/,
  /^(CARDS:|WIFI:|SIGN1|JONEMO1|CIRCLE_AVATAR|ESP_|UTC|ETH$|GMT)/, /^(Cache-Control|Content-Type|Location|Date|Range|Page|\d{3} \w[\w ]*)$/, /^( dev |one string everywhere|screen strips?|second core|2 \(PDM\)|not found|Jonemo-%02X%02X|JanFebMar.*|%\*3s, .*GMT)$/, /^\W*(\\n)?[%\W\d]*(\.\*)?s?[%\W\d]*$/];
const none = t => NONE.some(q => q.test(t)), text = t => (/\p{L}{2,} \p{L}{2,}/u.test(t) || /^\W*\p{Lu}\p{Ll}{2,}/u.test(t) || /^\p{Lu}{2,}( \p{Lu}{2,})+$/u.test(t)) && !none(t);
// the quoted pieces of a script or of C, comments left out
function pieces(s, js) {
  const out = []; let i = 0, last = '';
  while (i < s.length) {
    const c = s[i], two = s.slice(i, i + 2);
    if (two === '//') { i = s.indexOf('\n', i); if (i < 0) break; continue; } if (two === '/*') { i = s.indexOf('*/', i) + 2; continue; }
    if (js && c === '/' && /[=(,:?&|!\[{;\n]/.test(last || '\n')) { let set = false; for (i++; s[i] !== '/' || set; i++) { if (s[i] === '\\') i++; else if (s[i] === '[') set = true; else if (s[i] === ']') set = false; } i++; last = '/'; continue; }
    if (!js && c === "'") { i += s[i + 1] === '\\' ? 4 : 3; continue; }
    if (c === '"' || js && (c === "'" || c === '`')) { const at = i; let t = ''; for (i++; s[i] !== c; i++) { if (s[i] === '\\') t += s[i++]; else if (c === '`' && s.slice(i, i + 2) === '${') { let n = 1; const from = i += 2; for (; n; i++) { if (s[i] === '{') n++; else if (s[i] === '}') n--; } pieces(s.slice(from, i - 1), js).forEach(q => out.push({ at: from + q.at, t: q.t })); i--; t += '\u0001'; continue; } t += s[i]; } i++; out.push({ at, t: js ? t.replace(/\\u([0-9a-fA-F]{4})/g, (q, h) => String.fromCharCode(parseInt(h, 16))).replace(/\\(['"])/g, '$1') : t }); last = '"'; continue; }
    if (!/\s/.test(c)) last = c; i++;
  }
  return out;
}
const scripts = dir('js').filter(f => /^(circle|wallet|sound|update|recorder|carousel|film-studio|words)[\w-]*\.js$/.test(f)).map(f => 'js/' + f);   // his face, his stories and the avatar are data of their own
for (const f of scripts) { const s = file(f); for (const q of pieces(s, true)) if (text(q.t)) say(`${f}:${line(s, q.at)} written into the code: ${q.t}`); for (const m of s.matchAll(/\bTEXT\.(\w+)\.(\w+)/g)) { if (!w.TEXT[m[1]]?.[m[2]]) say(`${f}:${line(s, m.index)} no such text: ${m[0]}`); used.add(`${m[1]}.${m[2]}`.toUpperCase()); } }
const C = [...dir('esp32/main').filter(f => /\.(c|inc)$/.test(f) && !/^(line|coin_logos|amounts|globe|recfile|sdcard)/.test(f)).map(f => 'esp32/main/' + f), 'esp32/main/line_poem.c', 'esp32/core/payment.c', 'esp32/speech/main/speech.c'], names = new Map(Object.entries(w.TEXT).flatMap(([g, l]) => Object.keys(l).map(k => [`W_${g}_${k}`.toUpperCase(), `${g}.${k}`.toUpperCase()])));
for (const f of C) { const s = file(f); if (!f.endsWith('line_poem.c')) for (const q of pieces(s, false)) { const from = s.lastIndexOf('\n', q.at) + 1, row = s.slice(from, s.indexOf('\n', q.at)); if (/^\s*#\s*include|<\/?\w+[ >]/.test(row) || /ESP_LOG\w\(|line_break\(/.test(s.slice(from, q.at).split(';').pop()) || f.endsWith('update.c') && /function|=>|^\s*"/.test(row)) continue; if (text(q.t)) say(`${f}:${line(s, q.at)} written into the code: ${q.t}`); } for (const m of s.matchAll(/\bW_[A-Z][A-Z0-9_]*\b/g)) if (names.has(m[0])) used.add(names.get(m[0])); }
const had = new Map(); for (const [g, l] of Object.entries(w.TEXT)) for (const [k, t] of Object.entries(l)) {
  const name = `${g}.${k}`, bare = t.replace(/\{\w+\}/g, ''); if (!used.has(name.toUpperCase())) say(`shared/words.js: ${name} is not used any more`);
  if (had.has(t)) say(`shared/words.js: ${name} is ${had.get(t)} once more`); had.set(t, name); if (/\p{Lu}{3}/u.test(bare) && !/\p{Ll}/u.test(bare)) say(`shared/words.js: ${name} is in capitals`);
}
console.log(bad ? `${bad} BAD` : `all good: ${had.size} texts`); process.exit(bad ? 1 : 0);
