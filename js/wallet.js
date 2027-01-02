/* Wallet code for index.html (js/wallet-ui.js uses it): the offline signer and the online device.
   Written for this project. It is an ES module and touches no page element, so
   it can be tested on its own (see phrase-to-seed-tools/test-wallet.mjs).

   What is in here
     1. Coins        Bitcoin, Litecoin, Dogecoin, Dash, Ethereum and Solana: paths, networks, block explorers.
     2. QR text      Everything that goes into a QR code is upper case letters, digits and : . -
                     so the QR code can use its compact alphanumeric mode. Bytes are written in base32.
     3. View key     One account public key per coin (BIP-32 "xpub"), plus the seed's fingerprint.
                     It can list every address and its balance, and it can never spend.
     4. Addresses    Address i on the receive chain (0) or the change chain (1) of a coin.
     5. Network      Balances, unspent coins, fees and sending, for the online phone only.
     6. Payments     The online phone builds an unsigned payment; the offline phone checks it,
                     shows plainly who gets what, signs it, and gives back the signed payment.
     7. Solana       Its payments, which are only good for half a minute after their go signal.
     8. Animated QR  A long text is cut into parts that loop on screen; the scanner joins them.

   Paths are the same as on the address cards (js/page.js COINS):
     Bitcoin  m/84'/0'/0'/0/i  (native segwit, bc1q...)
     Litecoin m/44'/2'/0'/0/i  (L...)
     Dogecoin m/44'/3'/0'/0/i  (D...)
     Dash     m/44'/5'/0'/0/i  (X...)
     Ethereum m/44'/60'/0'/0/i (0x...)
     Solana   m/44'/501'/i'/0'
     XRP      m/44'/144'/0'/0/i  (r...)
     Tron     m/44'/195'/0'/0/i  (T...)
   The view key holds the key at the account level (the first three steps), and
   the online phone works out .../0/i and .../1/i from it. Solana's keys have no public way down,
   so the view key holds its first addresses themselves, and the first one of XRP and of Tron, since there one address is what people use. */
import * as btc from '@scure/btc-signer';
import { base32nopad, base58, base58check, base58xrp, hex } from '@scure/base';
import { HDKey } from '@scure/bip32';
import { secp256k1 } from '@noble/curves/secp256k1';
import { ed25519 } from '@noble/curves/ed25519';
import { keccak_256 } from '@noble/hashes/sha3';
import { sha256 } from '@noble/hashes/sha256';
import { sha512 } from '@noble/hashes/sha512';

const b58c = base58check(sha256);
const enc = new TextEncoder(), dec = new TextDecoder();

/* -------------------------------------------------------
   1. COINS
   ------------------------------------------------------- */
// kind 'utxo': Bitcoin-style coins that spend unspent outputs. kind 'account': Ethereum. kind 'solana': Solana.
// script: how an address is made from a public key. sites: the servers that the online phone asks, one after the other, from shared/amounts.js.
const COINS = {
  btc: { id: 'btc', name: 'Bitcoin', unit: 'BTC', kind: 'utxo', script: 'p2wpkh', account: "m/84'/0'/0'",
    network: btc.NETWORK, txLink: 'https://mempool.space/tx/', addrLink: 'https://mempool.space/address/',
    dust: 546n, version: 2 },
  ltc: { id: 'ltc', name: 'Litecoin', unit: 'LTC', kind: 'utxo', script: 'p2pkh', account: "m/44'/2'/0'",
    network: { bech32: 'ltc', pubKeyHash: 0x30, scriptHash: 0x32, wif: 0xb0 }, txLink: 'https://litecoinspace.org/tx/', addrLink: 'https://litecoinspace.org/address/', dust: 5460n, version: 2 },
  doge: { id: 'doge', name: 'Dogecoin', unit: 'DOGE', kind: 'utxo', script: 'p2pkh', account: "m/44'/3'/0'",
    network: { bech32: 'doge', pubKeyHash: 0x1e, scriptHash: 0x16, wif: 0x9e }, txLink: 'https://live.blockcypher.com/doge/tx/', addrLink: 'https://live.blockcypher.com/doge/address/', dust: 1000000n, version: 1 },
  dash: { id: 'dash', name: 'Dash', unit: 'DASH', kind: 'utxo', script: 'p2pkh', account: "m/44'/5'/0'",
    network: { bech32: 'dash', pubKeyHash: 0x4c, scriptHash: 0x10, wif: 0xcc }, txLink: 'https://insight.dash.org/insight/tx/', addrLink: 'https://insight.dash.org/insight/address/', dust: 5460n, version: 1 },
  eth: { id: 'eth', name: 'Ethereum', unit: 'ETH', kind: 'account', account: "m/44'/60'/0'" },
  xrp: { id: 'xrp', name: 'XRP', unit: 'XRP', kind: 'xrp', account: "m/44'/144'/0'", txLink: 'https://livenet.xrpl.org/transactions/', addrLink: 'https://livenet.xrpl.org/accounts/' },
  trx: { id: 'trx', name: 'Tron', unit: 'TRX', kind: 'tron', account: "m/44'/195'/0'", txLink: 'https://tronscan.org/#/transaction/', addrLink: 'https://tronscan.org/#/address/' },
  sol: { id: 'sol', name: 'Solana', unit: 'SOL', kind: 'solana', txLink: 'https://explorer.solana.com/tx/', addrLink: 'https://explorer.solana.com/address/' },
};
const SITES = (globalThis.window || globalThis).SHARED_AMOUNTS || {};   // shared/amounts.js, the devices' too
for (const id in SITES) { const q = SITES[id]; if (q.chain) COINS[id] = { ...COINS.eth, id, name: q.name, unit: q.unit, chainId: q.chain, more: !!q.more, txLink: q.site + '/tx/', addrLink: q.site + '/address/' }; if (COINS[id]) Object.assign(COINS[id], { decimals: q.decimals, sites: [q, ...(q.spare || [])].map(s => typeof s === 'string' ? { how: q.how, at: s } : { how: s.how || q.how, at: s.at, rpc: s.rpc, ws: s.ws, no: s.no || [] }).map(s => ({ no: [], ...s, rpc: s.rpc || s.at + (s.how === 'tron' ? '/jsonrpc' : '') })) }); }
const TOKENS = (globalThis.window || globalThis).SHARED_TOKENS || {};   // the dollar coins, one here for each network they are on: 'usdc.base'. home: that network's own coin, which the fee is paid in
for (const id in TOKENS) for (const net in TOKENS[id].on) { const t = TOKENS[id]; COINS[id + '.' + net] = { ...COINS[net], id: id + '.' + net, unit: t.unit, decimals: t.decimals, token: t.on[net], copy: (t.copies || []).includes(net), home: net }; }
const homeOf = coin => coin.token ? COINS[coin.home] : coin;
const tokenOf = (home, at) => { const q = Object.values(COINS).find(c => c.home === home && c.token.toLowerCase() === String(at).toLowerCase()); if (!q) throw new Error(TEXT.payment.unknown_token); return q; };
const networkOf = chain => Object.values(COINS).find(c => c.chainId === Number(chain) && !c.token);   // Ethereum and the networks like it: a payment says by its number which one it is for
const withNetworks = keys => { if (keys.eth) for (const id in COINS) if (COINS[id].kind === 'account') keys[id] = keys.eth; for (const id in TOKENS) if (keys.eth) keys[id] = keys.eth; return keys; };   // they share Ethereum's account
const COIN_ORDER = ['btc', 'eth', 'doge', 'ltc', 'dash'];   // those with an account key in the view key, in the order of the coin list in index.html (market cap)
const SOL_SHOWN = 1;   // so many Solana addresses go into the view key: with one more it no longer fits one code on the device

/* -------------------------------------------------------
   Amounts. Coins are counted in whole small units (satoshis, wei) as BigInt,
   so there is never a rounding error. These turn them into text and back.
   ------------------------------------------------------- */
function formatAmount(units, decimals, maxShown = 8) {
  const neg = units < 0n; if (neg) units = -units;
  const s = units.toString().padStart(decimals + 1, '0');
  let whole = s.slice(0, s.length - decimals), frac = s.slice(s.length - decimals).slice(0, maxShown).replace(/0+$/, '');
  return (neg ? '-' : '') + whole + (frac ? '.' + frac : '');
}
function parseAmount(text, decimals) {
  const t = String(text).trim().replace(/,/g, '');
  if (!/^\d*\.?\d*$/.test(t) || t === '' || t === '.') throw new Error(TEXT.pay.type_amount_like_0_0015);
  const [w, f = ''] = t.split('.');
  if (f.length > decimals) throw fault(TEXT.pay.too_many_digits_after_point_at, { n: decimals });
  return BigInt((w || '0') + f.padEnd(decimals, '0'));
}

/* -------------------------------------------------------
   2. QR TEXT: base32 for bytes, so the whole text fits the QR alphanumeric mode
   ------------------------------------------------------- */
const toB32 = bytes => base32nopad.encode(bytes);
const fromB32 = text => base32nopad.decode(text.toUpperCase());

/* -------------------------------------------------------
   3. VIEW KEY
   CARDS:VIEW1:<fingerprint, 8 hex digits>:BTC.<base32 of the account's public key and chain code, 65 bytes>:ETH.<...>:...:SOL.<base32 of its first addresses, 32 bytes each>:XRP.<the 20 bytes of its first address>:TRX.<the same>
   Older ones have the whole 78-byte xpub for each account; what it says besides, the account's place is known anyway
   ------------------------------------------------------- */
const fpHex = n => (n >>> 0).toString(16).padStart(8, '0').toUpperCase();

