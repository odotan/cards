# Outside libraries

Every file in this folder is an exact, unmodified copy of a file from the
published npm package named below. Nothing here was written for this project.
HASHES.sha256 holds the SHA-256 of every file, so it can be checked with

    cd external && sha256sum -c HASHES.sha256

To compare with the official release, download the tarball, unpack it, and
compare the files under package/ with the ones here (for example with sha256sum).
VERIFY.md gives the steps, including how to tie each npm release back to its
GitHub tag and commit.

## @noble/hashes 1.4.0
SHA-256, SHA-512, PBKDF2, HMAC, RIPEMD-160, Keccak.

- Folder: external/noble-hashes-1.4.0/
- Original repository: https://github.com/paulmillr/noble-hashes
- Release tag: 1.4.0 (published to npm 2024-03-14)
- Commit: 531daab72e8cef0dbaf2db134260c758a89a39ed
- npm package: @noble/hashes@1.4.0
- npm provenance: yes. The release was built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 1.4.0, commit 531daab72e8cef0dbaf2db134260c758a89a39ed, and npm holds a signed statement saying so: https://registry.npmjs.org/-/npm/v1/attestations/@noble%2fhashes@1.4.0
- npm tarball: https://registry.npmjs.org/@noble/hashes/-/hashes-1.4.0.tgz
- npm tarball integrity (as npm lists it): sha512-V1JJ1WTRUqHHrOSh597hURcMqVKVGL/ea3kv0gSnEdsEZ0/+VyPghM1lMNGc00z7CIQorSvbKpuJkxvuHbvdbg==
- Files (SHA-256):
  - `b32ab2fad690f26bccc440ee4251879fd327871ded8ee22e344e0b985f121f7d`  esm/_assert.js
  - `9211d026c5d21e60e0126dd6f01150d87da5ba7261b8f468215c1264372ff5a5`  esm/crypto.js
  - `f949e17b905e87aa052f84ebe7fe32d0f49376c3c5ed783df3c6269e080bd883`  esm/utils.js
  - `ffbf43710421711022d8f7eb3bafb44218213b80f089fdbce9a45234668fd70d`  esm/hmac.js
  - `a25ac3ab56ecd13bdb9e44ffd90a8dca232077dd25d8a8aa363daf024f4bb3db`  esm/pbkdf2.js
  - `fa35c9a4ca7e79b4bd5e799c0dea9adb0981c24776bc20520e055b01fcf9f545`  esm/_md.js
  - `4075e3ec36a67545796cac603decc602227cacbad0dfd8f6a362a67f41f119c7`  esm/sha256.js
  - `25a28c13f59b354b981f44c647a35e69df7775fbae5e549d966f7b1d519ea22e`  esm/_u64.js
  - `b8a72efba7a57e0596116568596351da3c694ed4585a42ce28941764695f813f`  esm/sha512.js
  - `cda421868b8afda4758185c3b8e18f2e92c9d8c58c64cd643b10196caa779f4e`  esm/ripemd160.js
  - `5d1cfc1522a5c6557e46a16b1b9e76faf2b18bc51a29434950e47fb23be827eb`  esm/sha3.js
  - `4f221aee6e072336700c408c68ab3b96a3fc09f6aebe6f48f1bd99e5ef13faec`  LICENSE
  - `60a38b31b3dbe8a261fc525e7263a51df22af80c9800f09db0dd6e3d5bde3690`  package.json

## @noble/curves 1.4.0
secp256k1 keys, and ed25519 keys (added in app v1.0.133 for Solana, Stellar, Algorand and NEAR).

