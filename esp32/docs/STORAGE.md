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

## How safe the copy inside the puck is

The flash chip is not encrypted in this development build. Anyone who holds the puck and connects it by USB
can read the whole flash with esptool and find the words. Keep a puck with a kept seed as safe as the paper,
or use Use once.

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
