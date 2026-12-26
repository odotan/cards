# The map of circles: numbers for the build (preview version 18, 2026-12-26 06:49). DECIDED: build it

Ofir tried it and said yes on 2026-12-26 at 06:45: "Incredible. Yeah, so let's keep it back at the bottom." One move, Back at the bottom, one 7.5% edge for everything.
Rewritten whole at 06:48: it holds only what counts now. The puck and the web app are the same in all of it.

Preview and working code: docs/connected-circles-map-preview.html. Copy its functions; the names below are in it.
Lengths are in radii of the glass (180 px on the puck), from its middle, y down. Angles in radians. Not timed on the board.
soft(t) = 3t^2 - 2t^3, held between 0 and 1. lerp(a, b, t) = a + (b - a) t.

## 1. What Ofir decided (his words, 2026-12-26)
- Every button is a circle, and a tapped one slides in and grows until it covers the whole screen (02:43).
- Back is always at the bottom, and nothing else ever is (05:44, 06:09, yes at 06:45). This replaces "where it really is" (03:32).
- It is one move: "we can have the drop to the bottom happen at the same time that the new screen is coming in" (06:32). This replaces "covers first, then the arcs" (03:14).
- Faster: "10, 20, 30% maybe" (05:46).
- Going back, the tapped circle "should grow, and it shouldn't disappear and then grow" (03:23).
- No arrows anywhere (03:30, 03:31). No Welcome and no other icon on Home: "The eyes are what we need" (03:30).
- Small, medium and large: "let's make that an option in the settings screen" (03:32).
- A circle at the edge "should always reach all the way to the end, because it extends beyond the end of the screen" (03:46).
- "once there is a circle above a circle, it should hide the shading from the lower circle" (05:51).
- Shading: "I actually don't see the shading on the additional circles" (06:35). "Let's make everything 7.5%. Everything" (06:44): the screen, the circles at its edge, the arcs, the circles inside and the coins. This replaces 10% for coins, 5% for arcs, and the marbles' own wide shade.
- His eyes "should follow your touch, basically. But if you haven't touched anything, they should start wandering around and all that stuff" (04:03).

Our picks: a fifth less time, starts on Large, the name "Edge circles", going back as the same move the other way round, and all sizes and distances here.

## 2. The setting: Settings > Edge circles
- Small, Medium, Large. Starts on Large. One entry in shared/menu.js of the kind "pick", shown in its circle with shared/styles.js picker.in_marble: S M L, the one on in a gray circle, a tap on another takes it, no screen of its own.
- It changes only the circles that peek in from the edge, never the arc or the circles inside. When it changes, everything on the screen glides to its new place in 0.32 s, the ones at the edge along the rim (resize()).

| | radius | peeks in |
|---|---|---|
| Small | 0.40 | 0.267 |
| Medium | 0.48 | 0.36 |
| Large | 0.58 | 0.46 |

Both are multiplied by the circle's own weight (0.74 to 1.12, more important is bigger). Never less than 0.267 (48 px) in.

## 3. Places at rest
- **The arc back:** a circle of radius 1.39 with its middle at (0, 2.1233), so it peeks in 0.2667 (48 px) at the bottom. The app's own bottom arc. On every screen but Home.
- **Nothing else ever lies there,** on Home neither: settle() treats the arc as standing on every screen, Home too, where it is not drawn.
- Circles inside a screen: radius 0.19 to 0.40, by importance.
- Nothing has a fixed place. They come in at the top one by one and fall until they touch each other, the arc or the rim, with a gap of 0.014. The ones at the edge first, then the ones inside. Functions settle() and fall(), numbers in FALL. Steps of 1/240 s, always the same result: work it out once for each screen and size and keep it (or make it in the build).
- If both usual ways in are taken, a circle comes in nearer the top (settle(), "other"). Without this one goes missing on a full screen.
- Every arc and edge circle is a whole circle whose far side is outside the glass, so its color runs to the very last pixel. Never a line, ring or gap between it and the edge.
- Names: a screen's own name as near the middle as its circles leave room (head()). In the arc, in the middle of the part that shows (middle(), arcFit()): the name of that screen in its color, only the eyes for Home. Never "Back".

