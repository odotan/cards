# Outside code in the puck firmware

Don't trust, verify: every library below is open source, taken from its original GitHub repository
at an exact tag and commit, and copied unchanged. `HASHES.sha256` lists the SHA-256 of every copied
file; `VERIFY.md` says how to check them yourself.

| Library | What it does here | Repository | Tag | Commit | Licence |
|---|---|---|---|---|---|
| trezor-crypto | secp256k1 keys and signatures (RFC 6979), ed25519 public keys (ed25519-donna), SHA-2, Keccak, RIPEMD-160, HMAC, PBKDF2, BIP-39, base58, bech32, CashAddr | github.com/trezor/trezor-firmware (folder `crypto/`) | core/v2.13.2 | ac0b9396ef4f54b5d546758159ab7bb6aeb2529b | MIT |
| ggwave | data over sound: hears the payment from the phone | github.com/ggerganov/ggwave | ggwave-v0.4.2 | 268003b4b9520d27afb67cc00c76d5abe9c4b4d3 | MIT |
| LVGL | draws the round screens; its bundled qrcodegen (Project Nayuki, MIT) makes the QR codes | github.com/lvgl/lvgl | v9.2.2 | 7f07a129e8d77f4984fff8e623fd5be18ff42e74 | MIT |
| esptool-js | the update page `flash/index.html` puts new versions on the puck over USB | github.com/espressif/esptool-js (npm esptool-js 0.7.1, its `bundle.js`) | v0.7.1 | d5b779b0314bdec367125f4c7e3c6d2206b14311 | Apache-2.0 |
| ESP-IDF | Espressif's own toolkit: drivers, FreeRTOS, build | github.com/espressif/esp-idf | v5.4.2 | f5c3654a1c2d2a01f7f67def7a0dc48e691f63c0 | Apache-2.0 |

trezor-crypto and ggwave live in `components/`. LVGL is about 19 MB, so it is fetched by
`tools/fetch-lvgl.sh`, which checks the commit and the SHA-256 of all 795 source files against
`LVGL-v9.2.2.sha256`. ESP-IDF is installed as Espressif describes.

Only the trezor-crypto files the puck needs are copied (25 source files, the 8 ed25519-donna sources, and their
headers; from v0.0.16 ed25519-donna and cash_addr.c, for the Addresses of Solana, Stellar, NEAR, Algorand and
Kaspa).

The address font `main/mono_14.c` and `main/mono_16.c` is DejaVu Sans Mono (fonts-dejavu 2.37, Bitstream Vera
licence; the file used had SHA-256 c805f9436dbc268644c1d9584f01a601a653e028e08fd74b9b949f6cf8304d88), turned into
LVGL fonts with LVGL's own lv_font_conv (github.com/lvgl/lv_font_conv, npm lv_font_conv 1.5.3, MIT), the
command in each file's header. The coin logos in `main/coin_logos.c` are the app's own drawings (index.html,
coinIcon), drawn by `tools/coin_logos.py`.
Its `fault_handler_noop.c` is kept for reference but not built: the puck has its own handler that stops
the chip on a detected fault.

Board facts come from the seller's own zip (JC3636W518EN, SHA-256 e79aa4c7ff37a959...) and are data, not
code: pins from its demo's `pincfg.h` and schematic; the screen's start-up commands for board version 1 from
Espressif's ESP32_Display_Panel (github.com/esp-arduino-libs/ESP32_Display_Panel, tag v0.1.4, commit
c695ee2a42bb33ed5d72c485e29c602057485765, Apache-2.0; the seller's copy is identical), and for version 2
from the seller's version 2 demo. See `main/st77916_init_v1.inc` and `main/st77916_init_v2.inc`.

esptool-js is used as Espressif publishes it on npm: `flash/esptool-js-0.7.1/` holds `bundle.js`, `LICENSE` and
`package.json` from esptool-js-0.7.1.tgz, unchanged. The tarball's SHA-512 is the one npm lists
(sha512-vw1isT5ROHgpRmMG3y6B81dceeZ7O1WhF1x05qFbAlH8N0N/pOQqODzJLA+36lCbOXCw06iA4CWctyrQQ7VeSA==), and npm's
provenance record says it was built by the repository's own .github/workflows/publish.yml from tag v0.7.1, commit
d5b779b0314bdec367125f4c7e3c6d2206b14311. SHA-256: bundle.js d6a4b0b7c9b747a7370cfa976164a962f56332d5faa7c3b45cdb95a2a8b1d456,
LICENSE 1c25f29242785d63e9adb0be7fdc137551dfbbc0756b622fcd26d9cd7de3a4f3, package.json
3bfe8cbd56990cfb6b39cc313f52e50954d233dc5c6fb49f0a08dcad9a72d683. Version 0.8.0 came out on Dec 24, 2026; the
page stays on 0.7.1 until 0.8.0 has been out a while.
