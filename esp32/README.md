# Puck: the offline signer for Phrase to seed

This is the `esp32/` folder of the ODOTAN/cards repo, beside the app it signs for. Every path below is
from this folder. The puck has its own version line (v0.0.1 onwards) and its own CHANGELOG.md here,
separate from the app's version.

Firmware that turns a round ESP32-S3 touch screen (Guition JC3636W518, 1.8 inch, 360 x 360) into the
offline device of the Phrase to seed wallet.

- **The seed is used once by default.** After you type, hear or make the words, the puck keeps them only in
  memory and wipes them at the end. You can pick Keep on the puck (its own flash) or, in Settings, Export to
  the SD card. Nothing is written anywhere unless you ask (docs/STORAGE.md).
  The words written by hand or printed on paper stay the real backup.
- **Payment in by sound, locked.** The puck shows a new lock (a key, as a QR code); the phone scans it and
  plays the payment encrypted with it, so nobody nearby can read it. Nothing is typed.
- **Check, then sign.** The puck shows who gets what, the network fee and the change, worked out from the
  payment and the seed on the puck itself. A long press on Hold to sign signs it.
- **Signed payment out as a QR code.** The phone scans it and sends it. Only a long payment is split into
  a few codes, shown in turn.
- **Watch key as a QR code,** for the phone's phrase box, so the phone can see balances and make payments
  but never spend.
- **Never online.** The offline build has no Wi-Fi or Bluetooth code at all. While we develop, the
  development build joins your Wi-Fi, if you tell it one, for new software (`main/newer.c`) and for the amounts on the
  addresses page (`main/amounts.c`, from the same sites as the web app: `shared/amounts.js`). Only public addresses are sent.

Coins: Bitcoin (native segwit), Ethereum, Dogecoin, Litecoin, Dash, Solana, XRP (to one address, with its destination tag), Tron, and the networks like Ethereum in `shared/amounts.js` (Base, Arbitrum, Optimism, Polygon, BNB Chain, Avalanche, Linea, zkSync), USDC and USDT on those that their issuers name (Solana and Tron too), and USDT on Base and Linea, where it is the copy of each one's own bridge and is marked as bridged, with the same paths as the app.
The puck makes byte-for-byte the same signed payment as the app does from the same seed (see Tests).

## Install it from the browser

You need a computer with Chrome or Edge, and a USB-C data cable.
This replaces the AIDA64 screen software the board came with. To go back to it, flash the seller's own
file from their zip (`9-Burn/Burn files/JC3636W518_2.0firmware.bin`) the same way, at `0x0`.

**Easiest: the puck's own update page.** Open https://jonemo.com/esp32/flash/ in Chrome or Edge on a
computer, plug the puck in with its USB-C cable, and click **Connect the puck**, then **Put the newest on the puck**.
The page reads the newest version from `release/latest.json`, checks the file's SHA-256 before writing anything, and
keeps the puck's settings and a kept seed. Turn on **Update by itself** and, while the page stays open, every new
version goes on the puck as soon as it is out. The page uses Espressif's esptool-js 0.7.1, copied unchanged into
`flash/` (see `external/SOURCES.md`). Or by hand, as below:


1. Download `puck-v0.0.24.bin` from `release/` and check its SHA-256 against the `.sha256` file
   beside it. The one file runs on both of the seller's board versions.
2. Open Espressif's own browser flasher, https://espressif.github.io/esptool-js/ (open source,
   github.com/espressif/esptool-js).
3. Plug the puck in. Click **Connect** and pick the port named USB JTAG/serial debug unit.
   If no port shows, unplug, hold the BOOT button, plug in again, then let go.
4. Set **Flash Address** to `0x0`, choose the file, click **Program**.
5. When it says done, unplug and plug in again.

If flashing stops with "serial data stream stopped", choose the 115200 baud rate and try again.

## First start: set up by sight

The seller made two board versions with different screen settings and microphones, so the puck asks once.

1. **Screen:** the two screen settings take turns, each with a ring counting down from 10. When the screen
   looks right, tap the round **Tap here** button. If it looks wrong or black, wait: it switches by itself.
2. **Microphone:** speak and watch the waveform. Tap **1** or **2** to try each microphone, then tap
   **This one hears me** on the one whose waveform moves.

Both choices are saved. To set up again, hold the BOOT button for 3 seconds at any time; it works with a
black screen too.

## The two programs of the small puck

The small puck (ESP32-2424S012, ESP32-C3) has 4 MB of flash, too little for two whole versions beside each other. So it holds the main
program and, before it, a small one that only updates (`partitions.4mb.csv`, `updater/`, both built from `main/`). The main one has no Wi-Fi
in it. For anything that needs it, it notes what is wanted in the settings and restarts into the updater (`main/newer_away.c`); the updater
does it, writes the new main program over the old one (`main/newer.c`), and restarts back. "upd_dirty" is noted before the first byte is
written and taken back once all of it is there and checked. Until then the updater is the one that starts, so a power cut at any moment ends
in the updater, which goes on by itself. Only versions signed with our key are taken, and the kept seed is never read there. The file for the
cable holds both programs; it ends before the settings and the seed.

