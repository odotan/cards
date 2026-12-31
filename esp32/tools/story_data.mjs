// story_data.mjs - writes core/story_data.h from the app's shared/story.js, so that a puck makes the same stories as the web app.
// Run: node tools/story_data.mjs /path/to/cards > core/story_data.h
import fs from 'node:fs'; import path from 'node:path'; import vm from 'node:vm';
const box = { window: {} }; vm.runInNewContext(fs.readFileSync(path.join(process.argv[2], 'shared', 'story.js'), 'utf8'), box); const S = box.window.SHARED_STORY;
const q = s => JSON.stringify(s), o = ['/* story_data.h - made by tools/story_data.mjs from shared/story.js. Do not edit by hand. */', '#pragma once'];
const lists = Object.keys(S.words), ids = Object.keys(S.choices), once = [...new Set(ids.map(i => S.choices[i].once).filter(Boolean))];
for (const l of lists) o.push(`static const char *const SW_${l}[] = { ${S.words[l].map(q).join(', ')} };`);
o.push(`typedef struct { const char *const *w; short n; } story_list;`, `static const story_list STORY_LISTS[] = { ${lists.map(l => `{ SW_${l}, ${S.words[l].length} }`).join(', ')} };`, `static const char *const STORY_KINDS[] = { ${lists.map(l => JSON.stringify(l)).join(', ')} };`);
o.push(`enum { STORY_SHE = ${lists.indexOf('she')}, STORY_HE = ${lists.indexOf('he')}, STORY_CHOICES = ${ids.length}, STORY_NAME = ${ids.indexOf('name')} };`);
o.push(`/* what a choice is made from: a list, or two one after the other (-1: none); the kind that never has the same word twice (-1: none); in the text as more than one of it */`);
const manys = new Set([...S.lines.join(' ').matchAll(/\{many (\w+)\}/g)].map(m => m[1]));
o.push(`static const struct { signed char from[2], once; bool many; } STORY_CHOICE[STORY_CHOICES] = { ${ids.map(i => { const c = S.choices[i]; if (c.from.length > 2) throw new Error(i + ': more than two lists'); return `/* ${i} */ { { ${lists.indexOf(c.from[0])}, ${c.from[1] ? lists.indexOf(c.from[1]) : -1} }, ${c.once ? once.indexOf(c.once) : -1}, ${manys.has(i)} }`; }).join(', ')} };`);
// the sentences in parts: words as they are, or a choice (with a or an before it), or she and he
const parts = S.lines.map((l, i) => (i ? '  ' : '') + l).join('').split(/(\{[^}]+\})/).filter(Boolean);
o.push(`enum { STORY_IS_TEXT = -1, STORY_IS_THEY = -2 };`, `static const struct { const char *text; signed char choice; bool an; } STORY_PARTS[] = { ${parts.map(t => { const m = /^\{(?:(a|many) )?(\w+)\}$/.exec(t); if (!m) return `{ ${q(t)}, STORY_IS_TEXT, false }`; if (m[2] === 'they') return '{ 0, STORY_IS_THEY, false }'; if (!ids.includes(m[2])) throw new Error('no choice ' + m[2]); return `{ 0, ${ids.indexOf(m[2])}, ${m[1] === 'a'} }`; }).join(', ')} };`);
o.push(`#define STORY_BITS ${S.bits}`);
{ const seen = [...new Set([...S.lines.join(' ').matchAll(/\{(?:a |many )?(\w+)\}/g)].map(m => m[1]).filter(i => i !== 'they'))]; if (seen.join() !== ids.join()) throw new Error('the choices must stand in the order in which the sentences first name them'); }
console.log(o.join('\n'));