## 4. The move, in and back
One film, z from 0 (screen A at rest) to 1 (screen B at rest, which one of A's circles opens). 1.28 s in all, z = soft(t). **Going back is the same film from 1 to 0.** A finger sets z itself. Everything starts together and comes to rest in the same frame. Functions line(B, z), film(A, B, z), half().

**The line between them.** A and B touch along one line, so nothing behind them can ever show. The line is part of a circle: a is its direction from the middle of the glass, d how far out it stands there, k how round it is.
- z = 0, the edge of B's circle (middle at distance m, radius r): a points from it to the middle, d = r - m, k = 1 / r.
- z = 1, the edge of A's arc: a points straight down, d = 0.7333, k = -1 / 1.39.
- On the way: d = lerp(z). a turns the short way round by soft((z - 0.12) / 0.88). k = lerp(1 / r, 0.9, z / 0.46) up to z = 0.46, then lerp(0.9, -1 / 1.39, soft((z - 0.46) / 0.36)), there at z = 0.82. Keep |k| at 0.003 or more.
- k above 0: A fills the glass, and on top of it B, a disc of radius 1 / k with its middle at (d - 1 / k) along a.
- k below 0: B fills the glass, and on top of it A, a disc of radius 1 / |k| with its middle at (d + 1 / |k|) along a.
- What is on a circle (its name, its other circles, its shade) is cut off at its edge.

**On A, the screen that goes to the bottom**
- Its name or the eyes, with u = 1 - (1 - z)^2: from their place and size as a title to those in the arc, carried along a: place = lerp(title, arc's place, u) + 0.8667 u (direction a - straight down).
- Its circles at the edge and its own arc back go straight out, the way they came: out by z = 0.5, with 1 - soft((0.5 - z) / 0.5) of the way.
- Its circles inside go along a by 2.6 z^1.5, and B covers them.

**On B, the screen that comes in**
- Its name goes evenly with z from its place and size on the button to those of the title.
- Its circles at the edge push in from z = 0.5, from 0.04 outside the glass, soft((z - 0.5) / 0.5) of the way. The ones inside fall in from z = 0.38: their fall (section 3) at (z - 0.38) / 0.62 of its time.

**Words that change lines:** words that come onto one line go along first and then up or down; words that split go up or down first and then along (name()). So they never cross.

## 5. Finger
- Tap a circle or the arc. Or drag it: z follows the finger, and going on from a third of the way (a quarter for Back) or with a flick, it finishes; else it goes back.
- Back is a swipe up, from anywhere, also when it starts on a circle (pulled(), swipeOf()).
- A tap during a move waits and then counts. One in the first 0.6 of the move is not counted, so a double tap doesn't go two screens.

## 6. The rounded edge: one number for everything
**One shared value: dome.edge = 7.5, per cent of each circle's own width.** The screen, the circles at its edge, the arcs, the circles inside and the coins. It takes the place of the screen, arc and coin edges, of the marbles' own shape, and of the 5 and the 10.

The curve, as in circle-dome.js curve() and dome.c curve(), with one more number, all: how much of the edge goes all the way round.
- r, face, u and round are as they are now. ring = exp(-((r - shine) / width)^2) * min(1, 4u). toward = max(0, face)^tight.
- screen and pale: v = ring * toward - round * (all + (1 - all) * (1 - face) / 2)
- dark: v = ring * (all + (1 - all) * toward)
- v above 0 goes toward the color's light tone, below 0 toward its deep tone, as now. Both tones, the light's direction and strengths stay.

| | for | from | shine | width | tight | all |
|---|---|---|---|---|---|---|
| screen | the screen's own rim | 0.82 | 0.92 | 0.035 | 5 | 0 |
| pale | every other circle, OKLab lightness 0.5 or more | 0.82 | 0.90 | 0.035 | 3 | 0.6 |
| dark | every other circle, lightness under 0.5 | 0.82 | 0.93 | 0.035 | 2 | 0.6 |

from, shine and width are for an edge of 9%, as glass is today; shape() brings them to 7.5% the same way as now. "screen" is today's glass, unchanged: it is what he called incredible.
- Why the other two: an edge that faces neither the light nor away from it had almost no shade, and a dark color's deep tone is hardly darker than itself. The least step in lightness along a visible edge was 0.014 to 0.024. Now it is 0.12 or more on pale colors and 0.095 or more on dark ones, at every angle, and 0.077 or more on the coins' own colors at 60 px.
- Hard to see: only on the two coins whose inverse is pure black (xlm, near). Pure black has almost no lighter tone of its own; every other coin shows its edge at 60 and at 40 px.
- **Order:** a circle's color, then its own shade, then what lies on it. So what is on top hides the shade below, the screen's rim too: arcs and edge circles are flat where they pass the rim.
- **In a move:** the circle that grows keeps its own look, one and the same, and it fades out as the edge straightens, by soft((k - 0.25) / 0.6). The screen's rim comes in on it by soft((z - 0.3) / 0.5). On A the screen's rim is gone by z = 0.67, by 1 - soft(1.5 z), and the arc's edge comes with soft(-1.39 k).
- dome.c: a ramp for each of the three looks, all at the one width, takes the place of the ramps by width; dome_ball() uses pale and dark in place of the marble's shape. For a circle under about 60 px take each pixel from nine spots, as the coins do now: the edge is only 3 to 5 px there.

## 7. His eyes, wherever they show (the middle of Home, and the arc back to Home)
- One drawing and one motion for both: js/circle-face.js draw(), and lookStep(), blinkNow() and pose() of js/circle.js, with what they have now: pace 9, 24, glances of 1.2 to 3.6 s, blinks every 2.5 to 6.5 s. The arc's eyes get the same look and blink in place of the fixed look of face.small.
- While a finger is down they follow it. Let go, they stay on the last spot touched. Closer than 1/3 radius (60 px on the puck) they don't look all the way.
- Coming back to Home they look at the circle you come out of, where it stands now.
- After 6 s with no touch they go on to the usual wandering and blinking, through the same easing, so nothing jumps. 6 s is the app's own time, which it has for a mouse only; a finger gets it too now (lookStep: p.down becomes the same 6 s). The time stands still during a move.

## 8. In the web app
- The circle stays in the middle of the window on the page's own color, with the version in the bottom right corner as now.
- One size for every screen, because each circle grows to exactly that size: 1.1 of the smallest of the width, 480 px and 0.62 of the height, as Home now, but never wider than the window. Bigger zooms per screen (1.2 to 2) cut off the sides on a phone, and the edge circles there with them.
- Fill the screen's color a hair past the rim (1.01), or its soft edge pixels show what is behind as a thin line.

## 9. What changes in shared/styles.js (as it stood in 1.1.426)
- map: back_low 1. move_ms, edge_ms, drop_ms, cover, cover_back, push and out are replaced by section 4: 1280 for the move, 320 for a changed setting (these are the final times: don't divide them by moves.faster again), and the parts turn 0.12, round 0.46, flat 0.82, leave 0.5, edge 0.5, drop 0.38.
- dome: edge 7.5, and screen, pale and dark in place of glass and marble. The sliders for the separate edges have one number to move now.

## 10. Checked on the preview
All 28 circles in and back, by tap and by drag, in all three sizes: the same picture after each round trip. Frame by frame through every move: not one pixel of what is behind, and the growing circle never gets smaller. No overlap at rest, no circle missing, nothing in the bottom arc. Pictures: docs/circles-map-one-move-v16.gif (the move), docs/circles-map-one-edge-v18.png (the edge).