function accountKeys(master) {
  const out = {};
  for (const id of COIN_ORDER) out[id] = master.derive(COINS[id].account);
  return withNetworks(out);
}
function makeViewKey(master, sol = []) {                     // sol: Solana's addresses, from the first on
  const keys = accountKeys(master);
  const parts = ['CARDS', 'VIEW1', fpHex(master.fingerprint)];
  for (const id of COIN_ORDER) parts.push(id.toUpperCase() + '.' + toB32(joined(keys[id].publicKey, keys[id].chainCode)));
  if (sol.length) parts.push('SOL.' + toB32(joined(...sol.slice(0, SOL_SHOWN).map(a => base58.decode(a)))));
  parts.push('XRP.' + toB32(master.derive(fullPath('xrp', 0, 0)).pubKeyHash));
  parts.push('TRX.' + toB32(tronOf(master.derive(fullPath('trx', 0, 0)).publicKey)));
  return parts.join(':');
}
/* The same watch key for a device that hears it: the fingerprint, then each coin's part in the order above, without their names and in base32 as one, which is shorter to play */
function watchSound(view) { const p = String(view).split(':'), at = id => fromB32(p.find(q => q.startsWith(id.toUpperCase() + '.')).split('.')[1]); return 'CARDS:WATCH1:' + toB32(joined(hex.decode(p[2].toLowerCase()), ...[...COIN_ORDER, 'sol', 'xrp', 'trx'].map(id => at(id).slice(0, id === 'sol' ? 32 : undefined)))); }
function parseViewKey(text) {
  const p = String(text).trim().toUpperCase().split(':');
  if (p[0] !== 'CARDS' || p[1] !== 'VIEW1' || !/^[0-9A-F]{8}$/.test(p[2] || '')) throw new Error(TEXT.pay.not_view_only_key_from_cards);
  const view = { fingerprint: parseInt(p[2], 16), keys: {}, text: p.join(':') };
  for (const part of p.slice(3)) {
    const [name, data] = part.split('.'); const id = (name || '').toLowerCase();
    if (!COINS[id] || COINS[id].chainId > 1) continue;   // a newer page may add coins this page doesn't know yet
    if (COINS[id].kind === 'solana') { const b = fromB32(data); if (!b.length || b.length % 32) throw fault(TEXT.pay.coin_key_not_account_key, { coin: COINS[id].name }); view.keys[id] = Array.from({ length: b.length / 32 }, (_, i) => base58.encode(b.slice(32 * i, 32 * i + 32))); continue; }
    if (COINS[id].kind === 'xrp') { const b = fromB32(data); if (b.length !== 20) throw fault(TEXT.pay.coin_key_not_account_key, { coin: COINS[id].name }); view.keys[id] = [xrpAddress(b)]; continue; }
    if (COINS[id].kind === 'tron') { const b = fromB32(data); if (b.length !== 20) throw fault(TEXT.pay.coin_key_not_account_key, { coin: COINS[id].name }); view.keys[id] = [tronAddress(b)]; continue; }
    const d = fromB32(data), key = d.length === 65 ? new HDKey({ publicKey: d.slice(0, 33), chainCode: d.slice(33), depth: 3, index: 0x80000000 }) : HDKey.fromExtendedKey(b58c.encode(d));
    if (key.privateKey) throw new Error(TEXT.pay.key_can_spend_only_view_only);
    if (key.depth !== 3) throw fault(TEXT.pay.coin_key_not_account_key, { coin: COINS[id].name });
    view.keys[id] = key;
  }
  if (!Object.keys(view.keys).length) throw new Error(TEXT.pay.no_coins_found_view_only_key);
  withNetworks(view.keys); return view;
}

/* -------------------------------------------------------
   4. ADDRESSES
   ------------------------------------------------------- */
function ethAddress(pub) {
  const full = secp256k1.ProjectivePoint.fromHex(pub).toRawBytes(false).slice(1);
  const lower = hex.encode(keccak_256(full).slice(-20));
  const h = hex.encode(keccak_256(enc.encode(lower)));
  let out = '0x';
  for (let i = 0; i < 40; i++) out += parseInt(h[i], 16) >= 8 ? lower[i].toUpperCase() : lower[i];
  return out;
}
function payment(coin, pub) {
  return coin.script === 'p2wpkh' ? btc.p2wpkh(pub, coin.network) : btc.p2pkh(pub, coin.network);
}
// The public key at chain/index under an account key (view-only or full).
const childPub = (acct, chain, i) => acct.deriveChild(chain).deriveChild(i).publicKey;
function addressAt(id, acct, chain, i) {
  const coin = COINS[id]; if (Array.isArray(acct)) return acct[i] || '';
  const pub = childPub(acct, chain, i);
  return coin.kind === 'account' ? ethAddress(pub) : payment(coin, pub).address;
}
const addressesIn = (view, id) => Array.isArray(view.keys[id]) ? view.keys[id].length : 10000;   // how many addresses a view key can show
const fullPath = (id, chain, i) => COINS[id].account + '/' + chain + '/' + i;

/* -------------------------------------------------------
   5. NETWORK (online phone only)
   ------------------------------------------------------- */
const ASK_MS = 5000, SEND_MS = 15000;                        // so long a server has to answer before the next one is asked; it may take longer over a payment
async function getJSON(url, opts = {}, ms = ASK_MS) {
  const stop = new AbortController(), timer = setTimeout(() => stop.abort(), ms);
  try {
    const r = await fetch(url, { ...opts, signal: stop.signal }), t = await r.text();
    if (!r.ok) throw Object.assign(new Error((t || r.statusText || 'HTTP ' + r.status).slice(0, 200)), { status: r.status });
    try { return JSON.parse(t); } catch (e) { return t; }
  } catch (e) { throw stop.signal.aborted ? new TypeError('Network request failed: no answer in time') : e; } finally { clearTimeout(timer); }
}
const post = body => ({ method: 'POST', headers: { 'content-type': 'application/json' }, body: JSON.stringify(body) });
/* Asks a coin's servers one after the other until one answers: f(site) asks one, and throws where its answer is none or makes no sense. what: the thing it has to be able to do (shared/amounts.js no).
   The one that answered last goes first. An answer that would be the same everywhere, sure, ends it */
const lastGood = new WeakMap(), lineOf = (coin, what) => { const can = coin.sites.filter(s => !s.no.includes(what)), had = lastGood.get(coin.sites); return can.includes(had) ? [had, ...can.filter(s => s !== had)] : can; };
const offline = () => !!globalThis.navigator && navigator.onLine === false, sure = e => Object.assign(e, { sure: true });
async function anyOf(coin, what, f) {
  let why = null;
  for (const s of lineOf(coin, what)) {
    try { const r = await f(s); lastGood.set(coin.sites, s); return r; }
    catch (e) { if (e.sure) throw e; if (!why || isOffline(why)) why = e; if (offline()) break; }
  }
  throw why;
}
// Ethereum's way of asking, which Solana's and Tron's servers have too. What the chain itself says no to is the same at every server
const CHAIN_SAYS = /revert|insufficient (funds|balance|lamports)|could not find account|gas required exceeds|simulation failed|custom program/i, NUMBER = /^eth_(getBalance|call|getTransactionCount|estimateGas|maxPriorityFeePerGas)$/;
async function rpcOn(s, method, params, ms) {
  const r = await getJSON(s.rpc, post({ jsonrpc: '2.0', id: 1, method, params }), ms);
  if (r && r.error) { const e = Object.assign(new Error(r.error.message || TEXT.pay.no_good_answer), { answer: true }); throw CHAIN_SAYS.test(e.message) ? sure(e) : e; }
  const v = r && r.result; if (v === undefined || (v === null && method !== 'eth_getTransactionByHash') || (NUMBER.test(method) && !/^0x[0-9a-f]+$/i.test(v)) || (method === 'getBalance' && !(v.value >= 0)) || (method === 'eth_getBlockByNumber' && !v.baseFeePerGas)) throw new Error(TEXT.pay.no_good_answer);
  return v;
}
const ethRpc = (coin, method, params) => anyOf(coin, 'ask', s => rpcOn(s, method, params));
const sleep = ms => new Promise(r => setTimeout(r, ms));
// True when a request never reached the server at all (no internet, or the page isn't allowed to go online).
/* What went wrong with a coin's name or a number in it: the message stays English, as other code looks at it, and js/words.js says it to the person in their own language */
function fault(t, more) { const W = globalThis.window && window.WORDS; return W ? W.fault(t, more) : new Error(t.replace(/\{(\w+)\}/g, (all, k) => more[k])); }
const isOffline = e => e instanceof TypeError || /failed to fetch|load failed|networkerror|network request failed/i.test(String(e && e.message));

