// line_data.mjs - writes core/line_data.h from the app's shared/line-things.js, line-words.js, line-story.js and the numbers under "line" in
// shared/styles.js, so that the fellow who is one line tells the same stories on Jonemo as in the web app.
// Run: node tools/line_data.mjs /path/to/cards > core/line_data.h
//
// The drawings become points, the words and the wording a table. The acting is JavaScript, and stays written once: this tool puts it into
// steps for the little player in main/line_vm.c. Only a small part of the language can be used there; anything else stops this tool, with
// the line it stands in:
//   numbers, strings in '', true false null undefined, [lists], { objects, ...more }, names, const and let, = += -= *= /= ++ --
//   + - * / % ** ! && || ?? ?: === !== < > <= >=, functions, arrow functions and function* with yield and yield*, defaults for arguments,
//   const [a, b] = pair, if else, for (;;), for (of), while, return, break, continue; the lists' forEach, includes, filter, map, push, length
//   the names line-story.js takes from W, X.words, G.spot, G.high, G.left, G.things, G.animals and Math's round floor max min abs sqrt sin cos sign
//   A function keeps the values that names around it had when it was made: a name that changes afterwards stops this tool.
import fs from 'fs'; import path from 'path'; import crypto from 'crypto'; import vm from 'vm';
const root = process.argv[2], read = f => fs.readFileSync(path.join(root, 'shared', f), 'utf8'), src = Object.fromEntries(['line-things.js', 'line-words.js', 'line-story.js', 'styles.js'].map(f => [f, read(f)]));
const box = { window: {} }; vm.createContext(box); for (const f of ['line-things.js', 'line-words.js', 'styles.js']) vm.runInContext(src[f], box, { filename: f });
const G = box.window.LINE_THINGS, X = box.window.LINE_WORDS, STY = box.window.SHARED_STYLES.line; if (!STY) throw new Error('no line in styles.js');

/* ---------- the reader: text to a tree ---------- */
const all = src['line-story.js'], from = all.indexOf('// SHARED-LINE-STORY'), to = all.indexOf('// END-SHARED-LINE-STORY'); if (from < 0 || to < 0) throw new Error('no SHARED-LINE-STORY part');
const text = all.slice(0, to), toks = []; const lineOf = p => text.slice(0, p).split('\n').length, stop = (p, why) => { throw new Error(`line-story.js:${lineOf(p)}: ${why}: ${text.slice(p, p + 60).split('\n')[0]}`); };
{ const re = /\s+|\/\/[^\n]*|\/\*[\s\S]*?\*\/|(\d+\.?\d*(?:e[-+]?\d+)?|\.\d+(?:e[-+]?\d+)?)|'((?:[^'\\\n]|\\.)*)'|([A-Za-z_$][\w$]*)|(\.\.\.|===|!==|=>|\*\*|&&|\|\||\?\?|<=|>=|\+=|-=|\*=|\/=|\+\+|--|[-+*\/%!<>=?:;,.(){}\[\]])/y;
  re.lastIndex = from; while (re.lastIndex < text.length) { const p = re.lastIndex, m = re.exec(text); if (!m) stop(p, 'what is this'); if (m[1] !== undefined) toks.push({ t: 'n', v: +m[1], p }); else if (m[2] !== undefined) toks.push({ t: 's', v: m[2].replace(/\\(.)/g, (_, c) => ({ n: '\n' })[c] ?? c), p }); else if (m[3]) toks.push({ t: 'i', v: m[3], p }); else if (m[4]) toks.push({ t: 'p', v: m[4], p }); } toks.push({ t: 'end', v: '', p: text.length - 1 }); }
