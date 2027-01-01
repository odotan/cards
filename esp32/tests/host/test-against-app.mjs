// Signs the same payments with the app (js/wallet.js) and with the puck's core (puck_host),
// and checks the two give exactly the same texts. No network is used: coins are made up.
// Run: PUCK=/path/to/puck_host SITE=<the cards repo, one level above esp32/> IMAPFILE=importmap-cards.json \
//      node --import ./register.mjs esp32/tests/host/test-against-app.mjs
import path from 'path'; import { pathToFileURL } from 'url'; import { execFileSync } from 'child_process';
{ const w = {}; new Function('window', (await import('fs')).readFileSync(path.resolve(process.env.SITE, 'shared/amounts.js'), 'utf8'))(w); globalThis.SHARED_AMOUNTS = w.SHARED_AMOUNTS; globalThis.SHARED_TOKENS = w.SHARED_TOKENS; }   // and its networks
const W = (await import(pathToFileURL(path.resolve(process.env.SITE, 'js/wallet.js')).href)).default;
{ const w = {}; new Function('window', (await import('fs')).readFileSync(path.resolve(process.env.SITE, 'shared/words.js'), 'utf8'))(w); globalThis.TEXT = w.TEXT; }   // the app's sentences
const { mnemonicToSeedSync } = await import('@scure/bip39');
const { HDKey } = await import('@scure/bip32');
const btc = await import('@scure/btc-signer');
const { sha256 } = await import('@noble/hashes/sha256');
const { base32nopad } = await import('@scure/base');
let fails = 0;
const ok = (c, m) => { if (!c) { console.log('FAIL', m); fails++; } else console.log('ok  ', m); };
const shut = (words, ...args) => { process.env.SHUT = '1'; const t = puck(words, ...args); delete process.env.SHUT; return t; };   // the same with the keys put away, as behind a PIN: all but signing
const puck = (words, ...args) => { try { return execFileSync(process.env.PUCK, [words, ...args], { encoding: 'utf8' }).trim(); } catch (e) { return String(e.stdout || e.message).trim(); } };

