/* jonemo.com/install, the work behind it: which board is plugged in, which
   file is its own, is that file ours and whole, and onto the board with it. index.html shows what this says. No page code in here, so that a test can run it with a board of its own.
   A kept wallet and the settings stay: only the part before them is written, and a file that would reach them is refused. */

/* The public half of the key that signs our versions; the same bytes as puck-firmware/core/release_key.h */
export const KEY = '6c1fe44956b93f4b620fd08ef8a1cffe68342a7cf481d53c2329a6be04952da1';
export const BOARDS = {
  jc3636w518: { chip: 'ESP32-S3', id: 9, flash: 16, settings: 0xC10000, dog: [0x60008098, 0x6000809C, 0x600080B0] },   /* dog: the watchdog's two settings and its lock (rtc_cntl_reg.h); settings: where its software keeps them */
  small: { chip: 'ESP32-C3', id: 5, flash: 4, dog: [0x60008090, 0x60008094, 0x600080A8] },
  /* pick: other boards with the same chip as a puck. Nothing on them says which one it is, so they are never taken by themselves: somebody chooses one on the page, and is asked whether it is the one in the picture */
  viewe: { chip: 'ESP32-S3', id: 9, flash: 8, settings: 0x610000, pick: true, dog: [0x60008098, 0x6000809C, 0x600080B0] },
  waveshare: { chip: 'ESP32-S3', id: 9, flash: 16, settings: 0x610000, pick: true, dog: [0x60008098, 0x6000809C, 0x600080B0] }
};
const APPS = ['puck', 'jonemo'], UPDATER = 'jonemo-updater';   /* what our software calls itself in its own description; the small one has a second program that only updates the first (esp32/partitions.4mb.csv) */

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

/* Nothing here may wait forever: each step has its own limit. A step that is over goes on without us, and nobody listens to it any more */
export class Slow extends Error {}
const wait = ms => new Promise(r => setTimeout(r, ms));
function within(ms, what, work) { let t; work = Promise.resolve(work); work.catch(() => {}); return Promise.race([work, new Promise((_, no) => { t = setTimeout(() => no(new Slow(what + ': no answer in ' + ms / 1000 + ' s')), ms); })]).finally(() => clearTimeout(t)); }

/* The library's line to the board, but one that can be let go: a board that takes nothing any more would hold its write, its lock and the port for good */
const Line = Transport => class extends Transport {
  async write(data) {
    if (this.over) throw new Error('The line is closed'); if (!this.device.writable) throw new Error('The board is gone');
    const w = this.device.writable.getWriter(); try { await within(4000, 'Sending', w.write(this.slipWriter(data))); } catch (e) { w.abort().catch(() => {}); throw e; } finally { try { w.releaseLock(); } catch (e) {} }
  }
  async disconnect() {
    try { if (this.device.readable && this.device.readable.locked && this.reader) await within(1500, 'Letting go', this.reader.cancel()); } catch (e) {}
    for (let i = 0; i < 40 && (this.device.readable && this.device.readable.locked || this.device.writable && this.device.writable.locked); i++) await wait(50);
    try { await within(2500, 'Closing', this.device.close()); } catch (e) {} this.reader = undefined;
  }
};

/* Two ways to read what is on the board. word: four bytes with one short question and one short answer, the way the library asks for the memory's size. piece: the library's
   own reading. It leaves the sum that the board sends after each reading unread, and asks for the next one while that is still on its way: the board then loses the question, and
   the library waits, up to 100 seconds each time (this is what stood still in the first version of this page). Here the sum is read, and checked. */
const words = loader => async (at, n) => { const out = new Uint8Array(n); loader.SPI_ADDR_REG_MSB = false;   /* both chips take the address as it is */
  for (let i = 0; i < n; i += 4) { const w = await loader.runSpiflashCommand(0x03, new Uint8Array(0), 32, at + i, 24, 0) >>> 0; for (let k = 0; k < 4; k++) out[i + k] = w >>> 8 * k; } return out; };
const pieces = loader => async (at, n) => { loader.FLASH_READ_TIMEOUT = 2000; const p = await loader.readFlash(at, n), sum = await loader.transport.read(2000); if (p.length !== n || sum.length !== 16 || hex(sum) !== md5(p)) throw new Error('It did not read right at 0x' + at.toString(16)); return p; };

