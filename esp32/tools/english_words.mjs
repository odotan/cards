// english_words.mjs - writes components/ears/english.words, the list of English words that ears_like.c looks things up in, from data/scowl-pre.txt of
// https://github.com/en-wl/wordlist at commit 92f7c7b7943e0f51d29a267cb5f402d5ed78f28b (its terms: components/ears/NOTICE.txt).
// Run: node tools/english_words.mjs /path/to/wordlist/data/scowl-pre.txt components/ears/english.words
// The file: "EWL1", how many letters there are (4 bytes), then 3 bytes for each letter: 1 to 26 a to z, 27 ', + 32 a word ends here, + 64 the last letter that can stand in this place, + 128 the word is rude;
// then the number of the first letter that can come next, 0: none. Words that end alike share their ends
import fs from 'fs'; import crypto from 'crypto';
const [from, to] = process.argv.slice(2), COMMON = 40, NAMES = 50;
const src = fs.readFileSync(from, 'utf8'), rude = new Set(), all = new Set(
  "i'm it's that's what's there's he's she's let's who's where's here's how's when's i've i'll i'd we're they're you're wifi bitcoin bitcoins crypto smartphone smartphones iphone android google whatsapp blockchain ethereum jonemo gotten app apps podcast podcasts selfie selfies emoji emojis covid aviv shawarma hummus falafel tiktok uber elon youtube instagram netflix online offline startup startups usb gps chatbot login logout username webpage livestream tel".split(' '));
for (const raw of src.split('\n')) {
  const m = raw.replace(/ #.*/, '').trim().match(/^([[\]\w +&?/.*-]+?): (?:([A-Z_@?.vVD ~!=*-]+[A-Za-z]*): )?(.+)$/); if (!m || raw[0] === '#') continue;
  const sizes = (m[1].match(/(?<= |^)\d\d(?= |$)/g) || []).map(Number); if (!sizes.length) continue;
  if (m[2] && !/(^|\s)[A_][.=]?(\s|$)/.test(m[2])) continue;                          // spelled as in America
  const h = m[3].match(/^(.+?) <([^>]*)>\S*(?: \{[^}]*\})?(?: \([^)]*\))?\s*(?::(.*))?$/); if (!h || /abbr|pre|suf|wp|we/.test(h[2])) continue;
  const name = /\/(upper|person|place|name|demonym)/.test(h[2]); if (name ? !m[1].includes('[name]') || /^[a-z]/.test(h[1]) : h[2].includes('/')) continue;
  if (Math.min(...sizes) > (name ? NAMES : COMMON)) continue;
  const more = [...(h[3] || '').replace(/\(([^|)]*)\|[^)]*\)/g, '$1').replace(/\{[^}]*\}|[()]/g, ' ').matchAll(/(?<![\w'.!-])([A-Za-z][A-Za-z']*)([!@~+?^*-]*)(?=[\s,|]|$)/g)].filter(x => !/[!@~]/.test(x[2])).map(x => x[1]);
  for (const w of [h[1], ...more]) {
    const l = w.toLowerCase(); if (!/^[a-z]+('[a-z]+)?$/.test(l) || /'s$/.test(l) || (l.length === 1 && !'ai'.includes(l)) || l.length > 20) continue;
    all.add(l); if (/\((vulgar|offensive)-/.test(raw)) rude.add(l);
  }
}
for (const w of fs.readFileSync(new URL('../components/trezor_crypto/bip39_english.c', import.meta.url), 'utf8').match(/"[a-z]+"/g)) all.add(w.slice(1, -1));   // those of a mnemonic are always in it
const place = () => ({ next: new Map(), ends: false, rude: false }), root = place();
for (const w of all) { let n = root; for (const c of w) { if (!n.next.has(c)) n.next.set(c, place()); n = n.next.get(c); } n.ends = true; n.rude = rude.has(w); }
const ids = new Map(), same = [], code = c => c === "'" ? 27 : c.charCodeAt(0) - 96;
const id = n => {                                                                // the same letters with the same ends behind them are one place
  const next = [...n.next].map(([c, x]) => [code(c), x.ends, x.rude, id(x)]).sort((a, b) => a[0] - b[0]), key = JSON.stringify(next);
  if (!ids.has(key)) { ids.set(key, same.length); same.push(next); } return ids.get(key);
};
const top = id(root), order = [top, ...same.keys()].filter((x, i) => (i === 0 || x !== top) && same[x].length), at = new Map(); let n = 0;
for (const x of order) { at.set(x, n); n += same[x].length; }
if (n > 65535) throw new Error('too many letters: ' + n);
const out = Buffer.alloc(8 + 3 * n); out.write('EWL1'); out.writeUInt32LE(n, 4); let k = 8;
for (const x of order) same[x].forEach(([c, ends, bad, next], i, l) => { out[k] = c | (ends ? 32 : 0) | (i + 1 === l.length ? 64 : 0) | (bad ? 128 : 0); out.writeUInt16LE(at.get(next) || 0, k + 1); k += 3; });
fs.writeFileSync(to, out);
console.log(`${all.size} words, ${rude.size} of them rude, ${out.length} bytes, sha256 ${crypto.createHash('sha256').update(out).digest('hex')}; source sha256 ${crypto.createHash('sha256').update(src).digest('hex')}`);