- Folder: external/noble-curves-1.4.0/
- Original repository: https://github.com/paulmillr/noble-curves
- Release tag: 1.4.0 (published to npm 2024-03-14)
- Commit: a0e398489f939bc943eee074959ec5939f5353d1
- npm package: @noble/curves@1.4.0
- npm provenance: yes. The release was built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 1.4.0, commit a0e398489f939bc943eee074959ec5939f5353d1, and npm holds a signed statement saying so: https://registry.npmjs.org/-/npm/v1/attestations/@noble%2fcurves@1.4.0
- npm tarball: https://registry.npmjs.org/@noble/curves/-/curves-1.4.0.tgz
- npm tarball integrity (as npm lists it): sha512-p+4cb332SFCrReJkCYe8Xzm0OWi4Jji5jVdIZRL/PmacmDkFNw6MrrV+gGpiPxLHbV+zKFRywUWbaseT+tZRXg==
- Files (SHA-256):
  - `b45de503c166f00a9611b979d70f67667a3afcc0984d56f9fdcbaf6d61c1c943`  esm/abstract/utils.js
  - `33b756ce7b13dba500aa3a6f2f1a2c32797199fff874e6b30219ace87a4199fd`  esm/abstract/modular.js
  - `0f67d7a6780bee1bf53ca27107292795275f29e373f4810e7403c674e5399b10`  esm/abstract/curve.js
  - `e51d4c9b4b1775af1852b2379777eccedee22ec2a5302e338df20b9483a1effb`  esm/abstract/weierstrass.js
  - `cc5cd8076651dcc328b282b19df531c38d17cf09cabadbc977decfe09e8f526a`  esm/abstract/hash-to-curve.js
  - `320767dbeaae6c29d59a457fcbd3952a04133374b01d92efb5729b6451535b90`  esm/_shortw_utils.js
  - `77b2994954860ca73927151a59d55403bde1b7ed9d0bb00c4c2d6d7d122144ee`  esm/secp256k1.js
  - `0dcbd900fe5758c5ff2abfc78bcaa39ef0b1784b4d159e2993ccfa4c34c5ae31`  esm/ed25519.js (added v1.0.133)
  - `2f1964264d4e4e958942188daf487e01bdea869d59acb79d8ebb5736d1d72112`  esm/abstract/edwards.js (added v1.0.133)
  - `06ac7d6c32674c5d1f1240f8a8ecf8338fd856ecb54e18b04ba597fab4449c12`  esm/abstract/montgomery.js (added v1.0.133)
  - `4f221aee6e072336700c408c68ab3b96a3fc09f6aebe6f48f1bd99e5ef13faec`  LICENSE
  - `d26df47f63d33ba4013c8d9bf394cddc356ed5a0a64d11a32747d28a9232904b`  package.json

## @scure/base 1.1.7
bech32 and base58check encodings.

- Folder: external/scure-base-1.1.7/
- Original repository: https://github.com/paulmillr/scure-base
- Release tag: 1.1.7 (published to npm 2024-06-13)
- Commit: 3648fd9d8f62f540b15617e124f13ac76ec4f075
- npm package: @scure/base@1.1.7
- npm provenance: yes. The release was built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 1.1.7, commit 3648fd9d8f62f540b15617e124f13ac76ec4f075, and npm holds a signed statement saying so: https://registry.npmjs.org/-/npm/v1/attestations/@scure%2fbase@1.1.7
- npm tarball: https://registry.npmjs.org/@scure/base/-/base-1.1.7.tgz
- npm tarball integrity (as npm lists it): sha512-PPNYBslrLNNUQ/Yad37MHYsNQtK67EhWb6WtSvNLLPo7SdVZgkUjD6Dg+5On7zNwmskf8OX7I7Nx5oN+MIWE0g==
- Files (SHA-256):
  - `a16d67d5ad008c1cee2ab923b0a7c8ee779196732feae67e81e1296a927ba152`  lib/esm/index.js
  - `3239e134eb6e6d64538ca76498c7fcb08a395249dd9d4af9927bf6d0169ee429`  LICENSE
  - `d4a706439924118a437f3e560094eae7bccf1e013e4c7a74784b8f11dbfb701d`  package.json

## @scure/bip39 1.3.0
BIP-39 seed words, checksums and seeds.

