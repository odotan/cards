// speech_image.mjs - the speech files as pieces to be written over a cable together with Jonemo, each with its address in the flash (main/speech_place.h). None of them touches the settings and the kept seed at 0xC10000.
// Run in esp32: node tools/speech_image.mjs <folder>. It writes the pieces and pieces.json, and prints what esptool's write_flash wants to hear
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs'; import { createHash } from 'node:crypto';
const place = Object.fromEntries([...readFileSync('main/speech_place.h', 'utf8').matchAll(/#define SPEECH_(\w+) (0x[0-9A-F]+)/g)].map(m => [m[1], +m[2]])), list = readFileSync('main/speech_files.h', 'utf8'), at = k => +list.match(new RegExp(`#define SPEECH_${k}_AT (0x[0-9A-F]+)`))[1];
const T = place.TAIL, model = readFileSync('release/speech/oido_v2a.tnm'), lm = readFileSync('release/speech/oido_v2.tlm'), row = Buffer.alloc(at('LM') + lm.length, 0xff), out = process.argv[2]; model.copy(row, at('MODEL')); lm.copy(row, at('LM'));
const pieces = [[place.SLOT0 + place.SLOT - T, 0, T], [place.SLOT1 + place.SLOT - T, T, 2 * T], [place.REST, 2 * T, row.length]], kept = [0xC10000, 0xC20000]; mkdirSync(out, { recursive: true });
const said = pieces.map(([to, a, b]) => {
  const d = row.subarray(a, b), file = `speech-0x${to.toString(16).toUpperCase()}.bin`; if (to < kept[1] && to + d.length > kept[0]) throw new Error('that would reach the settings'); writeFileSync(`${out}/${file}`, d);
  return { file, at: to, size: d.length, sha256: createHash('sha256').update(d).digest('hex') };
});
writeFileSync(`${out}/pieces.json`, JSON.stringify(said, null, 1) + '\n'); console.log(said.map(p => `0x${p.at.toString(16)} ${p.file}`).join(' '));