let at = 0; const cur = () => toks[at], is = (v, k = 0) => toks[at + k].v === v && toks[at + k].t !== 's', eat = v => is(v) ? (at++, true) : false, need = v => { if (!eat(v)) stop(cur().p, 'expected ' + v); }, name = () => { const q = toks[at++]; if (q.t !== 'i') stop(q.p, 'a name was expected'); return q.v; };
const target = () => eat('[') ? (() => { const l = []; while (!eat(']')) { l.push(name()); if (!is(']')) need(','); } return l; })() : name();
const params = () => { const l = []; need('('); while (!eat(')')) { const n = target(); l.push({ n, d: eat('=') ? assign() : null }); if (!is(')')) need(','); } return l; };
const arrowAhead = () => { if (cur().t === 'i') return is('=>', 1); if (!is('(')) return false; let d = 0, k = at; for (;; k++) { const q = toks[k]; if (q.t === 'end') return false; if (q.t === 'p') { if ('([{'.includes(q.v)) d++; else if (')]}'.includes(q.v) && !--d) break; } } return toks[k + 1].t === 'p' && toks[k + 1].v === '=>'; };
function fnBody(params, gen, p, nm) { const b = is('{') ? block() : null; return { k: 'fn', params, gen, p, nm, body: b || { k: 'block', l: [{ k: 'ret', e: assign(), p }] } }; }
function prim() {
  const q = cur(), p = q.p; if (q.t === 'n' || q.t === 's') { at++; return { k: 'lit', v: q.v, p }; } if (q.t === 'i') { if (q.v === 'function') { at++; const g = eat('*'); if (cur().t === 'i') at++; return fnBody(params(), g, p); } at++; if (['true', 'false', 'null', 'undefined'].includes(q.v)) return { k: 'lit', v: { true: true, false: false, null: null, undefined }[q.v], p }; return { k: 'id', v: q.v, p }; }
  if (eat('(')) { const e = assign(); need(')'); return e; }
  if (eat('[')) { const l = []; while (!eat(']')) { l.push(assign()); if (!is(']')) need(','); } return { k: 'arr', l, p }; }
  if (eat('{')) { const l = []; while (!eat('}')) { if (eat('...')) l.push({ more: assign() }); else { const g = eat('*'), n = toks[at++]; if (n.t !== 'i' && n.t !== 's') stop(n.p, 'a key was expected'); if (is('(')) l.push({ n: n.v, e: fnBody(params(), g, n.p, n.v) }); else l.push({ n: n.v, e: eat(':') ? assign() : { k: 'id', v: n.v, p: n.p } }); } if (!is('}')) need(','); } return { k: 'obj', l, p }; }
  stop(p, 'not known here'); }
function post() { let e = prim(); for (;;) { const p = cur().p; if (eat('.')) e = { k: 'mem', o: e, n: name(), p }; else if (eat('[')) { const i = assign(); need(']'); e = { k: 'idx', o: e, i, p }; } else if (eat('(')) { const a = []; while (!eat(')')) { a.push(assign()); if (!is(')')) need(','); } e = { k: 'call', f: e, a, p }; } else if (is('++') || is('--')) { at++; e = { k: 'inc', e, by: toks[at - 1].v === '++' ? 1 : -1, p }; } else return e; } }
function unary() { const p = cur().p; if (eat('-')) { const e = unary(); return e.k === 'lit' && typeof e.v === 'number' ? { ...e, v: -e.v } : { k: 'un', op: '-', e, p }; } if (eat('!')) return { k: 'un', op: '!', e: unary(), p }; const e = post(); if (eat('**')) return { k: 'bin', op: '**', a: e, b: unary(), p }; return e; }
const RANK = [['??'], ['||'], ['&&'], ['===', '!=='], ['<', '>', '<=', '>='], ['+', '-'], ['*', '/', '%']];
function bin(r) { if (r === RANK.length) return unary(); let a = bin(r + 1); while (cur().t === 'p' && RANK[r].includes(cur().v)) { const p = cur().p, op = toks[at++].v; a = { k: 'bin', op, a, b: bin(r + 1), p }; } return a; }
function assign() {
  const p = cur().p; if (arrowAhead()) { const l = cur().t === 'i' ? [{ n: name(), d: null }] : params(); need('=>'); return fnBody(l, false, p); } if (is('yield') && cur().t === 'i') { at++; const all = eat('*'); return { k: 'yield', all, e: assign(), p }; }
  const c = bin(0); if (eat('?')) { const a = assign(); need(':'); return { k: 'if?', c, a, b: assign(), p }; } if (cur().t === 'p' && ['=', '+=', '-=', '*=', '/='].includes(cur().v)) { const op = toks[at++].v; if (!['id', 'mem', 'idx'].includes(c.k)) stop(p, 'not something to change'); return { k: 'set', to: c, op: op.slice(0, -1), e: assign(), p }; } return c; }
