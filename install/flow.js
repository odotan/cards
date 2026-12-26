/* jonemo.com/install, the work behind it (Ofir 2026-12-26 18:08: "a page on jonemo.com that will do the flashing... minimize user inputs"): which board is plugged in, which
   file is its own, is that file ours and whole, and onto the board with it. index.html shows what this says. No page code in here, so that a test can run it with a board of its own.
   A kept wallet and the settings stay: only the part before them is written, and a file that would reach them is refused. */

/* The public half of the key that signs our versions; the same bytes as puck-firmware/core/release_key.h */
export const KEY = '6c1fe44956b93f4b620fd08ef8a1cffe68342a7cf481d53c2329a6be04952da1';
export const AT = 'https://raw.githubusercontent.com/ODOTAN/cards/main/esp32/release/';
export const BOARDS = {
  big: { chip: 'ESP32-S3', id: 9, flash: 16 },
  small: { chip: 'ESP32-C3', id: 5, flash: 4 }
};
const APPS = ['puck', 'jonemo'];                             /* what our software calls itself in its own description */

export class Stop extends Error { constructor(why, more) { super(why); this.why = why; this.more = more; } }
const hex = b => Array.from(new Uint8Array(b), x => x.toString(16).padStart(2, '0')).join(''), bytes = h => new Uint8Array(h.match(/../g).map(x => parseInt(x, 16)));
export const newer = (a, b) => { const x = a.split('.').map(Number), y = b.split('.').map(Number); for (let i = 0; i < 3; i++) if (x[i] !== y[i]) return x[i] > y[i]; return false; };
const word = (u, at, n) => { let s = ''; for (let i = 0; i < n && u[at + i]; i++) s += String.fromCharCode(u[at + i]); return s; };
const u32 = (u, at) => (u[at] | u[at + 1] << 8 | u[at + 2] << 16 | u[at + 3] << 24) >>> 0;

/* The table of what lies where, as it stands at 0x8000 on the board and in the file */
export function table(u) {
  const out = []; for (let i = 0; i + 32 <= u.length && u[i] === 0xAA && u[i + 1] === 0x50; i += 32) out.push({ type: u[i + 2], sub: u[i + 3], at: u32(u, i + 4), size: u32(u, i + 8), name: word(u, i + 12, 16) }); return out;
}
const settings = t => t.filter(p => p.type === 1 && p.sub === 2).map(p => p.at);
export function described(u) { return u32(u, 0) === 0xABCD5432 ? { version: word(u, 16, 32), name: word(u, 48, 32) } : null; }   /* an app's own description, 32 bytes into it */

/* What runs on the board now: the slot that its boot notes name, or the only one there is */
export async function running(loader) {
  const t = table(await loader.readFlash(0x8000, 0xC00)); if (!t.length) return { settings: [] };
  const slots = t.filter(p => p.type === 0 && p.sub >= 16 && p.sub < 32).sort((a, b) => a.sub - b.sub), notes = t.find(p => p.type === 1 && p.sub === 0), first = t.find(p => p.type === 0); let app = slots[0] || first, best = 0;
  if (notes && slots.length) { const o = await loader.readFlash(notes.at, 0x2000); for (const at of [0, 0x1000]) { const n = u32(o, at), state = u32(o, at + 24); if (n !== 0xFFFFFFFF && n > best && state !== 3 && state !== 4) { best = n; app = slots[(n - 1) % slots.length]; } } }
  const d = app && described(await loader.readFlash(app.at + 32, 0x60)); return { settings: settings(t), app: d && APPS.includes(d.name) && /^\d+\.\d+\.\d+$/.test(d.version) ? d.version : null };
}

export function md5(u) {                                     /* the board counts the same over what it wrote (RFC 1321) */
  const K = Array.from({ length: 64 }, (_, i) => Math.floor(Math.abs(Math.sin(i + 1)) * 2 ** 32) >>> 0), R = [7, 12, 17, 22, 5, 9, 14, 20, 4, 11, 16, 23, 6, 10, 15, 21], n = u.length, z = new Uint8Array(((n + 8 >> 6) + 1) * 64); z.set(u); z[n] = 128;
  const v = new DataView(z.buffer), M = new Uint32Array(16); v.setUint32(z.length - 8, n * 8 >>> 0, true); v.setUint32(z.length - 4, Math.floor(n / 2 ** 29), true); let a = 0x67452301, b = 0xefcdab89 | 0, c = 0x98badcfe | 0, d = 0x10325476;
  for (let o = 0; o < z.length; o += 64) {
    for (let i = 0; i < 16; i++) M[i] = v.getUint32(o + i * 4, true); let A = a, B = b, C = c, D = d;
    for (let i = 0; i < 64; i++) { const q = i >> 4, f = q === 0 ? B & C | ~B & D : q === 1 ? D & B | ~D & C : q === 2 ? B ^ C ^ D : C ^ (B | ~D), g = q === 0 ? i : q === 1 ? (5 * i + 1) % 16 : q === 2 ? (3 * i + 5) % 16 : 7 * i % 16, s = R[q * 4 + i % 4], x = A + f + K[i] + M[g] | 0; A = D; D = C; C = B; B = B + (x << s | x >>> 32 - s) | 0; }
    a = a + A | 0; b = b + B | 0; c = c + C | 0; d = d + D | 0;
  }
  const r = new DataView(new ArrayBuffer(16)); [a, b, c, d].forEach((x, i) => r.setUint32(i * 4, x, true)); return hex(r.buffer);
}

