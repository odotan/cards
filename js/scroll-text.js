/* scroll-text.js: a text of more rows than there is room for, as a scroll that turns: the row in the middle faces the reader, those over and under it lean away, smaller and paler, until they are gone. Every row is as wide as the others, by a
   little more room between its letters and words alike, but on a page that only explains; the last row of a line that ends there, and one that would need too much, stay as they are. The text itself never changes. Jonemo has the same in main/scroll_text.c; the numbers are
   shared/styles.js scroll_text.
   SCROLL_TEXT.at(d, step, half)  a row that is d rows from the middle: { y, s, opa }, or null where it is out of sight
   SCROLL_TEXT.wide(mid, step)    how wide the rows of a page that is only read may be: the one in the middle, at mid, goes nearly to the glass's edge
   SCROLL_TEXT.reader(RO)         a text that is only read, its parts an empty row apart: draw(x, parts, box) once a frame; RO: one area of js/circle-scroll.js, which a finger, the wheel and the bottom arc turn. y, what is beyond, max: RO's.
   SCROLL_TEXT.field(el, api)     draws what is typed in the textarea el this way, in its place: the field itself stays, unseen, for the keyboard, the clipboard and screen readers. draw(x, box) once a frame. Plain script, no library. */
window.SCROLL_TEXT = (() => {
  'use strict';
  const S = window.SHARED_STYLES.scroll_text, T = window.SHARED_STYLES.typing, clamp = (a, v, b) => Math.max(a, Math.min(b, v));
  function at(d, step, half) {
    const R = half * S.round, a = d * step / R; if (Math.abs(a) >= 1.5) return null; const c = Math.cos(a), y = R * Math.sin(a); if (Math.abs(y) > half) return null;
    const opa = c ** S.fade * (R > half ? Math.min(1, (half - Math.abs(y)) / (step / 2)) : 1); return opa > .02 ? { y, s: 1 - S.shrink * (1 - c), opa } : null;
  }
  const JOINED = /[\u0590-\u109f\u1780-\u18af\ufb1d-\ufefc]/, WIDE = /[\u2e80-\u9fff\uac00-\ud7af\uff00-\uffef]/;   // letters that join, or run from right to left, can't be set one by one: such a text stays as the field shows it. Others have no spaces, and a row may end behind any of them
  const letters = t => window.Intl && Intl.Segmenter ? [...new Intl.Segmenter().segment(t)].map(q => q.segment) : [...t], air = c => c === ' ' || c === '\n';
  function rows(x, t, w, kept) {                 // kept: every letter keeps its own room. Each takes what goes in, so that nothing over the one that is typed ever moves
    const L = letters(t), at = [0], out = []; for (const c of L) at.push(at[at.length - 1] + c.length); let from = 0, gap = 0;
    for (let i = 0; i < L.length; i++) {
      if (air(L[i])) { gap = i + 1; if (L[i] === ' ') continue; } else { if (WIDE.test(L[i])) gap = Math.max(gap, i); if (x.measureText(t.slice(at[from], at[i + 1])).width <= w || i === from) continue; }
      const to = gap > from ? gap : i; out.push([from, to]); from = to; if (L[i] === '\n') continue; i = from - 1; gap = from;
    }
    out.push([from, L.length]); return out.map(([a, b], r) => {
      const last = r === out.length - 1; let end = b; if (!last) while (end > a && air(L[end - 1])) end--; const s = t.slice(at[a], at[end]), own = L.slice(a, end), n = own.slice(0, -1).reduce((q, c) => q + (c === ' ' ? S.space : 1), 0), wide = x.measureText(s).width, ends = last || L.slice(end, b).includes('\n');
      const px = parseFloat(/([\d.]+)px/.exec(x.font)[1]), each = n ? (w - wide) / n : 0, e = !ends && each > 0 && each <= S.most * px && !kept ? each : 0; let more = 0; const x0 = out.length < 2 || kept ? -wide / 2 : -w / 2;
      const pos = own.map((c, i) => { const v = x0 + x.measureText(s.slice(0, at[a + i] - at[a])).width + more; more += e * (c === ' ' ? S.space : 1); return v; }); pos.push(x0 + wide + (end > a ? more - e * (own[own.length - 1] === ' ' ? S.space : 1) : 0)); return { from: at[a], to: at[b], n: own, at: at.slice(a, end + 1), x: pos };
    });
  }
  function field(el, api) {
    const q = { key: '', rows: [], roll: 0, to: 0, top: 0, sel: '', t0: 0, box: null, held: null };
    const can = () => !!el.value && !JOINED.test(el.value), rowOf = i => { let r = q.rows.length - 1; while (r && q.rows[r].from > i) r--; return r; }, most = () => el.scrollHeight - el.clientHeight, xOf = (l, i) => { let k = l.at.findIndex(v => v >= i); if (k < 0) k = l.at.length - 1; return l.x[k]; };
    const scrolls = () => { const m = most(); if (q.rows.length > 1 && m > 0) { el.scrollTop = q.roll / (q.rows.length - 1) * m; q.top = el.scrollTop; } };
    function letter(e) {                                      // the one a finger or the pointer stands in front of
      const b = el.getBoundingClientRect(), B = q.box; if (!B || !can()) return -1; const u = (e.clientX - b.left) / b.width * B.w - B.w / 2, v = (e.clientY - b.top) / b.height * B.h - B.h / 2; let got = null;
      q.rows.forEach((l, r) => { const p = at(r - q.roll, B.step, B.h / 2); if (p && (!got || Math.abs(v - p.y) < Math.abs(v - got.y))) got = { l, y: p.y, s: p.s }; }); if (!got) return -1;
      const l = got.l, X = u / got.s; for (let i = 0; i < l.n.length; i++) if (X < (l.x[i] + l.x[i + 1]) / 2) return l.at[i]; return l.at[l.n.length];
    }
    const word = i => { const t = el.value; let a = i, b = i; while (a && /[\p{L}\p{N}\u2019']/u.test(t[a - 1])) a--; while (b < t.length && /[\p{L}\p{N}\u2019']/u.test(t[b])) b++; return [a, b]; };
    el.addEventListener('mousedown', e => { if (q.touch || e.button || !can()) return; const i = letter(e); if (i < 0) return; e.preventDefault(); el.focus({ preventScroll: true }); if (e.detail === 2) { el.setSelectionRange(...word(i)); return; } if (e.detail > 2) { el.select(); return; } el.setSelectionRange(i, i); q.held = i; });
    addEventListener('mousemove', e => { if (q.held === null) return; const i = letter(e); if (i >= 0) el.setSelectionRange(Math.min(i, q.held), Math.max(i, q.held), i < q.held ? 'backward' : 'forward'); }); addEventListener('mouseup', () => { q.held = null; });
    el.addEventListener('pointerdown', e => { q.touch = e.pointerType !== 'mouse'; });
    el.addEventListener('click', e => { if (!q.touch || !can()) return; const i = letter(e); if (i >= 0) { el.setSelectionRange(i, i); q.sel = ''; } });   // after a touch the field has put its caret by its own rows
    return {
      // box: cx, the middle; y: the top; w, h: how large; px, font; ink, paper
      draw(x, box) {
        const on = can(), B = q.box = { ...box, step: parseFloat(getComputedStyle(el).lineHeight) }; el.classList.toggle('cz_turns', on); el.style.padding = on || !el.value ? Math.max(0, (B.h - (on ? 1 : 2) * B.step) / 2) + 'px 0' : ''; if (!on) { q.key = ''; return; }
        x.save(); x.font = B.font; x.textAlign = 'left'; x.textBaseline = 'middle'; const key = el.value + '\n' + B.w.toFixed(1) + B.font + (document.fonts ? document.fonts.status : ''), fresh = !q.key; if (key !== q.key) { q.key = key; q.rows = rows(x, el.value, B.w); }
        el.style.textAlign = q.rows.length > 1 ? 'left' : ''; const a = el.selectionStart, b = el.selectionEnd, sel = a + ' ' + b + ' ' + el.value.length, far = q.rows.length - 1, dt = Math.min(.05, api.dt());
        if (sel !== q.sel) { q.sel = sel; q.t0 = performance.now(); q.to = rowOf(el.selectionDirection === 'backward' ? a : b); q.away = false; } else if (Math.abs(el.scrollTop - q.top) > 1.5) { q.away = true; q.top = el.scrollTop; q.roll = clamp(0, q.top / Math.max(1, most()), 1) * far; }
        if (!q.away) { const d = q.to - q.roll; q.roll = clamp(0, fresh || api.calm() || Math.abs(d) < .01 ? q.to : q.roll + d * (1 - Math.exp(-S.glide * dt)), far); scrolls(); }
        const G = x.globalAlpha, blink = document.activeElement === el && a === b && (performance.now() - q.t0) % (2 * T.blink_ms) < T.blink_ms; x.translate(B.cx, B.y + B.h / 2);
        q.rows.forEach((l, r) => {
          const p = at(r - q.roll, B.step, B.h / 2); if (!p) return; x.save(); x.translate(0, p.y); x.scale(p.s, p.s); x.globalAlpha = G * p.opa; x.fillStyle = B.ink; const last = r === far, u = Math.max(a, l.from), v = Math.min(b, l.to), P = T.picked;
          if (v > u) { const t = el.value, L = u > l.from && !air(t[u - 1]) ? 0 : P[0], X = xOf(l, u) - L, w = xOf(l, v) + (v < l.to && !air(t[v]) ? 0 : P[0]) - X; x.beginPath(); x.roundRect(X, -B.step * .45, w, B.step * .9, P[2]); x.fill(); }
          l.n.forEach((c, i) => { if (air(c)) return; const mine = l.at[i] >= u && l.at[i] < v; if (mine) { x.fillStyle = B.paper; x.globalAlpha = G; } x.fillText(c, l.x[i], 0); if (mine) { x.fillStyle = B.ink; x.globalAlpha = G * p.opa; } });
          if (blink && a >= l.from && (a < l.to || last)) x.fillRect(xOf(l, a) - 1, -B.px * .62, 2, B.px * 1.24); x.restore();
        }); x.restore();
      },
    };
  }
  function reader(RO) {
    let key = '', all = [];
    const plain = (x, t, w) => { const out = []; let l = ''; for (const c of t.split(' ')) { const m = l ? l + ' ' + c : c; if (l && x.measureText(m).width > w) { out.push({ s: l }); l = c; } else l = m; } out.push({ s: l }); return out; };   // letters that join can't be set apart: whole rows in the middle
    return {
      draw(x, parts, B) {                                     // B: cx, top, low, w, step, font, ink
        x.save(); x.font = B.font; x.textBaseline = 'middle'; const k = parts.join('\n') + B.w.toFixed(1) + B.font + (document.fonts ? document.fonts.status : ''); if (k !== key) { key = k; all = []; for (const t of parts) { if (all.length) all.push(null); all.push(...(JOINED.test(t) ? plain(x, t, B.w) : rows(x, t, B.w, true))); } }
        const half = (B.low - B.top) / 2, mid = (B.top + B.low) / 2, clear = Math.acos(S.clear) * half * S.round / B.step, far = all.length - 1, m = Math.max(0, far - 2 * clear), y = B.top - RO.lay(B.cx, B.top, B.low, B.low - B.top + m * B.step), from = m ? clear : far / 2, G = x.globalAlpha; x.fillStyle = B.ink; x.translate(B.cx, mid);
        all.forEach((l, i) => { const p = l && at(i - from - y / B.step, B.step, half); if (!p) return; x.save(); x.translate(0, p.y); x.scale(p.s, p.s); x.globalAlpha = G * p.opa; if (l.s !== undefined) { x.textAlign = 'center'; x.fillText(l.s, 0, 0); } else { x.textAlign = 'left'; l.n.forEach((c, j) => { if (!air(c)) x.fillText(c, l.x[j], 0); }); } x.restore(); }); x.restore();
      },
    };
  }
  const wide = (mid, step) => 2 * Math.sqrt(S.read.rim ** 2 - (Math.abs(mid) + step / 2) ** 2);   // px of the 360 glass
  return { at, field, reader, wide };
})();
