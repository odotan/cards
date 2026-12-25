# Puck 1.2 fresh start (Dec 25)

Ofir 04:27-04:35: make a flowchart of every screen, then build each screen the right way; the puck is rewritten
too; the fresh start is 1.2.1, with no dash builds. Nothing here is built until he approves the flowchart.

## Stays as it is (firmware core)
- Board drivers: display (ST77916), touch (CST816, one finger), SD card, headphone DAC, microphone.
- Signing and keys (trezor-crypto, core/keys.c, payment.c, coins.c), the poem generator (core/poem*.c, same
  output as the app), sound transport (ggwave, audio_rx), seed storage in NVS (seedstore), Wi-Fi software
  updates in the development build, the build scripts and the host renderer.
- tools/settings_data.mjs and tools/styles_data.mjs: the shared settings and looks with the app.

## No screen code carries over (Ofir 04:36: "I don't need anything to carry over")
- The 1.2 interface is written new from the approved map of screens (https://claude.ai/artifact/MBJe7uQDk6EmxdPLnLtR3H),
  with nothing from the 1.1 ui.c. Only the parts above stay, because they make the same words give the same
  wallet as the app and let the board run.
- The poem word lists were made again from the app's v1.1.391 lists (no word that splits into two words); one
  check gave the same seeds on both sides for 10 puck poems and 5 app poems.

## How 1.2 is built
- One screen table made from the approved flowchart: each screen's id, title, kind (marbles, list, picker,
  keyboard, QR, listen) and where each choice goes. The app and the puck read the same flowchart.
- One small file per kind of screen, all looks from styles_defaults.h, all defaults from settings_defaults.h.
- The host renderer draws every screen in the table, so each one gets a preview picture automatically.
- Version 1.2.1 and on, the same counter as the app, no dash.
