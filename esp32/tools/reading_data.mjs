// reading_data.mjs - writes core/reading_data.h from the app's shared/reading.js: the two pages to read, Phrase or seed? and Why it is safe, with Jonemo's own words where a page has them.
// Run: node tools/reading_data.mjs /path/to/phrase-to-seed > core/reading_data.h
import fs from 'fs'; import crypto from 'crypto';
const src = fs.readFileSync(process.argv[2] + '/shared/reading.js', 'utf8'), m = src.match(/\/\* SHARED-READING-JSON \*\/\s*window\.SHARED_READING\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-READING-JSON \*\//); if (!m) throw new Error('no SHARED-READING-JSON block');
const S = JSON.parse(m[1]), NEEDS = { mic: 'HAS_MIC' }, o = ["/* reading_data.h - made by tools/reading_data.mjs from the app's shared/reading.js. Do not edit by hand. */", `/* SHA-256 of shared/reading.js: ${crypto.createHash('sha256').update(src).digest('hex')} */`, '#pragma once'];
const q = s => { const t = s.replace(/[\u2018\u2019]/g, "'").replace(/[\u201c\u201d]/g, '"').replace(/\u2013/g, '-'); if (/[^\x20-\x7e]/.test(t)) throw new Error('a letter the fonts lack: ' + t); if (t.length >= 400) throw new Error('longer than a page takes: ' + t); return JSON.stringify(t); };
o.push('typedef struct { const char *h, *p; int needs; } reading_page;      /* needs: what the board must have for it (main/boards.h), 0 for any */');
for (const id of ['phrase_or_seed', 'why_safe']) o.push(`static const reading_page READING_${id.toUpperCase()}[] = {`, ...S[id].map(p => { const w = { ...p, ...p.puck }; if (w.needs && !NEEDS[w.needs]) throw new Error('needs what? ' + w.needs); return `    { ${q(w.h)},\n      ${q(w.p)}, ${w.needs ? NEEDS[w.needs] : 0} },`; }), '};');
console.log(o.join('\n'));
