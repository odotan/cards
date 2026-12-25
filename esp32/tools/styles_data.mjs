// styles_data.mjs - writes core/styles_defaults.h from the app's shared/styles.js, so the puck takes its looks from
// the same style list as the app (Ofir 03:57: "we should only refer to those style sheets").
// Sizes there are for a 390-wide phone; the puck's screen is 360 across, so they are scaled by 360/390.
// Run: node tools/styles_data.mjs /path/to/cards > core/styles_defaults.h
import fs from 'fs'; import path from 'path'; import crypto from 'crypto';
const file = path.join(process.argv[2], 'shared', 'styles.js');
const src = fs.readFileSync(file, 'utf8');
const m = src.match(/\/\* SHARED-STYLES-JSON \*\/\s*window\.SHARED_STYLES\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-STYLES-JSON \*\//);
if (!m) throw new Error('no SHARED-STYLES-JSON block in ' + file);
const S = JSON.parse(m[1]);
const k = 360 / 390;
const px = (v, name) => { if (!Number.isFinite(v) || v < 0 || v > 400) throw new Error('bad size ' + name); return Math.round(v * k); };
const num = (v, name) => { if (!Number.isFinite(v) || v < 0 || v > 100) throw new Error('bad number ' + name); return v; };
const hex = (v, name) => {                                // #RRGGBB or #RRGGBBAA: the colour, and its opacity 0-255
  const h = /^#([0-9A-Fa-f]{6})([0-9A-Fa-f]{2})?$/.exec(v || ''); if (!h) throw new Error('bad colour ' + name);
  return [`0x${h[1].toUpperCase()}`, h[2] ? parseInt(h[2], 16) : 255];
};
const o = [];
o.push('/* styles_defaults.h - made by tools/styles_data.mjs from the app\'s shared/styles.js. Do not edit by hand. */');
o.push(`/* SHA-256 of shared/styles.js: ${crypto.createHash('sha256').update(src).digest('hex')} */`);
o.push('#pragma once');
o.push(`#define STY_MARBLE_MAX_R ${px(S.marble.max_r, 'marble.max_r')}`);
o.push(`#define STY_BACK_R ${px(S.back.r, 'back.r')}`);
o.push(`#define STY_BACK_GAP ${px(S.back.gap, 'back.gap')}`);
o.push(`#define STY_PICKER_GAP ${px(S.picker.gap, 'picker.gap')}`);
o.push(`#define STY_PICKER_OFF ${px(S.picker.off.size, 'picker.off.size')}`);
o.push(`#define STY_PICKER_ON ${px(S.picker.on.size, 'picker.on.size')}`);
const [onbg, onop] = hex(S.picker.on.background, 'picker.on.background');
o.push(`#define STY_PICKER_ON_BG ${onbg}`); o.push(`#define STY_PICKER_ON_OPA ${onop}`);
const [onc] = hex(S.picker.on.colour, 'picker.on.colour'); o.push(`#define STY_PICKER_ON_INK ${onc}`);
if (!['x', '\u00d7'].includes(S.picker.on.mark)) throw new Error('bad picker.on.mark');
o.push('#define STY_PICKER_MARK "x"   /* an x after the chosen number (the puck\'s Montserrat has no multiplication sign) */');
const [vbg] = hex(S.version_label.background, 'version_label.background'); o.push(`#define STY_VERSION_BG ${vbg}`);
o.push(`#define STY_VERSION_RADIUS ${px(S.version_label.radius, 'version_label.radius')}`);
o.push(`#define STY_VERSION_INSET ${px(S.version_label.inset, 'version_label.inset')}`);
o.push(`#define STY_QR_QUIET ${num(S.qr_display.quiet_zone, 'qr_display.quiet_zone')}`);
const frac = (v, name) => { if (!Number.isFinite(v) || v < -1 || v > 1) throw new Error('bad fraction ' + name); return v.toFixed(3) + 'f'; };
const ms = (v, name) => { if (!Number.isInteger(v) || v < 0 || v > 2000) throw new Error('bad time ' + name); return v; };
// sizes given as a part of something: the marble's radius for its words, the circle's radius for the rest
if (S.marble.label_px !== undefined) o.push(`#define STY_LABEL_K ${frac(S.marble.label_px, 'marble.label_px')}   /* words: this part of the marble's radius */`);
if (S.marble.note_px !== undefined) o.push(`#define STY_NOTE_K ${frac(S.marble.note_px, 'marble.note_px')}`);
if (S.pop) { o.push(`#define STY_POP_MS ${ms(S.pop.ms, 'pop.ms')}`); o.push(`#define STY_POP_STAGGER ${ms(S.pop.stagger_ms, 'pop.stagger_ms')}`);
  if (!(S.pop.overshoot >= 1 && S.pop.overshoot < 2)) throw new Error('bad pop.overshoot'); o.push(`#define STY_POP_OVER ${S.pop.overshoot.toFixed(3)}f`); }
if (S.open) o.push(`#define STY_OPEN_MS ${ms(S.open.ms, 'open.ms')}`);
if (S.title) o.push(`#define STY_TITLE_K ${frac(S.title.px, 'title.px')}   /* the title: this part of the circle's radius */`);
if (S.eyes) for (const k of ['y', 'gap', 'r', 'pupil']) o.push(`#define STY_EYES_${k.toUpperCase()} ${frac(S.eyes[k], 'eyes.' + k)}`);
o.push('#define STY_COLOUR_SAME 25   /* two colours closer than this (redmean RGB distance) look the same (app v1.1.376) */');
console.log(o.join('\n'));
