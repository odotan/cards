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
   The view key holds the key at the account level (the first three steps), and
   the online phone works out .../0/i and .../1/i from it. Solana's keys have no public way down,
   so the view key holds its first addresses themselves. */
import * as btc from '@scure/btc-signer';
import { base32nopad, base58, base58check, hex } from '@scure/base';
import { HDKey } from '@scure/bip32';
import { secp256k1 } from '@noble/curves/secp256k1';
import { ed25519 } from '@noble/curves/ed25519';
import { keccak_256 } from '@noble/hashes/sha3';
import { sha256 } from '@noble/hashes/sha256';

const b58c = base58check(sha256);
const enc = new TextEncoder(), dec = new TextDecoder();

/* -------------------------------------------------------
   1. COINS
   ------------------------------------------------------- */
// kind 'utxo': Bitcoin-style coins that spend unspent outputs. kind 'account': Ethereum. kind 'solana': Solana.
// script: how an address is made from a public key. api: which block explorer the online phone asks, from shared/amounts.js.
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
  sol: { id: 'sol', name: 'Solana', unit: 'SOL', kind: 'solana', txLink: 'https://explorer.solana.com/tx/', addrLink: 'https://explorer.solana.com/address/' },
};
const SITES = (globalThis.window || globalThis).SHARED_AMOUNTS || {};   // shared/amounts.js, the devices' too
for (const id in SITES) { const q = SITES[id]; if (q.chain) COINS[id] = { ...COINS.eth, id, name: q.name, unit: q.unit, chainId: q.chain, more: !!q.more, txLink: q.site + '/tx/', addrLink: q.site + '/address/' }; if (COINS[id]) Object.assign(COINS[id], { api: q.how, base: q.at, rpc: q.at, decimals: q.decimals }); }
const networkOf = chain => Object.values(COINS).find(c => c.chainId === Number(chain));   // Ethereum and the networks like it: a payment says by its number which one it is for
const withNetworks = keys => { if (keys.eth) for (const id in COINS) if (COINS[id].kind === 'account') keys[id] = keys.eth; return keys; };   // they share Ethereum's account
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
   CARDS:VIEW1:<fingerprint, 8 hex digits>:BTC.<base32 of the 78-byte xpub>:ETH.<...>:...:SOL.<base32 of its first addresses, 32 bytes each>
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
  for (const id of COIN_ORDER) parts.push(id.toUpperCase() + '.' + toB32(b58c.decode(keys[id].publicExtendedKey)));
  if (sol.length) parts.push('SOL.' + toB32(joined(...sol.slice(0, SOL_SHOWN).map(a => base58.decode(a)))));
  return parts.join(':');
}
function parseViewKey(text) {
  const p = String(text).trim().toUpperCase().split(':');
  if (p[0] !== 'CARDS' || p[1] !== 'VIEW1' || !/^[0-9A-F]{8}$/.test(p[2] || '')) throw new Error(TEXT.pay.not_view_only_key_from_cards);
  const view = { fingerprint: parseInt(p[2], 16), keys: {}, text: p.join(':') };
  for (const part of p.slice(3)) {
    const [name, data] = part.split('.'); const id = (name || '').toLowerCase();
    if (!COINS[id] || COINS[id].chainId > 1) continue;   // a newer page may add coins this page doesn't know yet
    if (COINS[id].kind === 'solana') { const b = fromB32(data); if (!b.length || b.length % 32) throw fault(TEXT.pay.coin_key_not_account_key, { coin: COINS[id].name }); view.keys[id] = Array.from({ length: b.length / 32 }, (_, i) => base58.encode(b.slice(32 * i, 32 * i + 32))); continue; }
    const key = HDKey.fromExtendedKey(b58c.encode(fromB32(data)));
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
  const coin = COINS[id]; if (coin.kind === 'solana') return acct[i] || '';
  const pub = childPub(acct, chain, i);
  return coin.kind === 'account' ? ethAddress(pub) : payment(coin, pub).address;
}
const addressesIn = (view, id) => COINS[id].kind === 'solana' ? view.keys[id].length : 10000;   // how many addresses a view key can show
const fullPath = (id, chain, i) => COINS[id].account + '/' + chain + '/' + i;

/* -------------------------------------------------------
   5. NETWORK (online phone only)
   ------------------------------------------------------- */
async function getJSON(url, opts) {
  const r = await fetch(url, opts);
  const t = await r.text();
  if (!r.ok) throw new Error((t || r.statusText).slice(0, 200));
  try { return JSON.parse(t); } catch (e) { return t; }
}
async function ethRpc(coin, method, params) {
  const r = await getJSON(coin.rpc, { method: 'POST', headers: { 'content-type': 'application/json' },
    body: JSON.stringify({ jsonrpc: '2.0', id: 1, method, params }) });
  if (r.error) throw new Error(r.error.message || TEXT.pay.ethereum_network_error);
  return r.result;
}
const sleep = ms => new Promise(r => setTimeout(r, ms));
// True when a request never reached the explorer at all (no internet, or the page isn't allowed to go online).
/* What went wrong with a coin's name or a number in it: the message stays English, as other code looks at it, and js/words.js says it to the person in their own language */
function fault(t, more) { const W = globalThis.window && window.WORDS; return W ? W.fault(t, more) : new Error(t.replace(/\{(\w+)\}/g, (all, k) => more[k])); }
const isOffline = e => e instanceof TypeError || /failed to fetch|load failed|networkerror|network request failed/i.test(String(e && e.message));

// Balance and use of one address: { balance (BigInt), used (has any transaction) }
async function addressInfo(id, address) {
  const coin = COINS[id];
  if (coin.api === 'mempool') {
    const a = await getJSON(coin.base + '/address/' + address);
    const c = a.chain_stats, m = a.mempool_stats;
    const bal = BigInt(c.funded_txo_sum - c.spent_txo_sum + m.funded_txo_sum - m.spent_txo_sum);
    return { balance: bal, pending: BigInt(m.funded_txo_sum - m.spent_txo_sum), used: c.tx_count + m.tx_count > 0 };
  }
  if (coin.api === 'blockcypher') {
    const a = await getJSON(coin.base + '/addrs/' + address + '/balance');
    return { balance: BigInt(a.final_balance), pending: BigInt(a.unconfirmed_balance || 0), used: a.final_n_tx > 0 };
  }
  if (coin.api === 'insight') {
    const a = await getJSON(coin.base + '/addr/' + address + '?noTxList=1'), wait = BigInt(a.unconfirmedBalanceSat || 0);
    return { balance: BigInt(a.balanceSat) + wait, pending: wait, used: a.txAppearances + (a.unconfirmedTxAppearances || 0) > 0 };
  }
  if (coin.api === 'solana') { const b = BigInt((await solAsk('getBalance', [address, { commitment: 'confirmed' }])).value); return { balance: b, pending: 0n, used: b > 0n }; }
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
    if (COINS[id].api === 'blockcypher') await sleep(350);   // BlockCypher allows about 3 requests a second without an account
  }
  return found;
}
async function unspent(id, address) {
  const coin = COINS[id];
  if (coin.api === 'mempool') {
    const list = await getJSON(coin.base + '/address/' + address + '/utxo');
    return list.map(u => ({ txid: u.txid, vout: u.vout, value: BigInt(u.value), confirmed: !!(u.status && u.status.confirmed) }));
  }
  if (coin.api === 'insight') return (await getJSON(coin.base + '/addr/' + address + '/utxo')).map(u => ({ txid: u.txid, vout: u.vout, value: BigInt(u.satoshis), confirmed: u.confirmations > 0 }));
  const a = await getJSON(coin.base + '/addrs/' + address + '?unspentOnly=true&includeScript=true&limit=200');
  return [...(a.txrefs || []), ...(a.unconfirmed_txrefs || [])].map(u => ({ txid: u.tx_hash, vout: u.tx_output_n, value: BigInt(u.value), confirmed: u.confirmations > 0 }));
}
async function rawTx(id, txid) {
  const coin = COINS[id];
  if (coin.api === 'mempool') return hex.decode((await getJSON(coin.base + '/tx/' + txid + '/hex')).trim());
  if (coin.api === 'insight') return hex.decode((await getJSON(coin.base + '/rawtx/' + txid)).rawtx);
  return hex.decode((await getJSON(coin.base + '/txs/' + txid + '?includeHex=true&limit=1')).hex);
}
// Fee rate in small units per virtual byte: { fast, normal, slow }
async function feeRates(id) {
  const coin = COINS[id];
  if (coin.api === 'mempool') {
    const f = await getJSON(coin.base + '/v1/fees/recommended');
    return { fast: BigInt(f.fastestFee), normal: BigInt(f.halfHourFee), slow: BigInt(Math.max(f.hourFee, f.minimumFee || 1)) };
  }
  if (coin.api === 'insight') return { fast: 5n, normal: 2n, slow: 1n };   // it has no answer to this; 1 a byte is the least that Dash passes on, and its blocks have room
  const f = await getJSON(coin.base);
  const per = kb => BigInt(Math.max(1, Math.ceil(kb / 1000)));
  return { fast: per(f.high_fee_per_kb), normal: per(f.medium_fee_per_kb), slow: per(f.low_fee_per_kb) };
}
async function broadcast(id, txHex) {
  const coin = COINS[id];
  let txid;
  if (coin.kind === 'account') txid = await ethRpc(coin, 'eth_sendRawTransaction', [txHex]);
  else if (coin.api === 'mempool') txid = String(await getJSON(coin.base + '/tx', { method: 'POST', body: txHex })).trim();
  else if (coin.api === 'insight') txid = (await getJSON(coin.base + '/tx/send', { method: 'POST', headers: { 'content-type': 'application/json' }, body: JSON.stringify({ rawtx: txHex }) })).txid;
  else txid = (await getJSON(coin.base + '/txs/push', { method: 'POST', headers: { 'content-type': 'application/json' }, body: JSON.stringify({ tx: txHex }) })).tx.hash;
  return { txid, link: coin.txLink + txid };
}

