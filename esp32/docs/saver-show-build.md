# His screensaver show: what the preview has, for building it later
Preview only (Dec 26). Waits for Ofir's OK. Nothing in the app or the puck was changed.
- Page: docs/saver-show-preview.html, made by `node docs/saver-show-tools/build.js "4:15 AM"` from show.js (the show), page.src.html (the page) and the app's own shared/styles.js and js/circle-face.js, so his face and clothes are the app's.
- show.js: every moving number is a spring told where to go; an act is a list of "go there, wait", which on the puck is a table. Acts: rise, hello, chat, hatOn, lift, toss, sneeze, marble, tie, music, yawn, hatOff, rest. A rest of 3 to 7 seconds between any two; the order is shuffled, never the same twice in a row.
- New drawings: hat (one plain shape: a dome that runs into its brim, no band), hand (a palm, three fingers, a thumb and a short wrist, all round-ended lines; no sleeve).
- Hat with headphones: the hat goes over the band, the cups stay out below the brim. Lifting it leaves the headphones on.
- Hat is a new check box on Display > Face (the app has none yet). Switching it off makes him take it off.
- Two mends of circle-face.js are in build.js (`mend`): a faint ring was left round a shut eye. Carry them over.
- A touch: he drops what he does (a hat in his hand goes back on), looks at the finger and stays on it for 4 seconds. In the app a touch ends the screensaver.
- With the marbles (our suggestion, not asked yet by Ofir): the show first, then he yawns and shuts his eyes and the marbles bounce as now.
- Cost on 360 x 360 at 30 frames a second, measured on the page's own drawing (tools/cost.cjs, two seeds, 40 seconds each): a frame changes about 2% of the pixels, 7% on busy ones, 12 to 13% at most. The one box round all changes is about a third of the screen, half on busy ones. So redraw his parts, not one box. Nothing measured on the board.
- No sound, no memory of note: about 40 springs and no pictures.

# Version 2, replaced by version 3 where they differ (Ofir on a call, Dec 26, 04:44 to 04:52): also for the Face page and Home, puck and web app
All of this is in the preview. The app and the puck still have the old drawings and the smile fault.
1. **Smile (a fault in the app too):** `low`, the cheeks, paints the page's color over the lower part of his eyes. Take it out: `moods.good.low` in shared/styles.js, the `p.low > 0` line in js/circle-face.js, and `cheek` / `lid_low` in puck main/ui.c (about line 5246). Nothing covers his eyes but a lid that shuts all the way. No half-shut lids in any face. His pupils stay inside too: the length of (px, py) times look is at most 0.88 less pr, so the ring round a pupil is never broken.
2. **Suit, shirt, tie, headphones, earphones, earbuds:** new layers in shared/styles.js `clothes.layers`, all of them replaced. `node docs/saver-show-tools/suit.js` prints them ready to paste; the curves are already plain points, so the drawing code stays. With them: `px` 11 becomes 17.5 (his suit was too small for his head), `edge` .13 becomes .15, `crown` .75 becomes .95.
   - New tone `suit` for the jacket: on a dark screen 27% of the way from the screen's color to the ink (#4A566E on Base blue), on a light screen the ink itself.
   - The thin edge of a layer with unit `eye` is .095 of an eye's radius, not `edge` times the clothes' unit.
   - His neck is .32 of an eye's radius lower than before, as the collar stands up.
   - In the show the suit runs off the edge of the screen. On Home and Face there is no edge under him, so end it about 2.3 units under his neck, with a soft curve; look at that once, it isn't drawn here.
   - Earphones and earbuds: only what is outside the ear, no tip and no dot.
3. **Hat:** `drawHat` in show.js. The brim sits 2.4 radii over his eyes with eyebrows, 1.78 with lashes only, 1.4 with neither, so it never touches an eye.
4. **Mouth and Smile are one choice:** Off, Mouth, Smile, in the picker look. Two saved keys can stay (`mouth`, `smile`), one on at a time.
5. **Two shared moods, beside hear, work, good, care and huh:**
   - angry: { "bl": 0.1, "br": 0.1, "tilt": -0.95, "pr": 0.36, "mw": 0.6, "mc": -0.75, "mo": 0 }
   - surprise: { "bl": 0.95, "br": 0.95, "tilt": 0.1, "pr": 0.32, "mw": 0.34, "mc": 0, "mo": 0.46 }
6. **Start on the page:** Eyebrows and Mouth. Whether the app starts so too: he was asked.
Checked: eyes.cjs follows both eyes through every act, frame by frame; outside lids they are only ever covered by a hand or the hat passing (putting on, lifting, tossing, and the sneeze, where the hat drops over his eyes on purpose).

