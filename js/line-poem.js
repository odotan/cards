/* line-poem.js: writes a story of his down: takes a plan of shared/line-story.js, puts its names into the wording, and throws a poem out that does not scan or whose last lines rest on something that was not shown before.
   main/line_poem.c is the same for Jonemo; line-show/port/tests compares the two, poem by poem. Its numbers are its own: nothing here comes from a phrase, a key or a seed, and nothing goes there. */
window.LINE_POEM = G => {
  'use strict';
  let rand = () => crypto.getRandomValues(new Uint32Array(1))[0] / 4294967296;
  const keys = Object.keys, pick = a => a[Math.floor(rand() * a.length)], but = (a, ...not) => a.filter(n => !not.includes(n)), anyThing = (...not) => pick(but(G.things, ...not)), anyAnimal = (...not) => pick(but(G.animals, ...not));
  const an = s => s === 'cheese' ? 'some cheese' : (/^[aeiou]/i.test(s) && !/^(one|uni|use)/i.test(s) ? 'an ' : 'a ') + s, up = s => s.replace(/^['"]?[a-z]/, c => c.toUpperCase());
  const fill = (s, c) => s.replace(/\{(a |A )?(\w+)\}/g, (_, a, k) => { const cap = /[A-Z]/.test(k[0]), v = c[k] ?? c[k.toLowerCase()]; if (v === undefined) throw Error('no word for ' + k + ' in: ' + s); const t = a ? an(v) : v; return a === 'A ' || cap ? up(t) : t; });
  const WEATHER = { sun: 'It\'s sunny', rain: 'It\'s raining', snow: 'It\'s snowing', moon: 'It\'s night-time', stars: 'It\'s starry', cloud: 'It\'s cloudy', wind: 'It\'s windy', rainbow: 'It\'s lovely' }, HAD = { one: 'x', two: 'b', three: 'c' };
  const ways = (b, c) => b.slice(1).flatMap(q => typeof q === 'function' ? q(c) : [q]).map(q => q[0] === '*' ? c[q.slice(1)] : q), quote = s => { const [a, b] = s.split('|'); return '\'' + a + '\'' + (b ? ' ' + b : ''); };
  // the cast to a poem, two lines a beat. act: the piece of acting that goes with the line; hold: how long it has to stand there to be read
  function write(plot, c) {
    const w = { ...c }, lines = []; for (const k of ['whya', 'whyb', 'whyc']) if (w[k]) w[k] = quote(w[k]); w.weathers = WEATHER[c.sky];
    for (const b of plot.beats) { const all = ways(b, c), way = Math.floor(rand() * all.length), s = all[way]; fill(fill(c[HAD[b[0]]] === 'cheese' ? s.replace('had one', 'had some') : s, w), w).split(' / ').forEach((t, i) => { const text = i || b[0] === 'again' ? t : up(t); lines.push({ text, act: b[0] + i, way, hold: .7 + text.length * .05 }); }); } return lines;
  }
  const beats = s => s.toLowerCase().replace(/hedgehog/g, 'hejhog').replace(/[^a-z ]/g, '').split(' ').reduce((n, w) => n + Math.max(1, (w.replace(/(?<=[aeiouy].*[^aeiouylr])e$|(?<=[aeiouy].*[^aeiouydt])ed$|(?<=[aeiouy].*[^aeiouysxzc])es$/, '').match(/[aeiouy]+/g) || []).length), 0);   // syllables, near enough
  function check(kind, c, lines) {   // is what the end rests on in the beginning? does it scan?
    const said = l => l.map(q => q.text).join(' ').toLowerCase(), start = said(lines.slice(0, 6)), end = said(lines.slice(-4)), late = { hill: ['more'], swap: ['z', 'q'], hat: ['a3', 'p'], round: ['a2', 'a3'] }[kind] || [], word = n => new RegExp('\\b' + n + '\\b');
    if (kind !== 'words' && kind !== 'stack') for (const k in c) if (k !== 'hat' && !late.includes(k) && (G.things.includes(c[k]) || G.animals.includes(c[k])) && word(c[k]).test(end) && !word(c[k]).test(start)) return 'in the end but not in the start: ' + c[k];
    for (const l of lines) if (/[{}]|undefined/.test(l.text)) return 'a hole in: ' + l.text; else if (l.text.length > 64 || beats(l.text) > 15 || beats(l.text) < 8) return 'does not scan: ' + l.text; return '';
  }
  let last = [];   // the kinds of joke told lately: a new story is never one of the last five
  function make(PLOTS, kind) { for (let n = 0; n < 900; n++) { const k = kind || pick(keys(PLOTS).filter(q => !last.includes(q))), c = PLOTS[k].plan(), lines = write(PLOTS[k], c); if (check(k, c, lines)) continue; last = [...last, k].slice(-5); return { kind: k, cast: c, lines }; } throw Error('no story'); }
  return { keys, pick, but, anyThing, anyAnimal, make, write, check, set rand(f) { rand = f; } };
};
