/* circle-place.js: the bar under the round screen that moves it lower or higher in the window, on the web only (Ofir 2026-12-28 07:55: "right now it's like the circle is in the center of the
   screen vertically, and then it's kind of hard to reach with your fingers... a slider below the puck that I can just swipe on to get the puck to be lower or higher"). The circle goes with the
   finger, and stays where it is let go; a tap takes it all the way down, and the next one back to the middle. While it moves, the page is only shown in another place; once it stands still,
   js/circle.js lays it out there (moved). The sizes are shared/styles.js place, where it stands shared/settings.js view_down. js/circle.js calls window.CIRCLE_PLACE(api) once */
window.CIRCLE_PLACE = api => {
  'use strict';
  const P = window.SHARED_STYLES.place, cl = (v, a, b) => Math.max(a, Math.min(b, v)), px = v => v + 'px';
  let root, hit, bar, held = null, slide = null, by = 0, much = 0;   // by: how far it is moved now from where it is laid out; much: how much of the bar shows
  const safe = side => root ? parseFloat(getComputedStyle(hit)['padding' + side]) || 0 : 0;   // what the phone keeps for itself at the top and the bottom
  const gap = () => (api.high() - api.circle()) / 2, down = () => Math.max(0, gap() - safe('Bottom') - P.under_px - P.bar_px[1] - P.edge_px), up = () => Math.max(0, gap() - safe('Top') - P.edge_px);
  const off = () => { const v = cl(api.get(), -100, 100) / 100; return Math.round(v * (v > 0 ? down() : up())); }, partOf = o => o > 0 ? Math.round(100 * o / (down() || 1)) : -Math.round(-100 * o / (up() || 1));
  function show(d) { by = d; if (d) root.style.setProperty('--cz_by', px(d)); else root.style.removeProperty('--cz_by'); root.classList.toggle('cz_moving', !!d); }
  function rest(at) { const was = off(), v = partOf(at); show(0); api.set(v); if (off() !== was) api.moved(); hit.setAttribute('aria-valuenow', v); place(); }   // here it stays
  function go(to) { if (api.calm()) { rest(to); return; } const o = off(); slide = { from: o + by, to, t: 0 }; }
  function place() {   // under the circle, where that is laid out
    if (!hit) return; const [w, h] = P.bar_px, [W, H] = P.tap_px, y = api.high() / 2 + off() + api.circle() / 2 + P.under_px, [ink] = api.colors();
    hit.style.left = px(api.wide() / 2 - W / 2); hit.style.top = px(y + h / 2 - H / 2); hit.style.width = px(W); hit.style.height = px(H); bar.style.width = px(w); bar.style.height = px(h); bar.style.borderRadius = px(h / 2); bar.style.background = ink; hit.dataset.none = down() < 12 ? '1' : '';
  }
  function make(r) {
    root = r; hit = document.createElement('div'); hit.id = 'cz_place'; hit.tabIndex = 0; hit.setAttribute('role', 'slider'); hit.setAttribute('aria-label', 'Where the circle stands'); hit.setAttribute('aria-orientation', 'vertical'); hit.setAttribute('aria-valuemin', -100); hit.setAttribute('aria-valuemax', 100); hit.setAttribute('aria-valuenow', api.get());
    bar = document.createElement('div'); hit.append(bar); root.append(hit);
    hit.addEventListener('pointerdown', e => { if (!api.ready() || held) return; e.preventDefault(); e.stopPropagation(); try { hit.setPointerCapture(e.pointerId); } catch (er) {} slide = null; held = { id: e.pointerId, y: e.clientY, from: off() + by, t: performance.now(), far: 0 }; });
    hit.addEventListener('pointermove', e => { if (!held || e.pointerId !== held.id) return; const d = e.clientY - held.y; held.far = Math.max(held.far, Math.abs(d)); if (held.far > 4) show(cl(held.from + d, -up(), down()) - off()); api.awake(); });
    for (const t of ['pointerup', 'pointercancel']) hit.addEventListener(t, e => {
      if (!held || e.pointerId !== held.id) return; const q = held; held = null; const at = off() + by; if (q.far > 4) { rest(at); return; } if (t === 'pointercancel') return; go(at > down() * .9 ? 0 : down());   // a tap
    });
    hit.addEventListener('keydown', e => { const d = { ArrowDown: 10, ArrowUp: -10, End: 200, Home: -200 }[e.key]; if (!d) return; e.preventDefault(); e.stopPropagation(); const o = off(), v = cl(partOf(o) + d, -100, 100); api.set(v); if (off() !== o) api.moved(); hit.setAttribute('aria-valuenow', v); place(); });
  }
  function step(raw) {   // once a frame
    if (!hit) return; if (slide) { slide.t = Math.min(1, slide.t + raw * 1000 / P.move_ms); const e = 1 - Math.pow(1 - slide.t, 3); show(slide.from + (slide.to - slide.from) * e - off()); if (slide.t >= 1) { const to = slide.to; slide = null; rest(to); } }
    const there = !hit.dataset.none && (held || slide || api.ready()), want = !there ? 0 : held || slide ? 1 : P.quiet; much += (want - much) * Math.min(1, raw * 10); if (Math.abs(want - much) < .01) much = want; const o = much.toFixed(2); if (bar.style.opacity !== o) bar.style.opacity = o; hit.style.pointerEvents = there ? '' : 'none';
  }
  return { make, off, place, step, get busy() { return !!(held || slide); } };
};