// How much of a dollar coin an address has on one of its networks, in its smallest units
const word = v => (typeof v === 'string' ? v.toLowerCase().replace(/^0x/, '') : BigInt(v).toString(16)).padStart(64, '0');
async function tokenBalance(coin, address) {
  if (coin.kind === 'tron') return BigInt(await ethRpc(coin, 'eth_call', [{ to: tronHex(coin.token), data: '0x70a08231' + word(tronHex(address)) }, 'latest']));
  if (coin.kind !== 'solana') return BigInt(await ethRpc(coin, 'eth_call', [{ to: coin.token, data: '0x70a08231' + word(address) }, 'latest']));   // balanceOf(address)
  try { return BigInt((await solAsk('getTokenAccountBalance', [solPlace(address, coin.token), { commitment: 'confirmed' }])).value.amount); } catch (e) { if (/could not find account/i.test(e.message)) return 0n; throw e; }
}
/* What is on an address, by each way to speak: BigInt() throws where a number is missing, so that an answer that makes no sense counts as none */
const pairs = async (s, address) => { const a = await getJSON(s.at + '/address/' + address), c = a.chain_stats, m = a.mempool_stats, wait = BigInt(m.funded_txo_sum) - BigInt(m.spent_txo_sum); return { balance: BigInt(c.funded_txo_sum) - BigInt(c.spent_txo_sum) + wait, pending: wait, used: c.tx_count + m.tx_count > 0 }; };
const AMOUNT = {
  mempool: pairs, esplora: pairs,
  async blockcypher(s, address) { const a = await getJSON(s.at + '/addrs/' + address + '/balance'); return { balance: BigInt(a.final_balance), pending: BigInt(a.unconfirmed_balance || 0), used: a.final_n_tx > 0 }; },
  async insight(s, address) { const a = await getJSON(s.at + '/addr/' + address + '?noTxList=1'), wait = BigInt(a.unconfirmedBalanceSat || 0); return { balance: BigInt(a.balanceSat) + wait, pending: wait, used: a.txAppearances + (a.unconfirmedTxAppearances || 0) > 0 }; },
  async blockchain(s, address) { const a = (await getJSON(s.at + '/balance?active=' + address + '&cors=true'))[address]; return { balance: BigInt(a.final_balance), pending: 0n, used: a.n_tx > 0 }; },
  async dogechain(s, address) { const v = (await getJSON(s.at + '/address/' + address)).data.summary.confirmed_balance; if (!/^\d+\.\d{8}$/.test(v)) throw new Error(TEXT.pay.no_good_answer); const b = BigInt(v.replace('.', '')); return { balance: b, pending: 0n, used: b > 0n }; },
};
// Balance and use of one address: { balance (BigInt), used (has any transaction) }
async function addressInfo(id, address) {
  const coin = COINS[id];
  if (coin.token) { const b = await tokenBalance(coin, address); return { balance: b, pending: 0n, used: b > 0n }; }
  if (coin.kind === 'utxo') return anyOf(coin, 'amount', s => AMOUNT[s.how](s, address));
  if (coin.kind === 'xrp') { const a = await xrpAccount(address), b = BigInt(a ? a.Balance : 0); return { balance: b, pending: 0n, used: !!a }; }
  if (coin.kind === 'tron') { const b = BigInt(await ethRpc(coin, 'eth_getBalance', [tronHex(address), 'latest'])); return { balance: b, pending: 0n, used: b > 0n }; }
  if (coin.kind === 'solana') { const b = BigInt((await solAsk('getBalance', [address, { commitment: 'confirmed' }])).value); return { balance: b, pending: 0n, used: b > 0n }; }
  // Ethereum
  const [bal, nonce] = await Promise.all([ethRpc(coin, 'eth_getBalance', [address, 'latest']), ethRpc(coin, 'eth_getTransactionCount', [address, 'latest'])]);
  return { balance: BigInt(bal), pending: 0n, used: BigInt(bal) > 0n || BigInt(nonce) > 0n, nonce: Number(BigInt(nonce)) };
}
// Walk one chain from address 0 until `gap` unused addresses in a row. onEach gets each address as it arrives.
async function scanChain(id, acct, chain, gap, onEach, limit = 100) {
  const found = []; let empty = 0;
  for (let i = 0; i < limit && empty < gap; i++) {
    const address = addressAt(id, acct, chain, i);
    let info;
    for (let tries = 0; ; tries++) {
      try { info = await addressInfo(id, address); break; }
      catch (e) { if (tries >= 2 || isOffline(e)) throw e; await sleep(1200 * (tries + 1)); }   // free explorers limit how fast we ask; no point retrying when there is no network
    }
    const row = { chain, index: i, address, ...info };
    found.push(row); if (onEach) onEach(row);
    empty = info.used ? 0 : empty + 1;
    if (lineOf(COINS[id], 'amount')[0].how === 'blockcypher') await sleep(350);   // BlockCypher allows about 3 requests a second without an account
  }
  return found;
}
const coinsAt = async (s, address) => (await getJSON(s.at + '/address/' + address + '/utxo')).map(u => ({ txid: u.txid, vout: u.vout, value: BigInt(u.value), confirmed: !!(u.status && u.status.confirmed) }));
const UNSPENT = {
  mempool: coinsAt, esplora: coinsAt,
  insight: async (s, address) => (await getJSON(s.at + '/addr/' + address + '/utxo')).map(u => ({ txid: u.txid, vout: u.vout, value: BigInt(u.satoshis), confirmed: u.confirmations > 0 })),
  async blockcypher(s, address) {
    const a = await getJSON(s.at + '/addrs/' + address + '?unspentOnly=true&includeScript=true&limit=200'); if (a.address !== address) throw new Error(TEXT.pay.no_good_answer);
    return [...(a.txrefs || []), ...(a.unconfirmed_txrefs || [])].map(u => ({ txid: u.tx_hash, vout: u.tx_output_n, value: BigInt(u.value), confirmed: u.confirmations > 0 }));
  },
  async blockchain(s, address) {
    let a; try { a = await getJSON(s.at + '/unspent?active=' + address + '&cors=true&limit=200'); } catch (e) { if (/no free outputs/i.test(e.message)) return []; throw e; }
    return a.unspent_outputs.map(u => ({ txid: u.tx_hash_big_endian, vout: u.tx_output_n, value: BigInt(u.value), confirmed: u.confirmations > 0 }));
  },
};
const unspent = (id, address) => anyOf(COINS[id], 'coins', s => UNSPENT[s.how](s, address));
// An earlier payment, whole: only the one that was asked for, whoever gives it, as its name is the hash of what is in it
const hexAt = async (s, txid) => (await getJSON(s.at + '/tx/' + txid + '/hex')).trim();
const WHOLE = { mempool: hexAt, esplora: hexAt, insight: async (s, txid) => (await getJSON(s.at + '/rawtx/' + txid)).rawtx, blockcypher: async (s, txid) => (await getJSON(s.at + '/txs/' + txid + '?includeHex=true&limit=1')).hex };
const nameOf = raw => hex.encode(sha256(sha256(btc.RawTx.encode({ ...btc.RawTx.decode(raw), segwitFlag: false, witnesses: undefined }))).reverse());
const rawTx = (id, txid) => anyOf(COINS[id], 'old', async s => { const raw = hex.decode(await WHOLE[s.how](s, txid)); if (nameOf(raw) !== txid) throw new Error(TEXT.pay.no_good_answer); return raw; });
// Fee rate in small units per virtual byte: { fast, normal, slow }
const least = v => { if (!(v > 0)) throw new Error(TEXT.pay.no_good_answer); return BigInt(Math.max(1, Math.ceil(v))); };
const FEES = {
  async mempool(s) { const f = await getJSON(s.at + '/v1/fees/recommended'); return { fast: least(f.fastestFee), normal: least(f.halfHourFee), slow: least(Math.max(f.hourFee, f.minimumFee || 1)) }; },
  async esplora(s) { const f = await getJSON(s.at + '/fee-estimates'); return { fast: least(f[2]), normal: least(f[3]), slow: least(f[6]) }; },   // by the blocks it may take
  async blockcypher(s) { const f = await getJSON(s.at); return { fast: least(f.high_fee_per_kb / 1000), normal: least(f.medium_fee_per_kb / 1000), slow: least(f.low_fee_per_kb / 1000) }; },
};
const feeRates = async id => id === 'dash' ? { fast: 5n, normal: 2n, slow: 1n } : anyOf(COINS[id], 'fees', s => FEES[s.how](s));   // 1 a byte is the least that Dash passes on, and its blocks have room

/* Sending. What goes out is the signed payment, the same bytes to every server and each time it is tried, and a network takes the same payment only once: asking another server can never pay twice.
   A server that says it has it already is as good as one that takes it. One that doesn't answer may have taken it all the same, so "no" from the next one is believed only once the payment isn't found either;
   where nobody can tell, that is what the page says (unsure), never that it wasn't sent */
const SEND = {
  async mempool(s, tx) { await getJSON(s.at + '/tx', { method: 'POST', body: tx }, SEND_MS); },
  async insight(s, tx) { if (!(await getJSON(s.at + '/tx/send', post({ rawtx: tx }), SEND_MS)).txid) throw new TypeError('no answer'); },
  async blockcypher(s, tx) { if (!(await getJSON(s.at + '/txs/push', post({ tx }), SEND_MS)).tx.hash) throw new TypeError('no answer'); },
  async rpc(s, tx) { await rpcOn(s, 'eth_sendRawTransaction', [tx], SEND_MS); },
  async xrpl(s, tx) { const r = await xrpOn(s, 'submit', { tx_blob: tx }, SEND_MS); if (!/^(tesSUCCESS|terQUEUED)$/.test(r.engine_result)) throw Object.assign(new Error(r.engine_result === 'tecDST_TAG_NEEDED' ? TEXT.pay.needs_tag : r.engine_result_message || String(r.engine_result)), { answer: true, code: String(r.engine_result) }); },
  async tron(s, tx) { const r = await getJSON(s.at + '/wallet/broadcasthex', post({ transaction: tx }), SEND_MS); if (r.result !== true) { if (!r.code && !r.message) throw new TypeError('no answer'); throw Object.assign(new Error(tronSays(r.message) || String(r.code)), { answer: true, code: String(r.code) }); } },
};
SEND.esplora = SEND.mempool;
const HAS_IT = /already (known|imported|exists|in\b|have)|known transaction|txn-already|ALREADY_EXISTS|DUP_TRANSACTION|tefALREADY/i, SPENT = /nonce too low|missing.?or.?spent|missing.?inputs|txn-mempool-conflict|tefPAST_SEQ/i,   // SPENT: what it pays with is used, maybe by itself
  BUSY = /rate.?limit|too many requests|busy|unavailable|connection|not (available|supported|allowed|whitelisted|found)|forbidden|unauthori|denied|time.?out|internal error|slowDown|noNetwork|noCurrent|\btel[A-Z]/i;   // about the server, not about the payment
const seenOn = async (s, txid) => { try { const t = await getJSON(s.at + (s.how === 'blockcypher' ? '/txs/' : '/tx/') + txid); return (t.txid || t.hash) === txid; } catch (e) { if (e.status === 404) return false; throw e; } };
const SEEN = {                                              // is this payment there?
  mempool: seenOn, esplora: seenOn, insight: seenOn, blockcypher: seenOn, rpc: async (s, txid) => !!await rpcOn(s, 'eth_getTransactionByHash', [txid]), tron: async (s, txid) => (await getJSON(s.at + '/wallet/gettransactionbyid', post({ value: txid }))).txID === txid,
  async xrpl(s, txid) { try { const r = await xrpOn(s, 'tx', { transaction: txid }); return !r.validated || r.meta.TransactionResult === 'tesSUCCESS'; } catch (e) { if (e.code === 'txnNotFound') return false; throw e; } },
};
async function broadcast(id, tx) {
  const coin = COINS[id], own = readSigned('CARDS:TX1:' + (coin.kind === 'account' ? 'ETH' : id.toUpperCase()) + ':' + toB32(hex.decode(tx.replace(/^0x/, '').toLowerCase()))).txid;
  const sent = s => { lastGood.set(coin.sites, s); return { txid: own, link: /^(mempool|esplora)$/.test(s.how) ? s.at.replace(/\/api$/, '/tx/') + own : coin.txLink + own }; }, there = s => SEEN[s.how](s, own);
  if (offline()) throw new TypeError('Network request failed'); let why = null, open = false;   // open: one that gave no answer may have it
  for (const s of lineOf(coin, 'send')) {
    try { await SEND[s.how](s, tx); return sent(s); } catch (e) {
      const says = e.message + ' ' + (e.code || ''); if (HAS_IT.test(says)) return sent(s);
      if ((e.answer || e.status === 400 || e.status === 409) && !BUSY.test(says)) { if (!open && !SPENT.test(says)) throw e; let is = false; try { is = await there(s); } catch (q) {} if (is) return sent(s); if (!open) throw e; why = e; break; }
      if (!e.answer && !(e.status < 500)) open = true; if (!why || isOffline(why)) why = e; if (offline()) break;
    }
  }
  if (!open) throw why; let s0 = null; try { if (await anyOf(coin, 'send', s => { s0 = s; return there(s); })) return sent(s0); } catch (e) {}
  throw unsure(new Error(TEXT.pay.no_server_answered));
}
const unsure = e => Object.assign(e, { unsure: true });

/* -------------------------------------------------------
   6. PAYMENTS
   Unsigned: CARDS:SIGN1:<COIN>:<base32 data>   (PSBT for Bitcoin-style coins, a small JSON for Ethereum)
   Signed:   CARDS:TX1:<COIN>:<base32 of the raw signed transaction>
   ------------------------------------------------------- */
function checkAddress(id, address) {
  const coin = COINS[id];
  if (coin.kind === 'xrp') return xrpHash(address);
  if (coin.kind === 'tron') return tronHash(address);
  if (coin.kind === 'solana') { let b; try { b = base58.decode(address); } catch (e) {} if (!b || b.length !== 32) throw fault(TEXT.pay.not_coin_address, { coin: coin.name }); return b; }
  if (coin.kind === 'account') {
    if (!/^0x[0-9a-fA-F]{40}$/.test(address)) throw new Error(TEXT.pay.not_ethereum_address);
    // A mixed-case address carries a checksum; check it so a typo is caught.
    if (/[a-f]/.test(address.slice(2)) && /[A-F]/.test(address.slice(2))) {
      const lower = address.slice(2).toLowerCase(), h = hex.encode(keccak_256(enc.encode(lower)));
      for (let i = 0; i < 40; i++) if ((parseInt(h[i], 16) >= 8 ? lower[i].toUpperCase() : lower[i]) !== address[2 + i]) throw new Error(TEXT.pay.ethereum_address_has_typo);
    }
    return address;
  }
  try { return btc.OutScript.encode(btc.Address(coin.network).decode(address)); }
  catch (e) { throw fault(TEXT.pay.not_coin_address, { coin: coin.name }); }
}
// Rough size of a payment in virtual bytes, to work out the fee.
function vsize(coin, inputs, outputs) {
  return coin.script === 'p2wpkh' ? BigInt(Math.ceil(10.5 + 68 * inputs + 31 * outputs)) : BigInt(10 + 148 * inputs + 34 * outputs);
}

