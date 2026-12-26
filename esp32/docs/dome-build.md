# The dome: numbers for the build (version 3, 2026-12-26 03:15)

Replaces version 2, whose black-and-white shading looked hollow on light screens (Ofir 03:05). Preview: docs/dome-preview.html.
Copy its functions: `curve()`, `tone()`, `cover()` and `under()` (puck glass), `ball()` (marbles and coins, both), `sheet()` and `lay()` (web glass). All numbers are in its `DOME`.

- **Start values, Ofir's latest (2026-12-26 04:31): Dome 3x, Coin edge 10%, Screen edge 7.5%, Arc edge 5% (section 1f).** They replace every other start value in this file (2x, Thin, Medium, 5%, 6.25%, 12.5%). All edges are in percent of the width of their own circle, 1 to 25, in steps of 0.25, see 1e.

| Start value | from | shine | width |
|---|---|---|---|
| Screen edge 7.5% | 0.850 | 0.9333 | 0.0292 |
| Coin edge 10% | 0.800 | 0.920 | 0.040 |
| Arc edge 5% (of the arc's own circle) | 0.900 | 0.9556 | 0.0194 |

- Setting: Off, 1x, 2x, 3x, starts on 3x. It goes for the glass, all marbles and the coins together. Flat look on = no dome anywhere. Off = today's look, today's soft shade on marbles included; 1x to 3x replace that shade.

## 1. The curve: which way the surface turns (one number, -1 to 1)
- Lengths are parts of the radius. Light from (-0.6, -0.8). face = 1 toward the light, -1 away from it.
- u = 0.97 (r - from) / (1 - from); round = (1 - sqrt(1 - u^2)) / (1 - sqrt(1 - 0.97^2)).
- curve = shine ring exp(-((r - shine) / width)^2) x max(0, face)^5 x min(1, 4u), minus round x (1 - face) / 2.
- So the side toward the light is never darkened. That dark band at the upper left is what made light screens look hollow.
- Glass: from 0.82, shine 0.92, width 0.035. Marbles and coins, any size: from 0.50, shine 0.80, width 0.10.
- Strength: x 1/3, 2/3, 1.

## 1b. The coins' own edge (Ofir 2026-12-26 03:39 and 03:43: "I like medium"; replaces the coins' part of the line above)
- A second setting, Edge: Thin, Medium, Thick, starts on Medium. How wide a coin's rounded edge is, apart from the Dome strength. Coins only: the glass and all other marbles keep the numbers above.
- w = twice the edge's share of the coin's width. from = 1 - w, shine = 1 - 0.4 w, width = 0.2 w. In parts of the coin's radius:

| Edge | share of the width | from | shine | width |
|---|---|---|---|---|
| Thin | 1/20 | 0.90 | 0.96 | 0.02 |
| Medium | 1/10 | 0.80 | 0.92 | 0.04 |
| Thick | 1/4 | 0.50 | 0.80 | 0.10 |

- Thin and Medium edges are only a few pixels on a small coin (radius 22: 2 and 4). Work the curve out at 3 by 3 spots inside each pixel and take their average, or the shine breaks into dots. Make each picture at the size it is drawn, not scaled from one of radius 128.
- Preview and code: docs/coins-circle-above-preview.html, `RIMS`, `rounded()` and `soft()`.

## 1c. The screen's own edge (Ofir 2026-12-26 03:44)
- Screen edge: Thin, Medium, Thick. Starts on Thin (Ofir 03:50: "for the screen edge, I like it thin"); Medium is the glass as it was in version 3. Apart from Coin edge and from the Dome strength. It goes for every circle that is a screen, and for one sliding in. Same rule as the coins, with the glass's own places: with k = 2 x share / 0.18, from = 1 - 2 x share, shine = 1 - 0.08 k, width = 0.035 k.

| Screen edge | share of the width | from | shine | width |
|---|---|---|---|---|
| Thin | 1/20 | 0.900 | 0.956 | 0.019 |
| Medium | 0.09 | 0.820 | 0.920 | 0.035 |
| Thick | 1/6 | 0.667 | 0.852 | 0.065 |

- At Thick the shading would reach the corners of an address code (0.73 of the radius). The preview fades it out in a soft band 0.05 wide around the code, so no pixel of the code or of the ground between its squares changes, at any strength. The puck needs the same: leave the code's square, and 0.01 round it, unshaded.
- Thick touches about 56% of the glass, Medium 33% of the circle, so the puck's time for a whole screen goes up in step. Not timed.
- Worst contrast of a name at Thick: 5.2 to 7 at 2x, 4.2 to 6 at 3x. Address letters 4.5 or more on every coin.
- Code: `RINGS`, and the first lines of `page()`.

## 1d. An arc reaches the very rim (Ofir 2026-12-26 03:46: "an arc area button should always reach all the way to the end, because it extends beyond the end of the screen")
- No ring of the screen's color between an arc and the rim: today's 3 px line round the circle (edge_px) goes away, at rest, while arcs push in and during a move. The rim is shaded in the tones of whatever is there, so in the arc's own where an arc is.
- Web: draw everything a little past the rim (1.02), then cut the whole picture to the circle once (`screen()`). Cutting each circle on its own leaves a hair of the color under it.
- A name stands in the middle of what shows: (0.7333 + 1) / 2 of the radius from the middle.

## 1e. Edges in percent (Ofir 2026-12-26 03:51: "give it to me as a proportion... that I can slide it")
- p = 1 to 25, in steps of 0.25, so that 6.25 and 12.5 are held exactly (keep it as a whole number of quarters, 25 and 50, not as a rounded percent): how far in from the rim the curve starts, in percent of the circle's whole width. Same measure for coins and screen. w = p / 50, in parts of the radius.
- Coins: from = 1 - w, shine = 1 - 0.4 w, width = 0.2 w. Screen: from = 1 - w, shine = 1 - 0.444 w, width = 0.194 w. No steps in between to jump over: every p is a straight line from the last.
- Thin, Medium, Thick were 5, 10, 25 for coins and 5, 9, 17 for the screen.
- Fast way: the shine and the shade depend only on the distance from the middle. Work both out once for each distance (4,096 of them), averaged over the width of one pixel, then a pixel is lit[r] x max(0, face)^5 - dim[r] x (1 - face). Which pixels are lit, and how much, is the same for every color: keep that list and only mix the color. `ramps()`, `shape()` and `pic()` in the preview.
- On an address screen the shading is softly kept off the code: none up to 0.45 of the radius from the code's middle, full 0.2 further out. Checked at 1, 5 and 25%, 2x and 3x: not one pixel of the code changes. This replaces the soft band in 1c.

## 1f. Arcs are rounded on both sides (Ofir 2026-12-26 04:19: an arc button "is also a thick domed coin, except the edges are... actually inside"; 04:31, of Outside, Inside and Both: "Both")
- An arc is the part of a neighbor circle that shows: radius 1.39, its middle 2.1233 from the screen's middle. It keeps the screen's shading at the rim as it is, and gets its own rounded edge as well, on the side inside the screen.
- Own edge: the same `curve()` with the glass's places, but measured from the neighbor's own middle and in parts of its own radius: distance / 1.39. Arc edge starts at 5% of its own width (Ofir 04:31), so from = .9, shine = .9556, width = .0194 (section 1e with p = 5). Same light from the upper left, same strength as the Dome setting, same two tones of the arc's own color. Off with Dome off or Flat look.
- Order: the arc's color, the screen's shading, then the own edge over it, cut exactly to the arc's circle. Then the name.
- It goes for every arc on every screen: top, bottom, left and right.
- When a neighbor slides in and becomes the screen, its own edge fades with its radius, k = (r - 1) / .39 from 1 down to 0, so that nothing is shaded twice.
- Code: `lid()` and `apart()` in docs/coins-circle-above-preview.html (version 21). Picture: docs/arcs-rounded-inside-v20.png, the right column.

## 2. The color rule: two tones for any color, both its own
- In OKLab. Light tone: lightness + 0.17, never above 0.985. Deep tone: lightness - (0.06 + 0.24 x its lightness), and half of what the light tone could not reach comes off as well.
- The deep tone keeps its color: chroma x (1 + 0.35 L), at least 0.07 or five times its own on light colors, leaning toward its strongest part (power 0.7). Exact code in `tone()`.
- A point's color = mix(own color, light tone if curve > 0 or deep tone if curve < 0, |curve| x strength).
- No black over colors and no plain white. A coin that is officially white or black stays so in its middle.
- Compared on light screens: light all round the rim looks like a glow, not a dome, and vanishes on near-white coin screens. Light toward the light and deep away from it looks round on all.

## 3. Puck, the glass (display.c, on each strip as now)
- Map: one byte a pixel, top bit = toward the light, low 7 bits = 0 to 32 of 32. 129,600 bytes, made again when the strength changes. Dots as before.
- Two tables, light and deep tone of each of the 65,536 colors: 262,144 bytes. Make them in the build and keep them in flash, or copy to PSRAM at start. Every pixel is shaded in the color under it, so arc, marbles and a circle sliding in are each right with nothing else to do.
- A pixel: v = c x (32 - n) + tone x n + dots, all three colors at once: one lookup, two multiplies. Colors repeat, so keep the last color and its tone at hand.
- 25% of the glass is touched (24,998 pixels). Estimate at 25 to 30 ticks: about 3 ms when the whole screen changes, about 1 ms or less when a few marbles move. Not timed on the board.
- ANY_ANGLE: in send_turned(), never in the kept frame. Full-screen codes: no dome.

## 4. Puck, marbles and coins: one ready picture for each size, color and strength
- RGB565A8, made from the curve and the two tones with the 8 by 8 dots, 3 x (2r)^2 bytes: radius 26: 8 KB, 37: 16 KB, 43: 22 KB, 56: 38 KB, 75: 68 KB. Settings about 140 KB, all 16 coins about 130 KB (twice that with inverses), in PSRAM.
- Make them before the screen opens: about 4 ms for radius 75, 8 ms for all of Settings or all 16 coins (estimate, 40 ticks a pixel). Coins: make the inverse only when tapped.
- Drawing one is a plain picture copy in place of today's fade with a round edge, so a moving marble costs about the same as today.
- Work the curve out once at radius 128 and read it scaled, if making them takes too long.
- The logo and words are drawn on top in their exact ink. A rolling coin turns only its logo layer; the picture under it stays, so the light stays at the upper left.

## 5. Web
- Marbles and coins: `ball()` in canvas pixels, kept by size, color and strength; the shadow under them stays.
- Glass: after each circle is filled (screen, marble, arc), `lay()` puts the curve over it in that circle's tones, clipped to it; then its writing. A sheet per color, 540 px, kept.

## Checked on the preview's own code
- 83 colors: all five ready palettes, light and dark, and the 16 coins' address screens; coins also normal and inverse. On each, the lit side is plainly lighter than the deep side.
- Address codes: not one pixel changed at any strength or on any coin.
- Writing near the rim keeps at least 86% of its contrast at 2x, 80% at 3x. On marbles and coins 75% and 65% at the worst corner of a logo.
- No bands: 8 by 8 averages within 5 of 255 of the exact curve.
