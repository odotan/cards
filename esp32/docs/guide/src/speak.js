// The rhythm of a line: when each word comes and how his mouth goes with it. The same numbers drive the words, the mouth and the mumble, so they can't drift apart.
window.SPEAK = (() => {
  const V = { a: [.52, 760, 1150], e: [.36, 530, 1800], i: [.22, 380, 1950], o: [.5, 560, 880], u: [.3, 330, 900], y: [.22, 380, 1900] };   // how far his mouth opens (in radii of his eye), and the two tones that make the vowel
  // a word's vowels, one for each syllable: groups of vowels, without a silent e at the end
  const parts = w => { let s = w.toLowerCase().replace(/[^a-z]/g, ''); const all = s.match(/[aeiouy]+/g) || ['a']; if (all.length > 1 && /[^aeiouyl]e$|[^aeiou]es$|[^aeioutd]ed$/.test(s)) all.pop(); return all.map(g => g[0]); };
  function beats(say) {   // { words: [{ text, line, at }], syl: [{ at, len, v, hard }], lines: [when each starts], end }, in seconds
    let t = 0; const words = [], syl = [], lines = [];
    say.forEach((l, line) => { lines.push(t); for (const text of l.split(' ')) { words.push({ text, line, at: t }); parts(text).forEach((v, i) => { const len = v === 'i' || v === 'u' ? .15 : .18; syl.push({ at: t, len, v, hard: !i && /^[^aeiouylmnrw']/i.test(text) }); t += len; }); t += /[,.]$/.test(text) ? .2 : .05; } });
    return { words, syl, lines, end: t };
  }
  const open = (b, t) => { for (const s of b.syl) if (t >= s.at && t < s.at + s.len) return V[s.v][0] * Math.sin(Math.PI * Math.min(1, (t - s.at) / s.len * 1.06)); return 0; };
  // the mumble: a buzz at the pitch of a voice through the two tones of each vowel, with the high part cut off, as through a closed door. rate: samples a second
  function mumble(say, rate = 22050, low = false) {
    const b = beats(say), N = Math.ceil((b.end + .1) * rate), out = new Float32Array(N), pole = [[0, 0], [0, 0]]; let ph = 0, lp = 0, seed = 7;
    b.syl.forEach((s, n) => {
      const [, f1, f2] = V[s.v], from = Math.floor(s.at * rate), M = Math.floor(s.len * rate), last = b.syl[n + 1] ? b.syl[n + 1].at - s.at > s.len + .1 : true, p0 = (low ? 150 : 172) * (1 - .1 * s.at / b.end) * [1, 1.12, .97, 1.07][n % 4];
      for (let i = 0; i < M; i++) {
        const q = i / M, hz = p0 * (last ? 1.05 - .22 * q : 1 + .05 * Math.sin(Math.PI * q)), env = Math.min(1, q * 9) * Math.min(1, (1 - q) * 4.5); ph += hz / rate; ph %= 1;
        seed = (seed * 16807) % 2147483647; const hiss = s.hard && q < .14 ? (seed / 1073741824 - 1) * .5 * (1 - q / .14) : 0, src = (1 - 2 * ph) * .5 * env + hiss; let y = 0;
        [[f1, 90, 1], [f2, 130, .55]].forEach(([f, bw, g], k) => { const r = Math.exp(-Math.PI * bw / rate), c = 2 * r * Math.cos(2 * Math.PI * f / rate), [a, d] = pole[k], v = src * (1 - r) + c * a - r * r * d; pole[k] = [v, a]; y += v * g; });
        lp += (y - lp) * .38; out[from + i] = lp;
      } });
    let m = 0; for (const v of out) m = Math.max(m, Math.abs(v)); for (let i = 0; i < N; i++) out[i] *= .5 / (m || 1); return { rate, data: out };
  }
  return { beats, open, mumble, parts };
})();
