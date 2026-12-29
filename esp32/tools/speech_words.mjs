// speech_words.mjs - writes speech/main/lists.h: the words that the speech test can be told to listen for: those of a mnemonic, and those that a story can hold.
// Run: node tools/speech_words.mjs /path/to/cards > speech/main/lists.h
import fs from 'node:fs'; import path from 'node:path'; import vm from 'node:vm';
const at = f => fs.readFileSync(path.join(process.argv[2], f), 'utf8'), box = { window: {} }; vm.runInNewContext(at('shared/story.js'), box); const S = box.window.SHARED_STORY;
const bip = [...at('esp32/components/trezor_crypto/bip39_english.c').matchAll(/"([a-z]{3,8})"/g)].map(m => m[1]); if (new Set(bip).size !== 2048) throw new Error('not 2048 words');
const many = w => /(s|x|z|ch|sh)$/.test(w) ? w + 'es' : /[^aeiou]y$/.test(w) ? w.slice(0, -1) + 'ies' : w + 's';   // as js/story.js
const all = new Map(), put = t => { for (const w of String(t).split(/[^A-Za-z']+/)) if (w && (!all.has(w.toLowerCase()) || w === w.toLowerCase())) all.set(w.toLowerCase(), w); };
for (const l of Object.values(S.words)) l.forEach(put);
for (const [, id] of S.lines.join(' ').matchAll(/\{many (\w+)\}/g)) for (const l of S.choices[id].from) S.words[l].forEach(w => put(many(w)));
for (const l of S.lines) put(l.replace(/\{[^}]+\}/g, ' ').toLowerCase()); ['a', 'an', 'she', 'he'].forEach(put);
const order = (a, b) => a < b ? -1 : a > b ? 1 : 0, rows = (n, l) => `static const char *const ${n}[] = {\n${l.reduce((o, w) => { const q = JSON.stringify(w) + ','; if ((o.at(-1) + q).length > 200) o.push(''); o[o.length - 1] += q; return o; }, ['']).join('\n')}\n};`;
const story = [...all.keys()].sort(order), big = story.filter(w => all.get(w) !== w);
console.log(`/* lists.h - made by tools/speech_words.mjs from bip39_english.c and shared/story.js. Do not edit by hand. */\n#pragma once\n${rows('WORDS_SEED', bip.sort(order))}\n${rows('WORDS_STORY', story)}\n/* those of a story that are written with a capital */\n${rows('WORDS_NAMES', big)}`);
