// speech_files.mjs - writes main/speech_files.h: which files the speech test is made of, and the SHA-256 of each. Only exactly those are started.
// Run in esp32, after release/speech has the new files: node tools/speech_files.mjs > main/speech_files.h
import { createHash } from 'crypto'; import { readFileSync, readdirSync } from 'fs';
const dir = 'release/speech/', all = readdirSync(dir), n = f => +/-(\d+)\.bin$/.exec(f)[1], program = all.filter(f => /^jonemo-speech-\d+\.bin$/.test(f)).sort((a, b) => n(b) - n(a))[0];
const o = ['/* speech_files.h - made by tools/speech_files.mjs from release/speech. Do not edit by hand. */', '#pragma once', '#include <stdint.h>'], rows = [];
for (const [k, f] of [['PROGRAM', program], ['MODEL', 'oido_v2a.tnm'], ['LM', 'oido_v2.tlm']]) { const b = readFileSync(dir + f); o.push(`#define SPEECH_${k}_SIZE ${b.length}`); rows.push(`    { "${f}", ${b.length}, { ${[...createHash('sha256').update(b).digest()].map(x => '0x' + x.toString(16).padStart(2, '0')).join(', ')} } },`); }
console.log([...o, 'static const struct { const char *name; uint32_t size; uint8_t sha[32]; } SPEECH_FILES[3] = {', ...rows, '};'].join('\n'));
