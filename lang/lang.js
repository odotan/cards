// The language of a site: it picks the visitor's own, shows the page in it, and has the menu to change it.
// This file and lang.css are the same on every site; they are kept at github.com/ODOTAN/aftp/tree/main/lang, and README.md there says how a site takes them in.
// The English words are the keys. xx.js, beside this file, holds them in another language. A sentence that isn't there stays English.
const LANG = (() => {
  const ALL = { en: 'English', es: 'Español', pt: 'Português', fr: 'Français', de: 'Deutsch', ru: 'Русский', he: 'עברית', ar: 'العربية', hi: 'हिन्दी', zh: '中文', ja: '日本語' }, RIGHT = ['he', 'ar'], KEY = 'lang';
  const at = document.currentScript, page = document.documentElement, NAMED = ['placeholder', 'aria-label', 'title', 'alt', 'data-title', ...(at.dataset.also || '').split(' ').filter(Boolean)];
  const known = code => { const c = String(code || '').toLowerCase().split(/[-_]/)[0], k = c === 'iw' ? 'he' : c; return Object.hasOwn(ALL, k) ? k : null; };
  const read = store => { try { return known(window[store].getItem(KEY)); } catch { return null; } }, write = (store, code) => { try { code ? window[store].setItem(KEY, code) : window[store].removeItem(KEY); } catch {} };

  // A link with ?lang=xx comes first and holds for this visit. Then what someone picked here before, then the languages of their browser in their own order.
  const link = known(new URLSearchParams(location.search).get('lang')); if (link) write('sessionStorage', link);
  const wanted = link || read('sessionStorage') || read('localStorage') || (navigator.languages || [navigator.language]).map(known).find(Boolean) || 'en';
  let now = 'en', words = {};

  const show = () => { page.style.visibility = ''; };
  if (wanted !== 'en') { page.style.visibility = 'hidden'; addEventListener('DOMContentLoaded', show); document.write(`<script src="${at.src.replace(/lang\.js/, wanted + '.js')}"></${'script'}>`); }      // the words are there before anything is drawn

  // ---- a sentence, with what goes into its {places} ----
  const missing = new Set(), find = text => { if (now !== 'en' && !Object.hasOwn(words, text)) missing.add(text); return Object.hasOwn(words, text) ? words[text] : text; };
  const apart = v => typeof v === 'string' && RIGHT.includes(now) ? `\u2068${v}\u2069` : v;      // a Latin name inside a sentence from right to left keeps its own direction
  const say = (text, more = {}) => find(text).replace(/\{(\w+)\}/g, (all, k) => k in more ? apart(more[k]) : all);

  // ---- the words that stand in the page itself ----
  function put(root = document.body) {
    if (now !== 'en') {
      const walk = document.createTreeWalker(root, NodeFilter.SHOW_ELEMENT | NodeFilter.SHOW_TEXT, n => n.nodeType === 1 && n.matches('script, style, svg, [translate=no]') ? NodeFilter.FILTER_REJECT : NodeFilter.FILTER_ACCEPT);
      for (let n = walk.currentNode; n; n = walk.nextNode()) {
        if (n.nodeType === 3) { const t = n.data.trim().replace(/\s+/g, ' '); if (/\p{L}/u.test(t)) n.data = n.data.match(/^\s*/)[0] + find(t) + n.data.match(/\s*$/)[0]; continue; }
        for (const k of NAMED) if (/\p{L}/u.test(n.getAttribute(k) || '')) n.setAttribute(k, find(n.getAttribute(k)));
      }
      if (root === document.body) { document.title = find(document.title); const about = document.querySelector('meta[name=description]'); if (about) about.content = find(about.content); }
    }
    root.querySelectorAll('[data-lang-menu]').forEach(menu); show();
  }

  // ---- a page whose scripts keep writing new words into it, and that can't be changed to ask for them ----
  // Every word that comes in is looked up, also in the sentences with {places}. What someone types or names is left alone: it isn't in the list, or stands in translate="no".
  function watch(root = document.body) {
    if (now === 'en') return;
    const shapes = Object.keys(words).filter(k => /\{\w+\}/.test(k)).map(k => [new RegExp('^' + k.split(/\{\w+\}/).map(p => p.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')).join('(.+?)') + '$'), k, k.match(/\{\w+\}/g).map(p => p.slice(1, -1))]), mine = new WeakMap();
    const look = t => { if (Object.hasOwn(words, t)) return words[t]; for (const [is, k, names] of shapes) { const m = is.exec(t); if (m) return say(k, Object.fromEntries(names.map((n, i) => [n, Object.hasOwn(words, m[i + 1]) ? words[m[i + 1]] : m[i + 1]]))); } missing.add(t); return t; };
    const off = n => (n.nodeType === 1 ? n : n.parentElement)?.closest('script, style, textarea, [translate=no], [contenteditable]:not([contenteditable=false])');
    const letter = t => { const s = t.data.trim().replace(/\s+/g, ' '); if (mine.get(t) === t.data || !/\p{L}/u.test(s) || off(t)) return; const to = look(s); if (to !== s) t.data = t.data.match(/^\s*/)[0] + to + t.data.match(/\s*$/)[0]; mine.set(t, t.data); };
    const names = e => { for (const k of NAMED) { const v = e.getAttribute(k); if (v && /\p{L}/u.test(v) && mine.get(e)?.[k] !== v && !e.closest('[translate=no]')) { const to = look(v); mine.set(e, { ...mine.get(e), [k]: to }); if (to !== v) e.setAttribute(k, to); } } };
    const all = n => { if (n.nodeType === 3) letter(n); if (n.nodeType !== 1 || off(n) === n) return; names(n); n.childNodes.forEach(all); };
    new MutationObserver(list => { for (const m of list) { if (m.type === 'childList') m.addedNodes.forEach(all); else if (m.type === 'attributes') names(m.target); else letter(m.target); } }).observe(root, { childList: true, subtree: true, characterData: true, attributes: true, attributeFilter: NAMED });
    all(root);
  }

  // ---- the menu ----
  function change(code) {
    write('sessionStorage', null); write('localStorage', code);
    const to = new URL(location.href); to.searchParams.delete('lang'); history.replaceState(null, '', to); location.reload();
  }
  function menu(place) {
    const box = document.createElement('label'), list = document.createElement('select'); box.className = 'lang';
    box.innerHTML = '<svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3c2.6 2.6 3.9 5.6 3.9 9s-1.3 6.4-3.9 9c-2.6-2.6-3.9-5.6-3.9-9s1.3-6.4 3.9-9z"/></svg>';
    list.setAttribute('aria-label', say('Language')); list.translate = false;
    list.append(...Object.entries(ALL).map(([code, name]) => Object.assign(new Option(name, code, false, code === now), { lang: code })));
    list.onchange = () => LANG.change(list.value); box.append(list); place.replaceChildren(box);
  }

  return Object.defineProperties(say, Object.getOwnPropertyDescriptors({
    words(w) { words = w; now = wanted; page.lang = now; page.dir = RIGHT.includes(now) ? 'rtl' : 'ltr'; },
    page: put, watch, menu, change, missing, all: ALL,
    get now() { return now; }, get rtl() { return RIGHT.includes(now); }, get local() { return now === 'en' ? 'en-US' : now; },
    // the same as say, but what goes in can also be a link or another element. Answers a list for append()
    nodes: (text, more) => find(text).split(/(\{\w+\})/).filter(Boolean).map(part => /^\{\w+\}$/.test(part) && more[part.slice(1, -1)] || part),
    many: (n, one, all) => say(n === 1 ? one : all, { n: n.toLocaleString(now === 'en' ? 'en-US' : now) }),
    date: (t, how) => new Date(t).toLocaleDateString(now === 'en' ? 'en-US' : now, how),
    number: n => n.toLocaleString(now === 'en' ? 'en-US' : now),
  }));
})();
