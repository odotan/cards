// Checks the languages: node tools/lang.mjs
// Every sentence that the app or its install page can show has to be in every file of lang/, with the same {places} in it. It reads the scripts, the page and shared/ themselves, so a new sentence can't be forgotten.
//   node tools/lang.mjs --list      writes all the English ones, one to a line
import { readFileSync, readdirSync } from 'fs';
const at = f => new URL('../' + f, import.meta.url), file = f => readFileSync(at(f), 'utf8'), dir = d => readdirSync(at(d));
// names, and what stays as it is in every language: a coin, a palette, a wallet's own words
const SAME = new Set(['Jonemo', 'BTC', 'ETH', 'iPod', 'Aa', 'Enter', 'Hello Jonemo', 'Jonemo.mp4', 'no sign called', 'QR']);
const all = new Set(), add = t => { t = t?.trim(); if (t && /\p{L}{2}|^In$/u.test(t) && !SAME.has(t)) all.add(t); }, plain = s => s.replace(/\\u([0-9a-fA-F]{4})/g, (q, h) => String.fromCharCode(parseInt(h, 16))).replace(/\\(.)/g, '$1');

// the texts of a call or of a property from here on: up to the end of its first value, or of all of them; not what is only compared, nor what goes into {places}
function texts(js, i, every) {
  const out = []; let deep = 0, was = '';
  for (; i < js.length; i++) {
    const c = js[i]; if (c === "'") { let t = ''; for (i++; js[i] !== "'"; i++) { if (js[i] === '\\') t += js[i++]; t += js[i]; } if (!/[=!]== ?$/.test(was) && !/^ ?[=!]==/.test(js.slice(i + 1, i + 5))) out.push(plain(t)); was = ''; continue; }
    was = (was + c).slice(-5); if (c === '{') { let n = 1; for (i++; n; i++) { if (js[i] === '{') n++; else if (js[i] === '}') n--; } i--; continue; }
    if ('(['.includes(c)) deep++; else if (')]}'.includes(c)) { if (!deep) break; deep--; } else if (!deep && (c === ';' || c === ',' && !every)) break;
  }
  return out;
}
// every text of shared/words.js that a script of the web app asks for
const w = {}; w.window = w; for (const f of ['words', 'menu', 'guide', 'reading']) new Function('window', file('shared/' + f + '.js'))(w);
for (const f of dir('js').filter(f => f.endsWith('.js'))) for (const [, g, k] of file('js/' + f).matchAll(/\bTEXT\.(\w+)\.(\w+)/g)) { const t = w.TEXT[g]?.[k]; if (t === undefined) throw new Error(`js/${f}: no TEXT.${g}.${k}`); add(t.replace(/\n/g, ' ')); }
const code = dir('js').filter(f => /^(circle|wallet|sound|update)/.test(f)).map(f => 'js/' + f);
for (const f of [...code, 'install/index.html', 'lang/lang.js']) {
  const js = file(f).replace(/^\s*\/\/.*$/gm, ''), app = f.startsWith('js/');
  for (const m of js.matchAll(/\b(LANG|WORDS\.many|L|fault|say|tr|act|new Error|press)\(/g)) if (m[1] !== 'say' || /sound|lang\.js/.test(f)) texts(js, m.index + m[0].length, /many/.test(m[1])).forEach(t => { if (/^\p{Lu}|^[\p{Ll}\d]+[ \u2026]|^[\u{201C}\u2713\u2717{]/u.test(t)) add(t); });
  if (app) for (const m of js.matchAll(/[{,] ?(label|note|hint): /g)) texts(js, m.index + m[0].length).forEach(t => { if (/^\p{Lu}|^\p{Ll}+ /u.test(t)) add(t); });
}
// words that wait in a list until they are drawn
const lists = [['js/circle-add.js', /\['\w+', '[^\]]*\]/g], ['js/circle-wallet.js', /\(\{ lock: '[\s\S]*?\}\)\[/g], ['js/circle-wallet.js', /const SPEED = .*/g], ['js/circle-wallet.js', /\['Tap Other coins', 'to add some'\]|\['Tap a coin to add it'\]|\['You\\u2019ve added', 'all the coins'\]/g], ['js/circle-wallet.js', /word: '[^']*'/g], ['js/circle-wallet.js', /\b(?:play|scan)\('[^']*'|'Play it again'|'5 times'/g], ['js/circle-sound.js', /PLAY = '[^']*'|LIVE = '[^']*'/g], ['js/circle-hidden.js', /'(?:Actual|Apparent) wallet'|'your [^']*'/g],
  ['js/wallet-ui.js', /\['(?:Pay|To|Back to this address|Total leaving)'|'Network fee[^']*'/g], ['js/wallet-ui.js', /const VERIFY = \[[\s\S]*?\n  \];|const OFFLINE = \{[\s\S]*?\};/g], ['js/wallet-ui.js', /what: '[^']*'|h: '[^']*'|msg\.textContent = '[^']*'|\? '' : '[^']*'|\? 'This makes [^']*'/g], ['js/wallet.js', /warnings\.push\('[^']*'/g], ['js/circle-swap.js', /\['(?:You|Dad|Mom)'/g], ['install/flow.js', /STEPS = \{[\s\S]*?\}/g], ['install/index.html', /\b(?:none|newest|is): '[^']*'/g]];
const text = /'((?:[^'\\]|\\.)*)'/g;
for (const [f, what] of lists) for (const m of file(f).matchAll(what)) for (const s of m[0].replace(/\{ code: [^\n]*/g, '').matchAll(text)) if (/^\{version|^\p{Lu}[\p{Ll} ]|^\p{Ll}+ |^\d\.? /u.test(s[1])) add(plain(s[1]).replace(/^(Tap Other coins)$/, '$1 to add some').replace(/^(You\u2019ve added)$/, '$1 all the coins'));
for (const t of ['to add some', 'all the coins', 'Mom']) t === 'Mom' ? add(t) : all.delete(t);
// shared/: only what the web app shows of it
const M = w.SHARED_MENU, S = M.screens, G = w.SHARED_GUIDE, web = i => !i.on || i.on.includes('web'), words = (o, ...no) => { for (const [k, v] of Object.entries(o)) if (!no.includes(k)) typeof v === 'string' ? add(v) : words(v, ...no); };
for (const [id, s] of Object.entries(S)) {
  for (const i of (s.items || []).filter(web)) { if (i.id !== 'site') add(i.label); add(i.note); (i.toggle?.names || []).concat(i.pick?.names || [], i.pick?.why || []).forEach(add); }
  if ((s.items || []).some(web) || ['timing', 'wallet_name', 'sim', 'swap', 'seconds'].includes(id)) add(s.title);
  for (const r of [...(s.rows || []), ...(s.ways || [])].filter(web)) { if (id !== 'clock') add([].concat(r.label).join(' ')); if (r.names && id !== 'clock') r.names.forEach(add); } (s.checks || []).forEach(c => { add(c.label); add(c.his); });
}
add(w.SHARED_MENU.codes.listen_seed_web.replace(/\n/g, ' ')); for (const k of ['asks', 'asks_text', 'test', 'skips', 'test_skip', 'test_skip_says', 'wrong', 'wrong_says']) add(S.pin_copy.words[k]); add(S.pin.words.ok);
for (const r of S.reset.rows.filter(web)) { add(r.ask); add(r.says); add(r.line); } for (const k of ['button', 'keep', 'in', 'cancel']) add(S.reset.words[k]); add(S.timing.unit); add(S.timing.never); add(S.face.after.label.join(' ')); add(S.face.preview); [...S.face.who, ...S.clocks.names, ...S.clocks.secs, ...S.page_face.who].filter(t => t !== 'Jonemo').forEach(add); add(S.another.sub); add(S.wallet_name.sub); add(S.another.words.open); add('Wallet {n}'); add(S.line.next); add(S.update.words.updated); add(S.sim.reset); words(S.keyboard.words); S.sim.demo.forEach(add); add(M.codes.in_app); add(M.show.wake); add(M.bottom_arc.game_popup); add(M.bottom_arc.default.label); Object.entries(M.bottom_arc.pages).filter(([k]) => !/^(on_|update|letters|ready|paper|swap_(slots|clicks)|sound)$/.test(k)).forEach(([, v]) => add(v));
words(S.video.words, 'file'); { const { ask, not_now, set_time, set, it_is, no_card, no_card_say, strange, strange_say, out, out_say, unsure, ...rest } = { ...S.recorder.words, ...S.recorder.words_web }; words(rest); }
words(S.sing, 'about'); { const { about, lists, ...rest } = S.ipod; words(rest); for (const l of Object.values(lists)) { add(l.title); (l.items || []).forEach(i => add(i[0])); if (l.each) add(l.each + ' {n}'); } } { const { any_note, ask_slots, ask_clicks, push, chance, click, clicks, alone, split, person, people, slots, ...rest } = S.swap.words; words(rest); add(people); add(slots); add(clicks); add(click); }
for (const id of new Set([...Object.values(G.screens.web), 'back', 'pull', 'pad'])) add(G.lines[id].say.join(' ').trim()); add(G.lines.pad.arc); for (const id of new Set(Object.values(G.screens.tips_of.web))) Object.values(G.tips[id]).forEach(l => add(l.join(' ')));
for (const q of w.SHARED_READING.why_safe) if (q.on.includes('web')) add(q.p); for (const k of ['version', 'released', 'why']) add(w.SHARED_MENU.screens.about.words[k]);
// the avatar maker: its scripts are the device's too, so its words are read where they are listed
{ const A = { window: {} }; const run = f => new Function('window', file('js/' + f + '.js'))(A.window); try { run('avatar-parts'); run('avatar-moves'); } catch (e) { console.error('avatar: ' + e.message); }
  const P = A.window.AVATAR_PARTS, V = A.window.AVATAR_MOVES; for (const p of P.PARTS) { add(p.name); add(p.colorName); p.styles.forEach(add); } V.list.forEach(m => add(m.name)); const { person, attrs, ends, ...rest } = S.avatar.words; words(rest); words(attrs); words(ends); add(person + ' {n}'); add('Dance {n}'); }
// the install page: what stands in it
{ const page = file('install/index.html').replace(/<!--[\s\S]*?-->/g, '').replace(/<(script|style|select|svg)\b[\s\S]*?<\/\1>/g, ''); for (const m of page.matchAll(/>([^<]+)</g)) add(m[1].replace(/\s+/g, ' ')); add(/<meta name="description" content="([^"]*)"/.exec(page)?.[1]); }
if (process.argv[2] === '--list') { console.log([...all].join('\n')); process.exit(); }
let bad = 0;
const places = t => [...new Set(t.match(/\{\w*\}/g) || [])].sort().join();
for (const f of dir('lang').filter(f => /^[a-z]{2}\.js$/.test(f))) {
  let words; new Function('LANG', file('lang/' + f))({ words: w => { words = w; } });
  const gone = [...all].filter(t => !Object.hasOwn(words, t)), extra = Object.keys(words).filter(t => !all.has(t)), odd = Object.entries(words).filter(([k, t]) => !t || places(k) !== places(t));
  bad += gone.length + extra.length + odd.length;
  console.log(`${f} ${Object.keys(words).length} of ${all.size}`); for (const [what, list] of [['missing', gone], ['not used any more', extra], ['its places differ', odd.map(o => o[0])]]) for (const t of list) console.log(`  ${what}: ${t}`);
}
console.log(bad ? `${bad} BAD` : 'all good'); process.exit(bad ? 1 : 0);
