/* mp4.js: H.264 pictures from the browser's own encoder, as an MP4 file that a phone plays (task 33). One picture track, no sound, the index first, so that it plays while it still loads.
   Written here from the format's own parts (ISO 14496-12 and 14496-15), no library. MP4({ width, height, config }): config is the encoder's own avcC. add(chunk) takes an EncodedVideoChunk
   as it comes, file() gives the whole as a Uint8Array. Times are microseconds going in and 1/90000 seconds inside. */
window.MP4 = o => {
  'use strict';
  const RATE = 90000, list = [];
  const n32 = v => [v >>> 24 & 255, v >>> 16 & 255, v >>> 8 & 255, v & 255], n16 = v => [v >>> 8 & 255, v & 255], text = t => [...t].map(c => c.charCodeAt(0)), zeros = n => Array(n).fill(0);
  function join(parts) { const all = parts.map(p => p instanceof Uint8Array ? p : Uint8Array.from(p)), out = new Uint8Array(all.reduce((s, p) => s + p.length, 0)); let at = 0; for (const p of all) { out.set(p, at); at += p.length; } return out; }
  const box = (name, ...parts) => { const b = join(parts); return join([n32(b.length + 8), text(name), b]); }, full = (name, version, flags, ...parts) => box(name, [version], n32(flags).slice(1), ...parts);
  const table = rows => join([n32(rows.length), rows.flatMap(r => r.flatMap(n32))]);
  const same = v => v.reduce((rows, q) => { const l = rows[rows.length - 1]; if (l && l[1] === q) l[0]++; else rows.push([1, q]); return rows; }, []);   // runs of one value: how many, which
  const MATRIX = [1, 0, 0, 0, 1, 0, 0, 0, 16384].flatMap((v, i) => n32(i === 0 || i === 4 ? 65536 : v === 16384 ? 0x40000000 : 0));
  return {
    get length() { return list.length; }, get bytes() { return list.reduce((s, q) => s + q.data.length, 0); },
    add(c) { const data = new Uint8Array(c.byteLength); c.copyTo(data); list.push({ data, at: Math.round(c.timestamp * RATE / 1e6), key: c.type === 'key' }); },
    file() {
      if (!list.length) throw new Error('empty'); const when = list.map(q => q.at).sort((a, b) => a - b), first = when[0], steps = when.map((t, i) => i + 1 < when.length ? Math.max(1, when[i + 1] - t) : i ? Math.max(1, t - when[i - 1]) : RATE / 30);
      let t = 0; const starts = steps.map(s => { const was = t; t += s; return was; }), length = t, late = list.map((q, i) => q.at - first - starts[i]), shuffled = late.some(v => v !== 0), low = shuffled ? -Math.min(0, ...late) : 0;   // some encoders hand the pictures over in another order than they are shown: each then says how much later it is shown
      const ms = Math.round(length / RATE * 1000), W = o.width, H = o.height;
      const avc1 = box('avc1', zeros(6), n16(1), zeros(16), n16(W), n16(H), n32(0x480000), n32(0x480000), n32(0), n16(1), zeros(32), n16(24), n16(65535), box('avcC', o.config), box('colr', text('nclx'), n16(1), n16(1), n16(1), [o.whole ? 128 : 0]));
      const head = place => box('moov',
        full('mvhd', 0, 0, n32(0), n32(0), n32(1000), n32(ms), n32(65536), n16(256), zeros(10), MATRIX, zeros(24), n32(2)),
        box('trak', full('tkhd', 0, 3, n32(0), n32(0), n32(1), n32(0), n32(ms), zeros(8), n16(0), n16(0), n16(0), n16(0), MATRIX, n32(W * 65536), n32(H * 65536)),
          ...(low ? [box('edts', full('elst', 0, 0, table([[ms, low, 65536]])))] : []),
          box('mdia', full('mdhd', 0, 0, n32(0), n32(0), n32(RATE), n32(length), n16(0x55c4), n16(0)), full('hdlr', 0, 0, n32(0), text('vide'), zeros(12), text('Jonemo'), [0]),
            box('minf', full('vmhd', 0, 1, zeros(8)), box('dinf', full('dref', 0, 0, n32(1), full('url ', 0, 1))),
              box('stbl', full('stsd', 0, 0, n32(1), avc1), full('stts', 0, 0, table(same(steps))), ...(shuffled ? [full('ctts', 0, 0, table(same(late.map(v => v + low))))] : []), full('stss', 0, 0, table(list.flatMap((q, i) => q.key ? [[i + 1]] : []))),
                full('stsc', 0, 0, table([[1, list.length, 1]])), full('stsz', 0, 0, n32(0), table(list.map(q => [q.data.length]))), full('stco', 0, 0, table([[place]])))))));
      const top = box('ftyp', text('isom'), n32(512), text('isomiso2avc1mp41')), place = top.length + head(0).length + 8, body = list.reduce((s, q) => s + q.data.length, 0);
      return join([top, head(place), n32(body + 8), text('mdat'), ...list.map(q => q.data)]);
    },
  };
};
