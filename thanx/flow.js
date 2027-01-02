/* thanx, version 1.2: the online and offline flow, nine steps on two phones. One phone is offline and keeps the seed phrase, the other is online and pays and sends; codes go between them.
   Bitcoin, its first address. Nothing is kept on either phone: opened again, both start at the question, and Close takes the words out of the page.
   The coin work is js/wallet.js, the camera js/wallet-ui.js; every page is data for glass.js, and its words are in says.js. */
window.THANX_FLOW = (() => {
  'use strict';
  const G = window.THANX_GLASS, T = window.THANX_SAYS, COIN = 'btc', W = () => window.WALLET, H = () => window.HIU, say = (t, more) => window.LANG(t, more), why = e => window.WORDS.why(e);
  const sum = v => W().formatAmount(v, W().COINS[COIN].decimals) + ' ' + W().COINS[COIN].unit, short = a => a.slice(0, 6) + '…' + a.slice(-4), rows = (a, n = 12) => a.match(new RegExp('.{1,' + n + '}', 'g')).map(r => r.match(/.{1,4}/g).join(' ')).join('\n');
  let stack = [], S = {};
  const go = f => { stack.push(f); f(); }, swap = f => { stack[stack.length - 1] = f; f(); }, back = () => { if (stack.length > 1) { stack.pop(); stack[stack.length - 1](); } }, again = () => stack[stack.length - 1]();
  const wipe = () => { if (S.master && S.master.wipePrivateData) try { S.master.wipePrivateData(); } catch (e) {} S = {}; };   // nothing is kept: the words and the keys leave the page
  function home() { stack = []; go(start); }
  // a page of one phone: its role at the top, Back at the bottom
  const page = p => G.show({ role: p.code ? null : say(S.online ? T.online : T.offline), back: stack.length > 1 ? back : null, ...p });
  const oops = (head, small, retry, words = T.sign.again) => swap(() => page({ name: 'oops', says: [{ t: say(head) }, ...(small ? [{ t: small, kind: 'small' }] : [])], areas: { right: { words: say(words), go: () => swap(retry) } } }));
  const code = (name, texts, head, to, next, low) => page({ name, code: { texts, rim: { top_left: [say(head)], top_right: to.map(t => say(t)), bottom_left: low ? [low] : [], bottom_right: [say(T.code.then)] } }, tap: next });
  const scan = (name, got) => page({ name, role: say(T.camera), camera: { got } });

  function start() {
    wipe(); G.show({ name: 'start', x: true, says: [{ t: say(T.start.ask), y: -98 }, { t: say(T.start.tells), kind: 'small', y: 94 }],
      areas: { left: { words: say(T.start.offline), go: () => { S.online = false; go(isOffline); } }, right: { words: say(T.start.online), go: () => { S.online = true; go(onWait); } } } });
  }

  // ---- the offline phone ----
  function isOffline() { page({ name: 'is-offline', says: [{ t: say(T.is_offline.head) }, { t: say(navigator.onLine === false ? T.is_offline.go_on : T.is_offline.has_net), kind: 'small' }], areas: { right: { words: say(T.next), go: () => go(seed) } } }); }
  isOffline.live = true;
  function seed() { page({ name: 'seed', says: [{ t: say(T.seed.head) }, { t: say(T.seed.paper), kind: 'small' }], areas: { left: { words: say(T.seed.have), go: () => { S.typed = []; go(type); } }, right: { words: say(T.seed.create), go: () => { S.words = H().generateMnemonic(H().wordlist, 128).split(' '); S.at = 0; go(write); } } } }); }
  const EACH = 6;
  function write() {
    const n = S.words.length, a = S.at * EACH, last = a + EACH >= n;
    page({ name: 'write', says: [{ t: say(T.seed.of, { a: a + 1, b: Math.min(n, a + EACH), n }), kind: 'small' }, { t: S.words.slice(a, a + EACH).map((w, i) => (a + i + 1) + '  ' + w).join('\n'), kind: 'mono' }],
      back: () => { if (S.at) { S.at--; again(); } else back(); }, areas: { right: { words: say(last ? T.seed.written : T.next), go: () => { if (!last) { S.at++; again(); } else { S.asks = pick(n, 2); S.ask = 0; swap(which); } } } } });
  }
  const pick = (n, k) => { const l = [...Array(n).keys()], out = [], r = new Uint32Array(1); while (out.length < k) { crypto.getRandomValues(r); out.push(l.splice(r[0] % l.length, 1)[0]); } return out; };
  function which() {
    const at = S.asks[S.ask], right = S.words[at], others = pick(S.words.length, S.words.length).map(i => S.words[i]).filter(w => w !== right).slice(0, 2), order = pick(3, 3), three = [right, ...others], places = ['left', 'top', 'right'], areas = {};
    const answer = w => () => { if (w !== right) { S.at = 0; swap(write); G.note(say(T.seed.not_that)); return; } if (++S.ask < S.asks.length) again(); else made(S.words.join(' ')); };
    order.forEach((o, i) => { areas[places[i]] = { words: three[o], go: answer(three[o]) }; });
    page({ name: 'which', role: null, says: [{ t: say(T.seed.which, { n: at + 1 }) }], areas, back: () => { S.at = 0; swap(write); } });
  }
  const SIZES = [12, 15, 18, 21, 24];
  function type() {
    const list = H().wordlist, n = S.typed.length, ok = w => list.includes(w);
    const take = (v, i, all) => {                            // a word is taken when nothing else can follow from it, or when Next says so; several at once when they are pasted
      const l = v.trim().toLowerCase().split(/[\s,]+/).filter(Boolean); if (!l.length) return;
      if (l.length > 1) { if (!l.every(ok)) { G.note(say(T.seed.no_word)); return; } S.typed.push(...l); return after(); }
      const w = l[0], fits = list.filter(x => x.startsWith(w)); if (ok(w) && (all || fits.length === 1)) { S.typed.push(w); return after(); }
      if (!all && fits.length === 1 && w.length >= 4) { S.typed.push(fits[0]); return after(); } if (all || !fits.length) G.note(say(T.seed.no_word)); else G.note('');
    };
    const after = () => { const k = S.typed.length, good = SIZES.includes(k) && H().validateMnemonic(S.typed.join(' '), list); if (good && k === 24) return made(S.typed.join(' ')); if (good) return go(allOfIt); if (k >= 24) return go(notOne); again(); if (SIZES.includes(k)) G.note(say(T.seed.not_yet)); };
    let now = '';
    page({ name: 'type', says: [{ t: say(T.seed.type, { n: n + 1 }), y: -78 }, ...(n ? [{ t: S.typed.slice(-3).map((w, i) => (n - Math.min(3, n) + i + 1) + ' ' + w).join('   '), kind: 'small', y: 52 }] : [])], input: { kind: 'word', hint: say(T.seed.hint, { n: n + 1 }), change: v => { now = v; take(v); }, enter: v => take(v, null, true) },
      areas: { right: { words: say(T.next), go: () => take(now, null, true) }, ...(n ? { left: { words: say(T.seed.undo), go: () => { S.typed.pop(); again(); } } } : {}) } });
  }
  function allOfIt() { page({ name: 'all', says: [{ t: say(T.seed.all_q, { n: S.typed.length }) }], areas: { left: { words: say(T.seed.more), go: back }, right: { words: say(T.seed.all), go: () => made(S.typed.join(' ')) } }, back: () => { S.typed.pop(); back(); } }); }
  function notOne() { page({ name: 'not-one', says: [{ t: say(T.seed.not_one) }], back: () => { S.typed.pop(); back(); } }); }
  function made(words) {
    const seed = H().mnemonicToSeedSync(words); S.master = H().HDKey.fromMasterSeed(seed); seed.fill(0); S.words = S.typed = null;
    S.view = W().makeViewKey(S.master).split(':').slice(0, 4).join(':'); S.address = W().addressAt(COIN, W().accountKeys(S.master)[COIN], 0, 0);   // the watch key with Bitcoin alone: what the online phone needs to see the coins and make a payment, never to spend
    stack = [start, seedKept]; go(showKey);
  }
  function seedKept() { page({ name: 'kept', says: [{ t: say(T.finished.paper) }], areas: { right: { words: say(T.next), go: () => go(showKey) } } }); }
  function showKey() { code('key', [S.view], T.code.address, T.code.to_online, () => go(offWait), short(S.address)); }
  function offWait() { page({ name: 'off-wait', says: [{ t: say(T.wait.online) }, { t: say(T.wait.then), kind: 'small' }], areas: { right: { words: say(T.scan), go: () => go(scanPay) } } }); }
  function scanPay() { scan('scan-pay', text => { try { S.pay = { text, r: W().readPayment(text, S.master) }; if (S.pay.r.id !== COIN || S.pay.r.sends.length !== 1) throw new Error(T.sign.not_ours); swap(check); } catch (e) { oops(T.sign.not_ours, /^CARDS:SIGN1:/i.test(text) ? why(e) : '', scanPay); } }); }
  function check() {
    const r = S.pay.r, to = r.sends[0];
    page({ name: 'check', says: [{ t: sum(to.amount) }, { t: say(T.sign.to), kind: 'small' }, { t: rows(to.address), kind: 'mono' }, { t: [say(T.sign.fee, { fee: sum(r.fee) }), ...r.warnings.map(w => say(w))].join('\n'), kind: 'small' }],
      areas: { right: { words: say(T.sign.hold), hold: () => { try { S.signed = W().signPayment(S.pay.text, S.master).text; swap(showSigned); } catch (e) { oops(T.sign.not_ours, why(e), scanPay); } } } } });
  }
  function showSigned() { code('signed', W().toParts(S.signed), T.code.signed, T.code.to_online, () => swap(finished)); }
  function finished() { page({ name: 'finished', back: null, says: [{ t: say(T.finished.head) }, { t: say(T.finished.paper), kind: 'small' }], areas: { right: { words: say(T.close), go: home } } }); }

  // ---- the online phone ----
  function onWait() { page({ name: 'on-wait', says: [{ t: say(T.wait.offline) }, { t: say(T.wait.then), kind: 'small' }], areas: { right: { words: say(T.scan), go: () => go(scanKey) } } }); }
  function scanKey() {
    scan('scan-key', text => { let v; try { v = W().parseViewKey(text); } catch (e) { return oops(T.key.not_one, '', scanKey); } if (!v.keys[COIN]) return oops(T.key.no_bitcoin, '', scanKey);
      S.key = v; S.address = W().addressAt(COIN, v.keys[COIN], 0, 0); stack = [start, look]; look(); });
  }
  async function look() {
    const mine = S; page({ name: 'look', back: home, says: [{ t: say(T.coins.looking) }, { t: short(S.address), kind: 'small' }] });
    try { const list = await W().unspent(COIN, S.address); if (S !== mine || stack[stack.length - 1] !== look) return; S.coins = list.map(u => ({ ...u, chain: 0, index: 0 })); S.total = list.reduce((s, u) => s + u.value, 0n); swap(list.length ? who : none); }
    catch (e) { if (S === mine && stack[stack.length - 1] === look) swap(() => page({ name: 'no-look', back: home, says: [{ t: say(T.coins.failed) }, { t: why(e), kind: 'small' }], areas: { right: { words: say(T.coins.again), go: () => swap(look) } } })); }
  }
  function none() {
    page({ name: 'none', role: null, back: home, says: [{ t: say(T.coins.none) }, { t: say(T.coins.yours), kind: 'small' }, { t: rows(S.address), kind: 'mono' }],
      areas: { left: { words: say(T.coins.copy), go: async () => { if (await window.WALLET_UI.copyText(S.address)) G.note(say(T.coins.copied)); } }, top: { words: say(T.coins.code), go: () => go(addressCode) }, right: { words: say(T.coins.again), go: () => swap(look) } } });
  }
  function addressCode() { page({ name: 'address', code: { texts: ['bitcoin:' + S.address], rim: { top_left: [say(T.coins.yours)], top_right: [short(S.address)], bottom_right: [say(T.coins.tap_back)] } }, tap: back }); }
  const address = text => { const a = String(text).trim().replace(/^bitcoin:/i, '').split('?')[0]; W().checkAddress(COIN, a); return a; };
  function who() { page({ name: 'who', back: home, says: [{ t: say(T.pay.who) }, { t: say(T.pay.have, { sum: sum(S.total) }), kind: 'small' }], areas: { left: { words: say(T.pay.paste), go: () => go(typeTo) }, right: { words: say(T.scan), go: () => go(scanTo) } } }); }
  function scanTo() { scan('scan-to', text => { try { S.to = address(text); swap(much); } catch (e) { oops(T.pay.not_address, '', scanTo); } }); }
  function typeTo() { let now = ''; const take = () => { try { S.to = address(now); swap(much); } catch (e) { G.note(say(T.pay.not_address)); } }; page({ name: 'type-to', says: [{ t: say(T.pay.who), y: -78 }], input: { kind: 'address', hint: say(T.pay.address), change: v => { now = v; G.note(''); }, enter: take }, areas: { right: { words: say(T.next), go: take } } }); }
  function much() {                                          // a phone's keys may give a comma for the point
    let now = '', busy = false; const make = async amount => { if (busy) return; busy = true; G.note(say(T.pay.making)); try { if (amount !== 'max') amount = W().parseAmount(now.trim().replace(/^(\d*),(\d*)$/, '$1.$2'), W().COINS[COIN].decimals); const rates = await W().feeRates(COIN); S.built = await W().buildUtxoPayment(COIN, S.key, { coins: S.coins, to: S.to, amount, feeRate: rates.normal, changeIndex: 0, changeChain: 0 }); go(showPay); } catch (e) { busy = false; G.note(why(e)); } };
    page({ name: 'much', says: [{ t: say(T.pay.how_much), y: -78 }, { t: say(T.pay.of, { sum: sum(S.total) }), kind: 'small', y: 52 }], input: { kind: 'amount', hint: '0.001', change: v => { now = v; }, enter: () => make() }, areas: { left: { words: say(T.pay.all), go: () => make('max') }, right: { words: say(T.next), go: () => make() } } });
  }
  function showPay() { code('pay', W().toParts(S.built.text), T.code.payment, T.code.to_offline, () => go(onWait2), sum(S.built.amount)); }
  function onWait2() { page({ name: 'on-wait-2', says: [{ t: say(T.wait.offline) }, { t: say(T.wait.then), kind: 'small' }], areas: { right: { words: say(T.scan), go: () => go(scanSigned) } } }); }
  function scanSigned() { scan('scan-signed', text => { try { const s = W().readSigned(text); if (s.id !== COIN) throw 0; W().checkSigned(S.built.text, text, S.built); S.signed = s; stack = [start, send]; send(); } catch (e) { oops(T.pay.not_signed, '', scanSigned); } }); }
  function send() {
    let busy = false; page({ name: 'send', back: null, says: [{ t: say(T.pay.signed) }, { t: say(T.pay.sum_to, { sum: sum(S.built.amount), to: short(S.to) }), kind: 'small' }],
      areas: { right: { words: say(T.pay.send), go: async () => { if (busy) return; busy = true; G.note(say(T.pay.sending)); try { S.sent = await W().broadcast(COIN, S.signed.hex); swap(sent); } catch (e) { busy = false; G.note(why(e)); } } } } });
  }
  function sent() { page({ name: 'sent', back: null, x: { size: 56, at: [0, -58] }, band: [-14, 120], says: [{ t: say(T.pay.sent, { sum: sum(S.built.amount) }) }, { t: say(T.pay.to, { to: short(S.to) }), kind: 'small' }], areas: { right: { words: say(T.done), go: home } } }); }

  for (const x of ['online', 'offline']) addEventListener(x, () => { const f = stack[stack.length - 1]; if (f && f.live) f(); });
  return { begin() { G.begin(); home(); }, state: () => ({ S, at: stack.map(f => f.name) }) };
})();
