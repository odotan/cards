# Change log: wallet.html (the wallet prototype)

wallet.html is a copy of the phone app (index.html) that is also a wallet. It has its own version (PAGE_VERSION in wallet.html, starting with w) and this change log. index.html stays as it is.

## w0.1.0 (2026-12-22)

The first wallet prototype, on the same single page as the phrase and the address cards.

- Every coin card has two new icons. Receive (top right) shows the address as a big QR code with a copy icon, and a Check balance button. Send (top left, next to the eye) sends from that card's address.
- Send asks one question first: sign on this device, or on an offline device.
  - On this device: type the address (or scan it) and the amount, pick a speed, check the payment worked out from the payment itself, then Sign and send. A red warning says this is for small amounts, because a phrase kept in notes, screenshots or the clipboard of an online phone is what thieves look for.
  - On an offline device: this device shows a watch key as a QR code, with three short steps. The online device pastes or scans the watch key into the phrase box, taps Send on the same card and shows the payment QR code. This device scans it, shows what it pays, signs it and shows the signed payment, which the online device sends.
- The phrase box now also reads a watch key (CARDS:VIEW1:...). It shows the address cards of Bitcoin, Ethereum, Dogecoin, Litecoin and Dash, with no mnemonic and no eye, and its Send makes the payment for the offline device to sign. It can never spend by itself.
- The page goes online only when you tap Check balance, or when a payment needs the address's coins, the fee and the sending. Nothing else leaves the page, and no key ever does.
- Change from a payment comes back to the same card's address, so the card keeps showing what is left.
- Sending works for Bitcoin, Ethereum, Dogecoin, Litecoin and Dash (mainnet). Other coins can receive; their Send says it isn't built yet. A pasted private key can't send yet.
- Under the cards, "Why this is the safest wallet" opens a short explanation: most cold wallets plug into online devices; here any reset phone or laptop becomes the offline signer, payments move as QR codes, and the device can be reset again after signing.
- js/wallet.js (shared with cards.html) can now send change to the receive chain when a page asks; cards.html works as before.
- js/wallet-ui.js and css/wallet-ui.css are new.