const block = () => { need('{'); const l = []; while (!eat('}')) l.push(stat()); return { k: 'block', l }; };
function decl() { const let_ = toks[at++].v === 'let', l = []; do { const p = cur().p, n = target(); l.push({ n, e: eat('=') ? assign() : null, p }); } while (eat(',')); return { k: 'decl', let_, l }; }
function stat() {
  const p = cur().p; if (eat(';')) return { k: 'block', l: [] }; if (is('{')) return block(); if (is('const') || is('let')) { const d = decl(); eat(';'); return d; }
  if (is('function')) { at++; const g = eat('*'), n = name(); return { k: 'decl', l: [{ n, e: fnBody(params(), g, p, n), p }] }; }
  if (eat('return')) { const e = is(';') || is('}') ? null : assign(); eat(';'); return { k: 'ret', e, p }; } if (eat('break')) { eat(';'); return { k: 'break', p }; } if (eat('continue')) { eat(';'); return { k: 'continue', p }; }
  if (eat('if')) { need('('); const c = assign(); need(')'); const a = stat(); return { k: 'if', c, a, b: eat('else') ? stat() : null, p }; } if (eat('while')) { need('('); const c = assign(); need(')'); return { k: 'for', c, b: stat(), p }; }
  if (eat('for')) { need('('); if ((is('const') || is('let')) && toks.slice(at, at + 9).some((q, i, l) => q.t === 'i' && q.v === 'of' && !l.slice(0, i).some(r => r.v === '='))) { at++; const n = target(); need('of'); const e = assign(); need(')'); return { k: 'of', n, e, b: stat(), p }; } const i = is(';') ? null : is('let') ? decl() : { k: 'ex', e: assign() }; need(';'); const c = is(';') ? null : assign(); need(';'); const u = is(')') ? null : assign(); need(')'); return { k: 'for', i, c, u, b: stat(), p }; }
  const e = assign(); if (!eat(';') && !is('}')) stop(cur().p, 'a ; was expected'); return { k: 'ex', e, p }; }
const tree = []; while (cur().t !== 'end') tree.push(stat());

/* ---------- the tables ---------- */
const strs = [], strAt = new Map(), str = s => { if (!strAt.has(s)) { strAt.set(s, strs.length); strs.push(s); } return strAt.get(s); }; str('');
for (const w of 'lid low slant size smile deep open pr lidL lidR sizeL sizeR calm jaunty shock cross shout strain huh sorry glad laugh flat world point a bend k0 dx dy rot flip pivot you crest rain snow wind rainbow length'.split(' ')) str(w);   // what main/line*.c asks for by name
const S = ['{ T_UNDEF, 0, { .i = 0 } }'], kept = new Map();   // lists and objects that never change: the first entry tells how many there are
const num = v => { let s = String(+v.toPrecision(12)); return /[.e]/.test(s) ? s : s + '.0'; }, val = (t, u, k = 0) => ({ t, u, k }), put = (kind, l) => { const s = l.map(v => `{ ${v.t}, ${v.k}, { ${v.t === 'T_NUM' ? '.f = ' + num(v.u) : '.i = ' + v.u} } }`), key = kind + s.join(); if (!kept.has(key)) { kept.set(key, S.length); S.push(`{ ${kind}, ${l.length}, { .i = 0 } }`, ...s); } return val(kind, kept.get(key)); };
const data = v => v === null ? val('T_NULL', 0) : v === undefined ? val('T_UNDEF', 0) : typeof v === 'number' ? val('T_NUM', v) : typeof v === 'string' ? val('T_STR', str(v)) : typeof v === 'boolean' ? val('T_BOOL', +v) : Array.isArray(v) ? put('T_SARR', v.map(data)) : put('T_SOBJ', Object.entries(v).map(([k, e]) => ({ ...data(e), k: str(k) })));
const NAT = 'push ground mood see put free jump run say dash burst spring place node mount unmount cl mx rnd add bye clear has turn hump snap lineAt pick but keys anyThing anyAnimal'.split(' '), WN = ['sky', 'blink'], GN = ['spot', 'high', 'left'], MN = 'round floor max min abs sqrt sin cos sign'.split(' ');
const natives = [...NAT, ...WN.map(n => 'W_' + n), ...GN.map(n => 'G_' + n), ...MN.map(n => 'M_' + n)], native = n => natives.indexOf(n), HOST = ['W', 'him', 'F', 'L', 'R', 'H', 'FT', 'props', 'shake', 'line'], METHOD = ['forEach', 'includes', 'filter', 'map', 'push'];
const words = Object.fromEntries(Object.entries({ ...X }).filter(([, v]) => typeof v !== 'function')), KNOWN = { GY: val('T_NUM', STY.ground), 'X': data(words) };