- Folder: external/scure-bip39-1.3.0/
- Original repository: https://github.com/paulmillr/scure-bip39
- Release tag: 1.3.0 (published to npm 2024-03-24)
- Commit: bcb06919feb3342ca116be125f126c8ad9052278
- npm package: @scure/bip39@1.3.0
- npm provenance: yes. The release was built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 1.3.0, commit bcb06919feb3342ca116be125f126c8ad9052278, and npm holds a signed statement saying so: https://registry.npmjs.org/-/npm/v1/attestations/@scure%2fbip39@1.3.0
- npm tarball: https://registry.npmjs.org/@scure/bip39/-/bip39-1.3.0.tgz
- npm tarball integrity (as npm lists it): sha512-disdg7gHuTDZtY+ZdkmLpPCk7fxZSu3gBiEGuoC1XYxv9cGx3Z6cpTggCgW6odSOOIXCiDjuGejW+aJKCY/pIQ==
- Files (SHA-256):
  - `f94a32951e5b3b4c623ef21c4ad203895e79951db49f5a777524267745def55f`  esm/index.js
  - `adc914c87c380ceb6b4840334c8982799320a92126ceae0dbc1849c5c12ef644`  esm/wordlists/english.js
  - `1565efd0ec4580bfaa96c7eeaaa9af3791baa1cc562c3bde62d0a055910b9ec7`  LICENSE
  - `3ae6ec1542df70e83b02079fa2ea96e1ad845049ae9ddbd28fb1e43a7662715b`  package.json

## @scure/bip32 1.4.0
BIP-32 key derivation (HD wallets).

- Folder: external/scure-bip32-1.4.0/
- Original repository: https://github.com/paulmillr/scure-bip32
- Release tag: 1.4.0 (published to npm 2024-03-20)
- Commit: fba9fc7d2ac851db756ba927e2505fb97f758f84
- npm package: @scure/bip32@1.4.0
- npm provenance: yes. The release was built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 1.4.0, commit fba9fc7d2ac851db756ba927e2505fb97f758f84, and npm holds a signed statement saying so: https://registry.npmjs.org/-/npm/v1/attestations/@scure%2fbip32@1.4.0
- npm tarball: https://registry.npmjs.org/@scure/bip32/-/bip32-1.4.0.tgz
- npm tarball integrity (as npm lists it): sha512-sVUpc0Vq3tXCkDGYVWGIZTRfnvu8LoTDaev7vbwh0omSvVORONr960MQWdKqJDCReIEmTj3PAr73O3aoxz7OPg==
- Files (SHA-256):
  - `1cf3e516800972184277ce238ee5b1d0e0086e4e2e3f6f199428e64ac394f341`  lib/esm/index.js
  - `1565efd0ec4580bfaa96c7eeaaa9af3791baa1cc562c3bde62d0a055910b9ec7`  LICENSE
  - `94ef521ad8dc07dcdc7528f0dc382151214cd535ff646107fb4729037595b8a5`  package.json

## @paulmillr/qr 0.3.0
QR codes: drawing (encode) and reading (decode).

- Folder: external/paulmillr-qr-0.3.0/
- Original repository: https://github.com/paulmillr/qr
- Release tag: 0.3.0 (published to npm 2024-11-22)
- Commit: afff28ee80154207a3dda46ca552f1028a4f0fa6
- npm package: @paulmillr/qr@0.3.0
- npm provenance: yes. The release was built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 0.3.0, commit afff28ee80154207a3dda46ca552f1028a4f0fa6, and npm holds a signed statement saying so: https://registry.npmjs.org/-/npm/v1/attestations/@paulmillr%2fqr@0.3.0
- npm tarball: https://registry.npmjs.org/@paulmillr/qr/-/qr-0.3.0.tgz
- npm tarball integrity (as npm lists it): sha512-3s/cagXuoXTA2gWSfSfJNanNgm2ifmqgoX8WLOs5//3qrIJ3WWHFjqFqCxvYGf46Afwv6PctT9eAOXLDGwp96Q==
- Files (SHA-256):
  - `7f37b4f35ed129a2ccf7994766c54c93fa8c97cf8ed13c8599917636258abec1`  esm/index.js
  - `7fc36807febb175b946fb6f1a0d8f7693c8540669f174781d461a584f86ee393`  esm/decode.js
  - `2ce1adbdeda823b44d6f39dc05828240810979ba1314dace973096d1df1a799f`  esm/package.json
  - `f9946796a8a5bd5981565142fa42e3b0cc36aef6f80e86beaf5905b3c0fef1b5`  LICENSE
  - `07a9f887e9215644439b808628b09f8eece932d79130ff563f958f3a1783e684`  LICENSE-MIT
  - `f5fcbca557764b1d29f6a6263bb9c07e4aa6766fc0ac06d5e22cb5dbab98dcb4`  package.json

