// words_data.mjs <app dir>: core/words_data.h from the app's shared/words.js: W_GROUP_NAME for each text. {n} and the other numbers become %d, every other {name} %s, in the order they stand in
import { readFileSync } from 'fs'; import { createHash } from 'crypto';
const file = readFileSync(process.argv[2] + '/shared/words.js', 'utf8'), w = {}; new Function('window', file)(w);
const NUMBERS = new Set(['n', 'all', 'h', 'min', 'days', 'most', 'whole', 'tenth']), c = t => { const s = t.replace(/\u2019/g, "'").replace(/[\u201c\u201d]/g, '"').replace(/\u2026/g, '...'); return JSON.stringify(/\{\w+\}/.test(s) ? s.replace(/%/g, '%%').replace(/\{(\w+)\}/g, (q, k) => NUMBERS.has(k) ? '%d' : '%s') : s); };
const same = new Set(readFileSync(process.argv[2] + '/lang/device/same.txt', 'utf8').split('\n').map(l => `"${l}"`)), asked = (g, t) => g === 'line' || same.has(t) ? t : `LT(${t})`;   /* the sayings of LINE go into English rhymes */
const o = ['/* words_data.h - made by tools/words_data.mjs from the app\'s shared/words.js. Do not edit by hand. */', '/* SHA-256 of shared/words.js: ' + createHash('sha256').update(file).digest('hex') + ' */', '#pragma once', '#include "lang.h"'];
for (const [g, texts] of Object.entries(w.TEXT)) for (const [k, t] of Object.entries(texts)) o.push(`#define W_${g}_${k} `.toUpperCase().replace('#DEFINE', '#define') + asked(g, c(t)));
console.log(o.join('\n'));
