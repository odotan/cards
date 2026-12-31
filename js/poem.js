/* poem.js: makes the rhyming poem that a new wallet can come from in place of a story, out of shared/poem.js, and says what else can stand in its places. js/page.js uses it, as it does js/story.js.
   On Jonemo core/poem.c does the same from the same file. Plain script, no library.
   A poem follows one person or animal. Half of those about a person open on the name, with a line that rhymes on it; then come pairs of lines, each pair on a family of rhymes of its own, until there are bits enough. */
window.POEM = (() => {
  'use strict';
  const W = window.SHARED_POEM, { GAP, an, text } = window.STORY, low = t => t.toLowerCase();

  function build(bits, pick) {
    const parts = [], used = new Set(); let sum = 0, line = 0;
    const one = a => { sum += Math.log2(a.length); return a[pick(a.length)]; };                      // one of these, every one as likely, and counted
    const weighted = (a, w) => { const all = w.reduce((x, y) => x + y, 0); let r = pick(all), i = 0; while (r >= w[i]) r -= w[i++]; sum += Math.log2(all / w[i]); return a[i]; };
    const say = t => { if (t) parts.push({ text: t }); }, lines = () => { if (line++) say(GAP); }, gap = () => say(' ');
    const put = (list, but) => {                                                                     // a word of a list that the poem does not have yet
      const free = list.filter(w => !(but || used).has(w)), from = free.length ? free : list, w = one(from); (but || used).add(w); const slot = { list, bits: Math.log2(from.length), hand: false }; parts.push({ text: w, slot }); return w;
    };
    const article = f => { const i = parts.length; f(); parts.splice(i, 0, { text: an(parts[i].text) + ' ' }); };
    const adjectives = () => {                                                                       // one to four: how it is, and then a color
      const n = weighted([1, 2, 3, 4], [20, 30, 30, 20]); if (n === 1) { put(one(['feeling', 'color']) === 'feeling' ? W.feelings : W.colors); gap(); return; }
      for (let i = 1; i < n; i++) { put(W.feelings); gap(); } put(W.colors); gap();
    };
    const things = (family, ends) => {                                                               // one or two words that say how they are, the second one maybe a color, and what rhymes
      const form = one(['one', 'two', 'color']); put(W.describe); gap(); if (form === 'two') { put(W.describe); gap(); } if (form === 'color') { put(W.plain_colors); gap(); } put(family, ends);
    };
    let she = false, it = false, first = () => {};
    if (one(['person', 'animal']) === 'animal') { it = true; first = () => { say('the '); put(W.animals); }; }
    else if (one(['name', 'plain']) === 'name') {
      const n = one(W.names), ends = new Set(); she = n.she; used.add(n.name); first = () => say(n.name);
      lines(); put(W.intros); gap(); say(n.name); lines();
      const form = one(['who', 'with', 'and']);
      if (form === 'and') { say('and ' + (she ? 'her ' : 'his ')); adjectives(); put(n.rhymes, ends); }
      else { if (form === 'who') { say('who '); put(W.verbs); gap(); } else say('with '); article(() => { adjectives(); put(n.rhymes, ends); }); }
    } else { she = one([true, false]); first = () => put(she ? W.she : W.he); }
    const subj = it ? 'it' : she ? 'she' : 'he', poss = it ? 'its ' : she ? 'her ' : 'his ', gone = new Set();
    while (sum < bits) {
      const free = W.things.filter(f => !gone.has(f)), from = free.length ? free : W.things, family = weighted(from, from.map(f => f.length * (f.length - 1))), ends = new Set(); gone.add(family);   // every pair of rhymes as likely as the next
      const shape = one(['second', 'first', 'neither']), opens = !line;                              // where someone close to them comes in
      lines(); if (opens && one(['start', 'bare']) === 'start') { put(W.starts); gap(); } if (shape === 'first') { say('with ' + poss); put(W.relatives); gap(); }
      if (opens) first(); else say(subj); gap(); put(W.actions); gap(); things(family, ends);
      lines(); put(W.joiners); gap(); if (shape === 'second') { say(poss); put(W.relatives); } else say(subj); gap(); put(W.actions); gap(); things(family, ends);
    }
    capitals(parts); return { parts, bits: sum };
  }
  function capitals(parts) { parts.forEach((q, i) => { if ((!i || parts[i - 1].text === GAP) && q.text !== GAP) q.text = q.text[0].toUpperCase() + q.text.slice(1); }); }   // at the start of every line

  // pick(n): one of 0 to n - 1, every one as likely. bits: how strong it has to be, at the least; of many tries the one that goes least over it
  function make(bits, pick) { let best = null; for (let i = 0; i < 300 && !(best && best.bits <= bits * 1.03); i++) { const p = build(bits, pick); if (!best || p.bits < best.bits) best = p; } return best; }
  const fits = (parts, i) => { const s = parts[i].slot, gone = new Set(parts.filter(q => q.slot && q.slot !== s).map(q => low(q.text))); return s.list.filter(w => !gone.has(low(w))); };   // all that can stand there, with what is there now
  function put(parts, i, word) { parts[i].text = word; if (/^an? $/i.test(parts[i - 1]?.text || '')) parts[i - 1].text = an(word) + ' '; capitals(parts); }   // another word in a place, with a or an before it
  return { make, text, fits, put, an, GAP };
})();
