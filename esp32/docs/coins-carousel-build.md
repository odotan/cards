# An open coin: two carousels and the address (preview version 17, Dec 26)

Not built in the puck or the web app yet. Settled by Ofir (04:15): the circle above replaces the drawer. 04:17: "and i like the carousel". The page is docs/coins-circle-above-preview.html. Lengths are parts of the circle's radius (180 px on the puck).

## The carousels
Both are the one carousel of shared/styles.js `carousel` (web: js/carousel.js, puck: main/carousel.c). Nothing is changed in it: the page's numbers came out the same as the app's, dot for dot, at the same circle size.
- Coins: middle at y -.82, items are the logos of the coins in the main circle, in their order, `pic` .18 high. The middle one is the open coin.
- Addresses: middle at y .611, items are the numbers 1 to 10.
- Color: the open coin's address ink. Between two coins the page color and the ink mix by how far it has turned.
- Turning coins: the logo, code, address and numbers move together. Each coin keeps the address it was left on. Coins that were taken out aren't in it. One coin stands still.
- Pages between two coins stand 1.5 apart sideways, between two addresses 1.15.
- Touch: as the carousel has it, 80 of 195 to each side and 30 of 195 up and down. A drag that starts there turns only the carousel. Up or down anywhere else on the page moves the address.

## The code
Lower edge at y .179. Each square is a whole number of pixels. Up to 42 letters error level M, longer ones L, so the squares stay big.

## The address
- Two even lines for every coin (Ofir 2026-12-26 04:16: "lets put the address on two lines"). Three only past 84 letters; no coin here needs that.
- Middle at y .367, lines .105 apart, .055 free to each side at the lowest line, letters at most .085 high. The first line takes the odd letter.
- On the puck: 15.3 px for every coin, Kaspa (67 letters) 14.7 px.
