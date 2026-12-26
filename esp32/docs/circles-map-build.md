# The map of circles: numbers for the build (preview version 11, 2026-12-26 03:49)

Preview and working code: docs/connected-circles-map-preview.html. Copy its functions; the names below are in it.
Lengths are in radii of the glass (180 px on the puck), from its middle, y down. Not timed on the board.

## 1. What Ofir decided (his words, 2026-12-26)
- Every button is a circle, and a tapped one slides in and grows until it covers the whole screen.
- 1.6 seconds (03:02).
- Back is where the circle really is: "We don't want back rolls to the bottom" (03:32).
- No arrows anywhere (03:30, 03:31). No Welcome and no other icon on Home: "The eyes are what we need" (03:30). What may stand there is still an open question to him: leave it empty.
- Small, medium and large: "let's make that an option in the settings screen" (03:32).
- Going back, the tapped circle "should grow, and it shouldn't disappear and then grow" (03:23).
- The arcs come only once the new screen is all the way in (03:14).
- A circle at the edge "should always reach all the way to the end, because it extends beyond the end of the screen" (03:46): see section 3.

Our picks: starts on Large, the setting's name "Circle size", its place on Settings itself, the 0.4 s, and all sizes and distances here.

## 2. The setting: Settings > Circle size
- Small, Medium, Large. Starts on Large. Puck and web app, one entry in shared/menu.js of the kind "pick", shown in its circle with shared/styles.js picker.in_marble: S M L, the one on in a gray circle, a tap on another takes it, no screen of its own.
- It changes only the circles that peek in from the edge, never the arc back or the circles inside. When it changes, everything on the screen glides to its new place in 0.4 s.

| | radius | peeks in |
|---|---|---|
| Small | 0.40 | 0.267 |
| Medium | 0.48 | 0.36 |
| Large | 0.58 | 0.46 |

Both are multiplied by the circle's own weight (0.74 to 1.12, more important is bigger). Never less than 0.267 (48 px) in.

## 3. Places
- Circles inside a screen: radius 0.19 to 0.40, by importance.
- Nothing has a fixed place. They come in at the top one by one and fall until they touch each other, the arc back or the rim, with a gap of 0.014. The ones at the edge first, then the ones inside. Functions settle() and fall(), numbers in FALL. Steps of 1/240 s, always the same result, so work it out once for each screen and size and keep it (or make it in the build).
- If both usual ways in are taken, a circle comes in nearer the top (settle(), "other"). Without this one goes missing on a full screen.
- Arc back: a circle of radius 1.39 that peeks in 0.42, on the side where the circle you came from stands: the direction opposite to this screen's own place on that one (side(), arcOf()). Home has none.
- The rule for every arc and edge circle, on every screen, at rest and moving: it is a whole circle whose far side is outside the glass, so its color runs to the very last pixel of the screen. Never a line, ring or gap of the screen's own color between it and the edge, and no outline, rim shade or inset that ends it early.
- Names: a screen's own name as near the middle as its circles leave room (head()). In the arc, in the middle of the part that shows (middle(), arcFit()): the name of that screen in its color, only the eyes for Home. Never "Back".

## 4. Going in, 1.6 s
- The tapped circle B at place b with radius r: place b(1 - z), radius r to 1.1, z = 3t^2 - 2t^3. Always drawn last, on top. 1.1 and not 1: at 1 a thin ring of the old screen stayed round it for up to 0.2 s while it came to rest.
- The old screen, with everything on it, moves and grows with it, as one picture (zoomA(), zoomB()).
- Its name glides from the button's size and place to the title's.

## 5. Going back, 1.6 s
- The circle A grows from exactly its arc: from the arc's middle to the middle of the glass, radius 1.39 to 1.6, same z. On top from the first frame, and it never shows less than the frame before.
- The old screen, with all its circles, is pushed out ahead of it by 2.04 in the direction of the swipe (pathBack(), filmBack()). Nothing hides first.

## 6. Then, only when the screen is covered
- The arc and the edge circles push in, each from its own side, 0.4 s, from 0.08 outside the glass (arcs) or 0.04 (circles).
- The circles inside drop in at the same moment and settle within 0.95 s.

## 7. Finger
- Tap a circle or the arc. Or drag it: the move follows the finger, and going on from a third of the way (a quarter for Back) or with a flick, it finishes; else it goes back.
- Back is a swipe away from the arc, from anywhere, also when it starts on a circle (pulled(), swipeOf()).
- A tap during a move waits and then counts. One in the first part of the move is not counted, so a double tap doesn't go two screens.

## 8. Checked on the preview
All 28 circles in and back, by tap and by drag, in all three sizes: the same picture after each round trip. Going back, what shows of the tapped circle never shrinks and nothing is drawn over it. All screens settle with no overlap and no circle missing.
