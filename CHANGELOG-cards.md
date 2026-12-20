# Cards (cards.html) change log

One entry per version. The version is written in one place only: CARDS_VERSION in cards.html.

## v0.1.2 (2026-12-19)
- Online phone: when the balance lookups can't reach the internet, one plain note says so (in the preview: open the page on GitHub Pages to check balances) and each coin says "no network", in place of "couldn't check: Failed to fetch" five times. It no longer retries when there is no network, so the note shows at once. Each coin still shows its first address, to receive with.

## v0.1.1 (2026-12-19)
- The view-only key is always one QR code (before, it split into a looping series because it is about 670 characters).
- A copy icon beside the view-only key copies it as text.

## v0.1.0 (2026-12-19)
First version, from a blank file.
- The first screen asks which phone this is: Offline signer or Online phone. The page remembers the choice; "switch" at the top changes it.
- Offline signer: the generator, in the same look as index.html. Generate poem, the poem box, the BIP39 mnemonic with its word count, and a row of address cards for Bitcoin, Ethereum, Dogecoin, Litecoin and Dash. The poem and the 12 words come from the same generator code as index.html, so the same poem gives the same words and addresses.
- Show view-only key: one QR code with an account public key for each of the five coins. It shows every address and balance, and it can never spend.
- Sign a payment: scans the payment from the online phone, shows who gets what, the change back to you and the fee, worked out on this phone from the payment itself, and refuses a payment whose coins aren't from this seed. Then it shows the signed payment as a QR code.
- Online phone: scans the view-only key once and keeps it. For each coin it checks the addresses in order until five unused ones in a row, and shows the used ones and the next free one as cards with their balances.
- Send: address (typed or scanned), amount or All, and a speed. It makes the unsigned payment as a QR code (Bitcoin uses PSBT, the standard format), scans the signed one back, checks it is the same payment, and sends it to the network with a link to the block explorer.
- Long payments show as a looping series of QR codes; the scanner joins the parts.
- Balances and sending: mempool.space (Bitcoin), litecoinspace.org (Litecoin), BlockCypher (Dogecoin, Dash), publicnode.com (Ethereum). Only the online phone uses the internet.
- New outside libraries: @scure/btc-signer 1.3.2 and micro-packed 0.6.3, checked against npm and their GitHub tags (see external/SOURCES.md).
- Sample check: known test seed addresses match for all five coins; signing checked for Bitcoin, Dogecoin and Ethereum.