/* ---------- the writer: the tree to steps ---------- */
const OPS = 'CONST INT NIL TRUE FALSE STR FN SOBJ SARR HOST NATIVE LGET LSET UGET GGET GSET PROP SETPROP IDX SETIDX DUP DUP2 POP ARR OBJ MERGE CLOSURE CALL CALLF CALLN CALLM RET YIELD YALL JMP JF JT JFK JTK JNN ADD SUB MUL DIV MOD POW NEG NOT LT GT LE GE EQ NE NEXT DEFAULT'.split(' ');
const code = [], funcs = [], nums = [], globals = new Map(), fixed = new Map(), numAt = v => { let i = nums.indexOf(v); if (i < 0) i = nums.push(v) - 1; return i; };
class Fn {
  constructor(up, node) { this.up = up; this.node = node; this.names = [new Map()]; this.n = 0; this.most = 0; this.c = []; this.d = 0; this.deep = 0; this.caught = []; this.loops = []; }
  op(o, d, ...b) { if (!OPS.includes(o)) throw new Error('no op ' + o); this.c.push(o, ...b.map(v => ({ b: v }))); this.d += d; this.deep = Math.max(this.deep, this.d); }
  w(v) { this.c.push({ w: v }); }
  slot(n, info = {}) { const q = { i: this.n++, ...info }; this.most = Math.max(this.most, this.n); if (n) this.names[this.names.length - 1].set(n, q); return q; }
  open() { this.names.push(new Map()); return this.n; } shut(n) { this.names.pop(); this.n = n; }
  find(n) { for (let i = this.names.length - 1; i >= 0; i--) if (this.names[i].has(n)) return this.names[i].get(n); return null; }
  catch_(n) { const k = this.caught.findIndex(q => q.n === n); if (k >= 0) return k; const here = this.up && this.up.find(n); if (here) { here.caught = true; return this.caught.push({ n, local: here.i }) - 1; } const up = this.up ? this.up.catch_(n) : -1; return up < 0 ? -1 : this.caught.push({ n, up }) - 1; }
  label() { return { l: -1 }; } mark(l) { l.l = this.c.length; this.c.push({ mark: l }); } jump(o, d, l) { this.op(o, d); this.c.push({ to: l }); }
}
function make(f, up) {   // a function, once: where it stands in funcs, and what it keeps of the names around it
  if (f.made) return f.made; const F = new Fn(up, f); for (const q of f.params) { const s = F.slot(typeof q.n === 'string' ? q.n : null); q.s = s; } for (const q of f.params) { if (q.d) { F.op('LGET', 1, q.s.i); const l = F.label(); F.jump('DEFAULT', -1, l); expr(F, q.d); F.op('LSET', 0, q.s.i); F.op('POP', -1); F.mark(l); } if (typeof q.n !== 'string') { F.op('LGET', 1, q.s.i); bind(F, q.n); } }
  statement(F, f.body); F.op('NIL', 1, 0); F.op('RET', -1); if (F.d !== 0) throw new Error('unbalanced ' + F.d + ' ' + text.slice(f.p, f.p + 80));
  const out = [], marks = new Map(); for (const q of F.c) if (typeof q === 'string') out.push(OPS.indexOf(q)); else if ('b' in q) { if (q.b < 0 || q.b > 255) throw new Error('too big a step'); out.push(q.b); } else if ('w' in q) out.push(q.w & 255, q.w >> 8 & 255); else if ('to' in q) { out.push({ to: q.to }, 0); } else marks.set(q.mark, out.length); out.forEach((q, i) => { if (q.to) { const v = marks.get(q.to); out[i] = v & 255; out[i + 1] = v >> 8; } });
  if (F.most > 60 || F.deep > 30) throw new Error('too deep'); funcs.push({ at: code.length, params: f.params.length, locals: F.most, stack: F.deep + 1, gen: f.gen, keeps: F.caught.length }); code.push(...out); return f.made = { i: funcs.length - 1, caught: F.caught };
}
function still(F, e) {   // a thing that is the same every time: it can stay in the flash
  switch (e.k) { case 'lit': return data(e.v); case 'fn': { const m = make(e, F); return m.caught.length ? null : val('T_FN', m.i); } case 'id': return F.find(e.v) || F.up && F.catch_(e.v) >= 0 ? null : fixed.get(e.v) || KNOWN[e.v] || null;
    case 'un': { const v = e.op === '-' && still(F, e.e); return v && v.t === 'T_NUM' ? val('T_NUM', -v.u) : null; }
    case 'mem': { if (e.o.k === 'id' && e.o.v === 'Math' && e.n === 'PI') return data(Math.PI); if (e.o.k === 'id' && e.o.v === 'G' && (e.n === 'things' || e.n === 'animals')) return data([...G[e.n]]); if (e.o.k === 'id' && e.o.v === 'X') { if (!(e.n in words)) stop(e.p, 'no such words'); return data(words[e.n]); } return null; }
    case 'arr': { if (!e.l.length) return null; const l = e.l.map(q => still(F, q)); return l.every(Boolean) ? put('T_SARR', l) : null; } case 'obj': { if (!e.l.length || e.l.some(q => q.more)) return null; const l = e.l.map(q => still(F, q.e)); return l.every(Boolean) ? put('T_SOBJ', l.map((v, i) => ({ ...v, k: str(e.l[i].n) }))) : null; } }
  return null; }
