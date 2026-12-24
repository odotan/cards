# The flow: puck and phone, step by step

Ofir's routine with an old phone from a drawer (wipe it, offline, type the 12 words, scan where to send, type
the amount, online, send, offline, wipe it again) is the model. Every screen on both devices says what to do
next and on which device: **On the puck** or **On the phone**.

## Two ways to use the puck

- **Use once** (the default): the seed is never saved. You type or generate it, it lives only in the puck's
  memory, and the last step wipes it. Turning the puck off wipes it too.
- **Keep on the puck**: the seed is kept in the puck's own flash (no SD card needed), and the puck starts with it ready. For people who keep
  the card somewhere safe.

The puck asks which one right after a seed is typed, heard or made. Use once is the button that is already
selected.

## First time, or Use once: a payment

| Step | On the puck | On the phone |
|---|---|---|
| 1 | Start: **Bring your seed**: Type your words, New seed, or Seed by sound | App: "Using a puck? On the puck, bring your seed." |
| 2 | Shows the fingerprint: "Check it matches your paper". Then **Use once** or **Keep on the puck** | |
| 3 | **Show the watch key**: one QR. "On the phone: scan it" | App: Scan watch key. It shows the balances and addresses. The app keeps the watch key, so later this step can be skipped with "The phone has it" |
| 4 | **Ready to sign**: "On the phone: make the payment" | App: Send: address (scan), amount, fee. Then "Play to the puck" |
| 5 | Listening with the lock code: "On the phone: scan the lock, then play" | App scans the lock QR, plays the payment up to 5 times, shows "play 2 of 5", stops by itself |
| 6 | Heard and checked: shows the payment. **Hold to sign** | App: "On the puck: check the payment and hold to sign" |
| 7 | Signed QR: "On the phone: scan this, then Send" | App scans the signed payment, shows it, Send |
| 8 | Use once: **Wipe the puck**, then "The puck is empty. You can turn it off". Keep on the puck: back to Ready to sign | App: "Sent. On the puck: wipe it" (Use once) |

## Keep on the puck: later payments

The puck starts at **Ready to sign** (step 4) with the seed from the card. Steps 4 to 7 as above. The watch key
and the addresses are in Settings and Home.

## Words on the screens

- A small label at the top of each step: "On the puck" or "On the phone" (where the next thing happens).
- One line saying the one thing to do, and one main button.
- The phone app's screens use the same two labels and the same step names.

## Formats between the two (unchanged)

- Watch key: CARDS:VIEW1:... as one QR (puck v0.0.16).
- Payment by sound: 0xC5 checked parts, the whole message's 4-byte SHA-256; locked with the lock QR
  (CARDS:KEY1) shown on the puck's listening screen (docs/SOUND.md).
- Signed payment: CARDS:SIGNED1:... as one QR, or CARDS:PART:... codes when longer.


From v0.0.18 nothing is written to the SD card unless the user taps Export to the SD card (docs/STORAGE.md).
