/* Page code for cards.html: one page that is either the offline signer or the online phone.
   Written for this project. It uses:
     - the hidden generator from index.html (the #engine block in cards.html, run by js/page.js),
       so the same poem gives the same 12 words and the same addresses as on index.html
     - window.HIU     the outside libraries (js/libraries.js)
     - window.WALLET  view-only keys, balances, payments and signing (js/wallet.js)

   Offline signer: make or type the poem, see the BIP39 mnemonic and the address cards, show the
   view-only key as a QR code, and sign payments that come from the online phone as QR codes.
   The poem and the keys are never saved and never leave this phone.
   Online phone: scan the view-only key once (it is kept on this phone), see every address and its
   balance, make a payment as a QR code, scan the signed payment back and send it to the network. */
(function () {
  'use strict';
  const $ = id => document.getElementById(id);
  function el(tag, cls, text) { const e = document.createElement(tag); if (cls) e.className = cls; if (text != null) e.textContent = text; return e; }
  const ready = () => window.HIU && window.WALLET && window.APP_COINS;
  const ROLE_KEY = 'cards.role', VIEW_KEY = 'cards.view';
  const store = {   // localStorage can be blocked (private mode, some embeds); the page still works without it
    get(k) { try { return localStorage.getItem(k); } catch (e) { return null; } },
    set(k, v) { try { v == null ? localStorage.removeItem(k) : localStorage.setItem(k, v); } catch (e) {} },
  };

  /* ---------- Colours: the same 7 pastels as the generator, each with its dark ink ---------- */
  const PASTELS = [['#C8DDEA', '#1C3340'], ['#EAC8CF', '#411A23'], ['#C8D3EA', '#1C2840'], ['#D7C8EA', '#2C1C40'], ['#DBEAC8', '#31401C'], ['#F0EDC2', '#494612'], ['#C8CCEA', '#1C2040']];
  let lastPastel = null;
  function pastel() { let p; do { p = PASTELS[Math.floor(Math.random() * PASTELS.length)]; } while (p === lastPastel); lastPastel = p; return p; }
  function paint(e, p, inverted) {
    if (inverted) p = [p[1], p[0]];
    e.style.backgroundColor = p[0]; e.style.setProperty('--bg', p[0]); e.style.setProperty('--ink', p[1]); e.style.color = p[1];
    e.classList.toggle('c_inv', !!inverted);
    return e;
  }
  const DEEP_BLUE = ['#C8D3EA', '#1C2840'];

  /* ---------- Icons ---------- */
  const ICON = {
    copy: '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><rect x="8.5" y="8.5" width="11" height="11" rx="2.5"/><path d="M15.5 8.5V6.5c0-1.1-.9-2-2-2h-7c-1.1 0-2 .9-2 2v7c0 1.1.9 2 2 2h2"/></svg>',
    paste: '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><rect x="6" y="4.5" width="12" height="16" rx="2.5"/><path d="M9.5 4.5V3.8c0-.7.5-1.3 1.2-1.3h2.6c.7 0 1.2.6 1.2 1.3v.7"/><path d="M9.5 11h5M9.5 14.5h5"/></svg>',
    check: '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M5 12.5l4.5 4.5L19 7.5"/></svg>',
    clear: '<svg viewBox="0 0 24 24" width="20" height="20" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><path d="M6 6l12 12M18 6L6 18"/></svg>',
    scan: '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.7" stroke-linecap="round" stroke-linejoin="round"><path d="M4 8V5.5A1.5 1.5 0 0 1 5.5 4H8M16 4h2.5A1.5 1.5 0 0 1 20 5.5V8M20 16v2.5a1.5 1.5 0 0 1-1.5 1.5H16M8 20H5.5A1.5 1.5 0 0 1 4 18.5V16M4 12h16"/></svg>',
  };
  // Coin logos: the same one-colour drawings as the generator, no circles.
  function coinIcon(id) {
    if (id === 'btc') return '<svg viewBox="13 9 38 46"><path fill="currentColor" d="M46.103,27.444c0.637-4.258-2.605-6.547-7.038-8.074l1.438-5.768l-3.511-0.875l-1.4,5.616c-0.923-0.23-1.871-0.447-2.813-0.662l1.41-5.653l-3.509-0.875l-1.439,5.766c-0.764-0.174-1.514-0.346-2.242-0.527l0.004-0.018l-4.842-1.209l-0.934,3.75c0,0,2.605,0.597,2.55,0.634c1.422,0.355,1.679,1.296,1.636,2.042l-1.638,6.571c0.098,0.025,0.225,0.061,0.365,0.117c-0.117-0.029-0.242-0.061-0.371-0.092l-2.296,9.205c-0.174,0.432-0.615,1.08-1.609,0.834c0.035,0.051-2.552-0.637-2.552-0.637l-1.743,4.019l4.569,1.139c0.85,0.213,1.683,0.436,2.503,0.646l-1.453,5.834l3.507,0.875l1.439-5.772c0.958,0.26,1.888,0.5,2.798,0.726l-1.434,5.745l3.511,0.875l1.453-5.823c5.987,1.133,10.489,0.676,12.384-4.739c1.527-4.36-0.076-6.875-3.226-8.515c2.294-0.529,4.022-2.038,4.483-5.155z M38.087,38.69c-1.085,4.36-8.426,2.003-10.806,1.412l1.928-7.729C31.589,32.968,39.22,34.143,38.087,38.69z M39.173,27.381c-0.99,3.966-7.1,1.951-9.082,1.457l1.748-7.01C33.821,22.322,40.205,23.244,39.173,27.381z"/></svg>';
    if (id === 'eth') return '<svg viewBox="-24 -14 304 445"><g fill="currentColor"><path d="M128 0L0 212.3 128 288 256 212.3Z"/><path d="M0 236.6L128 416.9 256 236.6 128 312.2Z"/></g></svg>';
    if (id === 'doge') return '<svg viewBox="0 0 24 24"><path fill="currentColor" fill-rule="evenodd" d="M4 3H12C17.5 3 20.5 7 20.5 12C20.5 17 17.5 21 12 21H4V18.4H6.2V5.6H4Z M9.4 6.6H11.8C14.9 6.6 16.6 8.7 16.6 12C16.6 15.3 14.9 17.4 11.8 17.4H9.4Z"/></svg>';
    if (id === 'ltc') return '<span style="font-weight:400">\u0141</span>';
    if (id === 'dash') return '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linejoin="round" stroke-linecap="round"><path d="M7 6h9a3 3 0 0 1 3 3l-1.5 6a3 3 0 0 1-3 3H5"/><path d="M3 12h8"/></svg>';
    return '';
  }
  function iconButton(svg, label, cls) { const b = el('button', 'c_icon' + (cls ? ' ' + cls : '')); b.type = 'button'; b.innerHTML = svg; b.setAttribute('aria-label', label); b.title = label; return b; }
  async function copyText(text, btn) {
    let ok = false;
    try { await navigator.clipboard.writeText(text); ok = true; } catch (e) {}
    if (!ok) { const ta = el('textarea'); ta.value = text; document.body.append(ta); ta.select(); try { ok = document.execCommand('copy'); } catch (e) {} ta.remove(); }
    if (btn && ok) { const was = btn.innerHTML; btn.innerHTML = ICON.check; setTimeout(() => { btn.innerHTML = was; }, 1200); }
    return ok;
  }

  /* ---------- QR codes ---------- */
  // Low error correction: these codes go from one screen to another camera, so they can be denser and still read well.
  function qrSvg(text) {
    const q = HIU.qrcode(0, 'L'); q.addData(text); q.make();
    return q.createSvgTag({ cellSize: 4, margin: 8 });
  }
  // An address card picture: QR code and address in the card's ink, on no background (as on the generator).
  function cardImage(addr, ink) {
    const q = HIU.qrcode(0, 'M'); q.addData(addr); q.make();
    const n = q.getModuleCount(), cell = 8, pad = 40, qs = n * cell, W = qs + pad * 2;
    const mg = document.createElement('canvas').getContext('2d'); if (mg) mg.font = '20px ui-monospace, Menlo, monospace';
    const cw20 = (mg ? mg.measureText('0123456789abcdefABCDEF').width / 22 : 12) || 12;
    let per = Math.ceil(addr.length / 2), fs = Math.min(20, Math.floor(20 * (W - 24) / (per * cw20)));
    if (fs < 14) { const nl = Math.ceil(addr.length * cw20 * 14 / 20 / (W - 24)); per = Math.ceil(addr.length / nl); fs = Math.min(20, Math.floor(20 * (W - 24) / (per * cw20))); }
    const lh = Math.round(fs * 1.4), lines = addr.match(new RegExp('.{1,' + per + '}', 'g')) || [addr];
    const cv = document.createElement('canvas'); cv.width = W; cv.height = qs + pad * 2 + 40 + lines.length * lh;
    const g = cv.getContext('2d'); g.fillStyle = ink; g.textAlign = 'center';
    for (let r = 0; r < n; r++) for (let c = 0; c < n; c++) if (q.isDark(r, c)) g.fillRect(pad + c * cell, pad + r * cell, cell, cell);
    g.font = fs + 'px ui-monospace, Menlo, monospace';
    lines.forEach((l, i) => g.fillText(l, W / 2, pad + qs + 40 + i * lh));
    const img = el('img'); img.src = cv.toDataURL('image/png'); img.alt = addr;
    return img;
  }

  /* ---------- The sheet: a card that slides up over the page ---------- */
  let sheetCleanup = null;
  function openSheet(build, colours) {
    closeSheet();
    const bg = el('div'); bg.id = 'c_sheet';
    const card = paint(el('div', 'c_card'), colours || pastel());
    bg.append(card); document.body.append(bg);
    bg.addEventListener('click', e => { if (e.target === bg) closeSheet(); });
    sheetCleanup = build(card) || null;
    return card;
  }
  function closeSheet() {
    if (sheetCleanup) { try { sheetCleanup(); } catch (e) {} sheetCleanup = null; }
    const s = $('c_sheet'); if (s) s.remove();
  }
  function lines(rows) {
    const box = el('div', 'c_lines');
    for (const [k, v, mono] of rows) { const d = el('div'); d.append(el('span', null, k)); const b = el('b', mono ? 'c_addrText' : null, v); d.append(b); box.append(d); }
    return box;
  }

  /* Show a QR code. A long text loops through several QR codes (an animated QR); the scanner joins them. */
  // opts.single: always one QR code, however long the text. opts.copy: a copy icon beside the code.
  function showQR(title, text, note, buttons, opts) {
    opts = opts || {};
    openSheet(card => {
      card.append(el('h2', null, title));
      if (note) (Array.isArray(note) ? note : [note]).forEach(n => card.append(typeof n === 'string' ? el('p', 'c_text', n) : n));
      const parts = opts.single ? [text] : WALLET.toParts(text);
      if (opts.copy) {
        const bar = el('div', 'c_qrBar'); bar.append(el('span', 'c_small', 'Copy the key as text'));
        const cp = iconButton(ICON.copy, 'Copy'); cp.onclick = () => copyText(text, cp); bar.append(cp); card.append(bar);
      }
      const box = el('div', 'c_qr'); card.append(box);
      const label = el('div', 'c_part'); card.append(label);
      let i = 0, timer = null;
      const svgs = parts.map(qrSvg);
      const draw = () => { box.innerHTML = svgs[i]; label.textContent = parts.length > 1 ? 'Part ' + (i + 1) + ' of ' + parts.length + ': keep the camera on it until all parts are read' : ''; i = (i + 1) % parts.length; };
      draw(); if (parts.length > 1) timer = setInterval(draw, 280);
      for (const b of (buttons || [])) card.append(b);
      const done = el('button', 'c_btn c_soft', 'Close'); done.onclick = closeSheet; card.append(done);
      return () => clearInterval(timer);
    }, DEEP_BLUE);
  }

  /* Scan QR codes with the camera. onText gets the whole text (parts already joined).
     A box to paste the text is there too, for a computer, or when the camera is blocked. */
  function scan(title, hint, onText) {
    openSheet(card => {
      card.append(el('h2', null, title));
      if (hint) card.append(el('p', 'c_text', hint));
      const cam = el('div', 'c_cam'); const video = el('video'); video.setAttribute('playsinline', ''); video.muted = true; cam.append(video, el('div', 'c_aim')); card.append(cam);
      const prog = el('div', 'c_progress'); const bar = el('i'); prog.append(bar); prog.hidden = true; card.append(prog);
      const msg = el('div', 'c_err'); card.append(msg);
      const paste = el('textarea', 'c_field'); paste.placeholder = 'Or paste the text of the QR code here'; card.append(paste);
      const use = el('button', 'c_btn', 'Use pasted text'); card.append(use);
      const cancel = el('button', 'c_btn c_soft', 'Cancel'); cancel.onclick = closeSheet; card.append(cancel);
      const joiner = WALLET.partJoiner();
      let stream = null, stopped = false, last = '', busy = false;
      const finish = text => { stopped = true; closeSheet(); setTimeout(() => onText(text), 0); };
      const feed = text => {
        if (!text || text === last) return; last = text;
        const r = joiner.add(text);
        if (r.done) finish(r.text);
        else { prog.hidden = false; bar.style.width = Math.round(r.have / r.total * 100) + '%'; msg.textContent = ''; card.querySelector('.c_text') && (card.querySelector('.c_text').textContent = 'Read ' + r.have + ' of ' + r.total + ' parts. Keep the camera on the code.'); }
      };
      use.onclick = () => { const t = paste.value.trim(); if (t) { const r = joiner.add(t); if (r.done) finish(r.text); else msg.textContent = 'That was part ' + r.have + ' of ' + r.total + '. Paste the next part.'; paste.value = ''; } };
      const detector = ('BarcodeDetector' in window) ? (() => { try { return new BarcodeDetector({ formats: ['qr_code'] }); } catch (e) { return null; } })() : null;
      const canvas = document.createElement('canvas'), g = canvas.getContext('2d', { willReadFrequently: true });
      async function tick() {
        if (stopped) return;
        if (!busy && video.readyState >= 2) {
          busy = true;
          try {
            if (detector) { const codes = await detector.detect(video); if (codes[0]) feed(codes[0].rawValue); }
            else {
              const s = Math.min(1, 720 / Math.max(video.videoWidth, video.videoHeight));
              canvas.width = Math.round(video.videoWidth * s); canvas.height = Math.round(video.videoHeight * s);
              g.drawImage(video, 0, 0, canvas.width, canvas.height);
              const img = g.getImageData(0, 0, canvas.width, canvas.height);
              try { feed(HIU.decodeQR({ width: img.width, height: img.height, data: img.data })); } catch (e) { /* no code in this frame */ }
            }
          } catch (e) {}
          busy = false;
        }
        setTimeout(tick, 90);
      }
      if (navigator.mediaDevices && navigator.mediaDevices.getUserMedia) {
        navigator.mediaDevices.getUserMedia({ video: { facingMode: { ideal: 'environment' } }, audio: false })
          .then(s => { if (stopped) { s.getTracks().forEach(t => t.stop()); return; } stream = s; video.srcObject = s; video.play().catch(() => {}); tick(); })
          .catch(() => { cam.hidden = true; msg.textContent = 'The camera is not available here. Allow the camera for this page, or paste the text below.'; });
      } else { cam.hidden = true; msg.textContent = 'This browser cannot use the camera here. Paste the text below.'; }
      return () => { stopped = true; if (stream) stream.getTracks().forEach(t => t.stop()); };
    });
  }

  /* ---------- Role ---------- */
  function setRole(role) {
    store.set(ROLE_KEY, role);
    $('c_roles').hidden = !!role;
    $('c_roleBar').hidden = !role;
    $('c_offline').hidden = role !== 'offline';
    $('c_online').hidden = role !== 'online';
    $('c_roleName').textContent = role === 'offline' ? 'Offline signer' : 'Online phone';
    if (role === 'online') startOnline();
    window.scrollTo(0, 0);
  }

  /* ================= OFFLINE SIGNER ================= */
  let shownSeed = null, master = null, seedBytes = null, lastPoem = null, BIP_SET = null;
  // The poem as the generator shows it: one rhyming pair of lines per verse, the second line carrying on the sentence.
  // Spaces and new lines are tidied to one space before hashing, so the seed is the same as on index.html.
  function poemLines(t) {
    const l = t.split(/ {2,}/), out = [];
    for (let i = 1; i < l.length; i += 2) l[i] = l[i].charAt(0).toLowerCase() + l[i].slice(1);
    for (let i = 0; i < l.length; i += 2) out.push(l.slice(i, i + 2).join('\n'));
    return out.join('\n');
  }
  function send(text) { $('phrase').value = text; $('phrase').dispatchEvent(new Event('input')); }
  function fitPoem() { const t = $('c_poem'); t.style.height = 'auto'; t.style.height = (t.scrollHeight + 4) + 'px'; $('c_poemClear').hidden = !t.value; $('c_poemCopy').disabled = !t.value.trim(); }
  // A pasted BIP39 mnemonic (12 to 24 words, all from the BIP39 list) is used as it is, as on the generator.
  function pastedSeed() {
    const w = $('c_poem').value.trim().toLowerCase().split(/\s+/).filter(Boolean);
    if (![12, 15, 18, 21, 24].includes(w.length)) return null;
    if (!BIP_SET) BIP_SET = new Set(HIU.wordlist);
    if (!w.every(x => BIP_SET.has(x))) return null;
    const words = w.join(' '); let valid = false; try { valid = HIU.validateMnemonic(words, HIU.wordlist); } catch (e) {}
    return { words, valid };
  }
  const offlineRows = [];
  function drawOfflineSeed(seed, pasted) {
    $('c_seedCard').hidden = !seed; $('c_offCoins').hidden = !seed; $('c_actions').hidden = !seed;
    $('c_seedNote').textContent = pasted ? (pasted.valid ? 'This is a valid BIP39 mnemonic you pasted, so it is used as it is.' : 'These are all BIP39 words, but the last word doesn\u2019t match the checksum, so most wallets will refuse it.') : '';
    $('c_seedNote').className = pasted && !pasted.valid ? 'bad' : '';
    $('c_seed').replaceChildren(...(seed ? seed.split(' ').map(w => el('span', null, w)) : []));
    master = null; seedBytes = null;
    if (seed) {
      paint($('c_poemCard'), pastel()); paint($('c_seedCard'), pastel()); $('c_seedCard').classList.remove('c_pop'); void $('c_seedCard').offsetWidth; $('c_seedCard').classList.add('c_pop');
      seedBytes = HIU.mnemonicToSeedSync(seed); master = HIU.HDKey.fromMasterSeed(seedBytes);
    }
    $('c_offCoins').replaceChildren(); offlineRows.length = 0;
    if (master) for (const id of WALLET.COIN_ORDER) offlineRows.push(addressRow($('c_offCoins'), id, WALLET.accountKeys(master)[id], null));
  }
  // One coin: a heading and a strip of address cards that loads more as you swipe.
  function addressRow(parent, id, acct, online) {
    const coin = WALLET.COINS[id];
    const head = el('div', 'c_coinHead'); const logo = el('span', 'c_logo'); logo.innerHTML = coinIcon(id);
    head.append(logo, el('span', null, coin.name)); const total = el('span', 'c_total'); head.append(total);
    const strip = el('div', 'c_strip'); parent.append(head, strip);
    const row = { id, acct, strip, total, shown: 0, cards: {} };
    const add = n => { for (let k = 0; k < n; k++) strip.append(addressCard(row, 0, row.shown++, null)); };
    if (!online) { add(3); strip.addEventListener('scroll', () => { if (strip.scrollLeft + strip.clientWidth * 2 >= strip.scrollWidth) add(3); }); }
    return row;
  }
  function addressCard(row, chain, index, info) {
    const coin = WALLET.COINS[row.id];
    const address = info ? info.address : WALLET.addressAt(row.id, row.acct, chain, index);
    const p = PASTELS[(index * 3 + chain * 2 + WALLET.COIN_ORDER.indexOf(row.id)) % PASTELS.length];
    const inv = (index + WALLET.COIN_ORDER.indexOf(row.id)) % 2 === 1;
    const c = paint(el('div', 'c_card c_addr'), p, inv);
    const bar = el('div', 'c_bar'); bar.append(el('span', 'c_num', (chain ? 'Change ' : 'Address ') + (index + 1)));
    const cp = iconButton(ICON.copy, 'Copy address'); cp.onclick = () => copyText(address, cp); bar.append(cp);
    c.append(bar, cardImage(address, inv ? p[0] : p[1]));
    if (info) {
      const bal = el('div', 'c_bal'); bal.append(document.createTextNode(WALLET.formatAmount(info.balance, coin.decimals, coin.decimals === 18 ? 6 : 8) + ' '), el('small', null, coin.unit));
      if (info.pending) bal.append(el('small', null, ' (' + WALLET.formatAmount(info.pending, coin.decimals) + ' waiting)'));
      c.append(bal);
      if (coin.kind === 'account' ? info.balance > 0n : true) {
        const s = el('button', 'c_btn', 'Send ' + coin.name + (coin.kind === 'account' ? ' from here' : '')); s.onclick = () => openSend(row.id, info); c.append(s);
      }
    }
    return c;
  }

  function startOffline() {
    $('count').value = '12';
    $('c_poemClear').innerHTML = ICON.clear; $('c_poemPaste').innerHTML = ICON.paste; $('c_poemCopy').innerHTML = ICON.copy; $('c_seedCopy').innerHTML = ICON.copy;
    paint($('c_poemCard'), DEEP_BLUE); paint($('c_seedCard'), pastel());
    $('c_go').onclick = () => {
      $('genPhrase').click();
      $('c_poem').value = lastPoem = poemLines($('phrase').value); fitPoem();
      $('c_go').firstChild.textContent = 'Generate another';
    };
    $('c_poem').addEventListener('input', () => { fitPoem(); send($('c_poem').value); });
    $('c_poemClear').onclick = () => { $('c_poem').value = ''; lastPoem = null; send(''); fitPoem(); $('c_go').firstChild.textContent = 'Generate poem and BIP39 mnemonic'; };
    $('c_poemCopy').onclick = () => copyText($('c_poem').value, $('c_poemCopy'));
    $('c_poemPaste').onclick = async () => {
      try { const t = await navigator.clipboard.readText(); $('c_poem').value = t; fitPoem(); send(t); }
      catch (e) { $('c_poem').focus(); $('c_status').textContent = 'This page can\u2019t read your clipboard. Long-press the box and choose Paste.'; }
    };
    $('c_seedCopy').onclick = () => copyText(shownSeed || '', $('c_seedCopy'));
    $('c_count').onchange = () => {
      $('count').value = $('c_count').value;
      if ($('c_poem').value && $('c_poem').value === lastPoem) $('c_go').click(); else if ($('phrase').value) $('phrase').dispatchEvent(new Event('input'));
    };
    $('c_viewKey').onclick = () => {
      if (!master) return;
      showQR('View-only key', WALLET.makeViewKey(master), [
        'Scan this with the online phone. It lets that phone see every address and balance of this seed.',
        'It can never spend. Still, anyone who has it can see your balances, so show it only to your own phone.'], null, { single: true, copy: true });
    };
    $('c_sign').onclick = () => scan('Scan the payment', 'Point the camera at the payment QR code on the online phone.', text => {
      try { confirmSign(WALLET.readPayment(text, master), text); }
      catch (e) { showError('Can\u2019t sign this', e.message); }
    });
    fitPoem();
    setInterval(() => {
      if (!ready()) { $('c_status').textContent = 'loading…'; return; }
      const pasted = pastedSeed();
      const seed = pasted ? pasted.words : (window.currentSeedWords || '');
      $('c_status').textContent = (!seed && $('phrase').value) ? 'making your 12 words…' : '';
      $('c_count').value = pasted ? String(pasted.words.split(' ').length) : $('count').value;
      if (seed === shownSeed) return;
      shownSeed = seed; drawOfflineSeed(seed, pasted);
    }, 150);
  }

  function confirmSign(r, text) {
    const coin = r.coin, fmt = v => WALLET.formatAmount(v, coin.decimals) + ' ' + coin.unit;
    openSheet(card => {
      card.append(el('h2', null, 'Check before you sign'));
      card.append(el('p', 'c_text', 'This is worked out from the payment itself, on this phone.'));
      const rows = [];
      r.sends.forEach((s, i) => { rows.push(['Pay', fmt(s.amount)]); rows.push([r.sends.length > 1 ? 'To (' + (i + 1) + ')' : 'To', s.address, true]); });
      if (r.from) rows.push(['From', r.from, true]);
      if (r.change > 0n) rows.push(['Back to you', fmt(r.change)]);
      rows.push([r.feeIsMax ? 'Network fee, at most' : 'Network fee', fmt(r.fee)]);
      rows.push(['Total leaving your wallet', fmt(r.total)]);
      card.append(lines(rows));
      for (const w of r.warnings) card.append(el('div', 'c_warn', w));
      const err = el('div', 'c_err'); card.append(err);
      const go = el('button', 'c_btn', 'Sign'); card.append(go);
      const no = el('button', 'c_btn c_soft', 'Don\u2019t sign'); no.onclick = closeSheet; card.append(no);
      go.onclick = () => {
        try {
          const s = WALLET.signPayment(text, master);
          showQR('Signed payment', s.text, ['Scan this with the online phone, which sends it to the network.', 'Pays ' + r.sends.map(x => fmt(x.amount)).join(', ') + ' plus a fee of ' + fmt(r.fee) + '.']);
        } catch (e) { err.textContent = 'Signing failed: ' + e.message; }
      };
    });
  }
  function showError(title, message) {
    openSheet(card => { card.append(el('h2', null, title), el('p', 'c_text', message)); const b = el('button', 'c_btn', 'Close'); b.onclick = closeSheet; card.append(b); });
  }

  /* ================= ONLINE PHONE ================= */
  let view = null, onlineStarted = false;
  const coinData = {};   // per coin: { rows: [address info], changeIndex, row, busy }
  function startOnline() {
    if (onlineStarted) return; onlineStarted = true;
    const saved = store.get(VIEW_KEY);
    if (saved) { try { view = WALLET.parseViewKey(saved); } catch (e) { view = null; } }
    drawOnline();
  }
  function drawOnline() {
    $('c_onEmpty').hidden = !!view; $('c_onCoins').hidden = !view; $('c_onActions').hidden = !view;
    if (!view) { paint($('c_onEmpty'), DEEP_BLUE); return; }
    $('c_onCoins').replaceChildren(); $('c_onNote').hidden = true; paint($('c_onNote'), DEEP_BLUE);
    for (const id of WALLET.COIN_ORDER) if (view.keys[id]) loadCoin(id);
  }
  function scanViewKey() {
    scan('Scan the view-only key', 'On the offline phone, tap Show view-only key, then point this camera at it.', text => {
      try { view = WALLET.parseViewKey(text); store.set(VIEW_KEY, view.text); drawOnline(); }
      catch (e) { showError('That didn\u2019t work', e.message); }
    });
  }
  async function loadCoin(id) {
    const coin = WALLET.COINS[id];
    const row = addressRow($('c_onCoins'), id, view.keys[id], true);
    const d = coinData[id] = { rows: [], changeIndex: 0, row, busy: true, error: null };
    row.total.textContent = 'checking…';
    const sum = () => d.rows.reduce((s, r) => s + r.balance, 0n);
    const show = r => {
      d.rows.push(r);
      // show every address that has been used, the first unused receive address (to receive with), and change that holds coins
      if (r.chain === 0 ? (r.used || !row.strip.querySelector('[data-unused]')) : r.balance > 0n) {
        const c = addressCard(row, r.chain, r.index, r); if (!r.used) c.dataset.unused = '1'; row.strip.append(c);
      }
      row.total.textContent = WALLET.formatAmount(sum(), coin.decimals, coin.decimals === 18 ? 6 : 8) + ' ' + coin.unit + (d.busy ? ' …' : '');
    };
    try {
      await WALLET.scanChain(id, view.keys[id], 0, coin.kind === 'account' ? 2 : 5, show);
      if (coin.kind === 'utxo') {
        const change = await WALLET.scanChain(id, view.keys[id], 1, 3, show);
        const firstFree = change.find(c => !c.used); d.changeIndex = firstFree ? firstFree.index : change.length;
      }
    } catch (e) { d.error = e.message; d.offline = WALLET.isOffline(e); }
    d.busy = false;
    if (d.offline) {
      row.total.textContent = 'no network';
      if (!row.strip.children.length) row.strip.append(addressCard(row, 0, 0, null));   // still show the first address, so it can be used to receive
      const n = $('c_onNote'); n.hidden = false;
      n.textContent = 'Can\u2019t reach the network to check balances. The Claude preview blocks it, so open the page on GitHub Pages. Elsewhere, check that this phone is online, then tap Check balances again.';
    } else row.total.textContent = d.error ? 'couldn\u2019t check: ' + d.error.slice(0, 60) : WALLET.formatAmount(sum(), coin.decimals, coin.decimals === 18 ? 6 : 8) + ' ' + coin.unit;
  }

  function openSend(id, fromInfo) {
    const coin = WALLET.COINS[id], d = coinData[id];
    const have = coin.kind === 'account' ? fromInfo.balance : d.rows.reduce((s, r) => s + r.balance, 0n);
    let speed = 'normal', max = false;
    openSheet(card => {
      card.append(el('h2', null, 'Send ' + coin.name));
      card.append(el('p', 'c_text', 'You have ' + WALLET.formatAmount(have, coin.decimals) + ' ' + coin.unit + (coin.kind === 'account' ? ' on this address.' : '.')));
      if (d.busy) card.append(el('p', 'c_small', 'Still checking your addresses; wait for the balance to finish before sending.'));
      const toRow = el('div', 'c_fieldRow'); const to = el('input', 'c_field'); to.placeholder = 'Address to pay'; to.autocomplete = 'off'; to.spellcheck = false;
      const scanTo = el('button', 'c_btn c_soft'); scanTo.innerHTML = ICON.scan; scanTo.setAttribute('aria-label', 'Scan address'); toRow.append(to, scanTo); card.append(toRow);
      const amRow = el('div', 'c_fieldRow'); const amount = el('input', 'c_field'); amount.placeholder = 'Amount in ' + coin.unit; amount.inputMode = 'decimal';
      const maxBtn = el('button', 'c_btn c_soft', 'All'); amRow.append(amount, maxBtn); card.append(amRow);
      maxBtn.onclick = () => { max = !max; maxBtn.textContent = max ? 'All \u2713' : 'All'; amount.disabled = max; amount.value = max ? 'everything, less the fee' : ''; };
      const seg = el('div', 'c_seg'); const speeds = coin.kind === 'account' ? ['normal', 'fast'] : ['slow', 'normal', 'fast'];
      for (const s of speeds) { const b = el('button', s === speed ? 'on' : '', { slow: 'Slow, cheap', normal: 'Normal', fast: 'Fast' }[s]); b.onclick = () => { speed = s; [...seg.children].forEach(x => x.classList.toggle('on', x === b)); }; seg.append(b); }
      card.append(seg);
      const err = el('div', 'c_err'); card.append(err);
      const go = el('button', 'c_btn', 'Make the payment QR code'); card.append(go);
      const no = el('button', 'c_btn c_soft', 'Cancel'); no.onclick = closeSheet; card.append(no);
      scanTo.onclick = () => {
        const keep = { amount: amount.value };
        scan('Scan the address', 'Point the camera at the QR code of the address you are paying.', text => {
          const p = parseUri(text); openSend(id, fromInfo);
          setTimeout(() => { const f = $('c_sheet').querySelectorAll('.c_field'); f[0].value = p.address; f[1].value = p.amount || keep.amount; }, 0);
        });
      };
      go.onclick = async () => {
        err.textContent = ''; go.disabled = true; go.textContent = 'Working…';
        try {
          const target = to.value.trim(); WALLET.checkAddress(id, target);
          const amt = max ? 'max' : WALLET.parseAmount(amount.value, coin.decimals);
          let built;
          if (coin.kind === 'account') built = await WALLET.buildEthPayment(view, { from: fromInfo, to: target, amount: amt, speed });
          else {
            const rates = await WALLET.feeRates(id);
            const coins = [];
            for (const r of d.rows.filter(r => r.balance > 0n)) for (const u of await WALLET.unspent(id, r.address)) coins.push({ ...u, chain: r.chain, index: r.index });
            built = await WALLET.buildUtxoPayment(id, view, { coins, to: target, amount: amt, feeRate: rates[speed], changeIndex: d.changeIndex });
          }
          showPayment(id, built, target);
        } catch (e) { err.textContent = e.message; go.disabled = false; go.textContent = 'Make the payment QR code'; }
      };
    });
  }
  function parseUri(text) {
    let t = String(text).trim(), amount = null;
    t = t.replace(/^(bitcoin|litecoin|dogecoin|dash|ethereum):/i, '');
    const q = t.indexOf('?'); if (q >= 0) { const m = /(?:^|&)amount=([0-9.]+)/.exec(t.slice(q + 1)); if (m) amount = m[1]; t = t.slice(0, q); }
    t = t.replace(/@\d+$/, '');   // ethereum:0x...@1
    return { address: t, amount };
  }
  function showPayment(id, built, target) {
    const coin = WALLET.COINS[id], fmt = v => WALLET.formatAmount(v, coin.decimals) + ' ' + coin.unit;
    const next = el('button', 'c_btn', 'Next: scan the signed payment');
    next.onclick = () => scan('Scan the signed payment', 'Point the camera at the signed payment on the offline phone.', text => {
      try {
        const s = WALLET.readSigned(text);
        if (s.id !== id) throw new Error('This signed payment is for ' + WALLET.COINS[s.id].name + ', not ' + coin.name);
        WALLET.checkSigned(built.text, text);
        confirmBroadcast(s, built, target);
      } catch (e) { showError('That didn\u2019t work', e.message); }
    });
    const summary = lines([['Pay', fmt(built.amount)], ['To', target, true], ['Network fee' + (coin.kind === 'account' ? ', at most' : ''), fmt(built.fee)]].concat(built.change ? [['Back to you', fmt(built.change)]] : []));
    showQR('Payment to sign', built.text, ['Scan this with the offline phone. It shows you the payment again so you can check it before signing.', summary], [next]);
  }
  function confirmBroadcast(s, built, target) {
    const coin = WALLET.COINS[s.id], fmt = v => WALLET.formatAmount(v, coin.decimals) + ' ' + coin.unit;
    openSheet(card => {
      card.append(el('h2', null, 'Ready to send'));
      card.append(el('p', 'c_text', 'The offline phone signed this payment. Once it is sent to the network it can\u2019t be taken back.'));
      card.append(lines([['Pay', fmt(built.amount)], ['To', target, true], ['Network fee', fmt(built.fee)]]));
      const err = el('div', 'c_err'); card.append(err);
      const go = el('button', 'c_btn', 'Send to the network'); card.append(go);
      const no = el('button', 'c_btn c_soft', 'Not now'); no.onclick = closeSheet; card.append(no);
      go.onclick = async () => {
        go.disabled = true; go.textContent = 'Sending…'; err.textContent = '';
        try {
          const r = await WALLET.broadcast(s.id, s.hex);
          card.replaceChildren(el('h2', null, 'Sent'), el('p', 'c_ok', 'The payment is on its way.'));
          const a = el('a', 'c_btn', 'See it on the block explorer'); a.href = r.link; a.target = '_blank'; a.rel = 'noopener'; card.append(a);
          card.append(el('p', 'c_small c_addrText', r.txid));
          const done = el('button', 'c_btn c_soft', 'Close'); done.onclick = () => { closeSheet(); drawOnline(); }; card.append(done);
        } catch (e) { err.textContent = 'The network refused it: ' + e.message; go.disabled = false; go.textContent = 'Send to the network'; }
      };
    });
  }

  /* ---------- Start ---------- */
  window.addEventListener('DOMContentLoaded', () => {
    $('c_roleOff').onclick = () => setRole('offline');
    $('c_roleOn').onclick = () => setRole('online');
    $('c_switch').onclick = () => { store.set(ROLE_KEY, null); location.reload(); };
    $('c_scanView').onclick = scanViewKey;
    $('c_refresh').onclick = drawOnline;
    $('c_scanSigned').onclick = () => showError('Start from Send', 'Tap Send on a coin card first. The page then shows the payment QR code and asks for the signed payment.');
    $('c_forget').onclick = () => openSheet(card => {
      card.append(el('h2', null, 'Remove this wallet from this phone?'), el('p', 'c_text', 'This phone forgets the view-only key. Your coins stay where they are; scan the key again any time to see them.'));
      const y = el('button', 'c_btn', 'Remove'); y.onclick = () => { store.set(VIEW_KEY, null); view = null; closeSheet(); drawOnline(); }; card.append(y);
      const n = el('button', 'c_btn c_soft', 'Cancel'); n.onclick = closeSheet; card.append(n);
    });
    const wait = setInterval(() => {
      if (!ready()) return;
      clearInterval(wait);
      startOffline();
      const role = store.get(ROLE_KEY);
      setRole(role === 'offline' || role === 'online' ? role : null);
    }, 50);
  });
})();