/* Build an unsigned Bitcoin-style payment.
   view: the parsed view key. coins: every unspent output with its chain and index
   ({ txid, vout, value, chain, index }). to, amount (BigInt, or 'max'), feeRate (BigInt per vbyte),
   changeIndex: the change address to use, on changeChain (1, the change chain, unless the page says 0:
   the wallet page sends change back to the card's own receive address). Returns { text, fee, amount, change, inputs }. */
async function buildUtxoPayment(id, view, { coins, to, amount, feeRate, changeIndex, changeChain = 1 }) {
  const coin = COINS[id], acct = view.keys[id];
  const toScript = checkAddress(id, to);
  const pool = coins.slice().sort((a, b) => (b.value > a.value ? 1 : b.value < a.value ? -1 : 0));
  let picked = [], total = 0n, fee = 0n, change = 0n, send;
  if (amount === 'max') {
    picked = pool; total = pool.reduce((s, u) => s + u.value, 0n);
    fee = vsize(coin, picked.length, 1) * feeRate; send = total - fee;
    if (send < coin.dust) throw fault(TEXT.pay.not_enough_coin_pay_network, { coin: coin.unit });
  } else {
    send = amount;
    if (send < coin.dust) throw fault(TEXT.pay.amount_too_small_send_coin, { coin: coin.name });
    for (const u of pool) {
      picked.push(u); total += u.value;
      fee = vsize(coin, picked.length, 2) * feeRate;
      if (total >= send + fee) break;
    }
    if (total < send + fee) throw fault(TEXT.pay.not_enough_coin_have_had_needs, { coin: coin.unit, had: formatAmount(total, coin.decimals), needed: formatAmount(send + fee, coin.decimals) });
    change = total - send - fee;
    if (change < coin.dust) { fee += change; change = 0n; }   // too small to keep: it goes to the fee
  }
  const tx = new btc.Transaction({ version: coin.version });
  for (const u of picked) {
    const pub = childPub(acct, u.chain, u.index);
    const input = { txid: u.txid, index: u.vout, bip32Derivation: [[pub, { fingerprint: view.fingerprint, path: btc.bip32Path(fullPath(id, u.chain, u.index)) }]] };
    if (coin.script === 'p2wpkh') input.witnessUtxo = { script: payment(coin, pub).script, amount: u.value };
    else input.nonWitnessUtxo = u.raw || await rawTx(id, u.txid);   // older coins sign over the whole earlier transaction
    tx.addInput(input);
  }
  tx.addOutput({ script: toScript, amount: send });
  if (change > 0n) {
    const pub = childPub(acct, changeChain, changeIndex);
    tx.addOutput({ script: payment(coin, pub).script, amount: change,
      bip32Derivation: [[pub, { fingerprint: view.fingerprint, path: btc.bip32Path(fullPath(id, changeChain, changeIndex)) }]] });
  }
  return { text: 'CARDS:SIGN1:' + id.toUpperCase() + ':' + toB32(tx.toPSBT()), fee, amount: send, change, inputs: picked.length };
}

/* Build an unsigned payment for Ethereum or a network like it (EIP-1559). from: { index, address, nonce, balance }.
   The gas is asked for, as an address may be a program's, which needs more, and some networks count what it costs to write the payment to Ethereum as gas. Others take that beside the fee (more): it is kept free here, twice what it costs now. */
const tokenCall = b => hex.decode('a9059cbb' + word(b.to) + word(BigInt(b.value)));   // transfer(to, value), for a dollar coin's program
const ORACLE = '0x420000000000000000000000000000000000000F';
async function ethMore(coin, b) {
  const tx = joined(Uint8Array.of(2), rlp(ethFields(b))), data = joined(keccak_256(enc.encode('getL1Fee(bytes)')).slice(0, 4), hex.decode(word(32)), hex.decode(word(tx.length)), tx, new Uint8Array((32 - tx.length % 32) % 32));
  return 2n * BigInt(await ethRpc(coin, 'eth_call', [{ to: ORACLE, data: '0x' + hex.encode(data) }, 'latest']));
}
async function buildEthPayment(coin, { from, to, amount, speed = 'normal' }) {
  checkAddress(coin.id, to); const home = homeOf(coin), t = coin.token, sum = (v, c) => formatAmount(v, c.decimals, c.decimals) + ' ' + c.unit;
  const has = t ? await tokenBalance(coin, from.address) : 0n, send = t ? amount === 'max' ? has : amount : 0n;   // a dollar coin: the fee doesn't come out of it
  if (t && (send <= 0n || send > has)) throw fault(TEXT.pay.not_enough_coin_have, { coin: coin.unit, had: sum(has, coin) });
  const call = { from: from.address, to: t || to, value: t ? '0x0' : '0x1', ...(t ? { data: '0x' + hex.encode(tokenCall({ to, value: send })) } : {}) };
  const [block, tip, need] = await Promise.all([ethRpc(coin, 'eth_getBlockByNumber', ['latest', false]), ethRpc(coin, 'eth_maxPriorityFeePerGas', []), from.balance > 0n ? ethRpc(coin, 'eth_estimateGas', [call]) : '0x5208']);
  const base = BigInt(block.baseFeePerGas), prio = BigInt(tip) * (speed === 'fast' ? 2n : 1n) + 1n, maxFee = base * 2n + prio, gas = BigInt(need) > 21000n ? BigInt(need) * 6n / 5n : 21000n;
  const body = { i: from.index, chainId: coin.chainId, nonce: from.nonce, prio: prio.toString(), maxFee: maxFee.toString(), gas: gas.toString(), to, value: (t ? send : amount === 'max' ? from.balance : amount).toString(), ...(t ? { token: t } : {}) };
  const more = coin.more ? await ethMore(coin, body) : 0n, fee = gas * maxFee + more, value = t ? send : amount === 'max' ? from.balance - fee : amount;
  if (value <= 0n || (t && fee > from.balance)) throw fault(TEXT.pay.not_enough_coin_pay_network, { coin: home.unit });
  if (!t && value + fee > from.balance) throw fault(TEXT.pay.not_enough_eth_needs_needed_at, { coin: coin.unit, needed: sum(value + fee, coin) });
  return { text: 'CARDS:SIGN1:ETH:' + toB32(enc.encode(JSON.stringify({ ...body, value: value.toString() }))), fee, amount: value, change: 0n, inputs: 1, from: from.address };
}

const joined = (...a) => { const o = new Uint8Array(a.reduce((s, b) => s + b.length, 0)); let p = 0; for (const b of a) { o.set(b, p); p += b.length; } return o; };
// Minimal RLP encoding (Ethereum's way of packing a list of values into bytes).
function rlp(x) {
  const cat = joined;
  const lenBytes = n => { const h = n.toString(16); return hex.decode(h.length % 2 ? '0' + h : h); };
  const head = (len, short, long) => len < 56 ? Uint8Array.of(short + len) : cat(Uint8Array.of(long + lenBytes(len).length), lenBytes(len));
  if (Array.isArray(x)) { const body = cat(...x.map(rlp)); return cat(head(body.length, 0xc0, 0xf7), body); }
  const b = x instanceof Uint8Array ? x : x === 0n || x === 0 ? new Uint8Array() : lenBytes(BigInt(x));
  if (b.length === 1 && b[0] < 0x80) return b;
  return cat(head(b.length, 0x80, 0xb7), b);
}
function ethFields(b) {
  return [BigInt(b.chainId), BigInt(b.nonce), BigInt(b.prio), BigInt(b.maxFee), BigInt(b.gas), ...(b.token ? [hex.decode(b.token.slice(2).toLowerCase()), 0n, tokenCall(b)] : [hex.decode(b.to.slice(2).toLowerCase()), BigInt(b.value), new Uint8Array()]), []];
}

/* Read an unsigned payment on the offline phone and check it against this seed.
   Returns a plain summary: { coin, sends: [{ address, amount }], change, fee, total, warnings }.
   Each line is worked out from the payment itself, never from anything the online phone says about it. */
