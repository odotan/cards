# Puck screens, as built in v1.1.343-9 (for the flowchart, Dec 25)

Marble menus have a Back marble at the bottom, double tap on empty space goes Back, and every screen opens in the
tapped marble's colour.

## First start
- Splash: marbles pour in and become the home marbles.
- Setup: screen turn (Rotation) and microphone level, once (screen_setup, screen_mic_setup).

## Home (eyes logo at the top, base blue)
- With no seed: Create a seed phrase, I have a seed phrase, Settings.
- With a seed: Sign a payment, Watch key, Addresses, Wipe the puck (only for a seed that isn't kept), Settings.
- A swipe right goes to Settings.

## Create a seed phrase
- On this puck:
  - Any text: Generate a poem or story (core/story.c and core/poem.c, as the app's), or Enter my own (keyboard or speech). Gives a 12-word seed, the same as the app.
  - Spin a seed: swipe to throw a wheel of 64 numbers, 22 spins for 12 words, 43 for 24.
  - Mnemonic phrase: new BIP-39 words from the puck's own randomness.
- On my phone ("Make it in the app, write it down, then bring it here"): Receive by sound, Type the words.

## I have a seed phrase ("Bring its seed from your paper")
- Type my own text, Type 12 to 24 words (count 12/24, then words), Receive by sound, Load from SD (only on the user's tap), Back.

## After a seed is made or brought
- Words screen (screen_words), story screen with word editing (screen_story), a check of the written words, then
  "Keep on the puck" (internal NVS) or "Forget seed on restart".

## Typing (puck-only input)
- One keyboard for everything that is typed (main/keyboard.c), and A-B-C word columns that snap.
- Word list practice uses the same input.

## Sign a payment (puck-only)
- Listen: unsigned transaction in over sound (ggwave), with a progress ring and "Part N of M".
- Show the payment to check (coin, amount, address), then confirm.
- Signed transaction out as a QR in base blue on base light, one QR, two at most; the screen waits longer
  before sleeping while a code shows (With a code).

## Watch key and Addresses
- Watch key: the public key as a QR for the app's watch-only wallet.
- Addresses: a marble per coin in its own colours, Add coins (the coins not here: tap some, then Add), then one address as a QR.

## Settings
The menu is written once, in shared/menu.js, for the web app and Jonemo alike.

- General: About (version, memory, storage, and frame times while Frame rate is on), Software update, Reset.
- Security (with a wallet open on the web): PIN code and, with one on, Number grid (the device only), Backup, Add another wallet, Forget seed on restart.
- Face: Show avatar, Show tips, what he wears, Create another avatar.
- Screen: Colors, Brightness (Dim, Screen off, QR off), Rotation, Flat look, Invert colors, Mirror.
- Extras: Swap tray, Voice recorder, Line stories, Game, Music, Clock, Word list, Sing, Sound, Advanced (Capitals,
  Frame rate, Simulator, Keyboard).
- Over every page: a swipe down from the top brings the brightness, with the sign for Wi-Fi beside it, and a second one the rest of Settings.

**Reset**: two switches, Erase device memory and Erase SD card, both off each time the page is opened, and one button.
Then what goes, and Hold for 5 sec: the ring fills under the finger, and empties if it lifts too early. A full ring starts
"Resetting in 5" with Cancel, and nothing is erased before it reaches 0. The card goes first; if that fails, the memory
stays. After the memory Jonemo starts again as new.

## Always on the puck, outside the menus
- Eyes that follow the finger. The light goes down after the time at Dim (Settings > Display > Backlight); ten seconds before that he falls asleep and his show plays; after the time at Off the screen is dark.
- Version label at the bottom of every screen.
- Touch is one finger only (no pinch), no camera, no speaker (headphone jack only), SD card slot.

## Stays as it is (firmware core)
- Signing (trezor-crypto), sound transport (ggwave), NVS settings and seed layout, Wi-Fi updates in the
  development build only.
