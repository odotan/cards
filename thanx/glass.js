/* The round screen of thanx, version 1.2, and the one way a page is shown on it. A page is plain data; the parts draw it: areas.js, x.js, code.js, and dome.js over all of it.
     THANX_GLASS.show(page)   page = {
       role      a small line at the top, which phone this is
       paper     the light ground, as under a code
       says      [{ t: 'rows\nof words', kind: 'large' | 'small' | 'mono', y }]: centered in the room that the areas leave; y puts a block at a height of its own
       areas     { left | right | top | bottom: { words, go, hold, color } }, and area_numbers { between, diameter } where a page wants its own
       back      what a swipe up from the bottom does, and Escape. With it and no bottom area of its own, a page gets the bottom area "Back"
       x         true, or { size, turn, at }: the X of the logo
       code      { texts, rim }: a code in the middle, with words along the rim; tap: what a tap or a swipe anywhere does then
       camera    { got(text), part(have, total) }: the camera in a round window, reading a code, also one in parts
       input     { kind: 'amount' | 'word', value, hint, change(v), enter() }: one line typed with the phone's own keys
       light     the dome's own numbers for this page }
     THANX_GLASS.note(text)   a small line under the role, for what is going on */
window.THANX_GLASS = (() => {
  'use strict';
  const L = window.THANX_LOOK, R = L.screen / 2, NS = 'http://www.w3.org/2000/svg', A = window.THANX_AREAS, W = L.words, $ = id => document.getElementById(id);
  const el = (tag, attrs, text) => { const e = document.createElementNS(NS, tag); for (const k in attrs) e.setAttribute(k, attrs[k]); if (text != null) e.textContent = text; return e; };
  let page = {}, sides = {}, leave = [], down = null, hold = null;

  // the room at a height: half of what is free in the middle, so that what stands there is truly centered
  const half = y => { const rim = Math.sqrt(Math.max(0, R * R - y * y)), l = sides.left ? Math.min(rim, A.starts('left', Math.abs(y), page.area_numbers)) : rim, r = sides.right ? Math.min(rim, A.starts('right', Math.abs(y), page.area_numbers)) : rim; return Math.min(l, r) - W.air; };
  function words(g, ink, dim) {
    g.replaceChildren(); if (page.role) g.append(el('text', { x: 0, y: W.role.y, 'font-size': W.role.size, fill: dim, 'text-anchor': 'middle' }, page.role));
    g.append(el('text', { id: 'tx_note', x: 0, y: W.role.y + 19, 'font-size': W.role.size, fill: ink, 'text-anchor': 'middle' }));
    const blocks = (page.says || []).map(b => ({ ...b, rows: b.t.split('\n'), size: W[b.kind || 'large'], node: el('text', { fill: b.kind === 'small' ? dim : ink, 'text-anchor': 'middle' }) })); if (!blocks.length) return;
    const band = page.band || [sides.top ? A.starts('top', 0, page.area_numbers) * -1 + W.air : page.role ? W.top : -W.bottom, sides.bottom ? A.starts('bottom', 0, page.area_numbers) - W.air : W.bottom];
    for (const b of blocks) g.append(b.node);
    for (let pass = 0; pass < 24; pass++) {                  // sizes and places settle each other: a smaller block sits elsewhere, and has another width there
      const free = blocks.filter(b => b.y == null), high = free.reduce((s, b) => s + b.rows.length * b.size * W.row, 0) + W.gap * (free.length - 1); let y = (band[0] + band[1] - high) / 2, again = false;
      for (const b of blocks) {
        const top = b.y != null ? b.y - b.rows.length * b.size * W.row / 2 : y; if (b.y == null) y += b.rows.length * b.size * W.row + W.gap; let wide = false;
        b.node.replaceChildren(); b.node.setAttribute('font-size', b.size);
        b.rows.forEach((row, i) => { const at = top + (i + .5) * b.size * W.row, t = el('tspan', { x: 0, y: at + b.size * .35 }, row); b.node.append(t); if (t.getComputedTextLength() > 2 * Math.min(half(at - b.size / 2), half(at + b.size / 2))) wide = true; });
        if (wide && b.size > W.least) { b.size = Math.max(W.least, b.size - 1); again = true; }
      }
      if (!again) break;
    }
  }

  function camera(mid) {
    const U = window.WALLET_UI, box = document.createElement('div'), c = page.camera; box.id = 'tx_cam'; box.style.width = box.style.height = (L.camera.size / L.screen * 100) + '%'; mid.append(box);
    if (!(U && U.camera)) { note('No camera here'); return; } const join = U.camera.joiner(); let last = '', done = false;
    const view = U.camera.view(box, text => { if (done || !text || text === last) return; last = text; const r = join.add(text); if (!r.done) { note(r.have + ' of ' + r.total); if (c.part) c.part(r.have, r.total); return; } done = true; setTimeout(() => c.got(String(r.text).trim()), 350); });
    const seen = new MutationObserver(() => { const t = view.msg.textContent.trim(); if (t) note(t); }); seen.observe(view.msg, { childList: true, characterData: true, subtree: true });
    leave.push(() => { seen.disconnect(); try { view.stop(); } catch (e) {} });
  }
  function input(mid, had) {                                 // the same line stays where the next page asks for the same kind: a phone keeps its keys up only for a line that it was on
    const q = page.input, i = had || document.createElement('input'); i.id = 'tx_in'; i.dataset.kind = q.kind; i.type = 'text'; i.value = q.value || ''; i.placeholder = q.hint || ''; i.autocomplete = 'off'; i.autocapitalize = 'none'; i.spellcheck = false; i.setAttribute('autocorrect', 'off'); i.setAttribute('translate', 'no');
    i.inputMode = q.kind === 'amount' ? 'decimal' : 'text'; i.style.top = (50 + (q.y || 0) / L.screen * 100) + '%';
    i.oninput = () => q.change && q.change(i.value); i.onkeydown = e => { if (e.key === 'Enter' && q.enter) { e.preventDefault(); q.enter(i.value); } };
    if (i !== had) { mid.append(i); setTimeout(() => { try { i.focus({ preventScroll: true }); } catch (e) {} }, 60); }
  }

  function show(p) {
    for (const f of leave.splice(0)) f(); stopHold(); page = p; sides = { ...(p.areas || {}) };
    if (p.back && !sides.bottom && !p.code) sides.bottom = { words: 'Back', go: p.back };
    const C = L.colors, ground = p.paper || p.code ? C.paper : C.ground, ink = p.paper || p.code ? C.ink : C.light, dim = p.paper || p.code ? C.dim_on_paper : C.dim, mid = $('tx_mid');
    $('tx_ground').setAttribute('fill', ground); A.draw($('tx_areas'), sides, p.area_numbers, ground);
    const x = $('tx_x'); if (p.x) { window.THANX_X.draw(x, p.x === true ? {} : p.x); x.classList.add('tx_on'); } else x.classList.remove('tx_on');
    $('tx_code').replaceChildren(); $('tx_rimwords').replaceChildren(); if (p.code) { leave.push(window.THANX_CODE.draw($('tx_code'), p.code.texts, p.code)); if (p.code.rim) window.THANX_CODE.rim($('tx_rimwords'), p.code.rim, dim); }
    words($('tx_words'), ink, dim); const old = $('tx_in'), had = p.input && old && old.dataset.kind === p.input.kind ? old : null; for (const c of [...mid.children]) if (c !== had) c.remove(); if (p.camera) camera(mid); if (p.input) input(mid, had);
    document.body.classList.toggle('tx_typing', !!p.input);
    window.THANX_DOME.draw($('tx_dome'), { ...(p.code ? { shine: L.dome.code_shine } : {}), ...(p.light || {}) });
    $('tx_glass').dataset.page = p.name || '';
  }
  const note = t => { const n = $('tx_note'); if (n) n.textContent = t || ''; };

  // ---- a finger: a tap on an area, a swipe from it inwards, a hold; a swipe up from the bottom goes back; on a code's page anything goes on ----
  const point = e => { const b = $('tx_under').getBoundingClientRect(); return [(e.clientX - b.left) / b.width * L.screen - R, (e.clientY - b.top) / b.height * L.screen - R]; };
  const mark = (side, on) => { const g = document.querySelector(`.tx_area[data-side="${side}"]`); if (g) g.classList.toggle('tx_down', on); };
  function stopHold() { if (!hold) return; clearTimeout(hold.t); const r = $('tx_ring'); r.style.transition = 'none'; r.style.strokeDashoffset = 1; hold = null; }
  function start(e) {
    if (e.target.closest('input, button')) return; e.preventDefault(); const [x, y] = point(e), side = A.at(x, y, sides, page.area_numbers); down = { x, y, side, id: e.pointerId }; if (!side) return; mark(side, true);
    const s = sides[side]; if (s.hold) { const ms = L.areas.hold_ms, r = $('tx_ring'); r.style.transition = 'none'; r.style.strokeDashoffset = 1; r.getBoundingClientRect(); r.style.transition = `stroke-dashoffset ${ms}ms linear`; r.style.strokeDashoffset = 0; hold = { t: setTimeout(() => { const go = s.hold; stopHold(); mark(side, false); down = null; go(); }, ms) }; }
  }
  function end(e) {
    const d = down; down = null; if (!d) return; if (d.side) mark(d.side, false); const was = hold; stopHold(); const [x, y] = point(e), mx = x - d.x, my = y - d.y, far = Math.hypot(mx, my), s = d.side && sides[d.side];
    if (e.type === 'pointercancel') return;
    if (s) { if (was || !s.go) return; const [ix, iy] = A.inward(d.side), inwards = -(mx * ix + my * iy); if (far < L.areas.tap || inwards > L.areas.swipe) s.go(); return; }
    if (page.back && d.y > R / 3 && my < -L.areas.swipe && Math.abs(my) > Math.abs(mx)) { page.back(); return; }
    if (page.tap && (far < L.areas.tap || far > L.areas.swipe)) page.tap();
  }
  function begin() {
    const g = $('tx_glass'); g.addEventListener('pointerdown', start); g.addEventListener('pointerup', end); g.addEventListener('pointercancel', end);
    addEventListener('keydown', e => { if (e.key === 'Escape' && page.back) page.back(); });
    for (const x of ['contextmenu', 'selectstart']) g.addEventListener(x, e => { if (!e.target.closest('input')) e.preventDefault(); });
    const r = $('tx_ring'), Q = L.areas.ring; r.setAttribute('r', Q.at); r.setAttribute('stroke-width', Q.wide); r.setAttribute('stroke', L.colors.light);
    const fit = () => document.documentElement.style.setProperty('--high', (window.visualViewport ? visualViewport.height : innerHeight) + 'px'); fit(); addEventListener('resize', fit); if (window.visualViewport) visualViewport.addEventListener('resize', fit);   // the screen stays whole above a phone's keys
  }
  return { show, note, begin };
})();
