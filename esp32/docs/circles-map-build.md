# The map of circles: numbers for the build (preview version 15, 2026-12-26 06:16)

Preview and working code: docs/connected-circles-map-preview.html. Copy its functions; the names below are in it.
Lengths are in radii of the glass (180 px on the puck), from its middle, y down. Not timed on the board.

## 1. What Ofir decided (his words, 2026-12-26)
- Every button is a circle, and a tapped one slides in and grows until it covers the whole screen.
- 1.6 seconds (03:02).
- Back is where the circle really is: "We don't want back rolls to the bottom" (03:32).
- No arrows anywhere (03:30, 03:31). No Welcome and no other icon on Home: "The eyes are what we need" (03:30). That spot stays empty.
- Small, medium and large: "let's make that an option in the settings screen" (03:32).
- Going back, the tapped circle "should grow, and it shouldn't disappear and then grow" (03:23).
- His eyes "should follow your touch, basically. But if you haven't touched anything, they should start wandering around and all that stuff" (04:03): see section 9.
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

## 9. His eyes, wherever they show (the middle of Home, and the arc back to Home)
- One drawing and one motion for both: js/circle-face.js draw(), and lookStep(), blinkNow() and pose() of js/circle.js, with what they have now: pace 9, 24, glances of 1.2 to 3.6 s, blinks every 2.5 to 6.5 s. The arc's eyes are drawn with the fixed look of face.small today: they get the same look and blink instead.
- While a finger is down they follow it. Let go, they stay on the last spot touched. Closer than 1/3 radius (60 px on the puck) they don't look all the way.
- Coming back to Home they look at the circle you come out of, where it stands now.
- After 6 s with no touch they go on to the usual wandering and blinking, through the same easing, so nothing jumps. 6 s is the app's own time, which it has for a mouse only; a finger gets it too now (lookStep: p.down becomes the same 6 s). The time stands still during a move.

## 10. In the web app
- The circle stays in the middle of the window on the page's own color, with the version in the bottom right corner as now.
- One size for every screen, because each circle grows to exactly that size: 1.1 of the smallest of the width, 480 px and 0.62 of the height, as Home now, but never wider than the window. Today's bigger zooms per screen (1.2 to 2) cut off the sides on a phone, and the edge circles there with them.
- Fill the screen's color a hair past the rim (1.01), or its soft edge pixels show what is behind as a thin line.

## 11. Version 15 (06:16): Back at the bottom. ON TRIAL, build it only after Ofir has tried it on the preview and said yes
His words: "it's hard to kind of tell how you would go back... So potentially the back should always be at the bottom" (05:44, about Settings > Display). Asked whether Back should sit in the bottom arc on every screen with nothing else ever there: "Yeah, let's give it a try... I'll test it on the puck or in the preview first, and then we'll see" (06:09). The preview has both; Back at the bottom starts on. Where this section and an earlier one differ, this one is newer.

**Places**
- The arc back is always at the bottom: radius 1.39, peeking in 0.2667 (48 px), the app's bottom arc, on every screen. Its name in the middle of what shows, only the eyes for Home.
- Nothing else ever lies there, on Home neither: settle() treats that arc as standing on every screen, Home too, where it is not drawn. The other circles come to rest at the sides and top, or on the arc.
- Back by swipe is always a swipe up.

**Going in: the circle you came from goes to the bottom** (arrive(), arcOf(n, out, roll))
1. The new circle covers the screen, as before (section 4).
2. The circle you came from peeks in on its true side (0.42 in, from 0.08 outside), and rolls along the rim, the short way round, to the bottom, where it peeks in 0.2667. It is on top of the others, and its name stays upright and in the middle of what shows. 0.75 s for a turn of 1.6 radians or more, less for a shorter one, never under half of that. roll = 3t^2 - 2t^3 from 15% on.
3. At 60% of that time the edge circles push in and the ones inside drop in.
- Going back there is no roll: the arc grows from the bottom to the whole screen and pushes the old one up. Then the next arc back pushes in straight at the bottom, with the others.

**Times, a fifth less** (05:46: "10, 20, 30% maybe"; 20% is our pick)
- Main move 1.28 s (was 1.6), edges 0.32 s (was 0.4), circles inside 0.76 s (was 0.95). Same for both places of Back.

**Shading** (05:51: "once there is a circle above a circle, it should hide the shading from the lower circle")
- Each circle's shade is laid right after its color and before anything that lies on it: screen color, screen shade, then each circle's color, its own shade, its name. So the screen's rim shade is never seen on an arc or an edge circle, also not where they reach the rim: there they are flat, because they go on past the edge. This is newer than "Both" (04:31) for the arcs' outer side: their own rounded edge stays, on the side inside the screen.
- Screen edge 7.5% on the screen, arc edge 5% on the arc and the edge circles, the marble shape on the circles inside.
- A circle that grows into the screen: its own edge goes over into the screen's (at the circle until it covers, then at the glass), over the last 20% of the way in and the last 40% of the way back (grown()).
- A name that changes from one line to two (I have a wallet): the words go up or down first and then sideways, and keep their spacing (name()).

**Checked on the preview:** all 28 circles in and back, by tap and drag, three sizes, both places of Back: same picture after each trip, nothing drawn over the circle that comes back, no overlap, no circle missing, nothing in the bottom arc. Not timed on the board. Picture: docs/circles-map-back-at-the-bottom-v15.gif.
