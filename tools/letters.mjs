// Writes shared/letters.js: how likely each letter comes next, counted in the words the project already has (the stories, the lines, the seed words and what the pages say): node tools/letters.mjs
import { readFileSync, writeFileSync } from 'fs';
const file = f => readFileSync(new URL('../' + f, import.meta.url), 'utf8'), AZ = 'abcdefghijklmnopqrstuvwxyz', said = [];
const all = v => { if (typeof v === 'string') said.push(v); else if (v && typeof v === 'object') Object.values(v).forEach(all); };
for (const f of ['story', 'line-words', 'reading', 'words']) { const w = {}; new Function('window', file(`shared/${f}.js`))(w); all(w); }
said.push([...file('esp32/components/trezor_crypto/bip39_english.c').matchAll(/"([a-z]+)"/g)].map(m => m[1]).join(' '));
const seen = new Set(said.join(' ').replace(/\{[^}]*\}/g, ' ').toLowerCase().match(/[a-z]+/g).filter(q => q.length > 1)), n = Object.fromEntries([' ', ...AZ].map(c => [c, new Array(26).fill(0.5)]));
for (const q of seen) [...q].forEach((c, i) => { n[i ? q[i - 1] : ' '][AZ.indexOf(c)]++; });
const row = c => { const t = n[c].reduce((a, b) => a + b); return n[c].map(v => Math.max(0, Math.min(9, Math.round(9 + Math.log2(v / t))))).join(''); };
writeFileSync(new URL('../shared/letters.js', import.meta.url), `/* letters.js: how likely a letter comes next, for the keyboard of Jonemo (main/keyboard.c), whose likelier keys are easier to hit. Made by tools/letters.mjs from ${seen.size} words this project has itself.
   A row for each letter that stands before, the first for the start of a word: one digit for each letter from a to z. 9: always, and each one less half as likely. Nothing that is typed ever changes it */
window.LETTERS = {
${[' ', ...AZ].map(c => `  "${c}": "${row(c)}"`).join(',\n')}
};
`); console.log(seen.size + ' words');
