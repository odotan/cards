// letters_data.mjs <app dir>: core/letters_data.h from the app's shared/letters.js: how likely each letter is after another, the first row at the start of a word
import { readFileSync } from 'fs';
const w = {}; new Function('window', readFileSync(process.argv[2] + '/shared/letters.js', 'utf8'))(w); const rows = Object.entries(w.LETTERS);
if (rows.map(r => r[0]).join('') !== ' abcdefghijklmnopqrstuvwxyz' || rows.some(r => !/^\d{26}$/.test(r[1]))) throw new Error('shared/letters.js: 27 rows of 26 digits');
console.log(['/* letters_data.h - made by tools/letters_data.mjs from the app\'s shared/letters.js. Do not edit by hand. */', '#pragma once', 'static const char LETTERS_AFTER[27][27] = {', ...rows.map(r => `    "${r[1]}",`), '};'].join('\n'));
