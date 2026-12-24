# The app side of the puck (proposed, not made)

What the Phrase to seed app needs for the puck:

1. **Payments to the puck by sound: one change.** In `js/wallet-ui.js`, `showUnsigned()` (the online
   phone's "Payment to sign" sheet) gets a second button under the QR code, "Play to the puck", that calls
   `playToPuck(built.text)` from `sound.js` here and shows "Part n of m" while it plays, with a Stop button.
   It plays in a loop until stopped, so a part the puck missed comes round again. The existing QR code stays
   for a phone used as the offline device. One new outside file: ggwave.js from ggwave-v0.4.2 (see sound.js).
2. **Signed payments back from the puck: no change.** The puck shows `CARDS:TX1:...` as QR codes, cut into
   `CARDS:PART:...` pieces of 140 characters. The app's existing "Next: scan the signed payment" scanner
   and its `partJoiner` already read and join them (checked in the puck's tests/host).
3. **Watch key from the puck: no change.** The puck shows `CARDS:VIEW1:...` the same way; the scan icon in
   the phrase box reads it. It is exactly the watch key the app makes from the same seed (checked).
4. Optional: "Send seed to a new puck" in the app, making `CARDS:SEED1:BIP39:<base32 of the words>` and
   playing it with the same function. I suggest leaving this out and making the seed on the puck instead,
   since sound carries the seed through the air.
