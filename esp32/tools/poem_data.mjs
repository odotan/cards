// poem_data.mjs - writes core/poem_data.h from the app's shared/poem.js, so that a puck makes the same poems as the web app.
// Run: node tools/poem_data.mjs /path/to/cards > core/poem_data.h
import fs from 'node:fs'; import path from 'node:path'; import vm from 'node:vm';
const box = { window: {} }; vm.runInNewContext(fs.readFileSync(path.join(process.argv[2], 'shared', 'poem.js'), 'utf8'), box); const S = box.window.SHARED_POEM;
const o = ['/* poem_data.h - made by tools/poem_data.mjs from shared/poem.js. Do not edit by hand. */', '#pragma once'], all = [];
const list = (name, a) => { o.push(`static const char *const PW_${name}[] = { ${a.map(w => JSON.stringify(w)).join(', ')} };`); all.push(`{ PW_${name}, ${a.length} }`); return all.length - 1; };
const plain = Object.keys(S).filter(k => k !== 'names' && k !== 'things'), at = plain.map(k => [k, list(k, S[k])]), names = S.names.map((n, i) => [n, list('n' + i, n.rhymes)]), things = S.things.map((f, i) => list('t' + i, f));
o.push(`typedef struct { const char *const *w; short n; } poem_list;`, `static const poem_list POEM_LISTS[] = { ${all.join(', ')} };`);
o.push(`enum { ${at.map(([k, i]) => `PL_${k.toUpperCase()} = ${i}`).join(', ')}, PL_THINGS = ${things[0]}, PL_FAMILIES = ${things.length}, POEM_NAMES_N = ${names.length} };   /* the lists; from PL_THINGS on the things that rhyme, a family each */`);
o.push(`static const struct { const char *name; bool she; short rhymes; } POEM_NAMES[POEM_NAMES_N] = { ${names.map(([n, i]) => `{ ${JSON.stringify(n.name)}, ${n.she}, ${i} }`).join(', ')} };`);
console.log(o.join('\n'));