function push(F, v) { switch (v.t) { case 'T_NUM': if (Number.isInteger(v.u) && Math.abs(v.u) < 128) F.op('INT', 1, v.u & 255); else { F.op('CONST', 1); F.w(numAt(v.u)); } break; case 'T_STR': F.op('STR', 1); F.w(v.u); break; case 'T_BOOL': F.op(v.u ? 'TRUE' : 'FALSE', 1); break; case 'T_NULL': F.op('NIL', 1, 1); break; case 'T_UNDEF': F.op('NIL', 1, 0); break; case 'T_FN': F.op('FN', 1); F.w(v.u); break; default: F.op(v.t.slice(2), 1); F.w(v.u); } }
const BIN = { '+': 'ADD', '-': 'SUB', '*': 'MUL', '/': 'DIV', '%': 'MOD', '**': 'POW', '<': 'LT', '>': 'GT', '<=': 'LE', '>=': 'GE', '===': 'EQ', '!==': 'NE' };
function get(F, e) { const q = F.find(e.v); if (q) return F.op('LGET', 1, q.i); const k = F.up ? F.catch_(e.v) : -1; if (k >= 0) return F.op('UGET', 1, k); if (globals.has(e.v)) return F.op('GGET', 1, globals.get(e.v)); if (HOST.includes(e.v)) return F.op('HOST', 1, HOST.indexOf(e.v)); if (NAT.includes(e.v)) return F.op('NATIVE', 1, native(e.v)); stop(e.p, 'no such name'); }
function set(F, e) { const q = F.find(e.v); if (q) { if (!q.let_) stop(e.p, 'this never changes'); if (q.caught && !q.loop) stop(e.p, 'a function has kept it already'); return F.op('LSET', 0, q.i); } if (globals.has(e.v)) return F.op('GSET', 0, globals.get(e.v)); stop(e.p, 'can not be changed here'); }
function nat(e) { if (e.k === 'id' && NAT.includes(e.v)) return native(e.v); if (e.k === 'mem' && e.o.k === 'id') { const p = { W: ['W_', WN], G: ['G_', GN], Math: ['M_', MN] }[e.o.v]; if (p && p[1].includes(e.n)) return native(p[0] + e.n); if (p && e.o.v !== 'W') stop(e.p, 'not known here'); } return -1; }
function expr(F, e) {
  const s = still(F, e); if (s) return push(F, s);
  switch (e.k) {
    case 'id': return get(F, e);
    case 'fn': { const m = make(e, F); F.op('CLOSURE', 1); F.w(m.i); for (const q of m.caught) if ('local' in q) F.c.push({ b: 0 }, { b: q.local }); else F.c.push({ b: 1 }, { b: q.up }); return; }
    case 'arr': for (const q of e.l) expr(F, q); return F.op('ARR', 1 - e.l.length, e.l.length);
    case 'obj': { const first = e.l.findIndex(q => q.more), l = first < 0 ? e.l : e.l.slice(0, first); for (const q of l) expr(F, q.e); F.op('OBJ', 1 - l.length, l.length); for (const q of l) F.w(str(q.n)); for (const q of e.l.slice(l.length)) { if (!q.more) stop(e.p, '...more comes last'); expr(F, q.more); F.op('MERGE', -1); } return; }
    case 'mem': expr(F, e.o); F.op('PROP', 0); return F.w(str(e.n)); case 'idx': expr(F, e.o); expr(F, e.i); return F.op('IDX', -1);
    case 'un': expr(F, e.e); return F.op(e.op === '-' ? 'NEG' : 'NOT', 0);
    case 'bin': { const j = { '&&': 'JFK', '||': 'JTK', '??': 'JNN' }[e.op]; expr(F, e.a); if (j) { const l = F.label(); F.jump(j, -1, l); expr(F, e.b); F.mark(l); return; } expr(F, e.b); return F.op(BIN[e.op], -1); }
    case 'if?': { const a = F.label(), b = F.label(); expr(F, e.c); F.jump('JF', -1, a); expr(F, e.a); F.jump('JMP', -1, b); F.mark(a); expr(F, e.b); F.mark(b); return; }
    case 'set': { const t = e.to, o = e.op && BIN[e.op]; if (t.k === 'id') { if (o) get(F, t); expr(F, e.e); if (o) F.op(o, -1); return set(F, t); } expr(F, t.o); if (t.k === 'mem') { if (o) { F.op('DUP', 1); F.op('PROP', 0); F.w(str(t.n)); } expr(F, e.e); if (o) F.op(o, -1); F.op('SETPROP', -1); return F.w(str(t.n)); } expr(F, t.i); if (o) { F.op('DUP2', 2); F.op('IDX', -1); } expr(F, e.e); if (o) F.op(o, -1); return F.op('SETIDX', -2); }
    case 'inc': { if (e.e.k !== 'id') stop(e.p, 'only a name can be counted up'); get(F, e.e); F.op('DUP', 1); F.op('INT', 1, e.by & 255); F.op('ADD', -1); set(F, e.e); return F.op('POP', -1); }
    case 'yield': if (!F.node.gen) stop(e.p, 'yield outside function*'); expr(F, e.e); return F.op(e.all ? 'YALL' : 'YIELD', 0);
    case 'call': { const n = nat(e.f); if (n >= 0) { for (const a of e.a) expr(F, a); return F.op('CALLN', 1 - e.a.length, n, e.a.length); }
      if (e.f.k === 'mem') { const m = METHOD.indexOf(e.f.n); if (m < 0) stop(e.p, 'not known here'); expr(F, e.f.o); for (const a of e.a) expr(F, a); return F.op('CALLM', -e.a.length, m, e.a.length); }
      const s = still(F, e.f); if (s && s.t === 'T_FN') { for (const a of e.a) expr(F, a); F.op('CALLF', 1 - e.a.length); F.w(s.u); F.c.push({ b: e.a.length }); return; } expr(F, e.f); for (const a of e.a) expr(F, a); return F.op('CALL', -e.a.length, e.a.length); } }
  stop(e.p, 'not known here'); }
