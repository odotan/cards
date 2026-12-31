// reading_data.mjs - writes core/reading_data.h from the app's shared/reading.js: what the row Why is Jonemo safe? on About opens.
// Run: node tools/reading_data.mjs /path/to/phrase-to-seed > core/reading_data.h
import fs from 'fs'; import crypto from 'crypto';
const src = fs.readFileSync(process.argv[2] + '/shared/reading.js', 'utf8'), m = src.match(/\/\* SHARED-READING-JSON \*\/\s*window\.SHARED_READING\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-READING-JSON \*\//); if (!m) throw new Error('no SHARED-READING-JSON block');
const S = JSON.parse(m[1]), NEEDS = { mic: 'HAS_MIC' }, o = ["/* reading_data.h - made by tools/reading_data.mjs from the app's shared/reading.js. Do not edit by hand. */", `/* SHA-256 of shared/reading.js: ${crypto.createHash('sha256').update(src).digest('hex')} */`, '#pragma once'];
const q = s => { const t = s.replace(/[\u2018\u2019]/g, "'").replace(/[\u201c\u201d]/g, '"').replace(/\u2013/g, '-'); if (/[^\x20-\x7e]/.test(t)) throw new Error('a letter the fonts lack: ' + t); if (t.length >= 300) throw new Error('longer than a part takes: ' + t); return JSON.stringify(t); };
o.push('typedef struct { const char *p; int needs; } reading_part;            /* needs: what the board must have for it (main/boards.h), 0 for any */');
for (const [name, parts] of Object.entries(S)) if (Array.isArray(parts)) o.push(`static const reading_part READING_${name.toUpperCase()}[] = {`, ...parts.filter(p => p.on.includes('puck')).map(p => { if (p.needs && !NEEDS[p.needs]) throw new Error('needs what? ' + p.needs); return `    { ${q(p.p)}, ${p.needs ? NEEDS[p.needs] : 0} },`; }), '};');
for (const [name, t] of Object.entries(S.titles)) o.push(`#define READING_TITLE_${name.toUpperCase()} ${q(t)}`);
console.log(o.join('\n'));