/* What runs on the board now: the slot that its boot notes name, or the only one there is. Only the bytes that say it are read, about 150 of them */
async function looked(read, tell) {
  const rows = []; for (let i = 0; i < 24; i++) { const r = new Uint8Array(32).fill(0); r.set(await read(0x8000 + i * 32, 12)); if (r[0] !== 0xAA || r[1] !== 0x50) break; rows.push(...r); tell(Math.min(.6, (i + 1) / 12)); }
  const t = table(new Uint8Array(rows)); if (!t.length) return { settings: [] };
  const slots = t.filter(p => p.type === 0 && p.sub >= 16 && p.sub < 32).sort((a, b) => a.sub - b.sub), notes = t.find(p => p.type === 1 && p.sub === 0), first = t.find(p => p.type === 0); let app = slots[0] || first, best = 0;
  if (notes && slots.length) for (const at of [0, 0x1000]) { const n = u32(await read(notes.at + at, 4), 0), state = u32(await read(notes.at + at + 24, 4), 0); if (n !== 0xFFFFFFFF && n > best && state !== 3 && state !== 4) { best = n; app = slots[(n - 1) % slots.length]; } } tell(.75);
  let d = null; const main = slots[0]; for (; app; app = d && d.name === UPDATER && app !== main ? main : null) { const u = new Uint8Array(0x60); u.set(await read(app.at + 32, 4)); if (u32(u, 0) === 0xABCD5432) { u.set(await read(app.at + 48, 12), 16); u.set(await read(app.at + 80, 16), 48); d = described(u); } } tell(1);
  return { settings: settings(t), app: d && APPS.includes(d.name) && /^\d+\.\d+\.\d+$/.test(d.version) ? d.version : null };
}
export async function running(loader, tell = () => {}) {
  const c = loader.chip, at = c.SPI_REG_BASE + c.SPI_USR1_OFFS, was = await loader.readReg(at); let found; try { found = await looked(words(loader), tell); } finally { await loader.writeReg(at, was); }
  return found.settings.length ? found : looked(pieces(loader), tell);                /* nothing there, one way: only the other way too says that the board is empty */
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

/* What a picked file is. list: the versions of the device that are out (esp32/release/versions.json). Only one that the list knows, by its SHA-256, is ever put on: { version, sha256, u }, and when it was signed.
   Else what is wrong with it: 'old', its settings lie inside the part that is written, as up to 0.0.18, so it would take a kept wallet along; 'unknown', changed, not whole, for another board, or not ours at all */
export async function picked(u, list) {
  const sha256 = hex(await crypto.subtle.digest('SHA-256', u)), e = list.find(e => e.sha256 === sha256); if (!e) return { wrong: 'unknown' };
  const s = settings(table(u.subarray(0x8000, 0x8C00))); return !s.length || s.some(at => at < u.length) ? { wrong: 'old', version: e.version } : { board: 'big', version: e.version, signed: e.signed, sha256, u };
}

/* on: { at: where our files are, ESPLoader, Transport, fetch, store, show(state, facts), ask(board) -> yes, log(line), installed(board, version): a new version is on it, passed its check, and runs }. facts.part: how far all of it is, 0 to 1; facts.step: what it does now */
const WAY = { connect: [0, .1], read: [.1, .16], look: [.16, .18], fetch: [.18, .4], write: [.4, .95], check: [.95, .98], start: [.98, 1] };
export const STEPS = { connect: 'Connecting', read: 'Reading what runs on it', look: 'Looking for the newest version', fetch: 'Fetching it', write: 'Putting it on', check: 'Checking it', start: 'Starting it' };
export function installer(on) {
  let busy = false, quiet = 0, now = {}, open = null; const limits = { open: 5000, connect: 14000, read: 15000, answer: 8000, still: 12000, write: 25000, runs: 8000, calm: 1500, ...on.limits };
  const tell = (name, part = 0, state = now.state) => { const [a, b] = WAY[name]; if (now.step !== name) on.log('[' + ((Date.now() - now.since) / 1000).toFixed(1) + ' s] ' + STEPS[name]); now.step = name; now.state = state; now.part = Math.max(now.part || 0, a + (b - a) * Math.min(1, part)); on.show(state, { ...now.facts, step: name, part: now.part }); };
  async function get(f, each) {                             /* the bytes of one file; a silence is asked again once */
    for (let go = 1; ; go++) {
      const stop = new AbortController(); try {
        const r = await within(limits.answer, 'GitHub', on.fetch(on.at + f + '?t=' + Date.now(), { cache: 'no-store', signal: stop.signal })); if (r.status === 404) return null; if (!r.ok) throw new Stop('net', 'GitHub: ' + r.status);
        const all = +(r.headers && r.headers.get('content-length')) || 0, parts = []; let got = 0; if (!r.body) return new Uint8Array(await within(limits.still * 5, 'GitHub', r.arrayBuffer()));
        for (const reader = r.body.getReader(); ;) { const { value, done } = await within(limits.still, 'GitHub, after ' + got + ' bytes', reader.read()); if (done) break; parts.push(value); got += value.length; if (each) each(got, all); }
        const u = new Uint8Array(got); let at = 0; for (const p of parts) { u.set(p, at); at += p.length; } return u;
      } catch (e) { stop.abort(); on.log(e.message); if (go > 1 || e instanceof Stop) throw e instanceof Stop ? e : new Stop('net', e.message); }
    }
  }
  async function latest(board) {                             /* the newest for this board, signed by us; null: there is none yet */
    const r = await get('latest-' + board + '.json'); if (!r) return null; let j; try { j = JSON.parse(new TextDecoder().decode(r)); } catch (e) { throw new Stop('file', 'its notes are not readable'); }
    if (j.board !== board || !/^\d+\.\d+\.\d+$/.test(j.version) || !['-', '-v'].some(s => j.file === 'jonemo-' + board + s + j.version + '.bin') || !/^[0-9a-f]{64}$/.test(j.sha256)) throw new Stop('file', 'its notes are not as they should be');
    if (!/^[0-9a-f]{128}$/.test(j.sig || '')) throw new Stop('wait', j.version); let key; try { key = await crypto.subtle.importKey('raw', bytes(KEY), { name: 'Ed25519' }, false, ['verify']); } catch (e) { throw new Stop('browser_old', e.message); }
    const text = 'Jonemo software\n' + board + '\n' + j.version + '\n' + j.sha256 + '\n';
    if (!await crypto.subtle.verify({ name: 'Ed25519' }, key, bytes(j.sig), new TextEncoder().encode(text))) throw new Stop('file', 'its signature is not ours'); on.log(j.version + ' for the ' + board + ' one, signed by us'); return j;
  }
  async function file(board, j, given) {                    /* given: its bytes, out of a file that somebody picked; looked at just like one that was fetched */
    const u = given || await get(j.file, (got, all) => { now.facts.bytes = got; now.facts.all = all; tell('fetch', all ? got / all : got / (got + 1500000)); }); if (!u) throw new Stop('net', 'GitHub: 404'); const sum = hex(await crypto.subtle.digest('SHA-256', u)); if (sum !== j.sha256) throw new Stop('file', 'it did not arrive whole');
    const t = table(u.subarray(0x8000, 0x8C00)), main = (t.find(p => p.type === 0 && p.sub === 16) || { at: 0x10000 }).at, d = u.length > main + 0x100 && described(u.subarray(main + 32)), id = at => u[at] === 0xE9 ? u[at + 12] | u[at + 13] << 8 : -1;
    if (!d || !APPS.includes(d.name) || d.version !== j.version || id(0) !== BOARDS[board].id || t.some(p => p.type === 0 && id(p.at) !== BOARDS[board].id && (p.at === main || board === 'small'))) throw new Stop('file', 'it is not ' + j.version + ' for this board'); const s = settings(t); if (!s.length || s.some(at => at < u.length)) throw new Stop('file', 'it would reach the settings');
    on.log('SHA-256 ' + sum); return { u, settings: s };
  }
  /* The board made to listen. Its own USB has no speed to choose, so the port is never closed and opened again for one */
  async function connect(port) {
    const line = open = new (Line(on.Transport))(port, false); let lines = 0, loader; const say = t => { on.log(t); if (now.step === 'connect') tell('connect', ++lines / 14); };
    loader = new on.ESPLoader({ transport: line, baudrate: 115200, serialOptions: { bufferSize: 16384 }, debugLogging: false, terminal: { clean() {}, write: say, writeLine: say } });
    try { await within(limits.connect, 'Connecting', loader.main()); return { line, loader }; } catch (e) { on.log('Connecting: ' + (e.message || e)); await let_go({ line }); throw new Stop(/lost|gone/i.test(e.message) ? 'lost' : /open|NetworkError|in use|InvalidState/i.test(e.name + ' ' + e.message) && !/connect/i.test(e.message) ? 'inuse' : 'boot', e.message); }
  }
  async function let_go(c) { open = null; c.line.over = true; await c.line.disconnect(); }
  /* Out of listening and into its software. The library only lets go of the reset line without ever pressing it; and one started with BOOT held stays listening until its watchdog, or the plug, restarts it. true: it said that it starts */
  async function restart(c) {
    const { line, loader } = c, said = () => { const t = new TextDecoder().decode(line.peek() || new Uint8Array(0)); return /waiting for download|DOWNLOAD/.test(t) ? 'listens' : /FLASH_BOOT|entry 0x/.test(t) ? 'starts' : ''; };
    try {
      line.flushInput(); await line.setDTR(false); await line.setRTS(true); await wait(150); await line.setRTS(false); for (let i = 0; i < 15 && !said(); i++) await wait(100); if (said() === 'starts') return true; on.log(said() ? 'It still listens: restarting it with its watchdog' : 'It says nothing');
      let there = null; for (let i = 0; i < 4 && !there; i++) { line.flushInput(); there = await loader.sync().catch(() => null); } if (!there) return said() === 'starts'; const dog = c.board && BOARDS[c.board].dog; if (!dog) return false; await line.drainInput();
      await loader.writeReg(dog[2], 0x50D83AA1); await loader.writeReg(dog[1], 2000); await loader.writeReg(dog[0], 0xD0000102 | 0); await loader.writeReg(dog[2], 0); await wait(600); return /starts/.test(said());
    } catch (e) { on.log('Restart: ' + e.message); return false; }
  }
  /* Its software's own first words name its version (main/main.c). true: it said the new one, and didn't fall over right after */
  async function runs(line, version) {
    const heard = () => new TextDecoder().decode(line.peek() || new Uint8Array(0)).split('firmware v' + version).slice(1).join(''), said = () => /^[^\d.]/.test(heard()); for (const till = Date.now() + limits.runs; !said();) { if (Date.now() > till) return false; await wait(50); }
    await wait(limits.calm); return !/Guru Meditation|abort\(\)|rst:0x/.test(heard());
  }
  const end = async (c, version) => { if (!c || c.ended) return true; c.ended = true; const ok = await within(9000, 'Restart', restart(c)).catch(() => false); c.runs = !!version && ok && await runs(c.line, version).catch(() => false); await let_go(c); return ok; };
  /* how: 'install' (pressed), 'again' (pressed on a board that has the newest), 'self' (a board that this page may talk to was plugged in) */
  async function run(port, how, want, given) {              /* want: a board that was chosen on the page; without one it is the puck that has this chip. given: a version that somebody picked as a file, { board, version, sha256, u }: older or not, that one goes on and no other */
    if (busy) return; busy = true; let wrote = false, board = null, c = null; now = { since: Date.now(), facts: { how, given: !!given } }; const gone = () => port.connected === false;
    const over = async (state, f = {}) => { const starts = await end(c, state === 'done' && f.version); if (state === 'done') { if (c.runs) { on.log('It runs ' + f.version); try { if (on.installed && !BOARDS[board].pick) on.installed(board, f.version); } catch (e) {} } else on.log('Not counted: it didn\u2019t say that it runs ' + f.version); } on.show(state, { board, how, given: !!given, ...f, starts }); };
    try {
      tell('connect', 0, 'reading'); let at;
      for (let go = 1; ; go++) {                            /* what runs on it, with one more try from the start */
        try {
          c = await connect(port); const chip = c.loader.chip.CHIP_NAME, fits = Object.keys(BOARDS).filter(b => BOARDS[b].chip === chip); board = want && fits.includes(want) ? want : fits.find(b => !BOARDS[b].pick); if (!board || want && board !== want || c.loader.secureDownloadMode) throw new Stop('other', chip); c.board = board;
          at = await within(limits.read, 'Reading', (async () => {
            tell('read'); const mac = await c.loader.chip.readMac(c.loader), size = parseInt(await c.loader.detectFlashSize()) || 0, kept = on.store.get(mac); if (!want && fits.includes(kept)) board = c.board = kept;   /* this browser put another board's software on this very one */
            if (size < BOARDS[board].flash) throw new Stop('other', chip + ', ' + size + ' MB'); return { mac, fits, ...await running(c.loader, p => tell('read', p)) }; })()); break;
        } catch (e) { if (c) { on.log('Stopped at "' + STEPS[now.step] + '": ' + (e.more || e.message)); if (!(e instanceof Stop)) await let_go(c); } if (go > 1 || gone() || e instanceof Stop && e.why !== 'boot') throw e; on.log('Once more, from the start'); now.step = ''; c = null; await wait(700); }
      }
      /* It runs our software, laid out as another board's is: not this one's, whatever the chip says. Somebody has to choose it */
      if (at.app && !want && on.store.get(at.mac) !== board && BOARDS[board].settings && !at.settings.includes(BOARDS[board].settings) && at.fits.some(b => at.settings.includes(BOARDS[b].settings))) return await over('which');
      now.facts.board = board; now.facts.has = at.app || ''; tell('look'); if (given && given.board !== board) return await over('notfor'); const j = given || await latest(board); on.log(at.app ? 'It runs ' + at.app : 'It does not run our software'); if (!j) return await over('none');
      if (at.app && !given && how !== 'again' && !newer(j.version, at.app) && (!BOARDS[board].pick || on.store.get(at.mac) === board)) { on.store.set(at.mac, board, at.app); return await over('latest', { version: at.app }); }   /* a chosen board: only one that this browser itself put it on is known to have it */
      if ((!at.app || BOARDS[board].pick) && on.store.get(at.mac) !== board && !await on.ask(board)) return await over('notit');   /* a chosen board is always asked about once: another board's software would leave it dark */
      now.facts.version = j.version; if (!given) tell('fetch', 0, 'loading'); const f = await file(board, j, given && given.u); if (at.app && at.settings.some(s => s < f.u.length)) return await over('older', { more: at.app });
      for (let go = 1; ; go++) {
        try {
          wrote = true; tell('write', 0, 'writing'); let moved = Date.now(), dog; const still = new Promise((_, no) => { dog = setInterval(() => { if (Date.now() - moved > limits.write) no(new Slow('Writing: nothing moved for ' + limits.write / 1000 + ' s')); }, 250); }), work = c.loader.writeFlash({ fileArray: [{ data: f.u, address: 0 }], flashMode: 'keep', flashFreq: 'keep', flashSize: 'keep', eraseAll: false, compress: true, calculateMD5Hash: md5, reportProgress: (i, done, all) => { moved = Date.now(); if (all && done >= all) tell('check'); else tell('write', all ? done / all : 0); } }); work.catch(() => {});
          try { await Promise.race([work, still]); } finally { clearInterval(dog); } break;
        } catch (e) { on.log('Stopped at "' + STEPS[now.step] + '": ' + e.message); await let_go(c); if (go > 1 || gone()) throw e; on.log('Once more, from the start'); await wait(700); now.part = 0; now.step = ''; c = await connect(port); c.board = board; if (c.loader.chip.CHIP_NAME !== BOARDS[board].chip) throw new Stop('partway', 'another board'); }
      }
      wrote = false; on.store.set(at.mac, board, j.version); tell('start'); await over('done', { version: j.version });
    } catch (e) { const why = wrote ? 'partway' : e instanceof Stop ? e.why : 'lost'; on.log('Ended (' + why + '): ' + (e.more || e.message)); await over(why, { more: e.more || e.message }); }
    finally { quiet = Date.now() + 12000; busy = false; }   /* its restart shows up as a board that was plugged in: not this one again */
  }
  /* the page is being closed: whatever it was at, he starts again. No time to wait for an answer */
  const release = () => { if (!busy || !open) return; try { const d = open.device; d.setSignals({ dataTerminalReady: false, requestToSend: true }); d.setSignals({ dataTerminalReady: false, requestToSend: false }); } catch (e) {} };
  return { run, release, busy: () => busy, calm: () => busy || Date.now() < quiet };
}
