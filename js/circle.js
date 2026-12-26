/* v1.0.318 (Ofir, 2026-12-24): the app in the puck's circle style. v1.0.327: Settings, capitals, eyes, balanced poem lines. v1.0.329: the eyes look around. v1.0.332: true circles, a lid blink, and they follow the mouse or a touching finger. v1.0.337: a tapped marble grows into its screen, in its own colour; Back shrinks it back. v1.0.344: pinch to zoom through circles inside circles. v1.0.345: opening a screen is a camera zoom onto the marble; the rim holds thrown marbles.
   One big navy circle, wider than a phone, with only its top and bottom curves showing. Its buttons are marbles that
   drop in, roll and can be dragged; a quick tap presses one. The circle zooms in from the back when the app opens, and
   each screen has its own zoom: about 120% of the screen width for a few choices, up to 200% when a screen needs room.
   Back goes back exactly one screen. The cards page underneath is the same as before: Use this poem, Use these words,
   a scan and Classic view all lead to it, and the bottom arc at its bottom (v1.1.397) comes back here.
   Plain script, no library. It works through the page's own controls (#a_go, #a_txt, #a_clear) and window.WALLET_UI. */
(function () {
  'use strict';
  const $ = id => document.getElementById(id);
  const VIEW_KEY = 'phraseToSeed.view';          // 'classic' once someone chooses Classic view; anything else means the circle
  const calm = window.matchMedia && matchMedia('(prefers-reduced-motion: reduce)').matches;
  // v1.0.368 (Ofir 03:37): the two base colours come from shared/settings.js, fixed there; these are the same values
  // v1.0.370 (Ofir 03:39): every palette has a base pair, a dark and a light shade of one colour that suit each other. The
  // first screen's circle takes the dark one, the page and the big circle outside take the light one. The default pair,
  // fixed in shared/settings.js, is Base blue and Base light blue; picking another palette brings its own pair.
  const BASE = window.SHARED_COLORS || { default_base_blue: '#1C2840', default_base_light_blue: '#C8D3EA' };
  const DEFAULT_BASE = [BASE.default_base_light_blue || '#C8D3EA', BASE.default_base_blue || '#1C2840'], BASE_KEY = 'phraseToSeed.base';
  const curBase = () => { try { const q = JSON.parse(localStorage.getItem(BASE_KEY) || 'null'); if (Array.isArray(q) && q.length === 2 && q.every(c => /^#[0-9a-f]{6}$/i.test(c))) return q; } catch (e) {} return DEFAULT_BASE.slice(); };
  let BACK_C, NAVY, NAVY_LIGHT;
  function useBase(q) {
    BACK_C = q[0]; NAVY = q[1];
    const d = [1, 3, 5].map(i => parseInt(NAVY.slice(i, i + 2), 16)); NAVY_LIGHT = 'rgb(' + d.map(v => Math.round(v + (255 - v) * .1)).join(',') + ')';
    try { if (root) root.style.background = BACK_C; if (verEl) { verEl.style.color = NAVY; verEl.style.background = BACK_C; verEl.style.borderColor = NAVY + '33'; } if (back) { back.style.background = NAVY; back.style.color = BACK_C; } } catch (e) {}   // not made yet on the first call
  }
  function saveBase(q) { try { if (q[0] === DEFAULT_BASE[0] && q[1] === DEFAULT_BASE[1]) localStorage.removeItem(BASE_KEY); else localStorage.setItem(BASE_KEY, JSON.stringify(q)); } catch (e) {} useBase(q); }
  try { useBase(curBase()); } catch (e) { useBase(['#C8D3EA', '#1C2840']); }

  /* ---------- the screens ---------- */
  let words = '';                                 // the BIP39 words shown on the Mnemonic phrase screen (never saved)
  const txt = () => ($('a_txt') ? $('a_txt').value.trim() : '');
  // v1.0.340 (Ofir 02:04): marble names are in normal case by default; Settings > Capitals puts them in capitals, saved on this device
  // v1.0.352 (Ofir 03:04): the settings and their defaults come from shared/settings.js, the same list the puck uses,
  // and they sit in Settings > Display with the puck's names. Saved under the puck's keys, so earlier choices start over.
  const SH = () => window.SHARED_SETTINGS || { caps: { default: 0 }, inertia: { default: 1, drag: [7, 5, 3.2, 2.1, 1.3] }, tapzoom: { default: 30, values: [10, 20, 30, 50, 100, 200] }, sleep_s: { default: 5 }, fall_time: { default: 50, values: Array.from({ length: 31 }, (q, i) => 10 + 5 * i) }, elastic: { default: 5, values: Array.from({ length: 11 }, (q, i) => i) }, flat: { default: 0 }, qr_on: { default: 1 }, qr_s: { default: 30 }, dim_on: { default: 1 }, dim_s: { default: 10 }, off_on: { default: 1 }, off_s: { default: 20 }, sleep_v: { default: 5, was: [30, 30, 60, 60] } };
  // v1.1.395: the menus, palette order and Screensaver rows, from shared/menu.js (read by the puck's build too)
  const MENU = window.SHARED_MENU || { palette: { order: [] }, screens: {} };
  const lookIndex = name => Math.max(0, MENU.palette.order.indexOf(name));
  const menuTitle = id => ((MENU.screens[id] || {}).title || '').toUpperCase();
  const getSet = (k) => { try { const v = localStorage.getItem('phraseToSeed.set.' + k); return v === null ? SH()[k].default : +v; } catch (e) { return SH()[k].default; } };
  const putSet = (k, v) => { try { localStorage.setItem('phraseToSeed.set.' + k, String(v)); } catch (e) {} };
  // v1.1.399 (Ofir 08:45: "give the flat option under settings"): Display > Flat look. On, every screen, marble and card is
  // one plain palette colour, with no sheen, shading or shadow; GLOSS 0 takes them out of every drawing, html.flat off the cards
  let GLOSS = 1;
  function setFlat(on) { GLOSS = on ? 0 : 1; document.documentElement.classList.toggle('flat', !!on); }
  setFlat(getSet('flat') === 1);
  const capsOn = () => getSet('caps') === 1;
  // v1.1.403 (Ofir 09:52: "Let's toggle them from outside without needing to press to get inside"): a marble marked toggle in
  // shared/menu.js flips on a tap and shows its state under its name; here is only what a change does besides being saved
  const TOGGLED = { flat: setFlat };
  const HE = window.CIRCLE_FACE({ on: key => getSet(key) === 1 });
  const toggleWord = t => t.names[getSet(t.key) === 1 ? 1 : 0];
  function flip(t, label) { const v = getSet(t.key) === 1 ? 0 : 1; putSet(t.key, v); if (TOGGLED[t.key]) TOGGLED[t.key](v === 1); const b = balls.find(q => q.label === label); if (b) b.note = toggleWord(t); }
  // v1.1.419 (Ofir 2026-12-26 03:03): a setting with a few strengths has its picker in its marble (shared/menu.js pick, shared/styles.js picker.in_marble):
  // a tap takes the choice under the finger, or the nearest to it; from the keyboard each press goes on to the next
  const pickOff = p => !!p.not_with && getSet(p.not_with) === 1, pickWord = (p, v) => p.names[v] + (/^\d/.test(p.names[v]) ? PK.on.mark : '');
  function pickAt(p, b) {
    if (pickOff(p)) { say(p.why); return; } const n = p.names.length, step = PK.in_marble.step * k(), v = b.at === undefined ? (getSet(p.key) + 1) % n : Math.max(0, Math.min(n - 1, Math.round((b.at - b.x) / step + (n - 1) / 2)));
    b.at = undefined; putSet(p.key, v); say(b.label + ' ' + pickWord(p, v)); if (b.el) b.el.textContent = hitName(b);
  }
  const hitName = b => b.pick ? b.label + ', ' + (pickOff(b.pick) ? b.pick.why : pickWord(b.pick, getSet(b.pick.key))) : b.label;
  const PK = window.SHARED_STYLES.picker;
  function drawPick(b, r, paper, ink) {   // its name, and the choices side by side, the one on in the picker's grey circle
    const M = PK.in_marble, p = b.pick, u = b.r / (b.r0 || b.r), lum = c => { const q = hx(c); return .2126 * q[0] + .7152 * q[1] + .0722 * q[2]; };
    x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; caps(capsOn()); x.font = font('600', 16 * u); x.fillText(capsOn() ? b.label.toUpperCase() : b.label, b.x, b.y + M.name_y * r); caps(false);
    if (pickOff(p)) { x.font = font('400', 12 * u); const a = x.globalAlpha; x.globalAlpha = a * (STM.state_ink || .75); wrap(p.why, r * 1.2).forEach((t, i, l) => x.fillText(t, b.x, b.y + M.why_y * r + (i - (l.length - 1) / 2) * 14 * k())); x.globalAlpha = a; return; }
    const now = getSet(p.key), step = M.step * k() * u, y = b.y + M.y * r; x.font = font('600', M.font_px * u);
    p.names.forEach((t, i) => { const X = b.x + (i - (p.names.length - 1) / 2) * step, on = i === now; if (on) { x.beginPath(); x.arc(X, y, M.size / 2 * k() * u, 0, Math.PI * 2); x.fillStyle = PK.on.background; x.fill(); } x.fillStyle = on ? (lum(paper) > lum(ink) ? paper : ink) : ink; x.fillText(on ? pickWord(p, i) : t, X, y); });
  }
  // v1.0.367 (Ofir 03:35): Gravity (called Attraction until v1.1.401) is how hard gravity pulls the marbles together, 1 to 5; 3, the default, is looser
  // than before, so they bounce apart and move a little against each other
  const fall = () => Math.max(10, Math.min(160, getSet('fall_time'))) / 100, gravity = () => 4 / fall() ** 2;   // v1.1.404 (Ofir 10:13): Fall time in place of Gravity; radii of the circle a second squared
  // v1.1.403 (Ofir 09:56): Elasticity, 0 to 1 in tenths: the share of its height a bounce gives back, on the puck too
  const elastic = () => Math.max(0, Math.min(10, getSet('elastic'))) / 10;
  const hopV = f => D / 2 * Math.sqrt(2 * gravity() * (MO.nudge || .2) * f);   // the speed that rises f times shared/styles.js motion.nudge
  function nextInertia() { const v = getSet('inertia') % 5 + 1; putSet('inertia', v); const b = balls.find(q => q.label === 'Inertia'); if (b) b.note = String(v); }
  // v1.0.353 (Ofir 03:06): the eyes fall asleep like the puck's: shut while the screensaver runs or the screen is dimmed.
  // Any touch wakes them, and that touch only wakes.
  // v1.1.404 (Ofir 09:44): the screensaver, as on the puck, from shared/styles.js saver: the eyes shut, then the screen's marbles
  // bounce round; a touch only wakes, they slow down and sink to the bottom. saver: 0 none, 1 bouncing, 2 sinking
  let saver = 0, saverT = 0, kicked = 0, pace = 1, knocks = 0, often = 0;   // pace: how fast the screensaver's world runs; knocks: marble against marble; often: knocks a marble gets in a second of that world
  const onCode = () => !!(cur && cur.code) || !!document.querySelector('.w_qr') || stack[stack.length - 1] === 'scan';   // a QR code is on the screen, a circle's or a sheet's, or the camera looks for one
  const saverCan = () => !calm && !grow && !shrink && !drag && !custom && zt >= 1 && cur && !cur.block && !onCode() && !document.querySelector('#w_sheet') && stack[stack.length - 1] !== 'scan' && balls.filter(b => loose(b)).length > 1;
  function saverRun(M, R, dt, g) {   // before the frame's steps: tossed up in turn, or slowing down
    const t = saverT * 1000;
    if (saver === 1) {
      if (!kicked) for (const b of M) b.vx = b.vy = 0;
      for (; kicked < M.length && t > LID.sleep_ms + kicked * SA.kick_gap_ms; kicked++) { const b = M[kicked], a = (Math.random() * 2 - 1) * SA.side, v = Math.sqrt(2 * g * SA.lift * R); b.vx = v * Math.sin(a); b.vy = -v * Math.cos(a); }
    } else if (t < SA.slow_ms) { const f = Math.exp(-SA.slow_rate * dt); for (const b of M) if (!still(b) && !b.thrown) { b.vx *= f; b.vy *= f; } }
  }
  const saverG = () => saver !== 2 ? 1 : Math.max(0, Math.min(1, (saverT * 1000 - SA.slow_ms) / SA.sink_ramp_ms));   // how much of gravity there is
  let idle = 0, asleep = 0, wokeAt = 0, held = false, waking = false;   // held: the light came back and the screensaver goes on; waking: the press going on now only wakes
  // v1.1.411 (Ofir 11:33): on a screensaver gone dim or dark, the first tap only brings the light back, and the next one ends it; a mouse
  // moved brings the light back but never ends a screensaver held like that. Any other wake is one tap, and no waking tap presses anything
  function poke(e) {
    const press = !e || e.type === 'pointerdown' || (e.type === 'keydown' && !e.repeat), dark = asleep >= 2; idle = 0; if (e && e.type === 'pointerdown') waking = asleep > 0; if (!asleep) return;
    if (press || dark) wokeAt = performance.now();
    if (e && e.type === 'keydown') { e.stopPropagation(); if (['Enter', ' ', 'Escape'].includes(e.key)) e.preventDefault(); }
    if (saver === 1 && (dark || (held && !press))) { held = true; asleep = 1; return; }
    asleep = 0; held = false; if (saver === 1) { saver = 2; saverT = 0; settled = 0; for (const b of balls) { b.vx *= pace; b.vy *= pace; } }
  }
  // v1.1.394 (Ofir 07:32): "Let's remove the sleep sounds... We don't need that." The eyes still fall asleep, quietly.
  function sleepTick(dt) {
    idle = SO.playing() || touches.size ? 0 : idle + dt;    // playing to the puck counts as using it, and so does a finger held on the screen
    // v1.1.411 (Ofir 11:28): each time counts from the last touch on its own, in any order, the lowest first; while a QR code
    // is on the screen none of them happens before Show QR's seconds (shared/settings.js sleep_s to qr_s). 0 is Off
    const hold = onCode() && getSet('qr_on') === 1 ? getSet('qr_s') : 0, due = (key, on) => (!on || getSet(on) === 1) && getSet(key) > 0 && idle > Math.max(getSet(key), hold);
    const nap = due('sleep_s', 'dim_on'), lvl = due('off_s', 'off_on') ? 3 : due('dim_s') ? 2 : nap || (held = held && saver === 1) ? 1 : 0;
    asleep = lvl; if (saver) saverT += dt;
    if (nap && lvl < 3 && !saver && saverCan()) { saver = 1; saverT = kicked = 0; pace = SA.pace_start; often = 1 / (SA.hits_every_s * pace); knocks = 0; for (const b of balls) { b.thrown = b.mayOut = b.sleep = false; b.glide = 0; } }
  }
  // v1.1.376 (Ofir 03:53): no marble is ever bigger than this, halfway between I have a wallet (72) and the old Create a wallet (92)
  const ST = window.SHARED_STYLES || {}, STM = ST.marble || {}, ZM = Object.assign({ open_ms: 330, back_ms: 560 }, ST.zoom || {}), QUIET_INK = (ST.choice || {}).quiet_ink || .62, LID = Object.assign({ open_y: -1.25, side_y: .12, middle_y: .8, reach: 1.02, line: [.08, .19], line_end: .87, clear_from: .8, blink_down_ms: 160, blink_up_ms: 200, sleep_ms: 1500, wake_ms: 280 }, ST.eyelids || {}), PM = ST.poem || { line_height: 1.3, gap: .85 };
  const MAX_R = STM.max_r || 82;
  // v1.1.394 (Ofir 07:20): the Screensaver screen is the puck's: four rows, each a label on two lines and a number wheel
  // in the middle of the circle, swiped sideways (or a side number tapped) to change it. The steps are the puck's: 1 s
  // up to 10, then 5 s up to 20, then 10 s up to 10 minutes, with Off below 1 s.
  const SV = MENU.screens.screensaver || { rows: [], steps: { list: [0] }, unit: 'seconds', off: 'Off' };
  const SECS = SV.steps.list;
  const SAVER_ROWS = SV.rows.map(r => ({ label: r.label,
    get: () => r.on_key && getSet(r.on_key) !== 1 ? 0 : getSet(r.key),
    set: v => { if (r.on_key) { putSet(r.on_key, v > 0 ? 1 : 0); if (v > 0) putSet(r.key, v); } else putSet(r.key, v); } }));
  // v1.1.411: times saved while each counted from the one before are carried over, once: the old default becomes the new one, a changed
  // time the sum it stood for (shared/settings.js sleep_v)
  function saverCarry() {
    const K = 'phraseToSeed.set.', V = SH().sleep_v; let had; try { had = k => localStorage.getItem(K + k); if (+had('sleep_v') >= V.default) return; } catch (e) { return; }
    if (['sleep_s', 'dim_s', 'off_s', 'qr_s', 'dim_on', 'off_on', 'qr_on'].some(k => had(k) !== null)) {
      const old = (k, i, on) => on && getSet(on) !== 1 ? 0 : Math.max(0, had(k) === null ? V.was[i] : +had(k) || 0), [nap, dim, off, qr] = [old('sleep_s', 0, 'dim_on'), old('dim_s', 1), old('off_s', 2, 'off_on'), old('qr_s', 3, 'qr_on')];
      const near = v => SECS.reduce((a, q) => Math.abs(q - v) <= Math.abs(a - v) ? q : a, 0);
      [[nap, nap], [dim, nap + dim], [off, nap + dim + off], [qr, nap + qr]].forEach(([was, sum], i) => SAVER_ROWS[i].set(!was ? 0 : was === V.was[i] ? SH()[SV.rows[i].key].default : near(sum)));
    }
    putSet('sleep_v', V.default);
  }
  saverCarry();
  const tenths = (key, unit) => ({ label: [], unit, row: 1, list: SH()[key].values, get: () => getSet(key), set: v => putSet(key, v), show: v => (v / 10).toFixed(1) });
  // v1.1.409 (Ofir 10:46): Fall time and Gravity are one saved number seen two ways, so they can't disagree
  const oneFall = (list, show, unit) => ({ label: [], unit, row: 1, list, get: () => getSet('fall_time'), set: v => putSet('fall_time', v), show }), pullText = v => { const g = (50 / v) ** 2; return g < .995 ? g.toFixed(2) : g < 9.95 ? g.toFixed(1) : String(Math.round(g)); };
  const FALL_ROW = oneFall(SH().fall_time.values, v => (v / 100).toFixed(2), 'seconds'), PULL_ROW = oneFall(SH().fall_time.values.slice().reverse(), pullText, ''), ELASTIC_ROW = tenths('elastic', '');
  try { const K = 'phraseToSeed.set.', was = +localStorage.getItem(K + 'fall'); if (was && was !== 10 && localStorage.getItem(K + 'fall_time') === null) putSet('fall_time', Math.max(10, Math.min(160, was * 10))); localStorage.removeItem(K + 'fall'); } catch (e) {}
  // One wheel part for every number wheel: where its rows sit, how it is drawn, and how a finger turns it
  const WH = { step: 50, label_px: 15, label_lh: 18, top: 100, row: 72, hit: 80, half: 30 };
  const wList = w => w.list || SECS, wIndex = w => { const l = wList(w), v = w.get(); let i = l.indexOf(v); if (i < 0) i = Math.max(0, l.findIndex(q => q > v) - 1); if (i < 0) i = l.length - 1; return i; };
  const wheelY = (top, i) => top + (WH.top + i * WH.row) * k();
  const wheelX = w => W / 2 + (w.label.length ? WE.rows.wheel_x * 195 * k() : 0);   // beside its words, or in the middle
  function wheelAt(wx, wy) {
    if (!cur || !cur.wheels) return -1; const top = H / 2 - Dto / 2;
    return cur.wheels.findIndex((w, i) => Math.abs(wy - wheelY(top, w.row || i)) < WH.half * k() && Math.abs(wx - wheelX(w)) < WH.hit * k());
  }
  function wheelMove(w, by) {   // by steps, clamped at Off and 10 minutes
    const l = wList(w), i0 = wIndex(w), i1 = Math.max(0, Math.min(l.length - 1, i0 + by)); if (i1 === i0) return false;
    w.set(l[i1]); idle = 0; return true;
  }
  // v1.1.409 (Ofir 10:56, 11:02): what is on a wheel lies on the round surface of a drum: each column of a number (or row of a word) is as big and as
  // dark as shared/styles.js wheel says for its angle, so the outer side of a number is smaller. No drum is drawn. items: { text, px, wt, deg, fit, wide }.
  // Drawn once at the screen's own pixels, and again only when something moved
  const WE = Object.assign({ radius: .2778, step_deg: 55, rows: { wheel_x: 0, words_x: -.3389 }, unit_ink: .8, words_right: .3278, seen_deg: 80, end_size: .5, size_curve: 1.6, ink_full_deg: 40, ink_none_deg: 70, px: 30 }, ST.wheel || {}), RAD = Math.PI / 180;
  const drums = new Map(), faces = new Map();
  function faceOf(t, wt, px, ink) {
    const key = [t, wt, px, ink, DPR, k()].join(), had = faces.get(key); if (had) return had; if (faces.size > 80) faces.clear();
    const c = document.createElement('canvas'), g = c.getContext('2d'), f = wt + ' ' + px * k() * DPR + 'px Inter, -apple-system, system-ui, sans-serif'; g.font = f; const w = g.measureText(t).width;
    c.width = Math.max(1, Math.ceil(w) + 4); c.height = Math.ceil(px * k() * DPR * 1.3); g.font = f; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillStyle = ink; g.fillText(t, c.width / 2, c.height / 2 + px * k() * DPR * .04); faces.set(key, c); return c;
  }
  const wheelSize = a => 1 - (1 - WE.end_size) * Math.pow(Math.min(1, Math.abs(a) / RAD / WE.seen_deg), WE.size_curve), wheelInk = (a, sh) => { const f = Math.max(0, Math.min(1, (sh.ink_none_deg - Math.abs(a) / RAD) / (sh.ink_none_deg - sh.ink_full_deg))); return f * f * (3 - 2 * f); };
  function drum(id, cx, cy, r, half, up, items) {
    const th = theme(), pen = th ? th.ink : BACK_C, key = [r, half, pen, DPR, items.map(q => [q.text, q.px, q.wt, q.deg.toFixed(2), q.fit, q.wide].join(':'))].join('|'); let d = drums.get(id);
    if (!d || d.key !== key) {
      d = d || { cv: document.createElement('canvas') }; d.key = key; drums.set(id, d); const rr = Math.round(r * DPR), hh = Math.round(half * DPR); d.cv.width = 2 * (up ? hh : rr); d.cv.height = 2 * (up ? rr : hh); const g = d.cv.getContext('2d'); g.clearRect(0, 0, d.cv.width, d.cv.height);
      const sh = up ? Object.assign({ ink_full_deg: 20, ink_none_deg: 52 }, ST.word_wheel) : WE, end = Math.min(WE.seen_deg, sh.ink_none_deg) * RAD;   // a wheel of words has its own shading
      for (const q of items) {
        const f = faceOf(q.text, q.wt, q.px, pen), len = up ? f.height : f.width, a0 = q.deg * RAD, small = wheelSize(a0) * (q.fit || 1), reach = len / 2 * small / rr, from = Math.max(-end, a0 - reach), to = Math.min(end, a0 + reach); if (from >= to) continue;
        const at = p => Math.max(0, Math.min(len, (Math.asin(Math.max(-1, Math.min(1, p / rr - 1))) - a0) * rr / small + len / 2));
        for (let p = Math.max(0, Math.floor(rr + rr * Math.sin(from))), e = Math.min(2 * rr, Math.ceil(rr + rr * Math.sin(to))); p < e; p++) {
          const a = Math.asin((p + .5) / rr - 1), s0 = at(p), s1 = at(p + 1), z = wheelSize(a) * (q.fit || 1) * (q.wide || 1); if (s1 - s0 < .01) continue; g.globalAlpha = wheelInk(a, sh);
          if (up) g.drawImage(f, 0, s0, f.width, s1 - s0, hh - f.width / 2 * z, p, f.width * z, 1); else g.drawImage(f, s0, 0, s1 - s0, f.height, p, hh - f.height / 2 * z, 1, f.height * z);
        }
      }
    }
    x.drawImage(d.cv, cx - d.cv.width / DPR / 2, cy - d.cv.height / DPR / 2, d.cv.width / DPR, d.cv.height / DPR);
  }
  function drawWheels(cx, top, INK, SOFT) {
    const st = WH.step * k(), relax = Math.min(1, lastDt * 14);
    cur.wheels.forEach((w, r) => {
      const y = wheelY(top, w.row || r), wx = wheelX(w), v = w.get(), i0 = wIndex(w), list = wList(w), unit = w.unit === undefined ? SV.unit : w.unit;
      if (!(wdrag && wdrag.r === r)) w.off = (w.off || 0) * (1 - relax);   // let go, it eases back onto the number
      caps(false); x.textAlign = 'right'; x.fillStyle = INK; x.font = font('500', WH.label_px);
      w.label.forEach((l, j) => x.fillText(l, cx + WE.rows.words_x * 195 * k(), y + (j - (w.label.length - 1) / 2) * WH.label_lh * k()));
      x.textAlign = 'center'; const items = [], rad = WE.radius * 195 * k();
      for (let d = -2; d <= 2; d++) {
        const i = i0 + d; if (i < 0 || i >= list.length) continue; const deg = (d + (w.off || 0) / st) * WE.step_deg; if (Math.abs(deg) > WE.seen_deg) continue;
        const text = w.show ? w.show(list[i]) : list[i] ? String(list[i]) : SV.off; x.font = font('500', WE.px); const arc = rad * WE.step_deg * RAD;
        items.push({ text, wt: '500', px: WE.px, deg, fit: Math.min(1, (arc - 6 * k()) * 1.1 / x.measureText(text).width) });   // a long number a little smaller, so neighbours don't touch
      }
      drum('w' + r, wx, y, rad, WE.px * .7 * k(), false, items);
      if (unit) { x.globalAlpha = WE.unit_ink; x.textAlign = 'left'; x.fillStyle = INK; x.font = font('500', WH.label_px); x.fillText(v ? unit : '', wx + WE.words_right * 195 * k(), y); x.globalAlpha = 1; x.textAlign = 'center'; }
      x.globalAlpha = 1;
    });
  }
  let wdrag = null;
  // v1.1.395 (Ofir 07:28): the bottom arc (Ofir 08:04 named it; it was the dome), one part for every screen. A big
  // circle whose top shows at the bottom of the screen's circle (the puck's Done dome). It slides up from below when a screen opens, easing out, and the marbles
  // rest on it, so rising it lifts them. It is the screen's writing colour; what stands in it is the screen's colour,
  // in the middle of the part you can see, and fades in as it rises.
  const ARC = Object.assign({ r: 1.39, top: .7333, rise_ms: 700, delay_ms: 120, word_fade: [.35, 1], word_px: 15, eyes_px: 20, split_line: 2.6, edge_px: 3, zoom_in: .2, zoom_out: [.5, .95] }, ST.bottom_arc || {});
  const easeOut = t => 1 - Math.pow(1 - t, 3);
  function arcPlace(b, cx, cy, R) {
    const e = easeOut(Math.max(0, Math.min(1, b.rise === undefined ? 1 : b.rise)));
    b.x = cx; b.y = cy + ARC.top * R + b.r + (1 - e) * (1 - ARC.top) * R; b.vx = b.vy = 0;
  }
  const EDGE = () => ARC.edge_px * k();
  // A marble with a picture on it: a line icon alone, or a coin's logo over its small name, as on the puck.
  function face(b, r, ink) {
    if (!b.tick) { CW.drawIcon(x, b.icon, b.x, b.y, r * 1.05, ink); return; }
    CW.drawIcon(x, b.icon, b.x, b.y - r * .2, r * .86, ink); caps(false); x.font = font('600', b.r >= 50 * k() ? 15 : 12); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(b.label, b.x, b.y + r * .48);
  }
  // how every marble and round card is painted: its own colour, lighter toward the top left (Flat look: plain)
  function ballFill(g, bx, by, r, c) { const pc = hx(c), f = g.createRadialGradient(bx - r * .3, by - r * .35, r * .05, bx, by, r); f.addColorStop(0, mix(pc, [255, 255, 255], .35 * GLOSS)); f.addColorStop(1, mix(pc, [0, 0, 0], .1 * GLOSS)); return f; }
  // v1.1.421 (Ofir 2026-12-26 02:54, 03:09): Display > Dome (js/circle-dome.js): marbles and coins look curved in their own color, in place of the soft shade
  // above, which stays with the dome Off; and the round screen's rim is shaded over each circle, in that circle's color, before its writing goes on
  const domeOf = () => GLOSS ? getSet('dome') : 0; let GLASS = null;   // GLASS: where the round screen's own circle is in what is being drawn, or null
  const overGlass = (bx, by, r, c, still) => { if (GLASS) window.CIRCLE_DOME.lay(x, GLASS.x, GLASS.y, GLASS.r, bx, by, r, c, domeOf(), still); };
  function fillBall(bx, by, r, c, own, still, coin) {   // on the path of its circle. own: how much of the dome is on, 1 for all; it goes as a marble becomes a screen. still: see lay()
    const v = domeOf(), a0 = x.globalAlpha; own = own === undefined ? 1 : own; x.fillStyle = v && own === 1 ? c : ballFill(x, bx, by, r, c); x.fill(); x.shadowColor = 'transparent';
    if (v && own > 0) { x.globalAlpha = a0 * own; window.CIRCLE_DOME.ball(x, bx, by, r, c, v, 2 * r * DPR, coin); x.globalAlpha = a0; } overGlass(bx, by, r, c, still);
  }
  function arcFill(ax, ay, r, fill) {   // the arc's circle, shaded as a marble
    const pc = hx(fill), dark = (.2126 * pc[0] + .7152 * pc[1] + .0722 * pc[2]) / 255 < .25, g = x.createRadialGradient(ax - r * .3, ay - r * .35, r * .05, ax, ay, r);
    g.addColorStop(0, mix(pc, [255, 255, 255], (dark ? .1 : .35) * GLOSS)); g.addColorStop(1, mix(pc, [0, 0, 0], (dark ? 0 : .1) * GLOSS)); return g;
  }
  // v1.1.410 (Ofir 10:58: 'draw for a second the circle that it belongs to, and in our animation, include that circle as part of the zoom in'): the
  // whole circle of the next screen's bottom arc grows with the tapped marble, e going from 0 to 1, until only its top is left inside. behind: the part of
  // it outside the marble, drawn before the marble; it goes as the marble becomes the screen. Back runs it the other way
  function zoomArc(b, r, fill, e, behind) {
    const ar = ARC.r * r, ay = b.y + (ARC.top + ARC.r) * r, a0 = x.globalAlpha, a = Math.min(1, e / ARC.zoom_in) * (behind ? 1 - easeOut(Math.max(0, Math.min(1, (e - ARC.zoom_out[0]) / (ARC.zoom_out[1] - ARC.zoom_out[0])))) : 1); if (a <= 0) return;
    x.save(); if (!behind) { x.beginPath(); x.arc(b.x, b.y, r * (1 - ARC.edge_px / 195), 0, Math.PI * 2); x.clip(); }
    x.globalAlpha = a0 * a; x.beginPath(); x.arc(b.x, ay, ar, 0, Math.PI * 2); x.fillStyle = arcFill(b.x, ay, ar, fill); x.fill(); overGlass(b.x, ay, ar, fill); x.restore();
  }
  // v1.1.414 (Ofir 11:47: "the back arrow should tell you which page you're going back to"): the arc shows where it leads, the two
  // eyes for Home and the page's name for any other (shared/menu.js bottom_arc.pages), and the arc has that page's own colour
  const leads = () => { const to = stack[stack.length - 1 - (cur.backOver || 0) - 1] || 'home', n = MENU.bottom_arc.pages[to]; if (n === undefined) throw new Error('shared/menu.js bottom_arc.pages: ' + to); return { to, name: n }; };
  const pairOf = c => { if (c === null || c === undefined) return [NAVY, BACK_C]; if (Array.isArray(c)) return c; const P = pal(); return P[c % P.length]; };   // a page's own pair, from its tint
  const alike = (a, b) => { const p = hx(a), q = hx(b); return Math.hypot(p[0] - q[0], p[1] - q[1], p[2] - q[2]) < ARC.alike; };
  function arcPair(n) {   // the pair of the arc on the screen at this place in the stack
    const L = n === undefined ? stack.length - 1 : n, own = pairOf(tints[L]); if (L < 1) return [own[1], own[0]];
    const to = pairOf(tints[L - 1 - (n === undefined && cur.backOver || 0)]); return alike(to[0], own[0]) ? [to[1], to[0]] : to;
  }
  function backTo(cx, y, room, ink) {   // v1.1.421 (Ofir 2026-12-26 03:30: no arrows): alone in the middle of the room there is; a long name gets smaller letters, then a second line, never a wider arc
    x.fillStyle = ink; if (!leads().name) { HE.small(x, cx, y, ARC.eyes_px * k(), ink, arcPair()[0]); return; }
    let rows = [leads().name], w = 0; x.textAlign = 'center'; caps(false); for (const px of ARC.word_steps) { x.font = font('600', px); w = x.measureText(rows[0]).width; if (w <= room) break; }
    if (w > room) rows = balance(rows[0], room); rows.forEach((t, i) => x.fillText(t, cx, y + (i - (rows.length - 1) / 2) * 15 * k()));
  }
  function drawArc(b, cx, cy, R) {
    const [fill, on] = arcPair(), own = pairOf(tints[stack.length - 1]), go2 = [own[1], own[0]];
    const e = Math.max(0, Math.min(1, b.rise === undefined ? 1 : b.rise)); if (e <= 0) return;
    x.save(); x.beginPath(); x.arc(cx, cy, R - EDGE() * R / (D / 2), 0, Math.PI * 2); x.clip();   // v1.1.402 (Ofir 09:26): the circle's own colour stays as a stroke all the way round, across the arc too
    if (GLOSS && !busy()) { x.shadowColor = '#0a101e66'; x.shadowBlur = 14; x.shadowOffsetY = -2; }
    x.beginPath(); x.arc(b.x, b.y, b.r, 0, Math.PI * 2); x.fillStyle = arcFill(b.x, b.y, b.r, fill); x.fill(); x.shadowColor = 'transparent'; overGlass(b.x, b.y, b.r, fill);
    const f = ARC.word_fade, a = b.word !== undefined ? b.word : Math.max(0, Math.min(1, (e - f[0]) / (f[1] - f[0]))), top = b.y - b.r, my = (top + cy + R) / 2;
    x.globalAlpha = a; x.strokeStyle = x.fillStyle = on;
    if (cur.arcGo) {   // two halves, as on the puck: where Back leads, and the word of what else there is to do, in the screen's own pair turned round
      const cut = ARC.split * R;
      x.save(); x.beginPath(); x.arc(b.x, b.y, b.r, 0, Math.PI * 2); x.clip(); x.beginPath(); x.rect(cx + cut, top, R, b.r); x.clip(); x.globalAlpha = 1; x.fillStyle = arcFill(b.x, b.y, b.r, go2[0]); x.fillRect(cx + cut, top, R, b.r); overGlass(b.x, b.y, b.r, go2[0]); x.restore();
      const y2 = my + .02 * R; backTo(cx + cut - .22 * R - cut / 2 - .015 * R, y2, .38 * R + cut, on);
      caps(false); x.textAlign = 'center'; x.font = font('600', ARC.word_px); x.fillStyle = go2[1]; x.fillText(cur.arcGo.word, cx + (cut + .48 * R) / 2, y2);
      x.strokeStyle = go2[1]; x.lineWidth = ARC.split_line * k(); x.beginPath(); x.moveTo(cx + cut, top); x.lineTo(cx + cut, cy + R); x.stroke(); }
    else backTo(cx, my, 2 * Math.sqrt(Math.max(0, R * R - (my + 8 * k() - cy) ** 2)) - 24 * k(), on);
    x.restore(); x.globalAlpha = 1;
  }
  function factoryReset() {
    for (const st of [localStorage, sessionStorage]) { try { for (const key of Object.keys(st)) if (key.startsWith('phraseToSeed.')) st.removeItem(key); } catch (e) {} }
    location.replace(location.pathname);   // a fresh load, with nothing in the address after the page's own name
  }
  const inertia = () => Math.max(1, Math.min(5, getSet('inertia') | 0)) - 1;
  // v1.0.344 (Ofir 02:20): a quick double tap zooms in by a step, 30% unless Settings says otherwise
  const STEPS = [10, 20, 30, 50, 100, 200];
  const tapStep = () => { const v = getSet('tapzoom'); return STEPS.includes(v) ? v : 30; };
  function nextStep() {
    const v = STEPS[(STEPS.indexOf(tapStep()) + 1) % STEPS.length]; putSet('tapzoom', v);
    const b = balls.find(q => q.label === 'Double-tap zoom'); if (b) b.note = '+' + v + '%';
  }
  // v1.0.346 (Ofir 02:21): Colors in the circle. Each palette pair is a marble in its own colours; tap one to change it.
  let cw = null, cwi = 0, made = null, madeFrom = 'Open Color', madeNames = '';
  // v1.0.370 (Ofir 03:26): Colors works as on the puck: Palettes, Make one, My colors. The presets are the puck's own.
  const PRESETS = [
    { name: 'Pastels', base: null },
    { name: 'Nord', pairs: [['#D8DEE9', '#2E3440'], ['#88C0D0', '#2E3440'], ['#A3BE8C', '#2E3440'], ['#EBCB8B', '#2E3440'], ['#D08770', '#2E3440'], ['#B48EAD', '#2E3440'], ['#81A1C1', '#2E3440']] },
    { name: 'Catppuccin', pairs: [['#B4BEFE', '#1E1E2E'], ['#89DCEB', '#1E1E2E'], ['#F5C2E7', '#1E1E2E'], ['#A6E3A1', '#1E1E2E'], ['#F9E2AF', '#1E1E2E'], ['#FAB387', '#1E1E2E'], ['#CBA6F7', '#1E1E2E']] },
    { name: 'Solarized', pairs: [['#EEE8D5', '#002B36'], ['#2AA198', '#FDF6E3'], ['#268BD2', '#FDF6E3'], ['#859900', '#FDF6E3'], ['#B58900', '#FDF6E3'], ['#CB4B16', '#FDF6E3'], ['#6C71C4', '#FDF6E3']] },
    { name: 'Dracula', pairs: [['#BD93F9', '#282A36'], ['#8BE9FD', '#282A36'], ['#FF79C6', '#282A36'], ['#50FA7B', '#282A36'], ['#F1FA8C', '#282A36'], ['#FFB86C', '#282A36'], ['#FF5555', '#282A36']] }];
  const presetPairs = p => p.pairs ? p.pairs.map(q => q.slice()) : (window.APP_PALETTE ? window.APP_PALETTE.defaults() : pal());
  const presetBase = p => p.pairs ? p.pairs[0].slice() : DEFAULT_BASE.slice();
  let livePal = null;
  // v1.0.370 (Ofir 03:41): on a screen no two marbles share a colour, and none takes the screen's own colour. Each
  // marble keeps its usual colour when it's free; otherwise it takes the next one that isn't used yet. Colours that look
  // the same (the same light shade) count as one.
  // v1.1.376 (Ofir 03:52): "different" means different to the eye: two light colours closer than 25 (redmean
  // distance) count as the same. If the palette runs out of colours that look different, the extra marbles take colours
  // from the default palette.
  const rgbOf = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
  function looksSame(a, b) { const p = rgbOf(a), q = rgbOf(b), rm = (p[0] + q[0]) / 2, dr = p[0] - q[0], dg = p[1] - q[1], db = p[2] - q[2]; return Math.sqrt((2 + rm / 256) * dr * dr + 4 * dg * dg + (2 + (255 - rm) / 256) * db * db) < 25; }
  // v1.1.398: a marble's colours remember which palette colour they are and which look, so a palette picked in Colors
  // recolours the screens already open too (Ofir 08:31: "it looks like the palettes are not doing anything": the
  // Palettes screen and the ones under it kept the old palette's colours until they were opened again)
  const lookOf = (q, inv, ci) => { const c = inv ? [q[1], q[0]] : [q[0], q[1]]; if (ci !== undefined) { c.ci = ci; c.inv = inv; } return c; };
  function repaint(c) { const P = pal(); return Array.isArray(c) && c.ci !== undefined ? lookOf(P[c.ci % P.length], c.inv, c.ci) : c; }
  function tintBalls() {
    const P = pal(), n = P.length, th = theme(), used = [];
    const extra = (window.APP_PALETTE && window.APP_PALETTE.defaults && window.APP_PALETTE.defaults()) || [];
    const taken = c => used.some(u => looksSame(u, c));
    used.push(th ? th.paper : NAVY);   // never the screen's own colour (Home is the base dark blue)
    for (const b of balls) if (b.pair && !b.dot) used.push(b.pair[0]);
    // v1.1.394 (Ofir 07:30): each screen mixes the two looks at random, a palette colour with its ink, or the same pair
    // inverted (the ink colour with the light colour on it). A marble keeps its look while the screen is open and when
    // you come back to it; a screen with two or more marbles always shows both looks.
    const free = balls.filter(b => !(b.back || b.pair || b.dot));
    if (free.some(b => b.inv === undefined)) {
      free.forEach(b => { if (b.inv === undefined) b.inv = Math.random() < .5; });
      if (free.length >= 2 && free.every(b => b.inv === free[0].inv)) free[Math.floor(Math.random() * free.length)].inv = !free[0].inv;
    }
    for (const b of free) {
      let ci = (b.c || 0) % n, tries = 0, inv = !!b.inv;
      while (taken(lookOf(P[ci], inv)[0]) && taken(lookOf(P[ci], !inv)[0]) && tries++ < n) ci = (ci + 1) % n;
      if (taken(lookOf(P[ci], inv)[0]) && !taken(lookOf(P[ci], !inv)[0])) inv = !inv;   // the other look, when this one is taken
      let shown = lookOf(P[ci], inv, ci);
      if (taken(shown[0])) { const f = extra.find(q => !taken(q[0])); if (f) shown = f; }
      b.ci = ci; b.shown = shown; used.push(shown[0]);
    }
  }
  function usePalette(base, pairs) {
    const A = window.APP_PALETTE; if (A && A.use) A.use(pairs); else if (A) A.save(pairs);
    livePal = pairs.map(q => q.slice()); saveBase(base); circGrad = null;
    tints = tints.map(repaint); lastPress = repaint(lastPress);
    for (const sv of saved) if (sv) { sv.tint = repaint(sv.tint); for (const b of sv.balls) b.pair = repaint(b.pair); }
    tintBalls();
  }
  // the preset on now, by its colours, so it is marked from the first look (it was marked only after a tap)
  const samePairs = (a, b) => a.length === b.length && a.every((q, i) => q[0].toUpperCase() === b[i][0].toUpperCase() && q[1].toUpperCase() === b[i][1].toUpperCase());
  const presetOn = () => PRESETS.findIndex(p => samePairs(presetPairs(p), pal()));
  function pickPreset(i) { const p = PRESETS[i]; usePalette(presetBase(p), presetPairs(p)); for (const b of balls) if (b.preset !== undefined) b.quiet = b.preset !== i; }
  const hex2 = v => Math.round(v).toString(16).padStart(2, '0');
  function hsv(h, s1, v1) { const f = n => { const k2 = (n + h / 60) % 6; return v1 - v1 * s1 * Math.max(0, Math.min(k2, 4 - k2, 1)); }; return '#' + [f(5), f(3), f(1)].map(q => hex2(q * 255)).join('').toUpperCase(); }
  const pairFromHue = h => [hsv(h, .18, .92), hsv(h, .5, .24)];   // a soft light colour and a deep ink of the same hue, as on the puck
  let makeHue = 0;
  function makePal() { made = []; for (let i = 0; i < 7; i++) made.push(pairFromHue((makeHue + i * 137) % 360)); }   // the golden angle: neighbours never alike
  let myc = 0;
  function mycSync() { const big = balls.find(b => b.big); if (big && cw) { big.pair = cw[myc]; big.note = myc === 0 ? 'Color 1 of ' + cw.length + ', the base' : 'Color ' + (myc + 1) + ' of ' + cw.length; } }
  function mycHue(h) { if (!cw) return; const q = h === -1 ? ['#D9D4CC', '#2B2620'] : h === -2 ? ['#E6E6E6', '#222222'] : pairFromHue(h); cw[myc][0] = q[0]; cw[myc][1] = q[1]; mycSync(); }
  function mycStep(d) { if (!cw) return; myc = (myc + d + cw.length) % cw.length; mycSync(); }
  function mycAdd() { if (!cw || cw.length >= 13) return; cw.push(pairFromHue((cw.length * 137) % 360)); myc = cw.length - 1; mycSync(); }
  function mycRemove() { if (!cw || cw.length <= 3 || myc === 0) return; cw.splice(myc, 1); if (myc >= cw.length) myc = cw.length - 1; mycSync(); }
  // v1.1.421 (Ofir 2026-12-26 03:31: no arrows): the whole palette as dots over the big color, the one shown bigger (shared/styles.js palette_dots). Swipe sideways, or tap a dot
  const PD = ST.palette_dots, mycGap = () => Math.min(PD.gap, PD.room / cw.length), SWIPE = 24;
  function mycDots(g, cx, cy, R) { if (!cw) return; cw.forEach((q, i) => { g.beginPath(); g.arc(cx + (i - (cw.length - 1) / 2) * mycGap() * R, cy + PD.y * R, (i === myc ? PD.on : PD.r) * R, 0, Math.PI * 2); g.fillStyle = q[0]; g.fill(); g.lineWidth = k(); g.strokeStyle = q[1]; g.stroke(); }); }
  function mycSwipe(dx, dy) { if (Math.abs(dx) <= SWIPE * k() || Math.abs(dx) < Math.abs(dy)) return false; mycStep(dx < 0 ? 1 : -1); return true; }
  function mycGrab(a, b) {
    const R = D / 2; if (!cw || Math.hypot(a - W / 2, b - H / 2) > .78 * R) return null;
    return { move() {}, up(q, c, lost) { if (lost || mycSwipe(q - a, c - b) || Math.hypot(q - a, c - b) > 9 || Math.abs(c - H / 2 - PD.y * R) > .1 * R) return; const i = Math.round((q - W / 2) / (mycGap() * R) + (cw.length - 1) / 2); if (i >= 0 && i < cw.length) mycStep(i - myc); } };
  }
  function mycPick() { if (!cw) return; cwi = myc; pickColor(0); }
  const CT = () => (window.WALLET_UI && window.WALLET_UI.colorTools) || null;
  function startColors() { cw = null; }
  function contrastLine(q) { const t = CT(); if (!t) return ''; const c = t.contrast(q[0], q[1]); return c < 7 ? 'Contrast ' + c.toFixed(1) + ' to 1: QR codes need about 7 to 1' : 'Contrast ' + c.toFixed(1) + ' to 1: QR codes scan well'; }
  let picker = null;
  function pickColor(k) {
    const q = cw && cw[cwi]; if (!q) return;
    if (!picker) { picker = document.createElement('input'); picker.type = 'color'; picker.style.cssText = 'position:fixed;left:50%;top:50%;width:1px;height:1px;opacity:0;border:0;padding:0'; root.append(picker); }
    picker.value = q[k]; picker.oninput = () => { q[k] = picker.value.toLowerCase(); if (stack[stack.length - 1] === 'mycol') mycSync(); else redraw(); };
    picker.click();
  }
  async function rollPalette() {
    const t = CT(); if (!t) return; made = null; madeNames = 'Loading…'; redraw();
    try {
      const hues = (await t.loadSet(madeFrom)).slice(), pick = [];
      while (pick.length < 7 && hues.length) pick.push(hues.splice(Math.floor(Math.random() * hues.length), 1)[0]);
      made = pick.map(h => { const pp = h.light[Math.random() < .5 ? 0 : 1]; let kk = h.dark.find(d => t.contrast(pp, d) >= 7) || h.dark[0]; for (let n = 0; t.contrast(pp, kk) < 7 && n < 20; n++) kk = t.deeper(kk); return [pp, kk]; });
      madeNames = pick.map(h => h.name).join(', ');
    } catch (e) { madeNames = 'Couldn’t load the color set'; }
    if (stack[stack.length - 1] === 'make') show();
  }
  // v1.1.395 (Ofir 07:38): the menus come from shared/menu.js, the one place the web app and the puck both read: each
  // screen's marbles in order, their words, sizes and looks, and which build shows each. Only what a marble does is here.
  function menuBalls(id, does) {
    const sc = MENU.screens[id]; if (!sc) return [];
    return sc.items.filter(i => i.on.includes('web')).map(i => {
      const d = i.pick ? { act: b => pickAt(i.pick, b) } : i.toggle ? { note: toggleWord(i.toggle), act: () => flip(i.toggle, i.label) } : does[i.id]; if (!d) throw new Error('shared/menu.js: ' + id + ' > ' + i.id + ' has nothing to do on the web');
      return { label: i.label, r: i.r, c: lookIndex(i.look[0]), inv: !!i.look[1], ...(i.pick ? { pick: i.pick, now: true } : {}), ...d };
    });
  }
  // the 26 colors of My colors' ring: hues every 15 degrees, then a warm grey and a grey, spread 10 degrees apart from
  // 125 degrees left of the top round to 125 degrees right of it
  const MYCOL_RING = [0, 15, 30, 45, 60, 75, 90, 105, 120, 135, 150, 165, 180, 195, 210, 225, 240, 255, 270, 285, 300, 315, 330, 345, -1, -2]
    .map((h, i) => { const a = (-125 + i * 10) * Math.PI / 180; return [.86 * Math.sin(a), -.86 * Math.cos(a), h]; });
  const S = {
    home: () => ({ zoom: 1.1, title: menuTitle('home'), sub: txt() ? 'A wallet is open' : 'Your words make the wallet', eyes: true, balls: txt()
      ? menuBalls('home_open', { wallet: { go: 'wallet' }, create_again: { go: 'replace', pre: () => { after = 'create'; } }, have_again: { go: 'replace', pre: () => { after = 'have'; } },
          scan_watch: { go: 'scan', pre: scanPre }, settings: { go: 'settings' } })
      : menuBalls('home', { create: { go: 'create' }, have: { go: 'have' }, scan_watch: { go: 'scan', pre: scanPre }, settings: { go: 'settings' } }) }),
    // v1.0.370 (Ofir 03:26): Colors as on the puck: no title, the palette as a row of dots, and three ways to change it
    colors: () => ({ zoom: 1.2, title: menuTitle('colors'), dots: () => [curBase()].concat(pal()), dotsY: -.55, balls: menuBalls('colors', {
      palettes: { go: 'palettes' },
      make: { go: 'make', pre: () => { makeHue = Math.floor(Math.random() * 360); makePal(); } },
      mine: { go: 'mycol', pre: () => { cw = [curBase()].concat(pal().map(q => q.slice())); myc = 0; } } }) }),
    palettes: () => ({ zoom: 1.45, title: 'PALETTES', foot: 'Tap one to try it. Back keeps the one on now', balls: PRESETS.map((p, i) => ({ label: p.name, r: 46, pair: presetBase(p), preset: i, quiet: presetOn() !== i, act: () => pickPreset(i) })) }),
    make: () => ({ zoom: 1.35, title: 'MAKE A PALETTE', sub: 'Seven colors spread round the wheel from one', dots: () => made || [], dotsY: -.38, balls: [
      { label: 'Keep it', r: 54, c: 0, act: () => { if (made) { usePalette(made[0].slice(), made.map(q => q.slice())); goBack(); } } },
      { label: 'Another', r: 48, c: 2, act: () => { makeHue = (makeHue + 47) % 360; makePal(); } }] }),
    // My colors: each colour in turn, big in the middle; tap a colour on the rim to change it, or the big one for any colour
    // v1.1.397 (Ofir 08:04): no Done: the bottom arc is Back, and it keeps the colors as they are. The ring of colors runs
    // round the top and sides only, so the bottom arc has the bottom of the circle to itself.
    mycol: () => ({ zoom: .98, title: '', paint: mycDots, grab: mycGrab, backAct: () => { if (cw) { usePalette(cw[0].slice(), cw.slice(1).map(q => q.slice())); } goBack(); }, balls: MYCOL_RING.map(([fx, fy, h]) => ({ label: h >= 0 ? 'Hue ' + h : h === -1 ? 'Warm grey' : 'Grey', dot: true, rf: .07, fix: [fx, fy], pair: h >= 0 ? [hsv(h, .4, .9), hsv(h, .5, .24)] : h === -1 ? ['#D9D4CC', '#2B2620'] : ['#E6E6E6', '#222222'], act: () => mycHue(h) }))
      .concat([
        { label: 'Aa', big: true, rf: .29, fix: [0, -.05], pair: (cw && cw[myc]) || DEFAULT_BASE, note: (cw && myc > 0) ? 'Color ' + (myc + 1) + ' of ' + cw.length : 'Color 1 of ' + (cw ? cw.length : 1) + ', the base', act: mycPick },
        { label: '+', rf: .1, fix: [-.18, .42], c: 3, act: mycAdd }, { label: '−', rf: .1, fix: [.18, .42], c: 3, act: mycRemove }]) }),
    scan: () => ({ zoom: 1.35, title: 'SCAN', foot: camMsg, footLow: true, balls: [] }),
    // v1.0.327 (Ofir 23:00): Settings as on the puck. Colors moved here from the first screen.
    settings: () => ({ zoom: 1.7, title: menuTitle('settings'), balls: menuBalls('settings', {
      display: { go: 'display' }, interaction: { go: 'interaction' }, screensaver: { go: 'saver' }, colors: { go: 'colors', pre: startColors }, factory_reset: { go: 'reset' },
      offline: { go: 'offline' }, sound_test: { go: 'sound_test' },
      phrase_or_seed: { go: 'phrase_or_seed' }, why_safe: { go: 'why_safe' }, verify: { go: 'verify' },
      about: { go: 'about' }, classic: { act: classic } }) }),
    display: () => ({ zoom: 1.3, title: menuTitle('display'), sub: MENU.screens.display.sub, balls: menuBalls('display', {
      face: { go: 'face' }, tapzoom: { note: '+' + tapStep() + '%', act: nextStep } }) }),
    face: () => ({ zoom: 1.25, title: '', eyes: true, checks: MENU.screens.face.checks, grab: grabCheck, balls: [] }),   // v1.1.416 (Ofir 02:09): one page of check boxes, with him at the top to see each change
    // v1.1.401 (Ofir 09:11): how the marbles move under a finger has its own place, out of Display
    interaction: () => ({ zoom: 1.3, title: menuTitle('interaction'), sub: MENU.screens.interaction.sub, balls: menuBalls('interaction', {
      inertia: { note: String(inertia() + 1), act: nextInertia },
      gravity: { note: pullText(getSet('fall_time')), go: 'gravity' },
      fall: { note: fall().toFixed(2) + ' s', go: 'fall' },
      elasticity: { note: elastic().toFixed(1), go: 'elasticity' } }) }),
    fall: () => ({ zoom: 1.3, title: 'FALL TIME', sub: 'From the top of the circle to the bottom', wheels: [FALL_ROW], balls: [TRY] }),
    gravity: () => ({ zoom: 1.3, title: 'GRAVITY', sub: 'More pull makes a shorter fall', wheels: [PULL_ROW], balls: [TRY] }),
    elasticity: () => ({ zoom: 1.3, title: 'ELASTICITY', sub: 'How much of its height a bounce gives back', wheels: [ELASTIC_ROW], balls: [TRY] }),
    // v1.1.394 (Ofir 07:20): Screensaver is the puck's wheel screen, and the sleep sounds are gone (Ofir 07:32)
    saver: () => ({ zoom: 1.3, title: menuTitle('screensaver'), wheels: SAVER_ROWS, balls: [] }),
    // v1.1.394 (Ofir 07:37): a factory reset, for the cleanest start: it removes everything this page keeps on this phone
    // (every key that starts with phraseToSeed.) and opens the page again, as on its first day
    reset: () => ({ zoom: 1.3, title: menuTitle('factory_reset'), sub: MENU.screens.factory_reset.sub_web, balls: menuBalls('factory_reset', { reset_all: { act: factoryReset } }) }),
    about: () => ({ zoom: 1.3, title: 'ABOUT', lines: ['Phrase to seed', (typeof PAGE_VERSION !== 'undefined' ? PAGE_VERSION : ''), 'Open source, every library pinned to its exact version with hashes'], balls: [] }),
    create: () => ({ zoom: 1.2, title: 'CREATE A WALLET', sub: 'On this phone', balls: [
      { label: 'Any text', note: 'a poem or your own words', r: 92, c: 2, go: 'any' },
      { label: 'Mnemonic phrase', r: 68, c: 5, go: 'mnem' }] }),
    any: () => ({ zoom: 1.3, title: 'ANY TEXT', sub: 'Make a poem, or type your own words', balls: [
      { label: 'Make a poem', r: 90, c: 0, go: 'poem', pre: () => { clearBox(); gen(); } },
      { label: 'Type my own', r: 66, c: 3, go: 'type', pre: clearBox },
      { label: 'Hidden wallet', r: 52, c: 7, go: 'hidden', pre: () => HW.open() }] }),
    poem: () => ({ zoom: 1.65, title: 'YOUR POEM', lines: txt().split('\n'), tapWord: n => CP.open(n), foot: 'Tap a word to change it. A changed poem is a different seed, so write it down as it ends up.', balls: [
      { label: 'Use this poem', r: 76, c: 0, go: 'wallet' },
      { label: 'Another poem', r: 58, c: 6, act: () => { gen(); redraw(); } }] }),
    type: () => ({ zoom: 2, title: 'YOUR WORDS', sub: 'Any text works. Each change makes a different seed.', editor: true, balls: [
      { label: 'Use these words', r: 68, c: 0, act: useTyped }] }),
    mnem: () => ({ zoom: 1.25, title: 'MNEMONIC PHRASE', sub: 'Standard BIP39 words', balls: [
      { label: '12 words', r: 86, c: 5, go: 'words', pre: () => newWords(128) },
      { label: '24 words', r: 64, c: 1, go: 'words', pre: () => newWords(256) }] }),
    words: () => ({ zoom: 1.75, title: words.split(' ').length + ' WORDS', grid: words.split(' '), foot: 'Write the words down in this order.', balls: [
      { label: 'Use these words', r: 74, c: 0, go: 'wallet', pre: () => { clearBox(); setBox(words); } },
      { label: 'New words', r: 56, c: 5, act: () => { newWords(words.split(' ').length === 24 ? 256 : 128); redraw(); } }] }),
    // A wallet is open and the person starts another: the same warning as the X on the poem card, before anything goes
    replace: () => ({ zoom: 1.35, title: 'START ANOTHER WALLET?', mood: 'care', sub: 'This removes the open poem, its BIP39 words and its addresses from this page. Make sure you have written down anything you need.', balls: [
      { label: 'Remove and go on', r: 74, c: 1, act: () => { if (window.APP_CLEAR) window.APP_CLEAR(); HW.clear(); stack = ['home', after]; tints = [null, null]; saved = []; show(); } }] }),
    have: () => ({ zoom: 1.2, title: 'I HAVE A WALLET', sub: 'Your phrase, poem or BIP39 words', balls: [
      { label: 'Type my words', r: 88, c: 3, go: 'type', pre: clearBox },
      { label: 'Scan a QR code', r: 64, c: 1, go: 'scan', pre: scanPre }] }),
  };

  // v1.1.403 (Ofir 09:39): the open wallet's screens, in js/circle-wallet.js: they stay in the circle, not on the old page
  const CW = window.CIRCLE_WALLET ? window.CIRCLE_WALLET({
    hx: c => hx(c), mix: (a, b, t) => mix(a, b, t), font: (w, p) => font(w, p), k: () => k(), wrap: (t, m) => wrap(t, m), txt, pal: () => pal(), getSet, putSet, menuBalls, menuTitle,
    wheel: { step: WE.step_deg, size: a => wheelSize(a), ink: a => wheelInk(a, WE) }, gloss: () => GLOSS, ball: (g, bx, by, r, c) => ballFill(g, bx, by, r, c),
    dpr: () => DPR, still: () => atRest(), dt: () => lastDt, theme: () => theme() || { paper: NAVY, ink: BACK_C }, soft: () => { const t = theme(); return t ? mix(hx(t.paper), hx(t.ink), .7) : '#a3afc9'; }, lightInk: () => BACK_C,
    circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), screen: () => stack[stack.length - 1], up: () => visible(), pairNow: () => { const t = theme(); return t ? [t.paper, t.ink] : [NAVY, BACK_C]; },
    setTint: p => { tints[stack.length - 1] = p; }, redraw: all => { if (all) sync(); else redraw(); }, into: (n, l) => into(n, l), back: () => goBack(), scanFor: f => { camMsg = ''; scanTo = f; },
    home: news => { startAt(); if (news) tell(news, 'good'); }, says: (...a) => says(...a), hid: () => HW,
    dropUnder: n => { stack.splice(-1 - n, n); tints.splice(-1 - n, n); saved.splice(stack.length - 1, n); },   // the n screens under this one go, so Back passes them by
    repair: (coin, pair) => { const b = balls.find(q => q.coin === coin); if (b) b.pair = pair; },
    tick: (l, i) => tick(l, i), note: (l, t) => { const b = balls.find(q => q.label === l); if (b) b.note = t; }, player: o => SO.player(o),
    said: t => say(t),
  }) : null;
  function tick(label, icon) { const b = balls.find(q => q.label === label); if (!b) return; const was = b.icon0 || b.icon; b.icon0 = was; b.icon = icon; clearTimeout(b.tickT); b.tickT = setTimeout(() => { b.icon = was; }, 1200); }
  function say(t) { if (!sayer) { sayer = document.createElement('div'); sayer.setAttribute('aria-live', 'polite'); sayer.style.cssText = 'position:absolute;width:1px;height:1px;overflow:hidden;opacity:0;pointer-events:none'; root.append(sayer); } sayer.textContent = t; }
  let sayer = null; if (CW) Object.assign(S, CW.screens);
  // v1.1.405 (Ofir 09:38): changing a word of the poem, in js/circle-poem.js
  const PART = {
    hx: c => hx(c), mix: (a, b, t) => mix(a, b, t), font: (w, p) => font(w, p), k: () => k(), balance: (t, m) => balance(t, m), txt, drum: (...a) => drum(...a), dt: () => lastDt, theme: () => theme() || { paper: NAVY, ink: BACK_C },
    soft: () => { const t = theme(); return t ? mix(hx(t.paper), hx(t.ink), .7) : '#a3afc9'; }, circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), screen: () => stack[stack.length - 1], under: () => stack[stack.length - 2], up: () => visible(),
    open: n => { const t = theme(); go(n, t ? [t.paper, t.ink] : [NAVY, BACK_C]); }, back: () => goBack(), dropUnder: n => { stack.splice(-1 - n, n); tints.splice(-1 - n, n); saved.splice(stack.length - 1, n); }, said: t => say(t),
    wrap: (t, m) => wrap(t, m), menuLabel: id => MENU.screens.settings.items.find(q => q.id === id).label, redraw: () => sync(), tick: (l, i) => tick(l, i), icons: () => (window.WALLET_UI || {}).icons || {}, edge: () => W / 2, wheel: { step: WE.step_deg, size: a => wheelSize(a), ink: a => wheelInk(a, WE) },
    note: (l, t) => { const b = balls.find(q => q.label === l); if (b) b.note = t; }, focus: () => { if (fields[0]) fields[0].el.focus({ preventScroll: true }); }, scanFor: f => { camMsg = ''; scanTo = f; },
  };
  Object.assign(PART, { into: (n, l) => into(n, l), home: n => startAt(n), says: (...a) => says(...a), lightInk: () => BACK_C });
  const HW = window.CIRCLE_HIDDEN(PART); Object.assign(S, HW.screens);   // v1.1.414: the hidden wallet and the passphrase
  const CP = window.CIRCLE_POEM(PART), PG = window.CIRCLE_PAGES(PART), SO = window.CIRCLE_SOUND(PART);   // the word wheel, the pages to read, and the Sound test
  Object.assign(S, CP.screens, PG.screens, SO.screens);

  /* ---------- what the marbles do ---------- */
  let after = 'create';
  function replaceThen(name) { after = name; go('replace'); }
  function gen() { const g = $('a_go'); if (g) g.click(); }
  function clearBox() { if (txt() && window.APP_CLEAR) window.APP_CLEAR(); }
  function setBox(v) { const t = $('a_txt'); if (!t) return; t.value = v; t.dispatchEvent(new Event('input', { bubbles: true })); }
  function newWords(bits) { const H = window.HIU; if (H && H.generateMnemonic) words = H.generateMnemonic(H.wordlist, bits); }
  let pendingScan = false;
  // v1.0.354 (Ofir 03:07): scanning is a screen of the circle, with the camera in a round window in the middle of it.
  // Any QR code goes into the phrase box (a watch key, BIP39 words or a private key), as the old scan sheet did, and a
  // code in several parts is read part by part. No Zoom button: the code is read as it is.
  let camView = null, camBox = null, camJoin = null, camMsg = '';
  function scan() {
    const U = window.WALLET_UI;
    if (!(U && U.camera)) { if (U && U.scanIntoBox) { pendingScan = txt(); U.scanIntoBox(); } return; }
    scanPre(); go('scan');
  }
  let scanTo = null;   // v1.1.403: Send scans the address to pay; anything else goes into the phrase box
  function scanPre() { camMsg = ''; scanTo = null; }   // v1.1.379 (Ofir 03:58): no hint text; only progress or a camera problem shows
  function camStart() {
    const U = window.WALLET_UI; if (!U || !U.camera || camView) return;
    camBox = document.createElement('div'); camBox.id = 'cz_cam'; root.append(camBox); placeCam();
    // v1.1.377: the window shows no text, so a camera problem (like no permission) is shown under the circle instead
    try { new MutationObserver(() => { const e = camBox.querySelector('.w_err'); const t = e && e.textContent.trim(); if (t && t !== camMsg) { camMsg = t; redraw(); } }).observe(camBox, { subtree: true, childList: true, characterData: true }); } catch (e) {}
    camJoin = U.camera.joiner(); let last = '', done = false;
    camView = U.camera.view(camBox, text => {
      if (done || !text || text === last) return; last = text;
      const r = camJoin.add(text);
      if (!r.done) { camMsg = 'Read ' + r.have + ' of ' + r.total + ' parts. Keep the camera on the code'; redraw(); return; }
      done = true; const to = scanTo; scanTo = null;
      setTimeout(() => { camStop(); if (to) to(String(r.text).trim()); else { pendingScan = txt(); setBox(String(r.text).trim()); } goBack(); }, 500);
    });
  }
  function camStop() { if (camView) { try { camView.stop(); } catch (e) {} } camView = null; if (camBox) camBox.remove(); camBox = null; }
  function placeCam() {
    if (!camBox) return; const R = D / 2 * uz, d = Math.min(R * 1.25, W - 24, H * .5), cx = W / 2 + panX, cy = H / 2 + panY;   // v1.1.378: centred in the circle
    camBox.style.width = camBox.style.height = d + 'px'; camBox.style.left = (cx - d / 2) + 'px'; camBox.style.top = (cy - d / 2) + 'px';
    camBox.hidden = !!(grow || shrink) || zt < 1;   // v1.1.384: the camera stays on while you pinch
  }
  function ui(name) { const U = window.WALLET_UI; if (U && U[name]) U[name](); }
  function classic() { try { localStorage.setItem(VIEW_KEY, 'classic'); } catch (e) {} showCards(); }
  function colors() { const U = window.WALLET_UI; if (U && U.openColors) U.openColors(); }
  function useTyped() { const v = ed.value.trim(); if (!v) { ed.focus(); return; } if (v !== txt()) setBox(v); into('wallet', 'Use these words'); }

  /* ---------- the stage ---------- */
  let root, cv, x, ed, hits, below, back, W = 0, H = 0, DPR = 1, unit = 390;
  let lastDt = 0, circGrad = null, dimNow = 0, eyeSleep = 0, verEl = null;
  let keys = false;   // true while the person is using a keyboard
  let stack = ['home'], cur = null, balls = [], D = 0, Dfrom = 0, Dto = 0, zt = 1, intro = 1, drag = null, down = null, last = 0, running = false;
  const pal = () => { if (livePal) return livePal; try { const l = window.APP_PALETTE && window.APP_PALETTE.list(); if (l && l.length) return l; } catch (e) {} return [['#C8DDEA', '#1C3340'], ['#EAC8CF', '#411A23'], ['#C8D3EA', '#1C2840'], ['#D7C8EA', '#2C1C40'], ['#DBEAC8', '#31401C'], ['#F0EDC2', '#494612'], ['#C8CCEA', '#1C2040']]; };
  const ease = t => 1 - Math.pow(1 - t, 3);
  const easeBack = t => t * t * (3 - 2 * t);   // v1.1.398 (Ofir 08:32): Back's zoom out starts and ends gently, and takes shared/styles.js zoom.back_ms
  const backLeft = s1 => s1.e0 * (1 - easeBack(s1.t));   // how much of the zoom is left: from e0, where a pinch left the view (1 without one), to 0
  const k = () => unit / 390;                     // marbles and text grow with the circle's base size

  function build() {
    root = document.createElement('div'); root.id = 'cz_app'; root.setAttribute('role', 'dialog'); root.setAttribute('aria-label', 'Phrase to seed');
    cv = document.createElement('canvas'); x = cv.getContext('2d');
    hits = document.createElement('div'); hits.id = 'cz_hits';
    ed = document.createElement('textarea'); ed.id = 'cz_ed'; ed.hidden = true; ed.spellcheck = false; ed.autocapitalize = 'none';
    ed.placeholder = 'Type a phrase, a poem or your BIP39 words'; ed.setAttribute('aria-label', 'Your words');
    below = document.createElement('div'); below.id = 'cz_below'; below.hidden = true;
    // v1.0.363 (Ofir 03:27): the version is a small label of its own in the screen's bottom right corner, inside the
    // phone's safe area and above everything, light with navy letters so it reads on any colour
    // v1.1.408 (Ofir 10:42): and it is back, on the web only: the number of PAGE_VERSION, in the base pair. The puck shows it only in About
    verEl = document.createElement('div'); verEl.id = 'cz_ver'; verEl.textContent = (typeof PAGE_VERSION !== 'undefined' ? PAGE_VERSION : '').replace(/^v/, '');
    root.append(cv, hits, ed, below, verEl); document.body.append(root);
    useBase(curBase());   // v1.0.370: the page and the label take the palette's base pair
    // v1.1.378: the picker and the version label take their looks from shared/styles.js
    try { const pk = ST.picker || {}, off = pk.off || {}, on = pk.on || {}, vl = ST.version_label || {}, css = document.createElement('style');
      // v1.1.380 (Ofir 04:00): the iOS camera picker, on every camera view: plain numbers with nothing behind them; the one in
      // use gets a grey circle and an x after its number
      const I = ' !important';
      css.textContent = '.w_cams{background:none' + I + ';padding:0' + I + ';border:0' + I + ';box-shadow:none' + I + ';gap:' + (pk.gap || 10) + 'px' + I + '}' +
        '.w_camB{width:' + (off.size || 30) + 'px' + I + ';height:' + (off.size || 30) + 'px' + I + ';background:' + (off.background || 'transparent') + I + ';border:0' + I + ';box-shadow:none' + I + ';color:' + (off.colour || '#fff') + I + ';font-size:' + (off.font_px || 12) + 'px' + I + '}' +
        '.w_camB span::after{content:none' + I + '}' +
        '.w_camB.w_sel{width:' + (on.size || 40) + 'px' + I + ';height:' + (on.size || 40) + 'px' + I + ';background:' + (on.background || '#5A5F6ACC') + I + ';color:' + (on.colour || '#fff') + I + ';font-size:' + (on.font_px || 13) + 'px' + I + '}' +
        '.w_camB.w_sel span::after{content:"' + (on.mark || 'x') + '"' + I + '}' +
        '.w_flip{background:' + (off.background || 'transparent') + I + ';color:' + (off.colour || '#fff') + I + '}.w_flip.w_sel{background:' + (on.background || '#5A5F6ACC') + I + ';color:' + (on.colour || '#fff') + I + '}' +
        '#cz_ver{right:calc(' + (vl.inset || 10) + 'px + env(safe-area-inset-right,0px));bottom:calc(' + (vl.inset || 10) + 'px + env(safe-area-inset-bottom,0px));font-size:' + (vl.font_px || 12) + 'px;border-radius:' + (vl.radius || 9) + 'px}';
      document.head.append(css); } catch (e) {}
    back = document.createElement('button'); back.id = 'cz_return'; back.type = 'button'; back.setAttribute('aria-label', 'Back to the circle'); back.title = 'Back to the circle';
    back.innerHTML = '<canvas></canvas>';   // the two eyes, as on the arc that leads to Home; returnSize() draws them
    back.style.background = NAVY; back.style.color = BACK_C;
    returnSize(); addEventListener('resize', returnSize);
    back.onclick = () => { if (visible()) return; try { localStorage.removeItem(VIEW_KEY); } catch (e) {} open(); };
    let backY = null; back.style.touchAction = 'none'; back.addEventListener('pointerdown', e => { backY = e.clientY; back.setPointerCapture?.(e.pointerId); });
    back.addEventListener('pointerup', e => { if (backY !== null && backY - e.clientY > 24 && !visible()) back.onclick(); backY = null; });   // swiped up
    document.body.append(back);
    const track = (e, down) => { look.ptr = { x: e.clientX, y: e.clientY, mouse: e.pointerType === 'mouse', down, t: performance.now() }; };
    addEventListener('pointermove', e => { if (e.pointerType === 'mouse' || (look.ptr && look.ptr.down)) track(e, e.pointerType !== 'mouse' || e.buttons > 0); });
    for (const ev of ['pointerdown', 'keydown', 'wheel']) addEventListener(ev, poke, true); for (const ev of ['mousedown', 'click']) addEventListener(ev, e => { if (waking && e.isTrusted !== false) { e.preventDefault(); e.stopImmediatePropagation(); } }, true); addEventListener('pointermove', e => { if (e.pointerType === 'mouse') poke(e); }, true);
    addEventListener('pointerdown', e => track(e, true)); addEventListener('pointerup', e => track(e, false)); addEventListener('pointercancel', e => track(e, false));
    document.addEventListener('mouseleave', () => { look.ptr = null; });
    cv.addEventListener('pointerdown', pdown); cv.addEventListener('pointermove', pmove); cv.addEventListener('pointerup', pup); cv.addEventListener('pointercancel', e => { touches.delete(e.pointerId); pinch = null; drag = down = null; if (custom) { const q = custom; custom = null; q.up(0, 0, true); } });
    cv.addEventListener('wheel', e => { if (!e.ctrlKey) return; e.preventDefault(); setZoom(uz * Math.exp(-e.deltaY / 200)); }, { passive: false });
    addEventListener('resize', size); addEventListener('keydown', e => { if (e.key === 'Tab' || e.key === 'Enter') keys = true; }, true); addEventListener('pointerdown', () => { keys = false; }, true); addEventListener('keydown', e => { if (e.key === 'Escape' && visible() && !$('w_sheet') && document.activeElement !== ed) goBack(); });
  }
  const visible = () => root && !root.classList.contains('cz_off');
  // v1.1.401 (Ofir 09:08: the bottom arc is "exactly the same everywhere"): on the cards page too, it is the arc of the circle's own size
  function returnSize() {
    const u = Math.min(innerWidth, 480, innerHeight * .62), R = u / 2, q = u / 390, st = document.documentElement.style;
    st.setProperty('--arc-r', ARC.r * R + 'px'); st.setProperty('--arc-h', (1 - ARC.top) * R + 'px');
    const c = back.firstChild, h = ARC.eyes_px * q, w = HE.smallWide(h), z = window.devicePixelRatio || 1; c.width = Math.ceil((w + 2) * z); c.height = Math.ceil((h + 2) * z); c.style.width = c.width / z + 'px'; c.style.height = c.height / z + 'px';
    const g = c.getContext('2d'); g.scale(z, z); HE.small(g, w / 2 + 1, h / 2 + 1, h, BACK_C, NAVY);
  }
  // v1.0.346: a pixel ratio of 2 is sharp on any phone, and a third less to draw than 3. v1.1.416: a screen with a QR code has all of
  // the screen's own pixels, once it is there, or the squares of the code would be stretched. The canvas is always a whole number of them
  function fit(anew) {
    const own = window.devicePixelRatio || 1, want = cur && cur.code && !grow && !shrink ? own : Math.min(2, own); if (want === DPR && !anew) return;
    DPR = want; cv.width = Math.ceil(W * DPR - .01); cv.height = Math.ceil(H * DPR - .01); cv.style.width = cv.width / DPR + 'px'; cv.style.height = cv.height / DPR + 'px';
  }
  const atRest = () => !grow && !shrink && !zAnim && !springBack && !pinch && intro >= 1;   // nothing is zooming
  function size() {
    if (!root) return;
    W = innerWidth; H = innerHeight; fit(true);
    unit = Math.min(W, 480, H * .62);
    const z = cur ? cur.zoom : 1.2; Dto = Dmax(z); D = Dto; Dfrom = Dto; zt = 1; layoutEditor();
  }
  const Dmax = z => Math.min(unit * z, H - 36);

  // v1.0.337 (Ofir 01:52): a screen opened from a marble is that marble, grown: its circle takes the marble's colour and ink.
  // Each level keeps where its marbles were, so Back can shrink the circle back into the marble it came from.
  let tints = [null], saved = [], shrink = null, age = 0;
  function startAt(name) { const d = name && MENU.screens.home_open.items.find(i => i.id === name); stack = ['home']; tints = [null]; saved = []; if (name) { stack.push(name); const ci = d ? lookIndex(d.look[0]) : 0; tints.push(d ? lookOf(pal()[ci % pal().length], !!d.look[1], ci) : null); } show(); }   // Home, or straight to a page under it
  function go(name, c) { panX = panY = 0; roll.y = roll.v = 0; roll.held = false; if (c === undefined || c === null) c = lastPress; saved[stack.length - 1] = { D, tint: tints[stack.length - 1], balls: balls.map(b => ({ label: b.label, x: b.x, y: b.y, r: b.r, c: b.ci !== undefined ? b.ci : b.c, pair: b.pair || b.shown, back: b.back, go: b.go, arg: b.arg, icon: b.icon, tick: b.tick, inv: b.inv })) }; stack.push(name); tints[stack.length - 1] = c === undefined ? null : c; show(); }
  const isDoor = (b, name) => b.go === name && (b.arg === undefined || !CW || b.arg === CW.door(name));   // the marble a screen came out of; the coins' marbles all open the address screen
  function goBack(fromZoom) {
    if (stack.length < 2) return;
    // v1.1.386 (Ofir 04:15): every Back (the marble, a pinch, a two-finger tap) starts from the view as it is now, zoomed
    // or moved, and plays the opening zoom in reverse from there, with no jump first
    if (!fromZoom && (uz !== 1 || panX || panY)) fromZoom = uz;
    const u = fromZoom || 1, p0 = fromZoom ? [panX, panY] : null; panX = panY = 0; if (fromZoom) { uz = 1; layoutEditor(); }
    const from = { c: tints[stack.length - 1], r: D / 2, name: stack[stack.length - 1] };
    stack.pop(); tints.length = stack.length; show(true);
    const g = balls.find(b => isDoor(b, from.name));
    if (g && !calm && from.c !== null) {
      // v1.0.348: after a pinch out, the zoom out carries on from the size the pinch left the circle at
      const f = from.r / g.r, e = u !== 1 && f > 1 ? Math.max(0, Math.min(2, 1 + Math.log(u) / Math.log(f))) : 1;
      shrink = { b: g, c: from.c, r0: from.r, t: 0, p0, e0: e };   // e above 1 (zoomed in) starts the zoom out from further in
      if (p0) { panX = p0[0]; panY = p0[1]; }   // v1.1.386: it carries on from exactly where the pinch left the view
    }
  }
  function theme() {
    const c = tints[stack.length - 1]; if (c === null || c === undefined) return null;
    if (Array.isArray(c)) return { c: -1, paper: c[0], ink: c[1] };
    const P = pal(), [paper, ink] = P[c % P.length]; return { c: c % P.length, paper, ink };
  }
  function redraw() { cur = S[stack[stack.length - 1]](); paintHits(); layFields(); }
  // v1.1.403: a screen whose marbles depend on something that changes while it is open (which coin, whether the wallet is
  // ready) says so with live; the marbles that stay keep their places, new ones drop in
  let seenLive = null;
  function sync() {
    cur = S[stack[stack.length - 1]](); seenLive = cur.live ? cur.live() : null; const R = D / 2, want = cur.balls;
    balls = balls.filter(b => b.back || want.some(q => q.label === b.label));
    want.forEach((q, i) => { const b = balls.find(o => o.label === q.label); if (b) { b.act = q.act; b.go = q.go; b.pre = q.pre; return; }
      balls.push({ ...q, r: q.rf ? q.rf * R : Math.min(q.r, MAX_R) * k(), x: W / 2 + (((i * 37) % 7) / 7 - .45) * Math.min(W, D) * .55, y: H / 2 - R - 60 * k(), vx: 0, vy: 0 }); });
    settled = 0; for (const b of balls) if (!b.back) b.sleep = false;
    tintBalls(); paintHits(); layFields();
  }
  // Goes on to a screen the app opens itself, once something is worked out, zooming into the marble that was pressed for it.
  function into(name, label) {
    const b = balls.find(q => q.label === label); if (!b || calm) { go(name); return; }
    lastPress = shownColour(b); b.go = name; b.vx = b.vy = 0; grow = { b, t: 0, rT: Dmax(S[name]().zoom) / 2 };
  }
  let lastEntry = '';
  function show(restore, how) {
    if (cur && cur.leave) cur.leave();
    cur = S[stack[stack.length - 1]](); age = 0; custom = null; seenLive = cur.live ? cur.live() : null; layFields(true);
    if (stack[stack.length - 1] === 'scan') setTimeout(camStart, calm ? 0 : 320); else camStop();
    Dfrom = D || Dmax(cur.zoom) * .15; Dto = Dmax(cur.zoom); zt = 0;
    // v1.1.389 (Ofir 04:21): every screen enters the same way: its marbles pop out where they rest. Only the very first
    // screen, when the app opens, has its marbles drop in; Back brings the earlier screen back as it was.
    const popIn = !calm && !restore && how !== 'intro';
    lastEntry = restore ? 'keep' : popIn ? 'pop' : 'drop';
    const zoomed = cameIn; if (cameIn) { Dfrom = Dto; D = Dto; cameIn = false; }   // the grown marble is already this circle's size
    const keep = restore && saved[stack.length - 1] && saved[stack.length - 1].balls;
    if (keep) { Dfrom = Dto; D = Dto; zt = 1; }
    const list = cur.balls.slice();
    // v1.1.395 (Ofir 07:28): the bottom arc is on every screen, from shared/menu.js, but not on Home (v1.1.421)
    // v1.1.397 (Ofir 08:04): every Back is in it, on every screen; a screen may give its Back something to do first
    const noBack = MENU.bottom_arc.no_back.some(q => q.id === stack[stack.length - 1] && q.on.includes('web'));   // v1.1.398: every screen has Back but the few shared/menu.js lists (Home alone on the web)
    if (!noBack) list.push({ label: MENU.bottom_arc.default.label, back: true, act: cur.backAct || goBack, r: 0 });
    const cx = W / 2, R = Dto / 2;
    balls = list.map((b, i) => ({ ...b, r: b.rf ? b.rf * R : Math.min(b.r, MAX_R) * k(), x: cx + (((i * 37) % 7) / 7 - .45) * Math.min(W, Dto) * .55, y: H / 2 - R - b.r * k() - 10 - i * 42 * k(), vx: (((i * 53) % 9) - 4) * 8, vy: 0 }));
    for (const b of balls) if (b.back) { b.r = ARC.r * R; b.rise = calm || keep || zoomed ? 1 : -ARC.delay_ms / ARC.rise_ms; if (zoomed && !calm) b.word = 0; arcPlace(b, cx, H / 2, R); }   // zoomed into, the arc is there already: its circle grew with the marble (Ofir 10:58) else if (b.fix) { b.x = cx + b.fix[0] * R; b.y = H / 2 + b.fix[1] * R; b.vx = b.vy = 0; }
    if (keep) for (const b of balls) { const o = keep.find(q => q.label === b.label); if (o) { b.x = o.x; b.y = o.y; b.vx = b.vy = 0; b.inv = o.inv; } }
    // v1.0.367 (Ofir 03:34): coming back, each marble gets its own small nudge, so they jostle apart and settle again
    if (keep && !calm) for (const b of balls) if (!b.back) { const up = hopV(1); b.vx = up * (Math.random() - .5) * .7; b.vy = -up * (.25 + Math.random() * .75); b.sleep = false; b.in = true; settled = 0; }
    if (calm) { hurry = true; for (let i = 0; i < 400; i++) step(1 / 60); hurry = false; }
    // v1.0.356 (Ofir 03:14): after zooming into a marble, its marbles don't drop in from above: they were inside it all
    // along, so each one pops out where it rests, one after another, with a little bounce
    settled = 0; if (popIn) { hurry = true; for (let i = 0; i < 300; i++) step(1 / 60); hurry = false; balls.forEach((b, i) => { if (b.back) return; b.vx = b.vy = 0; b.pop = -.04 - i * .055; b.sleep = true; }); }
    const th = theme(); ed.style.color = ed.style.caretColor = th ? th.ink : BACK_C;
    ed.hidden = !cur.editor;
    if (cur.editor) { ed.value = ''; layoutEditor(); setTimeout(() => ed.focus({ preventScroll: true }), calm ? 0 : 420); }
    else if (document.activeElement === ed) ed.blur();
    tintBalls();
    paintHits();
    // v1.0.322: with a keyboard, the first marble of the new screen takes the focus, so Enter, Tab and Escape carry on
    if (cur.focus) setTimeout(() => { const f = fields[0] && fields[0].el; if (cur.focus && f) { f.focus({ preventScroll: true }); f.select(); } }, calm ? 0 : 420);
    if (keys && !cur.editor && !cur.focus && hits.firstChild) hits.firstChild.focus({ preventScroll: true });
  }
  // v1.1.403 (Ofir 09:38): a screen's text inputs: words straight on the circle, no rectangle (shared/styles.js text_input)
  const TI = ST.text_input || { px: 19, weight: 600, hint_ink: .55 };
  let fields = [];
  function layFields(fresh) {
    if (!root) return; const want = (cur && cur.fields) || [];
    if (fresh || fields.length !== want.length) { fields.forEach(f => f.el.remove()); fields = want.map(f => { const e = document.createElement(f.rows ? 'textarea' : 'input'); e.className = 'cz_field'; if (!f.rows) e.type = 'text'; else e.rows = f.rows; if (f.mode) e.inputMode = f.mode;
      e.placeholder = f.hint; e.setAttribute('aria-label', f.hint); e.autocomplete = 'off'; e.spellcheck = false; e.autocapitalize = 'off'; e.value = f.get(); e.oninput = () => { const q = fields.find(o => o.el === e); if (q) q.f.set(e.value); }; e.onkeydown = v => { const q = fields.find(o => o.el === e); if (v.key === 'Enter' && q && q.f.enter) { v.preventDefault(); q.f.enter(); } }; root.append(e); return { el: e, f }; }); }
    const R = Dto / 2, cx = W / 2, cy = H / 2, th = theme();
    fields.forEach((o, i) => { const f = o.f = want[i], e = o.el, w = Math.min(W - 32, f.w * R), l = cx - w / 2, t = cy + f.y * R, px = Math.max(16, TI.px * k() * (f.rows ? .85 : 1));
      e.disabled = !!f.off; if (document.activeElement !== e || f.off) e.value = f.get(); e.style.cssText = 'left:' + l + 'px;top:' + t + 'px;width:' + w + 'px;height:' + f.h * R + 'px;color:' + (th ? th.ink : BACK_C) + ';caret-color:' + (th ? th.ink : BACK_C) + ';--hint:' + TI.hint_ink + ';font:' + TI.weight + ' ' + px + 'px/1.35 ' + (f.rows && !f.plain ? 'ui-monospace, Menlo, monospace' : 'Inter, -apple-system, system-ui, sans-serif') + ';transform-origin:' + (cx - l) + 'px ' + (cy - t) + 'px;' + (uz === 1 && !panX && !panY ? '' : 'transform:translate(' + panX + 'px,' + panY + 'px) scale(' + uz + ')');
      e.hidden = !!(grow || shrink) || zt < 1; });
  }
  function layoutEditor() {
    if (fields.length) layFields();
    if (!ed || !cur || !cur.editor) return;
    const R = Dto / 2, cx = W / 2, cy = H / 2, w = Math.min(W - 32, R * 1.45);
    ed.style.left = (cx - w / 2) + 'px'; ed.style.width = w + 'px'; ed.style.top = (cy - R + 126 * k()) + 'px'; ed.style.height = (R * .78) + 'px';
    ed.style.fontSize = Math.max(16, Math.round(18 * k())) + 'px';
    ed.style.transformOrigin = (cx - parseFloat(ed.style.left)) + 'px ' + (cy - parseFloat(ed.style.top)) + 'px'; ed.style.transform = uz === 1 && !panX && !panY ? '' : 'translate(' + panX + 'px,' + panY + 'px) scale(' + uz + ')';
  }
  // Real buttons over the marbles, for keyboards and screen readers (the canvas takes the touches).
  // v1.1.405: which word of the lines is at this point, counted from 0, or -1. With a keyboard or a screen reader each word is a button of its own
  let atWord = 0;
  const spans = (l, cx) => { const all = x.measureText(l).width, out = []; for (const m of l.matchAll(/\S+/g)) { const a = cx - all / 2 + x.measureText(l.slice(0, m.index)).width; out.push([a, a + x.measureText(m[0]).width]); } return out; };
  function wordAt(a, c) {
    if (!cur.rows) return -1; x.save(); x.font = font('600', 19); const lh = 19 * PM.line_height * k(), room = 5 * k(); let n = 0, got = -1;
    for (const [l, y] of cur.rows) { const s = spans(l, W / 2); if (got < 0 && Math.abs(c - y) <= lh * .62) { const i = s.findIndex(q => a >= q[0] - room && a <= q[1] + room); if (i >= 0) got = n + i; } n += s.length; } x.restore(); return got;
  }
  function underline(l, cx, y, ink) { let n = 0; for (const r of cur.rows) { if (r[0] === l && r[1] === y) break; n += r[0].split(/\s+/).filter(Boolean).length; } const s = spans(l, cx)[atWord - 1 - n]; if (s) { x.fillRect(s[0], y + 11 * k(), s[1] - s[0], 2 * k()); } }
  function paintHits() {
    atWord = 0;
    hits.innerHTML = '';
    for (const b of balls) { const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_hit'; h.textContent = hitName(b); h.onclick = () => press(b); b.el = h; hits.append(h); }
    if (cur && cur.arcGo) { const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_hit'; h.textContent = cur.arcGo.word; h.onclick = () => cur.arcGo.act(); hits.append(h); }
    atCheck = 0; if (cur && cur.checks) cur.checks.forEach((c, i) => { const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_word'; h.setAttribute('role', 'checkbox'); h.setAttribute('aria-checked', String(getSet(c.key) === 1)); h.textContent = c.label; h.onclick = () => { checkFlip(c); const q = hits.querySelectorAll('[role=checkbox]')[i]; if (q) q.focus(); }; h.onfocus = () => checkShow(i); h.onblur = () => { atCheck = 0; }; hits.append(h); });
    if (cur && cur.tapWord) cur.lines.join(' ').split(/\s+/).filter(Boolean).forEach((w, i) => { const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_word'; h.textContent = 'Change ' + w; h.onclick = () => cur.tapWord && cur.tapWord(i); h.onfocus = () => { atWord = i + 1; }; h.onblur = () => { atWord = 0; }; hits.append(h); });
  }
  // v1.0.346 (Ofir 02:52): while the view zooms or you pinch, no soft shadows are drawn (they cost the most on a big
  // circle) and the hidden keyboard buttons don't move, so each frame is light
  const busy = () => !!(grow || shrink || pinch);
  let grow = null, cameIn = false;   // v1.0.327 (Ofir 22:33), v1.0.337: a tapped marble moves to the middle and grows into the next screen's circle
  // v1.1.388 (Ofir 04:19): one rule for a screen's colour: it is the colour of the marble you pressed to get there, because
  // the zoom goes into that marble. A screen never picks a colour of its own; one opened by the app itself (after a
  // question, say) takes the colour of the last marble pressed. Back restores the colour the earlier screen had.
  let lastPress = null;
  const opens = b => b.into || shownColour(b);              // the colours of the screen it opens: its own, or a coin's address screen's
  const shownColour = b => b.pair || b.shown || (b.ci !== undefined ? b.ci : b.c);
  function press(b) {
    if (b.eaten) return; if (b.back && cur.arcGo && b.at > W / 2 + ARC.split * D / 2) { cur.arcGo.act(); return; }
    if (!b.back) lastPress = opens(b);
    if (b.go && b.pre && !grow && !shrink) b.pre();
    if (b.go && !calm && !b.back) { if (grow || shrink) return; b.vx = b.vy = 0; grow = { b, t: 0, rT: Dmax(S[b.go]().zoom) / 2 }; return; }
    if (b.go) go(b.go, opens(b)); else if (b.act) b.act(b);
  }

  // v1.1.403 (Ofir 09:19): Add coins is a tunnel, as on the puck: a coin you drag onto it or throw at it goes in, and is
  // off Addresses, to add again there. Coins that only roll against it are held off like any marble
  function swallow(t, b) {
    if (!t.tunnel || !b.coin) return false; if (b.eaten) return true; if (!(b.thrown && b.aimed) && !(drag && b === drag.b)) return false;
    const d = Math.hypot(t.x - b.x, t.y - b.y); if (d < Math.max(t.r, b.r) && !(drag && b === drag.b) && CW.hide(b.coin)) { b.eaten = 1; b.vx = b.vy = 0; b.el && b.el.remove(); }
    return true;
  }
  /* ---------- the marble bowl: the inside of the circle, cut by the screen's sides ----------
     v1.1.403 (Ofir 09:54 to 10:00: "make it feel realistic, like dropping marbles", "like 1G"): shared/styles.js motion has the
     rule and the numbers, and the puck's mm_tick does the same: one gravity from the moment you let go, bounces that give back
     Elasticity of the height, and a throw that may fly out past any side and always comes back. */
  const MO = Object.assign({ throw_real: 6.3, throw_hard: 30, throw_max: 17, rest_hop: .06, rest_drag: 2.5, still: .009, settle_falls: [2, 3], settle_drag: [2.5, 7], break_out: .6, out_below: .35, glide_s: .45, glide_per_speed: .085, glide_max_s: 1.1, glide_by_inertia: [.5, .75, 1, 1.4, 2] }, ST.motion || {});
  const SA = Object.assign({ kick_gap_ms: 180, lift: 2, side: 1.2, pull: 4, hits_every_s: 2.6, pace_start: .16, pace: [.012, .4], slow_ms: 600, slow_rate: 5, sink_ramp_ms: 500 }, ST.saver || {});
  let hurry = false, settled = 0, layN = 0, layT = 0, E0 = NaN;   // seconds since something last landed or was let go; the energy to keep at Elasticity 1
  const loose = b => !b.back && !b.fix;
  const eased = v => v <= MO.throw_real ? v : Math.min(MO.throw_max, MO.throw_real * Math.pow(v / MO.throw_real, Math.log(MO.throw_max / MO.throw_real) / Math.log(MO.throw_hard / MO.throw_real)));   // a finger's speed to a marble's, shared/styles.js motion
  // The marble on Gravity, Fall time and Elasticity: it drops from the top after every change, and on a tap, so the change is seen at once (Ofir 10:46). It can be thrown too
  const TRY = { label: 'Try it', r: 34, c: 1, act: () => dropTry() };
  function dropTry() { const b = balls.find(q => q.label === TRY.label); if (!b || b.pop < 1) return; const R = D / 2; const dx = WE.radius * 195 * k() + b.r + 26 * k(); b.x = W / 2 - dx; b.y = H / 2 - Math.sqrt((R - b.r - 4) ** 2 - dx * dx);   // beside the wheel, as high as the circle goes there
    b.vx = b.vy = b.glide = 0; b.thrown = b.mayOut = b.out = b.sleep = false; b.in = true; settled = 0; E0 = NaN; }
  function throwBall(b, vx, vy) {
    const R = D / 2, sp = Math.hypot(vx, vy), f = eased(sp / R) * R / (sp || 1) * Math.min(1, Math.sqrt(SH().fall_time.default / 100 / fall())); b.vx = vx * f; b.vy = vy * f; b.sleep = false; settled = 0;
    const t = b.coin && balls.find(q => q.tunnel), tx = t ? t.x - b.x : 0, ty = t ? t.y - b.y : 0, away = Math.hypot(tx, ty), over = !!t && away < Math.max(t.r, b.r); b.aimed = !!t && (over || vx * tx + vy * ty > .8 * sp * away);   // a coin let go over Add coins, or thrown at it, not just past it
    if (sp > .45 * R || over) {      b.thrown = b.mayOut = true; b.glide = Math.min(MO.glide_max_s, MO.glide_s + sp * f / R * MO.glide_per_speed) * MO.glide_by_inertia[inertia()]; }
  }
  const dragged = b => !!(drag && b === drag.b), still = b => dragged(b) || !!(grow && b === grow.b);
  function step(dt) {
    const cx = W / 2, cy = H / 2, R = D / 2, tun = balls.find(q => q.tunnel);
    for (const b of balls) {
      if (b.fix && !still(b)) { b.x = cx + b.fix[0] * R; b.y = cy + b.fix[1] * R; b.vx = b.vy = 0; }
      if (b.back && !still(b)) { b.r = ARC.r * R; arcPlace(b, cx, cy, R); }
      if (b.eaten) { b.eaten = Math.max(.01, b.eaten - dt / .22); if (tun) { b.x += (tun.x - b.x) * Math.min(1, dt * 16); b.y += (tun.y - b.y) * Math.min(1, dt * 16); } }
    }
    const M = balls.filter(b => loose(b) && !b.eaten);
    if (!M.some(b => !b.sleep || dragged(b)) && !balls.some(b => b.back && b.rise < 1)) return;   // all at rest: nothing to do until something moves one
    for (const b of M) { b.sleep = false; b.lay = false; }
    if (saver === 1) dt *= pace;
    const subs = Math.max(1, Math.ceil(dt * 1000)), h = dt / subs, ever = saver === 1 || (!hurry && elastic() >= 1), g = (hurry ? 278 : saver === 1 ? SA.pull : gravity() * saverG()) * R, e = saver === 1 ? 1 : hurry ? .72 : Math.sqrt(elastic());
    if (saver) saverRun(M, R, dt, g);
    const busy = M.some(b => dragged(b) || b.thrown); settled += dt;
    const T = fall(), late = settled / T, slow = 2.5 * g * h + Math.sqrt(2 * g * MO.rest_hop * R), calmer = busy || hurry || (saver === 2 && saverT * 1000 < SA.slow_ms) || late < MO.settle_falls[0] ? 0 : MO.settle_drag[late < MO.settle_falls[1] ? 0 : 1];
    // a slow world comes to rest slower too, or a marble would stop halfway down a slope
    const roll = ever ? 1 : Math.exp(-(MO.rest_drag + calmer) / (hurry ? .5 : T) * h), slide = ever ? 1 : Math.exp(-SH().inertia.drag[inertia()] * h);
    for (let n = 0; n < subs; n++) one(h, cx, cy, R, M, tun, g, e, ever, slow, roll, slide);
    if (saver === 1 && kicked >= M.length && dt > 0) { often += (knocks / M.length / dt - often) * Math.min(1, dt / 4); pace = Math.max(SA.pace[0], Math.min(SA.pace[1], 1 / (SA.hits_every_s * Math.max(.01, often)))); } knocks = 0;
    if (ever) {   // nothing is lost at 1: the small steps and the pushing apart would add or lose a little, so the speeds are set right
      const hold = drag || grow || (saver === 1 && kicked < M.length) || M.some(b => b.out || !b.in) || balls.some(b => b.back && b.rise < 1); let ke = 0, pe = 0;
      for (const b of M) { const m = b.r * b.r / 2000; ke += m * (b.vx * b.vx + b.vy * b.vy) / 2; pe -= m * g * b.y; }
      if (hold) E0 = NaN; else if (isNaN(E0)) E0 = ke + pe; else if (ke > 0 && E0 > pe) { const f = Math.max(.9, Math.min(1.1, Math.sqrt((E0 - pe) / ke))); for (const b of M) { b.vx *= f; b.vy *= f; } }
    } else E0 = NaN;
    if (saver === 1 || busy || drag || grow || !M.every(b => b.lay)) { layT = 0; layN = 0; for (const b of M) { b.ax = b.x; b.ay = b.y; } return; }   // one in the air is never stopped
    layT += dt;   // nobody has moved a pixel in 0.4 seconds, or all are as good as still: at rest
    let en = 0; for (const b of M) en += b.vx * b.vx + b.vy * b.vy; layN = en < 16 * k() * k() * M.length ? layN + dt : 0;
    let rest = layN > .33 || (!ever && settled > 8 * Math.max(1, T));
    if (layT >= .4) { if (M.every(b => Math.abs(b.x - b.ax) + Math.abs(b.y - b.ay) <= (!ever && late > MO.settle_falls[0] ? MO.still * R : k()))) rest = true; layT = 0; for (const b of M) { b.ax = b.x; b.ay = b.y; } }
    if (rest) { saver = 0; E0 = NaN; layT = layN = 0; for (const b of M) { b.vx = b.vy = 0; b.sleep = true; } }
  }
  function one(h, cx, cy, R, M, tun, g, e, ever, slow, roll, slide) {
    for (const b of M) {
      if (still(b)) { b.touch = false; continue; }
      let gx = 0, gy = g; const ux = b.x - cx, uy = b.y - cy, lim = Math.max(1, R - b.r - 5 * k()), side = W / 2 - b.r - 6;   // side: where the screen's own edge cuts the circle
      b.glide = Math.max(0, (b.glide || 0) - h);
      if (b.out) { const ud = Math.hypot(ux, uy) || 1; if (ud > lim) { const nx = ux / ud, ny = uy / ud, side = (b.vy * nx - b.vx * ny) * Math.min(1, 1.5 * h); gx = -nx * b.pull; gy = -ny * b.pull; b.vx += side * ny; b.vy -= side * nx; } else { gx = -Math.sign(ux) * b.pull; gy = 0; } }   // past the edge, down is towards the circle
      else if (b.thrown && b.aimed && tun) {   // thrown towards the tunnel, it is drawn in: no need to aim to the pixel
        const tx = tun.x - b.x, ty = tun.y - b.y, td = Math.hypot(tx, ty), v = Math.hypot(b.vx, b.vy);
        if (td > 1 && td < .94 * R && v > 1 && b.vx * tx + b.vy * ty > .8 * v * td) { const w = Math.max(v, 2.2 * R), q = Math.min(1, 12 * h); gy = 0; b.vx += (tx / td * w - b.vx) * q; b.vy += (ty / td * w - b.vy) * q; }
      }
      if (b.touch && b.thrown && b.glide <= 0) { b.thrown = b.mayOut = false; settled = 0; }   // landed: from now on it settles
      if (b.touch) { const f = b.glide > 0 ? slide : roll; b.vx *= f; b.vy *= f; }
      b.x += (b.vx + gx * h / 2) * h; b.y += (b.vy + gy * h / 2) * h; b.vx += gx * h; b.vy += gy * h;
      b.touch = false;
      const hit = (nx, ny, back) => {   // the edge: out through it, or a bounce
        const vn = b.vx * nx + b.vy * ny;
        if (b.mayOut && vn > MO.break_out * R && b.y - cy < MO.out_below * R) { b.out = true; b.mayOut = false; b.pull = Math.max(g, (b.vx * b.vx + b.vy * b.vy) / (2 * (OUTER_X * R * .985 - b.r - Math.hypot(b.x - cx, b.y - cy)))); return;   // so strong that the hardest throw turns back just inside the big circle's line, whichever way it goes
         }
        back(); const rest = vn <= slow; b.lay = b.lay || rest; b.touch = b.touch || rest; if (!rest) b.mayOut = false;
        if (vn > 0) { const q = 1 + (rest && !ever ? 0 : e); b.vx -= q * vn * nx; b.vy -= q * vn * ny; }
      };
      const dx = b.x - cx, dy = b.y - cy, d = Math.hypot(dx, dy) || .01;
      if (!b.out && d > lim && (b.in || dy > -R / 3)) { const nx = dx / d, ny = dy / d; hit(nx, ny, () => { b.x = cx + nx * lim; b.y = cy + ny * lim; }); }
      if (!b.out && Math.abs(b.x - cx) > side) { const s = b.x < cx ? -1 : 1; hit(s, 0, () => { b.x = cx + s * side; }); }
      if (d < lim) { b.in = true; if (b.out && Math.abs(dx) < side) b.out = false; }
      if (cur && cur.block && !b.out) {   // an address stands in the middle: the marbles rest under it, never on it
        const q = cur.block, ux = b.x - cx, uy = b.y - cy - q.y * R, u = Math.hypot(ux, uy) || 1, in2 = q.r * R + b.r + 4 - u;
        if (in2 > 0 && uy > 0) { const nx = ux / u, ny = uy / u, m = Math.min(k(), in2), v = b.vx * nx + b.vy * ny; b.x += nx * m; b.y += ny * m; if (v < 0) { b.vx -= 1.3 * v * nx; b.vy -= 1.3 * v * ny; } b.touch = b.lay = true; } }
    }
    const L = balls.filter(b => !b.eaten && !b.out && !(grow && b === grow.b));   // one past the edge meets nobody, so nothing can keep it out
    for (let i = 0; i < L.length; i++) for (let j = i + 1; j < L.length; j++) {
      const a = L[i], c = L[j], dx = c.x - a.x, dy = c.y - a.y, m = a.r + c.r + 4 * k(), d2 = dx * dx + dy * dy;
      if (d2 >= m * m) continue;
      if (swallow(a, c) || swallow(c, a)) continue;
      if (tun && ((a.thrown && a.aimed && !c.back) || (c.thrown && c.aimed && !a.back))) continue;   // a coin thrown at Add coins flies over the ones in between
      const fa = dragged(a) || !loose(a), fc = dragged(c) || !loose(c); if (fa && fc) continue;
      const d = Math.sqrt(d2) || .001, nx = dx / d, ny = dy / d, ma = fa ? 1e9 : a.r * a.r, mc = fc ? 1e9 : c.r * c.r, tot = ma + mc;
      const rv = (c.vx - a.vx) * nx + (c.vy - a.vy) * ny, rest = -rv <= slow; if (rest) a.touch = c.touch = a.lay = c.lay = true;
      let o = m - d; if (!fa && !fc) o = Math.max(0, o - .3 * k()) * .8;   // a hair of overlap is left, and the rest let out softly: no trembling
      a.x -= nx * o * mc / tot; a.y -= ny * o * mc / tot; c.x += nx * o * ma / tot; c.y += ny * o * ma / tot;
      if (rv < 0 && loose(a) && loose(c)) knocks += 2;
      if (rv < 0) { const q = -(1 + (rest && !ever ? 0 : e)) * rv / (1 / ma + 1 / mc); if (!fa) { a.vx -= q * nx / ma; a.vy -= q * ny / ma; } if (!fc) { c.vx += q * nx / mc; c.vy += q * ny / mc; } }
    }
  }

  /* ---------- drawing ---------- */
  const hx = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16));
  const mix = (a, b, t) => 'rgb(' + a.map((v, i) => Math.round(v + (b[i] - v) * t)).join(',') + ')';
  function wrap(t, max) { const w = t.split(/\s+/), out = []; let c = ''; for (const s of w) { const n = (c + ' ' + s).trim(); if (x.measureText(n).width > max && c) { out.push(c); c = s; } else c = n; } if (c) out.push(c); return out; }
  // v1.0.327 (Ofir 23:24): a line that fits stays one line; one that doesn't is split into lines of about equal length
  function balance(t, max) {
    if (x.measureText(t).width <= max) return [t];
    const w = t.split(/\s+/), n = wrap(t, max).length, target = x.measureText(t).width / n, out = []; let c = '';
    for (const s of w) { const nx = (c + ' ' + s).trim(), wd = x.measureText(nx).width; if (c && (wd > max || (wd > target * 1.04 && out.length < n - 1))) { out.push(c); c = s; } else c = nx; }
    if (c) out.push(c); return out;
  }
  // v1.0.327 (Ofir 00:45): two eyes at the top of the first screen, looking up to the left
  // v1.0.329 (Ofir 01:24): the eyes look around: now and then they glance somewhere new, follow a marble you drag, and blink
  const look = { x: -.7, y: -.7, tx: -.7, ty: -.7, next: 0, blink: 0, nextBlink: 2.5 };
  /* ---------- v1.0.344 (Ofir 02:18): pinch to zoom, and circles inside circles ----------
     Two fingers (or a trackpad pinch, or Ctrl and the mouse wheel) zoom the whole circle about the middle of the screen,
     from 3 times as big down to as small as you like. Zoomed out, the circle turns out to sit at the bottom of a bigger
     circle, like a marble, beside two other marbles, and that circle sits in a bigger one, and so on. */
  // v1.1.381 (Ofir 04:03): free zoom. A pinch zooms round the point between your fingers and moves with them, and when you
  // let go the view stays where you left it. One finger dragged on empty space moves the view. Opening a screen or going
  // Back puts the view straight again.
  let uz = 1, springBack = false, panX = 0, panY = 0; const touches = new Map(); let pinch = null;
  const toWorld = (px, py) => [W / 2 + (px - panX - W / 2) / uz, H / 2 + (py - panY - H / 2) / uz];
  function clampPan() { const lim = (D / 2) * uz + Math.max(W, H) * .5; panX = Math.max(-lim, Math.min(lim, panX)); panY = Math.max(-lim, Math.min(lim, panY)); }
  const midPt = () => { const v = [...touches.values()]; return [(v[0][0] + v[1][0]) / 2, (v[0][1] + v[1][1]) / 2]; };
  function setZoom(z) { const out = OUTER_X * 1.6; uz = Math.max(1 / out, Math.min(3, z)); layoutEditor(); }   // out to where the last fixed circle fits the screen
  // v1.0.362 (Ofir 03:25): outside the first screen's blue circle there is just one more circle, ten times its size,
  // around it, and past that the page. No other circles.
  const OUTER_X = (ST.outer_circle || {}).scale || 10;
  function drawNests(R, scale) {
    const r = R * OUTER_X, ox = W / 2, oy = H / 2; if (r * scale < 2) return;
    const pc = hx(BACK_C); x.beginPath(); x.arc(ox, oy, r, 0, Math.PI * 2);
    const g = x.createRadialGradient(ox - r * .25, oy - r * .35, 1, ox, oy, r); g.addColorStop(0, mix(pc, [255, 255, 255], .35 * GLOSS)); g.addColorStop(1, mix(pc, [0, 0, 0], .1 * GLOSS)); x.fillStyle = g; x.fill();
    // v1.1.404 (Ofir 10:16: "there's no 10 times circle now"): it is the page's own light colour, so it has a line round it in the dark one, as wide on the screen as the circle's own
    const w = EDGE() / scale; x.beginPath(); x.arc(ox, oy, r - w / 2, 0, Math.PI * 2); x.lineWidth = w; x.strokeStyle = NAVY; x.stroke();
  }
  // v1.0.349 (Ofir 02:59): a screen is drawn inside the real screen it came from, so after zooming into Create a wallet the
  // blue first screen and its other marbles are still around it. Each level is mapped so that the marble you tapped is
  // exactly the next level's circle.
  function drawAround(cx, cy, csc) {
    let S = 1, Tx = 0, Ty = 0, R = D / 2; const levels = [];
    for (let L = stack.length - 2; L >= 0; L--) {
      const sv = saved[L]; if (!sv) break;
      const o = sv.balls.find(b => isDoor(b, stack[L + 1])); if (!o) break;
      const s = R / o.r, nS = S * s, nTx = Tx + S * (cx - o.x * s), nTy = Ty + S * (cy - o.y * s);
      levels.push({ sv, o, S: nS, Tx: nTx, Ty: nTy, L }); S = nS; Tx = nTx; Ty = nTy; R = sv.D / 2;
      if (L === 0) break;
    }
    const rootOk = levels.length === stack.length - 1;
    x.save(); x.transform(S, 0, 0, S, Tx, Ty); if (rootOk || stack.length === 1) drawNests(R, S * csc); x.restore();
    const P = pal();
    for (let i = levels.length - 1; i >= 0; i--) {
      const { sv, S: s, Tx: tx, Ty: ty, L } = levels[i], r = sv.D / 2;
      x.save(); x.transform(s, 0, 0, s, tx, ty);
      const tint = sv.tint, pr = tint === null || tint === undefined ? null : Array.isArray(tint) ? tint : P[tint % P.length];
      const g = x.createRadialGradient(cx - r * .25, cy - r * .35, 10, cx, cy, r);
      if (pr) { const pc = hx(pr[0]); g.addColorStop(0, mix(pc, [255, 255, 255], .35 * GLOSS)); g.addColorStop(1, mix(pc, [0, 0, 0], .1 * GLOSS)); } else { g.addColorStop(0, GLOSS ? NAVY_LIGHT : NAVY); g.addColorStop(1, NAVY); }
      x.beginPath(); x.arc(cx, cy, r, 0, Math.PI * 2); x.fillStyle = g; x.fill(); GLASS = domeOf() ? { x: cx, y: cy, r } : null; overGlass(cx, cy, r, pr ? pr[0] : NAVY);
      const ink = pr ? pr[1] : BACK_C;
      for (const b of sv.balls) {
        if (isDoor(b, stack[L + 1])) continue;
        if (b.back) { x.save(); x.beginPath(); x.arc(cx, cy, r - EDGE() * r / (D / 2), 0, Math.PI * 2); x.clip(); x.beginPath(); x.arc(b.x, b.y, b.r, 0, Math.PI * 2); x.fillStyle = arcPair(L)[0]; x.fill(); overGlass(b.x, b.y, b.r, arcPair(L)[0]); x.restore(); continue; }
        const pp = b.pair || P[(b.c || 0) % P.length];
        x.beginPath(); x.arc(b.x, b.y, b.r, 0, Math.PI * 2);
        fillBall(b.x, b.y, b.r, pp[0], 1, false, !!b.tick);
        if (b.icon) { if (b.r * s * csc > 10) face(b, b.r, pp[1]); }
        else if (b.label && b.r * s * csc > 24) { x.fillStyle = pp[1]; x.font = font('600', 14); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(capsOn() ? b.label.toUpperCase() : b.label, b.x, b.y); }
      }
      x.restore();
    }
  }
  function lookStep(dt, cx, cy) {
    look.next -= dt; look.nextBlink -= dt;
    // v1.0.331 (Ofir 01:35): they look at the pointer: the mouse wherever it is, a finger while it touches
    const p = look.ptr;
    if (p && (p.mouse ? performance.now() - p.t < 6000 : p.down)) {
      const [wx, wy] = toWorld(p.x, p.y), dx = wx - cx, dy = wy - cy, d = Math.hypot(dx, dy), f = Math.min(1, d / (60 * k())) / (d || 1); look.tx = dx * f; look.ty = dy * f; look.next = 1.2;
    }
    else if (look.next <= 0) {
      const spots = [[-.7, -.7], [.7, -.7], [0, .9], [-.9, .2], [.9, .25], [0, 0]], b = balls.length && Math.random() < .45 ? balls[Math.floor(Math.random() * balls.length)] : null;
      if (b) { const dx = b.x - cx, dy = b.y - cy, d = Math.hypot(dx, dy) || 1; look.tx = dx / d; look.ty = dy / d; } else { const p = spots[Math.floor(Math.random() * spots.length)]; look.tx = p[0]; look.ty = p[1]; }
      look.next = 1.2 + Math.random() * 2.4;
    }
    const q = Math.min(1, dt * 9); look.x += (look.tx - look.x) * q; look.y += (look.ty - look.y) * q;
    if (look.nextBlink <= 0) { look.blink = 1; look.nextBlink = 2.5 + Math.random() * 4; }
    if (look.blink > 0) look.blink = Math.max(0, look.blink - dt * 1000 / (LID.blink_down_ms + LID.blink_up_ms));
  }
  const him_k = () => cur.checks ? D / 360 : k();   // on the Face page he is as big as on the puck, for the circle's size
  const him_at = h => HE.place(h, him_k(), !!cur.checks || stack.length === 1);   // he wears his things on the first screen and on the Face page
  function clothes(cx, top) {   // v1.1.416: behind the marbles; put away while the bar is open
    const on = HE.wears(); if (!on.length || him.open > .5) return; const h = HE.has(), kk = him_k(), at = him_at(h), [dark, ink] = pairOf(tints[stack.length - 1]), a0 = x.globalAlpha;
    x.globalAlpha = a0 * (1 - him.open * 2); HE.dress(x, cx, top + at.y + HE.bottom(h) * at.e + HE.CL.gap * kk, HE.CL.px * kk, on, ink, dark, circGrad, top + at.y, at.e, h); x.globalAlpha = a0;
  }
  // a page of check boxes: shared/styles.js checks, its rows from shared/menu.js. More rows than fit scroll up under him
  const CK = window.SHARED_STYLES.checks, roll = { y: 0, v: 0, held: false };
  const rollMax = () => Math.max(0, Math.ceil(cur.checks.length / CK.cols) - CK.show) * CK.row * D / 2;
  function checkAt(i) { const R = D / 2, col = i % CK.cols; return { x: W / 2 + CK.x[col] * R, y: H / 2 + (CK.y + Math.floor(i / CK.cols) * CK.row) * R - roll.y, w: (col + 1 < CK.cols ? CK.x[col + 1] - CK.x[col] : -CK.x[0] - CK.x[col]) * R, h: CK.row * R }; }
  const checkSeen = q => q.y > H / 2 + (ARC.top + .03) * D / 2 ? 0 : Math.max(0, Math.min(1, 1.6 + (q.y - H / 2 - CK.y * D / 2) / (q.h * .6)));   // a row fades out before it reaches him
  function checkFlip(c) {   // of a group, only one is checked at a time
    const on = getSet(c.key) !== 1; if (on && c.group) for (const o of cur.checks) if (o !== c && o.group === c.group && getSet(o.key) === 1) putSet(o.key, 0);
    putSet(c.key, on ? 1 : 0); paintHits(); say(c.label + (on ? ' on' : ' off'));
  }
  function rollStep() {   // glides on after a finger, and comes back from past either end
    if (roll.held) return; const m = rollMax(), to = Math.max(0, Math.min(m, roll.y)); roll.y += roll.v * lastDt; roll.v *= Math.exp(-lastDt * 5); if (roll.y < 0 || roll.y > m) { roll.v *= Math.exp(-lastDt * 20); roll.y += (to - roll.y) * near(14); }
  }
  function drawChecks(INK) {
    rollStep(); const [page] = pairOf(tints[stack.length - 1]), b = CK.box * k(), a0 = x.globalAlpha; x.save(); x.beginPath(); x.arc(W / 2, H / 2, D / 2, 0, Math.PI * 2); x.clip(); x.textAlign = 'left'; x.textBaseline = 'middle'; x.lineCap = x.lineJoin = 'round';
    cur.checks.forEach((c, i) => { const q = checkAt(i), on = getSet(c.key) === 1, seen = checkSeen(q); if (!seen || q.y - b > H / 2 + D / 2) return; x.globalAlpha = a0 * seen; x.beginPath(); x.roundRect(q.x, q.y - b / 2, b, b, CK.radius * k()); x.strokeStyle = x.fillStyle = INK; x.lineWidth = CK.line * k(); x.stroke();
      if (on) { x.fill(); x.beginPath(); CK.mark.forEach(([u, v], j) => x[j ? 'lineTo' : 'moveTo'](q.x + b / 2 + u * b, q.y + v * b)); x.strokeStyle = page; x.lineWidth = CK.line * 1.25 * k(); x.stroke(); }
      if (atCheck === i + 1) { x.beginPath(); x.roundRect(q.x - 6 * k(), q.y - b / 2 - 6 * k(), q.w - 6 * k(), b + 12 * k(), 10 * k()); x.strokeStyle = INK; x.lineWidth = 2 * k(); x.stroke(); }
      x.fillStyle = INK; x.font = font('500', CK.label_px); x.fillText(c.label, q.x + b + CK.gap * k(), q.y); }); x.restore();
  }
  let atCheck = 0;
  const checkShow = i => { atCheck = i + 1; const q = checkAt(i), R = D / 2, y = q.y + roll.y - H / 2 - CK.y * R; roll.v = 0; roll.y = Math.max(0, Math.min(rollMax(), Math.min(Math.max(roll.y, y - (CK.show - 1) * CK.row * R), y))); };   // with a keyboard: the box in turn comes into sight
  const grabCheck = (a, c) => {
    if (Math.hypot(a - W / 2, c - H / 2) > D / 2 || c > H / 2 + ARC.top * D / 2) return null; const i = cur.checks.findIndex((_, j) => { const q = checkAt(j); return checkSeen(q) > .5 && a > q.x - 10 * k() && a < q.x + q.w - 6 * k() && Math.abs(c - q.y) < q.h / 2; });
    const h = [[performance.now(), c]], from = roll.y, moving = Math.abs(roll.v) > 40; let y0 = c; roll.held = true; roll.v = 0; let on = false;
    return { move(d, e) { const n = performance.now(); h.push([n, e]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); if (!on) { if (Math.abs(e - y0) < 9) return; on = true; y0 = e; } const m = rollMax(), y = from - (e - y0); roll.y = y < 0 ? y * .3 : y > m ? m + (y - m) * .3 : y; },
      up(d, e, lost) { roll.held = false; if (!on) { if (!lost && !moving && i >= 0) checkFlip(cur.checks[i]); return; } roll.v = rollMax() ? -(e - h[0][1]) / Math.max(16, performance.now() - h[0][0]) * 1000 : 0; } };
  };
  const blinkNow = () => { const all = LID.blink_down_ms + LID.blink_up_ms, gone = (1 - look.blink) * all; return calm || look.blink <= 0 ? 0 : gone < LID.blink_down_ms ? gone / LID.blink_down_ms : look.blink * all / LID.blink_up_ms; };
  function eyes(cx, top) {   // js/circle-face.js draws him; here is only what he does: he blinks, falls asleep and wakes, and looks about
    eyeSleep = Math.max(0, Math.min(1, eyeSleep + lastDt * 1000 / (asleep ? LID.sleep_ms : -LID.wake_ms)));
    const t = Math.max(eyeSleep, blinkNow());
    const h = HE.has(), at = him_at(h), n = newsNow(top), p = pose(n ? n.mood : cur.mood || 'rest', t), [dark, ink] = pairOf(tints[stack.length - 1]);
    if (him.open > .004 && him.news) { const y = HE.BAR.y * k(), hh = HE.BAR.h * k(); if (HE.bar(x, cx, top + y, hh, k(), him.open, { e: at.e, y: top + at.y + (HE.bottom(h) - HE.top(h)) / 2 * at.e }, p, h, him.news.text, -1, barRoom(y, hh), q => font('600', q), ink, dark, circGrad)) return; }
    HE.draw(x, cx, top + at.y, at.e, p, h, ink, dark, circGrad);
  }
  /* v1.1.415 (Ofir 11:49, 12:19): his face says how it went, and he stretches out into a bar to tell something short. A screen's mood is the face he makes
     over its title; tell() is news for Home; says() is the short line of something that is going on, where a screen used to write it. Shapes: js/circle-face.js. */
  const him = { p: { ...HE.REST }, open: 0, news: null, ask: null, last: null, wide: 0 };
  const near = rate => calm ? 1 : 1 - Math.exp(-lastDt * rate);
  function pose(name, lid) {
    const g = HE.mood(name), f = near(HE.follow), free = name === 'rest' || name === 'hear'; if (free) { g.px = look.x; g.py = look.y; }
    for (const q of Object.keys(HE.REST)) if (!['lid', 'lidR', 'tm'].includes(q)) him.p[q] += (g[q] - him.p[q]) * (free && (q === 'px' || q === 'py') ? near(24) : f);
    const p = { ...him.p }; for (const q of Object.keys(HE.sleepy)) p[q] += (HE.sleepy[q] - p[q]) * eyeSleep;
    return { ...p, lid, lidR: lid, tm: age };
  }
  const barRoom = (y, h) => { const R = D / 2, d = Math.abs(y - R), r = h / 2, a = R - HE.BAR.edge_gap * k() - r; return Math.min(W - 24, 2 * (Math.sqrt(Math.max(0, a * a - d * d)) + r)); };   // how wide a pill of this height fits there, its round ends inside the circle
  function tell(text, mood) { him.news = { text, mood, wait: 0, t: 0 }; say(text); }
  function newsNow(top) {   // his news on Home: he waits until the zoom is over and no marble is up there, and stops early if one comes
    const n = him.news; if (!n || stack.length > 1) { him.open = 0; return null; }
    const free = zt >= 1 && !grow && !shrink && balls.every(b => b.back || b.y - b.r > top + (HE.BAR.y + HE.BAR.h / 2 + 4) * k()), done = n.t > HE.BAR.hold_ms / 1000;
    if (!n.t && !free) { n.wait += lastDt; if (n.wait > 8) him.news = null; return null; }
    if (!done) n.t = free ? n.t + lastDt : 1e9; const want = n.t > HE.BAR.hold_ms / 1000 ? 0 : 1; him.open += (want - him.open) * near(HE.BAR.speed);
    if (!want && him.open < .01) { him.open = 0; him.news = null; return null; } return want ? n : null;
  }
  function says(y, text, mood, ring) {   // y from the circle's middle; false when the words are too long for a bar there, and then the screen writes them as before
    const h = HE.BAR.low_h * k(), at = D / 2 + y; if (!HE.barFits(x, text, barRoom(at, h), q => font('600', q), k(), HE.has(), h)) return false;
    him.ask = { y, text, mood: mood || 'work', ring: ring === undefined ? -1 : ring, on: stack[stack.length - 1] }; return true;
  }
  function drawSays(cx, cy) {
    const a = him.ask, l = a || him.last; if (!l) return; if (l.on !== stack[stack.length - 1]) { him.last = null; him.wide = 0; return; }
    if (a && (!him.last || him.last.text !== a.text) && !/\d/.test(a.text)) say(a.text); him.last = l; him.wide += ((a ? 1 : 0) - him.wide) * near(HE.BAR.speed); if (!a && him.wide < .01) { him.last = null; him.wide = 0; return; }
    lookStep(lastDt, cx, cy + l.y); const h = HE.BAR.low_h * k(), bl = blinkNow(), [dark, ink] = pairOf(tints[stack.length - 1]); HE.bar(x, cx, cy + l.y, h, k(), him.wide, null, pose(l.mood, bl), HE.has(), l.text, l.ring, barRoom(D / 2 + l.y, h), q => font('600', q), ink, dark, circGrad);
  }
  const BACK_IN = () => pairOf(tints[stack.length - 1])[1];
  const font = (wt, px) => wt + ' ' + Math.round(px * k()) + 'px Inter, -apple-system, system-ui, sans-serif';
  const caps = on => { if ('letterSpacing' in x) x.letterSpacing = on ? (0.04 * 16 * k()).toFixed(1) + 'px' : '0px'; };
  function draw() {
    fit(); x.setTransform(DPR, 0, 0, DPR, 0, 0); x.fillStyle = BACK_C; x.fillRect(0, 0, W, H);
    const cx = W / 2, cy = H / 2, s = intro < 1 ? .15 + .85 * ease(intro) : 1, R = D / 2 * s, top = cy - R;
    // v1.0.345 (Ofir 02:31): no version line over the circle; it is only in Settings > About
    // v1.0.345 (Ofir 02:41): opening a screen is a camera zoom: everything grows together, centred on the tapped marble,
    // until that marble is the next screen's circle; Back zooms out the same way onto the marble it came from
    let csc = uz, ox = cx * (1 - uz) + panX, oy = cy * (1 - uz) + panY;
    const cam = grow ? { m: grow.b, f: grow.rT / grow.b.r, e: ease(grow.t) } : shrink ? { m: shrink.b, f: shrink.r0 / shrink.b.r, e: backLeft(shrink) } : null;
    if (cam && cam.e > 0) {
      const m = cam.m, msx = cx + (m.x - cx) * uz + panX, msy = cy + (m.y - cy) * uz + panY;
      csc = uz * Math.pow(cam.f, cam.e); const wp = shrink ? Math.min(1, cam.e / Math.min(1, shrink.e0)) : cam.e;   // v1.1.386: the circle starts exactly where the view had it
      const tcx = cx + (shrink ? panX : 0), tcy = cy + (shrink ? panY : 0), tx = msx + (tcx - msx) * wp, ty = msy + (tcy - msy) * wp;
      ox = tx - m.x * csc; oy = ty - m.y * csc;
    }
    x.setTransform(DPR * csc, 0, 0, DPR * csc, DPR * ox, DPR * oy);
    drawAround(cx, cy, csc);
    x.save(); x.globalAlpha = Math.min(1, intro * 2.5); if (GLOSS && !busy()) { x.shadowColor = '#1c284066'; x.shadowBlur = 30; x.shadowOffsetY = 12; }
    x.beginPath(); x.arc(cx, cy, R, 0, Math.PI * 2);
    const th = theme(), g = x.createRadialGradient(cx - R * .25, cy - R * .35, 10, cx, cy, R); if (th) { const pc = hx(th.paper); g.addColorStop(0, mix(pc, [255, 255, 255], .35 * GLOSS)); g.addColorStop(1, mix(pc, [0, 0, 0], .1 * GLOSS)); } else { g.addColorStop(0, GLOSS ? NAVY_LIGHT : NAVY); g.addColorStop(1, NAVY); } circGrad = g; x.fillStyle = g; x.fill(); x.shadowColor = 'transparent'; GLASS = cur.fills ? null : glassAt(cam, cx, cy, R); overGlass(cx, cy, R, th ? th.paper : NAVY); x.restore();
    x.textAlign = 'center'; x.textBaseline = 'middle';
    // v1.0.351 (Ofir 03:02): for now the version shows again, just below the first screen's circle
    // v1.0.364 (Ofir 03:28): nothing under the first circle now; the version is in the screen's corner
    if (intro < 1) return;
    const th2 = theme(), INK = th2 ? th2.ink : BACK_C, SOFT = th2 ? th2.ink + 'B3' : '#a3afc9';
    const a = Math.min(1, zt * 1.5); x.globalAlpha = a;
    const hp = cur.mood && HE.place(HE.has(), k()), drop = hp ? hp.y + HE.bottom(HE.has()) * hp.e + (HE.title_gap - 44) * k() : 0;   // with his face over the title, the title and what follows move down
    const ty = top + (cur.eyes ? 76 : 44) * k() + drop;
    if ((cur.eyes || cur.mood) && !calm) lookStep(lastDt, cx, top + HE.place(HE.has(), him_k()).y);   // the eyes themselves are drawn after the marbles, below
    // v1.0.357 (Ofir 03:16): the first screen shows no title or line inside the circle, where the marbles covered them;
    // its name is under the circle with the version
    const above = !!cur.eyes;
    if (!above) { caps(true); x.fillStyle = INK; x.font = font('600', 16); x.fillText(cur.title, cx, ty); caps(false); }
    let y = ty + 26 * k();
    if (cur.sub && !above) { x.fillStyle = SOFT; x.font = font('400', 15); for (const l of wrap(cur.sub, Math.min(W - 40, R * 1.3))) { x.fillText(l, cx, y); y += 21 * k(); } }
    if (cur.dots) {   // v1.0.370: the palette as a row of small round swatches, as on the puck
      const L2 = cur.dots(), d = (L2.length > 8 ? 22 : 26) * k(), gap = 6 * k(), w2 = L2.length * d + (L2.length - 1) * gap, yy = cy + (cur.dotsY || -.5) * R;
      L2.forEach((q, i) => { const xx = cx - w2 / 2 + d / 2 + i * (d + gap); x.beginPath(); x.arc(xx, yy, d / 2, 0, Math.PI * 2); x.fillStyle = q[0]; x.fill(); x.lineWidth = 3 * k(); x.strokeStyle = q[1]; x.stroke(); });
    }
    if (cur.lines) {   // the poem, wrapped to the circle's width
      x.fillStyle = INK; x.font = font('600', 19); y = Math.max(y + 14 * k(), top + 104 * k());
      cur.rows = []; for (const line of cur.lines) { for (const l of balance(line, Math.min(W - 40, R * 1.6))) { x.fillText(l, cx, y); cur.rows.push([l, y]); if (atWord) underline(l, cx, y, INK); y += 19 * PM.line_height * k(); } y += 19 * PM.gap * k(); }   // v1.1.398 (Ofir 08:24): rows of a wrapped line tight, a gap between real lines (shared/styles.js poem)
    }
    if (cur.grid) {    // BIP39 words in three columns, numbered
      const n = cur.grid.length, rows = Math.ceil(n / 3), cw = Math.min(W - 40, R * 1.5) / 3, lh = n > 12 ? 24 : 30;
      x.font = font('600', n > 12 ? 15 : 18); x.fillStyle = INK; y = top + 96 * k();
      cur.grid.forEach((w, i) => { const col = i % 3, row = Math.floor(i / 3); x.fillText((i + 1) + ' ' + w, cx + (col - 1) * cw, y + row * lh * k()); });
      y += rows * lh * k();
    }
    if (cur.foot) { x.fillStyle = SOFT; x.font = font('500', 14); y += 4 * k(); if (cur.footLow) y = cy + Math.min(R * 1.25, W - 24, H * .5) / 2 + 26 * k(); for (const l of wrap(cur.foot, Math.min(W - 48, R * 1.35))) { x.fillText(l, cx, y); y += 19 * k(); } }
    if (cur.wheels) drawWheels(cx, top, INK, SOFT);
    if (cur.checks) drawChecks(INK); if (cur.eyes) clothes(cx, top);
    him.ask = null; if (cur.paint) { x.save(); cur.paint(x, cx, cy, R, drop); x.restore(); } if (cur.says) cur.says(cy); drawSays(cx, cy);
    x.globalAlpha = 1;
    const P = pal(), sc = th2 ? th2.c : -1;
    const order = grow ? balls.filter(b => b !== grow.b).concat([grow.b]) : balls;
    for (const b of order) {
      const fadeOthers = 1; x.globalAlpha = 1;
      const pp = b.pop === undefined ? 1 : b.pop <= 0 ? 0 : 1 + 2.7 * Math.pow(b.pop - 1, 3) + 1.7 * Math.pow(b.pop - 1, 2);   // ease out with a small overshoot
      if (pp <= 0) continue;
      const r = b.r * (b === down ? .94 : 1), popT = pp !== 1; if (popT) { x.save(); x.translate(b.x, b.y); x.scale(pp, pp); x.translate(-b.x, -b.y); }
      if (b.el && !busy()) { const sx = Math.round(cx + (b.x - b.r - cx) * uz + panX), sy = Math.round(cy + (b.y - b.r - cy) * uz + panY), sw = Math.round(2 * b.r * uz); if (sx !== b.hx || sy !== b.hy || sw !== b.hw) { b.hx = sx; b.hy = sy; b.hw = sw; b.el.style.left = sx + 'px'; b.el.style.top = sy + 'px'; b.el.style.width = b.el.style.height = sw + 'px'; } }
      if (b.back) { drawArc(b, cx, cy, R); x.globalAlpha = 1; if (popT) x.restore(); continue; }
      let ci = b.ci !== undefined ? b.ci % P.length : (b.c || 0) % P.length;   // v1.0.370: set once per screen by tintBalls, never a repeat
      if (b.eaten) { x.save(); x.translate(b.x, b.y); x.scale(b.eaten, b.eaten); x.translate(-b.x, -b.y); }
      const za = cam && b === cam.m && b.go ? Math.min(1, cam.e) : 0, [paper0, ink0] = b.pair || b.shown || P[ci], paper = za && b.into ? '#' + hx(paper0).map((v, i) => hex2(v + (hx(b.into[0])[i] - v) * za)).join('') : paper0, pc = hx(paper), ink = b.quiet ? mix(pc, hx(ink0), QUIET_INK) : ink0;   // v1.1.401 (Ofir 09:23): of a choice, the ones not on have their writing grayed; no ring round the one on
      const zf = za ? (alike(pairOf(tints[stack.length - 1])[0], paper) ? pairOf(tints[stack.length - 1])[1] : pairOf(tints[stack.length - 1])[0]) : null; if (za) zoomArc(b, r, zf, za, true);   // the next screen's arc leads back here, so it has this screen's colour
      x.save(); if (GLOSS && !busy()) { x.shadowColor = '#0a101e88'; x.shadowBlur = 14; x.shadowOffsetY = 7; } x.beginPath(); x.arc(b.x, b.y, r, 0, Math.PI * 2);
      fillBall(b.x, b.y, r, paper, b.dot && b.fix ? 0 : Math.max(0, 1 - za / .3), b.dot && b.fix && atRest(), !!b.tick); x.restore(); if (za) zoomArc(b, r, zf, za);
      if (b.dot) { x.globalAlpha = 1; if (popT) x.restore(); continue; }
      if (b.pick) { drawPick(b, r, paper, ink); if (popT) x.restore(); continue; }
      if (b.icon) { x.globalAlpha = grow && b === grow.b ? Math.max(0, 1 - grow.t * 2.2) : shrink && b === shrink.b ? Math.max(0, (shrink.t - .5) / .5) : 1; face(b, r, ink); x.globalAlpha = 1; if (popT) x.restore(); if (b.eaten) x.restore(); continue; }
      const px = b.r >= 95 * k() ? Math.min(64, 22 * b.r / (95 * k())) : b.r >= 85 * k() ? 22 : b.r >= 65 * k() ? 18 : b.r >= 55 * k() ? 16 : b.r >= 47 * k() ? 14 : 13; x.font = font('600', px); caps(capsOn());
      const L = wrap(capsOn() ? b.label.toUpperCase() : b.label, r * 1.5), lh = px * 1.2 * k(), lab = x.font; x.font = font('400', 12); const N = !b.note ? [] : x.measureText(b.note).width > r * 1.7 ? wrap(b.note, r * 1.6) : [b.note], nh = 14 * k(); x.font = lab;   /* a note too wide for its marble takes more lines */ let y0 = b.y - lh * (L.length - 1) / 2 - (b.note ? lh * .45 + nh * (N.length - 1) / 2 : 0);
      const la = grow && b === grow.b ? Math.max(0, 1 - grow.t * 2.2) : shrink && b === shrink.b ? Math.max(0, (shrink.t - .5) / .5) : 1; x.globalAlpha = fadeOthers * la; x.fillStyle = ink; L.forEach((l, i) => x.fillText(l, b.x, y0 + i * lh)); x.globalAlpha = fadeOthers;
      caps(false);
      if (b.note) { x.font = font('400', 12); x.globalAlpha = STM.state_ink || .75; N.forEach((t, i) => x.fillText(t, b.x, y0 + L.length * lh + 2 + i * nh)); }
      x.globalAlpha = 1; if (popT) x.restore();
    }
    // v1.1.393 (Ofir 07:16): the eyes sit on top, as on the puck, so a marble slides under them, and their thin outline
    // keeps their edge in sight over a marble of a similar colour
    if (cur.eyes || cur.mood) { x.globalAlpha = a; eyes(cx, top); x.globalAlpha = 1; }
  }
  // Where the round screen's own circle is, in the drawing's own measures: as you zoom into a marble it goes from this screen's circle to the marble's, which becomes the next one's
  function glassAt(cam, cx, cy, R) {
    if (!domeOf()) return null; let r = R * uz, X = cx + panX, Y = cy + panY;
    if (cam) { const e = Math.max(0, cam.e), e1 = shrink ? Math.min(1, e / shrink.e0) : e; r = grow ? (R + (cam.m.r * cam.f - R) * e) * uz : R + (cam.m.r * Math.pow(cam.f, shrink.e0) - R) * e1; if (grow) { X = cx + panX * (1 - e); Y = cy + panY * (1 - e); } }
    const m = x.getTransform(); return { x: (X * DPR - m.e) / m.a, y: (Y * DPR - m.f) / m.a, r: r * DPR / m.a };
  }
  function loop(t) { try { frame(t); } catch (e) { running = false; failed('drawing', e); } }
  function frame(t) {
    if (!visible()) { running = false; return; }
    const raw = Math.min(.25, (t - (last || t)) / 1000), dt = Math.min(.033, raw); last = t; lastDt = dt;   // v1.0.346: zooms run on real time, so a slow frame can't stretch them
    sleepTick(raw); zoomStep(raw);
    if (intro < 1) { intro = calm ? 1 : Math.min(1, intro + dt / .7); if (intro >= 1) show(false, 'intro'); }
    else {
      if (zt < 1) { zt = calm ? 1 : Math.min(1, zt + raw / .3); D = Dfrom + (Dto - Dfrom) * ease(zt); }
      if (springBack) { uz += (1 - uz) * Math.min(1, raw * 14); if (Math.abs(1 - uz) < .004) { uz = 1; springBack = false; } layoutEditor(); }
      if (grow && grow.back) { grow.t -= raw / .2; if (grow.t <= 0) grow = null; }
      else if (grow && !grow.manual) {
        grow.t = Math.min(1, grow.t + raw * 1000 / ZM.open_ms); const g = grow.b;
        if (grow.t >= 1) { const name = g.go, c = opens(g); grow = null; cameIn = true; go(name, c); }   // v1.1.374: the screen takes the colour the marble showed
      }
      if (shrink) { shrink.t = Math.min(1, shrink.t + raw * 1000 / ZM.back_ms); if (shrink.p0) { const q = Math.min(1, backLeft(shrink) / Math.min(1, shrink.e0)); panX = shrink.p0[0] * q; panY = shrink.p0[1] * q; } if (shrink.t >= 1) { shrink = null; panX = panY = 0; } }
      if (cur.live && !grow && !shrink && !custom && cur.live() !== seenLive) sync();
      if (balls.some(b => b.eaten && b.eaten <= .01)) { sync(); }
      if (fields.length && fields[0].el.hidden !== (!!(grow || shrink) || zt < 1)) layFields();
      age += dt; for (const b of balls) if (b.pop !== undefined && b.pop < 1) { b.pop += raw / .3; if (b.pop >= 1) delete b.pop; }
      for (const b of balls) if (b.back && b.word < 1) b.word = Math.min(1, b.word + raw * 1000 / (ARC.rise_ms * (ARC.word_fade[1] - ARC.word_fade[0])));
      for (const b of balls) if (b.back && b.rise < 1) b.rise = Math.min(1, b.rise + raw * 1000 / ARC.rise_ms);
      step(dt);
      if (pendingScan !== false && !$('w_sheet')) { const was = pendingScan; pendingScan = false; if (txt() && txt() !== was) go('wallet'); }
    }
    placeCam();
    draw();
    dimNow += ((asleep === 3 ? .82 : asleep === 2 ? .38 : 0) - dimNow) * Math.min(1, raw * (asleep ? 1.5 : 8));
    if (verEl) verEl.style.opacity = String(Math.max(.15, 1 - dimNow * 1.1));
    if (dimNow > .005) { x.setTransform(DPR, 0, 0, DPR, 0, 0); x.fillStyle = 'rgba(6,10,22,' + dimNow.toFixed(3) + ')'; x.fillRect(0, 0, W, H); }
    requestAnimationFrame(loop);
  }

  /* ---------- touch: drag any marble; a quick tap (under 0.4 s, under 10 px) presses it ---------- */
  function pt(e) { const r = cv.getBoundingClientRect(); return toWorld(e.clientX - r.left, e.clientY - r.top); }
  const gap2 = () => { const [a, b] = [...touches.values()]; return Math.hypot(a[0] - b[0], a[1] - b[1]) || 1; };
  // When the finger really was there: a busy phone hands over several touches at once, and by the clock of that moment a gentle flick would look far too fast (v1.1.409, Ofir 10:48)
  const when = e => { const n = performance.now(); return e.timeStamp > 0 && e.timeStamp <= n && n - e.timeStamp < 1000 ? e.timeStamp : n; };
  function pdown(e) {
    if (performance.now() - wokeAt < 60) return;   // the touch that woke the eyes does nothing else
    touches.set(e.pointerId, [e.clientX, e.clientY]);
    if (touches.size === 2 && custom) { const q = custom; custom = null; q.up(0, 0, true); }
    if (touches.size === 2) { const under = ([px, py]) => { const [wx, wy] = toWorld(px, py); return balls.find(q => Math.hypot(q.x - wx, q.y - wy) < q.r); }, hitsUnder = [...touches.values()].map(under), on = hitsUnder[0] && hitsUnder[0] === hitsUnder[1] ? hitsUnder[0] : null, mid = under([(hitsUnder.length, [...touches.values()].reduce((s2, q) => s2 + q[0], 0) / 2), [...touches.values()].reduce((s2, q) => s2 + q[1], 0) / 2]); if (on) { on.vx = on.vy = 0; } drag = down = null; pinch = { d0: gap2(), z0: uz, b: on && !on.back ? on : null, r0: on ? on.r : 0, t0: performance.now(), f: 1, wm: toWorld(...midPt()) }; pinch.mode = pinch.b ? 'resize' : 'zoom'; pinch.mid = mid && mid.go && !mid.back ? mid : null; try { cv.setPointerCapture(e.pointerId); } catch (er) {} return; }
    if (intro < 1 || pinch) return; const [a, c] = pt(e), b = balls.find(q => Math.hypot(q.x - a, q.y - c) < q.r && (!q.back || Math.hypot(a - W / 2, c - H / 2) < D / 2)); if (!b && cur.grab && zt >= 1 && !grow && !shrink) { custom = cur.grab(a, c); if (custom) { cv.setPointerCapture(e.pointerId); if (document.activeElement && document.activeElement.className === 'cz_field') document.activeElement.blur(); return; } }
    if (!b) { const wr = wheelAt(a, c); if (wr >= 0) { cv.setPointerCapture(e.pointerId); wdrag = { r: wr, x0: a, lx: a, t: performance.now(), moved: 0 }; cur.wheels[wr].off = 0; return; } blank = { t: performance.now(), x: e.clientX, y: e.clientY }; return; }
    cv.setPointerCapture(e.pointerId); const n = when(e); drag = { b, ox: b.x - a, oy: b.y - c, t: n, sx: a, sy: c, lx: a, ly: c, lt: n, hist: [[n, a, c]] }; down = b; b.glide = 0; b.thrown = b.mayOut = b.out = false; b.sleep = false;
  }
  function pmove(e) {
    if (touches.has(e.pointerId)) touches.set(e.pointerId, [e.clientX, e.clientY]);
    if (pinch && touches.size >= 2) {
      const f = gap2() / pinch.d0; pinch.f = f;
      if (pinch.mode === 'open') {   // v1.0.348 (Ofir 02:55): spreading two fingers on a marble that opens a screen is the same zoom as a tap, under your fingers
        const b = pinch.b;
        if (f > 1 && !grow && !shrink) { if (b.pre) b.pre(); b.vx = b.vy = 0; grow = { b, t: 0, rT: Dmax(S[b.go]().zoom) / 2, manual: true }; }
        if (grow && grow.manual) grow.t = Math.max(0, Math.min(1, Math.log(Math.max(1, f)) / Math.log(3.5)));
      } else if (pinch.mode === 'resize') { pinch.b.r = Math.max(22 * k(), Math.min(D * .9, pinch.r0 * f)); pinch.b.vx = pinch.b.vy = 0; }
      else { setZoom(pinch.z0 * f); const [mx, my] = midPt(); panX = mx - W / 2 - (pinch.wm[0] - W / 2) * uz; panY = my - H / 2 - (pinch.wm[1] - H / 2) * uz; clampPan(); }
      return;
    }
    if (custom) { const [a, c] = pt(e); custom.move(a, c); return; }
    if (wdrag) {   // the wheel follows the finger; each whole step it passes moves the number by one
      const [a] = pt(e), w = cur.wheels[wdrag.r], st = WH.step * k(); wdrag.moved = Math.max(wdrag.moved, Math.abs(a - wdrag.x0)); w.off = (w.off || 0) + (a - wdrag.lx); wdrag.lx = a;
      while (w.off <= -st / 2 && wheelMove(w, 1)) w.off += st;
      while (w.off >= st / 2 && wheelMove(w, -1)) w.off -= st;
      w.off = Math.max(-st * .45, Math.min(st * .45, w.off));   // at Off or 10 minutes it stops
      return;
    }
    if (blank && touches.size < 2 && (e.buttons || e.pointerType === 'touch')) { const dx = e.clientX - (blank.lx || blank.x), dy = e.clientY - (blank.ly || blank.y); if (blank.pan || Math.hypot(e.clientX - blank.x, e.clientY - blank.y) > 10) { blank.pan = true; panX += dx; panY += dy; clampPan(); layoutEditor(); } blank.lx = e.clientX; blank.ly = e.clientY; return; }
    if (!drag || drag.b.back) return; const [a, c] = pt(e), n = when(e), b = drag.b, s = Math.max(.008, (n - drag.lt) / 1000);
    b.vx = (a - drag.lx) / s; b.vy = (c - drag.ly) / s; b.x = a + drag.ox; b.y = c + drag.oy; drag.lx = a; drag.ly = c; drag.lt = n;
    drag.hist.push([n, a, c]); while (drag.hist.length > 2 && n - drag.hist[0][0] > 100) drag.hist.shift();
  }
  // A quick tap on empty space, or on a marble, followed by another within 0.3 s is a double tap: it zooms in and presses nothing
  let custom = null;   // v1.1.403: a finger on something a screen moves itself, as the addresses
  let blank = null, lastTap = 0, pendingPress = null;
  function zoomOut() { if (stack.length > 1) goBack(); else setZoom(uz / (1 + tapStep() / 100)); }
  // v1.1.390 (Ofir 04:23): a double tap zooms smoothly, centred on where you tapped, with the same easing and time as the
  // open and Back zoom; the view moves with it so the tapped spot stays under your finger
  let zAnim = null;
  function zoomTo(z, sx, sy) {
    const out = OUTER_X * 1.6, z1 = Math.max(1 / out, Math.min(3, z)); if (sx === undefined) { sx = W / 2; sy = H / 2; }
    zAnim = { z0: uz, z1, w: toWorld(sx, sy), sx, sy, t: 0 };
  }
  function zoomStep(raw) {
    if (!zAnim) return; zAnim.t = Math.min(1, zAnim.t + raw / .32); const e = ease(zAnim.t);
    uz = zAnim.z0 * Math.pow(zAnim.z1 / zAnim.z0, e); panX = zAnim.sx - W / 2 - (zAnim.w[0] - W / 2) * uz; panY = zAnim.sy - H / 2 - (zAnim.w[1] - H / 2) * uz; clampPan(); layoutEditor();
    if (zAnim.t >= 1) zAnim = null;
  }
  function tapped(b, tx, ty) {
    const n = performance.now();
    if (n - lastTap < 250) {
      lastTap = 0; if (pendingPress) { clearTimeout(pendingPress); pendingPress = null; }
      if (b && b.go) press(b);   // a double tap on a marble that opens a screen opens it, the same zoom as a tap
      else zoomTo(uz >= 2.99 ? 1 : uz * (1 + tapStep() / 100), tx, ty);
      return true;
    }
    lastTap = n; return false;
  }
  function pup(e) {
    touches.delete(e.pointerId);
    if (pinch) {
      if (touches.size < 2) {
        const q = pinch; pinch = null;
        // v1.0.348 (Ofir 02:55): one zoom for everything. A quick two-finger tap zooms out a level; a spread on a marble
        // that went past a third of the way opens its screen, otherwise it springs back; on a screen past the first,
        // pinching the circle below 80% goes Back, and anything less springs back to normal size
        if (performance.now() - q.t0 < 200 && Math.abs(q.f - 1) < .05) {   // v1.1.384: only a real two-finger tap, never a small pinch
          if (grow && grow.manual) grow = null; zoomOut(); return; }
        if (q.mode === 'open' && grow && grow.manual) { if (grow.t > .33) grow.manual = false; else { grow.manual = false; grow.back = true; } }
        // v1.0.357 (Ofir 03:15): two fingers both on one marble resize it again; a spread with the fingers around a marble
        // that opens a screen, past 1.6 times, opens that screen
        // v1.1.384 (Ofir 04:11): a pinch only zooms and moves the view, steadily, with no jumps, and never opens a screen.
        // v1.1.386 (Ofir 04:14): let go below 0.6 on a screen past the first and it goes Back, with the Back zoom, carrying on
        // from exactly where the pinch left the view
        if (q.mode === 'zoom' && stack.length > 1 && uz < .6 && !grow && !shrink) goBack(uz);
      }
      return;
    }
    if (custom) { const [a, c] = pt(e), q = custom; custom = null; q.up(a, c, false); return; }
    if (wdrag) {   // a tap on a side number steps once towards it
      const q = wdrag, w = cur.wheels[q.r]; wdrag = null;
      if (q.moved < 8 * k() && performance.now() - q.t < 400) { const d = q.x0 - wheelX(w); if (Math.abs(d) > WH.step * k() * .5 && wheelMove(w, d > 0 ? 1 : -1)) w.off = (d > 0 ? 1 : -1) * WH.step * k(); }
      if (cur.balls.includes(TRY)) dropTry();
      return;
    }
    if (blank) { const q = blank; blank = null; if (q.pan) return; if (performance.now() - q.t < 300 && Math.hypot(e.clientX - q.x, e.clientY - q.y) < 12 && !tapped(null, e.clientX, e.clientY) && cur.tapWord) { const [a, c] = pt(e), n = wordAt(a, c); if (n >= 0) pendingPress = setTimeout(() => { pendingPress = null; if (cur.tapWord) cur.tapWord(n); }, 250); } return; }
    if (!drag) return; let [a, c] = pt(e); const b = drag.b, quick = performance.now() - drag.t < 400 && Math.hypot(a - drag.sx, c - drag.sy) < 10;
    if (!quick) {   // the speed over the last tenth of a second, so a finger that stopped before lifting leaves the marble still
      const n = when(e), h = drag.hist.filter(q => n - q[0] <= 100), o = h[0] || [n, a, c], t = Math.max(.03, (n - o[0]) / 1000); throwBall(b, (a - o[1]) / t, (c - o[2]) / t);
    }
    const pulled = b.back && drag.sy - c > 24 * k(); if (b.back) a = drag.sx;   // swiped up from the bottom arc, which brings that page in: the same as a tap on it
    if (b.big && mycSwipe(a - drag.sx, c - drag.sy)) { drag = null; down = null; b.vx = b.vy = 0; return; }   // on the big color of My colors
    drag = null; down = null; if (b.back || b.pick) b.at = a; if (pulled) { press(b); return; } if (quick) { b.vx = b.vy = 0; if (b.now) press(b);   // sound may only start inside the tap itself, so it doesn't wait to see if a second tap comes
      else if (!tapped(b, e.clientX, e.clientY)) pendingPress = setTimeout(() => { pendingPress = null; press(b); }, 250); }
  }

  /* ---------- in and out ---------- */
  // v1.0.319: while the circle is open, the cards page under it can't be reached by Tab or a screen reader
  function setInert(on) { const a = $('a_app'); if (a) { a.inert = on; if (on) a.setAttribute('aria-hidden', 'true'); else a.removeAttribute('aria-hidden'); } }
  function showCards() {
    if (!root) return; root.classList.add('cz_off'); document.documentElement.classList.remove('cz_on'); back.hidden = false; setInert(false);
    if (document.activeElement === ed) ed.blur();
    window.scrollTo(0, 0);
  }
  function open() {
    if (!root) build();
    root.classList.remove('cz_off'); document.documentElement.classList.add('cz_on'); back.hidden = true; setInert(true);
    stack = ['home']; tints = [null]; saved = []; shrink = grow = null; cur = S.home(); balls = []; intro = calm ? 1 : 0; D = 0; size();
    if (calm) show();
    if (!running) { running = true; last = 0; requestAnimationFrame(loop); }
  }
  // v1.0.372 (Ofir 03:44): if the circle view ever fails to start, it says so, in the console and in a line at the top
  // of the page, instead of quietly leaving the old page showing
  function failed(where, e) {
    try { console.error('Circle view failed (' + where + ')', e); } catch (er) {}
    try { if (!$('cz_fail')) { const n = document.createElement('div'); n.id = 'cz_fail'; n.style.cssText = 'position:fixed;left:8px;right:8px;top:8px;z-index:900;padding:8px 10px;border-radius:10px;background:#EAC8CF;color:#411A23;font:600 13px system-ui,sans-serif'; n.textContent = 'The circle view hit an error (' + where + ': ' + ((e && e.message) || e) + '). Reload to try again.'; document.body.append(n); } } catch (er) {}
  }
  function start() {
    if (!$('a_go') || !$('a_txt')) return;
    let classic = false; try { classic = localStorage.getItem(VIEW_KEY) === 'classic'; } catch (e) {}
    try { build(); if (classic) { root.classList.add('cz_off'); back.hidden = false; } else open(); } catch (e) { failed('start', e); }
  }
  window.CIRCLE_UI = { open, showCards, wordAt, probe: { arc: () => stack.length > 1 ? { ...leads(), pair: arcPair() } : null, pace: () => pace, sleep: () => ({ level: asleep, saver: saver === 1 }), balls: () => balls, R: () => D / 2, cy: () => H / 2, k, throwBall, top: () => ARC.top, reset: () => { settled = 0; E0 = NaN; } }, where: l => { const b = balls.find(q => q.label === l); return b && { x: b.x, y: b.y }; }, colorsNow: () => balls.map(b => [b.label, (b.pair || b.shown || [])[0], b.go || null]), screenNow: () => { const t = theme(); return [stack[stack.length - 1], t ? t.paper : null, lastEntry]; } };
  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', () => setTimeout(start, 0)); else setTimeout(start, 0);
})();
