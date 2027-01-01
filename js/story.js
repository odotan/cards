/* story.js: makes the story that a new wallet comes from, out of shared/story.js, and says what else can stand in its places. js/page.js uses it.
   On Jonemo core/story.c does the same from the same file; esp32/tests/host/story-check.mjs holds the two against each other. Plain script, no library. */
window.STORY = (() => {
  'use strict';
  const S = window.SHARED_STORY, GAP = '  ', low = t => t.toLowerCase();   // a gap of two spaces between the sentences: a real new line where it is shown
  const listOf = Object.fromEntries(Object.entries(S.choices).map(([id, c]) => [id, c.from.flatMap(f => S.words[f])])), she = new Set(S.words.she.map(low)), he = new Set(S.words.he.map(low));
  const an = w => /^(uni|use|eu)/i.test(w) || !/^[aeiou]/i.test(w) ? 'a' : 'an';
  const many = w => /(s|x|z|ch|sh)$/.test(w) ? w + 'es' : /[^aeiou]y$/.test(w) ? w.slice(0, -1) + 'ies' : w + 's';
  const as = (slot, w) => slot.many ? many(w) : w, they = name => she.has(low(name)) ? 'she' : he.has(low(name)) ? 'he' : '';
  // the sentences in parts: { text }, or { slot: which choice, an, many }, or { they }
  const PARTS = S.lines.map((l, i) => (i ? GAP : '') + l).join('').split(/(\{[^}]+\})/).filter(Boolean).map(t => { const m = /^\{(?:(a|many) )?(\w+)\}$/.exec(t); return !m ? { text: t } : m[2] === 'they' ? { they: true } : { id: m[2], an: m[1] === 'a', many: m[1] === 'many' }; });

  // a word that other choices of its kind already have can't come again: neither as it is nor as more than one of it
  const free = (slot, slots) => { const gone = new Set(slot.once ? slots.filter(q => q !== slot && q.once === slot.once && q.text).map(q => low(q.text)) : []); return listOf[slot.id].filter(w => !gone.has(low(w)) && !gone.has(low(many(w)))); };
  const slotsOf = parts => [...new Set(parts.map(q => q.slot).filter(Boolean))];

  // pick(n): one of 0 to n - 1, every one as likely. bits: how strong it has to be. Answers its parts, each { text, slot }, and its bits: exactly the choices that were made
  function make(bits, pick) {
    const parts = [], slots = []; let sum = 0;
    for (let k = 0; k < Math.ceil(bits / S.bits); k++) {
      const mine = {}; if (k) parts.push({ text: GAP });
      for (const p of PARTS) {
        if (p.text) { parts.push({ text: p.text }); continue; }
        if (p.they) { parts.push({ text: they(mine.name.text), they: mine.name }); continue; }
        let s = mine[p.id]; if (!s) { s = mine[p.id] = { id: p.id, once: S.choices[p.id].once, many: p.many, hand: false }; const f = free(s, slots); s.text = as(s, f[pick(f.length)]); s.bits = Math.log2(f.length); sum += s.bits; slots.push(s); }
        if (p.an) parts.push({ text: an(s.text) + ' ' }); parts.push({ text: s.text, slot: s });
      }
    }
    return { parts, bits: sum };
  }
  const text = parts => parts.map(q => q.text).join('');
  const fits = (parts, i) => { const s = parts[i].slot; return free(s, slotsOf(parts)).map(w => as(s, w)); };   // all that can stand there, as it would stand there, with what is there now
  // another word in a place, and wherever the story says it again; a or an before it, and she or he, go along
  function put(parts, i, word) {
    const s = parts[i].slot; s.text = word;
    parts.forEach((q, n) => { if (q.slot === s) { q.text = word; if (/^an? $/.test(parts[n - 1]?.text || '')) parts[n - 1].text = an(word) + ' '; } if (q.they === s && they(word)) q.text = they(word); });
  }
  return { make, text, fits, put, an, many, GAP };
})();
