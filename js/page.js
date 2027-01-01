/* Page code for "Natural language to BIP39 seed phrase".
   Written for this project. Runs once the page has loaded. It uses:
     - window.HIU           the outside libraries, set up by js/libraries.js
     - window.STORY         makes the story of a new wallet, js/story.js; window.POEM a poem in its place, js/poem.js */
window.addEventListener('DOMContentLoaded', function () {
    'use strict';

    /* -------------------------------------------------------
       0. SHARED HELPERS
       ------------------------------------------------------- */

    // Shorthand for getElementById.
    const $ = id => document.getElementById(id);

    // Outside libraries, set up by js/libraries.js from the external folder.
    const {
      entropyToMnemonic, validateMnemonic, mnemonicToSeedSync, wordlist,
      secp256k1, HDKey, bech32, base58check, ripemd160, sha256, keccak_256, qrcode,
      ed25519, hmac, sha512, sha512_256, base58, base58xrp, base32nopad,
    } = window.HIU;

    const encoder = new TextEncoder();
    const WORD_SET = new Set(wordlist);   // fast lookup: is this a BIP-39 word?

    // Bytes to a lowercase hex string.
    function toHex(bytes) {
      return [...bytes].map(b => b.toString(16).padStart(2, '0')).join('');
    }

    // Unbiased random integer in [0, n). Rejects values that would skew the result.
    function randInt(n) {
      const limit = Math.floor(4294967296 / n) * n;
      const buf = new Uint32Array(1);
      do {
        crypto.getRandomValues(buf);
      } while (buf[0] >= limit);
      return buf[0] % n;
    }

    // Create an element with an optional class name and text.
    function el(tag, className, text) {
      const node = document.createElement(tag);
      if (className) node.className = className;
      if (text !== undefined) node.textContent = text;
      return node;
    }

    /* -------------------------------------------------------
       1. PHRASE TO SEED
       Normalise the phrase, optionally stretch it slowly, then
       turn the result into BIP-39 words and a public key.
       ------------------------------------------------------- */

    const SALT = encoder.encode('hiu-phrase-v1');  // fixed, public salt
    const PBKDF2_ROUNDS = 200000;
    const ENTROPY_BYTES = { 12: 16, 15: 20, 18: 24, 21: 28, 24: 32 };
    let phraseRevision = 0;  // lets a slow, older calculation be ignored
    let generatedBits = null; // exact bits of the story, or null when typed by hand

    // Standardise the text: NFKD, optional lowercase, optional removal of punctuation, single spaces,
    // trimmed. With punctuation sensitive off, apostrophes are dropped ("don't" becomes "dont") and every
    // other punctuation mark becomes a space ("yes,please" becomes "yes please"). With it on, the
    // default, the text is kept exactly as before, so every phrase gives the same seed as it always has.
    function normalisePhrase(text, caseSensitive, punctuationSensitive = true) {
      let t = text.normalize('NFKD');
      if (!caseSensitive) t = t.toLowerCase();
      if (!punctuationSensitive) t = t.replace(/['\u2018\u2019\u02BC]/g, '').replace(/\p{P}/gu, ' ');
      return t.replace(/\s+/g, ' ').trim();
    }

    window.APP_PHRASE_READ = text => normalisePhrase(text, $('case').checked, $('punct').checked);   // what of a text counts

    // Rough entropy guess: each distinct word is worth up to 14.3 bits.
    function estimateBits(phrase) {
      const distinct = new Set(phrase.split(' ').filter(Boolean));
      let bits = 0;
      for (const w of distinct) bits += Math.min(14.3, 2.2 * w.length);
      return bits;
    }

    // Return 32 bytes from the phrase: plain SHA-256, or slow PBKDF2 if stretch is on.
    async function stretchPhrase(phrase, slow) {
      const bytes = encoder.encode(phrase);
      if (!slow) {
        return new Uint8Array(await crypto.subtle.digest('SHA-256', bytes));
      }
      const key = await crypto.subtle.importKey('raw', bytes, 'PBKDF2', false, ['deriveBits']);
      const bits = await crypto.subtle.deriveBits(
        { name: 'PBKDF2', hash: 'SHA-256', salt: SALT, iterations: PBKDF2_ROUNDS }, key, 256);
      return new Uint8Array(bits);
    }

    // Update the entropy bar and its wording.
    function paintMeter(phrase, words) {
      const bits = ENTROPY_BYTES[words] * 8;
      // A generated phrase has an exact count from its random choices; a typed phrase uses the rough guess.
      const est = generatedBits !== null ? generatedBits : estimateBits(phrase);
      const pct = Math.min(100, est / bits * 100);
      $('bar').style.width = pct + '%';
      $('bar').style.background = pct >= 100
        ? 'linear-gradient(90deg, var(--a), var(--b))'
        : 'linear-gradient(90deg, var(--c), var(--warn))';
      $('est').textContent = Math.round(est) + ' / ' + bits + ' bits';
      $('verdict').textContent = !phrase ? 'type a phrase'
        : est >= bits ? 'enough length and variety for this seed size'
        : 'too short for this seed size: add words';
    }

    // Grow the phrase box so all of its text shows, with no inner scrolling.
    // It shrinks back when the text gets shorter, and it refits when the window is resized.
    function fitPhrase() {
      const box = $('phrase');
      box.style.height = 'auto';
      box.style.height = box.scrollHeight + 'px';
    }
    window.addEventListener('resize', fitPhrase);

    // Run the whole phrase-to-seed pipeline and show the results.
    async function runPhrase() {
      fitPhrase();
      const myRevision = ++phraseRevision; window.PHRASE_BUSY = true;   // v1.1.403: the circle's wallet waits for the words of what is typed now
      const phrase = normalisePhrase($('phrase').value, $('case').checked, $('punct').checked);
      const words = Number($('count').value);
      paintMeter(phrase, words);

      if (!phrase) {
        window.currentSeedWords = ''; window.PHRASE_BUSY = false;
        $('words').replaceChildren();
        showAddress();
        return;
      }

      const stretched = await stretchPhrase(phrase, $('stretch').checked);
      const entropy = stretched.slice(0, ENTROPY_BYTES[words]);
      const seedWords = entropyToMnemonic(entropy, wordlist).split(' ');
      const identityKey = new Uint8Array(await crypto.subtle.digest('SHA-256', entropy));
      const pub = toHex(secp256k1.getPublicKey(identityKey, true));

      if (myRevision !== phraseRevision) return;  // a newer keystroke has taken over
      showSeed(seedWords, pub); window.PHRASE_BUSY = false;
    }

    // Show seed words, the identity public key and its QR code.
    function showSeed(seedWords, pub) {
      $('words').replaceChildren(...seedWords.map((w, i) => el('div', 'chip', (i + 1) + '  ' + w)));
      $('copied').textContent = '';
      window.currentSeedWords = seedWords.join(' ');
      showAddress();
    }

    // The phrase section is either in use (seed comes from the phrase) or locked
    // (seed was generated directly). A seed cannot be turned back into a phrase,
    // so the phrase inputs are disabled while the seed is random.
    function setSeedSource(source) {
      const locked = source === 'random';
      for (const id of ['phrase', 'count', 'stretch', 'case', 'punct']) $(id).disabled = locked;
      $('phraseCard').classList.toggle('locked', locked);
      $('lockNote').hidden = !locked;
    }

    // ---- A story or a poem for a new wallet (js/story.js, js/poem.js) ----
    // Its choices are counted exactly, and changing one word keeps the rest. The normaliser turns any run of
    // spaces or line breaks into one space, so a story gives the same seed however its gaps are typed.

    let edit = null;      // the story being changed word by word: its parts and their bits, or null
    let editIndex = -1;   // the part whose word is being changed

    // Another word in a place: the phrase, the bits and the seed follow. A word chosen by hand adds no strength.
    function setSlot(index, words, bits, hand) {
      const slot = edit.parts[index].slot;
      edit.bits += bits - slot.bits;
      slot.bits = bits;
      slot.hand = hand;
      edit.by.put(edit.parts, index, words);
      $('phrase').value = STORY.text(edit.parts);
      generatedBits = edit.bits;
      showWords();
      runPhrase();
    }

    function showWords() {
      const box = $('wordBox');
      if (!edit) {
        box.hidden = $('wordHelp').hidden = $('slotPanel').hidden = true;
        return;
      }
      box.replaceChildren(...edit.parts.map((seg, i) => {
        if (!seg.slot) return document.createTextNode(seg.text);
        const span = el('span', 'slot' + (i === editIndex ? ' on' : '') + (seg.slot.hand ? ' hand' : ''), seg.text);
        span.title = seg.slot.hand ? 'picked by hand: adds no strength' : 'click to change';
        span.onclick = () => openSlot(i);
        return span;
      }));
      box.hidden = $('wordHelp').hidden = false;
      if (editIndex >= 0) fillPanel();
    }

    function fillPanel() {
      const seg = edit.parts[editIndex];
      const options = edit.by.fits(edit.parts, editIndex);
      const list = $('slotList');
      list.replaceChildren(el('option', '', seg.text), ...options.filter(t => t.toLowerCase() !== seg.text.toLowerCase())
        .sort((x, y) => x.localeCompare(y)).map(t => el('option', '', t)));
      list.selectedIndex = 0;
      $('slotPanel').hidden = false;
    }

    function openSlot(index) {
      editIndex = index;
      $('slotOwn').value = '';
      $('slotNote').textContent = '';
      showWords();
    }

    // v1.1.405: what the circle's word wheel (js/circle-story.js) asks: which part of the story a word of the shown text is, what
    // else fits there, and to put another in. A word chosen by hand adds no strength, as in the panel here.
    const wordsOf = t => [...t.matchAll(/\S+/g)], plain = t => t.toLowerCase().replace(/\s+/g, ' ').trim();
    window.APP_STORY = {
      poem: () => !!edit && edit.by === POEM,
      tokens: t => wordsOf(t).length,
      slotAt(text, n) {   // the changeable part that holds the n-th word, or -1; -1 too when the text is not the story that was made
        if (!edit || plain(STORY.text(edit.parts)) !== plain(text)) return -1;
        const w = wordsOf(STORY.text(edit.parts))[n]; let pos = 0; if (!w) return -1;
        return edit.parts.findIndex(q => { const a = pos; pos += q.text.length; return q.slot && /\S/.test(q.text) && a < w.index + w[0].length && pos > w.index; });
      },
      first(i) { return wordsOf(STORY.text(edit.parts.slice(0, i)) + '|').length - 1; },   // the first word of a part
      word: i => edit.parts[i].text,
      article: (words, was) => { const a = STORY.an(words); return was[0] === 'A' ? a[0].toUpperCase() + a.slice(1) : a; },   // a or an, as the story will have it
      options(i) { const now = edit.parts[i].text; return [now, ...edit.by.fits(edit.parts, i).filter(t => t.toLowerCase() !== now.toLowerCase())].sort((a, b) => a.localeCompare(b)); },
      another(i) {   // another word there at random, with the randomness the phrase is made with, as Randomize does, so the strength stays; null when no other fits
        const now = edit.parts[i].text.toLowerCase(), o = edit.by.fits(edit.parts, i).filter(t => t.toLowerCase() !== now); if (!o.length) return null;
        const w = o[randInt(o.length)]; setSlot(i, w, Math.log2(o.length), false); editIndex = -1; showWords(); window.APP_STORY_SHOW(); return w;
      },
      pick: n => randInt(n),   // one of n, with the same randomness
      put(i, words) { setSlot(i, words, 0, true); editIndex = -1; showWords(); window.APP_STORY_SHOW(); },
      replace(text, n, words) {   // any other word: the story keeps its changeable parts; a typed text is just text
        const swap = (t, m) => { const s = /^[^\p{L}\p{N}]*/u.exec(m[0])[0], e = s.length < m[0].length ? /[^\p{L}\p{N}]*$/u.exec(m[0])[0] : ''; return t.slice(0, m.index) + s + words + e + t.slice(m.index + m[0].length); };
        if (edit && plain(STORY.text(edit.parts)) === plain(text)) {
          const m = wordsOf(STORY.text(edit.parts))[n]; let pos = 0;
          for (const q of edit.parts) { if (m.index >= pos && m.index + m[0].length <= pos + q.text.length && !q.slot) { q.text = swap(q.text, { 0: m[0], index: m.index - pos }); $('phrase').value = STORY.text(edit.parts); showWords(); runPhrase(); window.APP_STORY_SHOW(); return; } pos += q.text.length; }
        }
        const t = $('a_txt'); t.value = swap(text, wordsOf(text)[n]); t.dispatchEvent(new Event('input', { bubbles: true }));
      },
    };
    // Randomize: another word from the same table, picked at random, so the strength stays.
    $('slotRandom').onclick = () => {
      const seg = edit.parts[editIndex];
      const options = edit.by.fits(edit.parts, editIndex).filter(t => t.toLowerCase() !== seg.text.toLowerCase());
      if (!options.length) { $('slotNote').textContent = 'no other word fits here'; return; }
      setSlot(editIndex, options[randInt(options.length)], Math.log2(options.length), false);
      $('slotNote').textContent = '';
    };
    // A word from the list: chosen by hand, so it adds no strength.
    $('slotList').onchange = () => {
      if ($('slotList').selectedIndex > 0) setSlot(editIndex, $('slotList').value, 0, true);
      $('slotNote').textContent = 'picked by hand: the bits shown went down';
    };
    // Your own words: also by hand.
    $('slotUse').onclick = () => {
      const words = $('slotOwn').value.replace(/\s+/g, ' ').trim();
      if (!words) return;
      setSlot(editIndex, words, 0, true);
      $('slotOwn').value = '';
      $('slotNote').textContent = 'typed by hand: the bits shown went down';
    };
    $('slotOwn').onkeydown = e => { if (e.key === 'Enter') $('slotUse').click(); };

    // Make a story strong enough for this many seed words, or by POEM a poem (nothing on the page changes).
    function makeStory(length, by = STORY) {
      const { parts, bits } = by.make(ENTROPY_BYTES[length] * 8, randInt);
      return { text: STORY.text(parts), parts, bits, by };
    }
    // One after the other: a poem, a story, a poem. Which one comes first is left to chance.
    let poem = randInt(2) === 1;
    function makeNext(length) { poem = !poem; return makeStory(length, poem ? POEM : STORY); }
    // Put what makeStory made in the phrase box and work out its seed.
    function useStory(made) {
      $('phrase').value = made.text;
      generatedBits = made.bits;
      edit = { parts: made.parts, bits: made.bits, by: made.by };
      editIndex = -1;
      showWords();
      setSeedSource('phrase');
      runPhrase();
    }
    // The seed words of a phrase, with the same settings as the page, without showing them. The hidden wallet search uses these.
    async function phraseSeedWords(text, length) {
      const phrase = normalisePhrase(text, $('case').checked, $('punct').checked);
      if (!phrase) return '';
      return entropyToMnemonic((await stretchPhrase(phrase, $('stretch').checked)).slice(0, ENTROPY_BYTES[length]), wordlist);
    }
    window.APP_MAKE_STORY = makeStory; window.APP_USE_STORY = useStory; window.APP_PHRASE_WORDS = phraseSeedWords;
    $('genPhrase').onclick = () => useStory(makeNext(Number($('count').value)));

    // Generate random seed words directly, with the seed length chosen in this section.
    // Their public key comes from SHA-256 of the entropy, as for a phrase-derived seed.
    $('genSeedTop').onclick = () => {
      edit = null; editIndex = -1; showWords();
      const length = Number($('count').value);
      const entropy = new Uint8Array(ENTROPY_BYTES[length]);
      crypto.getRandomValues(entropy);
      const seedWords = entropyToMnemonic(entropy, wordlist).split(' ');
      const pub = toHex(secp256k1.getPublicKey(sha256(entropy), true));
      setSeedSource('random');
      $('verdict').textContent = 'seed generated directly: no phrase is attached';
      showSeed(seedWords, pub);
    };

    // Clear the random seed and go back to typing a phrase.
    $('unlockPhrase').onclick = () => {
      edit = null; editIndex = -1; showWords();
      setSeedSource('phrase');
      window.currentSeedWords = '';
      $('words').replaceChildren();
      showAddress();
      window.currentSeedWords = '';
      $('phrase').value = '';
      generatedBits = null;
      $('phrase').focus();
      runPhrase();
    };

    $('phrase').oninput = () => { generatedBits = null; edit = null; editIndex = -1; showWords(); runPhrase(); };

    $('copyPhrase').onclick = async () => {
      try {
        await navigator.clipboard.writeText($('phrase').value);
        $('phraseCopied').textContent = 'copied';
      } catch (e) {
        $('phraseCopied').textContent = 'copy blocked in this viewer, select the text instead';
      }
    };
    // Changing the seed length: a generated phrase is rebuilt to match the new length,
    // since its strength was sized for the old one. A typed phrase is simply rechecked.
    $('count').onchange = () => {
      if (generatedBits !== null) $('genPhrase').click();
      else runPhrase();
    };
    $('stretch').onchange = runPhrase;
    $('case').onchange = runPhrase;
    $('punct').onchange = runPhrase;
    $('copy').onclick = async () => {
      if (!window.currentSeedWords) return;
      try {
        await navigator.clipboard.writeText(window.currentSeedWords);
        $('copied').textContent = 'copied';
      } catch (e) {
        $('copied').textContent = 'copy blocked in this viewer, select the words instead';
      }
    };

    runPhrase();

    /* -------------------------------------------------------
       2. COINS AND ADDRESSES
       Each coin is one table entry: a BIP-44 style derivation
       path and the function that encodes the address.
       Coins that share an encoding reuse the same helper.
       ------------------------------------------------------- */

    const base58Check = base58check(sha256);

    // Compressed public key (33 bytes) from a private key.
    const compressedPub = privateKey => secp256k1.getPublicKey(privateKey, true);
    // Uncompressed public key without the 0x04 prefix (64 bytes), used by Ethereum-style chains.
    const uncompressedPub = privateKey => secp256k1.getPublicKey(privateKey, false).slice(1);
    // HASH160 = RIPEMD-160 of SHA-256, the standard Bitcoin-family public key hash.
    const hash160 = privateKey => ripemd160(sha256(compressedPub(privateKey)));
    // Base58Check with a one-byte version prefix.
    const base58Encode = (version, body) => base58Check.encode(Uint8Array.from([version, ...body]));

    // EIP-55 mixed-case checksum for Ethereum-style addresses.
    function ethereumChecksum(lowerHex) {
      const hash = toHex(keccak_256(encoder.encode(lowerHex)));
      let out = '0x';
      for (let i = 0; i < 40; i++) {
        out += parseInt(hash[i], 16) >= 8 ? lowerHex[i].toUpperCase() : lowerHex[i];
      }
      return out;
    }
    const ethereumAddress = privateKey =>
      ethereumChecksum(toHex(keccak_256(uncompressedPub(privateKey)).slice(-20)));

    // v1.0.133: helpers for the ten newer coins.

    // XRP: Base58Check like Bitcoin (double SHA-256 checksum), but with Ripple's own alphabet.
    function xrpAddress(privateKey) {
      const body = Uint8Array.from([0x00, ...hash160(privateKey)]);
      const check = sha256(sha256(body)).slice(0, 4);
      return base58xrp.encode(Uint8Array.from([...body, ...check]));
    }

    // CashAddr, used by Bitcoin Cash, and the same scheme (with a 32-byte key) by Kaspa:
    // bech32 letters with a 40-bit BCH checksum over the prefix, a zero and the data.
    const CASHADDR_LETTERS = 'qpzry9x8gf2tvdw0s3jn54khce6mua7l';
    function cashPolymod(values) {
      const GEN = [0x98f2bc8e61n, 0x79b76d99e2n, 0xf33e5fb3c4n, 0xae2eabe2a8n, 0x1e4f43e470n];
      let c = 1n;
      for (const d of values) {
        const top = c >> 35n;
        c = ((c & 0x07ffffffffn) << 5n) ^ BigInt(d);
        for (let i = 0; i < 5; i++) if ((top >> BigInt(i)) & 1n) c ^= GEN[i];
      }
      return c ^ 1n;
    }
    function cashAddress(prefix, version, payload) {
      const data = bech32.toWords(Uint8Array.from([version, ...payload]));   // 8-bit bytes to 5-bit groups
      const mod = cashPolymod([...[...prefix].map(ch => ch.charCodeAt(0) & 31), 0, ...data, 0, 0, 0, 0, 0, 0, 0, 0]);
      const check = Array.from({ length: 8 }, (_, i) => Number((mod >> BigInt(5 * (7 - i))) & 31n));
      return prefix + ':' + [...data, ...check].map(v => CASHADDR_LETTERS[v]).join('');
    }

    // SLIP-10 key derivation for ed25519 (Solana, Stellar, Algorand, NEAR).
    // Like BIP-32, but with the key "ed25519 seed", and every step must be hardened (').
    function slip10Ed25519(seed, path) {
      let I = hmac(sha512, encoder.encode('ed25519 seed'), seed);
      let key = I.slice(0, 32), chain = I.slice(32);
      for (const step of path.split('/').slice(1)) {
        if (!step.endsWith("'")) throw new Error('ed25519 paths use only hardened steps');
        const data = new Uint8Array(37);
        data.set(key, 1);
        new DataView(data.buffer).setUint32(33, (Number(step.slice(0, -1)) + 0x80000000) >>> 0);
        I = hmac(sha512, chain, data);
        key = I.slice(0, 32); chain = I.slice(32);
      }
      return key;
    }
    const edPub = privateKey => ed25519.getPublicKey(privateKey);

    // Stellar "G..." address (StrKey): version byte 6 << 3, the public key, then a CRC16-XModem checksum (low byte first), in base32.
    function crc16xmodem(bytes) {
      let crc = 0;
      for (const b of bytes) {
        crc ^= b << 8;
        for (let i = 0; i < 8; i++) crc = (crc & 0x8000) ? ((crc << 1) ^ 0x1021) & 0xffff : (crc << 1) & 0xffff;
      }
      return crc;
    }
    function stellarAddress(privateKey) {
      const body = Uint8Array.from([6 << 3, ...edPub(privateKey)]);
      const crc = crc16xmodem(body);
      return base32nopad.encode(Uint8Array.from([...body, crc & 0xff, crc >> 8]));
    }
    // Algorand: the public key and the last 4 bytes of its SHA-512/256, in base32.
    const algorandAddress = privateKey => {
      const pub = edPub(privateKey);
      return base32nopad.encode(Uint8Array.from([...pub, ...sha512_256(pub).slice(-4)]));
    };

    // The coin table. Add a coin by adding one entry here.
    // Coins with curve: 'ed25519' use SLIP-10. pathAt(i) gives the path of address i
    // when it isn't simply "change the last 0 to i".
    const COINS = [
      { id: 'btc',        short: 'Bitcoin',          name: 'Bitcoin', path: "m/84'/0'/0'/0/0",
        encode: pk => bech32.encode('bc', [0, ...bech32.toWords(hash160(pk))]) },
      { id: 'eth',        short: 'Ethereum',         name: 'Ethereum',               path: "m/44'/60'/0'/0/0",
        encode: ethereumAddress },
      { id: 'xrp',        short: 'XRP',              name: 'XRP',                    path: "m/44'/144'/0'/0/0",
        encode: xrpAddress },
      { id: 'sol',        short: 'Solana',           name: 'Solana',                 path: "m/44'/501'/0'/0'", curve: 'ed25519',
        pathAt: i => "m/44'/501'/" + i + "'/0'", encode: pk => base58.encode(edPub(pk)) },
      { id: 'trx',        short: 'Tron',             name: 'Tron',                   path: "m/44'/195'/0'/0/0",
        encode: pk => base58Encode(0x41, keccak_256(uncompressedPub(pk)).slice(-20)) },
      { id: 'doge',       short: 'Dogecoin',         name: 'Dogecoin',               path: "m/44'/3'/0'/0/0",
        encode: pk => base58Encode(0x1e, hash160(pk)) },
      { id: 'xlm',        short: 'Stellar',          name: 'Stellar',                path: "m/44'/148'/0'", curve: 'ed25519',
        pathAt: i => "m/44'/148'/" + i + "'", encode: stellarAddress },
      { id: 'zec',        short: 'Zcash',            name: 'Zcash',                  path: "m/44'/133'/0'/0/0",
        encode: pk => base58Check.encode(Uint8Array.from([0x1c, 0xb8, ...hash160(pk)])) },   // transparent t1 address
      { id: 'ltc',        short: 'Litecoin',         name: 'Litecoin',       path: "m/44'/2'/0'/0/0",
        encode: pk => base58Encode(0x30, hash160(pk)) },
      { id: 'near',       short: 'NEAR',             name: 'NEAR',                   path: "m/44'/397'/0'", curve: 'ed25519',
        pathAt: i => "m/44'/397'/" + i + "'", encode: pk => toHex(edPub(pk)) },   // implicit account: the public key in hex
      { id: 'atom',       short: 'Cosmos',           name: 'Cosmos',                 path: "m/44'/118'/0'/0/0",
        encode: pk => bech32.encode('cosmos', bech32.toWords(hash160(pk))) },
      // v1.0.133: ten more coins. Paths are the ones the coins' main wallets use.
      { id: 'algo',       short: 'Algorand',         name: 'Algorand',               path: "m/44'/283'/0'/0'/0'", curve: 'ed25519',
        pathAt: i => "m/44'/283'/" + i + "'/0'/0'", encode: algorandAddress },
      { id: 'kas',        short: 'Kaspa',            name: 'Kaspa',                  path: "m/44'/111111'/0'/0/0",
        encode: pk => cashAddress('kaspa', 0, compressedPub(pk).slice(1)) },   // Schnorr key: the 32-byte x coordinate
      { id: 'vet',        short: 'VeChain',          name: 'VeChain',                path: "m/44'/818'/0'/0/0",
        encode: ethereumAddress },
      { id: 'dash',       short: 'Dash',             name: 'Dash',                   path: "m/44'/5'/0'/0/0",
        encode: pk => base58Encode(0x4c, hash160(pk)) },
      { id: 'rune',       short: 'THORChain',        name: 'THORChain',              path: "m/44'/931'/0'/0/0",
        encode: pk => bech32.encode('thor', bech32.toWords(hash160(pk))) },
      // The networks like Ethereum (shared/amounts.js): the same keys and addresses. New coins go to the end, as the setting "coins" has a bit for each.
      ...Object.entries(window.SHARED_AMOUNTS).filter(([id, q]) => q.chain && id !== 'eth').map(([id, q]) => ({ id, short: q.name, name: q.name, path: "m/44'/60'/0'/0/0", encode: ethereumAddress })),
      ...Object.entries(window.SHARED_TOKENS).map(([id, t]) => ({ id, short: t.name, name: t.name, path: "m/44'/60'/0'/0/0", encode: ethereumAddress })),   // the dollar coins: their addresses are their networks' (home)
    ];
    const home = (coin, i) => { const q = window.TOKEN_AT(coin.id, i); return q ? [COIN_BY_ID[q.id], q.i] : [coin, i]; };
    const COIN_BY_ID = Object.fromEntries(COINS.map(c => [c.id, c]));
    window.APP_COINS = COINS;  // shared with app.html, which lists more addresses per coin

    // The private key of address i for a coin, from the 64-byte BIP-39 seed.
    // hd is the BIP-32 master key, if the caller already has it.
    function coinKey(coin, seed, i, hd) {
      [coin, i] = home(coin, i);
      const path = coin.pathAt ? coin.pathAt(i) : coin.path.replace(/\/0$/, '/' + i);
      if (coin.curve === 'ed25519') return slip10Ed25519(seed, path);
      return (hd || HDKey.fromMasterSeed(seed)).derive(path).privateKey;
    }
    // Address i for a coin. Shared with the phone app in index.html.
    const coinAddress = (coin, seed, i, hd) => home(coin, i)[0].encode(coinKey(coin, seed, i, hd));
    window.APP_COIN_ADDRESS = coinAddress;
    // v1.0.233: for the back of an address card in the phone app: the derivation path of address i, its private key, and that key in the coin's usual format.
    // Worked out on the page when the card is flipped, and never stored or sent anywhere.
    window.APP_COIN_KEY = coinKey;
    window.APP_COIN_PATH = (c, n) => { const [coin, i] = home(c, n); return coin.pathAt ? coin.pathAt(i) : coin.path.replace(/\/0$/, '/' + i); };
    const WIF_VERSION = { btc: 0x80, ltc: 0xb0, doge: 0x9e, dash: 0xcc, zec: 0x80 };
    window.APP_COIN_SECRET = (c, pk, i = 0) => {
      const coin = home(c, i)[0];
      if (WIF_VERSION[coin.id] !== undefined) return { kind: 'WIF', text: base58Check.encode(Uint8Array.from([WIF_VERSION[coin.id], ...pk, 1])) };
      if (coin.id === 'sol') return { kind: 'base58', text: base58.encode(Uint8Array.from([...pk, ...edPub(pk)])) };
      return { kind: 'hex', text: toHex(pk) };
    };

    // Derive the first receiving address and public key for a coin, offline.
    function addressFor(mnemonic, coinId) {
      const coin = COIN_BY_ID[coinId];
      const key = coinKey(coin, mnemonicToSeedSync(mnemonic), 0);
      return {
        address: coin.encode(key),
        pub: toHex(coin.curve === 'ed25519' ? edPub(key) : compressedPub(key)),
      };
    }

    /* -------------------------------------------------------
       3. SHEET BUILDER
       Splits a seed across split sheets. Each split sheet is a
       full 24-word BIP-39 phrase on its own, so it passes the checksum.
       With one sheet there is no split: the master sheet holds the seed.
       ------------------------------------------------------- */

    // Parse a custom slot list such as "1,3,5". Slots are 1-based on screen.
    function parseSlots(text, count) {
      const slots = text.split(/[\s,]+/).filter(Boolean).map(s => {
        const n = Number(s);
        if (!Number.isInteger(n) || n < 1 || n > 24) {
          throw new Error('slot numbers must be whole numbers from 1 to 24');
        }
        return n - 1;   // convert to 0-based
      });
      if (slots.length !== count) throw new Error('each custom list needs ' + count + ' slot numbers');
      if (new Set(slots).size !== count) throw new Error('slot numbers within one list must be different');
      return slots;
    }

    // Choose the real-word slots for every split sheet, using the chosen method.
    // Returns one array of `count` 0-based slot indexes per sheet.
    function pickSlots(method, count, sheetCount) {
      if (method === 'stride') {
        const stride = Number($('stride').value);
        const lists = [];
        for (let i = 0; i < sheetCount; i++) {
          const start = Number($('off' + i).value) - 1;
          const list = [];
          for (let j = 0; j < count; j++) list.push(start + j * stride);
          if (list[count - 1] > 23) {
            throw new Error('stride too long for 24 slots: use a smaller step or start');
          }
          lists.push(list);
        }
        return lists;
      }

      if (method === 'custom') {
        return Array.from({ length: sheetCount }, (_, i) => parseSlots($('cust' + i).value, count));
      }

      // Random: a partial Fisher-Yates shuffle per sheet.
      return Array.from({ length: sheetCount }, () => {
        const pool = [...Array(24).keys()];
        const picked = [];
        for (let j = 0; j < count; j++) {
          const r = j + randInt(24 - j);
          [pool[j], pool[r]] = [pool[r], pool[j]];
          picked.push(pool[j]);
        }
        return picked;
      });
    }

    // Fill the non-real slots with random words, re-rolling until the sheet's checksum is valid.
    // Probability of a valid checksum per try is about 1/256, so this finishes quickly.
    function completeSheet(sheet, realSlots) {
      const fixed = realSlots.map(i => sheet[i]);
      const isReal = new Set(realSlots);

      for (let tries = 0; tries < 2000000; tries++) {
        const candidate = Array(24);
        realSlots.forEach((slot, k) => { candidate[slot] = fixed[k]; });

        const used = new Set(fixed);
        for (let i = 0; i < 24; i++) {
          if (isReal.has(i)) continue;
          let word;
          do { word = wordlist[randInt(2048)]; } while (used.has(word));
          used.add(word);
          candidate[i] = word;
        }

        if (validateMnemonic(candidate.join(' '), wordlist)) return candidate;
      }
      throw new Error('could not make a valid 24-word sheet');
    }

    // Split the seed across split sheets. Seed word i comes from sheet seq[i % k],
    // at that sheet's floor(i / k)-th real slot.
    function buildSheets(seed, sheetCount, method, startWith) {
      const count = seed.length / sheetCount;
      const slotLists = pickSlots(method, count, sheetCount);
      const seq = Array.from({ length: sheetCount }, (_, i) => (i + startWith - 1) % sheetCount);

      const raw = Array.from({ length: sheetCount }, () => Array(24));
      seed.forEach((word, i) => {
        const s = seq[i % sheetCount];
        const j = Math.floor(i / sheetCount);
        raw[s][slotLists[s][j]] = word;
      });

      const sheets = raw.map((sheet, s) => completeSheet(sheet, slotLists[s]));
      return { sheets, slotLists, seq };
    }

    // The recovery rule, written out: read the split sheets in sequence order and take the next listed slot each time.
    function recoverSeed(sheets, slotLists, seq, length) {
      const k = seq.length;
      const out = [];
      for (let i = 0; i < length; i++) {
        const s = seq[i % k];
        const j = Math.floor(i / k);
        out.push(sheets[s][slotLists[s][j]]);
      }
      return out;
    }

    /* -------------------------------------------------------
       4. SHEET DISPLAY
       Shows the sheets on screen, each with its own save buttons.
       ------------------------------------------------------- */

    // Sheets from the last build, in save order. Filled by renderSheets.
    let exportable = [];

    // Build the grid of numbered words.
    function wordGrid(words) {
      const grid = el('div', 'grid');
      words.forEach((w, i) => {
        const cell = el('div', 'cell');
        cell.append(el('span', 'idx', String(i + 1)), document.createTextNode(w));
        grid.appendChild(cell);
      });
      return grid;
    }

    // QR code for a piece of text.
    function makeQr(text) {
      const qr = qrcode(0, 'M');
      qr.addData(text);
      qr.make();
      return qr;
    }

    // QR code as an SVG string.
    function qrSvg(text, cellSize) {
      return makeQr(text).createSvgTag({ cellSize, margin: 1 });
    }

    // Show the split sheets (if any) and the master sheet, each with its own save buttons.
    // The master sheet is always last: it holds the whole seed, address and public key.
    function renderSheets(splitSheets, infos, seed, master, coinId) {
      const coinName = COIN_BY_ID[coinId].short;
      const masterIndex = splitSheets.length;

      // Everything a save needs, one entry per sheet. The master sheet comes last.
      exportable = splitSheets.map((words, i) => ({
        name: 'sheet-' + (i + 1),
        title: 'Sheet ' + (i + 1),
        words,
        coinName,
        address: infos[i].address,
        pub: null,
      }));
      exportable.push({
        name: 'sheet-' + (masterIndex + 1),
        title: 'Sheet ' + (masterIndex + 1),
        words: seed,
        coinName,
        address: master.address,
        pub: master.pub,
      });
      exportable.forEach(s => { s.qrSvg = qrSvg(s.address, 4); });

      const cards = [];

      // Split sheets, if the seed was split.
      splitSheets.forEach((sheet, i) => {
        const card = el('div', 'sheet split');
        const qr = el('div', 'qr');
        qr.innerHTML = qrSvg(infos[i].address, 3);
        card.append(
          el('div', 'sheetlbl', 'Sheet ' + (i + 1)),
          wordGrid(sheet),
          el('div', 'addr', coinName + ' address: ' + infos[i].address),
          qr,
          saveRow(i),
        );
        cards.push(card);
      });

      // Master sheet: the whole seed, with its address and public key.
      const masterCard = el('div', 'sheet master');
      const masterQr = el('div', 'qr');
      masterQr.innerHTML = qrSvg(master.address, 3);
      masterCard.append(
        el('div', 'sheetlbl noprint', splitSheets.length
          ? 'Master sheet: the whole seed. Keep it apart from the other sheets.'
          : 'Master sheet: the whole seed.'),
        wordGrid(seed),
        el('div', 'addr', coinName + ' address: ' + master.address),
        el('div', 'addr', 'Public key (compressed): ' + master.pub),
        masterQr,
        saveRow(masterIndex),
      );
      cards.push(masterCard);

      $('out').replaceChildren(...(splitSheets.length
        ? [el('div', 'sheets', ''), masterCard]
        : [masterCard]));
      if (splitSheets.length) {
        const row = $('out').querySelector('.sheets');
        row.replaceChildren(...cards.slice(0, splitSheets.length));
      }
    }

    /* -------------------------------------------------------
       5. SAVING SHEETS
       Each sheet can be saved as HTML, PDF or plain text.
       Files go through the viewer's download prompt.
       Every file uses a neutral name (sheet-1, sheet-2, ...).
       ------------------------------------------------------- */

    // One row of save buttons for the sheet at `index` in `exportable`.
    function saveRow(index) {
      const row = el('div', 'row noprint save-row');
      row.style.marginTop = '12px';
      [['html', 'Save as HTML'], ['pdf', 'Save as PDF'], ['text', 'Save as text']].forEach(([format, label]) => {
        const button = el('button', 'ghost', label);
        button.onclick = () => saveSheet(exportable[index], format);
        row.appendChild(button);
      });
      return row;
    }

    // Downloads go through the artifact's "downloads" capability. Where that is
    // unavailable, the save buttons are hidden rather than left to do nothing.
    const downloadsReady = (window.claude && window.claude.use
      ? window.claude.use('downloads')
      : Promise.resolve(null)).catch(() => null);
    downloadsReady.then(d => { if (!d) document.body.classList.add('no-downloads'); });

    // Offer one file to the viewer. Returns true when it was saved.
    async function saveFile(filename, data) {
      const downloads = await downloadsReady;
      if (!downloads) return false;
      try {
        await downloads.save({ filename, data });
        return true;
      } catch (err) {
        const code = err && err.code;
        $('check').textContent = code === 'declined'
          ? 'Save cancelled.'
          : 'Could not save ' + filename + ' (' + (code || 'unknown error') + ').';
        return false;
      }
    }

    // Escape text for safe use inside HTML.
    function escapeHtml(text) {
      return String(text)
        .replace(/&/g, '&amp;')
        .replace(/</g, '&lt;')
        .replace(/>/g, '&gt;')
        .replace(/"/g, '&quot;');
    }

    // HTML: a standalone page with the words, the address and the QR code.
    function sheetToHtml(s) {
      const cells = s.words
        .map((w, i) => '      <div class="cell"><span>' + (i + 1) + '</span>' + escapeHtml(w) + '</div>')
        .join('\n');
      const pubLine = s.pub
        ? '    <div class="addr">Public key (compressed): ' + escapeHtml(s.pub) + '</div>'
        : '';
      return [
        '<!DOCTYPE html>',
        '<html lang="en">',
        '<head>',
        '  <meta charset="utf-8">',
        '  <title>' + escapeHtml(s.title) + '</title>',
        '  <style>',
        '    body { margin: 24px; font-family: system-ui, sans-serif; color: #111; }',
        '    .grid { display: grid; grid-template-columns: repeat(4, 1fr); gap: 6px; }',
        '    .cell { padding: 5px 6px; border: 1px solid #ccc; border-radius: 6px; font: 14px monospace; }',
        '    .cell span { margin-right: 6px; font-size: 10px; color: #999; }',
        '    .addr { margin-top: 12px; font: 13px monospace; word-break: break-all; }',
        '    .qr svg { display: block; width: 200px; height: 200px; margin-top: 12px; }',
        '  </style>',
        '</head>',
        '<body>',
        '  <h2>' + escapeHtml(s.title) + '</h2>',
        '  <div class="grid">',
        cells,
        '  </div>',
        '    <div class="addr">' + escapeHtml(s.coinName) + ' address: ' + escapeHtml(s.address) + '</div>',
        pubLine,
        '  <div class="qr">' + s.qrSvg + '</div>',
        '</body>',
        '</html>',
        '',
      ].join('\n');
    }

    // Text: the words, the address, and the QR code drawn with block characters.
    // Each module is two characters wide so the code keeps its shape in a monospace font.
    function asciiQr(text) {
      const qr = makeQr(text);
      const n = qr.getModuleCount();
      const lines = [];
      for (let r = -2; r < n + 2; r++) {        // two blank modules around the code
        let line = '';
        for (let c = -2; c < n + 2; c++) {
          const dark = r >= 0 && r < n && c >= 0 && c < n && qr.isDark(r, c);
          line += dark ? '##' : '  ';
        }
        lines.push(line);
      }
      return lines;
    }

    function sheetToText(s) {
      const lines = [s.title, '='.repeat(s.title.length), ''];
      s.words.forEach((w, i) => lines.push(String(i + 1).padStart(2, '0') + '  ' + w));
      lines.push('', s.coinName + ' address:', s.address);
      if (s.pub) lines.push('', 'Public key (compressed):', s.pub);
      lines.push('', 'QR code of the address (view in a monospace font, on a light background):');
      lines.push(...asciiQr(s.address));
      return lines.join('\n') + '\n';
    }

    /* PDF: written directly, with no library. A PDF is plain text plus
       a table of byte offsets, so this builds a one-page file in full. */

    // Escape brackets and backslashes inside a PDF string.
    const pdfEscape = text => text.replace(/[\\()]/g, c => '\\' + c);

    // One line of text at (x, y). Fonts: F1 = Courier (monospace), F2 = Helvetica-Bold.
    const pdfText = (x, y, size, font, text) =>
      'BT /' + font + ' ' + size + ' Tf ' + x + ' ' + y + ' Td (' + pdfEscape(text) + ') Tj ET\n';

    // The QR code as filled squares. Two blank modules are left around the code.
    function pdfQr(text, x, top, size) {
      const qr = makeQr(text);
      const n = qr.getModuleCount();
      const m = size / (n + 4);
      let ops = '';
      for (let r = 0; r < n; r++) {
        for (let c = 0; c < n; c++) {
          if (!qr.isDark(r, c)) continue;
          const px = x + (c + 2) * m;
          const py = top - (r + 3) * m;
          ops += px.toFixed(2) + ' ' + py.toFixed(2) + ' ' + m.toFixed(2) + ' ' + m.toFixed(2) + ' re\n';
        }
      }
      return ops + 'f\n';
    }

    // Lay out one sheet on a US Letter page (612 x 792 points).
    function sheetToPdfContent(s) {
      let ops = '';
      ops += pdfText(50, 740, 18, 'F2', s.title);
      ops += pdfText(50, 720, 10, 'F1', s.words.length + ' words');
      s.words.forEach((w, i) => {
        const col = i % 4;
        const row = Math.floor(i / 4);
        ops += pdfText(50 + col * 135, 690 - row * 22, 11, 'F1', String(i + 1).padStart(2, '0') + '  ' + w);
      });

      let y = 690 - Math.ceil(s.words.length / 4) * 22 - 24;
      ops += pdfText(50, y, 11, 'F2', s.coinName + ' address');
      ops += pdfText(50, y - 16, 10, 'F1', s.address);
      y -= 40;

      if (s.pub) {
        ops += pdfText(50, y, 11, 'F2', 'Public key (compressed)');
        ops += pdfText(50, y - 14, 8, 'F1', s.pub.slice(0, 33));
        ops += pdfText(50, y - 26, 8, 'F1', s.pub.slice(33));
        y -= 50;
      }

      ops += pdfQr(s.address, 50, y - 20, 200);
      return ops;
    }

    // Wrap the page content in a complete one-page PDF file.
    function buildPdf(content) {
      const objects = [
        '<< /Type /Catalog /Pages 2 0 R >>',
        '<< /Type /Pages /Kids [3 0 R] /Count 1 >>',
        '<< /Type /Page /Parent 2 0 R /MediaBox [0 0 612 792] ' +
          '/Resources << /Font << /F1 4 0 R /F2 5 0 R >> >> /Contents 6 0 R >>',
        '<< /Type /Font /Subtype /Type1 /BaseFont /Courier >>',
        '<< /Type /Font /Subtype /Type1 /BaseFont /Helvetica-Bold >>',
        '<< /Length ' + content.length + ' >>\nstream\n' + content + 'endstream',
      ];

      let pdf = '%PDF-1.4\n';
      const offsets = [];
      objects.forEach((body, i) => {
        offsets.push(pdf.length);
        pdf += (i + 1) + ' 0 obj\n' + body + '\nendobj\n';
      });

      const xrefAt = pdf.length;
      pdf += 'xref\n0 ' + (objects.length + 1) + '\n0000000000 65535 f \n';
      offsets.forEach(o => { pdf += String(o).padStart(10, '0') + ' 00000 n \n'; });
      pdf += 'trailer\n<< /Size ' + (objects.length + 1) + ' /Root 1 0 R >>\n' +
        'startxref\n' + xrefAt + '\n%%EOF\n';

      return encoder.encode(pdf);   // all characters are ASCII, so byte offsets match
    }

    // The three save formats: how to make the file for a sheet.
    const FORMATS = {
      html: { ext: 'html', make: sheetToHtml },
      pdf:  { ext: 'pdf',  make: s => buildPdf(sheetToPdfContent(s)) },
      text: { ext: 'txt',  make: sheetToText },
    };

    // Save one sheet in one format.
    async function saveSheet(sheet, format) {
      const f = FORMATS[format];
      return saveFile(sheet.name + '.' + f.ext, f.make(sheet));
    }

    // Save every sheet from the last build, one file at a time.
    async function saveAll(format) {
      if (!exportable.length) {
        $('check').textContent = 'build the sheets first';
        return;
      }
      // One file at a time: the viewer confirms each save. Stop if one is declined.
      for (const sheet of exportable) {
        const saved = await saveSheet(sheet, format);
        if (!saved) break;
      }
    }

    /* -------------------------------------------------------
       6. SHEET CONTROLS
       Keeps the controls in step with the chosen sheet count,
       and shows a live preview of the slot pattern.
       ------------------------------------------------------- */

    // Seed length: the pasted words if there are any, otherwise the random-seed length.
    function currentSeedLength() {
      const typed = $('seedIn').value.trim().split(/\s+/).filter(Boolean);
      return typed.length ? typed.length : Number($('seedLen').value);
    }

    // Show how many real words each sheet holds, and whether the split is even.
    function updatePerSheet() {
      const length = currentSeedLength();
      const sheetCount = Number($('sheetCount').value);
      if (sheetCount === 1) {
        $('perSheet').textContent = length + ' of ' + length + ' (all on the master sheet)';
        return;
      }
      $('perSheet').textContent = length % sheetCount === 0
        ? (length / sheetCount) + ' of 24 per split sheet (' + length + ' words ÷ ' + sheetCount + ' sheets)'
        : 'not even: ' + length + ' words cannot split into ' + sheetCount + ' sheets';
    }

    // Draw the 24 slots of each split sheet, with the real-word slots highlighted.
    function updatePreview() {
      const sheetCount = Number($('sheetCount').value);
      const method = document.querySelector('input[name=method]:checked').value;
      const preview = $('preview');

      if (sheetCount === 1) {
        preview.textContent = 'With one sheet there is no split: the master sheet holds every seed word in order.';
        return;
      }
      if (method === 'random') {
        preview.textContent = 'Random: the slots are picked when you build the sheets, and the key lists them.';
        return;
      }

      try {
        const count = currentSeedLength() / sheetCount;
        if (!Number.isInteger(count)) {
          preview.textContent = 'Pick a sheet count that divides the seed length evenly.';
          return;
        }
        const lists = pickSlots(method, count, sheetCount);
        preview.replaceChildren(...lists.map((list, i) => {
          const block = el('div', 'slot-sheet');
          block.append(el('div', 'note', 'Sheet ' + (i + 1) + ': real words in the highlighted slots'));
          const line = el('div', 'slot-line');
          for (let slot = 0; slot < 24; slot++) {
            line.append(el('div', list.includes(slot) ? 'slot real' : 'slot', String(slot + 1)));
          }
          block.appendChild(line);
          return block;
        }));
      } catch (err) {
        preview.textContent = err.message;
      }
    }

    // Rebuild the controls that depend on the number of sheets and the stride.
    function syncControls() {
      const sheetCount = Number($('sheetCount').value);
      const stride = Number($('stride').value);

      // The split controls only matter when there is a split.
      $('splitControls').hidden = sheetCount === 1;

      // One start-slot dropdown per split sheet, limited to 1..stride.
      $('offsets').replaceChildren(...Array.from({ length: sheetCount }, (_, i) => {
        const wrap = el('span', 'row');
        const select = document.createElement('select');
        select.id = 'off' + i;
        for (let v = 1; v <= stride; v++) {
          select.add(new Option(String(v), String(v), false, v === (i % stride) + 1));
        }
        wrap.append(el('span', 'note', 'Sheet ' + (i + 1) + ' starts at slot'), select);
        return wrap;
      }));

      // One custom slot-list box per split sheet.
      $('customs').replaceChildren(...Array.from({ length: sheetCount }, (_, i) => {
        const input = document.createElement('input');
        input.className = 'txt';
        input.id = 'cust' + i;
        input.style.cssText = 'flex: 1; min-width: 180px';
        input.placeholder = 'Custom, sheet ' + (i + 1) + ' slots, e.g. 1,3,5,7,9,11';
        return input;
      }));

      // "Seed word 1 comes from" choices, keeping the previous choice where it still exists.
      const previous = Number($('startWith').value) || 1;
      $('startWith').replaceChildren(...Array.from({ length: sheetCount }, (_, i) =>
        new Option('sheet ' + (i + 1), String(i + 1), false, i + 1 === previous)));

      updatePerSheet();
      updatePreview();
    }

    // Fill the coin dropdown from the coin table.
    function populateCoins() {
      $('coin').replaceChildren(...COINS.map(c => new Option(c.name + '  ' + c.path, c.id)));
    }

    /* -------------------------------------------------------
       7. WALLET EVENTS
       ------------------------------------------------------- */

    $('sheetCount').onchange = syncControls;
    $('stride').onchange = syncControls;
    $('seedIn').oninput = () => { updatePerSheet(); updatePreview(); };
    $('seedLen').onchange = () => { updatePerSheet(); updatePreview(); };

    // Any change in the wallet section (radio buttons, slot boxes, start choices) refreshes the preview.
    $('wallet').addEventListener('change', updatePreview);
    $('wallet').addEventListener('input', updatePreview);

    // Copy the seed words shown in section A into the seed box.
    $('useAbove').onclick = () => {
      $('seedIn').value = window.currentSeedWords || '';
      updatePerSheet();
      updatePreview();
    };

    // Generate a random, checksum-valid seed of the chosen length.
    $('genSeed').onclick = () => {
      const length = Number($('seedLen').value);
      const bytes = new Uint8Array(ENTROPY_BYTES[length]);
      crypto.getRandomValues(bytes);
      $('seedIn').value = entropyToMnemonic(bytes, wordlist);
      updatePerSheet();
      updatePreview();
    };

    // Show or hide the key.
    $('showKey').onclick = () => {
      const key = $('keyText');
      key.hidden = !key.hidden;
      $('showKey').textContent = key.hidden ? 'Show key' : 'Hide key';
    };

    // Print only one kind of sheet: see the print rules in the style section.
    function printOnly(kind) {
      document.body.dataset.print = kind;
      window.print();
      delete document.body.dataset.print;
    }
    $('printSplit').onclick = () => printOnly('split');
    $('printMaster').onclick = () => printOnly('master');

    $('saveAllHtml').onclick = () => saveAll('html');
    $('saveAllPdf').onclick = () => saveAll('pdf');
    $('saveAllText').onclick = () => saveAll('text');

    // Address and QR: filled in automatically from the seed words shown above,
    // for the coin chosen in the wallet section. Nothing is typed or pressed.
    function showAddress() {
      const seed = window.currentSeedWords || '';
      if (!seed) {
        $('addrOut').replaceChildren();
        return;
      }
      const coinId = $('coin').value;
      const coin = COIN_BY_ID[coinId];
      const info = addressFor(seed, coinId);
      const qr = el('div', 'qr');
      qr.innerHTML = qrSvg(info.address, 3);
      const card = el('div', 'sheet');
      card.append(
        el('div', 'sheetlbl', coin.name + '  ' + coin.path),
        el('div', 'addr', 'Address: ' + info.address),
        qr,
      );
      $('addrOut').replaceChildren(card);
    }
    // Changing the coin re-derives the address from the same seed.
    $('coin').addEventListener('change', showAddress);

    // Build the sheets from the seed box and the chosen settings.
    $('build').onclick = () => {
      const check = $('check');
      try {
        // Read and validate the seed.
        const seed = $('seedIn').value.trim().toLowerCase().split(/\s+/).filter(Boolean);
        if (![12, 15, 18, 21, 24].includes(seed.length)) {
          throw new Error('paste 12 to 24 words in a standard length (you have ' + seed.length + ')');
        }
        const unknown = seed.filter(w => !WORD_SET.has(w));
        if (unknown.length) throw new Error('not BIP-39 words: ' + unknown.join(', '));
        const mnemonic = seed.join(' ');
        if (!validateMnemonic(mnemonic, wordlist)) {
          throw new Error('these words fail the BIP-39 checksum: check for a typo');
        }

        // Read the settings.
        const sheetCount = Number($('sheetCount').value);
        if (seed.length % sheetCount) {
          throw new Error(seed.length + ' words cannot split evenly into ' + sheetCount + ' sheets');
        }
        const coinId = $('coin').value;
        const method = document.querySelector('input[name=method]:checked').value;
        const startWith = Number($('startWith').value);

        // Build, verify and display. With one sheet there is nothing to split.
        const single = sheetCount === 1;
        const built = single
          ? { sheets: [], slotLists: [], seq: [] }
          : buildSheets(seed, sheetCount, method, startWith);
        const recovered = single
          ? seed
          : recoverSeed(built.sheets, built.slotLists, built.seq, seed.length);
        const infos = built.sheets.map(sheet => addressFor(sheet.join(' '), coinId));
        const master = addressFor(mnemonic, coinId);
        renderSheets(built.sheets, infos, seed, master, coinId);

        // The key: shown on screen only, never written into a sheet or file.
        if (single) {
          $('keyText').textContent = 'One sheet: the master sheet holds every seed word in order. There is no split and no key.';
        } else {
          const lines = built.slotLists.map((list, i) =>
            'Sheet ' + (i + 1) + ' real slots, in order: ' + list.map(x => x + 1).join(', '));
          lines.push('Slots count from 1, top-left, row by row.');
          lines.push('Recovery: go through the sheets in this order, repeating: ' +
            built.seq.map(x => 'sheet ' + (x + 1)).join(', ') +
            '. Each time, take the next listed slot from that sheet.');
          $('keyText').textContent = lines.join('\n');
        }

        check.textContent = (recovered.join(' ') === mnemonic ? 'Recovery check passed. ' : 'Recovery check FAILED. ') +
          (single ? 'The master sheet holds the whole seed.' : 'Every sheet is a valid 24-word BIP-39 phrase.');
      } catch (err) {
        check.textContent = err.message;
      }
    };

    /* -------------------------------------------------------
       8. START-UP
       ------------------------------------------------------- */
    populateCoins();
    syncControls();
});
