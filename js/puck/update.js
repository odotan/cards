// Puck 1.2: the page updates itself (Ofir 2026-12-25 05:22: "Do the web versions auto refresh?"), written new.
// Every 5 seconds it asks for the live index.html, past any cache, and reads its version. When the live version is
// newer (all three numbers compared, so 1.2.1 is newer than 1.1.391), it reloads, but only at a safe moment:
// nobody has touched the screen for 3 seconds, nothing is moving, and no wallet, typed words or key is open, since a
// reload would clear them. A watch wallet is fine, since it opens again by itself. Until then the version label
// says a new one is ready. Every file is loaded with ?v=<version>, so a reload never mixes old and new files.
(function () {
  if (!/^https?:/.test(location.protocol)) return;   // an offline copy opened from a file never updates itself
  const parse = v => (String(v).match(/(\d+)\.(\d+)\.(\d+)/) || []).slice(1).map(Number);
  const newer = (a, b) => { const x = parse(a), y = parse(b); for (let i = 0; i < 3; i++) { if ((x[i] || 0) !== (y[i] || 0)) return (x[i] || 0) > (y[i] || 0); } return false; };
  let waiting = null, lastTouch = performance.now();
  addEventListener('pointerdown', () => { lastTouch = performance.now(); }, true);
  addEventListener('keydown', () => { lastTouch = performance.now(); }, true);
  function safe() {
    const U = window.PUCK_UI, K = window.PUCK_KEYS, W = window.PUCK_WALLET || {};
    if (performance.now() - lastTouch < 3000 || !U) return false;
    if (U.busy && U.busy()) return false;                       // a zoom or a screen opening
    if (K && K.isOpen() && !K.isWatch()) return false;          // a wallet's keys are in the page
    if ((W.text || '').trim() || W.mnemonic || W.poem) return false;   // words being made or typed
    return true;
  }
  async function check() {
    try {
      const r = await fetch(location.pathname + '?check=' + Date.now(), { cache: 'no-store' });
      const m = (await r.text()).match(/PAGE_VERSION = '([^']+)'/);
      if (m && newer(m[1], PAGE_VERSION)) { waiting = m[1]; const el = document.getElementById('ver'); if (el) el.textContent = m[1].replace(/^v/, '') + ' ready'; }
    } catch (e) {}
    if (waiting && safe()) { const u = new URL(location.href); u.searchParams.set('v', waiting.replace(/^v/, '')); location.replace(u.toString()); }
  }
  setInterval(check, 5000); setTimeout(check, 1500);
  window.PUCK_UPDATE = { newer, check };
})();