function bind(F, n, info) { if (typeof n === 'string') { const s = F.slot(n, info); F.op('LSET', 0, s.i); return F.op('POP', -1); } n.forEach((q, i) => { F.op('DUP', 1); F.op('INT', 1, i); F.op('IDX', -1); bind(F, q, info); }); F.op('POP', -1); }
function statement(F, s) {
  switch (s.k) {
    case 'block': { const n = F.open(); for (const q of s.l) statement(F, q); return F.shut(n); } case 'ex': expr(F, s.e); return F.op('POP', -1);
    case 'decl': for (const q of s.l) { if (q.e) expr(F, q.e); else F.op('NIL', 1, 0); bind(F, q.n, { let_: s.let_ }); } return;
    case 'ret': if (s.e) expr(F, s.e); else F.op('NIL', 1, 0); return F.op('RET', -1);
    case 'if': { const a = F.label(), b = F.label(); expr(F, s.c); F.jump('JF', -1, a); statement(F, s.a); if (s.b) F.jump('JMP', 0, b); F.mark(a); if (s.b) statement(F, s.b); return F.mark(b); }
    case 'for': { const n = F.open(), top = F.label(), on = F.label(), end = F.label(); if (s.i) { statement(F, s.i); for (const q of F.names[F.names.length - 1].values()) q.loop = true; } F.mark(top); if (s.c) { expr(F, s.c); F.jump('JF', -1, end); } F.loops.push([on, end]); statement(F, s.b); F.loops.pop(); F.mark(on); if (s.u) { expr(F, s.u); F.op('POP', -1); } F.jump('JMP', 0, top); F.mark(end); return F.shut(n); }
    case 'of': { const n = F.open(), l = F.slot(), i = F.slot(), top = F.label(), end = F.label(); expr(F, s.e); F.op('LSET', 0, l.i); F.op('POP', -1); F.op('INT', 1, 0); F.op('LSET', 0, i.i); F.op('POP', -1); F.mark(top); F.op('NEXT', 1, l.i); F.c.push({ to: end }); const m = F.open(); bind(F, s.n); F.loops.push([top, end]); statement(F, s.b); F.loops.pop(); F.shut(m); F.jump('JMP', 0, top); F.mark(end); F.op('LGET', 1, l.i); F.d--; F.c.splice(-2, 2); return F.shut(n); }
    case 'break': case 'continue': { const l = F.loops[F.loops.length - 1]; if (!l) stop(s.p, 'not in a loop'); return F.jump('JMP', 0, l[s.k === 'break' ? 1 : 0]); } }
  throw new Error('statement ' + s.k); }
