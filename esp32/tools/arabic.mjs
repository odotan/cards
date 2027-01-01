// arabic.mjs: Arabic, joined. A letter looks different at the start, in the middle and at the end of a word, and alone; the device draws what it is given, so lang_data.mjs joins each text when it packs it.
// Alone, a letter has its own Unicode number. Its other looks take numbers of the same block that Arabic itself doesn't use (from 0x671 on), so that each letter stays two bytes and every rule of writing from right to left goes on working.
// Run by itself it prints the letters for letters_more.py: number=where the font has that look (Unicode's Arabic Presentation Forms-B).
import { pathToFileURL } from 'url';
const ONE = 'آأؤإاةدذرزوى', FIRST = [0xFE81, 0xFE83, 0xFE85, 0xFE87, 0xFE8D, 0xFE93, 0xFEA9, 0xFEAB, 0xFEAD, 0xFEAF, 0xFEED, 0xFEEF];   // these never join the one after them: alone, at the end
const ALL = 'ئبتثجحخسشصضطظعغفقكلمنهي', FROM = [0xFE89, 0xFE8F, 0xFE95, 0xFE99, 0xFE9D, 0xFEA1, 0xFEA5, 0xFEB1, 0xFEB5, 0xFEB9, 0xFEBD, 0xFEC1, 0xFEC5, 0xFEC9, 0xFECD, 0xFED1, 0xFED5, 0xFED9, 0xFEDD, 0xFEE1, 0xFEE5, 0xFEE9, 0xFEF1];   // alone, at the end, at the start, in the middle
const LAM = { 'آ': 0xFEF5, 'أ': 0xFEF7, 'إ': 0xFEF9, 'ا': 0xFEFB };   // lam and alef in one: alone, at the end
const look = new Map([['ء', [0x621, 0xFE80]], ['،', [0x60C, 0x60C]], ['؛', [0x61B, 0x61B]], ['؟', [0x61F, 0x61F]], ['ـ', [0x640, 0x640]]]), looks = {}; let next = 0x671;
const give = (k, form, own) => { const n = own ?? next++; look.set(k, [n, form]); return String.fromCharCode(n); };
[...ONE].forEach((c, i) => { looks[c] = [give(c, FIRST[i], c.charCodeAt(0)), give(c + 1, FIRST[i] + 1)]; });
[...ALL].forEach((c, i) => { looks[c] = [give(c, FROM[i], c.charCodeAt(0)), give(c + 1, FROM[i] + 1), give(c + 2, FROM[i] + 2), give(c + 3, FROM[i] + 3)]; });
for (const [c, f] of Object.entries(LAM)) looks['ل' + c] = [give('ل' + c, f), give('ل' + c + 1, f + 1)];
if (next > 0x700) throw new Error('no numbers left');
export function join(text) {
  const s = [...text.replace(/[\u064B-\u0652\u0670]/g, '')], parts = []; for (let i = 0; i < s.length; i++) parts.push(s[i] === 'ل' && LAM[s[i + 1]] ? 'ل' + s[++i] : s[i]);
  const on = p => p === 'ـ' || ALL.includes(p) && p.length === 1, takes = p => p === 'ـ' || !!looks[p];   // joins the one after it; joins the one before it
  return parts.map((p, i) => { const l = looks[p]; if (!l) return p; const before = i > 0 && on(parts[i - 1]), after = on(p) && i + 1 < parts.length && takes(parts[i + 1]); return after ? l[before ? 3 : 2] : l[before ? 1 : 0]; }).join('');
}
if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) console.log([...look.values()].sort((a, b) => a[0] - b[0]).map(v => v.map(n => n.toString(16)).join('=')).join(' '));
