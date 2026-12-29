/* The voice recorder's pages (task 21), as on big Jonemo (its main/recorder_ui.inc): Settings > Extras > Voice recorder. All it says is shared/menu.js recorder, where things stand is
   shared/styles.js recorder; the sound and the keeping are js/recorder.js. js/circle.js calls window.CIRCLE_RECORDER(api) once and takes these screens in with its own.
     Voice recorder   Record, and Recordings at the edge
     Recording        the whole glass dark red, a dot that beats, the time, the live wave, Stop. Any way out of it stops it and keeps what there is; nothing but the press on Record starts it
     Recordings       the eight newest as circles, the longer the bigger, and Older at the edge
     Today, 10:28     one of them: its wave, where a finger goes to a place in it, Play, Delete at one side, which asks first, and Save file at the other: a phone has no card to take out */
window.CIRCLE_RECORDER = function (api) {
  'use strict';
  const M = window.SHARED_MENU, SC = M.screens.recorder, T = { ...SC.words, ...SC.words_web }, ST = window.SHARED_STYLES, RS = ST.recorder, SD = ST.side, LOW = ST.bottom_arc.top, E = window.RECORDER, tr = window.WORDS.say, MONTHS = M.screens.clock.rows.find(r => r.id === 'month').names;
  const px = v => v * 390 / 360, font = (w, v) => api.font(w, px(v)), two = v => String(v).padStart(2, '0'), long = s => { s = Math.floor(s); return s < 3600 ? Math.floor(s / 60) + ':' + two(s % 60) : Math.floor(s / 3600) + ':' + two(Math.floor(s / 60) % 60) + ':' + two(s % 60); };
  const time = w => { const t = new Date(w); return t.getHours() + ':' + two(t.getMinutes()); }, day = w => { const t = new Date(w); return t.toDateString() === new Date().toDateString() ? tr(T.today) : LANG.now === 'en' ? MONTHS[t.getMonth()] + ' ' + t.getDate() : t.toLocaleDateString(LANG.local + '-u-nu-latn', { month: 'short', day: 'numeric' }); };
  const at = { saved: '', open: null, line: '', lineT: 0, room: 0, note: ['', '', ''], shown: false };   // open: the recording whose page is up; line: what is said for a moment in place of what stands there
  const tint = r => SC.tints[r.tint % SC.tints.length], pageOf = r => () => api.look(tint(r), false), red = r => tint(r) === 'Burgundy' ? 'Glacier' : 'Burgundy';
  const A0 = window.SHARED_STYLES.sign_at;
  const main = (label, r, look, act, more) => ({ label, rf: r, fix: [0, LOW - .044 - r], px: px(20), look, act, ...more });   // the page's one round button, on the arc
  function side(label, left, look, more) { const D = 1 - SD.peek + SD.r, x = Math.sqrt(D * D - SD.low * SD.low); return { label, rf: SD.r, fix: [left ? -x : x, SD.low], rim: true, peeks: true, look, ...more }; }
  // A wave is a string from side to side, shared/styles.js wave. As string_follow and string_draw in esp32/main/ui.c
  const WV = window.SHARED_STYLES.wave, between = (a, v, b) => Math.max(a, Math.min(b, v)), quiet = () => ({ floor: 0, amp: 0, s: Array(WV.points).fill(0), at: 0, heard: 0, steps: 0 });
  function follow(g, v, steps) {   // v: the newest piece of sound
    const now = performance.now(); g.amp *= Math.exp(-between(1, now - g.at, 200) / WV.fall_ms); if (g.amp < .004) g.amp = 0; g.at = now; if (!v || steps === g.steps) return;
    const since = g.heard ? between(1, now - g.heard, 200) : 0, peak = Math.max(1, ...v.map(Math.abs)); g.heard = now; g.steps = steps; g.floor = between(WV.least, g.floor ? g.floor + (peak - g.floor) * (1 - Math.exp(-since / (peak < g.floor ? WV.drop_ms : WV.rise_ms))) : peak, WV.most);
    const least = g.floor * WV.gate; if (peak > least) { g.amp = Math.max(g.amp, Math.min(1, Math.log(peak / least) / Math.log(WV.loud / least)) ** WV.curve); g.s = v.map(q => q / peak); }
  }
  function string(g, cx, cy, R, s, amp, w, y, h, held, lit) {   // held: at both its ends; lit: how much of it is in full, 0 to 1; the rest is fainter
    const n = s.length, more = amp ? 4 : 1, all = (n - 1) * more, a0 = g.globalAlpha, at = Array.from({ length: all + 1 }, (_, k) => {
      const i = Math.min(Math.floor(k / more), n - 2), t = (k - i * more) / more, u = k / all, X = (u - .5) * w, a = s[Math.max(i - 1, 0)], b = s[i], p = s[i + 1], q = s[Math.min(i + 2, n - 1)], v = b + .5 * t * (p - a + t * (2 * a - 5 * b + 4 * p - q + t * (3 * (b - p) + q - a)));
      return [cx + X * R, cy + (y + between(-1, v, 1) * amp * Math.min(h, Math.max(0, Math.sqrt(Math.max(0, WV.glass ** 2 - X * X)) - Math.abs(y))) * (held ? Math.max(0, Math.sin(u * Math.PI)) ** .6 : 1)) * R]; });
    g.strokeStyle = api.theme().ink; g.lineWidth = WV.line * R; g.lineCap = g.lineJoin = 'round'; const to = Math.round(between(0, lit, 1) * all);
    for (const [a, z, o] of [[to, all, RS.whole.rest], [0, to, 1]]) if (z > a) { g.globalAlpha = a0 * o; g.beginPath(); for (let k = a; k <= z; k++) g.lineTo(...at[k]); g.stroke(); } g.globalAlpha = a0;
  }
  const put = (g, t, X, Y, f, ink) => { g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = f; g.fillStyle = ink || api.theme().ink; g.fillText(tr(t), X, Y); };
  const says = (t, ms) => { at.line = t; at.lineT = performance.now() + (ms || RS.said_ms); if (t) api.said(tr(t)); };

  // ---------- Record ----------
  function note(why) { const w = { no_mic: ['care', T.no_mic, T.no_mic_say], not_made: ['care', T.not_made, T.not_made_say], no_room: ['care', T.no_room, T.no_room_say] }[why] || ['care', T.not_made, T.not_made_say]; at.note = w; }
  async function record() {
    if (E.on() || E.starting()) return; at.saved = ''; let r = null;
    try { r = await E.start({ onend: over, still: () => api.screen() === 'recorder' }); } catch (e) { if (api.screen() !== 'recorder') return; note(e.message); api.into('rec_note', SC.items[0].label); return; }
    if (!r) return; at.room = 0; at.string = null; api.into('recording', SC.items[0].label); if (api.screen() !== 'recording') E.stop(); else api.said(tr(T.recording));
  }
  function openAfter(r) { at.open = r; at.shown = false; E.ready(r); api.into('rec_one', T.stop); }
  function halt() { const r = E.stop(); if (r) openAfter(r); else api.back(); }
  function over(r, why) {   // it ended by itself
    if (api.screen() !== 'recording') return; if (r && r.samples > 2 * E.RATE || r && why !== 'full') openAfter(r); else { if (r) E.remove(r.id); note(why === 'full' ? 'no_room' : why); api.into('rec_note', T.stop); }
  }
  function digits(g, t, cx, y, v) { g.font = font('500', v); const w = Math.max(...'0123456789'.split('').map(c => g.measureText(c).width)) * 1.02, c = g.measureText(':').width * 1.35, all = [...t].reduce((s, q) => s + (q === ':' ? c : w), 0); let X = cx - all / 2; for (const q of t) { const u = q === ':' ? c : w; put(g, q, X + u / 2, y, g.font); X += u; } }   // every number in a place of its own, so that nothing shivers
  function paintLive(g, cx, cy, R) {
    const ink = api.theme().ink, left = E.left(), near = left !== null && left < RS.tell_s, t = near ? tr(T.nearly) + ': ' + (left >= 60 ? LANG(TEXT.recorder.n_min_left, { n: Math.floor(left / 60) }) : LANG(TEXT.recorder.n_s_left, { n: left })) : '', a0 = g.globalAlpha, L = RS.live, mix = (a, b) => a + (b - a) * at.room; at.room += Math.max(-.12, Math.min(.12, (near ? 1 : 0) - at.room));
    const f = font('500', 20), X = cx + px(13) * api.k(), Y = cy + RS.word_y * R; put(g, T.recording, X, Y, f); const w = g.measureText(tr(T.recording)).width;
    g.globalAlpha = a0 * (api.calm() ? 1 : .35 + .65 * (.5 + .5 * Math.cos(performance.now() / 1000 / RS.beat_s * 2 * Math.PI))); g.fillStyle = ink; g.beginPath(); g.arc(X - w / 2 - px(18) * api.k(), Y, px(8) * api.k(), 0, Math.PI * 2); g.fill(); g.globalAlpha = a0;
    digits(g, long(E.on() ? E.seconds() : at.was || 0), cx, cy + RS.time_y * R, 40); if (E.on()) { at.was = E.seconds(); follow(at.string || (at.string = quiet()), E.string(), E.pieces()); }
    { const q = at.string || quiet(); string(g, cx, cy, R, q.s, q.amp, L.w, mix(L.y, L.ask_y), mix(L.h, L.ask_h), true, 1); } if (t) put(g, t, cx, cy + RS.ask_text_y * R, font('400', window.SHARED_STYLES.texts.say_px));
  }

  // ---------- Recordings: a page of them is a screen of its own, so that Back from the older ones comes to the newer ones ----------
  const pageId = p => p ? 'recordings_' + p : 'recordings', pageLook = p => () => api.look(p & 1 ? 'Lavender' : 'Glacier', true), some = p => E.list().slice(p * RS.a_page, (p + 1) * RS.a_page), sure = p => { const id = pageId(p); if (!S[id]) { S[id] = listed(p); M.bottom_arc.pages[id] = M.bottom_arc.pages.recordings; } api.add(S); return id; };
  const listed = p => () => {
    const L = some(p); if (!L.length) return { zoom: 1.35, title: tr(T.empty), sub: tr(T.empty_say), mood: 'good', balls: [], live: E.version };
    const balls = [], names = new Set(); if (E.list().length > (p + 1) * RS.a_page) balls.push({ label: T.older, edge: .8, r: 40, look: pageLook(p + 1), go: sure(p + 1) });
    for (const r of L) {
      let label = time(r.when); while (names.has(label)) label += '\u200b'; names.add(label);   // two of the same minute: the same to read, and still two
      const size = RS.least + RS.more * Math.max(0, Math.min(1, Math.log(r.samples / E.RATE / RS.from_s) / Math.log(RS.times)));
      balls.push({ label, note: day(r.when), own: true, r: size * Math.min(1.25, Math.sqrt(8 / Math.max(5, L.length))) * 195, look: pageOf(r), leads: r === at.open ? 'rec_one' : undefined, act: b => { at.open = r; at.shown = true; E.ready(r); for (const q of api.balls()) q.leads = q === b ? 'rec_one' : undefined; api.into('rec_one', b.label); } });
    }
    return { map: true, title: tr(T.list), balls, live: E.version };
  };

  // ---------- one of them ----------
  function paintOne(g, cx, cy, R) {
    const r = at.open; if (!r) return; const W = RS.whole, p = E.at(), t = performance.now() < at.lineT && at.line || (r.flags & E.CUT ? T.cut : r.flags & E.FULL ? T.full : r.flags & E.LONG ? T.long : T.plays), y = cy + RS.times_y * R, w = (r.shape.length - 1) * W.step / 2 * R, f = font('400', 16), a0 = g.globalAlpha;
    put(g, titleOf(r), cx, cy + RS.name_y * R, font('600', 20)); put(g, t, cx, cy + RS.line_y * R, font('400', window.SHARED_STYLES.texts.say_px)); string(g, cx, cy, R, Array.from(r.shape, (q, i) => (i % 2 ? 1 : -1) * q / 255), 1, (r.shape.length - 1) * W.step, W.y, W.h, false, p ? p / r.samples : 1);   // before it is played all of it is in full
    g.font = f; g.fillStyle = api.theme().ink; g.textAlign = 'left'; g.fillText(long(p / E.RATE), cx - w, y); g.globalAlpha = a0 * .75; g.textAlign = 'right'; g.fillText(long(r.samples / E.RATE), cx + w, y); g.globalAlpha = a0;
  }
  const titleOf = r => day(r.when) + ', ' + time(r.when), word = () => E.playing() ? T.pause : T.play;
  function toggle() { if (E.playing()) E.pause(); else { const r = at.open; if (E.at() + E.RATE / 20 >= r.samples) E.seek(0); if (!E.play()) return; } name(); }
  let playSays = T.play; function name() { if (playSays !== word()) { api.rename(playSays, word()); playSays = word(); api.face(playSays, E.playing() ? 'pause' : 'play'); } }
  function grab(a, b) {   // on the wave: to that place in it
    const { cx, cy, R } = api.circle(), W = RS.whole, r = at.open; if (!r || Math.abs((b - cy) / R - W.y) > W.reach || Math.abs(a - cx) > .86 * R) return null; const w = (r.shape.length - 1) * W.step * R, to = q => E.seek(Math.max(0, Math.min(1, (q - cx + w / 2) / w)) * (r.samples - 1)); to(a); return { move: q => to(q), up() {} };
  }
  addEventListener('keydown', e => { if (api.screen() !== 'rec_one' || !api.up()) return; const d = { ArrowLeft: -5, ArrowRight: 5 }[e.key]; if (d) { e.preventDefault(); E.seek(E.at() + d * E.RATE); } });
  async function save() { const r = at.open; if (!r || at.saving) return; at.saving = true; try { const how = await E.save(r); if (how === 'file') says(T.saved_file); } catch (e) { says(T.not_saved); } at.saving = false; }
  async function remove() {
    const r = at.open; if (!r || at.going) return; at.going = true; E.shut(); try { await E.remove(r.id); } catch (e) { at.going = false; note('not_made'); at.note = ['care', T.not_deleted, T.not_deleted_say]; api.into('rec_note', T.delete); return; }
    at.going = false; if (api.screen() !== 'rec_sure') return; at.open = null; const p = +(api.under(2) || '').split('_')[1] || 0; api.dropUnder(p && !some(p).length ? 2 : 1); api.back();
  }

  const S = {
    recorder: () => ({ map: true, title: tr(SC.title), sub: at.saved, balls: api.menuBalls('recorder', { record: { act: record }, recordings: { go: 'recordings' } }), leave: () => { at.saved = ''; } }),
    recording: () => ({ zoom: 1, title: '', full: true, paint: paintLive, tick: () => api.awake(), leave: () => { const r = E.stop(); if (r && r.samples >= .3 * E.RATE) at.saved = tr(T.saved) + ', ' + long(r.samples / E.RATE); },   // any way out: it stops, and what there is is kept
      balls: [main(T.stop, RS.stop_r, () => api.look(E.now() ? tint(E.now()) : at.stopLook || 'Citrus', false), halt)] }),
    recordings: listed(0),
    rec_one: () => {
      const r = at.open; if (!r) return { zoom: 1, title: '', full: true, balls: [] }; M.bottom_arc.pages.rec_one = titleOf(r); playSays = word();
      if (!at.shown) { at.shown = true; api.swapUnder('recordings', pageLook(0)()); }   // straight from Stop: Back leads to the list that it is in now
      return { zoom: 1, title: '', full: true, paint: paintOne, grab, tick: () => { name(); if (E.playing()) api.awake(); }, leave: () => { if (E.playing()) E.pause(); },
        balls: [api.act(word(), E.playing() ? 'pause' : 'play', A0.record[0], toggle, { rf: RS.play_sign }), side(T.delete, false, () => api.look(red(r), true), { go: 'rec_sure' }), api.act(T.save_file, 'save', A0.record[1], save)] };
    },
    rec_sure: () => { const r = at.open; return { zoom: 1, title: '', full: true, paint: (g, cx, cy, R) => { if (!r) return; put(g, T.sure, cx, cy - .5 * R, font('600', 28)); put(g, titleOf(r), cx, cy - .32 * R, font('500', 20)); put(g, T.gone, cx, cy - .19 * R, font('400', window.SHARED_STYLES.texts.say_px)); }, balls: [main(T.delete, RS.sure_r, () => api.look(r ? red(r) : 'Burgundy', false), remove)] }; },
    rec_note: () => ({ zoom: 1.35, title: tr(at.note[1]), sub: tr(at.note[2]), mood: at.note[0], balls: [] }),
  };
  return { screens: S, load: () => { E.load(); }, busy: () => E.on() || E.playing(), count: () => E.list().length, wipe: () => E.wipe(), at,
    too: () => { const n = E.list().length; return n ? ' ' + (n === 1 ? tr(T.too_one) : tr(T.too).replace('N', n)) : ''; } };
};