function readPayment(text, master) {
  const p = String(text).trim().toUpperCase().split(':');
  if (p[0] !== 'CARDS' || p[1] !== 'SIGN1') throw new Error(TEXT.pay.not_payment_sign_from_cards);
  const id = (p[2] || '').toLowerCase(), coin = COINS[id];
  if (!coin) throw fault(TEXT.pay.page_cannot_sign_coin_yet, { coin: p[2] });
  const data = fromB32(p[3] || '');
  const warnings = [];
  if (coin.kind === 'solana') {
    const b = solRead(data), value = BigInt(b.value), fee = solFee(b) + BigInt(b.open || 0), odd = solFee(b) > ODD_FEE.sol || BigInt(b.open || 0) > ODD_FEE.sol; if (odd) warnings.push(TEXT.pay.fee_far_too_high); if (b.token) return { id: tokenOf('sol', b.token).id, coin: tokenOf('sol', b.token), sends: [{ address: b.to, amount: value }], change: 0n, fee, feeAbout: !!b.open, total: null, warnings, sol: b }; if (!odd && fee > value / 10n && fee > 10000n) warnings.push(TEXT.pay.network_fee_more_than_tenth);
    return { id, coin, sends: [{ address: b.to, amount: value }], change: 0n, fee, total: value + fee, warnings, sol: b };
  }
  if (coin.kind === 'xrp') {
    const b = xrpRead(data), key = master.derive(fullPath('xrp', 0, b.i)), value = BigInt(b.value), fee = BigInt(b.fee); if (xrpAddress(key.pubKeyHash) === b.to) throw new Error(TEXT.pay.same_address); if (fee > ODD_FEE.xrp) warnings.push(TEXT.pay.fee_far_too_high); else if (fee > value / 10n && fee > 1000n) warnings.push(TEXT.pay.network_fee_more_than_tenth);
    return { id, coin, from: xrpAddress(key.pubKeyHash), sends: [{ address: b.to, amount: value }], tag: b.tag, change: 0n, fee, total: value + fee, warnings, xrp: b };
  }
  if (coin.kind === 'tron') {
    const b = tronRead(data), from = tronAddress(tronOf(master.derive(fullPath('trx', 0, b.i)).publicKey)), value = BigInt(b.value), fee = BigInt(b.fee), net = b.token ? tokenOf('trx', b.token) : coin; if (from === b.to) throw new Error(TEXT.pay.same_address); if (fee > ODD_FEE.trx) warnings.push(TEXT.pay.fee_far_too_high); else if (!b.token && fee > value / 10n && fee > 1500000n) warnings.push(TEXT.pay.network_fee_more_than_tenth);
    return { id: net.id, coin: net, from, sends: [{ address: b.to, amount: value }], change: 0n, fee, feeIsMax: !!b.token, feeAbout: !b.token, total: b.token ? null : value + fee, warnings, tron: b };
  }
  if (coin.kind === 'account') {
    const b = JSON.parse(dec.decode(data));
    const home = networkOf(b.chainId); if (id !== 'eth' || !home) throw fault(TEXT.pay.payment_another_ethereum, { n: b.chainId }); const net = b.token ? tokenOf(home.id, b.token) : home;
    const key = master.derive(fullPath('eth', 0, b.i));
    const value = BigInt(b.value), fee = BigInt(b.gas) * BigInt(b.maxFee);
    checkAddress('eth', b.to);
    return { id: net.id, coin: net, from: ethAddress(key.publicKey), sends: [{ address: b.to, amount: value }], change: 0n, fee, feeIsMax: true, feeAbout: home.more, total: b.token ? null : value + fee, warnings, eth: b };
  }
  const tx = btc.Transaction.fromPSBT(data);
  const fp = master.fingerprint;
  let totalIn = 0n;
  for (let i = 0; i < tx.inputsLength; i++) {
    const inp = tx.getInput(i);
    const mine = (inp.bip32Derivation || []).find(([pub, d]) => d.fingerprint === fp && keyAt(master, d.path, pub, id));
    if (!mine) throw fault(TEXT.pay.coin_n_payment_does_not_belong, { n: i + 1 });
    let amt;
    if (inp.witnessUtxo) amt = inp.witnessUtxo.amount;
    if (inp.nonWitnessUtxo) {
      const prev = inp.nonWitnessUtxo;
      const prevId = hex.encode(sha256(sha256(btc.RawTx.encode({ ...prev, segwitFlag: false, witnesses: undefined }))).reverse());
      if (prevId !== hex.encode(inp.txid)) throw fault(TEXT.pay.coin_n_does_not_match_earlier, { n: i + 1 });
      const real = prev.outputs[inp.index].amount; if (amt !== undefined && amt !== real) throw fault(TEXT.pay.coin_n_does_not_match_earlier, { n: i + 1 });
      amt = real;
    } else if (amt === undefined) throw fault(TEXT.pay.coin_n_has_no_amount, { n: i + 1 });
    totalIn += amt;
  }
  const sends = []; let change = 0n, totalOut = 0n;
  for (let i = 0; i < tx.outputsLength; i++) {
    const out = tx.getOutput(i); totalOut += out.amount;
    const own = (out.bip32Derivation || []).find(([pub, d]) => d.fingerprint === fp && keyAt(master, d.path, pub, id) && equal(payment(coin, pub).script, out.script));
    if (own) { change += out.amount; continue; }
    let address; try { address = btc.Address(coin.network).encode(btc.OutScript.decode(out.script)); } catch (e) { address = 'unknown kind of address'; warnings.push(TEXT.pay.one_output_goes_kind_address); }
    sends.push({ address, amount: out.amount });
  }
  if (signedBefore(tx, id) < 0) throw new Error(TEXT.payment.came_before_with_other_amounts);
  const fee = totalIn - totalOut;
  if (fee < 0n) throw new Error(TEXT.pay.payment_sends_out_more_than);
  const sent = sends.reduce((s, o) => s + o.amount, 0n);
  if (fee > sent / 10n && fee > 10000n) warnings.push(TEXT.pay.network_fee_more_than_tenth);
  if (!sends.length) warnings.push(TEXT.pay.everything_goes_back_own);
  return { id, coin, sends, change, fee, total: sent + fee, warnings, tx };
}
// The same payment with other amounts is never signed: with several segwit coins that is how a high fee is hidden (esp32/core/payment.c says how). Kept as two short hashes a payment, the newest 128
const SIGNED = 'phraseToSeed.signed', signedList = () => { try { return JSON.parse(localStorage.getItem(SIGNED)) || []; } catch (e) { return []; } };
function signedOf(tx, id) {                                 // null: one that can hide nothing
  if (tx.inputsLength < 2) return null; const sums = []; for (let i = 0; i < tx.inputsLength; i++) { const w = tx.getInput(i).witnessUtxo; if (!w) return null; sums.push(w.amount); }
  const b = [tx.version, tx.lockTime]; for (let i = 0; i < tx.inputsLength; i++) { const q = tx.getInput(i); b.push(hex.encode(q.txid), q.index, q.sequence); } for (let i = 0; i < tx.outputsLength; i++) { const o = tx.getOutput(i); b.push(o.amount, hex.encode(o.script)); }
  return [id + b.join(), sums.join()].map(t => hex.encode(sha256(new TextEncoder().encode(t))).slice(0, 16));
}
function signedBefore(tx, id) { const q = signedOf(tx, id), had = q && signedList().find(o => o[0] === q[0]); return !had ? 0 : had[1] === q[1] ? 1 : -1; }   // -1: with other amounts
function signedNow(tx, id) { const q = signedOf(tx, id); if (q && !signedBefore(tx, id)) try { localStorage.setItem(SIGNED, JSON.stringify([q, ...signedList()].slice(0, 128))); } catch (e) {} }
const equal = (a, b) => a.length === b.length && a.every((x, i) => x === b[i]);
// True when path (numbers) from the master key gives this public key, under this coin's own account.
function keyAt(master, path, pub, id) {
  const want = btc.bip32Path(COINS[id].account);
  if (path.length !== 5 || !want.every((n, i) => path[i] === n) || path[3] > 1) return false;
  let k = master; for (const n of path) k = k.deriveChild(n);
  return equal(k.publicKey, pub);
}

// Sign on the offline phone. Returns the text for the signed-payment QR code, and the transaction id.
function signPayment(text, master) {
  const r = readPayment(text, master);
  if (r.coin.kind === 'xrp') {
    const key = master.derive(fullPath('xrp', 0, r.xrp.i)), sig = secp256k1.sign(half(joined(hex.decode('53545800'), xrpBytes(r.xrp, key.publicKey, key.pubKeyHash))), key.privateKey).toDERRawBytes(), raw = xrpBytes(r.xrp, key.publicKey, key.pubKeyHash, sig);
    return { text: 'CARDS:TX1:XRP:' + toB32(raw), txid: xrpId(raw), summary: r };
  }
  if (r.coin.kind === 'tron') {
    const key = master.derive(fullPath('trx', 0, r.tron.i)), raw = tronBytes(r.tron, tronOf(key.publicKey)), sig = secp256k1.sign(sha256(raw), key.privateKey);
    return { text: 'CARDS:TX1:TRX:' + toB32(tronSigned(raw, joined(sig.toCompactRawBytes(), [27 + sig.recovery]))), txid: hex.encode(sha256(raw)), summary: r };
  }
  if (r.coin.kind === 'account') {
    const b = r.eth, key = master.derive(fullPath('eth', 0, b.i));
    const fields = ethFields(b);
    const unsigned = Uint8Array.of(2, ...rlp(fields));
    const sig = secp256k1.sign(keccak_256(unsigned), key.privateKey);
    const signed = Uint8Array.of(2, ...rlp([...fields, BigInt(sig.recovery), sig.r, sig.s]));
    return { text: 'CARDS:TX1:ETH:' + toB32(signed), txid: '0x' + hex.encode(keccak_256(signed)), summary: r };
  }
  const tx = r.tx; signedNow(tx, r.id);
  tx.sign(master);
  tx.finalize();
  return { text: 'CARDS:TX1:' + r.id.toUpperCase() + ':' + toB32(tx.extract()), txid: tx.id, summary: r };
}
// The network's number in a signed payment of Ethereum's kind: the first thing in its list
function chainIn(raw) { const at = raw[1] >= 0xf8 ? 2 + raw[1] - 0xf7 : 2, n = raw[at]; return raw[0] !== 2 ? 0 : n < 0x80 ? n : raw.slice(at + 1, at + 1 + n - 0x80).reduce((s, b) => s * 256 + b, 0); }
// Read a signed payment on the online phone: { id, hex, txid }
function readSigned(text) {
  const p = String(text).trim().toUpperCase().split(':');
  if (p[0] !== 'CARDS' || p[1] !== 'TX1') throw new Error(TEXT.pay.not_signed_payment_from_cards);
  const id = (p[2] || '').toLowerCase(); if (!COINS[id]) throw fault(TEXT.pay.unknown_coin_coin, { coin: p[2] });
  const raw = fromB32(p[3] || '');
  if (COINS[id].kind === 'solana') { if (raw.length !== 64) throw new Error(TEXT.pay.not_signed_payment_from_cards); return { id, sig: raw, txid: base58.encode(raw) }; }
  if (COINS[id].kind === 'xrp') return { id, hex: hex.encode(raw).toUpperCase(), txid: xrpId(raw) };
  if (COINS[id].kind === 'tron') { if (raw.length < 100) throw new Error(TEXT.pay.not_signed_payment_from_cards); return { id, hex: hex.encode(raw), txid: hex.encode(sha256(tronParts(raw).raw)) }; }
  if (COINS[id].kind === 'account') { const net = networkOf(chainIn(raw)); if (!net) throw fault(TEXT.pay.payment_another_ethereum, { n: chainIn(raw) }); return { id: net.id, hex: '0x' + hex.encode(raw), txid: '0x' + hex.encode(keccak_256(raw)) }; }
  const tx = btc.Transaction.fromRaw(raw, { allowUnknownOutputs: true });
  return { id, hex: hex.encode(raw), txid: tx.id };
}


