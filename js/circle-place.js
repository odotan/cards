/* circle-place.js: the bar under the round screen that moves it lower or higher in the window, on the web only. The circle goes with the
   finger, and stays where it is let go, until the page is loaded again: then it is in the middle. A tap takes it all the way down, and the next one back to the middle. While it moves, the page is only shown in another place; once it stands still,
   js/circle.js lays it out there (moved). The sizes are shared/styles.js place; how far it can go is shared/settings.js view_down. js/circle.js calls window.CIRCLE_PLACE(api) once */
/* The bar lies on the floor of the room (js/circle-room.js), a little in front of the circle, and never touches it. It also brings the circle in: it falls from above the window onto the floor, bounces a few times, each time lower, and lies still.
   Once it lies still, and the opening is over, the bar moves a little down and up by itself, and the circle goes with it by less: so one sees that the bar moves the circle (place.nudge).
   The bar is not there all the time: a few seconds after it was last used it fades away (place.show_s, fade), and a touch in the room under the circle brings it back. A touch on the circle neither shows nor hides it */
window.CIRCLE_PLACE = api => {
  'use strict';
  const P = window.SHARED_STYLES.place, cl = (v, a, b) => Math.max(a, Math.min(b, v)), px = v => v + 'px';
  let root, hit, bar, room = null, held = null, slide = null, fall = null, nudge = null, by = 0, much = 0, lit = 0;   // by: how far it is moved now from where it is laid out; much: how much of the bar shows; lit: for how many seconds more it shows with nobody on it
  const safe = side => root ? parseFloat(getComputedStyle(hit)['padding' + side]) || 0 : 0;   // what the phone keeps for itself at the top and the bottom
  const gap = () => (api.high() - api.circle()) / 2, down = () => Math.max(0, gap() - safe('Bottom') - P.under_px - P.foot_px), up = () => Math.max(0, gap() - safe('Top') - P.edge_px);
  const off = () => { const v = cl(api.get(), -100, 100) / 100; return Math.round(v * (v > 0 ? down() : up())); }, partOf = o => o > 0 ? Math.round(100 * o / (down() || 1)) : -Math.round(-100 * o / (up() || 1));
  /* jonemo.com/?bar=1: what the bar measures and what each touch on it reports, written in the window's corner, for a phone whose browser can't be looked into from outside */
  const SEEN = /[?&]bar=1(&|$)/.test(location.search); let seen = null, said = [], moves = 0;
  function tell(what) {
    if (!SEEN || !root) return; if (!seen) { seen = document.createElement('pre'); Object.assign(seen.style, { position: 'fixed', left: '4px', top: '4px', zIndex: 99, margin: 0, padding: '4px 6px', font: '11px/1.3 ui-monospace, Menlo, monospace', background: '#1C2840', color: '#C8D3EA', pointerEvents: 'none', whiteSpace: 'pre' }); root.append(seen); }
    if (what) said = [...said, what].slice(-7); const v = window.visualViewport;
    seen.textContent = `window ${innerWidth}x${innerHeight} seen ${v ? Math.round(v.height) + ' at ' + Math.round(v.offsetTop) : '-'} screen ${screen.height}\ncircle ${Math.round(api.circle())} room ${Math.round(gap())} kept ${safe('Top')}/${safe('Bottom')}\ndown ${Math.round(down())} up ${Math.round(up())} at ${off()} by ${Math.round(by)}\n` + said.join('\n');
  }
  function show(d, bar = d) { by = d; if (bar !== d) root.style.setProperty('--cz_bar', px(bar)); else root.style.removeProperty('--cz_bar'); if (d) root.style.setProperty('--cz_by', px(d)); else root.style.removeProperty('--cz_by'); root.classList.toggle('cz_moving', !!(d || bar)); paint(d, bar); }
  function paint(d = by, bar = d) { if (!room) return; const r = api.circle() / 2; room.paint({ wide: api.wide(), high: Math.ceil(api.high()), x: api.wide() / 2, ground: Math.round(api.high() / 2 + off() + r + bar), r: Math.round(r), up: Math.round(Math.max(0, bar - d)), colors: api.colors() }); }
  function rest(at) { const was = off(), v = partOf(at); show(0); api.set(v); if (off() !== was) api.moved(); hit.setAttribute('aria-valuenow', v); place(); }   // here it stays
  function go(to) { if (api.calm()) { rest(to); return; } const o = off(); slide = { from: o + by, to, t: 0 }; }
  function place() {   // under the circle, where that is laid out
    if (!hit) return; const [w, h] = P.bar_px, [W, H] = P.tap_px, y = api.high() / 2 + off() + api.circle() / 2 + P.under_px, [ink] = api.colors();
    hit.style.left = px(api.wide() / 2 - W / 2); hit.style.top = px(y - P.over_px); hit.style.width = px(W); hit.style.height = px(H); bar.style.top = px(P.over_px); bar.style.width = px(w); bar.style.height = px(h);   /* a finger that comes down a little over the bar has it too */ bar.style.borderRadius = px(h / 2); bar.style.color = ink; paint(); hit.dataset.none = down() < 12 ? '1' : '';
  }
  function make(r) {
    root = r; if (!api.framed) room = window.CIRCLE_ROOM(root); hit = document.createElement('div'); hit.id = 'cz_place'; hit.tabIndex = 0; hit.setAttribute('role', 'slider'); hit.setAttribute('aria-label', LANG(TEXT.pages.where_circle_stands)); hit.setAttribute('aria-orientation', 'vertical'); hit.setAttribute('aria-valuemin', -100); hit.setAttribute('aria-valuemax', 100); hit.setAttribute('aria-valuenow', api.get());
    bar = document.createElement('div'); hit.append(bar); root.append(hit);
    lit = P.show_s; addEventListener('pointerdown', e => { if (!hit.dataset.none && !hit.contains(e.target) && e.clientY > api.high() / 2 + off() + by + api.circle() / 2) lit = P.show_s; }, true);   // a touch in the room under the circle brings the bar back for a while
    if (SEEN) { addEventListener('pointerdown', e => tell(`touch y${Math.round(e.clientY)} on ${e.target.id || e.target.tagName}`), true); addEventListener('resize', () => tell('resize')); tell(); }
    hit.addEventListener('pointerdown', e => { moves = 0; tell(`bar down y${Math.round(e.clientY)} ${e.pointerType} ready${+!!api.ready()} held${+!!held}`); if (!api.ready() || held) return; land(); if (nudge) { nudge = null; show(0); } api.wakes(); e.preventDefault(); e.stopPropagation(); try { hit.setPointerCapture(e.pointerId); } catch (er) {} slide = null; held = { id: e.pointerId, y: e.clientY, from: off() + by, t: performance.now(), far: 0, woke: much < .2 }; });   // woke: it wasn't to be seen, so a tap only brings it back
    hit.addEventListener('touchstart', e => e.preventDefault(), { passive: false });   // a phone's browser keeps nothing of a touch on the bar for itself
    hit.addEventListener('pointermove', e => { moves++; if (!held || e.pointerId !== held.id) return; const d = e.clientY - held.y; held.far = Math.max(held.far, Math.abs(d)); if (held.far > 4) show(cl(held.from + d, -up(), down()) - off()); api.awake(); });
    for (const t of ['pointerup', 'pointercancel']) hit.addEventListener(t, e => {
      if (!held || e.pointerId !== held.id) return; const q = held; held = null; const at = off() + by; tell(`${t} far${Math.round(q.far)} moves${moves} to ${Math.round(at)}`); if (q.far > 4) { rest(at); return; } if (t === 'pointercancel' || q.woke) return; go(at > down() * .9 ? 0 : down());   // a tap
    });
    hit.addEventListener('keydown', e => { const d = { ArrowDown: 10, ArrowUp: -10, End: 200, Home: -200 }[e.key]; if (!d) return; e.preventDefault(); e.stopPropagation(); const o = off(), v = cl(partOf(o) + d, -100, 100); api.set(v); if (off() !== o) api.moved(); hit.setAttribute('aria-valuenow', v); place(); });
  }
  // in a frame on another page that frame's edge would cut him, so the same fall and bounces show as his size: from nothing up to full, never past it. Unless that page carries the frame (js/circle-framed.js):
  // it is asked first, for ask_s, and then he lies still in the frame until it says that he has landed, or for carry_s
  const shows = f => api.framed ? grown(Math.max(0, Math.min(1, 1 + f.s / f.h))) : (show(f.s, 0), squeeze(f.k));
  function grown(k) { const c = api.canvas(); c.style.scale = k < 1 ? k.toFixed(4) : ''; c.style.transformOrigin = k < 1 ? '50% ' + (api.high() / 2 + off()) + 'px' : ''; }
  /* s: how far the circle is under its place, below 0 over it; v: its speed; k: how flat it is now. It falls, and leaves the floor with back of its speed */
  function drop() { if (!root || api.calm()) return false; const h = api.high() / 2 + off() + api.circle() / 2; fall = { h, out: api.framed ? 'ask' : '', t: 0, s: -h, v: 0, k: 0, hits: 0, g: 2 * h / P.fall_s ** 2 }; shows(fall); if (api.framed) api.framed.drop(); return true; }
  function carried() { if (fall && fall.out === 'ask') { fall.out = 'away'; fall.t = 0; grown(1); } }
  function landed() { if (fall && fall.out === 'away') land(); }
  function land() { if (!fall) return; fall = null; squeeze(0); show(0); }
  function squeeze(k) { const c = api.canvas(); c.style.scale = k ? (1 + k).toFixed(4) + ' ' + (1 - k).toFixed(4) : ''; c.style.transformOrigin = k ? '50% ' + (api.high() / 2 + off() + api.circle() / 2) + 'px' : ''; }   // a ball gets a little flat where it hits
  function falls(dt) {
    const f = fall; if (f.out) { f.t += dt; if (f.t >= (f.out === 'ask' ? P.ask_s : P.carry_s)) { if (f.out === 'ask') f.out = ''; else land(); } return; }
    f.k *= Math.exp(-dt * P.round); for (let i = 0; i < 8; i++) { const h = dt / 8; f.v += f.g * h; f.s += f.v * h; if (f.s < 0) continue; f.s = 0; f.hits++; f.k = Math.max(f.k, P.flat * f.v / (f.g * P.fall_s)); f.v *= -P.back; if (-f.v < f.g * .045) { land(); if (!api.framed) nudge = { t: -P.nudge.wait_s }; return; } }
    shows(f);
  }
  function step(raw) {   // once a frame
    if (!hit) return; if (fall) falls(Math.min(.033, raw)); if (slide) { slide.t = Math.min(1, slide.t + raw * 1000 / P.move_ms); const e = 1 - Math.pow(1 - slide.t, 3); show(slide.from + (slide.to - slide.from) * e - off()); if (slide.t >= 1) { const to = slide.to; slide = null; rest(to); } }
    if (nudge && !(nudge.t <= -P.nudge.wait_s && api.opens && api.opens())) { const N = P.nudge, u = (nudge.t += raw) / N.s; if (u >= 1 || held || slide || fall) { nudge = null; if (!held && !slide && !fall) show(0); } else if (u > 0) { const k = Math.sin(u * N.times * 2 * Math.PI) * (1 - u), most = Math.min(1, down() / N.bar_px, up() / N.bar_px); show(N.circle_px * k * most, N.bar_px * k * most); } }
    const busy = !!(held || slide || fall || nudge), there = !hit.dataset.none && (busy || api.ready()); if (busy) lit = P.show_s; else if (lit > 0) lit -= raw;   // it shows while it has something to say, a little longer, and then leaves the room empty
    const want = hit.dataset.none ? 0 : held || slide || fall || nudge && nudge.t > 0 ? 1 : lit > 0 ? P.quiet : 0; much += (want - much) * Math.min(1, raw * (want ? 10 : P.fade)); if (Math.abs(want - much) < .01) much = want; const o = much.toFixed(2); if (bar.style.opacity !== o) bar.style.opacity = o; hit.style.pointerEvents = there ? '' : 'none';
  }
  return { make, off, place, step, drop, land, carried, landed, get hits() { return fall ? fall.hits : 9; }, get at() { return fall && [fall.s, 0]; }, paint: () => paint(), get room() { return room && room.canvas; }, get busy() { return !!(held || slide || fall); }, get nudges() { return !!nudge; } };
};
