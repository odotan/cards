# Natural language to BIP39 seed phrase

Turns a sentence into a BIP-39 seed phrase and a wallet:
addresses and QR codes for each coin, Receive and Send, and signing on a device
that stays offline. Everything is worked out in the page. The phrase is never
meant to be memorised: it is always written down on paper, by hand or printed.

## Files written for this project ("created by me")

There is one page, `index.html`, with one version (PAGE_VERSION in it) and one change log.

| Path | What it holds |
| --- | --- |
| `index.html` | The page: layout, the app's own code, and the list of files it loads |
| `CHANGELOG.md` | Every version, newest first |
| `RELEASE.sha256` | The SHA-256 of every file in this release (`sha256sum -c RELEASE.sha256`) |
| `css/style.css` | Colours, layout and print rules |
| `css/wallet-ui.css` | The wallet's pop-ups, and the sections under the cards |
| `js/page.js` | Phrase to seed, the sentence generator, coins and addresses |
| `js/wallet.js` | Coins, payments, signing, block explorers and animated QR codes |
| `js/sound.js` | Plays a payment or a test message to the puck as sound (ggwave frames) |
| `js/update.js` | Checks the live page for a newer version and reloads when nothing is in progress |
| `js/keep.js`, `sw.js` | Keep a whole, checked copy of the page on the phone, so that it opens without internet |
| `js/wallet-ui.js` | Receive and Send on each card, the watch key, Verify it yourself, Why this is the safest wallet |
| `js/circle.js` | The circle: its screens, marbles, eyes and settings |
| `js/qr.js` | Every QR code on the screen: each square a whole number of the screen's own pixels |
| `js/circle-face.js` | His face: the eyes, eyebrows, eyelashes, nose and mouth, what he wears, the faces he makes, and the bar he stretches out into |
| `js/circle-many.js` | More than one wallet: Settings > Security > Add another wallet, and with two or more Wallets, where a tap opens one |
| `install-counter/` | What the install page (install.jonemo.com) tells the counter when an install has worked (the version and the kind of device, nothing else), and the counter itself |
| `js/circle-hidden.js` | The hidden wallet and the passphrase inside the circle |
| `js/circle-globe.js` | the color globe behind My colors, and the maths of its colors, which the device's build uses too |
| `js/circle-swap.js` | the swap tray under Developer: its rules, which the device has in main/swap.c, and its pages. Sample coins only |
| `js/circle-reset.js` | Settings > Security > Reset: the switch, the hold with its ring, and the countdown |
| `js/circle-copy.js` | Check your copy: three questions about the words or the text that were written down |
| `js/sound-in.js` | hears a seed phrase that another Jonemo plays; keeps and sends nothing |
| `js/circle-hear.js` | Receive by sound: its lock as a code, the wave, and what was heard |
| `js/qr-link.js`, `js/circle-link.js` | Developer > Face to face: two phones pass a sample picture to each other by QR codes, screen to screen |
| `js/circle-spin.js` | Spin a seed phrase: the wheel, what it gathers and the words that it makes |
| `js/circle-add.js` | Add to Home Screen in Settings: the browser's own question, or the steps |
| `js/circle-extras.js` | General > Developer: Game, Sing and iPod, as on the device |
| `js/click.js` | The one click: the iPod's wheel, the Game, Sing |
| `js/number-dials.js` | The dials for a number of many digits, one for each digit, on the shared carousel: the amount on Send |
| `js/circle-pages.js` | The pages to read inside the circle: Verify it, Offline copy |
| `js/circle-about.js` | About inside the circle: the version, when it was released, and the row that says why Jonemo is safe |
| `js/circle-sound.js` | The Sound test inside the circle |
| `js/story.js` | Makes the story that a new wallet comes from, and says what else can stand in its places |
| `js/circle-story.js` | Changing a word of the story inside the circle |
| `js/circle-wallet.js` | The open wallet inside the circle: addresses, keys, words and Send, on the wallet code in the files above |
| `js/libraries.js` | Gathers the outside libraries and hands them to the page code |
| `shared/amounts.js` | Where the amount on an address is looked up, for the page (`js/wallet.js`) and for Jonemo (`esp32/main/amounts.c`) |
| `shared/story.js` | The story's sentences and words, for the page and for Jonemo (`esp32/core/story.c`) |

The story lists only shape the stories the page suggests. They play
no part in turning a phrase into a seed, so editing them never changes the
seed of a phrase you already have.

## Outside libraries ("external")

Everything under `external/` is an exact, unmodified copy of files from the
published npm packages below, each in its own folder named with its version.

| Library | Version | Used for |
| --- | --- | --- |
| @noble/hashes | 1.4.0 | SHA-256, SHA-512, PBKDF2, HMAC, RIPEMD-160, Keccak |
| @noble/curves | 1.4.0 | secp256k1 keys |
| @scure/base | 1.1.7 | bech32 and base58check address formats |
| @scure/bip39 | 1.3.0 | BIP-39 seed words (with the English word list) |
| @scure/bip32 | 1.4.0 | BIP-32 key derivation |
| @scure/btc-signer | 1.3.2 | Bitcoin, Litecoin, Dogecoin and Dash payments |
| micro-packed | 0.6.3 | Used by @scure/btc-signer |
| @paulmillr/qr | 0.3.0 | QR codes: drawing, and reading with the camera |
| ggwave | 0.4.2 | Sound to the puck (from its GitHub tag; npm has no 0.4.2) |
| zxing-wasm (zxing-cpp) | 3.1.9 | Stronger QR reader for the camera scanners (built by GitHub Actions from Sec-ant/zxing-wasm commit 2c00298) |

- `external/HASHES.sha256` holds the SHA-256 of every outside file. Check them with
  `cd external && sha256sum -c HASHES.sha256`.
- `external/SOURCES.md` lists, for each library, its original GitHub repository,
  release tag and commit, its npm package, the npm provenance record that ties
  the release to that commit, the release's integrity hash, and the hash of
  each file.
- `external/VERIFY.md` gives step-by-step checks anyone can run, from the
  hash list back to the source code.

The five crypto libraries are the same versions the single-file page bundled.
The QR library replaced qrcode-generator 1.4.4: it comes from the same author
as the crypto libraries, has no dependencies, and can also read QR codes. The old page joined
them into one block of code, which could not be compared with the releases;
here every file can be.

## How the page loads

1. `shared/story.js` and `js/story.js`
2. `js/page.js`, which waits until the page has finished loading
3. `js/libraries.js` and `js/wallet.js`, modules. `js/wallet-ui.js` adds the wallet to the cards. The import map in `index.html` tells the
   browser which file in `external/` each library name means.

Every file comes from this folder; nothing is fetched from anywhere else. Once
the page is open it keeps working with the network off. It goes online only to
look up the amount on an address you are looking at, or to send a payment, and
then only to the block explorers listed in js/wallet.js. Because the libraries
load as modules, the page has to be opened from a web address (a server or a
hosted copy, or `python3 -m http.server` in this folder). Opened straight from
a file on disk, browsers refuse to load modules.