// Online phone: check that the signed payment pays exactly what the unsigned one asked for
// (same coins spent, same outputs), so a mix-up between two payments is caught before sending.
function checkSigned(unsignedText, signedText, built) {      // built: what made the payment, for Solana: the go signal that was played is in it
  const u = String(unsignedText).toUpperCase().split(':'), sg = String(signedText).toUpperCase().split(':');
  if (u[2] !== sg[2]) throw new Error(TEXT.pay.signed_payment_different_coin);
  const id = u[2].toLowerCase(), coin = COINS[id];
  if (coin.kind === 'solana') {
    const b = solRead(fromB32(u[3])), sig = fromB32(sg[3]);
    if (!built || !built.stamp || sig.length !== 64 || !ed25519.verify(sig, solMessage(b, built.stamp.hash), base58.decode(b.from))) throw new Error(TEXT.pay.signed_payment_not_one_phone);
    return true;
  }
  if (coin.kind === 'tron') {
    const b = tronRead(fromB32(u[3])), all = fromB32(sg[3]), { raw, sig } = tronParts(all); let own = null; try { own = tronOf(secp256k1.Signature.fromCompact(sig.slice(0, 64)).addRecoveryBit(sig[64] - 27).recoverPublicKey(sha256(raw)).toRawBytes(true)); } catch (e) {}
    if (!own || hex.encode(tronSigned(tronBytes(b, own), sig)) !== hex.encode(all) || (built && built.from && tronAddress(own) !== built.from)) throw new Error(TEXT.pay.signed_payment_not_one_phone);
    return true;
  }
  if (coin.kind === 'xrp') {
    const b = xrpRead(fromB32(u[3])), raw = fromB32(sg[3]), at = b.tag === undefined ? 32 : 37, pub = raw.slice(at + 2, at + 35), sig = raw.slice(at + 37, at + 37 + raw[at + 36]), own = raw.slice(-42, -22);
    if (raw.length < at + 90 || hex.encode(xrpBytes(b, pub, own, sig)) !== hex.encode(raw) || !secp256k1.verify(sig, half(joined(hex.decode('53545800'), xrpBytes(b, pub, own))), pub) || (built && built.from && xrpAddress(own) !== built.from)) throw new Error(TEXT.pay.signed_payment_not_one_phone);
    return true;
  }
  if (coin.kind === 'account') {
    const b = JSON.parse(dec.decode(fromB32(u[3])));
    const raw = fromB32(sg[3]);
    // The signed list starts with exactly the fields of the unsigned payment, then the signature.
    const body = ethFields(b).map(rlp), want = body.reduce((s, x) => s + hex.encode(x), '');
    const hl = raw[1] >= 0xf8 ? 1 + raw[1] - 0xf7 : 1;
    let at = 1 + hl + want.length / 2; if (raw[0] !== 2 || hex.encode(raw.slice(1 + hl, at)) !== want) throw new Error(TEXT.pay.signed_payment_not_one_phone);
    const num = () => { const c = raw[at++]; if (c < 0x80) return BigInt(c); const v = raw.slice(at, at += c - 0x80); return v.length ? BigInt('0x' + hex.encode(v)) : 0n; }; let own = '';   // whose signature it is: another wallet's would pay from its own address
    try { const odd = Number(num()), r = num(), s = num(); own = ethAddress(new secp256k1.Signature(r, s).addRecoveryBit(odd).recoverPublicKey(keccak_256(Uint8Array.of(2, ...rlp(ethFields(b))))).toRawBytes(true)); } catch (e) {}
    if (!own || (built && built.from && own.toLowerCase() !== built.from.toLowerCase())) throw new Error(TEXT.pay.signed_payment_not_one_phone);
    return true;
  }
  const a = btc.Transaction.fromPSBT(fromB32(u[3])), b = btc.Transaction.fromRaw(fromB32(sg[3]), { allowUnknownOutputs: true });
  const key = t => { const o = []; for (let i = 0; i < t.inputsLength; i++) { const x = t.getInput(i); o.push(hex.encode(x.txid) + ':' + x.index); }
    for (let i = 0; i < t.outputsLength; i++) { const x = t.getOutput(i); o.push(hex.encode(x.script) + '=' + x.amount); } return o.join('|'); };
  if (key(a) !== key(b)) throw new Error(TEXT.pay.signed_payment_not_one_phone);
  return true;
}

/* -------------------------------------------------------
   7. SOLANA
   A payment names one of the newest blocks (its go signal here), and is good for 150 blocks after that: about 30 seconds.
   So the offline device first hears the payment and has it checked, with no hurry, and only then the go signal, signs at
   once and shows nothing but the signature.
     Unsigned:  CARDS:SIGN1:SOL:<base32 of a small JSON: i, from, to, value, cu, price>
                a dollar coin has its token there too, and open, in lamports, where the receiver has no place for it yet
     Go signal: CARDS:STAMP1:SOL:<base32 of the 32 bytes of the block's hash>
     Signed:    CARDS:TX1:SOL:<base32 of the 64-byte signature>
   A second go signal would make a second payment that is just as good. So there is none before the first has run out and is
   seen not to have gone through; where that can't be seen, there is none at all.
   ------------------------------------------------------- */
const SOL = { base: 5000n, cu: 600, cu_token: 12000, cu_open: 60000, price: { normal: 200000n, fast: 5000000n }, good_ms: 12000, wait_ms: 120000 };   // base: lamports a signature; cu: room for its three steps, 150 each; cu_token and cu_open: the same for a dollar coin, and with a new place for it; price: millionths of a lamport a step's unit, to be taken before others; good_ms: a go signal younger than this can be played again; wait_ms: after so long without an answer nobody can tell
const solAsk = (method, params) => ethRpc(COINS.sol, method, params);
const ODD_FEE = { sol: 20000000n, xrp: 1000000n, trx: 200000000n };   // far over what the network ever asks, whatever the amount: 0.02 SOL, 1 XRP, 200 TRX
const solFee = b => SOL.base + (BigInt(b.cu) * BigInt(b.price) + 999999n) / 1000000n;
function solRead(data) {
  const b = JSON.parse(dec.decode(data)); checkAddress('sol', b.to); checkAddress('sol', b.from);
  if (!Number.isInteger(b.i) || b.i < 0 || !Number.isInteger(b.cu) || ![b.value, b.price, b.open || '0'].every(v => /^\d{1,19}$/.test(v))) throw new Error(TEXT.pay.not_payment_sign_from_cards);
  return b;
}
/* Where a Solana address holds a dollar coin: an account whose address is a hash of the two and of the programs, the first one that is no key's public half */
const SYSTEM = '11111111111111111111111111111111', ROOM = 'ComputeBudget111111111111111111111111111111', TOKEN_P = 'TokenkegQfeZyiNwAJbNbGKPFXCWuBvf9Ss623VQ5DA', PLACE_P = 'ATokenGPvbdGVxr1b2hvZbsiqW5xWH25efTNsLJA8knL';
const curved = b => { try { ed25519.ExtendedPoint.fromHex(b, true); return true; } catch (e) { return false; } };
function solPlace(owner, mint) { for (let n = 255; n >= 0; n--) { const h = sha256(joined(base58.decode(owner), base58.decode(TOKEN_P), base58.decode(mint), [n], base58.decode(PLACE_P), enc.encode('ProgramDerivedAddress'))); if (!curved(h)) return base58.encode(h); } }
// The bytes that are signed: who pays, who gets it, the block's hash, and the steps: the room, the price, a place for the coin where there is none, the payment. esp32/core/solana.c makes the same
function solMessage(b, hash) {
  const num = (v, n) => Uint8Array.from({ length: n }, (_, i) => Number(BigInt(v) >> BigInt(8 * i) & 255n)), t = b.token;
  const who = !t ? [b.from, b.to, SYSTEM, ROOM] : [b.from, solPlace(b.from, t), solPlace(b.to, t), t, ...(b.open ? [TOKEN_P, ROOM, b.to, SYSTEM, PLACE_P] : [ROOM, TOKEN_P])], at = a => who.indexOf(a), step = (program, accounts, data) => joined([at(program), accounts.length, ...accounts, data.length], data);
  const steps = [step(ROOM, [], joined([2], num(b.cu, 4))), step(ROOM, [], joined([3], num(b.price, 8)))];
  if (b.open) steps.push(step(PLACE_P, [0, 2, at(b.to), 3, at(SYSTEM), at(TOKEN_P)], [1]));
  steps.push(t ? step(TOKEN_P, [1, 3, 2, 0], joined([12], num(b.value, 8), [tokenOf('sol', t).decimals])) : step(SYSTEM, [0, 1], joined(num(2, 4), num(b.value, 8))));
  return joined([1, 0, t ? who.length - 3 : 2, who.length], ...who.map(a => base58.decode(a)), hash, [steps.length], ...steps);
}
/* Build an unsigned Solana payment. from: { index, address }. An account has to hold a small least sum or nothing at all: the one that
   pays may be emptied, a new one has to get at least that much. */
async function buildSolPayment({ coin = COINS.sol, from, to, amount, speed = 'normal' }) {
  if (coin.token) return buildSolToken(coin, { from, to, amount, speed });
  checkAddress('sol', to); if (to === from.address) throw new Error(TEXT.pay.same_address);
  const [bal, there, rent] = await Promise.all([solAsk('getBalance', [from.address, { commitment: 'confirmed' }]), solAsk('getAccountInfo', [to, { encoding: 'base64', dataSlice: { offset: 0, length: 0 }, commitment: 'confirmed' }]), solAsk('getMinimumBalanceForRentExemption', [0])]);
  const had = BigInt(bal.value), least = BigInt(rent), b = { i: from.index, from: from.address, to, value: '0', cu: SOL.cu, price: String(SOL.price[speed]) }, fee = solFee(b), value = amount === 'max' ? had - fee : amount, left = had - value - fee, sum = v => formatAmount(v, coin.decimals, coin.decimals);
  if (there.value && there.value.owner !== '11111111111111111111111111111111') throw new Error(TEXT.pay.not_wallet_address);   // a token's account, or a program
  if (value <= 0n) throw fault(TEXT.pay.not_enough_coin_pay_network, { coin: coin.unit });
  if (left < 0n) throw fault(TEXT.pay.not_enough_coin_have_had_needs, { coin: coin.unit, had: sum(had), needed: sum(value + fee) });
  if (!there.value && value < least) throw fault(TEXT.pay.new_address_needs_least, { least: sum(least), coin: coin.unit });
  if (left > 0n && left < least) throw fault(TEXT.pay.leave_least_or_send_all, { least: sum(least), coin: coin.unit });
  b.value = String(value);
  return { text: 'CARDS:SIGN1:SOL:' + toB32(enc.encode(JSON.stringify(b))), fee, amount: value, change: 0n, inputs: 1, sol: b, had, stamp: null };
}
// A dollar coin on Solana: the one that pays needs SOL for the fee, and where the receiver has no place for that coin yet, for opening one
const solSize = { dataSlice: { offset: 0, length: 0 }, encoding: 'base64', commitment: 'confirmed' };
async function buildSolToken(coin, { from, to, amount, speed }) {
  const b58 = checkAddress('sol', to), sol = COINS.sol, sum = (v, c) => formatAmount(v, c.decimals, c.decimals) + ' ' + c.unit; if (to === from.address) throw new Error(TEXT.pay.same_address); if (!curved(b58)) throw new Error(TEXT.pay.not_wallet_address);
  const [bal, has, place, rent, least] = await Promise.all([solAsk('getBalance', [from.address, { commitment: 'confirmed' }]), tokenBalance(coin, from.address), solAsk('getAccountInfo', [solPlace(to, coin.token), solSize]), solAsk('getMinimumBalanceForRentExemption', [165]), solAsk('getMinimumBalanceForRentExemption', [0])]);
  const had = BigInt(bal.value), value = amount === 'max' ? has : amount, b = { i: from.index, from: from.address, to, value: String(value), cu: place.value ? SOL.cu_token : SOL.cu_open, price: String(SOL.price[speed]), token: coin.token, ...(place.value ? {} : { open: String(rent) }) }, fee = solFee(b) + BigInt(b.open || 0), left = had - fee;
  if (value <= 0n || value > has) throw fault(TEXT.pay.not_enough_coin_have, { coin: coin.unit, had: sum(has, coin) });
  if (left < 0n || (left > 0n && left < BigInt(least))) throw fault(TEXT.pay.not_enough_coin_pay_network, { coin: sol.unit });
  return { text: 'CARDS:SIGN1:SOL:' + toB32(enc.encode(JSON.stringify(b))), fee, amount: value, change: 0n, inputs: 1, sol: b, had, stamp: null };
}
const stampText = built => 'CARDS:STAMP1:SOL:' + toB32(built.stamp.hash);
function readStamp(text) { const p = String(text).trim().toUpperCase().split(':'), b = p[0] === 'CARDS' && p[1] === 'STAMP1' && p[2] === 'SOL' ? fromB32(p[3] || '') : []; if (b.length !== 32) throw new Error(TEXT.pay.not_go_signal); return b; }
/* What became of the payment with the go signal that it has: 'paid', 'gone' (it ran out, and didn't go through) or 'open'. First how far
   the chain is, then what it holds, and that from a place that is at least as far: the other way round, one that goes through in between looks gone. */
