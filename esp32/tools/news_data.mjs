// news_data.mjs <app dir>: core/news_data.h from the app's shared/news.js. The first version there has to be the one that is made, so that no update comes without its lines.
import { readFileSync } from 'fs';
const dir = process.argv[2], w = {}; new Function('window', readFileSync(dir + '/shared/news.js', 'utf8'))(w);
const now = /PAGE_VERSION = 'v([\d.]+)'/.exec(readFileSync(dir + '/index.html', 'utf8'))[1], num = v => v.split('.').reduce((n, x, i) => n * (i ? 10000 : 1) + +x, 0);
if (w.NEWS[0].v !== now) { console.error(`shared/news.js begins with ${w.NEWS[0].v}, this is ${now}`); if (process.argv[3]) process.exit(1); }
w.NEWS.forEach((n, i) => { if (i && num(n.v) >= num(w.NEWS[i - 1].v)) throw new Error(n.v + ': the newest first'); if (!n.lines.length || n.lines.length > 3 || n.lines.some(t => t.length > 56 || !/^[A-Z0-9]/.test(t) || /[,:]$/.test(t))) throw new Error(n.v + ': one to three sentences, each whole and of 56 letters at most'); });
console.log(['/* news_data.h - made by tools/news_data.mjs from the app\'s shared/news.js. Do not edit by hand. */', '#pragma once', 'static const struct { const char *v, *line[3]; } NEWS[] = {',
  ...w.NEWS.map(n => `    { "${n.v}", { ${n.lines.map(t => JSON.stringify(t)).join(', ')} } },`), '};'].join('\n'));
