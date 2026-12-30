// speech_files.mjs - writes main/speech_files.h: the parts of the speech files, cut where their place in the flash is cut (main/speech_place.h), with the SHA-256 of each. Only exactly those are used.
// Run in esp32, after release/speech has other files: node tools/speech_files.mjs > main/speech_files.h
import { createHash } from 'crypto'; import { readFileSync } from 'fs';
const place = Object.fromEntries([...readFileSync('main/speech_place.h', 'utf8').matchAll(/#define SPEECH_(\w+) (0x[0-9A-F]+)/g)].map(m => [m[1], +m[2]])), P = place.PAGE, T = place.TAIL, room = 2 * T + place.END - place.REST;
const files = [['MODEL', 'oido_v2a.tnm'], ['LM', 'oido_v2.tlm']], o = ['/* speech_files.h - made by tools/speech_files.mjs from release/speech. Do not edit by hand. */', '#pragma once', '#include <stdint.h>'], rows = []; let at = 0;
for (const [k, f] of files) {
  const b = readFileSync('release/speech/' + f); o.push(`#define SPEECH_${k}_AT 0x${at.toString(16).toUpperCase()}`, `#define SPEECH_${k}_SIZE ${b.length}`);
  for (let from = 0; from < b.length;) { const cut = [T, 2 * T, at + b.length].find(c => c > at + from), to = Math.min(cut - at, b.length); rows.push(`    { "${f}", ${b.length}, ${from}, ${to}, 0x${(at + from).toString(16).toUpperCase()}, { ${[...createHash('sha256').update(b.subarray(from, to)).digest()].map(x => '0x' + x.toString(16).padStart(2, '0')).join(', ')} } },`); from = to; }
  at += Math.ceil(b.length / P) * P;
}
if (at > room) throw new Error(`the speech files need ${at} bytes, there is room for ${room}`);
console.log([...o, `#define SPEECH_ALL 0x${at.toString(16).toUpperCase()}`, `#define SPEECH_PARTS ${rows.length}`, 'static const struct { const char *name; uint32_t size, from, to, at; uint8_t sha[32]; } SPEECH_FILES[SPEECH_PARTS] = {   /* bytes from to to of that file, at its place in the row of pages */', ...rows, '};'].join('\n'));
