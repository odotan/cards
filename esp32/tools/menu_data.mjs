// menu_data.mjs - writes core/menu_defaults.h from the app's shared/menu.js, so the puck's menus take their order,
// words, titles and colours from the one file the web app reads.
// Run: node tools/menu_data.mjs /path/to/cards > core/menu_defaults.h
import fs from 'fs'; import path from 'path'; import crypto from 'crypto';
const file = path.join(process.argv[2], 'shared', 'menu.js');
const src = fs.readFileSync(file, 'utf8');
const m = src.match(/\/\* SHARED-MENU-JSON \*\/\s*window\.SHARED_MENU\s*=\s*(\{[\s\S]*?\});\s*\/\* END-SHARED-MENU-JSON \*\//);
if (!m) throw new Error('no SHARED-MENU-JSON block in ' + file);
const M = JSON.parse(m[1]);
const STYLES = (() => { const w = {}; new Function('window', fs.readFileSync(path.join(process.argv[2], 'shared', 'styles.js'), 'utf8'))(w); return w.SHARED_STYLES; })(), COINS = STYLES.coin_colours;   // a coin's own pair stands there only
const sha = crypto.createHash('sha256').update(src).digest('hex');
const q = s => JSON.stringify(String(s));                  // a C string: the same escapes as JSON for these words
const hex = (v, n) => { if (!/^#[0-9A-Fa-f]{6}$/.test(v || '')) throw new Error('bad colour ' + n); return '0x' + v.slice(1).toUpperCase(); };
// The palette: the puck keeps the base pair first, then the others in the shared order. A look's colour is found by
// its place in the shared order, so with another palette chosen the colour at the same place is used.
const P = M.palette, order = P.order, base = P.base;
if (!order.includes(base)) throw new Error('the base is not in the palette order');
const puckOrder = [base].concat(order.filter(n => n !== base));
const placeOf = name => { const i = puckOrder.indexOf(name); if (i < 0) throw new Error('no colour called ' + name); return i; };
const o = [];
o.push('/* menu_defaults.h - made by tools/menu_data.mjs from the app\'s shared/menu.js. Do not edit by hand. */');
o.push(`/* SHA-256 of shared/menu.js: ${sha} */`);
o.push('#pragma once');
o.push('#include <stdint.h>');
o.push('#include <stddef.h>');
o.push('#include <stdbool.h>', '#include "sign_icons.h"', '#include "lang.h"');
o.push(`#define MENU_PAL_N ${puckOrder.length}`);
o.push(`/* the default palette as the puck keeps it, base first: ${puckOrder.join(', ')} */`);
o.push('#define MENU_PAL_INIT { ' + puckOrder.map(n => `{ ${hex(P.pairs[n][0], n)}, ${hex(P.pairs[n][1], n)} }`).join(', ') + ' }');
o.push(`/* a look names a colour by its place in the shared order (${order.join(', ')}), as the web app counts it;`);
o.push('   with the default palette on, that colour sits at this place on the puck */');
{ const G = P.schemes; o.push('/* what Random on Colors picks from, base first */', `#define MENU_SCHEMES_N ${G.length}`, `#define MENU_PAIRS ${G[0].length}`, '#define MENU_SCHEMES { ' + G.map(s => '{ ' + s.map(([a, b]) => `{ ${hex(a, 'a scheme')}, ${hex(b, 'a scheme')} }`).join(', ') + ' }').join(', ') + ' }'); }
o.push('/* the ready palettes, base first, the others in the shared order; the first is the default one */', '#define MENU_PALETTE_SETS { ' + P.sets.map(t => { const at = t.coin ? [[...COINS[t.coin].address].reverse(), ...t.pairs] : t.pairs || puckOrder.map(n => P.pairs[n]), two = c => `{ ${(c || ['#000000', '#000000']).map(c => hex(c, t.name)).join(', ')} }`; return `{ ${JSON.stringify(t.name)}, ${t.coin ? q(t.coin) : 'NULL'}, ${two(t.was)}, ${two(t.were)}, ${at.length}, { ${at.map(([a, b]) => `{ ${hex(a, t.name)}, ${hex(b, t.name)} }`).join(', ')} } }`; }).join(', ') + ' }');
o.push('static const uint8_t MENU_DEF_PLACE[MENU_PAL_N] = { ' + order.map(placeOf).join(', ') + ' };');
o.push('/* the same for a scheme of MENU_PAIRS pairs, which are kept by their numbers */', 'static const uint8_t MENU_PAIR_PLACE[MENU_PAIRS] = { ' + P.places.map(k => k - 1).join(', ') + ' };');
o.push('typedef struct { const char *id, *label; uint8_t ci, inv; const char *state[2]; const char *pick[4]; uint8_t pick_n, r; const char *why, *says[4]; float edge; bool arc; uint8_t sign; bool away, acts, box; uint8_t row; const char *under; } menu_look;      /* under: it is about that switch, and pale while that one is off; arc: it lies in the bottom arc, on a screen that has nothing to go back to; pick: the words of a picker, in its marble of radius r, and the line that stands there while it can not be chosen; ci: the place in the shared order; inv: the inverse look; state: a toggle\'s words for off and on, shown under its name */');
o.push('typedef struct { const char *key, *title; uint8_t n; const menu_look *items; bool alike; float inside; bool leads, steps; } menu_screen;');
{ const w = { SHARED_STYLES: STYLES }; new Function('window', fs.readFileSync(path.join(process.argv[2], 'js', 'avatar-parts.js'), 'utf8'))(w); o.push('/* what an avatar can wear at his neck, by its number in js/avatar-parts.js */', `#define MENU_NECKS { ${w.AVATAR_PARTS.part('neck').styles.map(q).join(', ')} }`); }
const scr = [];
for (const [key, s] of Object.entries(M.screens)) {
  if (s.checks) { o.push(`#define MENU_CHECKS_${key.toUpperCase()} { ${s.checks.map(c => `{ ${q(c.key || '')}, ${q(c.label)}, ${c.his ? q(c.his) : 'NULL'}, ${c.bit ?? -1}, ${c.fixed ? 1 : 0} }`).join(', ')} }   /* a page of check marks: each box's setting, its words, its words for Jonemo, its place in an avatar's number, always on */`); o.push(`#define MENU_CHECKS_${key.toUpperCase()}_N ${s.checks.length}`); }
  if (!Array.isArray(s.items) || !s.items.length) {                          // a screen with no marbles (Timing): its title only
    if (s.title) scr.push(`{ ${q(key)}, ${q(s.title)}, 0, NULL }`);
    continue;
  }
  const here = i => (i.on || []).includes('puck'), items = s.items;   // away: only on the web, named for the color it keeps; acts: no circle, so no color
  if (!items.some(here)) continue;
  o.push(`static const menu_look MENU_I_${key}[] = { ` + items.map(i => {
    if (!/^[a-z_]+$/.test(i.id)) throw new Error('bad id ' + i.id);
    const ci = order.indexOf(i.look[0]); if (ci < 0) throw new Error('no colour called ' + i.look[0]);
    if (i.toggle && !(Array.isArray(i.toggle.names) && i.toggle.names.length === 2)) throw new Error('a toggle needs two names: ' + i.id);
    if (i.pick && !(i.pick.names.length <= 4 && i.r)) throw new Error('a picker needs up to 4 names and r: ' + i.id);
    return `{ ${q(i.id)}, ${q(i.label)}, ${ci}, ${i.look[1] ? 1 : 0}${i.toggle ? `, { ${(i.toggle.short || i.toggle.names).map(q).join(', ')} }` : ''}${i.pick ? `, .pick = { ${i.pick.names.map(q).join(', ')} }, .pick_n = ${i.pick.names.length}, .r = ${Math.round(i.r * .928)}${i.pick.why ? `, .why = ${q(i.pick.why)}` : ''}${i.pick.says ? `, .says = { ${i.pick.says.map(q).join(', ')} }` : ''}` : ''}${i.puck_r ? `, .r = ${i.puck_r}` : ''}${i.edge ? `, .edge = ${i.edge.toFixed(2)}f` : ''}${i.arc ? ', .arc = true' : ''}${i.sign ? `, .sign = SIGN_${i.sign.toUpperCase()}` : ''}${here(i) ? '' : ', .away = true'}${i.kind && i.kind !== 'screen' || i.pick || i.toggle ? ', .acts = true' : ''}${i.toggle && i.toggle.box ? ', .box = true' : ''}${i.row ? `, .row = ${i.row === 'middle' ? 2 : 1}` : ''}${i.under ? `, .under = ${q(i.under)}` : ''} }`; }).join(', ') + ' };');
  scr.push(`{ ${q(key)}, ${q(s.title || '')}, ${items.length}, MENU_I_${key}${s.alike || s.inside || s.leads || s.steps ? `, ${!!s.alike}, ${(s.inside || 0).toFixed(3)}f, ${!!s.leads}, ${!!s.steps}` : ''} }`);
}
o.push(`static const menu_screen MENU_SCREENS[] = { ${scr.join(', ')} };`);
o.push(`#define MENU_SCREENS_N ${scr.length}`);
const B = M.bottom_arc || M.bottom || {};   // The dome is the bottom arc
const NB = (B.no_back || []).filter(i => (i.on || []).includes('puck'));   // Every other screen has Back
if (!NB.length || !B.game_popup) throw new Error('no bottom_arc.no_back or game_popup in menu.js');
o.push('/* the screens without Back in the bottom arc and why: */');
for (const i of NB) o.push(`/*   ${i.id}: ${i.why.replace(/\*\//g, '')} */`);
o.push(`#define MENU_NO_BACK_N ${NB.length}`);
o.push(`static const char *const MENU_NO_BACK[MENU_NO_BACK_N] = { ${NB.map(i => q(i.id)).join(', ')} };`);
o.push(`#define MENU_TESTING ${M.testing ? 1 : 0}   /* whether Advanced has the page Testing */`);
o.push(`#define MENU_GAME_POPUP ${q(B.game_popup)}`);
o.push(`#define MENU_KEYBOARD_SPACE ${q(M.screens.keyboard.words.space)}`);
{ const W = M.screens.sim, want = 'gravity,bounce,glide,attract,reach,gap,size,edge_size,edge_deep,edge_gap,glass'; if (W.rows.map(r => r.id).join() !== want) throw new Error('simulator: rows the device does not know'); o.push('enum { ' + W.rows.map(r => 'MENU_SIM_' + r.id.toUpperCase()).join(', ') + ', MENU_SIM_N };', `static const char *const MENU_SIM_NAMES[] = { ${W.rows.map(r => q(r.label)).join(', ')} };`, `#define MENU_SIM_DEMO { ${W.demo.map(q).join(', ')} }`, `#define MENU_SIM_LEAST ${W.least.toFixed(3)}f`, `#define MENU_SIM_RESET ${q(W.reset)}`); }
for (const [k, v] of Object.entries(M.swipes)) if (k !== 'about') o.push(`#define MENU_SWIPES_${k.toUpperCase()} ${q(v)}`);
{ const P = M.screens.page_face; o.push(`#define MENU_PAGE_KINDS { ${P.kinds.map(q).join(', ')} }`, `#define MENU_PAGE_KINDS_N ${P.kinds.length}`, `#define MENU_PAGE_SIZE ${q(P.size.label)}`, `#define MENU_PAGE_SIZES { ${P.size.names.map(q).join(', ')} }`, `#define MENU_PAGE_SIZES_N ${P.size.names.length}`); }
o.push(`#define MENU_FACE_UNSET ${q(M.screens.face.unset)}`, `#define MENU_FACE_GLIDE ${q(M.screens.face.glide.label)}`, `#define MENU_FACE_GLIDES { ${M.screens.face.glide.ways.map(q).join(", ")} }`, `#define MENU_FACE_GLIDES_N ${M.screens.face.glide.ways.length}`, `#define MENU_FACE_PREVIEW ${q(M.screens.face.preview)}`, `#define MENU_FACE_AFTER ${q(M.screens.face.after.label.join('\n'))}`, `#define MENU_TIMING_LIGHT ${q(M.screens.timing.light.label.join('\n'))}`, `#define MENU_TIMING_LIGHT_UNIT ${q(M.screens.timing.light.unit)}`, `#define MENU_TIMING_UNIT ${q(M.screens.timing.unit)}`, `#define MENU_TIMING_NEVER ${q(M.screens.timing.never)}`, `#define MENU_SHOW_WAKE ${q(M.show.wake)}`, `#define MENU_FACE_WHO { ${M.screens.face.who.map(q).join(', ')} }`, `#define MENU_FACE_WHO_N ${M.screens.face.who.length}`, `#define MENU_CLOCKS { ${M.screens.clocks.names.map(q).join(', ')} }`, `#define MENU_CLOCKS_N ${M.screens.clocks.names.length}`, `#define MENU_CLOCK_SECS { ${M.screens.clocks.secs.map(q).join(', ')} }`, `#define MENU_CLOCK_SECS_N ${M.screens.clocks.secs.length}`, `#define MENU_CLOCK_SECS_IS ${q(M.screens.clocks.secs_is.replace("{name}", "%s"))}`, `#define MENU_PAGE_WHO { ${M.screens.page_face.who.map(q).join(', ')} }`, `#define MENU_PAGE_WHO_N ${M.screens.page_face.who.length}`, ...['bulb_low', 'bulb_high', 'bulb_dimmed', 'bulb_bright', 'bulb_dims_locks', 'bulb_off_locks', 'bulb_dims', 'bulb_off', 'bulb_locks', 'secs', 'mins'].map(k => `#define MENU_SHOW_${k.toUpperCase()} ${q(M.show[k].replace('{a}', '%s').replace('{b}', '%s').replace('{n}', '%d'))}`), ...['rests', 'goes', 'keeps'].map(k => `#define MENU_SHOW_${k.toUpperCase()} ${q(M.show[k])}`));
if (!B.pages) throw new Error('no bottom_arc.pages in menu.js');   // Back says which page it leads to
o.push('/* what the bottom arc calls the page Back leads to */');
for (const [k, v] of Object.entries(B.pages)) { if (!/^[a-z_]+$/.test(k)) throw new Error('bad page id ' + k); o.push(`#define PAGE_${k.toUpperCase()} ${q(v)}`); }
const MID = ((M.middle || {}).pages || []).filter(k => B.pages[k]); if (!MID.length) throw new Error('middle.pages in menu.js');   /* a web page that no Back leads to has no name */   // 
o.push(`/* in the middle of something: the screensaver never moves their circles */`, `#define MENU_MIDDLE_N ${MID.length}`, `static const char *const MENU_MIDDLE[MENU_MIDDLE_N] = { ${MID.map(k => q(B.pages[k])).join(', ')} };`);
if (!(M.screens.settings.inside > 0 && M.screens.settings.inside <= 1)) throw new Error('settings.inside');
o.push(`#define MENU_SETTINGS_INSIDE ${M.screens.settings.inside.toFixed(2)}f`);   // 
const AP = M.app; if (!/^[a-z0-9.-]+$/.test(AP.address) || !/^#[a-z]+$/.test(AP.create)) throw new Error('app.address in menu.js');   // 
// code: where the code leads while the address isn't set up yet; the page there sends people on once it is
o.push(`#define MENU_APP_ADDRESS ${q(AP.address)}`, `#define MENU_APP_CREATE ${q((AP.code || 'https://' + AP.address + '/') + AP.create)}`, `#define MENU_APP_TO ${q('https://' + AP.address + '/' + AP.to)}`, ...Object.entries(AP.phone).map(([k, v]) => `#define MENU_PHONE_${k.toUpperCase()} ${q(v)}`));
{ const Q = M.screens.reset, C = v => q(v.replace('{rec}', '%s').replace('{name}', '%s').replace('{n}', '%d')), put = (n, r) => { for (const [k, v] of Object.entries(r)) if (typeof v === 'string' && k !== 'id') o.push(`#define MENU_RESET_${n}_${k.toUpperCase()} ${C(v)}`); }, here = Q.rows.filter(r => r.on.includes('puck'));
  if (here.map(r => r.id).join() !== 'memory,card') throw new Error('reset: rows the device does not know'); o.push('/* Settings > Security > Reset, and a wallet\'s own Delete */'); for (const r of here) put(r.id.toUpperCase(), r); put('BOTH', Q.both); put('SEED', Q.seed); for (const [k, v] of Object.entries(Q.words)) o.push(`#define MENU_RESET_${k.toUpperCase()} ${C(v)}`); }
{ const C = v => q(v.replace(/\{(t|name|day|word)\}/, '%s').replaceAll('{n}', '%d')), W = M.screens.pin.waits, words = (n, w) => { for (const [k, v] of Object.entries(w)) o.push(`#define MENU_${n}_${k.toUpperCase()} ${C(v)}`); };   // the PIN's pages
  o.push('/* Settings > Security > PIN code, and the pages that ask for it */'); words('PIN', M.screens.pin.words); words('COPY', M.screens.pin_copy.words); words('CARD', { ...M.screens.card_wallets.words, ...Object.fromEntries(Object.entries(M.screens.card_wallet.words).map(([k, v]) => ['in_' + k, v])) }); words('LOCK', { ...M.screens.card_lock.words, sub: M.screens.card_lock.sub }); if (W[0][0] !== 0) throw new Error('pin.waits');
  o.push(`#define MENU_PIN_WAITS_N ${W.length}`, `static const struct { uint16_t s; const char *name; } MENU_PIN_WAITS[] = { ${W.map(([s, n]) => `{ ${s}, ${q(n)} }`).join(', ')} };`); }
for (const [k, v] of Object.entries(M.screens.about.words)) o.push(`#define MENU_ABOUT_${k.toUpperCase()} ${q(v)}`);
for (const g of ['codes', 'check', 'wipe']) for (const [k, v] of Object.entries(M[g])) if (k !== 'about') o.push(`#define MENU_${g === 'codes' ? 'CODE' : g.toUpperCase()}_${k.toUpperCase()} ${q(v.replace('{rec}', '%s').replace('{n}', '%d'))}`);   // over and under a code, and before something is deleted
for (const [k, v] of Object.entries(M.screens.another.words)) o.push(`#define MENU_MANY_${k.toUpperCase()} ${q(v.replace('{name}', '%s'))}`); o.push(`#define MENU_MANY_NAME ${q(M.screens.wallet_name.title)}`, `#define MENU_MANY_SUB ${q(M.screens.another.sub)}`, `static const uint8_t MENU_MANY_LOOKS[] = { ${STYLES.wallets.looks.map(l => { const i = order.indexOf(l); if (i < 0) throw new Error('wallets.looks: ' + l); return i; }).join(', ')} };`);   // more than one wallet: the colors take the numbers of the looks above
for (const [k, v] of Object.entries(M.screens.swap.words)) o.push(`#define MENU_SWAP_${k.toUpperCase()} ${q(v)}`);   // the swap wheel's own words
{ const V = M.screens.recorder; if (V.tints.length !== 8) throw new Error('recorder.tints'); o.push('/* the voice recorder: its words, and the colors of its recordings, by their place in the shared order */', `static const uint8_t MENU_REC_TINTS[8] = { ${V.tints.map(n => { const i = order.indexOf(n); if (i < 0) throw new Error('recorder.tints: ' + n); return i; }).join(', ')} };`, ...Object.entries(V.words).map(([k, v]) => `#define MENU_REC_${k.toUpperCase()} ${q(v)}`)); }
for (const [k, v] of Object.entries(M.screens.update.words)) o.push(`#define MENU_UPD_${k.toUpperCase()} ${q(v)}`);   // both versions, wherever a new one is offered
o.push(`#define MENU_UPD_ITSELF ${q(M.screens.update.items.find(i => i.id === 'upd_auto').label)}`);
o.push(`#define MENU_LINE_NEXT ${q(M.screens.line.next)}`);   // Developer > Line stories: between two of them
/* Developer > Sing and iPod: their words and lists, the same as the web app's (js/circle-extras.js). A list is an order of rows; its number is its place in here */
{ const S = M.screens.sing, I = M.screens.ipod, ids = Object.keys(I.lists), C = [];
  for (const [id, l] of Object.entries(I.lists)) { if (!/^[a-z]+$/.test(id)) throw new Error('ipod: bad list ' + id); if (!l.items && !(l.count > 0 && l.each)) throw new Error('ipod: an empty list ' + id);
    for (const [, to] of l.items || []) if (to && !ids.includes(to)) throw new Error('ipod: no list ' + to);
    if (l.items) C.push(`static const pod_row POD_${id.toUpperCase()}[] = { ${l.items.map(([t, to]) => `{ ${q(t)}, ${to ? ids.indexOf(to) : -1} }`).join(', ')} };`); }
  if (ids[0] !== 'top' || I.only.split('{}').length !== 2) throw new Error('ipod: the first list is top, and only has one {}');
  o.push(`#define MENU_SING_HOW ${q(S.how)}`, `#define MENU_POD_MENU ${q(I.menu)}`, `#define MENU_POD_HOW ${q(I.how)}`, `#define MENU_POD_ONLY ${q(I.only.replace('{}', '%s'))}`, 'typedef struct { const char *name; int8_t opens; } pod_row;   /* opens: the list behind it, or -1 */', 'typedef struct { const char *title; uint8_t n; const pod_row *rows; const char *each; } pod_list;   /* no rows: each with its number, 1 to n */', ...C,
    `static const pod_list POD_LISTS[] = { ${Object.entries(I.lists).map(([id, l]) => `{ ${q(l.title)}, ${l.items ? l.items.length : l.count}, ${l.items ? 'POD_' + id.toUpperCase() : 'NULL'}, ${l.each ? q(l.each) : 'NULL'} }`).join(', ')} };`); }
const SV = M.screens.timing;
{ const want = ['sleep_s/dim_on', 'off_s/off_on', 'qr_s/qr_ends'], got = SV.rows.map(r => r.key + (r.on_key ? '/' + r.on_key : ''));   // the puck's three wheels and what each saves
  if (got.join() !== want.join()) throw new Error('the rows of Timing are not the puck\'s: ' + got.join(', '));
  { const C = M.screens.clock.rows; if (C.map(r => r.id).join() !== 'year,month,day,hour,minute' || C[1].names.length !== 12) throw new Error('clock: rows the puck does not know'); o.push('static const char *const MENU_CLOCK_WORDS[5] = { ' + C.map(r => q(r.label.join('\n'))).join(', ') + ' };'); o.push('static const char *const MENU_MONTHS[12] = { ' + C[1].names.map(q).join(', ') + ' };', 'static const char *const MENU_MONTHS_WHOLE[12] = { ' + C[1].whole.map(q).join(', ') + ' };'); for (const k of ['gmt', 'summer', 'full', 'auto', 'date']) o.push(`#define MENU_CLOCK_${k.toUpperCase()} ${q(M.screens.clock[k])}`); }
  o.push('static const char *const MENU_TIMING_WORDS[3] = { ' + SV.rows.map(r => q(r.label.join('\n'))).join(', ') + ' };');
}
const same = new Set(fs.readFileSync(path.join(process.argv[2], 'lang', 'device', 'same.txt'), 'utf8').split('\n').map(l => `"${l}"`));   // names, and what is no text
console.log(o.join('\n').replace(/^(#define (?:MENU|PAGE)_\w+ )("(?:[^"\\]|\\.)*")(?=$| *\/\*)/gm, (all, name, t) => same.has(t) ? all : `${name}LT(${t})`));   // a text by itself is asked for in the language that was chosen (core/lang.h); one in a table is, where it is drawn
