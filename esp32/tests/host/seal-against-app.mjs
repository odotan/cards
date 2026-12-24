// The puck's locked sound (seal_test) against the app's format, made the way js/sound.js makes it
// (Web Crypto AES-256-GCM, 0xE1 | key id | nonce | ciphertext+tag, extra data 0xE1 | key id).
// Run: node seal-against-app.mjs <seal_test>
import { webcrypto as crypto, createHash } from 'crypto';
import { execFileSync } from 'child_process';
const bin = process.argv[2];
const hex = b => Buffer.from(b).toString('hex'), unhex = h => new Uint8Array(Buffer.from(h, 'hex'));
const sha = b => new Uint8Array(createHash('sha256').update(b).digest());
const run = (...a) => execFileSync(bin, a).toString().trim();
const A = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ234567';
const b32 = b => { let s = '', v = 0, n = 0; for (const x of b) { v = (v << 8) | x; n += 8; while (n >= 5) { s += A[(v >>> (n - 5)) & 31]; n -= 5; } } if (n) s += A[(v << (5 - n)) & 31]; return s; };
// the app's seal(), as in js/sound.js
async function seal(all, key, nonce) {
  const head = new Uint8Array([0xE1, ...sha(key).slice(0, 4)]);
  const k = await crypto.subtle.importKey('raw', key, 'AES-GCM', false, ['encrypt']);
  const ct = new Uint8Array(await crypto.subtle.encrypt({ name: 'AES-GCM', iv: nonce, additionalData: head, tagLength: 128 }, k, all));
  const out = new Uint8Array(head.length + nonce.length + ct.length); out.set(head, 0); out.set(nonce, 5); out.set(ct, 17); return out;
}
const M = (prefix, payload) => { const p = new TextEncoder().encode(prefix), body = new Uint8Array(p.length + 1 + payload.length);
  body.set(p, 0); body.set(payload, p.length + 1); const all = new Uint8Array(body.length + 4); all.set(body, 0); all.set(sha(body).slice(0, 4), body.length); return all; };
let ok = 0, bad = 0; const check = (name, c) => { c ? ok++ : (bad++, console.log('FAILED', name)); };

// 1. the app thread's own test vector
const vk = unhex('000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f'), vn = unhex('a0a1a2a3a4a5a6a7a8a9aaab');
const vM = '43415244533a54455354310048656c6c6f207075636bb0003560';
const vE = 'e1630dcd29a0a1a2a3a4a5a6a7a8a9aaaba5592e6916f156fa3131b6d34f1facb21f8c2965f1dcf26ca96e6840d2c31a63fd404afee7b771940e71';
check('app vector: M is CARDS:TEST1 Hello puck', hex(M('CARDS:TEST1', new TextEncoder().encode('Hello puck'))) === vM);
check('app vector: Node seals to the app\'s bytes', hex(await seal(unhex(vM), vk, vn)) === vE);
check('app vector: puck opens it', run('open', hex(vk), vE) === vM);
check('app vector: puck seals to the same bytes', run('close', hex(vk), hex(vn), vM) === vE);
check('app vector: through the sound frames', run('sound', hex(vk), vE) === 'LOCKED CARDS:TEST1:' + b32(new TextEncoder().encode('Hello puck')));
check('app vector: text so far', Buffer.from(unhex(run('peek', hex(vk), vE))).toString('hex') === vM.slice(0, (vE.length / 2 - 17 - 16) * 2));

// 2. random keys and longer messages, Hebrew and a payment-sized one, as the app would send them
for (const [pre, payload] of [['CARDS:TEST1', new TextEncoder().encode('שלום פאק, hello puck')], ['CARDS:SIGN1:BTC', crypto.getRandomValues(new Uint8Array(400))]]) {
  const key = crypto.getRandomValues(new Uint8Array(32)), nonce = crypto.getRandomValues(new Uint8Array(12));
  const m = M(pre, payload), e = await seal(m, key, nonce);
  check(pre + ': puck opens Node', run('open', hex(key), hex(e)) === hex(m));
  check(pre + ': through frames', run('sound', hex(key), hex(e)) === 'LOCKED ' + pre + ':' + b32(payload));
  check(pre + ': other key refused', run('open', hex(crypto.getRandomValues(new Uint8Array(32))), hex(e)) === 'OTHER_KEY');
  check(pre + ': other key in frames', run('sound', hex(crypto.getRandomValues(new Uint8Array(32))), hex(e)) === 'ERR -2');
  const f = e.slice(); f[30] ^= 1;
  check(pre + ': changed byte refused', run('open', hex(key), hex(f)) === 'BAD');
  check(pre + ': plain still works', run('sound', hex(key), hex(m)) === 'PLAIN ' + pre + ':' + b32(payload));
}
check('key QR text', run('key', hex(vk)) === 'CARDS:KEY1:' + b32(vk));
console.log(bad ? `seal: ${bad} FAILED, ${ok} passed` : `seal: all ${ok} checks passed`);
process.exit(bad ? 1 : 0);