# Version 3: all of him in lines (Ofir on the call, Dec 26, 04:56 to 04:58). For the Face page and Home too, once he says yes
His words: "everything should be stroke-like", eyes "the same color as the blue background", "instead of an entire shirt, let's just give him a collar. And a tie", rounder headphones, bud stems "a cylinder of equal thickness". The filled version 2 is kept in saver-show-tools/older-v2.
- **Rule:** every shape is filled with the screen's own color, so it hides what is behind it, and has one line of the ink round it. Line widths in radii of an eye: clothes and ears .17, hat .19, hands .175, mouth .18 (as now), brows .27 (as now). No tone `suit` any more; the only colors are the screen's and the ink's.
- **Layers:** `node docs/saver-show-tools/suit.js`, all of `clothes.layers`. `px` 17.5, `crown` 1.2. The edge of a fill is .17 of an eye's radius when it is `ink`; the clear edge beside a line (wire, band) is .1, in the page's color.
- **Collar** keeps the key `shirt`; its name on the page is Collar. The line behind the neck is what makes it a collar and not a bow tie. His neck is .46 of an eye's radius lower.
- **Jacket** is a part of its own and can come off whole. He hasn't said whether it stays.
- **Eyes (this page only, the shared eyes are not changed):** a thin ring (.17), and the pupil is a second thin ring round the screen's own blue: radius .8 of `pr`, line .17. The middle was the background color before too; the thick light ring made it look black. In build.js: `EYE`.
- **Mouth:** an open mouth is a line round the screen's color, not a filled shape.
- **Hand:** palm, fingers and thumb drawn three times over: a little wider in the screen's color, then the ink, then thinner in the screen's color, so that one line runs round them all. On the puck: three passes of round-ended lines.
- **Headphones:** two ovals and one slim band. **Wireless buds:** a round head and a straight stem, round at the end. **Wired:** the same with a short stem, the wire comes out of its end. General feel only, our own drawing.
- angry has bl and br .22 now, so the brows clear the ring of the eye.
- Cost, measured as before: a frame changes about 2% of the pixels, 6% on busy ones, 15% at most.

## Version 3, last changes (Dec 26, 5:02 to 5:08 AM)
- No jacket and no shirt front (Ofir 05:02, "Remove it", on the jacket's outline). Collar and tie are one thing to switch on, "Collar and tie", under the key `tie`; `shirt` and `jacket` go from the clothes. The tie is short and whole (ends 2.95 units under his neck) and the head's size counts 2.65 units for it.
- Headphones after a look at Apple's own AirPods Max page: one round arc for the band, tall cups whose foot leans in, a slimmer cushion on his side. Our own drawing, no logo, crown or mesh.
- The band is half an ellipse. A layer point whose third number is under 0 goes that share of the way to the top of his head; with no hat that top is at least 2.3 (`CL.round`), so the band is as round with no eyebrows.
- `older-v3-jacket/` keeps the sources with the jacket. `eyes.sh "Chat" ...` runs the eye check.

## Version 4 (Dec 26, 5:12 to 5:20 AM): this replaces what the parts above say of eyes, clothes, ears, hands and mouth
- **Eyes:** the app's own, unchanged: the light disc with the dark pupil. Only the two small mends for lids and the `low` line (cheeks over his eyes in a smile) are to be carried over.
- **Clothes:** just a bow tie, key `tie`, named Bow tie. `shirt` and `jacket` leave `clothes.parts` and the layers, in the app and the puck. Three layers, `node suit.js` prints them. His head counts 1.6 units for it.
- **Headphones:** the app's squarish ones, solid as they were (band .27, `crown` .75), only the cups' corners have more points. The thin round band of version 3 looked like a bald head. Thin lines were tried on the squarish shape too: solid reads better.
- **Earphones and earbuds go** from the Face list, the clothes and every act, in the app and the puck. A saved choice of either falls back to nothing in his ears.
- **Hands:** `HAND` in show.js, single strokes .21 of an eye wide: one from the thumb round the palm to the little finger, and two fingers. Shut it is one curve, open to his face; pointing, the finger goes on from that curve's end.
- **Mouth:** one switch, on to start with. No Smile choice. Between the acts he is now plain, now smiling, now frowning (`LIPS`: 1, 2 and 1 parts, a frown about 2 s, the others 2.4 to 4.5 s). A saved Smile counts as Mouth on.
- The page follows the app's `CIRCLE_FACE(api)`, which now also asks for `mouth()`.

## Version 5 (Dec 26, 6:12 to 6:25 AM): this replaces what version 4 says of hands and the bow tie
- **Hands:** one pencil line traced round the hand (Ofir 06:12: "one stroke all the way around until my thumb"; "maybe it doesn't need five fingers"): `HAND` and `trace()` in show.js. Three fingers and a thumb, open at the wrist, line .17 of an eye, unit 1.12 radii. Each finger has an open and a folded shape, so open, pointing and shut are the same line. Its inside is filled with the screen's color.
- **Bow tie:** half as wide (two layers, `node suit.js`), always in one place and one size: `TIE` y 124, unit of a 30 px eye. It doesn't lean with his head.
- **His place:** `fit()` puts the face in the middle of the room between the top of the circle and the bow tie, as large as fits, with room left to lift the hat.
- **Hat with headphones:** the brim rests on top of their band: `crown()` is `top + .92` then, and his brows no longer move the hat. Without headphones it sits as before.
- **Hands and the rim:** a hand's middle stays within 132 px of the circle's middle, and clear of his eyes when the face sits low.
- `mix.cjs` draws all 128 mixes of the seven switches (`node mix.cjs out.png`), or one act for each part, each pair and all of them (`node mix.cjs out.png "Say hello" 1600`), and says what comes near the rim. `both.cjs`: the hat and the headphones in every act.
- LIPS uses the app's own `face.self.faces` now. The page breaks if that key goes.