// the names outside every function: what changes is a global; everything else has to be the same every time
const top = new Fn(null, { gen: false }), later = []; for (const s of tree) { if (s.k !== 'decl') throw new Error('only names can stand outside the functions'); for (const q of s.l) if (s.let_) globals.set(q.n, globals.size); }
{ const todo = tree.filter(s => !s.let_).flatMap(s => s.l), look = n => { const q = todo.find(t => t.n === n); if (!q || q.doing) return; q.doing = true; const v = still(top, q.e); if (!v) stop(q.p, 'has to be the same every time'); fixed.set(n, v); };
  // a function may name one that comes later: their places are given out first
  const real = fixed.get.bind(fixed); fixed.get = n => { if (!real(n)) look(n); return real(n) || later.find(l => l.n === n)?.v; }; const mk = make; for (const q of todo) if (q.e.k === 'fn') { funcs.push(null); later.push({ n: q.n, v: val('T_FN', funcs.length - 1), q }); }
  for (const l of later) { const n = funcs.length, m = mk(l.q.e, top); if (m.caught.length) stop(l.q.p, 'keeps something'); funcs[l.v.u] = funcs[m.i]; l.q.e.made = { i: l.v.u, caught: [] }; fixed.set(l.n, l.v); l.q.doing = true; } for (const q of todo) look(q.n); }

/* ---------- the drawings ---------- */
const pts = [], glyph = [], setOf = { T: G.things, A: G.animals, H: G.hats, S: G.skies }, spotsOf = []; const Q = 32;   // a point is kept in 32nds
for (const [set, l] of Object.entries(setOf)) for (const n of l) { const p = G.get(set, n), eyes = set === 'A' ? G.spot(n, 1) : set === 'T' && G.eyed[n] || [], two = set === 'A' ? [G.spot(n, 2), G.spot(n, 3)] : [[0, 0], [0, 0]]; const f = v => { const q = Math.round(v * Q); if (Math.abs(q) > 32767) throw new Error('too big ' + n); return q; };
  glyph.push(`{ ${str(n)}, '${set}', ${eyes.length}, ${pts.length / 2}, ${p.length}, { ${[...eyes.flat(), 0, 0, 0, 0].slice(0, 4).join(', ')} }, { ${two[0].join(', ')} }, { ${two[1].join(', ')} }, ${num(G.left(set, n))}, ${num(G.right(set, n))}, ${num(G.high(set, n))} }`); for (const [x, y] of p) pts.push(f(x), f(y)); }
