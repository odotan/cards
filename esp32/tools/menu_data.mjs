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
o.push('#include <stdbool.h>', '#include "sign_icons.h"');
o.push(`#define MENU_PAL_N ${puckOrder.length}`);
o.push(`/* the default palette as the puck keeps it, base first: ${puckOrder.join(', ')} */`);
o.push('#define MENU_PAL_INIT { ' + puckOrder.map(n => `{ ${hex(P.pairs[n][0], n)}, ${hex(P.pairs[n][1], n)} }`).join(', ') + ' }');
o.push(`/* a look names a colour by its place in the shared order (${order.join(', ')}), as the web app counts it;`);
o.push('   with the default palette on, that colour sits at this place on the puck */');
{ const G = P.schemes; o.push('/* what Random on Colors picks from, base first */', `#define MENU_SCHEMES_N ${G.length}`, `#define MENU_PAIRS ${G[0].length}`, '#define MENU_SCHEMES { ' + G.map(s => '{ ' + s.map(([a, b]) => `{ ${hex(a, 'a scheme')}, ${hex(b, 'a scheme')} }`).join(', ') + ' }').join(', ') + ' }'); }
o.push('/* the ready palettes, base first, the others in the shared order; the first is the default one */', '#define MENU_PALETTE_SETS { ' + P.sets.map(t => { const at = t.coin ? [[...COINS[t.coin].address].reverse(), ...t.pairs] : t.pairs || puckOrder.map(n => P.pairs[n]), two = c => `{ ${(c || ['#000000', '#000000']).map(c => hex(c, t.name)).join(', ')} }`; return `{ ${JSON.stringify(t.name)}, ${t.coin ? q(t.coin) : 'NULL'}, ${two(t.was)}, ${two(t.were)}, ${at.length}, { ${at.map(([a, b]) => `{ ${hex(a, t.name)}, ${hex(b, t.name)} }`).join(', ')} } }`; }).join(', ') + ' }');
o.push('static const uint8_t MENU_DEF_PLACE[MENU_PAL_N] = { ' + order.map(placeOf).join(', ') + ' };');
o.push('/* the same for a scheme of MENU_PAIRS pairs, which are kept by their numbers */', 'static const uint8_t MENU_PAIR_PLACE[MENU_PAIRS] = { ' + P.places.map(k => k - 1).join(', ') + ' };');
o.push('typedef struct { const char *id, *label; uint8_t ci, inv; const char *state[2]; const char *pick[4]; uint8_t pick_n, r; const char *why, *says[4]; float edge; bool arc, bulb; uint8_t sign; bool away, acts; } menu_look;      /* bulb: its state is a bulb, lit or not, in place of the two words; arc: it lies in the bottom arc, on a screen that has nothing to go back to; pick: the words of a picker, in its marble of radius r, and the line that stands there while it can not be chosen; ci: the place in the shared order; inv: the inverse look; state: a toggle\'s words for off and on, shown under its name */');
o.push('typedef struct { const char *key, *title; uint8_t n; const menu_look *items; float cheeks[3]; } menu_screen;');
const scr = [];
// The app's Interaction is one page of rows since 1.1.431; until the puck has that page too, it keeps its four circles, each with a page of its own, as they were
if (!Array.isArray(M.screens.interaction.items)) M.screens.interaction = { ...M.screens.interaction, items: [['inertia', 'Inertia', 'Citrus'], ['gravity', 'Gravity', 'Sage'], ['fall', 'Fall time', 'Glacier'], ['elasticity', 'Elasticity', 'Burgundy']].map(([id, label, look]) => ({ id, label, look: [look, false], on: ['web', 'puck'] })) };
for (const [key, s] of Object.entries(M.screens)) {
  if (s.checks) { o.push(`#define MENU_CHECKS_${key.toUpperCase()} { ${s.checks.map(c => `{ ${q(c.key)}, ${q(c.label)}, ${c.group ? q(c.group) : 'NULL'} }`).join(', ')} }   /* a page of check boxes: each box's setting, its words, the group of which only one is checked, and the words of a row of choices */`); o.push(`#define MENU_CHECKS_${key.toUpperCase()}_N ${s.checks.length}`); }
  if (!Array.isArray(s.items) || !s.items.length) {                          // a screen with no marbles (Screensaver): its title only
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
    return `{ ${q(i.id)}, ${q(i.label)}, ${ci}, ${i.look[1] ? 1 : 0}${i.toggle ? `, { ${(i.toggle.short || i.toggle.names).map(q).join(', ')} }` : ''}${i.pick ? `, .pick = { ${i.pick.names.map(q).join(', ')} }, .pick_n = ${i.pick.names.length}, .r = ${Math.round(i.r * .928)}${i.pick.why ? `, .why = ${q(i.pick.why)}` : ''}${i.pick.says ? `, .says = { ${i.pick.says.map(q).join(', ')} }` : ''}` : ''}${i.edge ? `, .edge = ${i.edge.toFixed(2)}f` : ''}${i.arc ? ', .arc = true' : ''}${i.toggle && i.toggle.icon ? ', .bulb = true' : ''}${i.sign ? `, .sign = SIGN_${i.sign.toUpperCase()}` : ''}${here(i) ? '' : ', .away = true'}${i.kind && i.kind !== 'screen' || i.pick || i.toggle ? ', .acts = true' : ''} }`; }).join(', ') + ' };');
  scr.push(`{ ${q(key)}, ${q(s.title || '')}, ${items.length}, MENU_I_${key}${s.cheeks ? `, { ${s.cheeks.map(v => v.toFixed(3) + 'f').join(', ')} }` : ''} }`);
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
o.push(`#define MENU_GAME_POPUP ${q(B.game_popup)}`);
{ const W = M.screens.edges.words; o.push(`#define MENU_EDGES_SIZE ${q(W.size)}`, `#define MENU_EDGES_GAP ${q(W.gap)}`, `#define MENU_EDGES_DEMO { ${W.demo.map(q).join(', ')} }`, `#define MENU_EDGES_DEMO_N ${W.demo.length}`); }
{ const Q = M.quick; o.push(`#define MENU_QUICK_SAY { ${Q.say.map(q).join(', ')} }`, `static const struct { const char *id; const char *words[2]; } MENU_QUICK[] = { ${Q.items.filter(i => (i.on || ['puck']).includes('puck')).map(i => `{ ${q(i.id)}, { ${i.words.map(q).join(', ')} } }`).join(', ')} };`); }
o.push(`#define MENU_SHOW_OFF ${q(M.show.off)}\n#define MENU_SHOW_DIM ${q(M.show.dim)}\n#define MENU_SHOW_ON ${q(M.show.on)}\n#define MENU_SHOW_BRIGHT ${q(M.show.bright)}\n#define MENU_SHOW_WAKE ${q(M.show.wake)}   /* over his show: what the light does, and how to wake him */`);
if (!B.pages) throw new Error('no bottom_arc.pages in menu.js');   // Back says which page it leads to
o.push('/* what the bottom arc calls the page Back leads to */');
for (const [k, v] of Object.entries(B.pages)) { if (!/^[a-z_]+$/.test(k)) throw new Error('bad page id ' + k); o.push(`#define PAGE_${k.toUpperCase()} ${q(v)}`); }
const MID = ((M.middle || {}).pages || []).filter(k => B.pages[k]); if (!MID.length) throw new Error('middle.pages in menu.js');   /* a web page that no Back leads to has no name */   // 
o.push(`/* in the middle of something: the screensaver never moves their circles */`, `#define MENU_MIDDLE_N ${MID.length}`, `static const char *const MENU_MIDDLE[MENU_MIDDLE_N] = { ${MID.map(k => q(B.pages[k])).join(', ')} };`);
if (!(M.screens.settings.inside > 0 && M.screens.settings.inside <= 1)) throw new Error('settings.inside');
o.push(`#define MENU_SETTINGS_INSIDE ${M.screens.settings.inside.toFixed(2)}f`);   // 
const AP = M.app; if (!/^[a-z0-9.-]+$/.test(AP.address) || !/^#[a-z]+$/.test(AP.create)) throw new Error('app.address in menu.js');   // 
// code: where the code leads while the address isn't set up yet; the page there sends people on once it is
o.push(`#define MENU_APP_ADDRESS ${q(AP.address)}`, `#define MENU_APP_CREATE ${q((AP.code || 'https://' + AP.address + '/') + AP.create)}`, ...Object.entries(AP.phone).map(([k, v]) => `#define MENU_PHONE_${k.toUpperCase()} ${q(v)}`));
for (const g of ['codes', 'check', 'wipe']) for (const [k, v] of Object.entries(M[g])) if (k !== 'about') o.push(`#define MENU_${g === 'codes' ? 'CODE' : g.toUpperCase()}_${k.toUpperCase()} ${q(v.replace('{rec}', '%s').replace('{n}', '%d'))}`);   // over and under a code, and before something is deleted
for (const [k, v] of Object.entries(M.screens.another.words)) o.push(`#define MENU_MANY_${k.toUpperCase()} ${q(v.replace('{name}', '%s'))}`); o.push(`#define MENU_MANY_SUB ${q(M.screens.another.sub)}`, `static const uint8_t MENU_MANY_LOOKS[] = { ${STYLES.wallets.looks.map(l => { const i = order.indexOf(l); if (i < 0) throw new Error('wallets.looks: ' + l); return i; }).join(', ')} };`);   // more than one wallet: the colors take the numbers of the looks above
for (const [k, v] of Object.entries(M.screens.swap.words)) o.push(`#define MENU_SWAP_${k.toUpperCase()} ${q(v)}`);   // the swap wheel's own words
{ const V = M.screens.recorder; if (V.tints.length !== 8) throw new Error('recorder.tints'); o.push('/* the voice recorder: its words, and the colors of its recordings, by their place in the shared order */', `static const uint8_t MENU_REC_TINTS[8] = { ${V.tints.map(n => { const i = order.indexOf(n); if (i < 0) throw new Error('recorder.tints: ' + n); return i; }).join(', ')} };`, ...Object.entries(V.words).map(([k, v]) => `#define MENU_REC_${k.toUpperCase()} ${q(v)}`)); }
for (const [k, v] of Object.entries(M.screens.update.words)) o.push(`#define MENU_UPD_${k.toUpperCase()} ${q(v)}`);   // both versions, wherever a new one is offered
o.push(`#define MENU_LINE_NEXT ${q(M.screens.line.next)}`);   // Extras > Line stories: between two of them
/* Extras > Sing and iPod: their words and lists, the same as the web app's (js/circle-extras.js). A list is an order of rows; its number is its place in here */
{ const S = M.screens.sing, I = M.screens.ipod, ids = Object.keys(I.lists), C = [];
  for (const [id, l] of Object.entries(I.lists)) { if (!/^[a-z]+$/.test(id)) throw new Error('ipod: bad list ' + id); if (!l.items && !(l.count > 0 && l.each)) throw new Error('ipod: an empty list ' + id);
    for (const [, to] of l.items || []) if (to && !ids.includes(to)) throw new Error('ipod: no list ' + to);
    if (l.items) C.push(`static const pod_row POD_${id.toUpperCase()}[] = { ${l.items.map(([t, to]) => `{ ${q(t)}, ${to ? ids.indexOf(to) : -1} }`).join(', ')} };`); }
  if (ids[0] !== 'top' || I.only.split('{}').length !== 2) throw new Error('ipod: the first list is top, and only has one {}');
  o.push(`#define MENU_SING_HOW ${q(S.how)}`, `#define MENU_POD_MENU ${q(I.menu)}`, `#define MENU_POD_HOW ${q(I.how)}`, `#define MENU_POD_ONLY ${q(I.only.replace('{}', '%s'))}`, 'typedef struct { const char *name; int8_t opens; } pod_row;   /* opens: the list behind it, or -1 */', 'typedef struct { const char *title; uint8_t n; const pod_row *rows; const char *each; } pod_list;   /* no rows: each with its number, 1 to n */', ...C,
    `static const pod_list POD_LISTS[] = { ${Object.entries(I.lists).map(([id, l]) => `{ ${q(l.title)}, ${l.items ? l.items.length : l.count}, ${l.items ? 'POD_' + id.toUpperCase() : 'NULL'}, ${l.each ? q(l.each) : 'NULL'} }`).join(', ')} };`); }
const SV = M.screens.screensaver;
if (SV && Array.isArray(SV.rows)) {
  const want = ['sleep_s/dim_on', 'dim_s/', 'off_s/off_on', 'qr_s/qr_on'];   // the puck's four drums and what each saves
  const got = SV.rows.map(r => r.key + '/' + (r.on_key || ''));
  if (got.join() !== want.join()) throw new Error('the Screensaver rows are not the puck\'s: ' + got.join(', '));
  const IR = M.screens.interaction.rows; if (IR.length !== 4) throw new Error('interaction: the puck has room for four rows'); o.push('enum { ' + IR.map((r, i) => 'MENU_INTER_' + r.id.toUpperCase() + ' = ' + i).join(', ') + ' };'); o.push('static const char *const MENU_INTER_WORDS[4] = { ' + IR.map(r => q(r.label.join('\n'))).join(', ') + ' };');
  { const C = M.screens.clock.rows; if (C.map(r => r.id).join() !== 'month,day,hour,minute' || C[0].names.length !== 12) throw new Error('clock: rows the puck does not know'); o.push('static const char *const MENU_CLOCK_WORDS[4] = { ' + C.map(r => q(r.label.join('\n'))).join(', ') + ' };'); o.push('static const char *const MENU_MONTHS[12] = { ' + C[0].names.map(q).join(', ') + ' };'); }
  { const Q = M.screens.shading; if (Q.rows.map(r => r.key).join() !== 'shade_light,shade_dark,shade_fade') throw new Error('shading: rows the puck does not know'); o.push('static const char *const MENU_SHADE_WORDS[3] = { ' + Q.rows.map(r => q(r.label.join('\n'))).join(', ') + ' };', '#define MENU_SHADE_UNIT ' + q(Q.unit)); if (Q.ways.length !== 1 || Q.ways[0].key !== 'shade_curve') throw new Error('shading: ways the puck does not know'); o.push('#define MENU_SHADE_WAY ' + q(Q.ways[0].label.join('\n')), `static const char *const MENU_SHADE_WAYS[${Q.ways[0].names.length}] = { ${Q.ways[0].names.map(q).join(', ')} };`); }
  o.push('static const char *const MENU_SAVER_WORDS[4] = { ' + SV.rows.map(r => q(r.label.join('\n'))).join(', ') + ' };');
  o.push('static const char *const MENU_SAVER_KEYS[4] = { ' + SV.rows.map(r => q(r.key)).join(', ') + ' };   /* checked against the puck\'s rows */');
}
console.log(o.join('\n'));
