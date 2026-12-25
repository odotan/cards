// Puck 1.2 poem maker, written new (Ofir 2026-12-25: nothing carries over but the seed math).
// A poem is rhyming pairs of lines about one subject, a person or an animal:
//   Jane paints shiny red boats
//   while she finds sleepy goats
// Every random choice is made with the browser's secure random numbers, fair among the words still free, and
// counted, so the poem's strength in bits is exact. Pairs are added until the poem is as strong as the seed:
// 128 bits for 12 words, 256 for 24. A word you swap by hand counts 0 bits, since it's your pick, not chance; if
// that leaves the poem short, Add a line puts in one more pair.
// The words come from dictionaries/*.js (big lists with no word that splits into two words, v1.1.391).
(function () {
  const W = () => window.PHRASE_WORDS;
  // a fair whole number below n, with no bias (rejection sampling)
  function rand(n) {
    if (n <= 1) return 0; const lim = Math.floor(0x100000000 / n) * n, a = new Uint32Array(1);
    do crypto.getRandomValues(a); while (a[0] >= lim); return a[0] % n;
  }
  // A slot is one word or phrase that was picked from a list. Its options are what was free when it was picked.
  function pick(p, kind, options, extra) {
    const i = rand(options.length), text = options[i];
    const s = Object.assign({ kind, text, options: options.slice(), bits: Math.log2(options.length), hand: false }, extra || {});
    p.slots.push(s); return s;
  }
  // a rhyme family, chosen with weight n(n-1) so every ordered pair of rhyming things is equally likely
  function pickFamily(p, fams) {
    const w = fams.map(f => f.length * (f.length - 1)), tot = w.reduce((a, b) => a + b, 0);
    let r = rand(tot), i = 0; while (r >= w[i]) r -= w[i++];
    p.familyBits += Math.log2(tot / w[i]); return fams[i];
  }
  const free = (p, list) => list.filter(x => !p.used.has(x));
  function things(p, line, family) {
    const form = pick(p, 'form', ['one', 'two', 'colour']); form.hidden = true;
    const d1 = pick(p, 'describe', free(p, W().POEM_DESCRIBE), { line }); p.used.add(d1.text);
    const out = [d1];
    if (form.text === 'two') { const d2 = pick(p, 'describe', free(p, W().POEM_DESCRIBE), { line }); p.used.add(d2.text); out.push(d2); }
    if (form.text === 'colour') { const c = pick(p, 'colour', free(p, W().POEM_SIMPLE_COLORS), { line }); p.used.add(c.text); out.push(c); }
    const rh = pick(p, 'thing', family.filter(x => !p.used.has(x)), { line, family }); p.used.add(rh.text); out.push(rh);
    return out;
  }
  function addPair(p) {
    const fams = W().POEM_THINGS.filter(f => !p.families.has(f) && f.filter(x => !p.used.has(x)).length >= 2);
    const family = pickFamily(p, fams.length ? fams : W().POEM_THINGS); p.families.add(family);
    const a = p.lines.length, b = a + 1;
    const l1 = [], l2 = [];
    if (a === 0) { const st = pick(p, 'start', ['', ...W().POEM_STARTS], { line: a }); if (st.text) l1.push(st); else st.hidden = true; }
    l1.push(a === 0 ? p.subject : { text: p.who, fixed: true });
    const v1 = pick(p, 'action', free(p, W().POEM_ACTIONS), { line: a }); p.used.add(v1.text); l1.push(v1, ...things(p, a, family));
    l2.push(pick(p, 'joiner', W().POEM_JOINERS, { line: b }), { text: p.who, fixed: true });
    const v2 = pick(p, 'action', free(p, W().POEM_ACTIONS), { line: b }); p.used.add(v2.text); l2.push(v2, ...things(p, b, family));
    p.lines.push(l1, l2);
  }
  function make(words) {
    const target = words === 24 ? 256 : 128;
    const p = { target, words, slots: [], lines: [], used: new Set(), families: new Set(), familyBits: 0 };
    const kind = pick(p, 'subjectKind', ['person', 'animal']); kind.hidden = true;
    if (kind.text === 'animal') { p.subject = pick(p, 'animal', W().ANIMALS); p.subject.prefix = 'the '; p.who = 'it'; }
    else { const she = pick(p, 'sex', ['she', 'he']); she.hidden = true; p.subject = pick(p, 'name', she.text === 'she' ? W().SHE_NAMES : W().HE_NAMES); p.who = she.text; }
    while (bits(p) < target) addPair(p);
    return p;
  }
  const bits = p => p.familyBits + p.slots.reduce((a, s) => a + (s.hand ? 0 : s.bits), 0);
  // the poem as lines of text, and the same with each word's slot, for tapping
  function lineParts(p) {
    return p.lines.map((parts, i) => {
      const out = []; parts.forEach((s, j) => { const t = (s.prefix || '') + s.text; if (!t) return;
        out.push({ text: (out.length === 0 ? t[0].toUpperCase() + t.slice(1) : t), slot: s.fixed ? null : s }); });
      return out;
    });
  }
  const text = p => lineParts(p).map(l => l.map(x => x.text).join(' ')).join('\n');
  // the words a slot could become: same list, not used elsewhere in the poem, and for a rhyme, the same family
  function swapOptions(p, s) {
    if (s.kind === 'thing') return s.family.filter(x => x === s.text || !p.used.has(x));
    if (['describe', 'colour', 'action', 'animal', 'name'].includes(s.kind)) return s.options.filter(x => x === s.text || !p.used.has(x));
    return s.options.filter(x => x);
  }
  function swap(p, s, word) {
    if (word === s.text) return; p.used.delete(s.text); s.text = word; p.used.add(word); s.hand = true;
  }
  window.PUCK_POEM = { make, text, lineParts, bits, swapOptions, swap, addPair };
})();