for (const words of ['abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about',
  'legal winner thank year wave sausage worth useful legal winner thank year wave sausage worth useful legal winner thank year wave sausage worth title']) {
  const master = HDKey.fromMasterSeed(mnemonicToSeedSync(words));
  const sol = puck(words, 'all').split('\n').filter(l => l.startsWith('sol ')).map(l => l.split(' '));   // number, address, path, kind, key: coins-against-app.mjs checks these
  const view = W.parseViewKey(W.makeViewKey(master, [sol[0][2]]));
  const tag = words.split(' ').length + ' words';
  ok(puck(words, 'view') === W.makeViewKey(master, [sol[0][2]]) && W.addressAt('sol', view.keys.sol, 0, 0) === sol[0][2], tag + ': watch key is the same as the app\'s');
  const addrs = puck(words, 'addr').split('\n').map(l => l.split(' '));
  for (const [t, a] of addrs) ok(a === W.addressAt(t.toLowerCase(), view.keys[t.toLowerCase()], 0, 0), tag + ': ' + t + ' address 0 ' + a);

  ok(shut(words, 'view') === puck(words, 'view') && shut(words, 'addr') === puck(words, 'addr'), tag + ': the same watch key and addresses with the keys put away');
  { const cut = t => t.split('\n').map(l => l.split(' ').slice(0, 4).join(' ')).join('\n'); const a = puck(words, 'all'), b = shut(words, 'all'); ok(!a.includes('ERR') && !b.includes('ERR') && a.split('\n').length >= 48 && cut(a) === cut(b) && b.split('\n').every(l => l.endsWith(' locked')), tag + ': every coin\'s addresses too, and no private key'); }

  const same = (name, text) => {
    ok(shut(words, 'read', text) === puck(words, 'read', text) && /^ERR The keys are locked/.test(shut(words, 'sign', text)), tag + ': ' + name + ' is read with the keys put away, and not signed');
    const js = W.signPayment(text, master);
    const out = puck(words, 'sign', text).split('\n');
    ok(out[0] === js.text, tag + ': ' + name + ' signed payment is byte-for-byte the app\'s' + (out[0] === js.text ? '' : '\n   puck: ' + out[0].slice(0, 160) + '\n   app:  ' + js.text.slice(0, 160)));
    ok(out[1] === js.txid.replace(/^0x/, '') || out[1] === js.txid, tag + ': ' + name + ' transaction id ' + out[1]);
    const rd = puck(words, 'read', text); const jr = W.readPayment(text, master);
    if (jr.coin.kind !== 'account') {
      const fee = (rd.match(/^fee (\S+)/m) || [])[1];
      ok(fee === W.formatAmount(jr.fee, jr.coin.decimals), tag + ': ' + name + ' fee shown ' + fee);
      const sends = [...rd.matchAll(/^send (\S+) (\S+)/gm)].map(m => m[1] + ' ' + m[2]).join('|');
      ok(sends === jr.sends.map(s => s.address + ' ' + W.formatAmount(s.amount, jr.coin.decimals)).join('|'), tag + ': ' + name + ' payees shown ' + sends);
    } else ok(rd.includes('to ' + jr.sends[0].address), tag + ': ' + name + ' payee shown');
    const snd = puck(words, 'sound', text).split('\n');
    ok(snd[1] === text.trim().toUpperCase().replace(/^(CARDS:SIGN1:)([a-z]+)/i, (m, a, b) => a + b.toUpperCase()), tag + ': ' + name + ' travels by sound and back (' + snd[0] + ')');
  };

  // Bitcoin: two coins (receive 3 and change 1), pay an outside address, change back
  const r = await W.buildUtxoPayment('btc', view, { coins: [{ txid: 'aa'.repeat(32), vout: 1, value: 100000n, chain: 0, index: 3 }, { txid: 'bb'.repeat(32), vout: 0, value: 25000n, chain: 1, index: 1 }],
    to: 'bc1qcr8te4kr609gcawutmrza0j4xv80jy8z306fyu', amount: 110000n, feeRate: 5n, changeIndex: 2 });
  same('BTC 2 coins', r.text);
  const r2 = await W.buildUtxoPayment('btc', view, { coins: [{ txid: 'cc'.repeat(32), vout: 2, value: 70000n, chain: 0, index: 0 }], to: '3J98t1WpEZ73CNmQviecrnyiWrnqRhWNLy', amount: 'max', feeRate: 3n, changeIndex: 0 });
  same('BTC all to a 3... address', r2.text);
  // the same payment again: as it was, and with a coin that suddenly holds more (what it hides would go to the miners)
  { const again = (text, f) => { const tx = btc.Transaction.fromPSBT(base32nopad.decode(text.split(':')[3])); f(tx); return text.split(':').slice(0, 3).join(':') + ':' + base32nopad.encode(tx.toPSBT()); };
    const more = i => again(r.text, tx => { const w = tx.getInput(i).witnessUtxo; tx.updateInput(i, { witnessUtxo: { script: w.script, amount: w.amount + 9000n } }, true); }), before = /came before with other amounts/;
    const had = {}; globalThis.localStorage = { getItem: k => had[k] ?? null, setItem: (k, v) => { had[k] = String(v); } };
    ok(/^both/.test(puck(words, 'twice', r.text + '|' + r.text)) && W.signPayment(r.text, master) && W.signPayment(r.text, master), tag + ': the same payment is signed again');
    for (const i of [0, 1]) { ok(/^ERR read/.test(puck(words, 'twice', r.text + '|' + more(i))) && before.test(puck(words, 'twice', r.text + '|' + more(i))), tag + ': not with another amount of coin ' + (i + 1)); let e = ''; try { W.signPayment(more(i), master); } catch (x) { e = x.message; } ok(before.test(e), tag + ': nor in the app, coin ' + (i + 1)); }
    ok(before.test(puck(words, 'twice', more(0) + '|' + more(1))), tag + ': nor the other way round'); ok(/^both/.test(puck(words, 'twice', r.text + '|' + (await W.buildUtxoPayment('btc', view, { coins: [{ txid: 'aa'.repeat(32), vout: 1, value: 109000n, chain: 0, index: 3 }, { txid: 'bb'.repeat(32), vout: 0, value: 25000n, chain: 1, index: 1 }], to: 'bc1qcr8te4kr609gcawutmrza0j4xv80jy8z306fyu', amount: 110000n, feeRate: 5n, changeIndex: 2 })).text)), tag + ': one made anew with the right amounts is another payment');
    delete globalThis.localStorage; }
  // Dogecoin, Litecoin, Dash with earlier transactions
  for (const id of ['doge', 'ltc', 'dash']) {
    const pub = view.keys[id].deriveChild(0).deriveChild(1).publicKey;
    const raw = btc.RawTx.encode({ version: 1, segwitFlag: false, inputs: [{ txid: new Uint8Array(32).fill(0xbb), index: 0, finalScriptSig: new Uint8Array([0]), sequence: 0xffffffff }],
      outputs: [{ script: btc.OutScript.encode({ type: 'pkh', hash: new Uint8Array(20).fill(7) }), amount: 1n }, { script: btc.p2pkh(pub, W.COINS[id].network).script, amount: 5000000000n }], lockTime: 0 });
    const prevId = Buffer.from(sha256(sha256(raw))).reverse().toString('hex');
    const to = W.addressAt(id, view.keys[id], 0, 7);
    const d = await W.buildUtxoPayment(id, view, { coins: [{ txid: prevId, vout: 1, value: 5000000000n, chain: 0, index: 1, raw }], to, amount: 1000000000n, feeRate: 1000n, changeIndex: 0 });
    same(id.toUpperCase(), d.text);
  }
  // Solana: in two steps, the same signature as the app's
  { const b = { i: 1, from: sol[1][2], to: '9WzDXwBbmkg8ZTbNMqUxvQRAyrZzDsGYdLVL9zYtAWWM', value: '1234567891', cu: 600, price: '200000' }, text = 'CARDS:SIGN1:SOL:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify(b)));
    const built = { sol: b, text, stamp: { hash: new Uint8Array(32).map((_, i) => 7 * i + 1) } }, { base58 } = await import('@scure/base'), key = base58.decode(sol[1][5]).slice(0, 32), js = W.signSolana(built, key), rd = puck(words, 'read', text);
    ok(puck(words, 'twostep', text + '|' + W.stampText(built)) === js && W.checkSigned(text, js, built), tag + ': SOL signature is the app\'s, and there is only one'); ok(rd === shut(words, 'read', text) && /^send 9WzDX\w+ 1\.234567891$/m.test(rd) && /^fee 0\.00000512$/m.test(rd), tag + ': SOL payee, amount and fee shown');
    ok(/another wallet/.test(puck(words, 'read', 'CARDS:SIGN1:SOL:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify({ ...b, i: 0 }))))), tag + ': SOL from another address is refused'); }
  // Tron, and USDT on it
  for (const more of [{ fee: '0' }, { fee: '1100000' }, { fee: '8380625', token: SHARED_TOKENS.usdt.on.trx, limit: '8035625' }]) { const t = 'CARDS:SIGN1:TRX:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify({ i: 1, to: 'TJRabPrwbZy45sbavfcjinPJC18kjpRTv8', value: '1250000', ref: 'b4f1', hash: '8877665544332211', exp: 1798808400000, time: 1798786800000, ...more }))); same('TRX, fee ' + more.fee, t); }
  // XRP, with and without the number beside the address
  for (const tag of [undefined, 0, 4294967295]) { const t = 'CARDS:SIGN1:XRP:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify({ i: 1, to: 'rPT1Sjq2YGrBMTttX4GZHjKu9dyfzbpAYe', value: '1250000', fee: '12', seq: 77, last: 99005400, ...(tag === undefined ? {} : { tag }) }))); same('XRP, tag ' + tag, t); ok(new RegExp(tag === undefined ? '^no tag$' : '^tag ' + tag + '$', 'm').test(puck(words, 'read', t)), 'XRP tag ' + tag + ' shown'); }
  // Ethereum
  const body = { i: 0, chainId: 1, nonce: 5, prio: '1000000000', maxFee: '30000000000', gas: '21000', to: '0x9858EfFD232B4033E47d90003D41EC34EcaEda94', value: '1500000000000000' };
  same('ETH', 'CARDS:SIGN1:ETH:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify(body))));
  // and the networks like it, each with its own number in the payment
  for (const c of Object.values(W.COINS).filter(c => c.chainId > 1 && !c.token)) { const t = 'CARDS:SIGN1:ETH:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify({ ...body, chainId: c.chainId, gas: '29491' }))); same(c.name, t); ok(W.readSigned(W.signPayment(t, master).text).id === c.id && puck(words, 'read', t).includes('coin ' + c.id + ' '), tag + ': ' + c.name + ' is told from its number'); }
  // the dollar coins on each of their networks; one with another network's address of them is refused
  for (const c of Object.values(W.COINS).filter(c => c.token && c.chainId)) { const t = 'CARDS:SIGN1:ETH:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify({ ...body, chainId: c.chainId, gas: '65000', value: '1250000', token: c.token }))); same(c.id, t); ok(/ value 1\.25 /.test(puck(words, 'read', t)) && W.readPayment(t, master).id === c.id, tag + ': ' + c.id + ' amount and network'); }
  ok(/know the coin/.test(puck(words, 'read', 'CARDS:SIGN1:ETH:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify({ ...body, token: W.COINS['usdc.base'].token }))))), tag + ': an unknown token is refused');
  for (const id of ['usdc.sol', 'usdt.sol']) for (const open of [{}, { open: '754475' }]) { const b = { i: 1, from: sol[1][2], to: '9WzDXwBbmkg8ZTbNMqUxvQRAyrZzDsGYdLVL9zYtAWWM', value: '1250000', cu: 60000, price: '200000', token: W.COINS[id].token, ...open }, text = 'CARDS:SIGN1:SOL:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify(b)));
    const built = { sol: b, text, stamp: { hash: new Uint8Array(32).fill(7) } }, { base58 } = await import('@scure/base'), js = W.signSolana(built, base58.decode(sol[1][5]).slice(0, 32)); ok(puck(words, 'twostep', text + '|' + W.stampText(built)) === js && W.checkSigned(text, js, built) && /^send 9WzDX\w+ 1\.25$/m.test(puck(words, 'read', text)), tag + ': ' + id + (open.open ? ', with a new place' : '')); }
  ok(/another Ethereum network/.test(puck(words, 'read', 'CARDS:SIGN1:ETH:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify({ ...body, chainId: 534352 }))))), tag + ': a network it doesn\'t know is refused');
  const body2 = { ...body, i: 2, nonce: 0, value: '123456789012345678901', to: '0x0000000000000000000000000000000000000001' };
  same('ETH address 2, big amount', 'CARDS:SIGN1:ETH:' + base32nopad.encode(new TextEncoder().encode(JSON.stringify(body2))));

  // refusals
  const other = 'zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo zoo wrong';
  ok(/does not belong/.test(puck(other, 'read', r.text)), tag + ': another seed refuses the payment');
  ok(/^ERR/.test(puck(words, 'sign', r.text.slice(0, -12))), tag + ': a cut-off payment is refused');
  ok(/^ERR/.test(puck(words, 'sign', r.text.replace('SIGN1:BTC', 'SIGN1:LTC'))), tag + ': a payment marked with the wrong coin is refused');
}
// passphrase (the app's optional 25th word)
{
  const words = 'abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about';
  const master = HDKey.fromMasterSeed(mnemonicToSeedSync(words, 'paper only'));
  const v = execFileSync(process.env.PUCK, [words, 'view'], { encoding: 'utf8', env: { ...process.env, PASSPHRASE: 'paper only' } }).trim();
  ok(/:SOL\./.test(v) && v.replace(/:SOL\.\w+/, '') === W.makeViewKey(master), 'passphrase: watch key is the same as the app\'s');
}
// long text cut into the puck's QR parts joins back in the app's joiner
const long = 'CARDS:TX1:BTC:' + 'A'.repeat(900);
const parts = puck('abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about', 'parts', long).split('\n');
const j = W.partJoiner(); let res; for (const p of parts.reverse()) res = j.add(p);
ok(res.done && res.text === long, 'puck QR parts (' + parts.length + ') join back in the app');
console.log(fails ? fails + ' FAILED' : 'all passed');
process.exitCode = fails ? 1 : 0;
