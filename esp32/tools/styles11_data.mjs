// styles11_data.mjs - writes core/styles_defaults.h for the 1.1 puck from the app's shared/styles.js, so the puck takes its
// sizes, picker look and bottom dome from the one sheet the web app reads.
// Run: node tools/styles11_data.mjs /path/to/cards > core/styles_defaults.h
import fs from 'fs'; import path from 'path'; import crypto from 'crypto'; import { createRequire } from 'module';
const file = path.join(process.argv[2], 'shared', 'styles.js');
const src = fs.readFileSync(file, 'utf8');
const m = src.match(/\/\* SHARED-STYLES-JSON \*\/\s*window\.SHARED_STYLES\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-STYLES-JSON \*\//);
if (!m) throw new Error('no SHARED-STYLES-JSON block in ' + file);
const S = JSON.parse(m[1]);
const sha = crypto.createHash('sha256').update(src).digest('hex');
const SCALE = 0.928;            // the app's sizes on the puck's 180 px circle, as 1.1's headers used them (82 -> 76)
const R = 180;                  // the puck's circle radius in pixels
const num = (v, n) => { if (!Number.isFinite(v)) throw new Error('not a number: ' + n); return v; };
const px = (v, n) => Math.round(num(v, n) * SCALE);
const rgba = (v, n) => { const h = /^#([0-9A-Fa-f]{6})([0-9A-Fa-f]{2})?$/.exec(v || ''); if (!h) throw new Error('not a colour: ' + n); return [h[1].toUpperCase(), h[2] ? parseInt(h[2], 16) : 255]; };
const o = [];
o.push('/* styles_defaults.h - made by tools/styles11_data.mjs from the app\'s shared/styles.js. Do not edit by hand. */');
o.push(`/* SHA-256 of shared/styles.js: ${sha} */`);
o.push('#pragma once');
const MO = S.motion, F4 = (v, n) => num(v, 'motion.' + n).toFixed(4) + 'f', FA = (v, n) => '{ ' + v.map(q => F4(q, n)).join(', ') + ' }';   // parts of the circle's radius, a second
for (const n of ['throw_real', 'throw_hard', 'throw_max', 'rest_hop', 'rest_drag', 'break_out', 'out_below', 'out_most_puck', 'glide_s', 'glide_per_speed', 'glide_max_s', 'nudge', 'still']) o.push(`#define STY_MO_${n.toUpperCase()} ${F4(MO[n], n)}`);
for (const n of ['settle_falls', 'settle_drag', 'glide_by_inertia']) o.push(`#define STY_MO_${n.toUpperCase()} ${FA(MO[n], n)}`);
o.push(`#define STY_MARBLE_STATE_OPA ${Math.round(num(S.marble.state_ink, 'marble.state_ink') * 255)}   /* a toggle's state under its name */`);
o.push(`#define STY_MARBLE_MAX_R ${px(S.marble.max_r, 'marble.max_r')}`);
{ const Q = S.opening; for (const k of ['ring_ms', 'drop_ms', 'grow_ms', 'gravity', 'swell_px', 'swell_ms', 'slide_ms', 'from', 'speed', 'home_px']) o.push(`#define STY_OPEN_${k.toUpperCase()} ${num(Q[k], 'opening.' + k).toFixed(3)}f`);   /* the opening */
  for (const k of ['grow', 'split_ms']) o.push(`#define STY_OPEN_${k.toUpperCase()} { ${Q[k].map(v => num(v, 'opening.' + k).toFixed(3) + 'f').join(', ')} }`); }
{ const Q = S.arc_pad; for (const k of Object.keys(Q)) if (k !== 'note') o.push(`#define STY_PAD_${k.toUpperCase()} ${num(Q[k], 'arc_pad.' + k).toFixed(4)}f`); o.push(`#define STY_PAD_TOP_PX ${Math.round(180 + Q.top * 180)}`, `#define STY_PAD_HELD_NUMBERS ${Math.round((S.addresses.numbers_y - S.addresses.held.numbers_y) * 180)}   /* how far the address numbers go up while a finger moves on the pad */`); }   /* the pad in the bottom arc: main/roll.c */
{ const Q = S.dome, n4 = (v, n) => num(v, 'dome.' + n).toFixed(4) + 'f', up = n => n.toUpperCase();   /* Display > Dome: main/dome.c */
  o.push(`#define STY_EDGE ${n4(Q.edge / 100, 'edge')}   /* every rounded edge, of its own circle's width */`, `#define STY_EDGE_LOOKS { ${['screen', 'pale', 'dark'].map(w => { if (!Number.isInteger(num(Q[w].tight, w + '.tight'))) throw new Error('dome tight: a whole number'); return '{ ' + ['from', 'shine', 'width', 'all'].map(k => n4(Q[w][k], w + '.' + k)).join(', ') + ', ' + Q[w].tight + ' }'; }).join(', ')} }`, `#define STY_CURVE_DARK_BELOW ${n4(Q.dark_below, 'dark_below')}`, `#define STY_EDGE_MOST ${n4(Q.edge_most, 'edge_most')}`, `#define STY_EDGE_LIT_FROM ${n4(Q.lit[0], 'lit')}`, `#define STY_EDGE_LIT_TO ${n4(Q.lit[1], 'lit')}`, `#define STY_EDGE_AWAY ${n4(Q.away, 'away')}`);
  for (const k of ['steep', 'up', 'top', 'deeper', 'rich', 'least', 'warm', 'code_clear', 'code_soft']) o.push(`#define STY_CURVE_${up(k)} ${n4(Q[k], k)}`);
  o.push(`#define STY_CURVE_UP_DARK ${n4(Q.dark.up, 'dark.up')}`);
  o.push(`#define STY_CURVE_LIGHT_X ${n4(Q.light[0], 'light')}`, `#define STY_CURVE_LIGHT_Y ${n4(Q.light[1], 'light')}`, `#define STY_CURVE_DOWN ${n4(Q.down[0], 'down')}`, `#define STY_CURVE_DOWN_L ${n4(Q.down[1], 'down')}`);
  if (Q.strengths.length !== 4) throw new Error('dome.strengths needs four'); o.push(`#define STY_CURVE_STRENGTHS { ${Q.strengths.map(v => n4(v, 'strengths')).join(', ')} }`); }
{ const Q = S.palette_dots; o.push(`#define STY_PALETTE_R { ${Q.pick_r.map(v => Math.round(num(v, 'palette_dots.pick_r') * .928)).join(', ')} }   /* Colors: a ready palette, and the one that is on */`); o.push(`#define STY_PDOT_Y ${Math.round(R * num(Q.y, 'palette_dots.y'))}   /* My colors: the palette's dots */`); for (const k of ['r', 'on', 'gap', 'room']) o.push(`#define STY_PDOT_${k.toUpperCase()} ${(R * num(Q[k], 'palette_dots.' + k)).toFixed(2)}f`);
  for (const k of ['big_r', 'big_y', 'words_y']) o.push(`#define STY_PDOT_${k.toUpperCase()} ${Math.round(R * num(Q[k], 'palette_dots.' + k))}`); Q.buttons.forEach((v, i) => o.push(`#define STY_PDOT_BUTTONS_${'XY'[i]} ${Math.round(R * num(v, 'palette_dots.buttons'))}`)); }
{ const Q = S.swap, two = (k, v) => o.push(`#define STY_TRAY_${k} ${num(v, 'swap.' + k).toFixed(4)}f`), list = (k, l, f) => o.push(`#define STY_TRAY_${k} { ${l.map(f).join(', ')} }`), int = (k, v) => o.push(`#define STY_TRAY_${k} ${Math.round(num(v, 'swap.' + k))}`);   /* the swap wheel: main/swap.c */
  for (const [k, v] of Object.entries(Q)) if (typeof v === 'number') two(k.toUpperCase(), v); list('MAP_W', Q.map_w, v => num(v, 'swap.map_w').toFixed(4) + 'f'); list('HELD', Q.held, v => num(v, 'swap.held').toFixed(4) + 'f'); list('LIGHT', Q.light, v => num(v, 'swap.light').toFixed(4) + 'f'); list('INK', Q.ink, v => num(v, 'swap.ink').toFixed(4) + 'f');
  for (const k of ['whole', 'most_clicks', 'wheels', 'waiting']) int(k.toUpperCase() + '_N', Q[k]); int('LEAST', Q.slots[0]); int('MOST', Q.slots[1]); int('SPLIT_FROM_MS', Q.split_ms[0]); int('SPLIT_TO_MS', Q.split_ms[1]); list('ORDER', Q.palette_order, v => num(v, 'swap.palette_order')); int('ORDER_N', Q.palette_order.length);
  const ids = 'btc eth xrp sol trx doge xlm zec ltc near atom algo kas vet dash rune'.split(' '), at = id => { const i = ids.indexOf(id); if (i < 0) throw new Error('swap.coins: ' + id); return i; };
  list('COINS', Q.coins, c => at(c[0])); list('UNITS', Q.coins, c => Math.round(num(c[1], 'swap.coins') * 1e7)); int('COINS_N', Q.coins.length); list('STEPS', Q.steps, v => num(v, 'swap.steps')); int('STEPS_N', Q.steps.length);   /* UNITS: in ten-millionths of a coin */
  const names = Q.names.split(' '); if (names.some(n => !/^[A-Z][a-z]{1,6}$/.test(n))) throw new Error('swap.names'); list('NAMES', names, n => JSON.stringify(n)); int('NAMES_N', names.length); }
{ const Q = S.globe, put = (q, up) => { for (const [k, v] of Object.entries(q)) if (typeof v === 'object') put(v, up + k.toUpperCase() + '_'); else if (k !== 'note') o.push(`#define ${up}${k.toUpperCase()} ${num(v, 'globe.' + k).toFixed(4)}f`); }; put(Q, 'STY_GLOBE_'); }   /* the color globe: main/globe.c */
const C = S.addresses;    /* an address straight on its coin's colour */
for (const k of ['coins_y', 'numbers_y', 'code_top', 'code_bottom', 'page', 'page_down_plain']) o.push(`#define STY_ADR_${k.replace('_plain', '').toUpperCase()} ${Math.round(num(C[k], 'addresses.' + k) * 180)}   /* ${C[k]} of the circle's radius */`);
for (const [k, v] of [['KEY_X', 1 + C.marbles.key[0]], ['KEY_Y', 1 + C.marbles.key[1]], ['MARBLE_R', C.marbles.r]]) o.push(`#define STY_ADR_${k} ${Math.round(num(v, 'addresses.marbles') * 180)}`);   // on the puck only the private key's
o.push(`#define STY_ADR_PAGE_GAP ${Math.round(num(C.page_gap, 'addresses.page_gap') * 180)}`, `#define STY_ADR_BAND { ${C.band.map(v => Math.round(180 + 180 * num(v, 'addresses.band'))).join(', ')} }   /* in the glass's own rows */`);
{ const Q = S.leaf; o.push(`#define STY_LEAF_START ${Math.round(num(Q.start, 'leaf.start') * 180 / 195) + 1}   /* the touch chip's own trembling is one more */`); for (const k of ['flick', 'turn_at', 'spring', 'give']) o.push(`#define STY_LEAF_${k.toUpperCase()} ${num(Q[k], 'leaf.' + k).toFixed(3)}f`); }
const CC = S.coin_colours, HX = c => { if (!/^#[0-9A-Fa-f]{6}$/.test(c)) throw new Error('not a colour: ' + c); return '0x' + c.slice(1).toUpperCase(); }, ids = Object.keys(CC).filter(q => q !== 'note');
o.push(`#define STY_COIN_FILLS { ${ids.map(q => HX(CC[q].fill)).join(', ')} }   /* ${ids.join(' ')} */`);
o.push(`#define STY_COIN_INKS { ${ids.map(q => HX(CC[q].ink)).join(', ')} }`);
o.push(`#define STY_COIN_INVERSE { ${ids.map(q => '{ ' + CC[q].inverse.map(HX).join(', ') + ' }').join(', ')} }   /* as a tap turns it: fill, ink */`);
o.push(`#define STY_COIN_ADDRESS { ${ids.map(q => '{ ' + CC[q].address.map(HX).join(', ') + ' }').join(', ')} }   /* its address screen: fill, ink */`);
const WE = S.carousel;    /* the one carousel, main/carousel.c */
for (const k of ['step_deg', 'seen_deg', 'end_size', 'size_curve', 'ink_full_deg', 'ink_none_deg', 'unit_ink']) o.push(`#define STY_CAR_${k.toUpperCase()} ${num(WE[k], 'carousel.' + k).toFixed(3)}f`);
for (const k of ['wheel_x', 'words_x', 'first_y', 'step_y']) o.push(`#define STY_ROWS_${k.toUpperCase()} ${Math.round(num(WE.rows[k], 'carousel.rows.' + k) * 180)}`);
for (const k of ['words_right', 'pic']) o.push(`#define STY_CAR_${k.toUpperCase()} ${Math.round(num(WE[k], 'carousel.' + k) * 180)}`);
for (const k of ['finger', 'tap']) o.push(`#define STY_CAR_${k.toUpperCase()} ${Math.round(num(WE[k], 'carousel.' + k))}`);
for (const n of ['tall']) o.push(`#define STY_CAR_TALL_STEP_DEG ${num(WE[n].step_deg, 'carousel.tall').toFixed(3)}f`, `#define STY_CAR_TALL_R ${Math.round(num(WE[n].radius, 'carousel.tall') * 180)}`, `#define STY_CAR_TALL_FINGER ${Math.round(num(WE[n].finger, 'carousel.tall'))}`);
for (const k of ['step_deg']) o.push(`#define STY_CAR_FIVE_STEP_DEG ${num(WE.five[k], 'carousel.five.' + k).toFixed(3)}f`, `#define STY_CAR_FIVE_R ${Math.round(num(WE.five.radius, 'carousel.five.radius') * 180)}`, `#define STY_CAR_FIVE_FINGER ${Math.round(num(WE.five.finger, 'carousel.five.finger'))}`);
for (const k of ['drag', 'snap_speed', 'settle', 'fastest']) o.push(`#define STY_CAR_${k.toUpperCase()} ${num(WE.runs[k], 'carousel.runs.' + k).toFixed(2)}f`);
o.push(`#define STY_CAR_R ${Math.round(num(WE.radius, 'carousel.radius') * 180)}   /* ${WE.radius} of the circle's radius */`);
{ const M = S.map, F = M.fall, f4 = (v, w) => num(v, 'map.' + w).toFixed(4) + 'f';   /* the map of circles, main/circles.c */
  o.push(`#define STY_MAP_LEAST ${f4(M.least, 'least')}`, `#define STY_ARC_R ${f4(S.bottom_arc.r, 'bottom_arc.r')}`, `#define STY_ARC_TOP ${f4(S.bottom_arc.top, 'bottom_arc.top')}`);
  for (const k of ['bounce', 'gap', 'apart', 'enter', 'calm_at', 'most']) o.push(`#define STY_MAP_${k.toUpperCase()} ${f4(F[k], 'fall.' + k)}`);
  o.push(`#define STY_MAP_FALL_S ${f4(F.time, 'fall.time')}`, `#define STY_MAP_CALM_1 ${f4(F.calm[0], 'calm')}`, `#define STY_MAP_CALM_2 ${f4(F.calm[1], 'calm')}`, `#define STY_MAP_STEPS ${num(F.steps, 'steps')}`, `#define STY_MAP_ITER ${num(F.rounds, 'rounds')}`);
  for (const k of ['again_ms', 'drop_ms', 'fade_ms', 'hand_ms', 'home_ms']) o.push(`#define STY_MAP_${k.toUpperCase()} ${Math.round(num(M[k], 'map.' + k))}`);
  for (const k of Object.keys(M.way)) o.push(k === 'ms' ? `#define STY_WAY_MS ${Math.round(num(M.way.ms, 'way.ms'))}` : `#define STY_WAY_${k.toUpperCase()} ${f4(M.way[k], 'way.' + k)}`);   /* one move from screen to screen, main/film.c */
  o.push(`#define STY_MAP_INSIDE ${f4(M.inside, 'inside')}`, `#define STY_MAP_SAVER_R ${(num(M.saver_r, 'saver_r') * 180).toFixed(1)}f`, `#define STY_MAP_EYES ${f4(M.eyes, 'eyes')}`);
  o.push(`#define STY_MAP_OUT ${f4(M.out, 'out')}`);
  for (const k of Object.keys(M.finger)) o.push(`#define STY_MAP_F_${k.toUpperCase()} ${f4(M.finger[k], 'finger.' + k)}`); }
const SA = S.saver;   /* the screensaver */
for (const k of ['kick_gap_ms', 'back_ms', 'slow_ms', 'sink_ramp_ms']) o.push(`#define STY_SV_${k.toUpperCase()} ${Math.round(num(SA[k], 'saver.' + k))}`);
for (const k of ['pace']) o.push(`#define STY_SV_PACE { ${SA.pace.map(v => num(v, 'saver.pace').toFixed(3) + 'f').join(', ')} }`);
for (const k of ['lift', 'side', 'slow_rate', 'pull', 'hits_every_s', 'pace_start']) o.push(`#define STY_SV_${k.toUpperCase()} ${num(SA[k], 'saver.' + k).toFixed(3)}f`);
{ const K = S.look; o.push(`#define STY_LOOK_HOLD_MS ${num(K.hold_ms, 'look')}`, `#define STY_LOOK_NEAR ${num(K.near, 'look').toFixed(4)}f`, `#define STY_LOOK_PACE ${num(K.pace, 'look').toFixed(1)}f`, `#define STY_LOOK_EASE ${num(K.ease, 'look').toFixed(1)}f`);
  for (const [k, v] of [['GLANCE', K.glance_ms], ['BLINK', K.blink_ms]]) o.push(`#define STY_LOOK_${k}_MIN ${num(v[0], 'look')}`, `#define STY_LOOK_${k}_MAX ${num(v[1], 'look')}`); }   /* where he looks */
const L = S.eyelids;   /* the lid over each eye */
for (const k of ['open_y', 'side_y', 'middle_y', 'reach', 'line_end', 'clear_from']) o.push(`#define STY_LID_${k.toUpperCase()} ${num(L[k], 'eyelids.' + k).toFixed(3)}f`);
o.push(`#define STY_LID_LINE_OPEN ${num(L.line[0], 'eyelids.line').toFixed(3)}f`, `#define STY_LID_LINE_SHUT ${num(L.line[1], 'eyelids.line').toFixed(3)}f`);
for (const k of ['blink_down_ms', 'blink_up_ms', 'sleep_ms', 'wake_ms']) o.push(`#define STY_LID_${k.toUpperCase()} ${Math.round(num(L[k], 'eyelids.' + k))}`);
o.push(`#define STY_CHOICE_QUIET ${Math.round(num(S.choice.quiet_ink, 'choice.quiet_ink') * 255)}   /* the writing of a marble that isn't the one on: this much of its writing colour, of 255, in its own colour */`);
o.push(`#define STY_PICKER_GAP ${px(S.picker.gap, 'picker.gap')}`);
o.push(`#define STY_PICKER_OFF ${px(S.picker.off.size, 'picker.off.size')}`);
o.push(`#define STY_PICKER_ON ${px(S.picker.on.size, 'picker.on.size')}`);
{ const Q = S.picker.in_marble; for (const k of ['step', 'size']) o.push(`#define STY_PICK_${k.toUpperCase()} ${px(Q[k], 'picker.in_marble.' + k)}`); for (const k of ['name_y', 'y', 'why_y']) o.push(`#define STY_PICK_${k.toUpperCase()} ${num(Q[k], 'picker.in_marble.' + k).toFixed(3)}f`); }
if (!['x', '\u00d7'].includes(S.picker.on.mark)) throw new Error('bad picker.on.mark');
o.push('#define STY_PICKER_MARK "x"   /* an x after the chosen number (the puck\'s Montserrat has no multiplication sign) */');
const [pb, pa] = rgba(S.picker.on.background, 'picker.on.background');
o.push(`#define STY_PICKER_ON_BG 0x${pb}   /* the grey circle of the chosen number; its writing is the screen's own light, never white */`);
o.push(`#define STY_PICKER_ON_OPA ${pa}`);
o.push(`#define STY_QR_QUIET ${num(S.qr_display.quiet_zone, 'qr_display.quiet_zone')}`);
o.push('#define STY_COLOUR_SAME 25   /* two colours closer than this (redmean RGB distance) look the same (app v1.1.376) */');
{ const f = (v, n) => num(v, n).toFixed(3) + 'f', put = (up, q, ints, floats) => { for (const k of ints) o.push(`#define ${up}_${k.toUpperCase()} ${Math.round(num(q[k], k))}`); for (const k of floats) o.push(`#define ${up}_${k.toUpperCase()} ${f(q[k], k)}`); };   /* Extras > Game, Sing and iPod, as in the web app's js/circle-extras.js */
  const G = S.game, N = S.sing, K = S.click_wheel, P = S.popup; if (G.sizes.length !== 6) throw new Error('game.sizes needs six');
  put('GM', G, ['most', 'start', 'rim', 'finger', 'look_ms', 'still_px'], ['push']); o.push(`#define GM_SIZES { ${G.sizes.map(v => Math.round(num(v, 'game.sizes'))).join(', ')} }`);
  put('SG', N, ['x', 'r', 'edge', 'gates', 'gap', 'wide', 'apart', 'dust', 'dust_r'], ['pace', 'sink', 'middle_hz']); o.push(`#define SG_GAP_Y0 ${N.gap_y[0]}`, `#define SG_GAP_Y1 ${N.gap_y[1]}`, `#define SG_HZ0 ${N.hz[0]}`, `#define SG_HZ1 ${N.hz[1]}`, `#define SG_DUST_OPA ${Math.floor(num(N.dust_ink, 'dust_ink') * 255)}`, `#define SG_WORDS_MS ${N.words_ms[0]}`, `#define SG_WORDS_FADE_MS ${N.words_ms[1]}`);
  put('POD', K, ['screen', 'row', 'row_w', 'row_y', 'line_y'], ['ring', 'step_deg', 'tap_deg']); o.push(`#define POD_ROWS ${K.rows}`, `#define POD_FAST_2 ${f(K.fast[0], 'fast')}`, `#define POD_FAST_3 ${f(K.fast[1], 'fast')}`);
  put('POPUP', P, ['y', 'r', 'shows_ms', 'fade_ms'], []); o.push(`#define POPUP_PAD_X ${P.pad[0]}`, `#define POPUP_PAD_Y ${P.pad[1]}`); }
const D = S.bottom_arc || S.dome; if (!D) throw new Error('no bottom_arc (or dome) in styles.js');   // The dome is called the bottom arc
o.push(`#define STY_DOME_R ${Math.round(num(D.r, 'dome.r') * R)}   /* the bottom dome's radius */`);
o.push(`#define STY_DOME_TOP ${Math.round(R + num(D.top, 'dome.top') * R)}   /* its top edge on the 360 px screen */`);
o.push(`#define STY_DOME_ZOOM_IN ${num(D.zoom_in, 'dome.zoom_in').toFixed(3)}f   /* its whole circle fades in over this part of the zoom into a marble */`);
o.push(`#define STY_DOME_RISE_MS ${Math.round(num(D.rise_ms, 'dome.rise_ms') / S.moves.faster)}`);
o.push(`#define STY_DOME_DELAY_MS ${Math.round(num(D.delay_ms, 'dome.delay_ms') / S.moves.faster)}`);
o.push(`#define STY_DOME_FADE_FROM ${num(D.word_fade[0], 'dome.word_fade').toFixed(3)}f   /* its word fades in over this part of the rise */`);
o.push(`#define STY_DOME_FADE_TO ${num(D.word_fade[1], 'dome.word_fade').toFixed(3)}f`);
o.push(`#define STY_DOME_WORD_PX ${px(D.word_px, 'dome.word_px')}   /* its message */`);
const part = (v, n) => num(v, n).toFixed(4) + 'f', MT = S.meter, SD = S.side, AD = S.address;
for (const k of ['w', 'h', 'gap', 'ms', 'eyes_px', 'eyes_room']) o.push(`#define STY_METER_${k.toUpperCase()} ${num(MT[k], 'meter.' + k)}`);
{ const V = S.recorder, L = V.live, W = V.whole; o.push('/* the voice recorder: shared/styles.js recorder */', `#define STY_REC_LIVE_BARS ${num(L.bars, 'recorder')}`, `#define STY_REC_A_PAGE ${num(V.a_page, 'recorder')}`, `#define STY_REC_SAID_MS ${num(V.said_ms, 'recorder')}`, `#define STY_REC_TELL_S ${num(V.tell_s, 'recorder')}`);
  for (const [n, g, ks] of [['LIVE_', L, ['step', 'y', 'h', 'ask_y', 'ask_h']], ['WHOLE_', W, ['step', 'y', 'h', 'rest', 'reach']], ['', V, ['bar', 'word_y', 'time_y', 'ask_text_y', 'stop_r', 'name_y', 'line_y', 'times_y', 'play_sign', 'sure_r', 'beat_s', 'loud', 'least', 'more', 'from_s', 'times']]]) for (const k of ks) o.push(`#define STY_REC_${n}${k.toUpperCase()} ${part(g[k], 'recorder.' + k)}`); }
o.push(`#define STY_METER_TRACK ${part(MT.track, 'meter.track')}`, `#define STY_METER_Y ${180 + num(MT.y, 'meter.y')}   /* the bar's middle, from the top of the glass */`, `#define STY_METER_EYES_Y ${180 + num(MT.eyes_y, 'meter.eyes_y')}`);
for (const k of ['r', 'peek', 'small', 'y', 'low']) o.push(`#define STY_SIDE_${k.toUpperCase()} ${part(SD[k], 'side.' + k)}   /* of the glass's radius */`);
for (const k of ['base', 'share', 'biggest']) o.push(`#define STY_COINS_${k.toUpperCase()} ${part(S.coins[k], 'coins.' + k)}`);
o.push(`#define STY_ADDRESS_PX ${(num(AD.px, 'address.px') * R).toFixed(1)}f`, `#define STY_ADDRESS_CODE_PX ${(num(AD.code_px, 'address.code_px') * R).toFixed(1)}f`);
o.push(`#define STY_ADDRESS_ROWS ${num(AD.rows, 'address.rows')}`, `#define STY_ADDRESS_ROWS_CODE ${num(AD.rows_code, 'address.rows_code')}`); for (const k of ['room', 'line', 'code_y', 'code_gap', 'code_edge']) o.push(`#define STY_ADDRESS_${k.toUpperCase()} ${part(AD[k], 'address.' + k)}`);
o.push(`#define STY_ARC_NEARER ${num(D.nearer, 'bottom_arc.nearer').toFixed(4)}f   /* a coin held: the circle it can go into comes this much nearer, of the glass's radius */`, `#define STY_COINS_READ_MS ${num(S.coins.read_ms, 'coins.read_ms')}`, `#define STY_COINS_TURN_MS ${num(S.coins.turn_ms, 'coins.turn_ms')}`, `#define STY_COINS_LINE_Y ${num(S.coins.line_y, 'coins.line_y').toFixed(4)}f`);
o.push(`#define STY_DOME_WAIT_MS ${num(D.wait_ms, 'dome.wait_ms')}   /* after the way back has led Home, the arc there, now Settings, takes no press for this long */`);
o.push(`#define STY_DOME_ALIKE ${num(D.alike, 'dome.alike')}   /* two colours closer than this are the same to the eye: the arc turns its pair round */`);
const Z = S.zoom; if (Z.back_ease !== 'in-out') throw new Error('styles.js zoom.back_ease is not one the puck knows');
o.push(`#define STY_ZOOM_OPEN_MS ${Math.round(num(Z.open_ms, 'zoom.open_ms') / S.moves.faster)}   /* a tapped marble grows into its screen */`);
o.push(`#define STY_ZOOM_BACK_MS ${Math.round(num(Z.back_ms, 'zoom.back_ms') / S.moves.faster)}   /* Back: the screen shrinks into its marble, starting and ending gently */`);
const Q = S.poem; if (!Q || Q.wrap !== 'balance') throw new Error('no poem in styles.js, or a wrap the puck does not know');
{ const hex = c => '0x' + c.slice(1), L = (new RegExp(`"${Q.other}": \\[\\s*"(#\\w{6})",\\s*"(#\\w{6})"`).exec(fs.readFileSync(path.join(process.argv[2], 'shared', 'menu.js'), 'utf8')) || []).slice(1); if (!L.length) throw new Error('poem.other is no color of the palette'); o.push(`#define STY_POEM_OWN ${Q.pair ? 1 : 0}`, `#define STY_POEM_PAIR { ${(Q.pair || L).map(hex).join(', ')} }   /* the poem's own two colors: the page, its writing */`, `#define STY_POEM_OTHER { ${L.map(hex).join(', ')} }`); }
o.push(`#define STY_POEM_USE_R ${Math.round(num(Q.use_r, 'poem.use_r') * 180 / 195)}`, `#define STY_POEM_OTHER_R ${Math.round(num(Q.other_r, 'poem.other_r') * 180 / 195)}`);   /* its two circles, as big as in the web app */
o.push(`#define STY_POEM_GAP_EM ${num(Q.gap_puck, 'poem.gap_puck').toFixed(3)}f   /* between two real lines of the poem, a part of the writing's size */`);
{ const F = S.face; if (!F) throw new Error('no face in styles.js');   // his face, in radii of an eye
  const f = (v, n) => num(v, 'face.' + n).toFixed(4) + 'f', d = (n, v) => o.push(`#define STY_FACE_${n} ${f(v, n)}`);
  o.push('/* his face: shared/styles.js face says what each is */');
  for (const [n, v] of [['EYE_PX', F.eye_px], ['EYE_Y', F.eye_y], ['TOP_GAP', F.top_gap], ['ROOM', F.room], ['APART', F.apart], ['EDGE', F.edge], ['PUPIL', F.pupil], ['LOOK', F.look], ['WHITE', F.white.light], ['WHITE_TINT', F.white.tint], ['ON_LIGHT_LINE', F.on_light.line], ['ON_LIGHT_MIN', F.on_light.line_min], ['SMALL_R', F.small.r], ['SMALL_X', F.small.look[0]], ['SMALL_Y', F.small.look[1]]]) d(n, v);
  for (const g of ['tops', 'bottoms', 'brow', 'nose', 'mouth', 'rest', 'asleep']) for (const [k, v] of Object.entries(F[g])) d((g + '_' + k).toUpperCase(), v);
  // his moods, each the resting face with its own numbers over it, in the order of face_pose in main/ui.c
  const K = ['px', 'py', 'pr', 'bl', 'br', 'tilt', 'mw', 'mc', 'mo', 'mx', 'wave'], rest = { px: 0, py: 0, pr: F.pupil, tilt: 0, mx: 0, wave: 0, ...F.rest };
  o.push(`#define STY_FACE_MOODS { ${[{}, ...['hear', 'work', 'good', 'care', 'huh'].map(m => F.moods[m]), F.asleep].map(m => { for (const k of Object.keys(m)) if (!K.includes(k)) throw new Error('a face number the puck does not know: ' + k); return '{ ' + K.map(k => f({ ...rest, ...m }[k], 'moods.' + k)).join(', ') + ' }'; }).join(', ')} }   /* rest, hear, work, good, care, huh, asleep */`);
  { const Q = F.self; o.push(`#define STY_FACE_SELF { ${Q.faces.map(([p, m]) => { if (Object.keys(m).join() !== 'mw,mc') throw new Error('face.self: only mw and mc'); return `{ ${f(p, 'self')}, ${f(m.mw, 'self')}, ${f(m.mc, 'self')} }`; }).join(', ')} }   /* with a mouth on he does these by himself: how often each, mw, mc */`, `#define STY_FACE_SELF_N ${Q.faces.length}`, `#define STY_FACE_SELF_EVERY_MIN ${Q.every_ms[0]}`, `#define STY_FACE_SELF_EVERY_MAX ${Q.every_ms[1]}`, `#define STY_FACE_SELF_FOR_MIN ${Q.for_ms[0]}`, `#define STY_FACE_SELF_FOR_MAX ${Q.for_ms[1]}`); d('SELF_EASE', Q.ease); }
  d('FOLLOW', F.follow); for (const k of ['y', 'h', 'low_h', 'eye_px', 'room', 'face_w', 'pad', 'gap', 'word_px', 'ring_rest', 'speed', 'hold_ms', 'edge_gap', 'line', 'ring']) d('BAR_' + k.toUpperCase(), F.bar[k]);
  for (const [k, v] of Object.entries(F.lash)) if (Array.isArray(v)) { o.push(`#define STY_FACE_LASH_${k.toUpperCase()} { ${v.map(q => f(q, k)).join(', ')} }`); if (k === 'at') o.push(`#define STY_FACE_LASH_N ${v.length}`); } else d('LASH_' + k.toUpperCase(), v);
}
{ const T = S.hover && S.hover.tries; if (!Array.isArray(T) || T.some(t => t.length !== 4)) throw new Error('hover.tries: from, to, on a circle, how low'); o.push('/* where his eyes go on a screen without a face of its own: shared/styles.js hover */'); o.push(`#define STY_HOVER_RIM ${num(S.hover.rim, 'hover.rim')}`); o.push(`#define STY_HOVER_TRIES { ${T.map(t => '{ ' + t.map(v => num(v, 'hover')).join(', ') + ' }').join(', ')} }`); }
{ const C = S.clothes, K = S.checks; if (!C || !K) throw new Error('no clothes or checks in styles.js');   // what he can wear, and a page of check boxes
  // the layers come out as finished outlines, the way dress() in js/circle-face.js puts them together: both halves of a pair, a whole one closed round
  const f = v => num(v, 'clothes').toFixed(3) + 'f', part = C.parts, at = (l, n) => { const i = l.indexOf(n); if (i < 0) throw new Error('clothes the puck does not know: ' + n); return i; }, tone = n => at(['ink', 'page', 'half'], n), P = [], L = [];
  const add = (l, pts) => { if (pts.length > 225) throw new Error('clothes: too many points'); L.push(`{ ${at([...part, 'under_hat', 'beside_hat'], l.part)}, ${at(['fill', 'line'], l.kind)}, ${tone(l.tone)}, ${l.edge ? tone(l.edge) : -1}, ${P.length}, ${pts.length}, ${f(l.kind === 'line' ? l.w : C.edge)} }`); P.push(...pts); };
  for (const l of C.layers) { const m = l.pts.map(([u, v, w]) => [-u, v, w]); if (l.form === 'whole') add(l, l.pts.concat(m.slice().reverse())); else if (l.form === 'pair') { add(l, l.pts); add(l, m); } else if (l.form === 'one') add(l, l.pts); else throw new Error('clothes form: ' + l.form); }
  if (part.join() !== 'tie,headphones,hat,hair,buds') throw new Error('clothes.parts: him.h counts on tie, headphones, hat, hair, buds');
  o.push('/* what he wears: shared/styles.js clothes says what each number is. A layer is part, kind (0 fill, 1 line), tone (0 ink, 1 page, 2 ink at STY_CLOTHES_HALF), edge (-1 none), first point, points, and its line\'s or edge\'s width in radii of an eye; a point is across, down, and from where: 0 the middle of his eyes and 2 the rest of his hat, in radii of an eye, 1 his neck, in units of his bow tie */');
  o.push(`#define STY_CLOTHES_PARTS { ${part.map(p => JSON.stringify(p)).join(', ')} }`); o.push(`#define STY_CLOTHES_PARTS_N ${part.length}`);
  for (const k of ['px', 'gap', 'edge', 'half', 'room', 'band', 'hair', 'tie_high', 'tie_free']) o.push(`#define STY_CLOTHES_${k.toUpperCase()} ${f(k === 'gap' ? C[k] || 0 : C[k])}`);
  for (const g of ['hat', 'neck', 'out']) for (const [k, v] of Object.entries(C[g])) o.push(`#define STY_CLOTHES_${(g + '_' + k).toUpperCase()} ${f(v)}`);
  const T = C.contact, tops = ['brow', 'lash', 'hair', 'headphones', 'hat']; if (tops.some(k => T[k].length !== T.hair.length)) throw new Error('clothes.contact: of one length'); o.push(`/* where a marble touches him: the top of each thing, column by column, -99 where there is nothing */`, `#define STY_CONTACT_FROM ${f(T.from)}`, `#define STY_CONTACT_STEP ${f(T.step)}`, ...tops.map(k => `#define STY_CONTACT_${k.toUpperCase()} { ${T[k].map(v => v === null ? '-99' : f(v)).join(', ')} }`));
  o.push(`#define STY_CLOTHES_LAYERS_N ${L.length}`, `#define STY_CLOTHES_POINTS_N ${P.length}`, `#define STY_CLOTHES_POINTS_MOST ${Math.max(...L.map(q => +q.split(', ')[5]))}`);
  o.push(`#define STY_CLOTHES_POINTS { ${P.map(p => `{ ${f(p[0])}, ${f(p[1])}, ${f(p[2] === undefined ? 1 : p[2])} }`).join(', ')} }`); o.push(`#define STY_CLOTHES_LAYERS { ${L.join(', ')} }`);
  o.push(`#define STY_CHECK_SHOW ${K.show}`);
  o.push(`#define STY_CHECK_COLS ${K.cols}`); o.push(`#define STY_CHECK_X { ${K.x.map(v => Math.round(v * R)).join(', ')} }`); o.push(`#define STY_CHECK_Y ${Math.round(K.y * R)}`); o.push(`#define STY_CHECK_ROW ${f(K.row * R)}`);
  for (const k of ['box', 'radius', 'line', 'gap']) o.push(`#define STY_CHECK_${k.toUpperCase()} ${px(K[k], k)}`); o.push(`#define STY_CHECK_MARK { ${K.mark.map(p => `{ ${f(p[0])}, ${f(p[1])} }`).join(', ')} }`);
}
{ const Q = S.show, W = S.picker.show; if (!Q || !W) throw new Error('no show or picker.show in styles.js');   // his screensaver show, main/show.c
  o.push('/* his show: how long the screen takes to fade round his eyes, they to come to the middle, and all to come back; and where its two switches stand, on the 360 glass from its middle */');
  for (const k of ['fade_ms', 'move_ms', 'back_ms']) o.push(`#define STY_SHOW_${k.toUpperCase()} ${num(Q[k], 'show.' + k)}`);
  o.push(`#define STY_SHOW_SURE_S ${num(Q.sure_s, 'show.sure_s').toFixed(2)}f   /* for so long after its start any touch ends it */`);
  o.push(`#define STY_SHOW_HELLO { ${Q.hello_s.map(v => num(v, 'show.hello_s').toFixed(2) + 'f').join(', ')} }   /* how long after its start the bulb fades in by itself, and how long it stays */`); const A = Q.ask; o.push('/* what a touch brings up over it, main/ask.c, on the 360 glass from its middle */'); for (const [k, v] of Object.entries(A)) if (typeof v === 'number' && k !== 'px') o.push(`#define STY_ASK_${k.toUpperCase()} ${num(v, 'show.ask.' + k).toFixed(4)}f`); o.push(`#define STY_ASK_SUN { ${A.sun.map(v => num(v, 'show.ask.sun').toFixed(2) + 'f').join(', ')} }`);
  const H = S.home_smile, SW = H.swipe, SM = (k, v) => o.push(`#define STY_SMILE_${k.toUpperCase()} ${num(v, 'home_smile.' + k).toFixed(4)}f`); o.push("/* his smile, main/ui.c smi */"); for (const k of ['y', 'w', 'deep', 'line', 'arc_y', 'arc_w', 'arc_deep', 'wider', 'talks', 'open', 'follow', 'below', 'hop', 'hop_s', 'under', 'tap', 'drop_s']) SM(k, H[k]); for (const k of ['y', 'high', 'up', 's']) SM("swipe_" + k, SW[k]); const row = (v, n) => `{ ${v.map(q => num(q, n).toFixed(4) + 'f').join(', ')} }`; o.push(`#define STY_SMILE_TAKE ${row(H.take, 'home_smile.take')}`);
  const N = S.first; o.push('/* the first screen after the opening, main/first.c */', `#define STY_FIRST_AT { ${['gather', 'split', 'look', 'smile'].map(k => row(N.at[k], 'first.at')).join(', ')} }   /* ms, from and to: the balls gather, the light one splits into his eyes, his pupils, his smile */`, `#define STY_FIRST_CIRCLES ${num(N.at.circles, 'first.at.circles')}`, `#define STY_FIRST_MS ${num(N.ms, 'first.ms')}`, `#define STY_FIRST_GAP_MS ${num(N.gap_ms, 'first.gap_ms')}`);
  const WL = S.wheel; o.push('/* every move from one screen to another: the circle that is left goes up and behind, and comes back from below as the bottom arc (main/film.c) */'); for (const k of ['up', 'far', 'dim', 'space', 'arc', 'arc_out']) o.push(`#define STY_WHEEL_${k.toUpperCase()} ${num(WL[k], 'wheel.' + k).toFixed(4)}f`);
  const SL = S.slider, EG = S.edges; o.push('/* a slider on the round screen, and the page Edge circles that has two of them */'); for (const k of ['line', 'knob', 'knob_held', 'faint', 'word_gap', 'reach', 'still', 'pace']) o.push(`#define STY_SLIDER_${k.toUpperCase()} ${num(SL[k], 'slider.' + k).toFixed(4)}f`); o.push(`#define STY_SLIDER_PX ${num(SL.px, 'slider.px')}`, `#define STY_EDGES_SIZE ${row(EG.size, 'edges.size')}`, `#define STY_EDGES_DEEP ${row(EG.deep, 'edges.deep')}`); for (const k of ['gap', 'x', 'y', 'len', 'title_y']) o.push(`#define STY_EDGES_${k.toUpperCase()} ${num(EG[k], 'edges.' + k).toFixed(4)}f`);
  const SG = S.signs, AT = S.sign_at; for (const [k, v] of Object.entries(AT)) if (typeof v !== 'string') (Array.isArray(v) ? Array.isArray(v[0]) ? v.flat() : v : [v]).length && o.push(`#define STY_SIGN_AT_${k.toUpperCase()} ${Array.isArray(v) ? Array.isArray(v[0]) ? '{ ' + v.map((q, i) => row(q, 'sign_at.' + k)).join(', ') + ' }' : row(v, 'sign_at.' + k) : part(v, 'sign_at.' + k)}`); o.push('/* what acts at once stands in rows under the page\'s name, with no circle round it: main/signs.c, and sign_rows in main/ui.c */', `#define STY_GLASS ${SCALE.toFixed(5)}f   /* a length of the web app\'s circle on this glass */`); for (const [k, v] of Object.entries(SG)) if (typeof v === 'number') o.push(`#define STY_SIGNS_${k.toUpperCase()} ${num(v, 'signs.' + k).toFixed(4)}f`); o.push(`#define STY_SIGNS_TAP ${row(SG.tap, 'signs.tap')}`, `#define STY_SIGNS_ACROSS_N ${SG.across}`, `#define STY_SIGNS_SWITCH_W ${num(SG.switch[0], 'signs.switch')}`, `#define STY_SIGNS_SWITCH_H ${num(SG.switch[1], 'signs.switch')}`);
  o.push(`#define STY_FINE_LEAST ${num(S.fine.least, 'fine.least').toFixed(2)}f   /* the least contrast of small writing */`);
  const QK = S.quick; o.push("/* the quick button at Home's top */"); for (const [k, v] of Object.entries(QK)) if (typeof v === 'number') o.push(`#define STY_QUICK_${k.toUpperCase()} ${num(v, 'quick.' + k).toFixed(4)}f`); o.push(`#define STY_QUICK_TOUCH ${row(QK.touch, 'quick.touch')}`);
  const D = S.hand; o.push('/* his hand, main/show.c show_hand: one outline in three poses, and the two small lines between his fingers */', `#define STY_HAND_LINE ${num(D.line, 'hand.line').toFixed(4)}f`, `#define STY_HAND_SIZE ${num(D.size, 'hand.size').toFixed(3)}f`, `#define STY_HAND_LONG ${D.open.length}`, ...['open', 'shut', 'point'].map(k => { if (D[k].length !== D.open.length) throw new Error('hand.' + k); return `#define STY_HAND_${k.toUpperCase()} { ${D[k].map(q => row(q, 'hand.' + k)).join(', ')} }`; }), `#define STY_HAND_FOLDS { ${D.folds.map(p => `{ ${p.map(q => row(q, 'hand.folds')).join(', ')} }`).join(', ')} }`);
  { const m = S.mode_icon; o.push(`#define STY_MODE_R ${num(m.r, 'mode_icon.r').toFixed(2)}f`, `#define STY_MODE_BODY ${num(m.body, 'mode_icon.body').toFixed(3)}f`, `#define STY_MODE_ARC_TOP ${num(m.arc[0], 'mode_icon.arc').toFixed(3)}f`, `#define STY_MODE_ARC_R ${num(m.arc[1], 'mode_icon.arc').toFixed(3)}f`, `#define STY_MODE_LINE ${num(m.line, 'mode_icon.line').toFixed(2)}f`, `#define STY_MODE_IN_MS ${num(m.flip_ms[0], 'mode_icon.flip_ms')}`, `#define STY_MODE_OUT_MS ${num(m.flip_ms[1], 'mode_icon.flip_ms')}`); }
  for (const k of ['x', 'y', 'tap', 'line', 'clear', 'icon']) o.push(`#define STY_SWITCH_${k.toUpperCase()} ${num(W[k], 'picker.show.' + k).toFixed(2)}f`);
}
{ const D = S.reading; o.push(`#define STY_READ_TURN ${num(D.turn, 'reading.turn').toFixed(4)}f`, `#define STY_READ_DOT_R ${num(D.dot_px, 'reading.dot_px').toFixed(1)}f`, `#define STY_READ_DOT_GAP ${num(D.dot_gap, 'reading.dot_gap').toFixed(1)}f`, `#define STY_READ_MS ${num(D.settle_ms, 'reading.settle_ms')}`); }   // the pages to read
{ const Q = S.rows, C = S.clear, O = S.opening, W = S.poem.swap;   // rows of text (main/rows.c), circles that keep off them, a poem's word that changes where it stands
  o.push(`#define STY_TEXT_EDGE ${num(Q.edge, 'rows.edge').toFixed(3)}f   /* no letter further out than this, in radii: the rounded edge begins at .85 */`, `#define STY_TEXT_EVEN ${num(Q.even, 'rows.even').toFixed(3)}f`, `#define STY_TEXT_MORE ${num(Q.more, 'rows.more')}`);
  { const D = S.drops; for (const k of ['r', 'x', 'most', 'gap_ms', 'first_ms', 'push', 'ink', 'leave_ms']) o.push(`#define STY_DROPS_${k.toUpperCase()} ${Number.isInteger(num(D[k], 'drops.' + k)) ? D[k] : D[k].toFixed(3) + 'f'}`); }   // the balls on Settings > Interaction
  for (const k of ['arrow_r', 'arrow_up', 'end_w', 'end_h', 'page']) o.push(`#define STY_SCROLL_${k.toUpperCase()} ${num(S.scroll[k], 'scroll.' + k)}${Number.isInteger(S.scroll[k]) ? '' : 'f'}`);   // a text longer than its area
  for (const k of ['gap', 'step', 'least', 'tries']) o.push(`#define STY_CLEAR_${k.toUpperCase()} ${num(C[k], 'clear.' + k)}`);
  for (const k of ['hold_ms', 'move_px', 'tap_ms', 'through', 'dim', 'dim_speed', 'wide_speed']) o.push(`#define STY_SWAP_${k.toUpperCase()} ${num(W[k], 'poem.swap.' + k)}`);
}
console.log(o.join('\n'));
