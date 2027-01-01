/* js2cpp.mjs: the web app's own scripts as C++ for a puck: node js2cpp.mjs <name> <out.cpp> <script.js>...
   What it writes runs on main/js/jsrt.h. It knows as much of JavaScript as js/ uses in the pages that go to the device, and stops with the line of anything else.
   A number stays a plain float or int wherever the script can only mean a number there; that is most of the work of a picture. The parser is acorn. */
import fs from 'fs'; import path from 'path'; import { createRequire } from 'module';
const require = createRequire(import.meta.url), acorn = require(process.env.ACORN || '/opt/node-tools/node_modules/acorn');
const [, , NAME, OUT, ...FILES] = process.argv;
const METHODS = ['map', 'filter', 'forEach', 'reduce', 'find', 'findIndex', 'flatMap', 'some', 'every', 'sort', 'slice', 'concat', 'push', 'pop', 'shift', 'unshift', 'join', 'includes', 'indexOf', 'reverse', 'keys', 'fill', 'splice', 'padStart', 'toString', 'trim', 'toFixed', 'toUpperCase', 'toLowerCase', 'split', 'startsWith', 'charAt', 'replace',
  'beginPath', 'closePath', 'moveTo', 'lineTo', 'quadraticCurveTo', 'bezierCurveTo', 'arc', 'ellipse', 'roundRect', 'rect', 'fillStroke', 'stroke', 'clip', 'save', 'restore', 'translate', 'rotate', 'scale', 'fillRect', 'clearRect', 'fillText', 'measureText', 'setTransform', 'createRadialGradient', 'createLinearGradient', 'addColorStop', 'setLineDash', 'getItem', 'setItem', 'removeItem', 'drawImage', 'strokeRect'];
if (NAME === '--methods') { fs.writeFileSync(OUT, `/* made by tools/js2cpp.mjs --methods */\n#pragma once\nenum { M_none = -1, ${METHODS.map(m => 'M_' + m).join(', ')} };\n`); process.exit(0); }
const words = new Map(), W = s => { if (!words.has(s)) words.set(s, words.size); return `W[${words.get(s)}]`; }, cstr = s => '"' + [...Buffer.from(s, 'utf8')].map(b => b < 32 || b > 126 ? '\\' + b.toString(8).padStart(3, '0') : b === 34 || b === 92 ? '\\' + String.fromCharCode(b) : String.fromCharCode(b)).join('').replace(/\?\?/g, '?\\?') + '"';
const OVER = { 'avatar-draw.js': { tint: 'js_tint', lum: 'js_lum' }, 'avatar-parts.js': { dice: 'js_dice' }, 'avatar-body.js': { add: 'js_add3', sub: 'js_sub3', dot: 'js_dot3', len: 'js_len3', cross: 'js_cross3', mid: 'js_mid3', unit: 'js_unit3', pull: 'js_pull3', spring: 'js_spring3', after: 'js_after3' } };   // what jsrt.cpp does itself, the same but quicker or finer: colours as numbers, dice that need more than 24 bits, and the sums with three numbers, hundreds of them in a picture
const SKIP = { 'avatar-round.js': ['AVATAR_ROUND'] };   // what only a page on the web has
let sites = 0, fnN = 0, tmpN = 0, file = ''; const outFns = [], protos = [], globals = [], starts = [], tmp = (p = 't') => p + '_' + ++tmpN;
const die = (n, why) => { throw new Error(`${file}:${n.loc.start.line}:${n.loc.start.column}: ${why}`); };
const IDENT = s => s.replace(/\$/g, '_S_');

