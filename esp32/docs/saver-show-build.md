# START HERE: building his screensaver show into 1.1.429 (written Dec 26, 08:47, for number 4)

What to build is version 14 of the page: docs/saver-show-preview.html, from docs/saver-show-tools (show.js, light.js, suit.js, lash.js, page.src.html, build.js). Later sections win over earlier ones; versions 1 to 8 below are history, except "Drawing it on the puck".
Where Ofir stands: the show itself is approved (version 11, 07:46: "the screensaver looks right now"). The light switch (08:21, 08:22) and waking up tired (08:32) are his own ideas, built to preview; he was asked and hasn't answered yet. So keep each of the two easy to take out: light.js on its own, `wakeLong` and `wakeShort` two entries of the table.

**Read, in this order:** version 9 (the show's order), 10 (juggling), 11 (eyes in the center, bow tie), 12 (light), 13 and 14 (waking), then "Drawing it on the puck" and the table just below.

**Rules that must hold**
1. By default he has only his eyes. Everything else belongs to the show, or is lent for the yawn, and is gone when it ends.
2. Waking or ending the show always brings back the very screen that was there, untouched: words being written on paper, a payment being checked, a code, listening. Never Home instead, never rebuilt. The yawn and stretch only when he fell asleep on Home, or at switch-on.
3. The first tap on a dimmed or dark screen never presses what is under it.
   - Dark, on Home: he wakes up. Dark, on any other screen: only the light, and that screen (one slow blink at most, if his eyes are on it).
   - Dimmed show: the light, and the arc with the switch for 6 seconds. A tap on the switch keeps the light on; a tap anywhere else ends the show.
   - A show still fully lit: one tap ends it, as today.
   - During the yawn a second tap ends it at once and presses as usual.
4. With a code on the screen, or while listening or signing, Show QR's seconds still hold the show back, as today (sleep_due, keep_awake).
5. The light kept on ends with the show, never later. Untouched, the screen dims on time and goes off after one whole show (`once`, our pick).
6. One table of acts in shared/ for both builds; the light's rules (LIGHT in light.js) once too. The times come from shared/settings.js, the fall of the juggled marbles from Fall time.
7. Nothing of his is drawn while the screen is off.

**What costs most to draw** (the page's own drawing, 360 x 360, 30 frames a second, cost3.cjs; share of the screen in changed 20 px squares, middle / busiest frame; not measured on the board). Sending is about 13 ms for a whole screen at best, so 40% is about 5 ms; painting is the unknown.

| Act, with all he wears | middle | busiest |
|---|---|---|
| The arc sliding up over him (about half a second) | 42% | 48% |
| Dancing | 40% | 44% |
| The dance at the end, then the burst | 33% | 37% |
| Knocking on the glass | 25% | 37% |
| Music | 26% | 29% |
| Magic with the hat | 25% | 34% |
| Tie, lifting the hat, wiggling, flirting | 20 to 23% | 21 to 29% |
| Propeller (he flies) | 17% | 42% |
| Juggling | 16% | 30% |
| Tossing the hat, sneeze, hello, marble, angry | 13 to 16% | 21 to 30% |
| Peekaboo, surprise, peeking | 9 to 12% | 35 to 38% |
| **Only his eyes:** rolling, peeking, drowsing, a marble | 4 to 8% | 10 to 13% |
| Coming up close, only his eyes | 11% | 32% |
| Waking with the yawn and stretch | 10% | 27% |

So the cheap part is the start (175 outline points a frame), the dear part is from the hat on (800 to 1,250 points as the page draws it, about 250 the light way), because the whole head leans to the beat: hat, band, cups, lashes and brows all move at once.
Dimming costs nothing on the puck: it is the backlight, never a layer over the picture (the page darkens the picture only because it has no backlight).
If the board can't hold 30 frames a second, give up in this order: the shake (`B.shake`); the extra marble in other acts (`marbleIn`); let him nod in place of leaning while he dances (only what moves up and down is repainted, and shapes needn't be turned); slide the arc in 5 steps, with him standing still under it; then 20 frames a second for the dear acts, for the whole act. Never slow motion.
Measure first, with the frame rate switch: only his eyes, then `dance` with all he wears. If both hold, everything else does.

# His screensaver show: what the preview has, for building it later
(As first written, early on Dec 26; START HERE above says where it stands.)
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

## Version 6 (Dec 26, 6:39 to 6:46 AM): this replaces what the versions above say of these parts
- **No dark edge anywhere on him** (06:39, 06:41): hands and hat are filled with the screen's color inside the line and nothing outside it, the marble has no ring, and circle-face.js draws only its line pass (`edge` false). The eyes' own shapes are unchanged.
- **Headphones:** band and cups are one solid shape. No stripe in the cups (that layer goes), no `edge` on either layer. The hat's brim touches the band: `crown()` is `top + .78`.
- **Bow tie:** unit 42 px (20% more), hung under his face: `TIE.chin` (mouth 2.6, nose 2.25, eyes 2.1) `+ gap .3` radii under the eyes' middle, on a spring, so it moves softly when a part is switched. `fit()` puts face and tie together in the middle of the circle.
- **Lashes and nose:** `lash.js` replaces the five sticks and the upturned nose. Three kinds each, picked on the page (A, B, C): lashes `wing`, `curls`, `line`; noses `button`, `side`, `point`. Off to start with. The kind he picks replaces the old one in shared/styles.js face, js/circle-face.js and ui.c; the other two are dropped. All are round brushes along a curve (circles of a changing radius), so the puck can draw them the same way.
- Yawn: his knuckles go before his mouth, and only when he has a mouth.
- Checks: `lashes.cjs` (the kinds side by side), `cross.cjs` (a hand on the hat, an eye, the headphones), `click.cjs` (the A B C buttons).

## Version 7 (Dec 26, 06:55; Ofir 06:48 to 06:52)
- He comes in with nothing on his head and his eyes in the exact middle (`intro` in show.js); after hello and a chat he puts on the headphones with both hands (`phonesOn`, state `phones`: gone, hand, on), then the hat.
- Headphones' band: one superellipse of 65 points (`BEND` 2.2 in suit.js), mirrored; needs the `w < 0` mend in build.js and `CL.arch` 1.75.
- Hat over headphones: `GAP` 1.12 eye radii above the head, 10 px clear on the 360 screen, `clear()` keeps it in every bounce and tilt. They pass each other only while a hand carries or throws the hat.
- Lashes: his pick B, shorter and finer (`LASH` in lash.js); they stand on the lid while the eye is open and hang down when it is shut. Nose: his pick A, a true circle (`NOSE.r` .225). No A/B/C any more.
- build.js moves two of the app's numbers: brow.y_lash -1.6 (was -1.72), mouth.y_nose 2.02 (was 2.15). Under the headphones his brows rise and tilt less.
- Page starts with all but the headphones switched on.
- Checks: enter.cjs (coming in), band.cjs, gap.cjs (the gap in px), lashes.cjs, v7.cjs (the report's picture).

## Drawing it on the puck: cost, and the lightest way (Dec 26, 07:15)
Why: Ofir 07:05 on 1.1.425: "unusably jittery", it froze twice; and "let's have only the eyes there by default" (no eyebrows, no mouth). Aim: a steady 30 frames a second, 33 ms each. Building him still waits for his yes.

Measured on the page's own drawing at 360 x 360 and 30 frames a second, two seeds, 80 seconds each (saver-show-tools/cost2.cjs). Middle / busy (1 in 20) / worst frame. Nothing here was measured on the board.

| | only his eyes | all he wears |
|---|---|---|
| Frames where nothing changes | 31 to 35% | 18% |
| Pixels that change | 0.6 / 3.2 / 6.9% | 1.1 / 4.6 / 11.3% |
| 20 px squares touched (what to redraw and send) | 7 / 16 / 28% | 12 / 30 / 40% |
| Sending those, worked out: 40 MHz, 4 lines, 20 MB a second at best | 1 / 2 / 4 ms | 1.5 / 4 / 5 ms |
| Outline points the page gives the canvas | 5 / 193 / 363 | 836 / 1076 / 1255 |

A whole screen is 259 KB, 13 ms at best on the wire alone, so whole-screen frames use up nearly half the time before anything is drawn. One box round all changes is a third of the screen or more (cost.cjs), so it isn't the answer either.

Lightest way:
1. Not through LVGL objects, canvases or anti-aliased LVGL lines and arcs: one painter that fills rows, like eyes_rows in main/film.c. Two flat colors and a small table of the 16 mixes between them for the edges: no blending, no reading back.
2. Squares, not one box: mark the 20 px squares each part covered last frame and covers now, join neighbours in a row into runs, paint each run in fast inside memory, send it. Keep starts even and ends odd (round_area). In display.c, send_turned keeps one box (`dirty`), so at an odd screen angle it would send far too much: there, turn the show's points by the angle before painting, and skip the turned copy.
3. Keep the shapes, don't rebuild them. Eyes: circles worked out per row. Hat, bow tie, headphone cups and band, brows, nose, lashes: each a line of fixed points made once at the size he has (B.e changes only when a switch changes), then moved and turned with whole-number math. Only the open hand's points mix two poses, and only while it opens or shuts (about 60 points a hand is enough; the page uses far more).
4. Thin lines as thick segments with a distance test inside their own few pixels, not as filled outlines. Lashes: 4 segments each, not 36 round dots. The band: 24 segments, not 64. That brings 1,100 points a frame to about 250.
5. A frame where nothing moved by half a pixel is skipped: no paint, no send. Springs that have come to rest are put exactly at their goal, so he really stops.
6. Movement goes by the clock (dt up to 1/30 s, at most 2 steps a frame), so a late frame is a skipped picture and never slow motion.
7. Nothing waits: no lv_snapshot, no memory asked for or given back during the show, no waiting on the send in the touch or signing path. A touch ends the show at once and frees nothing the next screen needs. Memory: one list of points (under 6 KB) and the 324 marks for the squares.
8. The marbles come after his show, never at the same time, except the one marble that bounces on his head.

Budget per frame at worst, to check on the board with the fps switch before anything else is built: 2 ms springs and points, 12 ms painting on one core, 5 ms sending, 14 ms left. If painting goes over 12 ms, drop to 20 frames a second for the whole act, not for single frames.

Build order: only his eyes and the hands first, measured on the board, then the hat, then the rest.

## Version 8 (Dec 26, 07:08; Ofir 07:08: "short, open, and short, closed")
- Open lashes are as short as the shut ones (`LASH.open` in lash.js), with less curl. Nothing else changed. openshut.cjs makes the picture.

## With only his eyes (version 8; version 9 below replaces the order of the bits)
- Looked at in eyesonly.cjs: he comes in, waves, looks around, sneezes, yawns, follows the marble; nothing hangs in the air and the eyes stay in the exact middle.
- For the build: with no mouth leave "chat" out of FIRST and of the deck (his hands would gesture with no talking), and with no brows and no mouth leave "surprise" out. The page still plays both by itself; a press on their buttons switches the mouth or the brows on.
- Everything else starts off on the puck: hat, bow tie, headphones, brows, lashes, nose, mouth.

## Version 9: the growing show (Dec 26, 07:20). This is what gets built
Ofir 07:11: "So yes, so the eyes start up, but in the screensaver, things slowly get added... They just keep getting added and added. And... it keeps like going crazy and crazier and crazier and being more and more interactive and entertaining." That is his yes to build him as the screensaver on the puck and the web app. The build comes after the puck's speed fix, in the puck and web app task.

The show (show.js):
- `STAGES`: only his eyes, eyebrows, smile, eyelashes, nose, hands, bow tie, hat, headphones, the end. Each has an entrance and a number of bits after it (2, 2, 2, 2, 2, 3, 3, 3, 4). A round takes about three and a half minutes, then starts over.
- `got` is what he has on now; FACE draws from `got`. `may(k)` is what may come in (the check boxes on the page, all on).
- Entrances: brows fall from the sky one by one; the smile draws itself from left to right; lashes flutter out; a small marble bounces round him and becomes his nose; one hand looks in, then the other, and they clap; the bow tie flies in like a butterfly; a hand fetches the hat; the hat goes up high, he puts the headphones on, and it lands on top.
- `NEEDS`: 24 bits and the part each needs. `choose()`: the first bit after an entrance uses the new part, none of the last four comes again. `UNTIL`: sleepy bits stop once he has more on.
- It speeds up: all time runs 3.5% faster per part (`PACE`), the breaks get shorter, he keeps to the beat once he has headphones, and near the end a marble drops on him in the middle of other bits.
- The end (our pick): he dances faster and faster, holds his breath, bursts into one marble for each thing he had, they bounce for about 9 seconds and drop out, and only his eyes are left.
- Settings > Display > Face stays what he looks like the rest of the time. The show starts from only the eyes whatever is set there, and uses every part.
- A touch ends the show as today (on the preview page he only looks at the finger, then goes on).

Cost, measured as before with cost2.cjs (now takes a stage), 60 seconds each, middle / busy / worst frame. Not measured on the board:

| | only his eyes and what follows | hands | headphones | the end |
|---|---|---|---|---|
| Pixels that change | 0.5 / 3.6 / 15% | 1.6 / 6 / 14% | 4.7 / 11 / 15% | 1.2 / 10 / 14% |
| 20 px squares touched | 8 / 18 / 32% | 16 / 29 / 35% | 28 / 42 / 47% | 12 / 42 / 46% |

So the last stages touch nearly half the screen, about 6 ms to send at best. What was written above still holds: squares, kept shapes, one painter that fills rows. New here:
1. The shake (`B.shake`) moves everything at once. On the puck move only the drawn parts by whole pixels, or leave the shake out; don't redraw the ground.
2. `zoom` (he comes up to the glass, only while he has no bow tie yet) and his going out and in (`ox`, `oy`) change every shape's size or place: fine with only the eyes and face on.
3. Marbles are plain circles in one colour, 12 or 13 at the end at most, and use the marbles' own circle painter. Their bounces here are simple; the app's own marble physics can take over.
4. If a stage doesn't hold 30 frames a second on the board, leave out first: the extra marble during other bits, the shake, then the beat during the breaks.
5. Everything is table-like: a bit is a list of "go there, wait". Keep one table in shared/ and play it in both the web app and the puck.

Also fixed in this version: a comment had swallowed the line that keeps his pupils inside his eyes (since version 7).
Tests: run.cjs (a whole round, what plays when), stage.cjs, act.cjs (one bit as a strip), soak9.cjs (presses, switches and touches at random), stages.cjs (the picture). Older tests that press the old buttons (pic, both, mix, band, gap, soak, eyes) belong to older-v8/.

## Version 10: real juggling (Dec 26, 07:35)
Ofir 07:32: "It's absolutely incredible..." and the one change: the balls "outside" his head, "slightly slower", "make it look and feel realistic", "when the balls drop in our normal interface, use that kind of settings". So the show itself is approved; only the juggling changed.
- One source: `FALL` comes from shared/settings.js fall_time (now 0.5 s from the top of the circle to its bottom, 2,880 px a second squared). In the app and on the puck use the person's own Fall time, but keep it between about 0.35 and 0.8 s here, or the rhythm gets frantic or stands still.
- `JUG`: a throw rises `high` px; that and the fall give the time in the air, and with `hold` (how much of the time a hand is full) the rhythm of his hands. Three marbles: 0.83 s in the air, a hand throws about once a second (0.95 s). With his hat on there is no room over his head, so he keeps two going on each side (0.74 s).
- `jug(H)`: where a hand is (catch far out, sink, swing in, lift, throw, back out). `jugBalls()`: in the air a plain parabola, otherwise on the palm. All worked out from one clock, so nothing drifts; it runs in real time however fast the show has become. At the end he catches them all.
- Clear of his eyes by 9 px or more in every stage, 4 px or more from the rim (jclear.cjs).
- Real life, for a head of 20 cm, would be about one and a half times faster; the app's fall was kept because he asked for it and for slower.
- The page has a "See him juggle" button.

## Version 11: eyes in the center, closer bow tie (Dec 26, 07:43)
Ofir 07:40: bow tie "slightly closer to his face", the gap "3/4 to 1/2 of what it is now", "make sure the bow tie doesn't touch his mouth, like if the mouth gets too low". 07:41: "the eyes should be in the center of the screen, I would say 90% of the time, unless it's kind of forced out", "decrease the size of the entire thing so that it fits".
- `fit()`: `B.eye.to` is always 0. His size is what leaves room over his eyes for all he has on plus `UP` 1.45 for lifting his hat, and under them for the bow tie: an eye's radius is 33 px at first, 29 with the hat, 24 with the headphones too. He shrinks softly as parts come in.
- `pivot()`: his head leans round a point just under his eyes (it was his neck), so dancing no longer swings them aside.
- center.cjs: his eyes are within 6 px of the middle 87 to 97% of the time, by stage; else only in acts that take him away (coming in, the propeller, peeking, nods, sneezes, lifting his hat).
- Bow tie: `TIE.near` .02 under his mouth's place (was .3): the gap at rest is about 60% of what it was. `tieY()`: his chin pushes it down, it is never nearer to his mouth than `TIE.free` .15; the least seen was 4.4 px (tie.cjs). Before, they could touch.
- Fixed: a touch while he juggled stopped the whole page (version 10 only).

## Approved (Dec 26, 07:46)
Ofir on version 11: "And the screensaver looks right now." Build version 11 as it is in docs/saver-show-tools, after the puck's speed fix, in the puck and the web app at one number, held from GitHub until he says or everything is done. Outside the screensaver he has only his eyes; a mouth shows only while he speaks (number 11, the guide).

## Version 12: keep the lights on (Dec 26)
Ofir 08:21: the screen dims and goes off after seconds, "you are going to miss most of the show... a way for you to tell it, keep lights on or something, maybe like a light switch". 08:22: "keep the lights on for the rest of the show or something like that". With today's defaults (screensaver 5 s, dim 10 s, off 20 s) he never gets past his eyebrows; the whole show is about 3.5 minutes.
- `light.js`, two parts. `LIGHT(times)`: the rules, no drawing, the same for both builds. `SWITCH`: the app's own bottom arc in Citrus with a bulb, a switch and the words.
- Taps, as decided 12-25 11:33: on a dimmed show the first tap only brings the light back, and the arc with the switch comes up with it (a dark screen: versions 13 and 14 below) for 6 seconds. A tap on the switch keeps the light on; a tap anywhere else ends the show and goes back to the screen under it. On a show still fully lit one tap ends it, as today. While the lights are kept on, the first tap brings the arc (to turn them off again), the next ends the show.
- Kept on: no dimming, no going off, until the show has come to its end (`show.rounds`), then the usual times count again from there. So it can't stay lit for ever: 3.5 minutes at most.
- OUR PICK, to be confirmed: `once`. The dimming comes when it is due, but the screen goes off only after one whole show since the last touch. Costs up to 3.5 minutes of dimmed light (a fifth of the brightness on the puck) each time it is left alone. Unchecked: off at Screen off's seconds, as today. If he wants it, it's one more row or check in Settings > Screensaver.
- With the screen off nothing is drawn or moved; his eyes fall shut as the light goes.
- In sleep_check(): target 2 only when `!once || shows > 0`; `kept` makes target 0. `saver_held` is `woken`.
- Dark or light on the page: number 11's exact inverse of the base pair; marbles take their own dark color on light, the arc is Citrus turned round. Whether light mode gets built is number 11's question.
- Tests: light.cjs (one sitting, start to end), light3.cjs (taps and waits at random), soak9.cjs, lpic.cjs (the picture).

## Versions 13 and 14: he wakes up tired (Dec 26)
Ofir 08:32: "when he wakes up, he kind of like looks tired and maybe kind of like does tired gestures and maybe stretches or yawns".
- He sleeps only when the screen is off (his eyes fall shut as the light goes). **A tap on a dark screen always brings back the screen that was there, never another one, and never presses what is under it** (touch.c already lets that first tap press nothing). Someone writing their words on paper, checking a payment or showing a code must not lose their place (Ofir 12-25 12:03: "you can just touch the screen to wake it").
  - Fell asleep on Home, or switched on: he wakes up there (below), one tap instead of two.
  - Any other screen, above all words, poems, codes, listening, signing and anything half done: no show of waking at all, only the light and the same screen, as it was. If his eyes are on that screen, one slow blink (`wakeShort`) at most.
  - The same when the show is ended by a tap: back to the screen it started from. So keep that screen alive under the show; don't rebuild it. The light switch now belongs to a dimmed show only.
- `wakeLong` (about 2.8 s), on Home only, when the screen has been off a minute or more (`NAP`), and when the puck is switched on: one eye opens and looks round, sinks again; both shut, a big yawn and a stretch with both fists up; he shakes it off, one blink, eyes open in the middle of Home, where number 11's guide can take over.
- `wakeShort` (0.9 s), after less than a minute: both eyes half open, one slow blink.
- His mouth and hands are only lent for it (`lent`, `awake()`); a part he may not have (check boxes) stays away. A touch ends it at once (`drop()` calls `awake()`), so nobody ever waits. That is the second tap: it presses the circle it lands on as usual; only the first, on the dark screen, presses nothing.
- Waking counts as use, so the screensaver's 5 seconds start after it.
- Tests: wake.cjs (strip), skip.cjs (a tap at any moment of it), wakegif.cjs.

## Version 15: his arms when he yawns (Dec 26, 21:17)
See docs/yawn-arms/README.md. From here on the show's one source is the app's js/circle-show.js (and main/show.c); the preview page is built from it, and the old show.js, light.js, suit.js and lash.js are in saver-show-tools/older-v14.