async function solFate(built) {
  const far = await solAsk('getEpochInfo', [{ commitment: 'finalized' }]), over = far.blockHeight > built.stamp.last;
  if (built.stamp.sig) {
    const r = await solAsk('getSignatureStatuses', [[built.stamp.sig], { searchTransactionHistory: true }]), q = r.value[0];
    if (q) return q.confirmationStatus === 'processed' ? 'open' : q.err ? 'gone' : 'paid';
    return over && r.context.slot >= far.absoluteSlot ? 'gone' : 'open';
  }
  if (!over) return 'open';
  const now = await solAsk('getBalance', [built.sol.from, { commitment: 'finalized', minContextSlot: far.absoluteSlot }]);
  if (BigInt(now.value) !== built.had) throw new Error(TEXT.pay.cant_tell_if_sent);   // it was signed elsewhere, or something else moved
  return 'gone';
}
/* The go signal to play or to sign with: a fresh one, or the one it has while that is young. tell(): it waits for the last one to run out */
async function solStamp(built, tell = () => {}) {
  const t0 = Date.now();
  while (built.stamp) {
    if (Date.now() - built.stamp.at < SOL.good_ms && !built.stamp.sig) return built.stamp;
    const was = await solFate(built); if (was === 'gone') { built.stamp = null; break; } if (was === 'paid') throw new Error(TEXT.pay.went_through_already);
    if (Date.now() - t0 > SOL.wait_ms) throw new Error(TEXT.pay.cant_tell_if_sent); tell(); await sleep(2000);
  }
  const r = await solAsk('getLatestBlockhash', [{ commitment: 'confirmed' }]), hash = base58.decode(r.value.blockhash);
  return built.stamp = { hash, last: r.value.lastValidBlockHeight, at: Date.now(), sig: null };
}
function signSolana(built, key) { return 'CARDS:TX1:SOL:' + toB32(ed25519.sign(solMessage(built.sol, built.stamp.hash), key)); }
/* Send a signed one, again and again until it is in, and say so only then. Once it has run out and isn't in, nothing was sent: e.late */
async function sendSolana(built, signed) {
  const raw = base64(joined([1], signed.sig, solMessage(built.sol, built.stamp.hash))), t0 = Date.now(); built.stamp.sig = signed.txid; let why = null;
  for (let first = true; ; first = false) {
    try { await solAsk('sendTransaction', [raw, { encoding: 'base64', preflightCommitment: 'confirmed' }]); } catch (e) { if (first && !isOffline(e) && !/blockhash not found|already been processed/i.test(e.message)) throw e; why = e; }   // turned down when it is tried out there: it went nowhere
    await sleep(1000); let was = 'open'; try { was = await solFate(built); } catch (e) { why = e; }
    if (was === 'paid') return { txid: signed.txid, link: COINS.sol.txLink + signed.txid, there: true };
    if (was === 'gone') { built.stamp = null; const e = new Error(TEXT.pay.go_signal_ran_out); e.late = true; throw e; }
    if (Date.now() - t0 > SOL.wait_ms) throw unsure(new (why && isOffline(why) ? TypeError : Error)(TEXT.pay.cant_tell_if_sent));
  }
}
const base64 = b => btoa(String.fromCharCode(...b));

/* -------------------------------------------------------
   8. XRP
     Unsigned:  CARDS:SIGN1:XRP:<base32 of a small JSON: i, to, value and fee in millionths, seq, last, and tag where there is one>
     Signed:    CARDS:TX1:XRP:<base32 of the signed transaction>
   A payment has the next number of its account (seq), so it can go through once only, and a last ledger that it may be in.
   Every account keeps a least sum that can't be sent, and the first payment to a new one has to bring at least that much.
   ------------------------------------------------------- */
const XRP_LASTS = 5400;                                       // ledgers, of about 4 seconds: some six hours to sign and send it
async function xrpAsk(method, params) {
  return anyOf(COINS.xrp, 'ask', s => xrpOn(s, method, params));
}
async function xrpOn(s, method, params, ms) {
  const r = s.ws ? await overSocket(s.ws, { command: method, ...params }, ms) : (await getJSON(s.at + '/', post({ method, params: [params] }), ms)).result;
  if (!r || typeof r !== 'object' || r.error) { const e = new Error((r && (r.error_message || r.error)) || TEXT.pay.no_good_answer); e.code = r && r.error; throw e.code === 'actNotFound' ? sure(e) : e; } return r;
}
// One question over a WebSocket, which is closed after the answer
const overSocket = (url, ask, ms = ASK_MS) => new Promise((yes, no) => {
  const w = new WebSocket(url), end = f => v => { clearTimeout(timer); w.onopen = w.onmessage = w.onerror = w.onclose = null; try { w.close(); } catch (e) {} f(v); }, fail = () => end(no)(new TypeError('Network request failed')), timer = setTimeout(fail, ms);
  w.onopen = () => w.send(JSON.stringify({ id: 1, ...ask })); w.onerror = w.onclose = fail; w.onmessage = m => { let r = null; try { r = JSON.parse(m.data); } catch (e) { fail(); return; } if (r.id === 1) end(yes)(r.status === 'success' ? r.result : r); };
});
const xrpAccount = async account => { try { return (await xrpAsk('account_info', { account, ledger_index: 'current' })).account_data; } catch (e) { if (e.code === 'actNotFound') return null; throw e; } };   // null: nothing was ever sent there
const half = b => sha512(b).slice(0, 32), xrpId = raw => hex.encode(half(joined(hex.decode('54584e00'), raw))).toUpperCase();
const xrpSum = b => sha256(sha256(b)).slice(0, 4), xrpAddress = h => { const b = joined([0], h); return base58xrp.encode(joined(b, xrpSum(b))); };
function xrpHash(address) { let b; try { b = base58xrp.decode(address); } catch (e) {} if (!b || b.length !== 25 || b[0] !== 0 || !equal(xrpSum(b.slice(0, 21)), b.slice(21))) throw fault(TEXT.pay.not_coin_address, { coin: COINS.xrp.name }); return b.slice(1, 21); }
// An address that has the tag in it, X...: as { address, tag }; null: it is none
function xrpWithTag(t) { let b; try { b = base58xrp.decode(t); } catch (e) {} if (!b || b.length !== 35 || b[0] !== 5 || b[1] !== 0x44 || !equal(xrpSum(b.slice(0, 31)), b.slice(31)) || b[22] > 1) return null; return { address: xrpAddress(b.slice(2, 22)), tag: b[22] ? String(b[23] + b[24] * 256 + b[25] * 65536 + b[26] * 16777216) : '' }; }
function xrpTag(t) { const v = String(t === undefined || t === null ? '' : t).trim(); if (!v) return undefined; if (!/^\d{1,10}$/.test(v) || Number(v) > 0xffffffff) throw new Error(TEXT.pay.tag_is_number); return Number(v); }
function xrpRead(data) {
  const b = JSON.parse(dec.decode(data)), whole = (v, most) => Number.isInteger(v) && v >= 0 && v <= most; xrpHash(b.to);
  if (!whole(b.i, 0x7fffffff) || !whole(b.seq, 0xffffffff) || !whole(b.last, 0xffffffff) || (b.tag !== undefined && !whole(b.tag, 0xffffffff)) || ![b.value, b.fee].every(v => /^\d{1,17}$/.test(v) && BigInt(v) > 0n && BigInt(v) <= 100000000000000000n)) throw new Error(TEXT.pay.not_payment_sign_from_cards);
  return b;
}
// The transaction as the network writes it; to sign, it has no signature yet. esp32/core/xrp.c makes the same
function xrpBytes(b, pub, own, sig) {
  const num = (v, n) => Uint8Array.from({ length: n }, (_, i) => Number(BigInt(v) >> BigInt(8 * (n - 1 - i)) & 255n)), sum = v => num(BigInt(v) | 0x4000000000000000n, 8);
  return joined([0x12, 0, 0, 0x24], num(b.seq, 4), ...(b.tag === undefined ? [] : [[0x2e], num(b.tag, 4)]), [0x20, 0x1b], num(b.last, 4), [0x61], sum(b.value), [0x68], sum(b.fee), [0x73, 0x21], pub, ...(sig ? [[0x74, sig.length], sig] : []), [0x81, 0x14], own, [0x83, 0x14], xrpHash(b.to));
}
async function buildXrpPayment({ from, to, tag, amount, speed = 'normal' }) {
  const coin = COINS.xrp, sum = v => formatAmount(v, 6, 6) + ' XRP'; xrpHash(to); tag = xrpTag(tag); if (to === from.address) throw new Error(TEXT.pay.same_address);
  const [me, them, info, f] = await Promise.all([xrpAccount(from.address), xrpAccount(to), xrpAsk('server_state', {}), xrpAsk('fee', {})]), led = info.state.validated_ledger, base = BigInt(led.reserve_base), open = BigInt(f.drops.open_ledger_fee);
  const fee = speed === 'fast' ? (open > 20n ? open : 20n) * 5n : open > 12n ? open : 12n, had = BigInt(me ? me.Balance : 0), stays = base + BigInt(led.reserve_inc) * BigInt(me ? me.OwnerCount : 0), most = had - stays - fee, value = amount === 'max' ? most : amount;
  if (!me) throw fault(TEXT.pay.not_enough_coin_have, { coin: 'XRP', had: sum(0n) });
  if (them && them.Flags & 0x20000 && tag === undefined) throw new Error(TEXT.pay.needs_tag);
  if (value <= 0n || value > most) throw fault(TEXT.pay.has_to_stay, { least: formatAmount(stays, 6, 6), coin: 'XRP', most: sum(most > 0n ? most : 0n) });
  if (!them && value < base) throw fault(TEXT.pay.new_address_needs_least, { least: formatAmount(base, 6, 6), coin: 'XRP' });
  const b = { i: from.index, to, value: String(value), fee: String(fee), seq: me.Sequence, last: led.seq + XRP_LASTS, ...(tag === undefined ? {} : { tag }) };
  return { text: 'CARDS:SIGN1:XRP:' + toB32(enc.encode(JSON.stringify(b))), fee, amount: value, change: 0n, inputs: 1, tag, from: from.address };
}