/* A long table that a script begins with is made piece by piece, each by a function of its own: in one it needs its whole size on the stack, and the stack of a page on the device has 32 KB */
const PIECE = 600; let pieces = 0;
function apart(body) {
  const known = /\b(?:js_objlit|js_arr|KT|Vs|S|W|N|B|float|nullptr|true|false|UNDEF|\d[\w.]*)\b|[\s()[\]{},+.*\/-]/g, open = /\b(?:js_objlit|js_arr)\(/g; let out = '', at = 0, m;
  while ((m = open.exec(body))) {
    let d = 0, i = m.index + m[0].length - 1; for (; i < body.length; i++) { if (body[i] === '(') d++; else if (body[i] === ')' && !--d) break; }
    const head = body.slice(at, m.index + m[0].length), whole = m[0] + body.slice(m.index + m[0].length, i + 1); if (whole.length <= PIECE) { out += head + body.slice(m.index + m[0].length, i + 1); at = open.lastIndex = i + 1; continue; }
    const small = m[0] + apart(body.slice(m.index + m[0].length, i + 1)), name = 'part' + ++pieces; if (small.replace(known, '').replace(/part\d+/g, '')) out += head + small.slice(m[0].length);
    else { protos.push(`static V ${name}(void);`); outFns.push(`static __attribute__((noinline)) V ${name}(void) { return ${small}; }`); out += head.slice(0, -m[0].length) + name + '()'; }
    at = open.lastIndex = i + 1;
  }
  return out + body.slice(at);
}

/* ---------- who is who: every name to its variable, every function to what it needs from outside ---------- */
class Scope { constructor(up, fn, node) { this.up = up; this.fn = fn; this.node = node; this.vars = new Map(); } find(n) { for (let s = this; s; s = s.up) if (s.vars.has(n)) return s.vars.get(n); return null; } }
const FNS = new Set(['FunctionDeclaration', 'FunctionExpression', 'ArrowFunctionExpression']);
function analyse(ast) {
  const all = [], fns = [];
  const newFn = (node, up) => { const f = { node, id: ++fnN, up, free: new Set(), returns: [], ret: 'n', module: false }; node.$fn = f; fns.push(f); return f; };
  const declare = (scope, name, kind, node, init) => { const old = scope.vars.get(name); if (old) return old; const v = { name, kind, scope, fn: scope.fn, node, init, sets: [], uses: [], caught: [], c: IDENT(name) + '_' + ++tmpN, t: null, end: node.end }; scope.vars.set(name, v); all.push(v); return v; };
  const names = (p, f) => { if (!p) return; if (p.type === 'Identifier') f(p); else if (p.type === 'ObjectPattern') p.properties.forEach(q => names(q.type === 'RestElement' ? q.argument : q.value, f)); else if (p.type === 'ArrayPattern') p.elements.forEach(q => names(q, f)); else if (p.type === 'AssignmentPattern') names(p.left, f); else if (p.type === 'RestElement') names(p.argument, f); else if (p.type !== 'MemberExpression') die(p, p.type); };
  const hoist = (body, scope) => { for (const s of body) { if (s.type === 'FunctionDeclaration') { const v = declare(scope, s.id.name, 'function', s, s); v.sets.push(s); s.$var = v; v.isFn = s; } else if (s.type === 'VariableDeclaration') for (const d of s.declarations) names(d.id, p => { p.$var = declare(scope, p.name, s.kind, d, d.id.type === 'Identifier' ? d.init : null); p.$var.end = d.end; if (d.id.type !== 'Identifier') p.$var.pattern = d; }); } };
  const use = (id, scope, set) => { const v = scope.find(id.name); id.$var = v; if (!v) return; id.$in = scope.fn; if (set) v.sets.push(set); else v.uses.push(id); if (v.fn !== scope.fn) { for (let f = scope.fn; f && f !== v.fn; f = f.up) { f.free.add(v); if (f.up === v.fn) v.caught.push(f); } } };
  const pattern = (p, scope, decl) => { if (!p) return; if (p.type === 'Identifier') { if (!decl) use(p, scope, p); } else if (p.type === 'ObjectPattern') p.properties.forEach(q => { if (q.type === 'RestElement') return pattern(q.argument, scope, decl); if (q.computed) walk(q.key, scope); pattern(q.value, scope, decl); }); else if (p.type === 'ArrayPattern') p.elements.forEach(q => pattern(q, scope, decl)); else if (p.type === 'AssignmentPattern') { walk(p.right, scope); pattern(p.left, scope, decl); } else if (p.type === 'RestElement') pattern(p.argument, scope, decl); else walk(p, scope); };
  function fnBody(node, scope, f) { const s = new Scope(scope, f, node); node.$scope = s; for (const p of node.params) names(p, id => { id.$var = declare(s, id.name, 'param', id, null); id.$var.end = node.start; id.$var.isParam = true; }); for (const p of node.params) pattern(p, s, true);
    if (node.body.type === 'BlockStatement') { hoist(node.body.body, s); node.body.$scope = s; node.body.body.forEach(b => walk(b, s)); } else { f.returns.push(node.body); walk(node.body, s); } }
  function walk(n, scope, parent) {
    if (!n) return; n.$p = parent;
    switch (n.type) {
      case 'Program': hoist(n.body, scope); n.body.forEach(b => walk(b, scope, n)); return;
      case 'FunctionDeclaration': case 'FunctionExpression': case 'ArrowFunctionExpression': { const f = newFn(n, scope.fn); fnBody(n, scope, f); return; }
      case 'BlockStatement': { const s = new Scope(scope, scope.fn, n); n.$scope = s; hoist(n.body, s); n.body.forEach(b => walk(b, s, n)); return; }
      case 'VariableDeclaration': for (const d of n.declarations) { pattern(d.id, scope, true); walk(d.init, scope, d); } return;
      case 'ForStatement': case 'ForOfStatement': case 'ForInStatement': { const s = new Scope(scope, scope.fn, n); n.$scope = s; const i = n.type === 'ForStatement' ? n.init : n.left; if (i && i.type === 'VariableDeclaration') { hoist([i], s); if (n.type !== 'ForStatement') i.declarations.forEach(d => names(d.id, p => { p.$var.loop = n; p.$var.init = null; })); } if (n.type === 'ForStatement') { walk(n.init, s, n); walk(n.test, s, n); walk(n.update, s, n); } else { if (i.type === 'VariableDeclaration') i.declarations.forEach(d => pattern(d.id, s, true)); else pattern(i, s, false); walk(n.right, s, n); } walk(n.body, s, n); return; }
      case 'Identifier': use(n, scope); return;
      case 'MemberExpression': walk(n.object, scope, n); if (n.computed) walk(n.property, scope, n); return;
      case 'Property': if (n.computed) walk(n.key, scope, n); walk(n.value, scope, n); return;
      case 'AssignmentExpression': if (n.left.type === 'Identifier') { use(n.left, scope, n); if (n.operator !== '=') n.left.$var && n.left.$var.uses.push(n.left); n.left.$p = n; } else if (n.left.type === 'MemberExpression') walk(n.left, scope, n); else pattern(n.left, scope, false); walk(n.right, scope, n); return;
      case 'UpdateExpression': if (n.argument.type === 'Identifier') { use(n.argument, scope, n); n.argument.$var.uses.push(n.argument); n.argument.$p = n; } else walk(n.argument, scope, n); return;
      case 'ReturnStatement': scope.fn.returns.push(n.argument); walk(n.argument, scope, n); return;
      case 'TryStatement': walk(n.block, scope, n); return;
      case 'SwitchStatement': case 'LabeledStatement': case 'ClassDeclaration': case 'AwaitExpression': case 'YieldExpression': case 'ThisExpression': case 'NewExpression': die(n, 'not known: ' + n.type);
    }
    for (const k in n) { if (k[0] === '$' || k === 'loc') continue; const c = n[k]; if (Array.isArray(c)) c.forEach(x => x && x.type && walk(x, scope, n)); else if (c && typeof c.type === 'string') walk(c, scope, n); }
  }
  const root = newFn({ type: 'Program', params: [] }, null); root.module = true; const top = new Scope(null, root, ast); walk(ast, top); return { all, fns, root, top };
}

/* ---------- the types: 'i' a whole number, 'n' a number, 'b' yes or no, 'v' anything ---------- */
const MATH1 = { sin: 'sinf', cos: 'cosf', tan: 'tanf', sqrt: 'sqrtf', abs: 'fabsf', exp: 'expf', log: 'logf', floor: 'floorf', ceil: 'ceilf', round: 'rnd', sign: 'sgn', atan: 'atanf', asin: 'asinf', acos: 'acosf', trunc: 'truncf' };
const isMath = n => n.type === 'CallExpression' && n.callee.type === 'MemberExpression' && !n.callee.computed && n.callee.object.type === 'Identifier' && n.callee.object.name === 'Math' && !n.callee.object.$var;
const isNum = t => t === 'n' || t === 'i', join = (a, b) => a === b ? a : isNum(a) && isNum(b) ? 'n' : 'v';
const CONST = v => v.sets.length === (v.isFn ? 1 : 0) && (v.kind === 'const' || v.isFn);
const fnOf = v => !v ? null : v.isFn && v.sets.length === 1 ? v.isFn : v.kind === 'const' && v.init && FNS.has(v.init.type) && !v.sets.length ? v.init : null;
/* What is known before the page runs: a number, a function, or an object that a script hands on as window.NAME, also by the names that other scripts give to what is in it. Nobody changes those objects */
const EXPORTS = new Map();
function known_(n) {
  if (!n) return null; switch (n.type) {
    case 'Literal': return typeof n.value === 'number' ? { num: n.value } : null; case 'UnaryExpression': { const a = n.operator === '-' && known_(n.argument); return a && a.num !== undefined ? { num: -a.num } : null; }
    case 'BinaryExpression': { const a = known_(n.left), b = a && a.num !== undefined && known_(n.right); if (!b || b.num === undefined) return null; const v = { '+': a.num + b.num, '-': a.num - b.num, '*': a.num * b.num, '/': a.num / b.num }[n.operator]; return v === undefined || !isFinite(v) ? null : { num: v }; }
    case 'FunctionDeclaration': case 'FunctionExpression': case 'ArrowFunctionExpression': return { fn: n }; case 'ObjectExpression': return n.$handed ? { obj: n } : null;
    case 'Identifier': { const v = n.$var; if (!v) return null; if (v.known === undefined) { v.known = null; const f = fnOf(v); if (f) v.known = { fn: f, v }; else if (v.kind === 'const' && !v.sets.length && !v.loop && !v.isParam) v.known = v.pattern ? taken(v.pattern.id, v.pattern.init, v) : known_(v.init); } return v.known; }
    case 'MemberExpression': { if (n.computed) return null; if (n.object.type === 'Identifier' && !n.object.$var) return n.object.name === 'Math' ? n.property.name === 'PI' ? { num: Math.PI } : null : n.object.name === 'window' && EXPORTS.has(n.property.name) ? known_(EXPORTS.get(n.property.name)) : null; const o = known_(n.object); return o && o.obj ? prop(o.obj, n.property.name) : null; }
  } return null; }
const prop = (o, k) => { const p = o.properties.find(q => q.type === 'Property' && !q.computed && q.kind === 'init' && (q.key.name || q.key.value) === k); if (!p) return null; if (p.value.type === 'ObjectExpression') p.value.$handed = true; const r = known_(p.value); return r && r.fn && r.v && !r.v.global ? null : r; };
function taken(p, init, v) {   // what the name v stands for in const { a, b: v } = init or const [v, w] = Array(16).keys()
  if (p.type === 'ObjectPattern') { const o = known_(init), q = p.properties.find(x => x.type === 'Property' && !x.computed && x.value.type === 'Identifier' && x.value.$var === v); return o && o.obj && q ? prop(o.obj, q.key.name || q.key.value) : null; }
  if (p.type === 'ArrayPattern' && init && init.type === 'CallExpression' && init.callee.type === 'MemberExpression' && init.callee.property.name === 'keys' && init.callee.object.type === 'CallExpression' && init.callee.object.callee.name === 'Array') { const i = p.elements.findIndex(e => e && e.type === 'Identifier' && e.$var === v); return i >= 0 ? { num: i } : null; } return null; }
const sure = n => { const k = n.type === 'Identifier' || n.type === 'MemberExpression' ? known_(n) : null; return k && k.num !== undefined ? k.num : undefined; };   // the number that a name or a name of an object always stands for
const whole = v => Number.isInteger(v) && Math.abs(v) < 1e6;
const direct = callee => { const k = known_(callee); if (!k || !k.fn || !k.fn.$fn) return null; const f = k.fn.$fn; return callee.type === 'Identifier' && callee.$var.fn === (k.v || {}).fn && k.v === callee.$var || ![...f.free].some(v => !v.global) ? f : null; };   // the function that is called, where that is sure
function typeOf(n) {
  if (!n) return 'v';
  switch (n.type) {
    case 'Literal': return typeof n.value === 'number' ? Number.isInteger(n.value) && Math.abs(n.value) < 1e6 && !/[.e]/i.test(n.raw) ? 'i' : 'n' : typeof n.value === 'boolean' ? 'b' : 'v';
    case 'Identifier': { const k = sure(n); return k !== undefined ? whole(k) ? 'i' : 'n' : n.$var ? n.$var.t : 'v'; }
    case 'UnaryExpression': return n.operator === '-' || n.operator === '+' ? typeOf(n.argument) === 'i' && n.operator === '-' ? 'i' : 'n' : n.operator === '!' ? 'b' : n.operator === '~' ? 'n' : 'v';
    case 'BinaryExpression': { const a = typeOf(n.left), b = typeOf(n.right); if (['<', '>', '<=', '>=', '==', '===', '!=', '!==', 'in'].includes(n.operator)) return 'b'; if (n.operator === '+') return a === 'i' && b === 'i' ? 'i' : (isNum(a) || a === 'b') && (isNum(b) || b === 'b') ? 'n' : 'v'; if (['-', '*', '%'].includes(n.operator)) return a === 'i' && b === 'i' ? 'i' : 'n'; return 'n'; }
    case 'LogicalExpression': { const a = typeOf(n.left), b = typeOf(n.right); return join(a, b); }
    case 'ConditionalExpression': return join(typeOf(n.consequent), typeOf(n.alternate));
    case 'SequenceExpression': return typeOf(n.expressions[n.expressions.length - 1]);
    case 'AssignmentExpression': if (n.operator === '=') return typeOf(n.right); return n.operator === '+=' ? typeOf({ type: 'BinaryExpression', operator: '+', left: n.left, right: n.right }) : typeOf({ type: 'BinaryExpression', operator: n.operator.slice(0, -1), left: n.left, right: n.right });
    case 'UpdateExpression': return typeOf(n.argument) === 'i' ? 'i' : 'n';
    case 'CallExpression': if (isMath(n)) return 'n'; { const f = direct(n.callee); if (f) return f.ret; } if (n.callee.type === 'MemberExpression' && !n.callee.computed && ['test', 'isArray'].includes(n.callee.property.name)) return 'b'; return 'v';
    case 'MemberExpression': { const k = sure(n); if (k !== undefined) return whole(k) ? 'i' : 'n'; } if (n.object.type === 'Identifier' && n.object.name === 'Math' && !n.object.$var) return 'n'; if (!n.computed && n.property.name === 'length') return 'n'; return 'v';
  } return 'v';
}
function numericUse(id) {   // may this use of a name be read as a number, whatever is in it?
  const p = id.$p; if (!p) return false; switch (p.type) {
    case 'BinaryExpression': if (['-', '*', '/', '%', '**', '<', '>', '<=', '>=', '|', '&', '^', '>>', '<<', '>>>'].includes(p.operator)) return true; if (p.operator === '+') { const o = p.left === id ? p.right : p.left; return isNum(typeOf(o)); } if (p.operator === '===' || p.operator === '!==') return isNum(typeOf(p.left === id ? p.right : p.left)); return false;
    case 'UnaryExpression': return p.operator === '-' || p.operator === '+'; case 'UpdateExpression': return true;
    case 'CallExpression': { if (isMath(p)) return true; const f = direct(p.callee), i = p.arguments.indexOf(id); if (f && i >= 0) { const q = f.node.params[i], v = q && (q.type === 'AssignmentPattern' ? q.left : q); return !!(v && v.type === 'Identifier' && v.$var && isNum(v.$var.t)); } return false; }
    case 'MemberExpression': return p.computed && p.property === id; case 'AssignmentExpression': return p.left === id ? true : p.left.type === 'Identifier' && p.left.$var && isNum(p.left.$var.t);
    case 'ConditionalExpression': return p.test !== id && (isNum(typeOf(p)) && numericSink(p)); case 'ReturnStatement': case 'ArrowFunctionExpression': return true;
    case 'VariableDeclarator': return p.id.type === 'Identifier' && isNum(p.id.$var.t); case 'SequenceExpression': return true; case 'AssignmentPattern': return true; case 'LogicalExpression': return isNum(typeOf(p)) && numericSink(p);
  } return false; }
const numericSink = p => { const id = p, q = p.$p; if (!q) return true; if (['ReturnStatement', 'ArrowFunctionExpression', 'ConditionalExpression', 'LogicalExpression', 'VariableDeclarator', 'BinaryExpression', 'CallExpression', 'AssignmentExpression', 'UnaryExpression', 'MemberExpression', 'SequenceExpression'].includes(q.type)) return true; return false; };
const softly = v => { const k = v.init ? typeOf(v.init) : 'v'; return k !== 'v' ? k : v.uses.every(numericUse) ? 'n' : 'v'; };   // it is used as a number everywhere, and for sums somewhere: then a number is all that has to be kept
const HARD = new Set(['-', '*', '/', '%', '**', '<', '>', '<=', '>=']);
function types(A) {
  for (const v of A.all) { v.t = 'v'; if (v.isParam) { const p = v.scope.node.params.find(q => q === v.node || (q.type === 'AssignmentPattern' && q.left === v.node)); if (p) { v.t = 'n'; v.def = p.type === 'AssignmentPattern' ? p.right : null; v.hard = v.uses.some(id => id.$p && id.$p.type === 'BinaryExpression' && HARD.has(id.$p.operator)); if (!v.hard && !(v.def && isNum(typeOf(v.def)))) v.t = 'v'; } } else if (!v.isFn && !v.pattern && !v.loop && v.init) v.t = 'i'; if (!v.isParam && !v.isFn && v.kind !== 'var' && (v.pattern || v.loop || v.init) && v.uses.some(id => id.$p && id.$p.type === 'BinaryExpression' && ['-', '*', '/', '%', '**'].includes(id.$p.operator))) { v.soft = true; v.t = 'n'; } }
  for (const f of A.fns) f.ret = f.returns.length && f.returns.every(Boolean) ? 'i' : 'v';
  for (let again = true, n = 0; again && n < 60; n++) { again = false; const low = (o, k, t) => { if (o[k] !== t) { o[k] = t; again = true; } };
    for (const v of A.all) { if (v.t === 'v') continue; let t = v.t;
      if (v.isParam) { if (v.def && !isNum(typeOf(v.def))) t = 'v'; if (t !== 'v' && !v.uses.every(numericUse)) t = 'v'; for (const s of v.sets) if (s.type === 'AssignmentExpression' ? !isNum(typeOf(s)) : s.type !== 'UpdateExpression') t = 'v'; }
      else { const i = v.soft ? softly(v) : typeOf(v.init); t = isNum(i) ? join(t, i) : i === 'b' && !v.sets.length ? 'b' : 'v'; if (t !== 'v') for (const s of v.sets) { if (s.type === 'UpdateExpression') continue; if (s.type !== 'AssignmentExpression') { t = 'v'; break; } const k = typeOf(s); t = isNum(k) ? join(t, k) : 'v'; if (t === 'v') break; } }
      if (t !== v.t) low(v, 't', t); }
    for (const f of A.fns) { if (f.ret === 'v') continue; let t = f.ret; for (const r of f.returns) { const k = typeOf(r); t = isNum(k) ? join(t, k) : k === 'b' && f.returns.every(q => typeOf(q) === 'b') ? 'b' : 'v'; if (t === 'v') break; } if (t !== f.ret) low(f, 'ret', t); } }
  // what a function without a name of its own gives is always a value
  for (const v of A.all) if (v.isParam && v.scope.node.$fn && v.scope.node.$fn.wrap) v.t = v.t;
}
const CT = { i: 'int', n: 'float', b: 'bool', v: 'V' };

/* ---------- the code ---------- */
let cur = null;   // the function being written
const site = k => { W(k); places.push(words.get(k)); return sites++; }; const places = [];   // a place that reads or writes a name of an object: which name, and where in the object it was found last
const name = v => v.global ? v.c : cur !== v.fn ? envName(v) : v.boxed ? `${v.c}->v[0]` : v.c;
function envName(v) { const i = [...cur.free].filter(needs).indexOf(v); if (i < 0) throw new Error('not in reach: ' + v.name); const e = v.boxed ? `E[${i}].o->v[0]` : `E[${i}]`; return v.t === 'v' || v.t === 'b' && false ? e : v.t === 'b' ? `tru(${e})` : v.boxed || true ? `num(${e})` : e; }
const rawBox = v => cur === v.fn ? v.c : `E[${[...cur.free].filter(needs).indexOf(v)}].o`;
const needs = v => !v.global;
const asV = n => { const t = typeOf(n), c = ex(n); return t === 'v' ? c : t === 'b' ? `B(${c})` : t === 'i' ? `N((float)(${c}))` : `N(${c})`; };
const asN = n => { const t = typeOf(n), c = ex(n); return t === 'n' ? c : t === 'i' ? `(float)(${c})` : t === 'v' ? numOf(c) : `num(${c})`; };
const asB = n => { const t = typeOf(n); if (n.type === 'LogicalExpression' && n.operator !== '??') return `(${asB(n.left)} ${n.operator} ${asB(n.right)})`; if (n.type === 'UnaryExpression' && n.operator === '!') return `!${asB(n.argument)}`; const c = ex(n); return t === 'b' ? `(${c})` : `tru(${c})`; };
const as = (n, t) => t === 'v' ? asV(n) : t === 'b' ? asB(n) : t === 'i' ? typeOf(n) === 'i' ? ex(n) : `(int)(${asN(n)})` : asN(n);
const numOf = c => { const m = /^(idx|get)\(/.exec(c); if (!m) return `num(${c})`; let d = 0, i = 0; for (; i < c.length; i++) { if (c[i] === '(') d++; else if (c[i] === ')' && !--d) break; } return i === c.length - 1 ? m[1] + 'n' + c.slice(3) : `num(${c})`; };   // the number that is read there, in one step
const conv = (c, from, to) => from === to ? c : to === 'v' ? `val(${c})` : to === 'n' ? from === 'i' ? `(float)(${c})` : from === 'v' ? numOf(c) : `num(${c})` : to === 'b' ? `tru(${c})` : `(int)num(${c})`;
const calls = n => { let y = false; (function w(x) { if (!x || y || typeof x !== 'object') return; if (x.type === 'CallExpression' && !isMath(x) || x.type === 'AssignmentExpression' || x.type === 'UpdateExpression') { y = true; return; } if (FNS.has(x.type)) return; for (const k in x) if (k[0] !== '$' && k !== 'loc') { const c = x[k]; if (Array.isArray(c)) c.forEach(w); else if (c && typeof c.type === 'string') w(c); } })(n); return y; };
const vlist = args => args.length ? `Vs({ ${args.map(asV).join(', ')} })` : 'nullptr';
const hasSpread = l => l.some(a => a && a.type === 'SpreadElement');
const spreadArr = l => { const t = tmp(); return `({ V ${t} = js_arr(nullptr, 0); ${l.map(a => a.type === 'SpreadElement' ? `js_push_all(${t}, ${asV(a.argument)});` : `js_push(${t}, ${asV(a)});`).join(' ')} ${t}; })`; };
function floatLit(v) { if (!isFinite(v)) return v > 0 ? 'INFINITY' : '-INFINITY'; let s = String(Math.fround(v) === v ? v : v); if (!/[.e]/.test(s)) s += '.'; return s + 'f'; }
function closure(f) { const free = [...f.free].filter(needs); return `js_fn(w${f.id}, ${free.length ? `Vs({ ${free.map(v => v.boxed ? `O(${rawBox(v)})` : conv(name(v), v.t, 'v')).join(', ')} })` : 'nullptr'}, ${free.length})`; }
function fnValue(n) { writeFn(n.$fn); return closure(n.$fn); }
function binary(op, a, b, n) {
  const ta = typeOf(a), tb = typeOf(b);
  if (op === '+') { const t = typeOf(n); if (t === 'i') return `(${ex(a)} + ${ex(b)})`; if (t === 'n') return `(${asN(a)} + ${asN(b)})`; return `js_add(${ta === 'v' || ta === 'b' ? asV(a) : asN(a)}, ${tb === 'v' || tb === 'b' || ta !== 'v' && ta !== 'b' && false ? asV(b) : asN(b)})`; }
  if (['-', '*'].includes(op)) return typeOf(n) === 'i' ? `(${ex(a)} ${op} ${ex(b)})` : `(${asN(a)} ${op} ${asN(b)})`; if (op === '/') return `(${asN(a)} / ${asN(b)})`; if (op === '%') return ta === 'i' && tb === 'i' ? `(${ex(a)} % ${ex(b)})` : `fmodf(${asN(a)}, ${asN(b)})`; if (op === '**') return `powr(${asN(a)}, ${asN(b)})`;
  if (['<', '>', '<=', '>='].includes(op)) return ta === 'i' && tb === 'i' ? `(${ex(a)} ${op} ${ex(b)})` : `(${asN(a)} ${op} ${asN(b)})`;
  if (['===', '==', '!==', '!='].includes(op)) { const not = op[0] === '!'; if (isNum(ta) && isNum(tb)) return `(${asN(a)} ${not ? '!=' : '=='} ${asN(b)})`; return `${not ? '!' : ''}eq(${asV(a)}, ${asV(b)})`; }
  if (['&', '|', '^', '<<', '>>'].includes(op)) return `(float)((int32_t)${asN(a)} ${op} (int32_t)${asN(b)})`; if (op === '>>>') return `(float)((uint32_t)(int32_t)${asN(a)} >> (int32_t)${asN(b)})`; die(n, op);
}
function store(target, c, t) {   // target = c, which is of type t
  if (target.type === 'Identifier') { const v = target.$var; if (!v) die(target, 'who is ' + target.name); if (v.boxed) return `bset(${rawBox(v)}, ${conv(c, t, 'v')})`; if (cur !== v.fn && !v.global) die(target, 'set from outside without a box'); return `${v.c} = ${conv(c, t, v.t)}`; }
  if (target.type === 'MemberExpression') { if (!target.computed) { if (target.property.name === 'length') return `js_setlen(${asV(target.object)}, ${conv(c, t, 'n')})`; return `set(${asV(target.object)}, ${site(target.property.name)}, ${conv(c, t, 'v')})`; } if (target.property.type === 'Literal' && typeof target.property.value === 'string') return `set(${asV(target.object)}, ${site(target.property.value)}, ${conv(c, t, 'v')})`; return `setidx(${asV(target.object)}, ${ex(target.property)}, ${conv(c, t, 'v')})`; }
  die(target, target.type);
}
function take(p, c, put) {   // a pattern p out of the value in the C name c: put(node, code, type) for each name
  if (p.type === 'AssignmentPattern') { const t = tmp(); return `V ${t} = ${c}; if (${t}.t == T_UNDEF) ${t} = ${asV(p.right)}; ` + take(p.left, t, put); }
  if (p.type === 'ArrayPattern') return p.elements.map((e, i) => !e ? '' : e.type === 'RestElement' ? take(e.argument, `js_slice(${c}, ${i})`, put) : e.type === 'Identifier' || e.type === 'MemberExpression' ? put(e, `idx(${c}, ${i})`, 'v') : (() => { const t = tmp(); return `V ${t} = idx(${c}, ${i}); ` + take(e, t, put); })()).join(' ');
  if (p.type === 'ObjectPattern') return p.properties.map(q => { if (q.type === 'RestElement') die(q, 'rest of an object'); const k = q.key.type === 'Identifier' ? q.key.name : String(q.key.value), t = tmp(); return q.value.type === 'Identifier' ? put(q.value, `get(${c}, ${site(k)})`, 'v') : `V ${t} = get(${c}, ${site(k)}); ` + take(q.value, t, put); }).join(' ');
  return put(p, c, 'v');
}
function call(n) {
  const c = n.callee, args = n.arguments;
  if (isMath(n)) { const f = c.property.name; if (hasSpread(args)) { const t = tmp(), k = f === 'hypot' ? 'js_hypot(' : f === 'min' ? 'js_minmax(false, ' : f === 'max' ? 'js_minmax(true, ' : die(n, f); return `({ V ${t} = ${spreadArr(args)}; ${k}${t}.o->n, ${t}.o->v); })`; }
    if (MATH1[f]) return `${MATH1[f]}(${asN(args[0])})`; if (f === 'atan2') return `atan2f(${asN(args[0])}, ${asN(args[1])})`; if (f === 'pow') return `powr(${asN(args[0])}, ${asN(args[1])})`; if (f === 'random') return 'js_random()'; if (f === 'imul') return `(float)((int32_t)${asN(args[0])} * (int32_t)${asN(args[1])})`; if (f === 'hypot') return args.length === 2 || args.length === 3 ? `hyp(${args.map(asN).join(', ')})` : `js_hypot(${args.length}, ${vlist(args)})`;
    if (f === 'min' || f === 'max') return args.slice(1).reduce((a, b) => `${f === 'min' ? 'mn' : 'mx'}(${a}, ${asN(b)})`, asN(args[0])); die(n, 'Math.' + f); }
  if (c.type === 'MemberExpression' && c.object.type === 'Identifier' && !c.object.$var) { const o = c.object.name, f = c.property.name;
    if (o === 'Object') { if (f === 'assign') { if (args.every(a => a.type !== 'SpreadElement')) { const t = tmp(); return `({ V ${t} = ${asV(args[0])}; ${args.slice(1).map(a => `js_assign(${t}, ${asV(a)});`).join(' ')} ${t}; })`; } const t = tmp(), l = tmp(); return `({ V ${l} = ${spreadArr(args)}; V ${t} = idx(${l}, 0); for (int i_ = 1; i_ < ${l}.o->n; i_++) js_assign(${t}, ${l}.o->v[i_]); ${t}; })`; } if (['keys', 'entries', 'fromEntries'].includes(f)) return `js_${f}(${asV(args[0])})`; }
    if (o === 'JSON') { if (f === 'stringify') return `js_json(${asV(args[0])})`; if (f === 'parse' && args[0].type === 'CallExpression' && args[0].callee.type === 'MemberExpression' && args[0].callee.property.name === 'stringify') return `js_copy(${asV(args[0].arguments[0])})`; }
    if (o === 'Array' && f === 'isArray') { const t = tmp(); return `({ V ${t} = ${asV(args[0])}; ${t}.t == T_OBJ && ${t}.o->kind == K_ARR; })`; } }
  if (c.type === 'Identifier' && !c.$var) { if (c.name === 'Array') return `js_newarr(${asV(args[0])})`; if (c.name === 'String') return `S(js_tostr(${asV(args[0])}))`; if (c.name === 'parseInt') return `N(js_parseint(${asV(args[0])}, ${args[1] ? asN(args[1]) : '10'}))`; if (c.name === 'Number') return `N(${asN(args[0])})`; die(n, 'who is ' + c.name); }
  if (c.type === 'MemberExpression' && c.object.type === 'Literal' && c.object.regex) { const r = c.object.regex.pattern; if (!/^[\w |-]+$/.test(r)) die(n, 'regex ' + r); return `js_retest(${cstr(r)}, ${asV(args[0])})`; }
  const d = direct(c); if (d) { writeFn(d); const env = [...d.free].some(needs) ? `${name(c.$var)}.o->v` : '', P = d.node.params, rest = P.length && P[P.length - 1].type === 'RestElement' ? P.length - 1 : -1, l = []; if (hasSpread(args)) { const t = tmp(); return conv(`({ V ${t} = ${spreadArr(args)}; w${d.id}(${env || 'nullptr'}, ${t}.o->n, ${t}.o->v); })`, 'v', d.ret); }
    for (let i = 0; i < P.length; i++) { if (i === rest) { const a = args.slice(i); l.push(`js_arr(${vlist(a)}, ${a.length})`); break; } const t = parT(P[i]); l.push(args[i] ? as(args[i], t) : P[i].type === 'AssignmentPattern' && t !== 'v' ? as(P[i].right, t) : t === 'v' ? 'UNDEF' : 'NAN'); }
    if (args.filter(calls).length > 1) { const ts = l.map(() => tmp('a')); return `({ ${l.map((a, i) => `auto ${ts[i]} = ${a};`).join(' ')} b${d.id}(${[env, ...ts].filter(Boolean).join(', ')}); })`; } return `b${d.id}(${[env, ...l].filter(Boolean).join(', ')})`; }
  if (c.type === 'MemberExpression' && !(c.computed && c.property.type !== 'Literal')) { const k = c.computed ? String(c.property.value) : c.property.name, m = k === 'fill' ? 'M_fill' : METHODS.includes(k) ? 'M_' + k : 'M_none'; if (hasSpread(args)) { const o = tmp(), t = tmp(); return `({ V ${o} = ${asV(c.object)}; V ${t} = ${spreadArr(args)}; js_mcall(${o}, ${W(k)}, ${m}, ${t}.o->n, ${t}.o->v); })`; } return calls(c.object) && args.some(calls) ? (() => { const o = tmp(); return `({ V ${o} = ${asV(c.object)}; ${method(o, k, m, args)}; })`; })() : method(asV(c.object), k, m, args); }
  if (hasSpread(args)) { const t = tmp(); return `({ V ${t} = ${spreadArr(args)}; js_call(${asV(c)}, ${t}.o->n, ${t}.o->v); })`; } return args.length < 3 ? `js_call${args.length}(${[c, ...args].map(asV).join(', ')})` : `js_call(${asV(c)}, ${args.length}, ${vlist(args)})`;
}
const method = (o, k, m, args) => { W(k); const id = words.get(k) + ' | ' + m + ' << 16'; return args.length && args.length < 7 && args.every(a => isNum(typeOf(a))) ? `js_mcall${args.length}f(${[o, id, ...args.map(asN)].join(', ')})` : args.length < 3 ? `js_mcall${args.length}(${[o, id, ...args.map(asV)].join(', ')})` : `js_mcall(${o}, ${W(k)}, ${m}, ${args.length}, ${vlist(args)})`; };   // the same as js_mcall, with what goes along in registers
function ex(n) {   // the code of an expression, of the type typeOf(n)
  { const k = sure(n); if (k !== undefined) return whole(k) ? k < 0 ? `(${k})` : String(k) : floatLit(k); }
  switch (n.type) {
    case 'Literal': if (n.regex) die(n, 'a regex alone'); if (n.value === null) return 'NUL_()'; if (typeof n.value === 'number') return typeOf(n) === 'i' ? String(n.value) : floatLit(n.value); if (typeof n.value === 'boolean') return String(n.value); return `S(${W(n.value)})`;
    case 'TemplateLiteral': { let c = `S(${W(n.quasis[0].value.cooked)})`; n.expressions.forEach((e, i) => { c = `js_add(js_add(${c}, ${asV(e)}), S(${W(n.quasis[i + 1].value.cooked)}))`; }); return c; }
    case 'Identifier': if (!n.$var) { if (n.name === 'undefined') return 'UNDEF'; if (n.name === 'NaN') return 'N(NAN)'; if (n.name === 'Infinity') return 'N(INFINITY)'; if (n.name === 'Boolean') return `js_global("Boolean")`; if (['window', 'localStorage', 'navigator', 'performance'].includes(n.name)) return `js_global("${n.name}")`; die(n, 'who is ' + n.name); } { const f = fnOf(n.$var); if (f && n.$var.global) { writeFn(f.$fn); } } return name(n.$var);
    case 'ArrayExpression': return hasSpread(n.elements) ? spreadArr(n.elements) : !n.elements.length ? 'js_arr(nullptr, 0)' : table(n) || (n.elements.length < 5 && n.elements.length > 1 && n.elements.every(e => e && isNum(typeOf(e))) ? `js_arr${n.elements.length}(${n.elements.map(asN).join(', ')})` : `js_arr(${vlist(n.elements)}, ${n.elements.length})`);
    case 'ObjectExpression': { const P = n.properties, T = table(n); if (T) return T; if (P.every(p => p.type === 'Property' && !p.computed && p.kind === 'init')) { if (!P.length) return 'js_objlit(nullptr, nullptr, 0)'; const ks = P.map(p => p.key.type === 'Identifier' ? p.key.name : String(p.key.value)); const vs = P.map(p => asV(p.value)); return `js_objlit(${keysOf(ks)}, Vs({ ${vs.join(', ')} }), ${P.length})`; }
      const t = tmp(); return `({ V ${t} = js_objlit(nullptr, nullptr, 0); ${P.map(p => { if (p.type === 'SpreadElement') return `js_assign(${t}, ${asV(p.argument)});`; if (p.computed) return `setidx(${t}, ${asV(p.key)}, ${asV(p.value)});`; const k = W(p.key.type === 'Identifier' ? p.key.name : String(p.key.value)); if (p.kind === 'get') return `{ V g_ = ${fnValue(p.value)}; g_.t = T_GET; js_put(${t}, ${k}, g_); }`; return `js_put(${t}, ${k}, ${asV(p.value)});`; }).join(' ')} ${t}; })`; }
    case 'FunctionExpression': case 'ArrowFunctionExpression': return fnValue(n);
    case 'UnaryExpression': if (n.operator === '-') return typeOf(n) === 'i' ? `(-${ex(n.argument)})` : `(-${asN(n.argument)})`; if (n.operator === '+') return asN(n.argument); if (n.operator === '!') return `(!${asB(n.argument)})`; if (n.operator === 'typeof') return `S(js_typeof(${asV(n.argument)}))`; if (n.operator === '~') return `(float)(~(int32_t)${asN(n.argument)})`; die(n, n.operator); break;
    case 'BinaryExpression': return binary(n.operator, n.left, n.right, n);
    case 'LogicalExpression': { const t = typeOf(n); if (t === 'b') return `(${asB(n.left)} ${n.operator} ${asB(n.right)})`; const k = tmp(), a = `auto ${k} = ${as(n.left, t)};`, test = n.operator === '??' ? `${k}.t > T_NULL` : `tru(${k})`; return `({ ${a} ${test} ? ${n.operator === '&&' ? as(n.right, t) : k} : ${n.operator === '&&' ? k : as(n.right, t)}; })`; }
    case 'ConditionalExpression': { const t = typeOf(n); return `(${asB(n.test)} ? ${as(n.consequent, t)} : ${as(n.alternate, t)})`; }
    case 'SequenceExpression': return `({ ${n.expressions.slice(0, -1).map(e => ex(e) + ';').join(' ')} ${ex(n.expressions[n.expressions.length - 1])}; })`;
    case 'AssignmentExpression': return assign(n, true);
    case 'UpdateExpression': return update(n, true);
    case 'CallExpression': return call(n);
    case 'MemberExpression': { const o = n.object; if (o.type === 'Identifier' && o.name === 'Math' && !o.$var) { if (n.property.name === 'PI') return '3.14159265f'; die(n, 'Math.' + n.property.name); } if (!n.computed) { if (n.property.name === 'length') return `js_len(${asV(o)})`; return `get(${asV(o)}, ${site(n.property.name)})`; } if (n.property.type === 'Literal' && typeof n.property.value === 'string') return `get(${asV(o)}, ${site(n.property.value)})`; const t = typeOf(n.property); return `idx(${asV(o)}, ${ex(n.property)})`; }
    case 'SpreadElement': die(n, 'spread here');
  } die(n, n.type);
}
/* A list or an object of which everything is known beforehand is not made by code but read from a table of bytes (js_table in jsrt.cpp), which takes a fifth of the room */
const TABLE = [], tabled = new Map(); let inStart = false;
const known = e => !!e && (e.type === 'Literal' ? !e.regex && ['number', 'string', 'boolean'].includes(typeof e.value) || e.type === 'Literal' && e.raw === 'null' : e.type === 'UnaryExpression' ? e.operator === '-' && e.argument.type === 'Literal' && typeof e.argument.value === 'number' : e.type === 'ArrayExpression' ? e.elements.length < 256 && e.elements.every(known) : e.type === 'ObjectExpression' && e.properties.length < 256 && e.properties.every(p => p.type === 'Property' && !p.computed && p.kind === 'init' && known(p.value)));
const leavesOf = e => e.type === 'ArrayExpression' ? e.elements.reduce((n, x) => n + leavesOf(x), 0) : e.type === 'ObjectExpression' ? e.properties.reduce((n, p) => n + leavesOf(p.value), 0) : 1;
function table(n) {
  if (!known(n) || leavesOf(n) < (inStart ? 2 : 5)) return null; const out = [], u16 = v => { out.push(v & 255, v >> 8); }, f32 = new DataView(new ArrayBuffer(4));
  const num = v => { if (Number.isInteger(v) && v >= -128 && v < 128 && !Object.is(v, -0)) { out.push(1, v & 255); return; } const c = Math.round(v * 100); if (Math.abs(c) < 32768 && Math.fround(Math.fround(c) / 100) === Math.fround(v) && !Object.is(v, -0)) { if (c >= -128 && c < 128) out.push(2, c & 255); else { out.push(3); u16(c & 65535); } return; } f32.setFloat32(0, v, true); out.push(4, ...[0, 1, 2, 3].map(i => f32.getUint8(i))); };
  const go = e => {
    if (e.type === 'UnaryExpression') return num(-e.argument.value); if (e.type === 'Literal') { if (typeof e.value === 'number') return num(e.value); if (typeof e.value === 'string') { W(e.value); out.push(5); return u16(words.get(e.value)); } out.push(e.value === null ? 8 : e.value ? 7 : 6); return; }
    if (e.type === 'ArrayExpression') { out.push(9, e.elements.length); e.elements.forEach(go); return; }
    if (!e.properties.length) { out.push(11); return; } out.push(10); u16(+/\d+/.exec(keysOf(e.properties.map(p => p.key.type === 'Identifier' ? p.key.name : String(p.key.value))))[0]); out.push(e.properties.length); e.properties.forEach(p => go(p.value)); };
  go(n); const k = out.join(); if (!tabled.has(k)) { tabled.set(k, TABLE.length); TABLE.push(...out); } return `js_table(${tabled.get(k)})`;
}
const keyTabs = new Map(); function keysOf(ks) { const k = JSON.stringify(ks); if (!keyTabs.has(k)) keyTabs.set(k, { id: keyTabs.size, ks: ks.map(x => { W(x); return words.get(x); }) }); return `KT[${keyTabs.get(k).id}]`; }
function assign(n, value) {
  const t = typeOf(n); if (n.operator === '=') {
    if (n.left.type === 'ArrayPattern' || n.left.type === 'ObjectPattern') { if (n.left.type === 'ArrayPattern' && n.right.type === 'ArrayExpression' && !hasSpread(n.right.elements) && !value && n.left.elements.every(e => e && (e.type === 'Identifier' || e.type === 'MemberExpression'))) { const ts = n.right.elements.map(() => tmp()); return n.right.elements.map((e, i) => `auto ${ts[i]} = ${ex(e)};`).join(' ') + ' ' + n.left.elements.map((e, i) => store(e, ts[i], typeOf(n.right.elements[i])) + ';').join(' '); }
      const k = tmp(); return `${value ? '({ ' : ''}V ${k} = ${asV(n.right)}; ${take(n.left, k, (id, c, ty) => store(id, c, ty) + ';')} ${value ? k + '; })' : ''}`; }
    if (!value) return store(n.left, ex(n.right), t); const k = tmp(); return `({ auto ${k} = ${ex(n.right)}; ${store(n.left, k, t)}; ${k}; })`; }
  const op = n.operator.slice(0, -1); if (n.left.type === 'Identifier') { const v = n.left.$var; if (!value && !v.boxed && (v.global || cur === v.fn) && isNum(v.t) && ['+', '-', '*', '/'].includes(op) && !(v.t === 'i' && op === '/')) return `${v.c} ${op}= ${as(n.right, v.t)}`; const c = binary(op, n.left, n.right, n); if (!value) return store(n.left, c, t); const k = tmp(); return `({ auto ${k} = ${c}; ${store(n.left, k, t)}; ${k}; })`; }
  // a[i][j] += x: what is on the left is looked up once
  const o = tmp(), i = tmp(), L = n.left, plain = !L.computed || L.property.type === 'Literal' && typeof L.property.value === 'string', len = !L.computed && L.property.name === 'length', s1 = plain && !len ? site(L.computed ? L.property.value : L.property.name) : null, k = tmp(), read = len ? `N(js_len(${o}))` : plain ? `get(${o}, ${s1})` : `idx(${o}, ${i})`, r = typeOf(n.right);
  const c = op === '+' ? r === 'v' ? `js_add(${read}, ${asV(n.right)})` : `js_add(${read}, ${asN(n.right)})` : op === '-' || op === '*' || op === '/' ? `(${numOf(read)} ${op} ${asN(n.right)})` : op === '**' ? `powr(${numOf(read)}, ${asN(n.right)})` : op === '%' ? `fmodf(${numOf(read)}, ${asN(n.right)})` : die(n, op), ct = op === '+' ? 'v' : 'n';
  return `({ V ${o} = ${asV(L.object)}; ${plain ? '' : `auto ${i} = ${ex(L.property)};`} auto ${k} = ${c}; ${len ? `js_setlen(${o}, ${conv(k, ct, 'n')})` : plain ? `set(${o}, ${s1}, ${conv(k, ct, 'v')})` : `setidx(${o}, ${i}, ${conv(k, ct, 'v')})`}; ${value ? conv(k, ct, t) : '(void)0'}; })`;
}
function update(n, value) { const a = n.argument, d = n.operator === '++' ? 1 : -1; if (a.type === 'Identifier') { const v = a.$var; if (!v.boxed && (v.global || cur === v.fn) && isNum(v.t)) return n.prefix ? `(${v.c} += ${d})` : v.t === 'i' ? `${v.c}${n.operator}` : `({ float u_ = ${v.c}; ${v.c} += ${d}; u_; })`; const k = tmp(); return `({ float ${k} = num(${name(v)}); ${store(a, `(${k} + ${d})`, 'n')}; ${k}${n.prefix ? ' + ' + d : ''}; })`; }
  const o = tmp(), i = tmp(), k = tmp(), plain = !a.computed, s = plain ? site(a.property.name) : null; return `({ V ${o} = ${asV(a.object)}; ${plain ? '' : `auto ${i} = ${ex(a.property)};`} float ${k} = ${plain ? `getn(${o}, ${s})` : `idxn(${o}, ${i})`}; ${plain ? `set(${o}, ${s}, N(${k} + ${d}))` : `setidx(${o}, ${i}, N(${k} + ${d}))`}; ${k}${n.prefix ? ' + ' + d : ''}; })`; }

const declIn = (id, c, t) => { const v = id.$var; if (v.global) return `${v.c} = ${conv(c, t, v.t)};`; if (v.boxed) return v.early ? `bset(${v.c}, ${conv(c, t, 'v')});` : `Obj *${v.c} = box(${conv(c, t, 'v')});`; return `${CT[v.t]} ${v.c} = ${conv(c, t, v.t)}; (void)${v.c};`; };
function top(scope, body) {   // boxes that functions reach for before their line comes, then the functions themselves
  let o = ''; for (const v of scope.vars.values()) if (v.boxed && v.early && !v.isParam && !v.global) o += `Obj *${v.c} = box(UNDEF); `;
  for (const s of body) if (s.type === 'FunctionDeclaration') { const v = s.$var; if (v.global) { writeFn(s.$fn); o += `${v.c} = ${closure(s.$fn)}; `; } }
  for (const s of body) if (s.type === 'FunctionDeclaration' && !s.$var.global) { const v = s.$var, c = fnValue(s); o += v.boxed ? `bset(${v.c}, ${c}); ` : `V ${v.c} = ${c}; (void)${v.c}; `; } return o;
}
function block(n) { return n.type === 'BlockStatement' ? `{ ${top(n.$scope, n.body)}${n.body.map(st).join('\n')} }` : `{ ${st(n)} }`; }
function st(n) {
  switch (n.type) {
    case 'EmptyStatement': return ''; case 'FunctionDeclaration': return ''; case 'BlockStatement': return block(n);
    case 'ExpressionStatement': { const e = n.expression; if (e.type === 'Literal') return ''; return stEx(e); }
    case 'VariableDeclaration': return n.declarations.map(d => { if (d.id.type === 'Identifier') { const v = d.id.$var; if (!d.init) return v.global ? '' : declIn(d.id, 'UNDEF', 'v'); const f = fnOf(v); if (f && v.global) { writeFn(f.$fn); return `${v.c} = ${closure(f.$fn)};`; } return declIn(d.id, ex(d.init), typeOf(d.init)); }
      if (d.id.type === 'ArrayPattern' && d.init.type === 'ArrayExpression' && !hasSpread(d.init.elements) && d.id.elements.length <= d.init.elements.length && d.id.elements.every(e => e && e.type === 'Identifier')) return d.id.elements.map((e, i) => declIn(e, ex(d.init.elements[i]), typeOf(d.init.elements[i]))).join(' ');
      const t = tmp(); return `V ${t} = ${asV(d.init)}; ` + take(d.id, t, declIn); }).join('\n');
    case 'IfStatement': return `if (${asB(n.test)}) ${block(n.consequent)}` + (n.alternate ? ` else ${block(n.alternate)}` : '');
    case 'WhileStatement': return `while (${asB(n.test)}) ${block(n.body)}`; case 'DoWhileStatement': return `do ${block(n.body)} while (${asB(n.test)});`;
    case 'ForStatement': { const i = n.init, pre = i ? i.type === 'VariableDeclaration' ? st(i) : stEx(i) : ''; return `{ ${top(n.$scope, [])}${pre} for (; ${n.test ? asB(n.test) : 'true'}; ${n.update ? (n.update.type === 'SequenceExpression' ? n.update.expressions.map(e => ex(e)).join(', ') : ex(n.update)) : ''}) ${block(n.body)} }`; }
    case 'ForOfStatement': { const l = tmp('l'), i = tmp('i'), left = n.left.type === 'VariableDeclaration' ? n.left.declarations[0].id : n.left, t = tmp(); return `{ V ${l} = ${asV(n.right)}; if (${l}.t != T_OBJ || ${l}.o->kind != K_ARR) js_bad("for of"); else for (int ${i} = 0; ${i} < ${l}.o->n; ${i}++) { ${left.type === 'Identifier' ? (n.left.type === 'VariableDeclaration' ? declIn(left, `${l}.o->v[${i}]`, 'v') : store(left, `${l}.o->v[${i}]`, 'v') + ';') : `V ${t} = ${l}.o->v[${i}]; ${take(left, t, n.left.type === 'VariableDeclaration' ? declIn : (a, c, k) => store(a, c, k) + ';')}`} ${block(n.body)} } }`; }
    case 'ForInStatement': { const l = tmp('l'), i = tmp('i'), left = n.left.declarations[0].id; return `{ V ${l} = js_keys(${asV(n.right)}); for (int ${i} = 0; ${i} < ${l}.o->n; ${i}++) { ${declIn(left, `${l}.o->v[${i}]`, 'v')} ${block(n.body)} } }`; }
    case 'ReturnStatement': if (cur.module) die(n, 'return'); return n.argument ? cur.ret === 'v' ? `return ${asV(n.argument)};` : `return ${as(n.argument, cur.ret)};` : 'return UNDEF;';
    case 'BreakStatement': return 'break;'; case 'ContinueStatement': return 'continue;'; case 'TryStatement': return block(n.block);
  } die(n, n.type);
}
function stEx(e) { if (e.type === 'SequenceExpression') return e.expressions.map(stEx).join('\n'); if (e.type === 'AssignmentExpression') { const c = assign(e, false); return (e.left.type === 'ArrayPattern' || e.left.type === 'ObjectPattern' ? `{ ${c} }` : c + ';'); } if (e.type === 'ConditionalExpression') return `if (${asB(e.test)}) { ${stEx(e.consequent)} } else { ${stEx(e.alternate)} }`; if (e.type === 'LogicalExpression') return e.operator === '&&' ? `if (${asB(e.left)}) { ${stEx(e.right)} }` : `if (!${asB(e.left)}) { ${stEx(e.right)} }`; if (e.type === 'UpdateExpression') return `(void)${update(e, true)};`; return `(void)${ex(e)};`; }
const parT = p => p.type === 'Identifier' ? p.$var.boxed ? 'v' : p.$var.t : p.type === 'AssignmentPattern' && p.left.type === 'Identifier' ? p.left.$var.boxed ? 'v' : p.left.$var.t : 'v';
function writeFn(f) {
  if (f.done) return; f.done = true; const was = cur, started = inStart; cur = f; inStart = false; const n = f.node, isGlobal = ![...f.free].some(needs), P = n.params; let pre = ''; const sig = [];
  P.forEach((p, i) => { const t = parT(p), c = p.type === 'Identifier' ? p.$var : p.type === 'AssignmentPattern' && p.left.type === 'Identifier' ? p.left.$var : null, a = c && !c.boxed ? c.c : tmp('p'); sig.push(`${CT[t]} ${a}`);
    if (p.type === 'AssignmentPattern') { if (t === 'v') pre += `if (${a}.t == T_UNDEF) ${a} = ${asV(p.right)}; `; if (c && c.boxed) pre += `Obj *${c.c} = box(${a}); `; else if (!c) pre += take(p.left, a, declIn) + ' '; } else if (p.type === 'RestElement') pre += take(p.argument, a, declIn) + ' '; else if (c && c.boxed) pre += `Obj *${c.c} = box(${a}); `; else if (!c) pre += take(p, a, declIn) + ' '; });
  let body; if (n.body.type === 'BlockStatement') { body = top(n.$scope, n.body.body) + n.body.body.map(st).join('\n'); if (f.ret === 'v') body += '\nreturn UNDEF;'; else body += '\nreturn 0;'; } else body = `return ${f.ret === 'v' ? asV(n.body) : as(n.body, f.ret)};`;
  const over = (OVER[path.basename(file)] || {})[(n.id && n.id.name) || (n.$p && n.$p.type === 'VariableDeclarator' && n.$p.id.name) || '']; if (over) { const three = /3$/.test(over); if (!three) protos.push(`V ${over}(${P.map(() => 'V').join(', ')});`); pre = ''; body = three ? `return ${over}(${sig.map(a => a.split(' ')[1]).join(', ')});` : `return ${conv(`${over}(${sig.map(a => `val(${a.split(' ')[1]})`).join(', ')})`, 'v', f.ret)};`; }
  const E = isGlobal ? '' : 'V *E' + (sig.length ? ', ' : ''), who = (n.id && n.id.name) || (n.$p && n.$p.type === 'VariableDeclarator' && n.$p.id.name) || '', rest = P.length && P[P.length - 1].type === 'RestElement' ? P.length - 1 : -1;
  const wa = P.map((p, i) => { if (i === rest) return `js_arr(n > ${i} ? A + ${i} : nullptr, n > ${i} ? n - ${i} : 0)`; const t = parT(p); return t === 'v' ? `(n > ${i} ? A[${i}] : UNDEF)` : p.type === 'AssignmentPattern' ? `(n > ${i} && A[${i}].t != T_UNDEF ? num(A[${i}]) : ${as(p.right, t)})` : `(n > ${i} ? num(A[${i}]) : NAN)`; });
  protos.push(`static ${CT[f.ret]} b${f.id}(${E}${sig.join(', ')});`, `static V w${f.id}(V *E, int n, const V *A);`);
  outFns.push(`/* ${who || 'a function'}, ${path.basename(file)}:${n.loc.start.line} */\nstatic ${over ? 'inline __attribute__((always_inline)) ' : ''}${CT[f.ret]} b${f.id}(${E}${sig.join(', ')}) {\n${pre}${body}\n}\nstatic V w${f.id}(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b${f.id}(${[isGlobal ? '' : 'E', ...wa].filter(Boolean).join(', ')})); }`); cur = was; inStart = started;
}
for (const f of FILES) {
  file = f; const ast = acorn.parse(fs.readFileSync(f, 'utf8'), { ecmaVersion: 'latest', sourceType: 'script', locations: true });
  const skip = SKIP[path.basename(f)] || []; ast.body = ast.body.filter(s => !(s.type === 'ExpressionStatement' && s.expression.type === 'AssignmentExpression' && s.expression.left.type === 'MemberExpression' && skip.includes(s.expression.left.property.name)));
  const A = analyse(ast);
  (function handed(l) { for (const s of l) if (s.type === 'ExpressionStatement') { const e = s.expression; if (e.type === 'CallExpression' && FNS.has(e.callee.type) && !e.arguments.length) handed(e.callee.body.body); else if (e.type === 'AssignmentExpression' && e.operator === '=' && e.left.type === 'MemberExpression' && !e.left.computed && e.left.object.name === 'window' && (e.right.type === 'ObjectExpression' && !/^SHARED_/.test(e.left.property.name) || FNS.has(e.right.type))) { e.right.$handed = true; EXPORTS.set(e.left.property.name, e.right); } } })(ast.body);
  // (() => { ... })() around a whole script: what stands in it is the script's own, not a function's
  for (const s of ast.body) { if (s.type === 'ExpressionStatement' && s.expression.type === 'CallExpression' && FNS.has(s.expression.callee.type) && !s.expression.arguments.length) { s.$wrap = s.expression.callee; s.$wrap.$fn.wrap = true; for (const v of s.$wrap.$scope.vars.values()) v.global = true; } }
  for (const v of A.top.vars.values()) v.global = true;
  // names caught by a function: a box if anyone changes them later, or reaches for them before they are there
  for (const v of A.all) { if (v.global || !v.caught.length) continue; const early = v.isFn ? v.caught.some(() => true) : !v.isParam && !v.loop && v.caught.some(g => g.node.start < v.end || g.node.type === 'FunctionDeclaration'); if (v.sets.length > (v.isFn ? 1 : 0) || early) { v.boxed = true; v.early = early || v.isFn; } }
  types(A); for (const v of A.all) { if (v.boxed && v.t !== 'v') v.t = v.t === 'i' ? 'n' : v.t; if (v.global) { globals.push(v); if (v.t !== 'v') v.plain = true; } }
  // a box holds a value: its number is read out of it
  for (const v of A.all) if (v.boxed) v.t = 'v'; types2(A);
  const main = ++fnN; cur = A.root; inStart = true; let body = ''; for (const s of ast.body) { if (s.$wrap) { const w = s.$wrap; w.$fn.done = true; cur = w.$fn; w.$fn.module = true; body += top(w.$scope, w.body.body) + w.body.body.map(st).join('\n') + '\n'; cur = A.root; } else body += top(A.top, [s]) + st(s) + '\n'; }
  outFns.push(`/* the script ${path.basename(f)} */\nstatic void s${main}(void) {\n${apart(body)}\n}`); protos.push(`static void s${main}(void);`); starts.push(`s${main}();`); inStart = false;
}
function types2(A) { for (let again = true; again;) { again = false; for (const v of A.all) { if (v.t === 'v') continue; let t = v.t; if (v.isParam) { if (!v.uses.every(numericUse)) t = 'v'; for (const s of v.sets) if (s.type === 'AssignmentExpression' && !isNum(typeOf(s))) t = 'v'; } else { const k = v.soft ? softly(v) : typeOf(v.init); t = k === 'b' ? (v.t === 'b' ? 'b' : 'v') : isNum(k) ? join(t, k) : 'v'; for (const s of v.sets) if (s.type === 'AssignmentExpression') { const q = typeOf(s); t = isNum(q) && t !== 'v' ? join(t, q) : 'v'; } } if (t !== v.t) { v.t = t; again = true; } } for (const f of A.fns) { if (f.ret === 'v') continue; let t = f.ret; for (const r of f.returns) { const k = typeOf(r); t = k === 'b' ? (f.ret === 'b' ? 'b' : 'v') : isNum(k) && isNum(t) ? join(t, k) : 'v'; if (t === 'v') break; } if (t !== f.ret) { f.ret = t; again = true; } } } }
const gv = globals.filter(v => v.t === 'v'), gp = globals.filter(v => v.t !== 'v');
fs.writeFileSync(OUT, `/* made by tools/js2cpp.mjs from ${FILES.map(f => /-shared\.js$/.test(f) ? 'shared/' : 'js/' + path.basename(f)).join(', ')}: don't change it here, change the script. (acorn ${acorn.version}) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {\n${[...words.keys()].map(cstr).join(', ')}\n};
JS_OUT static const Str *W[${words.size}];
JS_OUT static const Str *KT_[${[...keyTabs.values()].reduce((s, k) => s + k.ks.length, 0) || 1}]; JS_OUT static const Str **KT[${keyTabs.size || 1}];
static const uint16_t KI[] = { ${[...keyTabs.values()].flatMap(k => [k.ks.length, ...k.ks]).join(', ') || 0} };
static const uint16_t QW[] = { ${places.join(', ') || 0} };
JS_OUT static JsPlace Q[${sites || 1}];
static const uint8_t TABLE[] = { ${TABLE.join(',') || 0} };
JS_OUT static V G[${gv.length || 1}];
${gv.map((v, i) => `#define ${v.c} G[${i}]`).join('\n')}
${gp.map(v => `static ${CT[v.t]} ${v.c};`).join('\n')}
${protos.join('\n')}
${outFns.join('\n')}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < ${keyTabs.size}; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (int i = 0; i < ${sites}; i++) Q[i] = { W[QW[i]], 255 }; js_places = Q; js_tables = TABLE; js_words = W; js_keytabs = KT; for (V &g : G) g = UNDEF; ${starts.join(' ')} }
extern const JsPart js_${NAME} = { WS, W, ${words.size}, G, ${gv.length}, start };
`);
console.log(`${NAME}: ${FILES.length} scripts, ${words.size} words, ${sites} places, ${outFns.length} functions, ${gp.length} plain numbers`);
