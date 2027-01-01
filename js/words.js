/* words.js: what the app needs of lang/lang.js where it draws. The app's data stays English: a menu's name is also what finds it. It is said in the visitor's language only at the moment it is drawn, by say();
   a story, a phrase, the words of a seed, an address and an amount never go through it. Then how a sentence is cut into rows: at its spaces, and in Chinese and Japanese, which have none, between its words.
   Without lang/ (a copy of this page alone) all of it is English. Plain script, no library; loaded before the app's other scripts, right after lang/lang.js. */
if (typeof LANG === 'undefined') window.LANG = Object.assign((t, more = {}) => t.replace(/\{(\w+)\}/g, (all, k) => k in more ? more[k] : all), { now: 'en', rtl: false, local: 'en-US', all: {}, missing: new Set(), many: (n, one, all) => LANG(n === 1 ? one : all, { n }), number: n => String(n), page() {}, change() {} });
/* The letters of everything the app writes: the device's own, css/montserrat-medium.woff2 (one weight, whatever is asked for), and the system's for a writing that it doesn't have.
   LETTERS_HERE: when they have come; LETTERS_READY: then too, or after a moment without them, so that the app opens all the same */
window.LETTERS = 'Montserrat, -apple-system, system-ui, sans-serif';
window.LETTERS_HERE = window.FontFace && document.fonts ? (f => { document.fonts.add(f); return f.load(); })(new FontFace('Montserrat', 'url(css/montserrat-medium.woff2' + (typeof ASSET_V === 'string' ? ASSET_V : '') + ')', { weight: '100 900' })) : Promise.reject();
window.LETTERS_READY = Promise.race([window.LETTERS_HERE, new Promise(f => setTimeout(f, 2500))]).catch(() => {});
window.WORDS = (() => {
  'use strict';
  const NOSPACE = ['zh', 'ja'].includes(LANG.now), JOINED = ['ar', 'hi'].includes(LANG.now), DENSE = /[\p{Script=Han}\p{Script=Hiragana}\p{Script=Katakana}]/u, RIGHT = /[\u0590-\u08FF\uFB1D-\uFEFC]/, Z = '\u200B';   // Z: no width; a piece that starts with it has no space before it
  const say = t => typeof t === 'string' && /\p{L}/u.test(t) ? LANG(t) : t;
  const cutter = NOSPACE && window.Intl && Intl.Segmenter ? new Intl.Segmenter(LANG.now, { granularity: 'word' }) : null;
  function pieces(w) {   // one run of Chinese or Japanese: its words; what may not start a row stays with the one before, an opening bracket with the one after
    const out = []; let open = ''; for (const s of cutter ? [...cutter.segment(w)].map(q => q.segment) : w) {
      if (/^[\u300C\u300E\u300A\u3010\uFF08(\u201C]$/.test(s)) { open += s; continue; } if (out.length && !open && /^([\p{P}\p{S}\u30FC]+|[\u3041-\u3096]{1,3})$/u.test(s)) out[out.length - 1] += s; else out.push(open + s); open = '';
    }
    if (open) out.push(open); return out.map((q, i) => i ? Z + q : q);
  }
  const of = t => { const w = String(t).split(/\s+/); return NOSPACE ? w.flatMap(q => DENSE.test(q) ? pieces(q) : [q]) : w; };
  const add = (row, w) => !w || w[0] === Z ? row + w : row + ' ' + w, row = list => list.reduce((a, w, i) => i ? add(a, w) : w, '');
  const cut = t => t.split(/ |(?=\u200B)/);   // a row that is made already, into the same words again
  // words that are set one by one: which comes first, second and so on from the left. What is Latin in a sentence from the right keeps its own order
  const order = list => { if (!LANG.rtl) return list.map((_, i) => i); const runs = []; list.forEach((w, i) => { const l = !RIGHT.test(w), r = runs[runs.length - 1]; if (l && r && r.l) r.at.push(i); else runs.push({ l, at: [i] }); }); return runs.reverse().flatMap(r => r.at); };
  if (LANG.rtl && window.CanvasRenderingContext2D) { const C = CanvasRenderingContext2D.prototype, draw = C.fillText; C.fillText = function (t, ...at) { this.direction = RIGHT.test(t) ? 'rtl' : 'ltr'; return draw.call(this, t, ...at); }; }   // where a sentence starts on a canvas; an amount or an address among them stays from the left
  // something that went wrong: its message stays English, as code may look at it, and why() is for the person
  const plain = (t, more = {}) => t.replace(/\{(\w+)\}/g, (all, k) => k in more ? more[k] : all), fault = (t, more) => typeof t === 'function' ? Object.assign(new Error(t(plain)), { said: () => t(LANG) }) : fault(L => L(t, more)), why = e => e && e.said ? e.said() : say(e && e.message);
  const list = (l, L = LANG) => l.length < 2 ? l.join('') : L('{some} and {last}', { some: l.slice(0, -1).join(', '), last: String(l[l.length - 1]) });
  const many = (n, one, all) => LANG(n === 1 ? one : all, { n });   // the digits as an amount or an address has them
  return { say, many, of, add, row, cut, order, fault, why, list, spaced: w => w[0] !== Z, joined: JOINED, nospace: NOSPACE };
})();
