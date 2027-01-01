// settings_data.mjs - writes core/settings_defaults.h from the app's shared/settings.js, so the puck and the app
// start from the same defaults. Run: node tools/settings_data.mjs /path/to/cards > core/settings_defaults.h
import fs from 'fs'; import path from 'path'; import crypto from 'crypto';
const file = path.join(process.argv[2], 'shared', 'settings.js');
const src = fs.readFileSync(file, 'utf8');
const m = src.match(/\/\* SHARED-SETTINGS-JSON \*\/\s*window\.SHARED_SETTINGS\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-SETTINGS-JSON \*\//);
if (!m) throw new Error('no SHARED-SETTINGS-JSON block in ' + file);
const S = JSON.parse(m[1]);
const sha = crypto.createHash('sha256').update(src).digest('hex');
const o = [];
o.push('/* settings_defaults.h - made by tools/settings_data.mjs from the app\'s shared/settings.js. Do not edit by hand. */');
o.push(`/* SHA-256 of shared/settings.js: ${sha} */`);
o.push('#pragma once');
// Names are up to 24 letters; NVS keys on the puck are 15 at most, so a longer name gets a short NVS key where it is saved
for (const k of ['saver_s', 'off_s', 'qr_s']) S[k].steps = S.sleep_s.steps.filter(v => v >= S[k].from);   // one list for all four rows, each from its own lowest one
if (S.sleep_s.steps[0] !== S.sleep_s.from) throw new Error('sleep_s: its list starts at from');
for (const k of ['sleep_s', 'saver_s', 'off_s', 'qr_s']) if (!S[k].steps.includes(S[k].default)) throw new Error(k + ': its default is none of its steps');
for (const [k, v] of Object.entries(S)) {
  if (!/^[a-z_]{1,24}$/.test(k) || !Number.isFinite(v.default)) throw new Error('bad setting ' + k);
  o.push(`#define SET_DEF_${k.toUpperCase()} ${v.default}`);
  if (Number.isFinite(v.from)) o.push(`#define SET_LO_${k.toUpperCase()} ${v.from}`); if (Number.isFinite(v.step)) o.push(`#define SET_STEP_${k.toUpperCase()} ${v.step}`);
  for (const [a, arr] of Object.entries(v)) if (Array.isArray(arr) && arr.every(Number.isFinite) && (a !== 'values' || k === 'brightness'))
    o.push(`#define SET_${k.toUpperCase()}_${a.toUpperCase()} { ${arr.map(x => x.toFixed(2) + 'f').join(', ')} }`);
}
o.push(`#define SET_RESETS ${Object.entries(S).filter(([, v]) => !v.stays && !v.web).map(([k]) => `"${k}"`).join(', ')}`);   // what goes when only the settings are reset (main/safe.c)
{ const t = fs.readFileSync(path.join(process.argv[2], 'shared', 'menu.js'), 'utf8').match(/"testing": (true|false)/); if (!t) throw new Error('no testing in shared/menu.js'); o.push(`#define SET_TESTING ${t[1] === 'true' ? 1 : 0}   /* whether what is only there while Jonemo is made is there */`); }
const c = src.match(/\/\* SHARED-COLORS-JSON \*\/\s*window\.SHARED_COLORS\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-COLORS-JSON \*\//);
if (c) {                                                   // the default base pair, the same two colours in the app
  const C = JSON.parse(c[1]);
  for (const [k, d] of [['default_base_blue', 'SET_BASE_DARK'], ['default_base_light_blue', 'SET_BASE_LIGHT']]) {
    if (!/^#[0-9A-Fa-f]{6}$/.test(C[k] || '')) throw new Error('bad colour ' + k);
    o.push(`#define ${d} 0x${C[k].slice(1).toUpperCase()}`);
  }
}
console.log(o.join('\n'));
