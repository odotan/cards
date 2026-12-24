// The poem: the puck's generator and phrase-to-seed step against the app's own js/page.js (run in jsdom).
import fs from 'fs'; import path from 'path'; import { pathToFileURL } from 'url';
const SITE = path.resolve(process.env.SITE);
const { JSDOM } = (await import(pathToFileURL(process.env.JSDOM).href)).default || await import(pathToFileURL(process.env.JSDOM).href);
const { VirtualConsole } = (await import(pathToFileURL(process.env.JSDOM).href)).default || {}; const vc = new VirtualConsole(); vc.on('jsdomError', e => console.error('JSDOM', e.message, (e.detail && e.detail.stack || '').split('\n').slice(0,3).join(' | '))); const dom = new JSDOM(fs.readFileSync(path.join(SITE, 'index.html'), 'utf8').replace(/<script[\s\S]*?<\/script>/g, ''), { virtualConsole: vc, runScripts: 'outside-only', pretendToBeVisual: true, url: 'https://example.org/' });
const w = dom.window; Object.defineProperty(w, 'crypto', { value: globalThis.crypto, configurable: true }); w.TextEncoder = TextEncoder; w.TextDecoder = TextDecoder; w.scrollTo = () => {};
w.HTMLCanvasElement.prototype.getContext = () => ({ measureText: () => ({ width: 264 }), fillRect() {}, fillText() {}, drawImage() {}, getImageData: () => ({}) });
const lib = fs.readFileSync(path.join(SITE, 'js/libraries.js'), 'utf8');
const bip39 = await import('@scure/bip39'); const { wordlist } = await import('@scure/bip39/wordlists/english');
const { HDKey } = await import('@scure/bip32'); const B = await import('@scure/base');
const S = await import('@noble/curves/secp256k1'); const E = await import('@noble/curves/ed25519');
const H = { ...(await import('@noble/hashes/sha256')), ...(await import('@noble/hashes/sha512')), ...(await import('@noble/hashes/ripemd160')), ...(await import('@noble/hashes/sha3')), ...(await import('@noble/hashes/hmac')) };
w.HIU = { ...bip39, wordlist, HDKey, ...B, secp256k1: S.secp256k1, ed25519: E.ed25519, ...H, qrcode: () => ({ addData() {}, make() {}, getModuleCount: () => 21, isDark: () => false }), decodeQR: () => { throw 0; } };
for (const f of fs.readdirSync(path.join(SITE, 'dictionaries'))) if (f.endsWith('.js')) try { w.eval(fs.readFileSync(path.join(SITE, 'dictionaries', f), 'utf8')); } catch (e) {}
try { w.eval(fs.readFileSync(path.join(SITE, 'js/page.js'), 'utf8')); } catch (e) { console.error('page.js:', e.message); }
try { w.dispatchEvent(new w.Event('DOMContentLoaded')); } catch (e) { console.error('load:', e.message); }
// The puck's poems (from poem_host make N, as JSON lines on stdin): each must give the same seed words in the
// app's own phraseSeedWords, with the app's default settings. Then the app's own poems go through the puck's.
import { execFileSync } from 'child_process';
const lines = fs.readFileSync(0, 'utf8').trim().split('\n').map(l => JSON.parse(l));
let same = 0, bad = 0;
for (const p of lines) {
  const app = await w.APP_PHRASE_WORDS(p.text, p.length);
  const target = { 12: 128, 15: 160, 18: 192, 21: 224, 24: 256 }[p.length];
  if (app === p.words && p.bits >= target && p.bits <= target * 1.25) same++;
  else { bad++; console.log('DIFFERENT', p.length, p.bits, JSON.stringify(p.text), '\n puck', p.words, '\n app ', app); }
}
console.log(`puck poems: ${same} the same in the app, ${bad} different`);
let same2 = 0, bad2 = 0;
for (const len of [12, 15, 18, 21, 24]) for (let i = 0; i < Number(process.env.APP_N || 4); i++) {
  const g = w.APP_MAKE_POEM(len);
  const puck = execFileSync(process.env.POEM_HOST, ['seed', String(len)], { input: g.text }).toString().trim();
  const app = await w.APP_PHRASE_WORDS(g.text, len);
  if (puck === app) same2++; else { bad2++; console.log('DIFFERENT app poem', len, JSON.stringify(g.text), '\n puck', puck, '\n app ', app); }
}
console.log(`app poems: ${same2} the same on the puck, ${bad2} different`);
