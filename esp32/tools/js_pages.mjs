/* js_pages.mjs: node js_pages.mjs: the pages of js/ that the device runs as they are, each through js2cpp.mjs into main/js/, with the words, sizes and colors that they read from shared/ */
import fs from 'fs'; import os from 'os'; import path from 'path'; import vm from 'vm'; import { execFileSync } from 'child_process'; import { fileURLToPath } from 'url';
const T = path.dirname(fileURLToPath(import.meta.url)), ROOT = process.env.APP || path.join(T, '../..'), OUT = path.join(T, '../main/js');
const PAGES = { avatar: { js: ['circle-face', 'his-hand', 'clock-faces', 'avatar-parts', 'avatar-moves', 'avatar-body', 'avatar-draw', 'avatar-stage', 'avatar-round', 'circle-avatar'], menu: ['avatar'], styles: ['avatar', 'face', 'eyelids', 'clothes', 'hand', 'meter'] } };
const w = {}; w.window = w; vm.createContext(w); for (const f of ['styles', 'menu', 'settings']) vm.runInContext(fs.readFileSync(path.join(ROOT, 'shared', f + '.js'), 'utf8'), w);
const run = (...a) => execFileSync(process.execPath, [path.join(T, 'js2cpp.mjs'), ...a], { stdio: 'inherit' }), pick = (o, l) => Object.fromEntries(l.map(k => [k, o[k]])), bare = o => JSON.parse(JSON.stringify(o, (k, v) => /(^|_)(note|about|why)$/.test(k) ? undefined : v));
run('--methods', path.join(OUT, 'js_methods.h')); const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'jsp-'));
for (const [name, P] of Object.entries(PAGES)) {
  const data = path.join(dir, name + '-shared.js'); fs.writeFileSync(data, `window.SHARED_COLORS = ${JSON.stringify(bare(w.SHARED_COLORS))}; window.SHARED_MENU = { screens: ${JSON.stringify(bare(pick(w.SHARED_MENU.screens, P.menu)))} }; window.SHARED_STYLES = ${JSON.stringify(bare(pick(w.SHARED_STYLES, P.styles)))};`);
  run(name, path.join(OUT, name + '_js.cpp'), data, ...P.js.map(f => path.join(ROOT, 'js', f + '.js')));
}