data([...G.things]); data([...G.animals]);

/* ---------- out ---------- */
const o = [], q = s => JSON.stringify(s), rows = (l, n) => { const r = []; for (let i = 0; i < l.length; i += n) r.push('  ' + l.slice(i, i + n).join(', ')); return r.join(',\n'); }, sha = f => crypto.createHash('sha256').update(src[f]).digest('hex');
const plain = strs.map((s, i) => [s, i]).filter(([s]) => /^[A-Za-z_]\w*$/.test(s));
o.push("/* line_data.h - made by tools/line_data.mjs from the app's shared/line-things.js, line-words.js, line-story.js and styles.js (line). Do not edit by hand. */", ...['line-things.js', 'line-words.js', 'line-story.js'].map(f => `/* SHA-256 of shared/${f}: ${sha(f)} */`), '#pragma once', '#include <stdint.h>', '#include <stdbool.h>');
o.push(`/* the numbers of shared/styles.js line */`, ...['ground', 'half'].map(k => `#define LINE_${k.toUpperCase()} ${num(STY[k])}`), `#define LINE_WIDE ${num(STY.wide)}`, `#define LINE_HZ ${STY.hz}`, `#define LINE_HZ_SMALL ${STY.hz_small}`, `#define LINE_FPS ${STY.fps}`, `#define LINE_FPS_SMALL ${STY.fps_small}`, `#define LINE_WORDS_Y ${STY.words_y}`, `#define LINE_WORDS_ROW ${STY.words_row}`, `#define LINE_WORDS_MOST ${STY.words_most}`, `#define LINE_WORDS_EDGE ${STY.words_edge}`, `#define LINE_PAUSE_MS ${STY.pause_ms}`, `#define LINE_ALONE ${STY.alone}`);
o.push('#ifdef LINE_DATA_HERE   /* only main/line_vm.c has the tables themselves */', `enum { ${OPS.map(n => 'OP_' + n).join(', ')} };`, `enum { ${HOST.map(n => 'HOST_' + n).join(', ')} };`, `enum { ${METHOD.map(n => 'ME_' + n).join(', ')} };`, `#define LINE_NATIVES(X) ${natives.map(n => `X(${n})`).join(' ')}`, `#define LINE_GLOBALS ${globals.size}`, `#define LINE_PLOTS_AT ${fixed.get('PLOTS').u}`, `#define LINE_STORY_FN ${fixed.get('story').u}`, `#define LINE_THINGS_AT ${data([...G.things]).u}`, `#define LINE_ANIMALS_AT ${data([...G.animals]).u}`);
o.push(`static const uint8_t LINE_CODE[${code.length}] = {\n${rows(code, 40)} };`, `static const line_fn LINE_FN[${funcs.length}] = {   /* where it starts, arguments, names, room for working, whether it yields, how many names it keeps */\n${rows(funcs.map(f => `{ ${f.at}, ${f.params}, ${f.locals}, ${f.stack}, ${+f.gen}, ${f.keeps} }`), 8)} };`, `static const real LINE_NUM[${nums.length}] = { ${nums.map(num).join(', ')} };`, `static const line_val LINE_S[${S.length}] = {\n${rows(S, 6)} };`);
o.push(`static const line_glyph LINE_G[${glyph.length}] = {\n  ${glyph.join(',\n  ')} };`, `static const int16_t LINE_P[${pts.length}] = {\n${rows(pts, 32)} };`, `static const char *const LINE_STR[${strs.length}] = {\n${rows(strs.map(q), 8)} };`, '#endif', `#define LINE_STRS ${strs.length}`, `enum { ${plain.map(([s, i]) => `S_${s} = ${i}`).join(', ')} };`);
console.log(o.join('\n')); console.error(`steps ${code.length} B, functions ${funcs.length}, words ${strs.length}, kept ${S.length} (${S.length * 8} B), points ${pts.length / 2} (${pts.length * 2} B), numbers ${nums.length}`);
