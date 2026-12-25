// Puck 1.2: from your words to the wallet's keys, with the pinned libraries in external/ (hashes in
// external/HASHES.sha256) and the wallet math in js/wallet.js, kept unchanged from 1.1 so the same words open the
// same wallet. Nothing here is stored or sent: keys live in this page's memory until the page is closed or the
// wallet is removed.
import { entropyToMnemonic, validateMnemonic, mnemonicToSeedSync, generateMnemonic } from '@scure/bip39';
import { wordlist } from '@scure/bip39/wordlists/english';
import { HDKey } from '@scure/bip32';
import { base58check } from '@scure/base';
import { sha256 } from '@noble/hashes/sha256';
import encodeQR from '@paulmillr/qr';
import decodeQR from '@paulmillr/qr/decode.js';
import WALLET from '../wallet.js';

const hex = b => Array.from(b, x => x.toString(16).padStart(2, '0')).join('');
let open = null;   // { mnemonic, master, accounts }

async function fromPhrase(text, words) {
  const e = await window.PUCK_SEED.phraseEntropy(text, words); if (!e) return null;
  return fromMnemonic(entropyToMnemonic(e, wordlist));
}
function fromMnemonic(mnemonic, passphrase = '') {
  if (!validateMnemonic(mnemonic, wordlist)) return null;
  const master = HDKey.fromMasterSeed(mnemonicToSeedSync(mnemonic, passphrase));
  open = { mnemonic, master, accounts: WALLET.accountKeys(master) };
  return open;
}
// A watch-only wallet from a watch key: it lists addresses and balances and can never spend. Only the watch key is
// kept on this device (localStorage phraseToSeed.watchKey, the same place as 1.1), with Forget to delete it.
const WATCH_STORE = 'phraseToSeed.watchKey';
function fromWatchKey(text) {
  const view = WALLET.parseViewKey(text);   // throws with a plain message if it isn't a watch key or it can spend
  open = { watch: true, view, accounts: view.keys, mnemonic: '' };
  try { localStorage.setItem(WATCH_STORE, view.text); } catch (e) {}
  return open;
}
const savedWatchKey = () => { try { return localStorage.getItem(WATCH_STORE); } catch (e) { return null; } };
const forgetWatchKey = () => { try { localStorage.removeItem(WATCH_STORE); } catch (e) {} if (open && open.watch) open = null; };
// the balance of a coin: its receive and change addresses, until three unused ones in a row
async function balance(id) {
  if (!open) return null; let total = 0n;
  for (const chain of [0, 1]) for (const row of await WALLET.scanChain(id, open.accounts[id], chain, 3)) total += row.balance;
  return WALLET.formatAmount(total, WALLET.COINS[id].decimals) + ' ' + WALLET.COINS[id].unit;
}
// what a scanned QR holds: a watch key, BIP39 words, or any other text (a phrase)
function readScan(text) {
  const t = String(text).trim();
  if (/^CARDS:VIEW1:/i.test(t)) return { kind: 'watch', text: t };
  const w = t.toLowerCase().split(/\s+/).join(' ');
  if (validateMnemonic(w, wordlist)) return { kind: 'words', text: w };
  return { kind: 'phrase', text: t };
}
// read a QR code from a camera picture (ImageData-like: width, height, data)
const readQR = img => { try { return decodeQR(img); } catch (e) { return null; } };
const newMnemonic = bits => generateMnemonic(wordlist, bits);
const coins = () => WALLET.COIN_ORDER.map(id => WALLET.COINS[id]);
const address = (id, i) => open ? WALLET.addressAt(id, open.accounts[id], 0, i) : '';
const watchKey = () => !open ? '' : open.watch ? open.view.text : WALLET.makeViewKey(open.master);
// the private key of one address, in the form that coin's wallets import: WIF for Bitcoin-style coins, hex for Ethereum
function privateKey(id, i) {
  if (!open || open.watch) return ''; const c = WALLET.COINS[id], k = open.master.derive(WALLET.fullPath(id, 0, i)).privateKey;
  if (c.kind === 'account') return '0x' + hex(k);
  const wif = (c.network && c.network.wif) || 0x80;
  return base58check(sha256).encode(Uint8Array.from([wif, ...k, 1]));
}
const forget = () => { open = null; };
// a QR code's dots, rows[y][x] true for dark, with no border (one QR, medium error correction)
const qr = text => encodeQR(String(text), 'raw', { ecc: 'medium', border: 0 });

// a watch key kept from before opens its watch wallet when the page opens
const kept = savedWatchKey();
if (kept) { try { fromWatchKey(kept); if (window.PUCK_WALLET) window.PUCK_WALLET.ready = true; setTimeout(() => window.PUCK_UI && window.PUCK_UI.restart(), 0); } catch (e) {} }
// a long code goes out as two QR codes in turn at most (Ofir: one QR, two at most), and the scanner joins them
const parts = text => WALLET.toParts(text), joiner = () => WALLET.partJoiner();
window.PUCK_KEYS = { parts, joiner, fromPhrase, fromMnemonic, fromWatchKey, savedWatchKey, forgetWatchKey, balance, readScan, readQR, isWatch: () => !!(open && open.watch), newMnemonic, coins, address, watchKey, privateKey, forget, qr, wordlist, isOpen: () => !!open, mnemonic: () => open && open.mnemonic };
