# He guides you, dark and light (task 11): the build, 1.1.428
Ofir 08:43: "Just use what's right for each coin. And yes, let's build both." This top part is the settled design, enough to build from. Below it, version by version, is how it came about; where they differ, this part is right. The preview to compare with: he-guides-you.html (version 10).

## The ready parts, in build/ (new files; no file of the app was changed)
| File | Goes to | What |
|---|---|---|
| guide.js | shared/guide.js | all he says, which screen says it, all numbers. The one source for both |
| circle-guide.js | js/circle-guide.js | web: the order of things, his mouth, his words |
| guide_data.mjs | tools/guide_data.mjs | writes core/guide_data.h from the two files above (guide_data.h here is its result) |
| guide.h, guide.c | main/ | puck: the same order of things. No LVGL, no memory asked for |
| guide_lv.h, guide_lv.c | main/ | puck: his words and mouth on LVGL 9.2.2 |
Tests, all passing Dec 26: `node tests/lines.cjs` (87 lines: length, words never to say, names of circles as in shared/menu.js); `node tests/same.cjs` (web and puck run the same 40 stories, 82,378 frames: no difference); `node tests/web.cjs out.png`; `sh tests/look.sh LVB OUT` (the real LVGL with address and undefined-behavior checks: words 6 px clear of every circle, nothing left behind). Pictures: pictures/puck.png, pictures/web.png.
Cost on the puck: a word costs its own label, once. A frame while he talks draws 1% of the glass on average, 13% at most (the 5 frames in which a line fades). His eyes moving up or down are not in that: they are yours.

