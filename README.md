# Natural language to BIP39 seed phrase

Turns a sentence you can remember into a BIP-39 seed phrase, with addresses,
QR codes and wallet sheets. This folder is the same page as v1.0.76, split into
separate files. The same phrase gives the same seed as before.

## Files written for this project ("created by me")

| Path | What it holds |
| --- | --- |
| `index.html` | The main file: page layout, and the list of files it loads |
| `css/style.css` | Colours, layout, sheets and print rules |
| `js/page.js` | The page code: phrase to seed, sentence generator, word editing, addresses, sheets |
| `js/libraries.js` | Gathers the outside libraries and hands them to the page code |
| `dictionaries/adjectives.js` | Adjective lists, general and per kind (people, animals, places, objects) |
| `dictionaries/nouns.js` | People, animals, objects, clothes, quantities, poses |
| `dictionaries/places-and-times.js` | Places, light, times of day, place words |
| `dictionaries/story.js` | Names, joiners, verbs, reasons, relatives, reactions, plans, events, pets |
| `dictionaries/endings.js` | Sentence endings (the outro frame and older closers) |
| `dictionaries/grammar.js` | Irregular plurals, singular nouns ending in s |

The dictionaries only shape the random sentences the page suggests. They play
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
| @paulmillr/qr | 0.3.0 | QR codes: drawing now, reading (camera) ready for later |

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

1. the six dictionary files
2. `js/page.js`, which waits until the page has finished loading
3. `js/libraries.js`, a module. The import map in `index.html` tells the
   browser which file in `external/` each library name means.

Every file comes from this folder; nothing is fetched from anywhere else. Once
the page is open it keeps working with the network off. Because the libraries
load as modules, the page has to be opened from a web address (a server or a
hosted copy). Opened straight from a file on disk, browsers refuse to load
modules. A downloadable single-file version can come later.
