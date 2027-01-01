/* typed-signs.js: the signs in a text that somebody types himself, a phrase or a passphrase, that would stand in his way later. Only the web app has them: the phone's or the computer's keyboard types them, the device's can't.
   A new text has to be one that the device can type too: an emoji stops it, and any other sign that the device's keyboard (shared/styles.js typing.layers) lacks gets a line. Only what counts for the seed phrase is looked at.
   Many phones turn a typed ' or " into a curly one and -- into a long dash by themselves, which gives another seed phrase. In a new text they turn back at once. Where a text is opened they stay as they are, and a switch, on at first, takes the plain ones in their place.
   Numbers: shared/styles.js typed_signs. js/circle.js calls window.TYPED_SIGNS(api) once. */
window.TYPED_SIGNS = api => {
  'use strict';
  const S = window.SHARED_STYLES.typed_signs, TEXT = window.TEXT, KEYED = new Set([' ', ...Object.values(window.SHARED_STYLES.typing.layers).flat().join('')]);
  const EMOJI = /\p{Regional_Indicator}{2}|[\d#*]\uFE0F?\u20E3|(?:\p{Emoji_Presentation}|\p{Extended_Pictographic}(?=\uFE0F|\p{Emoji_Modifier}))[\uFE0F\p{Emoji_Modifier}]*(?:\u200D\p{Extended_Pictographic}[\uFE0F\p{Emoji_Modifier}]*)*/u;
  const CURLY = { '‘': "'", '’': "'", '‚': "'", '‛': "'", '“': '"', '”': '"', '„': '"', '‟': '"', '—': '--' }, ANY = new RegExp('[' + Object.keys(CURLY).join('') + ']', 'g'), plain = t => t.replace(ANY, c => CURLY[c]);
  const seen = c => /^[\p{C}\p{Z}]+$/u.test(c) ? 'U+' + c.codePointAt(0).toString(16).toUpperCase().padStart(4, '0') : c;   // one that can't be seen is told by its number
  const odd = (t, read) => (t.match(/\P{M}\p{M}*|\p{M}+/gu) || []).find(c => [...read(c).toLowerCase()].some(q => !KEYED.has(q)));
  /* fresh: a new text; covered: it stands there as dots, so none of it is named */
  function note(t, read, { fresh, covered } = {}) {
    const emoji = fresh && t.match(EMOJI), c = !emoji && odd(t, read); return { says: emoji ? LANG(TEXT.pages.words_instead_of, { c: emoji[0] }) : !c ? '' : covered ? LANG(TEXT.pages.device_cant_type_all_yet) : LANG(TEXT.pages.device_cant_type_yet, { c: seen(c) }), stops: !!emoji };
  }
  /* In the field itself, as it is typed; the place of the next letter stays */
  function straighten(field) { const was = field.value, to = plain(was); if (to === was) return; const at = plain(was.slice(0, field.selectionStart)).length; field.value = to; field.setSelectionRange(at, at); }
  /* The switch of one page. text(): what stands in its field, read: what of a text counts, y: where its row stands */
  function choice({ text, read, y }) {
    let on = true, slid = 1, was = null, found = ''; const sign = () => { const t = text(); if (t === was) return found; was = t; const c = t.match(ANY); found = c && read(t) !== read(plain(t)) ? c[0] : ''; if (!found) { on = true; slid = 1; } return found; };
    const flip = () => { on = !on; window.CLICK.play(); api.said(LANG(on ? TEXT.pages.name_on : TEXT.pages.name_off, { name: says() })); api.wake(); }, says = () => sign() === '—' ? LANG(TEXT.pages.phone_typed_long) : LANG(TEXT.pages.phone_typed_curly, { c: sign(), p: CURLY[sign()] });
    return {
      shows: () => !!sign(), out: () => sign() && on ? plain(text()) : text(),
      keys: () => sign() ? [{ label: says(), act: flip }] : [],
      paint(x, cx, cy, R) {
        if (!sign()) return; const { ink, paper } = api.theme(), to = LANG.rtl ? -1 : 1, px = S.px * api.k(), room = (S.x[1] - S.x[0]) * R - 34 * S.switch * R / 188; slid += ((on ? 1 : 0) - slid) * (api.calm() ? 1 : Math.min(1, api.dt() * 14)); if (Math.abs(slid - on) > .01) api.wake();
        x.textBaseline = 'middle'; x.textAlign = LANG.rtl ? 'right' : 'left'; x.fillStyle = ink; x.font = api.font('500', S.px); const rows = api.wrap(says(), room); rows.forEach((l, i) => x.fillText(l, cx + to * S.x[0] * R, cy + y * R + (i - (rows.length - 1) / 2) * px * S.line)); x.textAlign = 'center';
        api.toggle(cx + to * S.x[1] * R, cy + y * R, S.switch * R / 188, slid, ink, paper);
      },
      grab(a, c) { const { cx, cy, R } = api.circle(), at = (X, Y) => !!sign() && Math.abs(Y - cy - y * R) < S.high * R && Math.abs(X - cx) < .8 * R; return at(a, c) ? { move() {}, up(X, Y, lost) { if (!lost && at(X, Y)) flip(); } } : null; },
    };
  }
  return { note, straighten, choice, S };
};
