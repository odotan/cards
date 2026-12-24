// Every coin's addresses 0 and 1, path and private key, from the app's own js/page.js (run in jsdom).
import fs from 'fs'; import path from 'path'; import { pathToFileURL } from 'url';
const SITE = path.resolve(process.env.SITE);
const { JSDOM } = (await import(pathToFileURL(process.env.JSDOM).href)).default || await import(pathToFileURL(process.env.JSDOM).href);
const { VirtualConsole } = (await import(pathToFileURL(process.env.JSDOM).href)).default || {}; const vc = new VirtualConsole(); vc.on('jsdomError', e => console.error('JSDOM', e.message, (e.detail && e.detail.stack || '').split('\n').slice(0,3).join(' | '))); const dom = new JSDOM(fs.readFileSync(path.join(SITE, 'index.html'), 'utf8').replace(/<script[\s\S]*?<\/script>/g, ''), { virtualConsole: vc, runScripts: 'outside-only', pretendToBeVisual: true, url: 'https://example.org/' });
const w = dom.window; w.TextEncoder = TextEncoder; w.TextDecoder = TextDecoder; w.scrollTo = () => {};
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
const words = 'abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about';
const seed = bip39.mnemonicToSeedSync(words), m = HDKey.fromMasterSeed(seed);
for (const c of w.APP_COINS) for (const i of [0, 1]) {
  const pk = w.APP_COIN_KEY(c, seed, i, m), s = w.APP_COIN_SECRET(c, pk);
  console.log(c.id, i, w.APP_COIN_ADDRESS(c, seed, i, m), w.APP_COIN_PATH(c, i), s.kind, s.text);
}
