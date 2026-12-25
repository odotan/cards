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
const newMnemonic = bits => generateMnemonic(wordlist, bits);
const coins = () => WALLET.COIN_ORDER.map(id => WALLET.COINS[id]);
const address = (id, i) => open ? WALLET.addressAt(id, open.accounts[id], 0, i) : '';
const watchKey = () => open ? WALLET.makeViewKey(open.master) : '';
// the private key of one address, in the form that coin's wallets import: WIF for Bitcoin-style coins, hex for Ethereum
function privateKey(id, i) {
  if (!open) return ''; const c = WALLET.COINS[id], k = open.master.derive(WALLET.fullPath(id, 0, i)).privateKey;
  if (c.kind === 'account') return '0x' + hex(k);
  const wif = (c.network && c.network.wif) || 0x80;
  return base58check(sha256).encode(Uint8Array.from([wif, ...k, 1]));
}
const forget = () => { open = null; };
// a QR code's dots, rows[y][x] true for dark, with no border (one QR, medium error correction)
const qr = text => encodeQR(String(text), 'raw', { ecc: 'medium', border: 0 });

window.PUCK_KEYS = { fromPhrase, fromMnemonic, newMnemonic, coins, address, watchKey, privateKey, forget, qr, wordlist, isOpen: () => !!open, mnemonic: () => open && open.mnemonic };