## @scure/btc-signer 1.3.2
Bitcoin-style payments for cards.html: PSBT (the standard format for unsigned payments), signing, addresses. Used for Bitcoin, Litecoin, Dogecoin and Dash. Added with cards.html v0.1.0.

- Folder: external/scure-btc-signer-1.3.2/
- Original repository: https://github.com/paulmillr/scure-btc-signer
- Release tag: 1.3.2 (published to npm 2024-05-17)
- Commit: 98d01610d1615937e2cc31ba739ee42953e80b1d
- npm package: @scure/btc-signer@1.3.2
- npm provenance: yes. Built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 1.3.2, commit 98d01610d1615937e2cc31ba739ee42953e80b1d: https://registry.npmjs.org/-/npm/v1/attestations/@scure%2fbtc-signer@1.3.2
- npm tarball: https://registry.npmjs.org/@scure/btc-signer/-/btc-signer-1.3.2.tgz
- npm tarball integrity (as npm lists it): sha512-BmcQHvxaaShKwgbFC0vDk0xzqbMhNtNmgXm6u7cz07FNtGsVItUuHow6NbgHmc+oJSBZJRym5dz8+Uu0JoEJhQ==
- Needs: @noble/curves ~1.4.0, @noble/hashes ~1.4.0, @scure/base ~1.1.6 (all already here), micro-packed ~0.6.2
- Files (SHA-256):
  - `ce3edd7b1fbb6fa366142c8565c7691048b9b189abdd63575e3643b5778e9df0`  lib/esm/index.js
  - `2ce1adbdeda823b44d6f39dc05828240810979ba1314dace973096d1df1a799f`  lib/esm/package.json
  - `206d196defb10de787764cebcabe6e6a119d4caf5fc6cf90f62c7a462dd0c490`  lib/esm/payment.js
  - `a79da51a060da0736b634be5acf17a7eaba41ab11a4d4bba275cdb42be641654`  lib/esm/psbt.js
  - `7c98fd1df34e24c1f555ed0fb4908139cb1e76da7ba65c2de8f55e7f154ec25e`  lib/esm/script.js
  - `55ece4902641efedcccf484388963ad0e8b7063238e5a88e37333c6c5a50cfee`  lib/esm/transaction.js
  - `67549c09119fb96ef645dfaafb68eb1a907003a720ff7c2dc267a8716e45eb90`  lib/esm/utils.js
  - `613f236caece5e8b3208e5c7b24e649a53b0d8a199a6fed07a212bcab6de5725`  lib/esm/utxo.js
  - `4f221aee6e072336700c408c68ab3b96a3fc09f6aebe6f48f1bd99e5ef13faec`  LICENSE
  - `466588031473d762021b1fe8425c64b2d42070ff0d369f6b15f5d64c80630e25`  package.json

## micro-packed 0.6.3
Byte packing used by @scure/btc-signer. Added with cards.html v0.1.0.

- Folder: external/micro-packed-0.6.3/
- Original repository: https://github.com/paulmillr/micro-packed
- Release tag: 0.6.3 (published to npm 2024-05-22)
- Commit: 2b6bf5e62605fbe50270997cc274ce416419cba3
- npm package: micro-packed@0.6.3
- npm provenance: yes. Built by GitHub Actions (.github/workflows/publish-npm.yml) from tag 0.6.3, commit 2b6bf5e62605fbe50270997cc274ce416419cba3: https://registry.npmjs.org/-/npm/v1/attestations/micro-packed@0.6.3
- npm tarball: https://registry.npmjs.org/micro-packed/-/micro-packed-0.6.3.tgz
- npm tarball integrity (as npm lists it): sha512-VmVkyc7lIzAq/XCPFuLc/CwQ7Ehs5XDK3IwqsZHiBIDttAI9Gs7go6Lv4lNRuAIKrGKcRTtthFKUNyHS0S4wJQ==
- Files (SHA-256):
  - `7731e190989935e0cc2059a2412a0beacdb20e56fde8e070df7a41213f111521`  lib/esm/index.js
  - `bd389eb8cfe61883bac2f31e1369498979fe1039c19d960088e863ef5d822b4d`  lib/esm/package.json
  - `4f221aee6e072336700c408c68ab3b96a3fc09f6aebe6f48f1bd99e5ef13faec`  LICENSE
  - `bf7705cfbdbddfc37e1d1ccc09edd474b4974e309a45d4f088ddaff9113d464f`  package.json

