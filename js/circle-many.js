/* circle-many.js: more than one wallet (Ofir 2026-12-28 06:06: "the option to import multiple poems or multiple seed phrases... and then you can switch between them"; 09:09: "I want you to use a single wallet,
   but I do want to give the option to add multiple wallets, and maybe that should be under some setting"; "the main interface doesn't show you add an additional key when you've already added a key, but under
   the settings, you can find that").
   One wallet is the usual way, and then nothing here shows. Settings > Security > Add another wallet puts the open one aside and goes to the same two ways in as Home. With two or more, Your wallet has the
   face, the name and the color of the one that is open, never anything of its words; sideways in the upper half goes to the next, a tap on a face too, and a tap on the one in the middle gives it another face.
   Where a phrase is kept is as it was: on this open page alone. One that is put aside is here in the page's memory, with its hidden order and its passphrase, and it is open again when it is put back.
   js/circle.js calls window.CIRCLE_MANY(api) once. Sizes and colors: shared/styles.js wallets; words: shared/menu.js another, more_of_wallet, wallet_name. Plain script, no library. */
window.CIRCLE_MANY = api => {
  'use strict';
  const S = window.SHARED_STYLES.wallets, M = window.SHARED_MENU.screens, T = M.another.words, H = () => window.WALLET_UI.hidden, P = () => window.WALLET_UI.pass;
  const cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), lerp = (a, b, t) => a + (b - a) * t, soft = t => { t = cl(t); return t * t * (3 - 2 * t); };
  const L = [], q = { at: 0, adding: false, d: 0, go: null };   // L: every wallet, the open one too; q.d: how far the faces are moved, in wallets, to the right being more
  const several = () => L.length > 1 && !q.adding, now = () => L[q.at], look = w => api.look(S.looks[w.look % S.looks.length], false);

  /* ---------- the wallets ---------- */
  const least = (n, taken) => { for (let i = 0; ; i++) if (!taken.includes(i % n) || i >= n) return i % n; };   // the first one that nobody has
  const newFace = () => 1 + Math.floor(Math.random() * 999999);
  function made() { let n = L.length + 1; while (L.some(w => w.name === T.wallet + ' ' + n)) n++; return { name: T.wallet + ' ' + n, face: newFace(), look: least(S.looks.length, L.map(w => w.look)), text: '', hid: null, pass: '' }; }
  const take = () => Object.assign(now(), { text: api.txt(), hid: H().keep(), pass: P().get() });      // what is open, as it is now
  function put(w) { api.clear(); H().put(w.hid); P().set(w.pass); api.setBox(w.text); }                 // open this one
  function begin() { if (!L.length) L.push(made()); if (!q.adding) take(); q.adding = true; api.clear(); }
  function turn(i) { if (i === q.at || !L[i]) return; take(); q.at = i; put(now()); api.setTint(look(now())); api.redraw(true); api.said(now().name); }
  function remove() { L.splice(q.at, 1); q.at = Math.min(q.at, L.length - 1); put(now()); }
  // while another one is being made or typed: it is one of them once Your wallet opens with it, and if the person comes back without one, the one before is open again
  function step() {
    if (q.go) { const g = q.go, t = Math.min(1, (performance.now() - g.t) / S.settle_ms); q.d = lerp(g.from, g.to, 1 - Math.pow(1 - t, 3)); if (t >= 1) { q.go = null; q.d = 0; if (g.to) turn(q.at - g.to); } }
    if (!q.adding || !api.free()) return; const s = api.screen(), has = !!api.txt();
    if (has && (s === 'wallet' || s === 'home')) { L.push(made()); q.at = L.length - 1; q.adding = false; take(); if (s === 'wallet') { if (api.depth() > 2) api.dropUnder(api.depth() - 2); api.setTint(look(now())); } api.redraw(true); api.said(now().name + ' ' + T.added); }
    else if (['home', 'settings', 'security', 'another'].includes(s)) { q.adding = false; put(now()); api.redraw(true); }
  }

  /* ---------- their faces, drawn once each ---------- */
  const faces = new Map();
  function face(seed, px) {
    const key = seed + ' ' + px; let c = faces.get(key); if (c) return c; if (faces.size > 40) faces.clear(); c = document.createElement('canvas'); c.width = c.height = px; const g = c.getContext('2d'), R = px / 2, V = window.AVATAR_DRAW, B = window.AVATAR_BODY.make(window.AVATAR_PARTS.random(seed)), ink = V.DARK, page = V.LIGHT;
    B.play(window.AVATAR_MOVES.get('idle')); B.step(.05); g.save(); g.beginPath(); g.arc(R, R, R * .97, 0, 7); g.fillStyle = page; g.fill(); g.clip(); V.draw(g, B, V.camera(B, S.view, R, R, R), null); g.restore(); g.beginPath(); g.arc(R, R, R * (1 - S.line / 2), 0, 7); g.lineWidth = R * S.line; g.strokeStyle = ink; g.stroke(); faces.set(key, c); return c;
  }
  const place = off => { const u = Math.min(1, Math.abs(off)); return { x: off * S.apart, y: lerp(S.y, S.side_y, u), r: lerp(S.r, S.side_r, u), a: lerp(1, S.side_ink, u) * cl(2 - Math.abs(off)) }; };
  function paint(x, cx, cy, R) {
    const p = q.d, l = L.length, next = p ? L[q.at - Math.sign(p)] : null, own = look(now()), much = soft(Math.abs(p)); x.save();
    if (next && much > 0) { x.save(); x.globalAlpha *= much; api.ground(cx, cy, R, look(next)[0]); x.restore(); } const ink = next && much ? api.blend(own[1], look(next)[1], much) : own[1];
    const px = Math.max(64, Math.ceil(2 * S.r * R * api.dpr() / 16) * 16), a0 = x.globalAlpha; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink;
    L.forEach((w, i) => { const off = i - q.at + p; if (Math.abs(off) >= 2) return; const s = place(off); x.globalAlpha = a0 * s.a; const r = s.r * R; x.drawImage(face(w.face, px), cx + s.x * R - r, cy + s.y * R - r, 2 * r, 2 * r); const t = cl(1 - 2.2 * Math.abs(off)); if (t > 0) { x.globalAlpha = a0 * t; x.font = api.font('600', S.name_px); x.fillText(w.name, cx + s.x * R, cy + S.name_y * R); } });
    for (let i = 0; i < l; i++) { const on = cl(1 - Math.abs(i - q.at + p)); x.globalAlpha = a0 * lerp(.35, 1, on); x.beginPath(); x.arc(cx + (i - (l - 1) / 2) * S.dots * R, cy + S.dots_y * R, lerp(.02, .026, on) * R, 0, 7); x.fill(); } x.restore();
  }
  const letGo = to => { q.go = { from: q.d, to, t: performance.now() }; };
  function grab(a, c) {   // a finger in the upper half: sideways the wallets go along, a tap is for the face under it
    const { cx, cy, R } = api.circle(), X = (a - cx) / R, Y = (c - cy) / R; if (q.go || Y > S.touch || Math.hypot(X, Y) > 1) return null; let far = 0; const h = [[performance.now(), a]];
    return {
      move(u, v) { far = Math.max(far, Math.hypot(u - a, v - c) / R); if (far < S.still) return; const n = performance.now(); h.push([n, u]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); const t = (u - a) / R / S.apart; q.d = cl(L[q.at - Math.sign(t)] ? t : t * .2, -1, 1); api.awake(); },
      up(u, v, lost) {
        if (far < S.still) { if (lost) return; const i = L.findIndex((w, i) => { const s = place(i - q.at); return Math.abs(i - q.at) < 2 && Math.hypot(X - s.x, Y - s.y) < s.r * 1.2; }); if (i === q.at) { now().face = newFace(); api.said(T.new_face); } else if (i >= 0) letGo(q.at - i); return; }
        const n = performance.now(), v0 = (u - h[0][1]) / Math.max(16, n - h[0][0]) / R * 1000, w = Math.sign(q.d); letGo(!lost && w && L[q.at - w] && (Math.abs(q.d) > S.turn_at || v0 * w > S.flick) ? w : 0);
      } };
  }
  addEventListener('keydown', e => { const d = { ArrowLeft: 1, ArrowRight: -1 }[e.key]; if (!d || api.screen() !== 'wallet' || !several() || !api.up() || q.go) return; e.preventDefault(); if (L[q.at - d]) letGo(d); });

  const screens = {
    another: () => ({ map: true, title: M.another.title, sub: M.another.sub, balls: api.menuBalls('another', { create: { go: 'create', pre: begin }, have: { go: 'have', pre: begin } }) }),
    wallet_name: () => ({ zoom: 1.4, title: M.wallet_name.title, sub: M.wallet_name.sub, focus: true, fields: [{ id: 'name', y: -.2, h: .18, w: 1.1, hint: now().name, get: () => now().name, set: v => { const t = v.replace(/\s+/g, ' ').slice(0, S.name_most); if (t.trim()) now().name = t; }, enter: () => api.back() }], balls: [] }),
  };
  window.CIRCLE_KEEPS = () => q.adding;   // a watch key that is only put aside stays saved: js/wallet-ui.js asks
  return { screens, several, name: () => now().name, look: () => S.looks[now().look % S.looks.length], pair: () => look(now()), paint, grab, step, remove, sayAt: S.busy_y, probe: { L, q } };
};
