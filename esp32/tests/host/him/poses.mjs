/* the poses that both sides draw, one a line: name ink page face(1 brow 2 lash 4 nose 8 mouth) wears(1 tie 2 headphones 4 hat) edge cx ey e turn alpha, then him_pose in its order */
import fs from 'fs'; import vm from 'vm';
const root = new URL('../../../../phrase-to-seed/', import.meta.url), w = {}; w.window = w; vm.runInNewContext(fs.readFileSync(new URL('shared/styles.js', root), 'utf8'), w); const F = (w.SHARED_STYLES || w.window.SHARED_STYLES).face;
const keys = 'lid lidR px py pr tilt mx wave tm bl br mw mc mo lk nk'.split(' '), rest = { lid: 0, lidR: 0, px: 0, py: 0, pr: F.pupil, tilt: 0, mx: 0, wave: 0, tm: 0, ...F.rest, lk: 1, nk: 1 };
const out = [], DARK = ['c8d3ea', '1c2840'], LIGHT = ['1c2840', 'c8d3ea'];
const add = (name, col, face, on, e, q = {}, turn = 0, alpha = 1, edge = 0) => out.push([name, ...col, face, on, edge, 180, 190, e, turn, alpha, ...keys.map(k => ({ ...rest, ...q })[k])].join(' '));
for (const e of [8, 15, 30, 47]) for (const [c, col] of [['dark', DARK], ['light', LIGHT]]) {
  add(`rest-${c}-${e}`, col, 0, 0, e); add(`all-${c}-${e}`, col, 15, 7, e); add(`aside-${c}-${e}`, col, 2, 4, e, { px: .9, py: -.4 });
  for (const lid of [.3, .5, .7, .85, 1]) add(`lid${lid}-${c}-${e}`, col, 15, 1, e, { lid, lidR: lid });
  add(`turn-${c}-${e}`, col, 15, 7, e, { lid: .35, lidR: .6 }, .4); add(`open-${c}-${e}`, col, 9, 3, e, { mo: .4, mc: -.3 }); add(`fade-${c}-${e}`, col, 15, 0, e, {}, 0, .5);
}
for (const [n, q] of Object.entries(F.moods)) add(`mood-${n}`, DARK, 15, 0, 30, q);
fs.writeFileSync(process.argv[2], out.join('\n') + '\n'); console.log(out.length, 'poses');
