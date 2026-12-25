# Puck screens, as built in v1.1.343-9 (for the flowchart, Dec 25)

Marble menus have a Back marble at the bottom, double tap on empty space goes Back, and every screen opens in the
tapped marble's colour.

## First start
- Splash: marbles pour in and become the home marbles.
- Setup: screen turn (Rotation) and microphone level, once (screen_setup, screen_mic_setup).

## Home (eyes logo at the top, base blue)
- With no seed: Create a wallet, I have a wallet, Settings.
- With a seed: Sign a payment, Watch key, Addresses, Wipe the puck (only for a seed that isn't kept), Settings.
- A swipe right goes to Settings.

## Create a wallet ("Where should the seed be made?")
- On this puck ("How should it be made? You write it on paper"):
  - Any text: Make me a poem (puck poem generator, same output as the app), or Type my own (free text keyboard). Gives a 12-word seed, the same as the app.
  - Spin a seed: swipe anywhere to spin 32 numbers, with momentum.
  - Mnemonic phrase: new BIP-39 words from the puck's own randomness.
- On my phone ("Make it in the app, write it down, then bring it here"): Seed by sound, Type the words.

## I have a wallet ("Bring its seed from your paper")
- Type my text, Type my words (count 12/24, then words), Seed by sound, Load from SD (only on the user's tap), Back.

## After a seed is made or brought
- Words screen (screen_words), poem screen with word editing (screen_poem), a check of the written words, then
  "Keep on the puck" (internal NVS) or "Forget on restart".

## Typing (puck-only input)
- Letter ring in a quarter arc round the edge, and A-B-C word columns that snap; both kept (Ofir 09:45).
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
- Display: Brightness, Rotation (dial), Letters (Aa or AA on marbles), Flat look, Frame rate.
- Interaction: Inertia 1-5, Gravity 1-5.
- Screensaver: Fall asleep, Dim, Go dark, With a code (tap to step the time), Sleep sounds (Off/On and five kinds,
  9 s preview, headphones only).
- Colors: Palettes (Pastels, Nord, Catppuccin, Solarized, Dracula), Make one, My colors.
- Sound: Microphone, Sound test, Set up again.
- Security: Kept on the puck (shows the state), Export to the SD card (only on the user's tap), Delete the seed,
  Erase the SD card, Forget on restart on/off, Factory reset (Keep the seed / Delete the seed / Delete seed and card).
- Extras: Word list practice, Game, Sing (microphone pitch game), iPod (click wheel), About (version).
- Update software (development build only, over Wi-Fi).

## Always on the puck, outside the menus
- Eyes that follow the finger and fall asleep after Fall asleep; sleep sounds in headphones once asleep.
- Screensaver: the marbles float slowly with no gravity; then dim, then dark.
- Version label at the bottom of every screen.
- Touch is one finger only (no pinch), no camera, no speaker (headphone jack only), SD card slot.

## Stays as it is (firmware core)
- Signing (trezor-crypto), sound transport (ggwave), NVS settings and seed layout, Wi-Fi updates in the
  development build only.
