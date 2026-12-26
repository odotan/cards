/* Outside libraries for "Natural language to BIP39 seed phrase".
   Written for this project: this file only gathers the outside libraries
   (in the external folder, copied unmodified from their npm releases) and
   hands the parts the page uses to window.HIU, the same names the old
   single-file page used. The import map in index.html says which file each
   name below comes from. */
import { entropyToMnemonic, validateMnemonic, mnemonicToSeedSync, generateMnemonic } from '@scure/bip39';
import { wordlist } from '@scure/bip39/wordlists/english';
import { HDKey } from '@scure/bip32';
import { bech32, base58check, base58, base58xrp, base32nopad } from '@scure/base';
import { secp256k1 } from '@noble/curves/secp256k1';
import { ed25519 } from '@noble/curves/ed25519';   // v1.0.133: Solana, Stellar, Algorand, NEAR
import { hmac } from '@noble/hashes/hmac';
import { sha512, sha512_256 } from '@noble/hashes/sha512';
import { sha256 } from '@noble/hashes/sha256';
import { ripemd160 } from '@noble/hashes/ripemd160';
import { keccak_256 } from '@noble/hashes/sha3';
import encodeQR from '@paulmillr/qr';
import decodeQR from '@paulmillr/qr/decode.js';

/* QR codes are drawn by Paul Miller's qr library. The page code was written
   for the calls qrcode(0, 'M'), addData, make, getModuleCount, isDark and
   createSvgTag, so this small wrapper gives those same calls on top of it.
   'M' is medium error correction, the same level as before. A typeNumber above 0 asks for that size of code. */
function qrcode(typeNumber, level) {
  const ecc = { L: 'low', M: 'medium', Q: 'quartile', H: 'high' }[level] || 'medium';
  let text = '';
  let rows = null;   // rows[y][x] is true for a dark module, with no border
  const qr = {
    addData(data) { text += data; },
    make() { rows = encodeQR(text, 'raw', { ecc, border: 0, ...(typeNumber ? { version: typeNumber } : {}) }); },
    getModuleCount() { return rows.length; },
    isDark(r, c) { return rows[r][c] === true; },
    // Same SVG as the old library wrote: white square, then one path of dark cells.
    createSvgTag({ cellSize = 2, margin = cellSize * 4 } = {}) {
      const size = rows.length * cellSize + margin * 2;
      const cell = 'l' + cellSize + ',0 0,' + cellSize + ' -' + cellSize + ',0 0,-' + cellSize + 'z ';
      let path = '';
      for (let r = 0; r < rows.length; r++) {
        for (let c = 0; c < rows.length; c++) {
          if (rows[r][c] === true) path += 'M' + (c * cellSize + margin) + ',' + (r * cellSize + margin) + cell;
        }
      }
      return '<svg version="1.1" xmlns="http://www.w3.org/2000/svg" width="' + size + 'px" height="' + size + 'px"' +
        ' viewBox="0 0 ' + size + ' ' + size + '"  preserveAspectRatio="xMinYMin meet">' +
        '<rect width="100%" height="100%" fill="white" cx="0" cy="0"/>' +
        '<path d="' + path + '" stroke="transparent" fill="black"/></svg>';
    },
  };
  return qr;
}

window.HIU = {
  entropyToMnemonic,
  validateMnemonic,
  mnemonicToSeedSync,
  generateMnemonic,
  wordlist,
  secp256k1,
  ed25519,
  hmac,
  sha512,
  sha512_256,
  base58,
  base58xrp,
  base32nopad,
  HDKey,
  bech32,
  base58check,
  ripemd160,
  sha256,
  keccak_256,
  qrcode,
  decodeQR,   // QR reading, ready for camera scanning later (not used by the page yet)
};