## ggwave 0.4.2
Data over sound: plays a payment to the puck. The same library and tag the puck's firmware listens with.

- Folder: external/ggwave-0.4.2/
- Not from npm (npm has no 0.4.2 release): the file comes straight from the GitHub repository at the release tag.
- Original repository: https://github.com/ggerganov/ggwave
- Release tag: ggwave-v0.4.2
- Commit: 268003b4b9520d27afb67cc00c76d5abe9c4b4d3
- Licence: MIT (LICENSE, copied from the same tag)
- Files (SHA-256), each identical to the file at that tag and at that commit:
  - `b0f15dcda2537a43fc67f1298845273c6e0015dca3eca97539616a548513e7e2`  ggwave.js (bindings/javascript/ggwave.js; the WebAssembly is inside it)
  - `463a87b0f9e9c23ccf82e4cae3ea50fc4653ed63fca5e3e148f6513cf03d38ae`  LICENSE
- To check: `curl -sL https://raw.githubusercontent.com/ggerganov/ggwave/ggwave-v0.4.2/bindings/javascript/ggwave.js | sha256sum`

## zxing-wasm 3.1.9 (QR reader, added in v1.0.271)
- What: zxing-cpp, the C++ port of the ZXing barcode reader, built to WebAssembly by Sec-ant/zxing-wasm. Only the reader part is used, and only for QR codes in the camera scanners. It is loaded when a scanner opens, from this folder; nothing is fetched from anywhere else (the library's default address on a CDN is replaced in js/wallet-ui.js).
- Source: https://github.com/Sec-ant/zxing-wasm, built and published to npm by its GitHub Actions release workflow (.github/workflows/release.yml) from commit 2c002980a06a7159f30965837ad8fe91ce060101, as npm's provenance record for zxing-wasm@3.1.9 says. That commit pins the zxing-cpp source it builds.
- Package: https://registry.npmjs.org/zxing-wasm/-/zxing-wasm-3.1.9.tgz, SHA-256 4f273385f024311f47ea4a183a13fc1fef21fac6fdca975c783353e6514fcb3c (npm integrity sha512-JcAPYEebzxAg739eg3d3x9CQEFFDL/kjeFExjAT976w2ULqdOz5spxSZhi+QC/Ge8vF6Q8jGHhNsjGtoNSeu/Q==).
- Files, copied unchanged: package/dist/iife/reader/index.js as zxing-reader.js, package/dist/reader/zxing_reader.wasm, package/LICENSE (MIT). zxing-cpp itself is Apache-2.0.
- Check: download the package, compare its SHA-256, and compare the three files with external/HASHES.sha256.

## open-color 1.9.1 (color sets for Make a palette, added in v1.0.291)
An open color scheme of 13 hues with 10 shades each, by heeyeun. Only read as data: the page fetches the JSON and takes a light and a dark shade of a hue for each palette pair.

- Folder: external/open-color-1.9.1/
- Original repository: https://github.com/yeun/open-color
- Release tag: v1.9.1 (published to npm 2021-08-17)
- Commit (npm gitHead): 0180ac6a4cbff62c5f9bb23d9dd6b1559d5f8c46
- npm package: open-color@1.9.1
- npm tarball: https://registry.npmjs.org/open-color/-/open-color-1.9.1.tgz
- npm tarball integrity (as npm lists it): sha512-vCseG/EQ6/RcvxhUcGJiHViOgrtz4x0XbZepXvKik66TMGkvbmjeJrKFyBEx6daG5rNyyd14zYXhz0hZVwQFOw==
- License: MIT (LICENSE)
- Files (SHA-256):
  - fdf2f910ba6dc9c907a46274ea74668813e65d6a5707f03167368bd3a671eb98  open-color.json
  - 62f1f7f590dd772b61fe8e07eff8c52de11d545f3ba079bc25b38a82a6ea4bae  LICENSE

## tailwindcss 3.4.17, colors only (color sets for Make a palette, added in v1.0.291)
The Tailwind CSS default color palette: 22 hues with 11 shades each. Only the palette file is copied, unmodified. The page never runs it: it fetches it as text and reads the hex values out of it.

- Folder: external/tailwindcss-3.4.17/
- Original repository: https://github.com/tailwindlabs/tailwindcss
- Release tag: v3.4.17 (published to npm 2024-12-17)
- Commit (npm gitHead): 4f9f603e12b51cc53b8a09c7739b8f88c8eb87eb
- npm package: tailwindcss@3.4.17
- npm tarball: https://registry.npmjs.org/tailwindcss/-/tailwindcss-3.4.17.tgz
- npm tarball integrity (as npm lists it): sha512-w33E2aCvSDP0tW9RZuNXadXlkHXqFzSkQew/aIa2i/Sj8fThxwovwlXHSPXTbAHwEIhBFXAedUhP2tueAKP8Og==
- License: MIT (LICENSE)
- Files (SHA-256):
  - 09cca1e232d859d80e7e0e80c2c844810e576a8673b1025a65acaee61e9815a1  lib/public/colors.js
  - 60e0b68c0f35c078eef3a5d29419d0b03ff84ec1df9c3f9d6e39a519a5ae7985  LICENSE

## Oido 2.0.0, the speech model (added in v1.1.546; since v1.1.555 only its two model files)
What the puck knows about how English sounds. The program that reads them is Jonemo's own, esp32/components/ears, and the web page has nothing of either.

- Files: esp32/release/speech/oido_v2a.tnm and oido_v2.tlm, unchanged, with their NOTICE.txt
- Original repository: https://github.com/lokutor-ai/oido
- Release tag: v2.0.0
- Commit: bb53245b1376af080497c6270a62afc68a738640
- License: the model CC-BY-SA-4.0, made from NVIDIA's stt_en_conformer_ctc_small (CC-BY-4.0); the language model CC-BY-4.0. The code of that repository is GPL-3.0, and none of it is here
- SHA-256: in parts, in esp32/main/speech_files.h; whole:
  - oido_v2a.tnm 401db1f5e7789cef76c2953c108778539eb668aef9524e82bff7ea3e265c07ef
  - oido_v2.tlm 8329a4c94992653f6d1592be1d7747f2d3009473767d0d25c81c17a72af91283

## English Speller Database, formerly SCOWL (added in v1.1.621)

- Files: esp32/components/ears/english.words, made from data/scowl-pre.txt by esp32/tools/english_words.mjs, with the notice in esp32/components/ears/NOTICE.txt
- Original repository: https://github.com/en-wl/wordlist
- Commit: 92f7c7b7943e0f51d29a267cb5f402d5ed78f28b
- SHA-256: data/scowl-pre.txt a5fe3f11682a6ab9d31f2ea2a185833b1a01be7af83409c671bd0756a870f6c7; english.words e48085d741f830fada2b20d38aaf80946910ad5a9633e74fcb5c95ad34f7e740
- License: Kevin Atkinson's, which allows use, copying, changing and selling as long as its notice stays

## Montserrat 7.200, the letters
One weight, Medium. The device's letters are made from the same file by LVGL, and the web app's from it too, so both write alike.

- Files: external/montserrat-7.200/Montserrat-Medium.ttf, unchanged, and LICENSE, its OFL.txt. css/montserrat-medium.woff2 is made from it by tools/letters-web.py: only the letters that the app's languages need, unchanged
- Original repository: https://github.com/JulietaUla/Montserrat
- Version: 7.200 (no release tag for it)
- Commit: a0aeca3fbab402cecac327981c5987e5f7201f03, the first with this file, at "fonts/out roman/fonts_before/Montserrat-Medium.ttf", git blob 6e079f6984098cc53f68a24390936a73a6dcd944
- The same file, byte for byte: scripts/built_in_font/Montserrat-Medium.ttf in LVGL 9.2.2
- License: SIL Open Font License 1.1 (LICENSE)
- Files (SHA-256):
  - 421f26b23e2be6b98373d32acd3cb2897b154d4bf0a77d26534ce476e4cbed53  Montserrat-Medium.ttf
  - 41f82bb4d24b304f30f7136bc47abdd083782e4265c984160f5649d1e78ea49c  LICENSE
  - e5b428ae691c6c79eb2d3923a7c219595cc894455feeabd6e47a17fc1b24207b  css/montserrat-medium.woff2, made here