## Update software over Wi-Fi (development build)

The development build ("dev" and a Wi-Fi sign next to the version on Home) can take new versions without
the cable. Flash it once by USB, then:

1. Download the new `puck-v….bin` to the phone first: while it is on the puck's Wi-Fi, the phone has no internet.
2. On the puck, open **Update software** on Home. Scan the first QR code to join the puck's Wi-Fi
   (name and password are shown under it).
3. Scan the second QR code to open the puck's page, http://192.168.4.1, and tap **Update software**.
4. Choose the file and tap **Update**. A ring on the puck fills as it arrives; then the puck restarts into it.

The puck checks the file is a puck version and checks the whole image before switching, and goes back to
the old version if the new one doesn't start. Wi-Fi is on only while Update software is open, and the
puck never joins any other network. The page at http://192.168.4.1 also shows what the puck runs.

The final offline signer is built with `sdkconfig.offline`, which leaves out Wi-Fi and the web page entirely.

## Home and the click wheel

Slide a finger round the edge of the screen to move through the choices, and tap the middle to open one.
**Sound test** listens to the phone's test sound (or a payment sound, without signing it) and shows the
text as it arrives (Hebrew too), then its size, the number of parts and how long it took, once checked.

**Click wheel** is an experiment after the iPod's menus: slide to move (faster spins move further), tap the
middle to choose, tap MENU at the top to go back. With headphones in the jack you hear a click at each step;
the board has no speaker.

## The SD card

Optional, FAT32, up to 32 GB. The puck writes to it only when you tap Export to the SD card in Settings,
and reads it only when you tap Load from the SD card on Home. Seeds come in by:
- **New seed** on the puck: it makes the words from the chip's hardware noise and shows them four at a time
  to write on paper.
- **Type 12 to 24 words**, or **Receive by sound**: the app plays the seed. Sound carries the seed through the
  air, so only in a quiet room with nobody else around.

An exported card holds the words as plain text, as does a kept seed in the puck's flash without a PIN code
(docs/STORAGE.md).

## Sign a payment

1. On the online phone, with the watch key in the phrase box: Send, then make the payment.
2. On the puck: Sign a payment. On the phone: Play to the puck (see app-proposal/; not in the app yet).
3. The ring fills as parts arrive. Check what the puck shows, then hold Hold to sign.
4. On the phone: Next: scan the signed payment, point the camera at the puck, then Send to the network.

## Build it yourself

```sh
# ESP-IDF v5.4.2, as Espressif describes (github.com/espressif/esp-idf)
cd esp32
./tools/fetch-lvgl.sh               # fetches LVGL v9.2.2 and checks every file's SHA-256
idf.py set-target esp32s3
idf.py build                        # development build (Wi-Fi updates), both board versions
idf.py -B build-offline -D SDKCONFIG=build-offline/sdkconfig -D SDKCONFIG_DEFAULTS="sdkconfig.defaults;sdkconfig.offline" build   # offline build, no Wi-Fi
python -m esptool --chip esp32s3 merge_bin -o puck-v0.0.24.bin @build/flash_args   # one file for the browser flasher, at 0x0
```

## Tests

`tests/host` builds the wallet core on a computer:
- `test-against-app.mjs` signs the same payments with the app's `js/wallet.js` and with the puck's core, for
  every coin, 12 and 24 words, with and without a passphrase, and checks they are byte-for-byte the same,
  along with the watch key, addresses, fees, payees, refusals and the QR parts (86 checks).
- `sound_loop` plays the payment the way a phone would and hears it the way the puck does, with noise.

## Where things are

| Folder | What |
|---|---|
| `main/` | board pins (`board.h`), screen, touch, SD card, microphone, the round screens |
| `core/` | the wallet: keys, payments, signing, QR parts, sound frames (plain C, also built on a computer) |
| `components/` | trezor-crypto and ggwave, copied unchanged (`external/SOURCES.md`) |
| `app-proposal/` | the one change the app needs: play the payment as sound |
| `docs/SOUND.md` | how payments travel by sound |
| `docs/SELLER-ZIP.md` | what is in the seller's JC3636W518 zip and what the puck uses from it |
| `release/` | the list of all versions (`versions.json`), their sums and the newest signatures. The files themselves are this repository's releases; the branch `device-files` has the newest ones, where a device and the install page look |

## Not tried on the real board yet

Everything here was built and tested on a computer, not on the puck. Still to see on the board:
the screen and its colors, touch, the SD card, the microphone setup, the click in headphones,
how well it hears a real phone speaker, and how fast the QR codes scan.

## Next steps

- Encrypt the seed on the SD card with a PIN, so a lost card doesn't give the wallet away.
- The app's Play to the puck button (app-proposal/).
- Reproducible builds, so anyone can check the release file matches the source.