/* -------------------------------------------------------
   6. PAYMENTS
   Unsigned: CARDS:SIGN1:<COIN>:<base32 data>   (PSBT for Bitcoin-style coins, a small JSON for Ethereum)
   Signed:   CARDS:TX1:<COIN>:<base32 of the raw signed transaction>
   ------------------------------------------------------- */
function checkAddress(id, address) {
  const coin = COINS[id];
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
const ORACLE = '0x420000000000000000000000000000000000000F';
async function ethMore(coin, b) {
  const tx = joined(Uint8Array.of(2), rlp(ethFields(b))), word = n => hex.decode(n.toString(16).padStart(64, '0')), data = joined(keccak_256(enc.encode('getL1Fee(bytes)')).slice(0, 4), word(32), word(tx.length), tx, new Uint8Array((32 - tx.length % 32) % 32));
  return 2n * BigInt(await ethRpc(coin, 'eth_call', [{ to: ORACLE, data: '0x' + hex.encode(data) }, 'latest']));
}
async function buildEthPayment(coin, { from, to, amount, speed = 'normal' }) {
  checkAddress(coin.id, to);
  const [block, tip, need] = await Promise.all([ethRpc(coin, 'eth_getBlockByNumber', ['latest', false]), ethRpc(coin, 'eth_maxPriorityFeePerGas', []), from.balance > 0n ? ethRpc(coin, 'eth_estimateGas', [{ from: from.address, to, value: '0x1' }]) : '0x5208']);
  const base = BigInt(block.baseFeePerGas), prio = BigInt(tip) * (speed === 'fast' ? 2n : 1n) + 1n, maxFee = base * 2n + prio, gas = BigInt(need) > 21000n ? BigInt(need) * 6n / 5n : 21000n;
  const body = { i: from.index, chainId: coin.chainId, nonce: from.nonce, prio: prio.toString(), maxFee: maxFee.toString(), gas: gas.toString(), to, value: (amount === 'max' ? from.balance : amount).toString() };
  const more = coin.more ? await ethMore(coin, body) : 0n, fee = gas * maxFee + more, value = amount === 'max' ? from.balance - fee : amount;
  if (value <= 0n) throw fault(TEXT.pay.not_enough_coin_pay_network, { coin: coin.unit });
  if (value + fee > from.balance) throw fault(TEXT.pay.not_enough_eth_needs_needed_at, { coin: coin.unit, needed: formatAmount(value + fee, 18) + ' ' + coin.unit });
  return { text: 'CARDS:SIGN1:ETH:' + toB32(enc.encode(JSON.stringify({ ...body, value: value.toString() }))), fee, amount: value, change: 0n, inputs: 1 };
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
  return [BigInt(b.chainId), BigInt(b.nonce), BigInt(b.prio), BigInt(b.maxFee), BigInt(b.gas), hex.decode(b.to.slice(2).toLowerCase()), BigInt(b.value), new Uint8Array(), []];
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
    const b = solRead(data), value = BigInt(b.value), fee = solFee(b); if (fee > value / 10n && fee > 10000n) warnings.push(TEXT.pay.network_fee_more_than_tenth);
    return { id, coin, sends: [{ address: b.to, amount: value }], change: 0n, fee, total: value + fee, warnings, sol: b };
  }
  if (coin.kind === 'account') {
    const b = JSON.parse(dec.decode(data));
    const net = networkOf(b.chainId); if (id !== 'eth' || !net) throw fault(TEXT.pay.payment_another_ethereum, { n: b.chainId });
    const key = master.derive(fullPath('eth', 0, b.i));
    const value = BigInt(b.value), fee = BigInt(b.gas) * BigInt(b.maxFee);
    checkAddress('eth', b.to);
    return { id: net.id, coin: net, from: ethAddress(key.publicKey), sends: [{ address: b.to, amount: value }], change: 0n, fee, feeIsMax: true, total: value + fee, warnings, eth: b };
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
  if (coin.kind === 'account') {
    const b = JSON.parse(dec.decode(fromB32(u[3])));
    const raw = fromB32(sg[3]);
    // The signed list starts with exactly the fields of the unsigned payment, then the signature.
    const body = ethFields(b).map(rlp), want = body.reduce((s, x) => s + hex.encode(x), '');
    const hl = raw[1] >= 0xf8 ? 1 + raw[1] - 0xf7 : 1;
    if (raw[0] !== 2 || hex.encode(raw.slice(1 + hl, 1 + hl + want.length / 2)) !== want) throw new Error(TEXT.pay.signed_payment_not_one_phone);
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
     Go signal: CARDS:STAMP1:SOL:<base32 of the 32 bytes of the block's hash>
     Signed:    CARDS:TX1:SOL:<base32 of the 64-byte signature>
   A second go signal would make a second payment that is just as good. So there is none before the first has run out and is
   seen not to have gone through; where that can't be seen, there is none at all.
   ------------------------------------------------------- */
const SOL = { base: 5000n, cu: 600, price: { normal: 200000n, fast: 5000000n }, good_ms: 12000, wait_ms: 120000 };   // base: lamports a signature; cu: room for its three steps, 150 each; price: millionths of a lamport a step's unit, to be taken before others; good_ms: a go signal younger than this can be played again; wait_ms: after so long without an answer nobody can tell
const solAsk = (method, params) => ethRpc(COINS.sol, method, params);
const solFee = b => SOL.base + (BigInt(b.cu) * BigInt(b.price) + 999999n) / 1000000n;
function solRead(data) {
  const b = JSON.parse(dec.decode(data)); checkAddress('sol', b.to); checkAddress('sol', b.from);
  if (!Number.isInteger(b.i) || b.i < 0 || !Number.isInteger(b.cu) || ![b.value, b.price].every(v => /^\d{1,19}$/.test(v))) throw new Error(TEXT.pay.not_payment_sign_from_cards);
  return b;
}
// The bytes that are signed: who pays, who gets it, the block's hash, and three steps: the room, the price, the payment. esp32/core/solana.c makes the same
function solMessage(b, hash) {
  const num = (v, n) => Uint8Array.from({ length: n }, (_, i) => Number(BigInt(v) >> BigInt(8 * i) & 255n)), step = (program, accounts, data) => joined([program, accounts.length, ...accounts, data.length], data);
  return joined([1, 0, 2, 4], base58.decode(b.from), base58.decode(b.to), new Uint8Array(32), base58.decode('ComputeBudget111111111111111111111111111111'), hash, [3],
    step(3, [], joined([2], num(b.cu, 4))), step(3, [], joined([3], num(b.price, 8))), step(2, [0, 1], joined(num(2, 4), num(b.value, 8))));
}
/* Build an unsigned Solana payment. from: { index, address }. An account has to hold a small least sum or nothing at all: the one that
   pays may be emptied, a new one has to get at least that much. */
async function buildSolPayment({ from, to, amount, speed = 'normal' }) {
  const coin = COINS.sol; checkAddress('sol', to); if (to === from.address) throw new Error(TEXT.pay.same_address);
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
const stampText = built => 'CARDS:STAMP1:SOL:' + toB32(built.stamp.hash);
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
    if (Date.now() - t0 > SOL.wait_ms) throw why && isOffline(why) ? why : new Error(TEXT.pay.cant_tell_if_sent);
  }
}
const base64 = b => btoa(String.fromCharCode(...b));

/* -------------------------------------------------------
   8. ANIMATED QR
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

const WALLET = { COINS, COIN_ORDER, formatAmount, parseAmount, makeViewKey, parseViewKey, accountKeys, addressAt, fullPath,
  addressInfo, scanChain, unspent, rawTx, feeRates, broadcast, checkAddress, buildUtxoPayment, buildEthPayment,
  readPayment, signPayment, readSigned, checkSigned, isOffline, toParts, partJoiner, ethAddress, HDKey,
  buildSolPayment, solStamp, stampText, signSolana, sendSolana, solMessage, solFate, addressesIn, SOL_SHOWN };
if (typeof window !== 'undefined') window.WALLET = WALLET;
export default WALLET;