## Where to call them, puck (main/ui.c)
1. Once: `guide_start(&api)`: on = the setting; seen = a counter per screen (RAM is enough, NVS is nicer: then he stays quiet after a restart too); has = is this circle on the screen (GD_CIRCLE_ID holds the ids of shared/menu.js).
2. When a screen has come to rest, not during the move: `guide_open(GD_S_..., is Home, came from Home, the bottom arc is its own button, no movement)`, then `guide_lv_open(screen, ink, page, circles, n)` with the places where the circles stand, the arc's circle too. GD_S_ names are the functions in ui.c. A screen not in the list: `guide_open(-1, ...)`, he is quiet.
3. When a screen is left: `guide_close()`. The move doesn't wait for him.
4. In eye_tick (33 ms): `if (guide_step(ms since the last) && guide_lv_draw()) guide_press();` (no room: he goes). Then his eyes from `guide_is()`: `up` 0 is where the screen has them (Home: the middle; else the bottom arc, which stands empty meanwhile), 1 is y GD_EYES_Y (-112), radius GD_EYE_PX (20); `nod` px down. Where they look: `guide_look(&circle)`. Eyes redraw only when they move a whole px.
5. `up` above 0: the screen's own name fades out with it (1 - up * 3), and Home's circles, if they reach into the words, make room by `room`.
6. Every press, on anything: `guide_press()`. He is never in the way, and no button waits for him. A tap on his eyes or on the screen's name: `guide_again()`.
7. `held` true (the first three times on screens with a code or a listening bar): the code or the bar waits until it is false.
8. Happenings: `guide_event(GD_EV_...)`: QUIET (listening, nothing heard for 10 s), MISSED (a part didn't come), OTHER_KEY, NOT_PAYMENT, NOT_SEED, NO_MIC, WRONG_WORDS, WORDS_OK, NO_CARD, LET_GO (Hold to sign let go too early).
9. Screensaver or light off: `guide_close()`; coming back is number 10's waking up, then `guide_open` again.
Web, the same, in js/circle.js: `CIRCLE_GUIDE({ on, seen, has })`, `open('web', page id, { home, fromHome, low, still })` (still: prefers-reduced-motion), `step(dt)` in the frame loop, `drawMouth` after his eyes and `drawWords` after the circles, `close`, `press`, `again`, `event`. Ask for frames only while `busy`. `seen` can count in localStorage. For a screen reader: put the line (`line(says).say.join(' ')`) into a polite live region when the phase becomes 'talk'.

## Setting
Settings > Guide, one tap, Off or On; on to start with; Glacier. Off: every screen as today. Settings > Light, one tap, Off or On, beside it; off to start with (dark is today's look). Both in shared/settings.js. Words only, no sound.

## When he speaks
The first 3 times a screen is opened: its line, once "You can always go back with the button below", then its circles one by one, biggest first. After that only when nothing is touched for 6 s, and always at a happening. On Settings and the lists he has one line at most.

## Light mode
- The exact inverse: every circle's two colors change places, and with them the screen it opens into. No new colors. In the preview `setLight()` in src/screens.js, one line. Best done in one place: where a circle's pair is looked up (web: the look of shared/menu.js; puck: the pair from menu_defaults.h with the palette), so nothing else knows about it.
- Screens with a code to scan (every QR screen) stay dark on light in both: many cameras can't read a light code on a dark ground.
- Coins keep their own colors and logos. The other palettes and a color someone made follow the same rule by themselves.
- Contrast, all nine pairs, both ways: 6.4 to 1 or better.
- **His eyes are never flipped:** a light ball and a dark pupil on every ground. On a light ground: ball = the ground mixed 60% toward its own light tone (dome tone), pupil = the ink, and a line round the ball in the ink, 0.1 of the eye wide (1.3 px at least), that stops where the lid is. Balls: Glacier #E3EFF7, Burgundy #F7E5E8, Blue #E5EAF7, Lavender #EDE5F7, Sage #EBF6DE, Citrus #F8F6D6, Indigo #E5E8F7, Silver #F1F1F2, Starlight #F9F1E5. This also goes for light screens and the light bottom arc in dark mode.
- **Shading follows the light, not the color:** the light always comes from the same side. A raised circle has only the highlight on the lit half and only the dark on the other, on pale and dark circles alike. The bottom arc's edge is 16 px, not 7.5% of its whole circle.
- The switch: all changes in one step, no fade, so the puck draws one full picture once.

## Screens he comes with (as settled in the preview)
- **Listening and Hold to sign:** the app's entropy bar, 150 x 8 at y -112, empty part 18% of the ink, 13 px words under it, small eyes (11 px) over it at -139. No line round a pill anywhere.
- **Check before you sign:** Hold to sign has the whole bottom arc, never split; "Don't sign" is a circle at the left edge. While held the bar fills and says Keep holding, then Signed. Let go early: it empties, and he says LET_GO.
- **Signed, the number, a poem and the words:** Back has the whole bottom arc; Next is a circle at the right edge.
- **Address:** 3 rows, the normal letters, the cut where the rows come out most alike, each row stretched to the longest (`inRows()` and `address()` in src/screens.js): 23 px for 34 or 42 letters, 18 for 62. No groups, no gaps.
- **Capital letters:** every address exactly as it is, never changed: bc1 and ltc1 small, base58 (1..., 3..., Solana, Dogecoin, XRP) as made, Ethereum with its own mix. 
- **Home:** Create a wallet and I have a wallet equal, left and right; Settings is the bottom arc, no eyes in it. For 0.8 s after a Back has led Home that arc takes no press.

## To check when it's in (I can do this with you)
Same pictures as the preview at: Home speaking, Create, Check held halfway, Signed, each dark and light; the frame rate while he talks and while he goes up, against 1.1.427; a press on a circle while he talks opens it at once; 50 screens opened and left mid-sentence leave nothing behind.

---

# He guides you (task 11): what the preview has, for building it later. Version 1, Dec 26, 07:58
Preview only. Nothing in the app, the firmware or the repo was changed. Building waits for Ofir's yes, after the puck's speed fix, the map of circles and the show (#10).

Ofir's words, Dec 26:
- 07:43: "his eyes could come up... he could be as if speaking the words, press one of the buttons below or something... and the text could appear, and he could be speaking it out"; "a mentor and somebody that helps you move around the interface and gives you instructions throughout the entire use of this device. So he's not just a fun, gimmicky kind of entertaining thing".
- 07:46: "he should appear only with the eyes... once he speaks something like the instructions, such as click a button to start, then his mouth appears and I guess immediately disappears. So you can see that he has a mouth, but only the eyes stay by default."

## Files
- he-guides-you.html: the page, made by `node src/build.js "7:58 AM"`.
- src/guide-lines.js: **all his lines in one place** (say, look, then, stay, mood), JSON between two marks like shared/menu.js. When built: shared/guide.js, read by the web app, and turned into a C header by a tool like tools/menu_data.mjs.
- src/speak.js: the rhythm of a line, the mouth, the mumble. src/him.js: he himself and what happens on each screen. src/screens.js: the sample screens. src/map.js, face.js, dome.js: copies of number 2's and number 10's code, fitted (map.js), not to be edited in place of theirs.
- tests/: strip, at, flow (presses the real buttons), lines (length, forbidden words, room), cost, soak, gif. They need jsdom and @napi-rs/canvas (NM=folder).

## How he works (our picks unless quoted above)
- He is the same pair of eyes as on Home and in the bottom arc, never a second pair. On Home they go up from the middle. On a screen under Home they leave the arc, which stays empty meanwhile. Deeper, they come from behind the arc. In the arc they have its colors, outside it the screen's.
- He stands where the screen's name stands, so no button is ever covered: the name goes, he comes, and it returns after him. Eyes at y -112, radius 20; mouth under them; lines at y -43 and -18, 20 px, on the 360 circle.
- Order: eyes up 0.5 s, mouth in 0.16 s, words one by one with the mouth (one syllable 0.15 or 0.18 s, a line 1.4 to 2.7 s), mouth gone at once, words stay 4 s (1.6 s where a code waits), then he goes back down.
- He looks at what he means: each button in turn, the words or the address, the button in the arc, or at you. Nothing points and no button moves: that would redraw big shaded circles.
- Buttons work all the time. A tap on nothing sends him away. A tap on his eyes or the screen's name says it again.
- He comes only where there is something to do. On Settings and its pages he says nothing.
- If other parts are switched on in Display > Face, whether they show while he guides is open; the preview has only eyes and mouth.
- Where a code fills the screen he speaks first and the code comes after him. If the phone can't be heard, the code gives way to him and a flat line of what the microphone hears; it moves when the phone is heard.
- On the listening screen the bar he stretches out into (Part 2 of 4) stays as it is.
- Guide off: the screens as today, with their names and the bar's words.
- Settings > Guide, one tap, Off or On. We suggest On to start with.
- Suggested for the build, not in the preview: he says a line the first three times a person comes to that screen; after that only when nothing is touched for about 6 seconds, and always when something goes wrong. Otherwise he gets tiresome in daily use.

## His lines
Two lines, 25 letters each at most, one thing to do. The words are always written on paper. He never shows or asks for the phrase.
home, create, on_puck, on_phone, have, words, poem, number, ready, listen, check, signed, quiet, missed. Read them in src/guide-lines.js. Still to write at the build: spinning a seed, typing words, a word that doesn't match the paper, no microphone, not a payment, wiping.

## Voice (his to pick)
Words only, or a mumble too: a soft voice with no real words, in step with the same rhythm. Worked out from the line, no recording: 22,050 samples a second, one buzz through two vowel tones. On the puck only through headphones (it has no speaker), and never while it listens: the microphone could hear it.

## Cost, measured on the page's own drawing at 360 x 360, 30 frames a second (tests/cost.cjs); not on the board
Middle / busy (1 in 20) / worst frame. First screen: 0.2 / 2.2 / 3.6% of the pixels, 2.5 / 8 / 13% of the 20 px squares. Making a wallet about the same. Signing: 0.1 / 2.1 / 5.2%, 1.2 / 8 / 19%. Not heard: worst 16%, 34%, when the code comes or goes (once).
So lighter than the show. Draw him with the show's painter; draw each word once when it comes; keep the rest of the screen as it is. On his way up he passes over the screen: put back only the squares he leaves.

## Checked
flow.cjs goes the whole way through making a wallet and signing with the real buttons; soak.cjs presses at random for minutes in six runs with no fault, and he always ends quiet; lines.cjs: every line clears the buttons by 9 px or more at 20 px.
The bottom arc shared by Back and the screen's own button (Next, Hold to sign) is as in puck 1.1.425; number 2's rule is that only Back is there, so those two may still move.

# Version 2 (Dec 26, 08:14; Ofir 08:11). It replaces what is said above of the first words, the opening and the mouth
His words: "he should say 'hey there, pick a circle to start'... pick any circle to start"; "the circles should kind of like do their animation, and then like be like clearly on the screen, and then go and slide grow and slide into their position"; "if you've seen them come into view as a circle, which are then pushed out to the side and kind of snap onto the sides, then you know these are circles"; "you should also say you can always go back with the button at the bottom of the screen"; "the mouth was too... too clear. So let's try something else with the mouth".
- **Opening, an addition to today's (src/intro.js; the rest of shared/styles.js opening stays):** everything up to the moment that the ring is the screen's edge is as in 1.1.425. Then, in place of the balls growing straight into the edge circles: in 0.95 s the three balls grow into whole circles with their names, Create a wallet (-83, 25) r 79, I have a wallet (76, 66) r 71, Settings (65, -76) r 59, none touching another or the rim; they stand 1.1 s; then one after another, 0.2 s apart, each grows and slides to its place in 0.6 s, goes 10% of the way too far and snaps back in 0.42 s. The first ball turns from the light base color to Settings' lavender as it grows. Then his eyes come up from below into the middle (they no longer open while the circles move). A tap skips it. With a wallet on the puck Home has more circles: give each a whole place the same way (settle() inside the glass with these sizes, scaled to fit).
- The preview's balls inside the ring only look like the puck's; keep the puck's own.
- **Lines:** home "Hey there, pick any / circle to start."; go_on (Home with a wallet) "Pick any circle / to go on."; back "You can always go back / with the button below.", said once, on the first screen opened from Home, after its own line. Buttons on Home are called circles; what is in the bottom arc is called button, as he said it.
- **Mouth:** no longer the app's line under a smile. Four to pick from on the page (MOUTHS in src/him.js): Small o (starts), Thin line, Dot, Ripple. All are about a third of the old width, 0.11 of an eye thick, in one mixed color 60% his and 40% the screen's, and gone at once after the last word. When he picks one, drop the others.
- older-v1/ keeps version 1. Checks run again: flow, lines (7.8 px or more clear), six random runs. mouths.cjs and gif2.cjs make the pictures.

# Version 3 (Dec 26, 08:16; Ofir 08:15 and 08:16)
His words: "maybe he should be looking at the 3 circles, kind of alternating between them... make some suggestions... if he says tap create wallet, if you don't have a wallet, then he looks at that, and then tap settings if you want to change settings, and he looks at that. So it's context aware, like the whatever he says, his eyes follow." And: "small o".
- **Eyes follow the words:** while he says "Hey there, pick any circle to start" he looks from circle to circle, 0.55 s each. After that he goes through them one by one and looks at the one he names, from its first word until the next line.
- **Suggestions:** `tips` in src/guide-lines.js: for each screen, each circle's id and two lines, with its name exactly as on the circle (lines.cjs checks that, and that no circle is left out). On Home: "Tap Create a wallet / if you don't have one.", "Tap I have a wallet / if you have one.", "Tap Settings if you / want to change things." Every screen of circles in the preview has them.
- **Order on a screen (tour() in src/him.js):** its own line, once "You can always go back / with the button below.", then the circles, biggest first; 1.5 s between two lines, mouth gone in between, he stays up. Any press ends it at once. Home takes about 16 s in all.
- **One place for all he says on a screen** (spot()), so he doesn't move between lines: 17 to 20 px writing, 6.6 px or more clear of every circle.
- **Mouth: small o, decided.** The other three are gone (older-v2/ has them). MOUTH in src/him.js: a ring at 1.72 radii under his eyes, half as wide as 0.16 to 0.3, half as high as 0 to 0.34, line 0.11, 60% his color.
- Cost: talking is as before. Only the opening is heavy, as the three shaded circles grow and slide: up to 15% of the pixels and 42% of the squares.

## Version 4 (Dec 26)
His words: 08:18 "it goes around that thing as the circle as a progress bar. So I don't like that. Let's have the same progress bar as we have for the rest of the app, such as we did in the entropy progress bar."; 08:18 "in the ready to sign and hold to sign, we are splitting that button into two things, and I've never seen that anywhere in our app... it should just say hold to sign, and then we should see like a progress indicator telling us that it's working"; 08:19 "the Bitcoin address is split into... batches of 4. I don't like that... on 2 or 3 lines, depending on what we decided everywhere else".
- **The bar** (`meter()` in src/screens.js, METER): the app's own, from index.html #a_meterBar / #a_meterFill / #a_meterText: 8 high, round ends, empty part 18% of the ink, words 13 px under it. 150 wide at y -112, his eyes (11 px) over it at -139. The same one while it listens (Part 1 of 4, Got it, Play it again) and while Hold to sign is held (Keep holding, then Signed). The outlined pill and its line are gone, and so is the ring round the rim. "Nothing heard yet" has the words only.
- It stands at the top while holding, because the finger covers the button. Let go early: it empties and the title comes back.
- **No split arc anywhere in this preview** (`low`, `side`, `SIDE`, `pin()`): Hold to sign has the whole bottom arc, and the way out is a circle at the left edge, "Don't sign" (our pick: there must be a way to refuse a payment). On the poem, words and number screens Back keeps the whole bottom arc and Next is a circle at the right edge.
- **For the real app and puck** (#4, 1.1.427): puck main/ui.c `arc_split()` is what splits arcs (Check, Next, and Add in a picker); web js/circle.js ARC.split. Hold ring: ui.c hold_ring. Listening: `ring` in screen_listen and HE.bar's ring argument.
- **Address** on two lines with no gaps, 21 letters each, 18.5 px.
- Checked: tests/sign.cjs (new: listening, hold let go early, full hold, both edge circles, guide on and off), lines all fine, flow the same, soak seeds 1 to 6 no errors. Cost unchanged: signing 0 / 2.2 / 4.8% of the pixels a frame.

## Version 5 (Dec 26): dark and light
His words (08:23): "maybe actually we should have a dark mode and a light mode, and they should just be the inverses of each other, possibly."
- Dark is today's look. Light (`setLight()` in src/screens.js) swaps the two colors of every circle, and of the screen it opens into: our pick, because a circle grows into its own color. So Home is #C8D3EA with #1C2840 ink, and the screens inside go on alternating light and dark in both looks.
- The two screens with a code to scan (Listen, Signed) keep dark on light in both, because many cameras don't read a light code on a dark ground.
- Contrast, all nine pairs: names 8.1 to 10.9 to 1; circles on the dark Home 9.3 to 12.3, on the light Home 6.4 (Citrus) to 10.5. None fails.
- Picture: pictures/dark-and-light.png, made by tests/modes.cjs.

## Version 6 (Dec 26)
His words, 08:29: "at light mode, the eyes are also flipped... the white eyes have white... that doesn't make sense for the eyes"; "it looks like the shading is wrong... the QR and ready to sign below, it kind of looks flipped... because of that rounded edge of the button"; "if we're gonna always put a button on the bottom arc area, then we need a button on the bottom arc area, and maybe the settings should be there"; "Let's try 3 rows or even 4 rows".
- **Eyes** (`eyes()`, `EYE()` in him.js; `p.rim` in face.js): light ball and dark pupil on every ground. On a light ground the ball is a lighter tint of it (never white) with a line in the ink, 0.1 of the eye wide, that stops where the lid is. This also changes his eyes on the light screens in Dark, and the small ones in a light arc.
- **Shading, two causes** (dome.js, map.js `rimOf`): (1) pale circles had a dark band all the way round (dome.pale.all 0.6), also on the edge that faces the light, with the highlight inside it: a groove, not a raised edge. Now the lit half has only the highlight and the half turned away only the dark. (2) 7.5% of an arc's own width is 37 of the 48 px that show, so the highlight ran through its name. An arc's edge is now 16 px, as on the circles at the sides. The real app and puck have the same numbers in shared/styles.js dome, js/circle-dome.js and main/dome.c.
- **Settings in Home's bottom arc** (`arc()` in screens.js; both Homes). Create a wallet and I have a wallet are equal, left and right (1.14). It opens by growing up out of the arc and goes back down into it (`cover()`). For 0.8 s after Back has led Home that arc takes no press (PAUSE in map.js), so one Back too many doesn't open Settings. The opening's three whole circles stand to match.
- **Address rows** (PAY in screens.js): 2, 3 or 4 on the page; letters 18.5, 23 and 24 px (while he speaks 18.5, 19, 17). Our pick is 3: letters a quarter bigger, 14 on every row. Picture: pictures/address-rows.png.
- Checked: tests/home.cjs and rows.cjs (new), sign, lines all fine, soak 1 to 6 no errors, cost about the same (first screen up to 19.4% of the pixels a frame while Settings slides down, once).

## Version 7 (Dec 26): letters of one width
His words (08:34): "why do the letters look like they're proportionally spaced?... they don't have the same width for 3 and 4, but they do for 2". Inter was proportional in all three; on 2 rows both rows only happened to be equally long. Now `even()` in src/screens.js sets every letter in a place of 0.61 of the font size, in the app's font for codes (ui-monospace; puck main/mono_*.c, DejaVu Sans Mono), rows aligned at the left. For the puck: mono_14 and mono_16 exist; 3 rows need it at 23 px (and 19 while he speaks), only 0-9 and a-z, A-Z.

## Version 8 (Dec 26)
Ofir 08:36: "Definitely 3 rows." The choice is off the page; Check before you sign is a moment of its own on the left.

## Version 9 (Dec 26): normal letters again
His words (08:38): "I do like the proportionally like spaced letter types... take each of the 3 rows and kind of stretch it out so that they're all the same length... center it in such a way that even if they're different length, they're still centered". This replaces version 7's letters of one width. `inRows()` cuts the address into 3 rows where their lengths come out most alike (not where the letters are equally many); `address()` centers them, or gives the shorter rows a little more room between the letters until all three are equally long. As big as the longest row allows: 23 px for 34 and 42 letters, about 18 for 62. Our pick: the same length. Picture: pictures/address-3-rows.png.

## Capital letters in addresses (Ofir asked 08:39; answered, nothing changed)
Our answer: show every address exactly as it is. bc1 and ltc1: all small and all capitals are the same address, mixed is not valid (BIP 173, which prefers small letters for showing and capitals inside QR codes). Addresses in base58 (1..., 3..., Solana, Dogecoin, XRP): the case is part of the address. Ethereum: the mix is a check against typos (ERC-55).
Possible gain, not asked for: capitals inside the QR code of a bc1 address (42 letters, level L) make it 25 squares wide instead of 29. The puck's qr_into() encodes the text as it is given.
Ofir 08:40: "Same length". Decided.

## Version 10 (Dec 26)
Ofir 08:41: "I do not know what that is, but it should have all the letters". The example addresses are named by kind, and the row choices he has made are off the page.