/* on: { ESPLoader, Transport, fetch, store, show(state, facts), ask(board) -> yes, log(line) } */
export function installer(on) {
  let busy = false, quiet = 0; const get = async f => { let r; try { r = await on.fetch(AT + f + '?t=' + Date.now(), { cache: 'no-store' }); } catch (e) { throw new Stop('net', e.message); } return r; };
  async function latest(board) {                             /* the newest for this board, signed by us; null: there is none yet */
    const r = await get('latest-' + board + '.json'); if (r.status === 404) return null; if (!r.ok) throw new Stop('net', 'GitHub: ' + r.status);
    let j; try { j = await r.json(); } catch (e) { throw new Stop('file', 'its notes are not readable'); }
    if (j.board !== board || !/^\d+\.\d+\.\d+$/.test(j.version) || j.file !== 'jonemo-' + board + '-v' + j.version + '.bin' || !/^[0-9a-f]{64}$/.test(j.sha256)) throw new Stop('file', 'its notes are not as they should be');
    if (!/^[0-9a-f]{128}$/.test(j.sig || '')) throw new Stop('wait', j.version); let key; try { key = await crypto.subtle.importKey('raw', bytes(KEY), { name: 'Ed25519' }, false, ['verify']); } catch (e) { throw new Stop('browser_old', e.message); }
    const text = 'Jonemo software\n' + board + '\n' + j.version + '\n' + j.sha256 + '\n';
    if (!await crypto.subtle.verify({ name: 'Ed25519' }, key, bytes(j.sig), new TextEncoder().encode(text))) throw new Stop('file', 'its signature is not ours'); on.log(j.version + ' for the ' + board + ' one, signed by us'); return j;
  }
  async function file(board, j) {
    const r = await get(j.file); if (!r.ok) throw new Stop('net', 'GitHub: ' + r.status); let raw; try { raw = await r.arrayBuffer(); } catch (e) { throw new Stop('net', e.message); } const sum = hex(await crypto.subtle.digest('SHA-256', raw)), u = new Uint8Array(raw); if (sum !== j.sha256) throw new Stop('file', 'it did not arrive whole');
    const d = u.length > 0x10100 && described(u.subarray(0x10020)), t = table(u.subarray(0x8000, 0x8C00)), id = at => u[at] === 0xE9 ? u[at + 12] | u[at + 13] << 8 : -1;
    if (!d || !APPS.includes(d.name) || d.version !== j.version || id(0) !== BOARDS[board].id || id(0x10000) !== BOARDS[board].id) throw new Stop('file', 'it is not ' + j.version + ' for this board'); const s = settings(t); if (!s.length || s.some(at => at < u.length)) throw new Stop('file', 'it would reach the settings');
    on.log('SHA-256 ' + sum); return { u, settings: s };
  }
  /* how: 'install' (pressed), 'again' (pressed on a board that has the newest), 'self' (a board that this page may talk to was plugged in) */
  async function run(port, how) {
    if (busy) return; busy = true; let wrote = false, open = false, board = null; const transport = new on.Transport(port, false), loader = new on.ESPLoader({ transport, baudrate: 921600, debugLogging: false, terminal: { clean() {}, write: on.log, writeLine: on.log } });
    try {
      on.show('reading', { how });
      try { await loader.main(); open = true; } catch (e) { throw new Stop(/open|NetworkError|in use|InvalidState/i.test(e.name + ' ' + e.message) && !/connect/i.test(e.message) ? 'inuse' : 'boot', e.message); }
      const chip = loader.chip.CHIP_NAME; board = Object.keys(BOARDS).find(b => BOARDS[b].chip === chip); if (!board || loader.secureDownloadMode) throw new Stop('other', chip);
      const mac = await loader.chip.readMac(loader), size = parseInt(await loader.detectFlashSize()) || 0; if (size < BOARDS[board].flash) throw new Stop('other', chip + ', ' + size + ' MB');
      const now = await running(loader), j = await latest(board); on.log(now.app ? 'It runs ' + now.app : 'It does not run our software'); if (!j) throw new Stop('none', board);
      if (now.app && how !== 'again' && !newer(j.version, now.app)) { on.store.set(mac, board); on.show('latest', { board, version: now.app }); return; }
      if (!now.app && on.store.get(mac) !== board && !await on.ask(board)) throw new Stop('notit');
      on.show('loading', { board, version: j.version }); const f = await file(board, j); if (now.app && now.settings.some(at => at < f.u.length)) throw new Stop('older', now.app);
      wrote = true; on.show('writing', { board, version: j.version, part: 0 });
      await loader.writeFlash({ fileArray: [{ data: f.u, address: 0 }], flashMode: 'keep', flashFreq: 'keep', flashSize: 'keep', eraseAll: false, compress: true, calculateMD5Hash: md5, reportProgress: (i, done, all) => on.show('writing', { board, version: j.version, part: all ? done / all : 0 }) });
      wrote = false; on.store.set(mac, board); on.show('done', { board, version: j.version });
    } catch (e) { const why = wrote ? 'partway' : e instanceof Stop ? e.why : open ? 'lost' : 'boot'; on.log('Stopped (' + why + '): ' + (e.more || e.message)); on.show(why, { board, how, more: e.more }); }
    finally { try { if (open) await loader.after('hard_reset'); } catch (e) {} try { await transport.disconnect(); } catch (e) {} quiet = Date.now() + 12000; busy = false; }   /* its restart shows up as a board that was plugged in: not this one again */
  }
  return { run, busy: () => busy, calm: () => busy || Date.now() < quiet };
}