/* -------------------------------------------------------
   9. TRON, and USDT on it
     Unsigned:  CARDS:SIGN1:TRX:<base32 of a small JSON: i, to, value, fee (the most it takes), ref and hash of a block, exp and time, and for a dollar coin its token and limit>
     Signed:    CARDS:TX1:TRX:<base32 of the signed transaction>
   A payment names a block of the last two days, and a time until which it can be sent. Sums are in millionths of a TRX.
   What it takes: each account has some bytes a day for free, more cost TRX; the first payment to a new address opens it, for 1.1 TRX; a dollar coin's program takes "energy", and limit is the most of it that the payment may burn.
   ------------------------------------------------------- */
const TRON_LASTS = 6 * 3600000, TRON_EXTRA = 64;              // ms to sign and send it; bytes that the network counts on top of a transaction's own
async function tronAsk(what, q) { return anyOf(COINS.trx, 'ask', async s => { const r = await getJSON(s.at + '/wallet/' + what, post(q)); if (!r || typeof r !== 'object' || r.Error || r.error || (what === 'triggerconstantcontract' && !r.result)) throw new Error(tronSays(r && (r.Error || r.error)) || TEXT.pay.no_good_answer); return r; }); }
const tronSays = t => { t = String(t || ''); try { return /^([0-9a-f]{2})+$/i.test(t) ? dec.decode(hex.decode(t.toLowerCase())) : t; } catch (e) { return t; } };
const tronOf = pub => keccak_256(secp256k1.ProjectivePoint.fromHex(pub).toRawBytes(false).slice(1)).slice(-20), tronAddress = h => b58c.encode(joined([0x41], h)), tronHex = a => '0x' + hex.encode(tronHash(a));
function tronHash(address) { let b; try { b = b58c.decode(address); } catch (e) {} if (!b || b.length !== 21 || b[0] !== 0x41) throw fault(TEXT.pay.not_coin_address, { coin: COINS.trx.name }); return b.slice(1); }
function tronRead(data) {
  const b = JSON.parse(dec.decode(data)), whole = (v, most) => Number.isSafeInteger(v) && v >= 0 && v <= most, sum = v => /^\d{1,18}$/.test(v) && BigInt(v) > 0n; tronHash(b.to); if (b.token) tokenOf('trx', b.token);
  if (!whole(b.i, 0x7fffffff) || !whole(b.exp, 1e14) || !whole(b.time, 1e14) || !sum(b.value) || !/^\d{1,18}$/.test(b.fee) || !/^[0-9a-f]{4}$/.test(b.ref) || !/^[0-9a-f]{16}$/.test(b.hash) || (b.token ? !sum(b.limit) || BigInt(b.limit) > BigInt(b.fee) : b.limit !== undefined)) throw new Error(TEXT.pay.not_payment_sign_from_cards);
  return b;
}
// The transaction as the network writes it, without its signature (protobuf). esp32/core/tron.c makes the same
const varint = v => { const o = []; for (v = BigInt(v); v > 127n; v >>= 7n) o.push(Number(v & 127n) | 128); return [...o, Number(v)]; }, field = (tag, b) => joined(varint(tag), varint(b.length), b);
function tronBytes(b, own) {
  const from = field(0x0a, joined([0x41], own)), who = a => joined([0x41], tronHash(a)), name = t => field(0x0a, enc.encode('type.googleapis.com/protocol.' + t));
  const any = b.token ? joined(name('TriggerSmartContract'), field(0x12, joined(from, field(0x12, who(b.token)), field(0x22, hex.decode('a9059cbb' + word(hex.encode(tronHash(b.to))) + word(BigInt(b.value)))))))
    : joined(name('TransferContract'), field(0x12, joined(from, field(0x12, who(b.to)), [0x18], varint(b.value))));
  return joined(field(0x0a, hex.decode(b.ref)), field(0x22, hex.decode(b.hash)), [0x40], varint(b.exp), field(0x5a, joined([0x08, b.token ? 31 : 1], field(0x12, any))), [0x70], varint(b.time), ...(b.token ? [[0x90, 0x01], varint(b.limit)] : []));
}
const tronSigned = (raw, sig) => joined(field(0x0a, raw), field(0x12, sig)), tronParts = all => { let n = 0, at = 1; for (let s = 0; ; s += 7) { n |= (all[at] & 127) << s; if (all[at++] < 128) break; } return { raw: all.slice(at, at + n), sig: all.slice(at + n + 2) }; };
async function buildTronPayment({ coin, from, to, amount }) {
  const own = tronHash(from.address), there = tronHash(to), trx = COINS.trx, sum = (v, c) => formatAmount(v, c.decimals, c.decimals) + ' ' + c.unit; if (to === from.address) throw new Error(TEXT.pay.same_address); if (Object.values(COINS).some(c => c.home === 'trx' && c.token === to)) throw new Error(TEXT.pay.not_wallet_address);
  const who = address => ({ address, visible: true }), [me, them, can, par, block, held] = await Promise.all([tronAsk('getaccount', who(from.address)), tronAsk('getaccount', who(to)), tronAsk('getaccountresource', who(from.address)), tronAsk('getchainparameters', {}), tronAsk('getblock', { detail: false }), coin.token ? tokenBalance(coin, from.address) : null]);
  const price = k => { const q = par.chainParameter.find(p => p.key === k); if (!q) throw new Error(TEXT.pay.no_good_answer); return BigInt(q.value || 0); }, left = (a, b) => Math.max(0, (can[a] || 0) - (can[b] || 0)), had = BigInt(me.balance || 0), head = block.block_header.raw_data;
  const b = { i: from.index, to, value: '1', fee: '0', ref: (head.number & 0xffff).toString(16).padStart(4, '0'), hash: block.blockID.slice(16, 32), exp: head.timestamp + TRON_LASTS, time: head.timestamp };
  const bytes = () => tronSigned(tronBytes(b, own), new Uint8Array(65)).length + TRON_EXTRA, free = n => left('NetLimit', 'NetUsed') >= n || left('freeNetLimit', 'freeNetUsed') >= n;
  let value = amount, fee;
  if (coin.token) {
    if (amount === 'max') value = held; if (value <= 0n || value > held) throw fault(TEXT.pay.not_enough_coin_have, { coin: coin.unit, had: sum(held, coin) });
    const r = await tronAsk('triggerconstantcontract', { owner_address: from.address, contract_address: coin.token, function_selector: 'transfer(address,uint256)', parameter: word(hex.encode(there)) + word(value), visible: true });
    if (!r.result || !r.result.result || r.result.message || !r.energy_used || r.transaction && r.transaction.ret && r.transaction.ret.some(q => q.ret === 'FAILED')) throw new Error(tronSays(r.result && r.result.message) || TEXT.pay.no_good_answer);
    const each = price('getEnergyFee'), burns = BigInt(Math.max(0, r.energy_used - left('EnergyLimit', 'EnergyUsed'))) * each, limit = BigInt(r.energy_used) * each * 5n / 4n;   // a quarter more: what the program takes can go up until it is sent, and what isn't needed isn't taken
    Object.assign(b, { value: String(value), token: coin.token, limit: String(limit) }); const n = bytes(), net = free(n) ? 0n : BigInt(n) * price('getTransactionFee'); fee = limit + net; if (had < burns + net) throw fault(TEXT.pay.not_enough_coin_pay_network, { coin: trx.unit });
  } else {
    const first = !them.address, cost = () => { b.value = String(value > 0n ? value : 1n); const n = bytes(); return first ? price('getCreateNewAccountFeeInSystemContract') + (left('NetLimit', 'NetUsed') >= n ? 0n : price('getCreateAccountFee')) : free(n) ? 0n : BigInt(n) * price('getTransactionFee'); };
    if (amount === 'max') { value = had; value = had - cost(); } fee = cost();
    if (value <= 0n || value + fee > had) throw fault(TEXT.pay.not_enough_coin_have_had_needs, { coin: trx.unit, had: sum(had, trx), needed: sum((amount === 'max' ? 1n : value) + fee, trx) });
  }
  b.fee = String(fee); return { text: 'CARDS:SIGN1:TRX:' + toB32(enc.encode(JSON.stringify(b))), fee, feeIsMax: !!coin.token, feeAbout: !coin.token, amount: value, change: 0n, inputs: 1, from: from.address };
}

/* -------------------------------------------------------
   10. ANIMATED QR
   A text longer than one QR code holds well is cut into parts:
     CARDS:PART:<id>:<n>:<total>:<piece>
   id is four letters from a hash of the whole text, so parts of two different payments never mix.
   ------------------------------------------------------- */
const PART_SIZE = 420;    // characters per part; a phone camera reads a QR code this size easily from a screen
function toParts(text) {
  if (text.length <= 640) return [text];
  const id = toB32(sha256(enc.encode(text))).slice(0, 4);
  const n = Math.ceil(text.length / PART_SIZE), out = [];
  for (let i = 0; i < n; i++) out.push('CARDS:PART:' + id + ':' + (i + 1) + ':' + n + ':' + text.slice(i * PART_SIZE, (i + 1) * PART_SIZE));
  return out;
}
// Collects scanned parts. add(text) returns { done, text, have, total }.
function partJoiner() {
  let id = null, total = 0, got = {};
  return {
    add(t) {
      t = String(t).trim();
      const m = /^CARDS:PART:([A-Z2-7]{4}):(\d+):(\d+):(.*)$/s.exec(t.toUpperCase().startsWith('CARDS:PART:') ? t : '');
      if (!m) return { done: true, text: t, have: 1, total: 1 };
      if (m[1] !== id) { id = m[1]; total = +m[3]; got = {}; }
      got[m[2]] = m[4];
      const have = Object.keys(got).length;
      if (have < total) return { done: false, have, total };
      let whole = ''; for (let i = 1; i <= total; i++) whole += got[i];
      if (toB32(sha256(enc.encode(whole))).slice(0, 4) !== id) { got = {}; return { done: false, have: 0, total }; }
      return { done: true, text: whole, have, total };
    },
  };
}

const WALLET = { COINS, COIN_ORDER, formatAmount, parseAmount, makeViewKey, watchSound, parseViewKey, accountKeys, addressAt, fullPath,
  addressInfo, scanChain, unspent, rawTx, feeRates, broadcast, checkAddress, buildUtxoPayment, buildEthPayment,
  readPayment, signPayment, readSigned, checkSigned, isOffline, toParts, partJoiner, ethAddress, HDKey,
  buildSolPayment, buildXrpPayment, buildTronPayment, xrpWithTag, solStamp, readStamp, stampText, signSolana, sendSolana, solMessage, solFate, addressesIn, SOL_SHOWN };
if (typeof window !== 'undefined') window.WALLET = WALLET;
export default WALLET;
