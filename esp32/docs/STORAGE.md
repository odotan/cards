# Where the seed lives (v0.0.18)

The backup is the 12 or 24 words written on paper. The puck never writes the seed anywhere unless the user
asks it to.

| Choice | Where | Survives a restart | Who starts it |
|---|---|---|---|
| **Use once** (the default) | Memory only | No: wiped at the end of the flow, or when the puck turns off | The user, after the words are typed, heard or made |
| **Keep on the puck** | The puck's own flash (NVS, namespace `seed`) | Yes, with or without an SD card | The user, on the fingerprint screen |
| **Export to the SD card** | `PUCK/SEED.TXT` on the card | Yes, on the card | The user, in Settings, after a warning |

- The puck no longer reads the SD card at start-up. A copy exported earlier is read only when the user taps
  **Load from the SD card** on Home. It then asks Use once or Keep on the puck like any other seed.
- **More than one wallet** (Settings > Security): up to six, each with a place of its own in the namespace `seed`
  (`w` and `p` for the first, as when there was only one, then `w1` and `p1` to `w5` and `p5`). A new one always
  goes to a place that is free, and is written before anything else changes, so none is ever written over.
- **Delete the open one** (Wallets) deletes the copy of the open wallet; the others are not touched. NVS only marks
  what it deletes, so the bytes of every deleted entry are then written over with zeros where they lie in the
  flash (`scrub()` in main/seedstore.c), and it reads them back to be sure. A copy on an SD card stays;
  **Reset** removes that.
- **Reset** (Settings > General) erases what is switched on, the device memory, the SD card or both. The device memory is
  the whole NVS partition, erased and written anew: every wallet, setting, palette and the Wi-Fi network. The card is
  formatted first, and if that fails nothing else is touched.

## The PIN code (big puck, from 1.1.537)

Off until the user sets one in Settings > Security > PIN code, or at the very first start. Without one nothing about a
kept seed is any different from before, and an update writes nothing to it.

- **What lies in the flash with a PIN on** (namespace `seed`): `s0` to `s5`, a safe for each kept wallet, always as long;
  `lock`, the one random key that opens them, locked itself by the PIN; and `tries`, the count of wrong ones and what is
  left of the wait. The way from the PIN to its key is scrypt with up to 2 MB, as many rounds as fill about 2 seconds on that
  device, then AES-256-GCM (core/pin.c). The open `w` and `p` are deleted and written over with zeros.
- **The order things are written in** (main/pinstore.c): the safes, then the lock, and only then do the open seeds go; the
  other way round when it is turned off. The power may go at any write: the next start finds all of it as it was or as it
  was to be. tests/pin cuts it at every single one.
- **What is in the memory**: with a PIN on the seed is there only for the one act that the PIN was typed for: signing, a
  private key, the backup, another wallet. In between only what is public stays (hd_shut and ed_shut, core), so
  addresses, the watch key and reading a transaction work. Once the screensaver has played for as long as Require PIN says,
  or the screen has been dark for so long where there is none, that goes too, and the PIN has to be typed before anything else. Where the screen never goes dark it is 5 minutes after the
  last touch.
- **Nothing is left over from before**: what was heard, typed, shown or worked out on the way is wiped when it was used, and once more
  at the lock (words_away in main/pin_ui.inc, main/forget.c, seed_forget in core). What the chip's own SD card driver read last is the
  one thing out of reach: a copy that was read from a card can stay in its buffer until the next thing is read.
- **Signed payments**: two hashes of 8 bytes for each with more than one coin, the last 128, in the settings (`signed`), so that the
  same payment with other amounts is seen (core/payment.c). Reset erases them.
- **Wrong ones**: 30 s, 30 s, 5 min, 10 min, 1 h, 4 h, 24 h, 5 days and 10 days to wait, and the tenth erases every kept
  wallet and the PIN. A try and its wait are written before the PIN is looked at, and the wait runs only while there is power,
  by the chip's own clock. The same wrong one twice in a row counts once.
- **How long it is**: six digits or more (core/pin.h PIN_LEAST). Up to 1.1.537 four were enough, and such a PIN goes on opening
  until it is changed. The lock says whether it is six, so that the sixth can be the last; of any other length it says nothing.
- **So a PIN needs a copy first**: three words of the paper are asked for, or a copy goes on an SD card, is read back, and the
  card has to come out. The same before another wallet is kept behind it.
- **Forgot PIN** is Reset with Erase device memory on, without the PIN. The SD card is left alone.
- **What it is good for**: it keeps out whoever picks Jonemo up. Someone who connects a computer copies the locked seed and
  tries every PIN there: six digits last minutes. Nothing is burned into the chip.

## How safe the copy inside the puck is

The flash chip is not encrypted in this development build. Without a PIN anyone who holds the puck and connects it by USB
can read the whole flash with esptool and find the words; with one they find the locked ones (above). Keep a puck with a kept
seed as safe as the paper, or use Use once.

The ESP32-S3 can fix this with **flash encryption** (AES-XTS, with a key that only the chip knows, burned
into its eFuses) together with **NVS encryption**. Then a USB read gives only scrambled bytes. The plan is
to turn both on in the final offline build, with **secure boot v2**, so that only signed software runs.
These are one-way eFuse settings: once burned, the puck takes only software signed with that key, and plain
USB flashing as now stops working. That is why they wait until the software is settled.

An SD card is plain FAT: anyone with the card can read `PUCK/SEED.TXT`. An SD card also moves its blocks
about inside, so a deleted file may still sit in its chips. Keep an exported card like the paper, or
destroy it when you no longer need it.

## Flashing by USB

From v0.0.19 the settings and a kept seed sit at 0xC10000, after both app slots. The release file covers
only 0x0 to the end of the app, so flashing it keeps them. A flasher's "erase the whole flash" option still
wipes them, as does a factory reset. Before v0.0.19 the settings area was at 0x9000, inside the range the
release file covers, so every USB flash wiped it.
