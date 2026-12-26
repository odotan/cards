/* circle-rows.js: how every text of more than one row is broken (v1.1.446, Ofir 2026-12-26 11:53: "whenever there are rows of text, they should be wrapped so that they approximately have the same length.
   And they should never wrap close to the edges where the shading and lighting for the rounded edges of the puck is"). One rule for all of them, in the web app and on the puck (main/rows.c):
   a row is no wider than the round screen is at its height, less its rounded edge; as few rows as go in, broken where their lengths come out most alike. Numbers: shared/styles.js rows.
   CIRCLE_ROWS.fit(width of each word, width of a space, { y, lh, R, high, most }): how many words go on each row. y: the middle of the first row from the middle of the screen, down being more;
   lh: from one row to the next; high: half the height of a letter; most: no row is wider than this. CIRCLE_ROWS.half(y, high, R): half the room at that height. */
window.CIRCLE_ROWS = (() => {
  const S = window.SHARED_STYLES.rows, half = (y, high, R) => { const h = Math.abs(y) + high, r = S.edge * R; return h >= r ? 0 : Math.sqrt(r * r - h * h); };
  function fit(w, space, { y, lh, R, high, most = Infinity }) {
    const n = w.length, sum = [0]; for (const v of w) sum.push(sum[sum.length - 1] + v); const wide = (a, b) => sum[b] - sum[a] + (b - a - 1) * space; let best = null;   // the words a to b - 1 on one row
    for (let rows = 1; rows <= n && rows <= 24; rows++) {
      const room = i => Math.min(most, 2 * half(y + i * lh, high, R)), mean = wide(0, n) / rows, cost = [Array(n + 1).fill(Infinity)], from = []; cost[0][0] = 0;
      for (let i = 0; i < rows; i++) { const c = Array(n + 1).fill(Infinity), f = Array(n + 1).fill(-1), r = room(i); for (let b = i + 1; b <= n; b++) for (let a = b - 1; a >= i; a--) { const l = wide(a, b); if (l > r && !(b - a === 1 && rows === n)) break; const v = cost[i][a] + (l - mean) * (l - mean); if (v < c[b]) { c[b] = v; f[b] = a; } } cost.push(c); from.push(f); }
      if (cost[rows][n] === Infinity) continue; const out = []; let b = n, lo = Infinity, hi = 0; for (let i = rows - 1; i >= 0; i--) { const a = from[i][b], l = wide(a, b); lo = Math.min(lo, l); hi = Math.max(hi, l); out.unshift(b - a); b = a; }
      const uneven = 1 - lo / hi; if (!best || uneven < best.uneven - .08) best = { out, uneven, rows }; if (best.uneven <= S.even || rows >= best.rows + S.more) break;   // a row more only where it makes them clearly more alike
    }
    return best ? best.out : w.map(() => 1);
  }
  // the same for a text, with the font that x has now
  function of(x, text, o) { const w = String(text).trim().split(/\s+/).filter(Boolean); if (!w.length) return []; let n = 0; return fit(w.map(t => x.measureText(t).width), x.measureText(' ').width, o).map(c => w.slice(n, n += c).join(' ')); }
  return { fit, of, half };
})();
