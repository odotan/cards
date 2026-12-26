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

## Words (Ofir 2026-12-26 04:33 to 04:36)
- The circle above and its arc are called "More coins" (04:36: "where it says add coins, it should change to more coins"; it replaces Add coins everywhere).
- More coins screen: one line, "Tap a coin to add it", at y -.7, .085 high, semibold. No title, no second line (04:35: "remove all that and just say tap a coin to add it").
- More coins screen with no coins left: "You’ve added / all the coins" on two lines in the middle, y -.065 and .065, .1 high. Nothing else.
- Arc while a coin is held: "Drop to remove" on the main screen, "Drop to add" on the More coins screen.
- Main screen with no coins: "Tap More coins / to add some". Never "put back".

## Back by itself (Ofir 2026-12-26 04:37: "when you added the last coin, it shows you a message... and then swipe you back")
- As soon as the last coin starts to leave More coins, "You’ve added / all the coins" takes the place of "Tap a coin to add it". 1.4 seconds later, once that coin has landed, the screen goes back the way it came, with the same slide as a tap on the bottom arc.
- It goes to the screen you came from, the coins screen. The same when you open More coins with nothing in it (our own pick, so that the rule is one).
- It waits while a finger holds a coin. A tap on the arc before that goes back at once.
- Code: `READ` and the first line of `tick()` in docs/coins-circle-above-preview.html. Motion: docs/more-coins-back-v25.gif.
