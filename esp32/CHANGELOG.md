# Change log

Numbering starts again at v0.0.1, the first version. The earlier v0.1.0 and v0.2.0 builds were test
builds and are not versions. Every save after this bumps the last number (v0.0.2, v0.0.3...).

## v1.1.500 (2026-12-28)

- **The brightness during the screensaver is an arc along the top edge**: swipe left and right on it. The bulb stands under it with a line that says what the light does: Keep lights on, or Dim lights after 30 seconds, with the seconds of Settings; a tap on the bulb changes it. While a finger is on the arc the line gives the brightness. The second smile at the bottom is gone (main/ask.c).
- **The sign of Invert colors is easier to see**: the tiny Home is larger, its bottom arc too, with a thin line round it on every page. Extras > Advanced > Icon as now shows it as Home looks now, instead of after the tap (sign_pic in main/ui.c).

## v1.1.498 (2026-12-28)

- **The sign of Invert colors is a tiny Home**, as in the web app and from the same numbers (sign_pic in main/ui.c).
- **The download speed reads 646 KB/s.**

## v1.1.497 (2026-12-28)

- **The update screen says how fast the new version comes**, under how much of it is here, evened out and said anew every second.
- **Ethereum opens in the blue and white of its coin**, and every coin's circle on Colors is drawn in the pair that its scheme gives (mm_dress_pair in main/ui.c). The gray one that was chosen before becomes the blue one.
- **Create avatar has Random**: a whole new person, all of him first and then his face.

## v1.1.496 (2026-12-28)

As in the web app, from the same shared/menu.js and shared/styles.js.

- **Every color scheme is seven numbered pairs**, and Invert colors turns every pair round.
- **A circle has the same color here and on the web**: a circle that this board doesn't show keeps its place in the count (mm_missing in main/ui.c), and four more menus come from shared/menu.js.
- **One round hand in the whole screensaver** (show_hand in main/show.c).
- **A touch during the screensaver** brings a bulb, a brightness slider and "Swipe up to wake" (main/ask.c). The bulb keeps the lights on or lets them go out. A swipe up from the bottom wakes him; after a touch in the dark he goes on with the light.
- **The small Jonemo builds from this code again** (main/plain.c); its next version comes with updates over Wi-Fi.

## v1.1.495 (2026-12-28)

- **The update screen**: the percent stands higher, with how much has come under it, like 1.2 of 3.2 MB. The bottom arc has his smile, and a swipe up asks before anything stops: Keep updating, Cancel, or Skip this version. The countdown waits meanwhile and the download goes on.
- **A new version is only the newest once it is signed.** It waits in release/next-big.json until GitHub has signed it (tools/sign-release.mjs).
- **One that isn't signed yet is no longer refused**: Jonemo says that it is almost ready and looks again by himself every minute, for a quarter of an hour at most, at the start too. A signature that isn't ours is refused as before.

## v1.1.494 (2026-12-28)

The colors of 1.1.480 are back, as in the web app: they come from the same shared/menu.js and shared/styles.js.

- **The circles take light and dark in turn again**, and so do the pages they open.
- **The whites of his eyes are white, or almost**, whatever the palette: eye_white in main/him.c, for his pictures and for his eyes on every screen.
- **Colors**: Nord, Catppuccin, Solarized and Dracula are back. Random puts on another scheme with every tap. Make your own is every color of the palette, to change one by one. Make a palette is gone.
- **The circles on Colors leave the sign and its name free**, and a name of one long word is no longer cut in two.

## v1.1.493 (2026-12-28)

A circle opens a screen of Jonemo's own, which you come back from. What acts where you are is a sign, as in the web app.

- **Colors**: Make a palette and My colors are back there. A palette named after a coin looks as that coin does, its colors and logo and no name, and the one that is on is bigger than the rest.
- **The screensaver has the colors of the page it comes over again.**
- **These were circles and are signs now**: New poem, another word on the word wheel, another palette, Add and Take away in My colors, the key that takes a letter away in free text, and Play on a recording.
- The signs come from the web app's shared/styles.js sign_icons (tools/sign_icons.mjs, core/sign_icons.h). tests/kinds.sh checks that each circle made by hand leads on.
- **An update over Wi-Fi is counted right before the restart into it**, so Jonemo needn't go on the Wi-Fi again afterwards. Still only the version, and big or small; the restart waits 3 seconds for it at most.

## v1.1.492 (2026-12-28)

Fewer settings, as in the web app.

- **Settings has only what people use**: Flat look, Invert colors and Guide as switches, then Colors, Brightness, Rotation, Sound, Security, Update software and Extras.
- **Colors opens the ready-made palettes at once.** Make a palette and My colors are in Extras > Advanced, and so are Capitals, Left hand and Screensaver.
- **Face and Clock are in Extras.** Every setting keeps the value it had.

## v1.1.491 (2026-12-28)

One screen for a new version, and no waiting before it downloads.

- **New update**: at the start it shows the new version and the one you have, and downloads at once, with how far it is.
- **Downloaded, installing in 10**: once it is there and checked it counts down, installs and starts again.
- **Not now, go Home** is there all the while, and so is a swipe up: nothing changes, and it is there again at the next start. **Skip this version** never brings that one again, only the next. A tap beside them does nothing.
- With **Update by itself** on Ask, Update comes first and nothing downloads before you tap it.
- Look now in Settings > Update software shows the same screen.

## v1.1.490 (2026-12-28)

A new version says so when Jonemo starts, and goes on by itself unless you say no.

- **New update available**: at the start it shows the new version and the one you have, and counts down from 10. Tap nothing and it updates. **Don't update now** asks again at the next start; so does a tap anywhere else. **Skip this version** never offers that one again, only the next.
- **Downloading** shows how far it is, with Cancel. What has come is checked, then **Installing in 5, 4, 3, 2, 1**, with Cancel once more, and it starts again with the new version. Until then the version you have isn't touched. One that came whole and was called off is kept, so next time it needs no second download.
- **Settings > Update software > Update by itself**: Yes does this; Ask shows the same without a countdown and waits for Update; No never looks by itself.
- **It no longer updates while it rests**: a new version always shows itself first.
- **Circles and signs**, as in the web app: a circle opens a screen, and what acts at once is a sign or a switch under the page's name, with no circle round it. The circles collect at the bottom.
- **Settings > Extras > Advanced** has Edge circles, Dome, Shading, Frame rate and Interaction. Each keeps the value it had.
- **The clock is kept in UTC**, with how far from it you set yours. Until you set it, it shows UTC and says so. One that was running goes on showing the same time.
- **Counting updates**: after an update over Wi-Fi, Jonemo tells count.jonemo.com which version it now has, and whether it is the big or the small one. Nothing about you, your wallet or your Jonemo. If the counter doesn't answer, the update isn't touched.

## v1.1.488 (2026-12-28)

Create avatar, on the big Jonemo.

- **Extras > Create avatar**: the same avatar maker as in the web app. Swipe up or down for a part of him (hair, eyes, clothes, shoes and more), sideways for another style, and tap Length, Size or Color to change it. At Moves he dances, jumps and spins. He is kept when you leave.
- **It is the web app's own page**, from the same lines, turned into a program for the device when a version is made. What changes there changes here too.
- **Round cheeks**: on the first screen Create a wallet and I have a wallet are two smaller, rounder circles below his eyes and beside his smile.

## v1.1.485 (2026-12-28)

The big Jonemo has everything new from the web app.

- **At every start** Jonemo looks for a new version, once his Wi-Fi is there. With Update by itself? on Yes he puts it on with no question and shows how far it is; after the restart he says "New version updated" and the number, for 6 seconds. On Ask he shows the new version and waits. On No he looks only with Look now. He doesn't stop anyone who has already gone on to something, and a wallet that isn't kept is never lost to it.
- **Both versions, wherever a new one is offered**: "You have 1.1.478" and under it "You can get 1.1.485".
- **The first screen tells its story**: the opening's balls become his eyes, he looks around, and a hand shows that you can slide a circle. A touch ends it.
- **His smile is the way back.** The circle you came from waits at the bottom with his smile on it, and each page has its own name at its top. A swipe up from the bottom edge goes back too, and on Home it opens Settings.
- **He points with a drawn hand** at the circle he speaks of, and his words stand above his eyes on Home.
- **A quick button at the top of Home**: tap it to invert the colors, or hold it for Palettes, Invert and Edge circles.
- **Edge circles has two sliders**, Size and Gap, with circles that change as you slide.
- **Settings > Display > Held in**: right hand or left hand. For a left hand the circles stand the other way round.
- **Palettes named after coins**, each shown in its real two colors. Shading has a Curve: circles that come out, that go in, or mixed.
- **In his show he mimes**: he feels his way along a wall that nobody sees, and pushes it. When he sets his bow tie straight, it goes where his hands go. The screensaver has Home's colors, and the bulb comes up near the top.
- Fixed: his mouth showed without his eyes on the address screen.
- If the power goes in the middle of an update, the version that runs stays whole, as before. The small Jonemo is updated on jonemo.com/install.

## v1.1.478 (2026-12-27)

A small smile, a hand that points, and the line stories.

- **His smile on Home** is one short line along the circle now, small and gentle, in the color of his eyes. Tap it, slide up on it or push it sideways for Settings, as before.
- **He points.** When he tells you about a circle, his hand comes out, points at it and taps: "Tap here to create a wallet." He starts with the circle that gets you going, and ends with his smile, for Settings. So he does on every screen where he names the circles.
- **Extras > Line stories**, on the web, the big Jonemo and the small one. A fellow who is one unbroken line acts out a poem that is made up on the spot, a new one every time. Tap for another story. A long press leaves.
- **Display > Face** has two more boxes: Show: ears, and Show: phones. They say whether his ears, with the ear buds in, and his headphones come into his show. Both are on to start with.
- **The small Jonemo is about three times as fast**: his eyes, the circles that grow and fall, and the wheels. Its file 1.1.477 had this first.
- Fixed: the small one could start again by itself when its memory ran out, while typing words, on On my phone, on the code of a private key, and with his clothes on Home.
- The two boxes about his show are on the big one only: the small one has no show.

## v1.1.476 (2026-12-27)

He smiles at the bottom of Home, and nothing on the opening frowns any more.

- **Home**: the word Settings and its arc are gone from the bottom. His smile is there, in the color of his eyes. Tap it, slide up on it, or push it sideways: it opens wider and goes along with your finger, and Settings comes up from under it. The round top of the old arc had looked like a mouth turned down.
- When he speaks on Home he speaks with that smile, and it hops when he tells you about Settings.
- His mouth has the color of his eyes everywhere, and one shape everywhere. It sits lower, and so does the bow tie.
- **The show starts with the light on.** The bulb fades in once, with what a tap does, and fades away: tap the bulb for light on or off, tap elsewhere to go back. He no longer begins with a frown.
- **An address**: swipe left or right anywhere over the code for the next address, just as on the numbers under it. Up and down still work.
- Fixed: a first swipe over the code while he was speaking went back instead of turning to the next address.
- The small Jonemo has no show, so the bulb is on the big one and the web.

## v1.1.475 (2026-12-26)

The swap wheel is on both Jonemos.

- **Extras > Swap wheel**, on the web, the big Jonemo and the small one. Sample coins only: nothing real moves.
- Everyone sits at a slot round the wheel, and what each slot puts in lies on the tray inside. Press Spin and the tray turns: everyone gets what lands before them. Several people in one slot split it equally.
- Drag people from slot to slot, or up to the edge to take them out. People, at the top, adds them. 2 to 100 slots.
- It moves one click, as many as you choose, or any number. Or push the tray with a finger and see where it lands.
- Tap a slot to choose its coin and how much. There can be six wheels.
- Fixed: after a page of text was left, the next page still looked at it, though its memory was given back. That could stop Jonemo.

## v1.1.474 (2026-12-26)

The big Jonemo has a voice recorder.

- **Extras > Voice recorder**, on the big Jonemo with an SD card in it. Press Record and it records, with the time, a moving wave and a blinking dot to see; press Stop and the recording opens, to play or delete. It never records unless you press Record, and only while that page is up: Back, or anything that brings another page, stops it and keeps what was said.
- Recordings are circles with their time and day, the longer the bigger, eight on a page. They play in the headphones; put a finger on the wave to go to that place.
- If Jonemo isn't sure of the time, the page asks "Set the time?" once while it records. The recordings made since it was plugged in then get the right time too.
- They are ordinary WAV files on the card, in JONEMO/REC, named by date and time, that any computer plays. An hour takes about 170 MB. When the card is nearly full the page says how much is left, and it stops by itself with everything kept. If the power goes in the middle, at most the last 5 seconds are lost.
- "Erase the SD card?" and "Factory reset?" say how many recordings go with it.
- A card put in, or taken out, while Jonemo is on is noticed on these pages.
- The small Jonemo has no microphone and no card, so it has no recorder. Game, Sing and iPod look and play as before; their words and numbers now come from the same files as the web app's.

## v1.1.473 (2026-12-26)

The web app and both Jonemos have the same Settings now.

- **Two pages to read, under Settings > Security:** Why it is safe, and Phrase or seed?, as in the web app. Swipe sideways or tap a side to turn a page. What they say is written in one place, shared/reading.js, with Jonemo's own words where the web app speaks of the page or the phone. The page about payments is only there on a Jonemo with a microphone.

## v1.1.472 (2026-12-26)

Joining your Wi-Fi is easier when the password was wrong.

- **The page on the phone stays with it.** It says how the joining goes, and when the password wasn't right you type it again right there, with no new code to scan. The code is on Jonemo as well, for a phone that has fallen off.
- The sleeping sounds, which were switched off on Dec 25, are out of the software too.

## v1.1.471 (2026-12-26)

He stretches the way people do.

- When he wakes up after a long time in the dark and yawns, his arms come up from below, go straight out to his sides, 25 degrees up, tremble there for a second and drop. Before, two fists went straight up.
- He has arms for this, drawn with the same line as his hands, and only while he stretches.
- The same in the web app and on both Jonemos. A touch still wakes him at once.
- **The screensaver's times**: it starts 20 seconds after the last touch, the screen dims at 30 and goes dark at 40, also in the middle of his show (until now only after a whole one; the bulb keeps the lights on to the end); with a QR code on it none of that before 50. A time you set yourself stays. Before: 5, 10, 20 and 30.
- **Game and iPod in their right colors**: each page is now in the same two colors as its circle on Extras. The iPod had grays and a blue of its own; its wheel is dark violet now, its little screen the same pair turned round. In the Game the balls come in all the palette's colors, light and dark in turn, and never in the page's own.
- **Sing**: its gates stand clear of the page. One in the page's own color could hardly be seen.
- **Shading**: its wheels turn as smoothly as those on Screensaver, and the shading follows them. The big Jonemo only.

## v1.1.469 (2026-12-26)

The big Jonemo updates itself over Wi-Fi.

- **Once.** Settings > Update software > Wi-Fi: scan the code, pick your Wi-Fi on the phone and type its password. It stays on Jonemo.
- **By itself.** While it rests in the dark on Home, it looks for a new version every six hours, loads it, checks it, and restarts into it. A touch stops it; it goes on later. "Update by itself?" can also ask first, or leave it to Look now.
- **Only ours.** It takes a version only when it is signed with your key and arrived whole, and only a newer one.
- **Safe.** The old version stays beside the new one. If the new one doesn't start well, the old one is back by itself, and after two tries it leaves that one alone.
- **Your wallet.** Settings and a kept wallet stay. With a wallet that isn't kept, it waits, since a restart would clear it.
- Wi-Fi is on only for this, and off the rest of the time.
- The small Jonemo has room for one version only, so it keeps to jonemo.com/install.

## v1.1.468 (2026-12-26)

Pick any color from a globe.

- **Color globe.** Settings > Colors > My colors: tap the big color and it opens into a globe of all colors. Turn it with a finger, flick it, or tap a color to bring it to the middle. The bar at the right goes from vivid to gray. The page has your color all the while, and Back keeps it. It takes the place of the ring of 26 colors.
- **Shading.** Settings > Colors > Shading: how strong the light side, the dark side and the fade of the page are, 0 to 150 %. 100 is as it was, and stays the start.
- **Palettes.** With one color of a palette changed, every other page and circle keeps its own.
- **Small Jonemo.** It has the globe too. Shading is left out there, since its circles are flat.
- A page that opens out of a round button no longer leaves a second copy of that button behind on the way.

## v1.1.467 (2026-12-26)

The big and the small Jonemo now come from one code, with one number.

- **Wi-Fi.** It said "Wi-Fi did not start" because too little of the chip's own memory was left for it. What is only needed now and then moved to the outside memory: 97 KB are free now, in place of 59, and turning Wi-Fi on takes 30 of them before its network even opens. If it ever fails again, the screen says in small what failed, and About does too.
- **Update software.** The menu for updates over Wi-Fi isn't ready, so it doesn't show any more: Update software goes straight to the page that takes a file, and back to Settings.
- **Headphones.** He never wears headphones over his ear buds: he takes the ear buds out first, then the cap goes up and the headphones go on.
- **Balls.** In the screensaver a ball bounces off what is really there: his eyes, his brows, his hair, the cap or the headphones' band.
- **Shading.** The glass's shading lies over him and the balls, so he is on the screen and not above it.
- **Home.** The bottom arc says Home in letters, in place of the bent bar.
- **Small Jonemo.** The circles fall, and Rotation's 0 is what was 270, as in its 1.1.466.
- A thin line of hair that stuck out beside the cap is gone.

## v1.1.458 (2026-12-26)

It's Jonemo everywhere now, and it knows your key.

- **The name.** "Jonemo" in place of "puck" on every screen, on the pages it shows a phone and in the names of its files: this one is jonemo-big-v1.1.458.bin. An SD card gets the folder JONEMO; one with the older folder is still read.
- **Your key.** The public half of your signing key is in, for the updates over Wi-Fi that come next.
- **Update software.** Its codes look like every other code, with no square around them, and his eyes stand clear of the words.
- **Safer first start.** A new version counts as good only after it has run for eight seconds; one that doesn't get that far gives way to the one before.

## v1.1.452 (2026-12-26)

A pad with four arrows in the bottom arc, which grows under a finger, as in the web app, and the poem's two circles in the arc's corners.

- **The pad**: main/roll.c, numbers from shared/styles.js arc_pad. An arrow for every way that something moves, the page's name between them. An open coin: left and right its addresses, up and down the coins. The word list: left and right the letters, up and down the words. Poems, words to write down, a word to change, the letters to type with and the list under Face: up and down.
- **Swipe or tap**: a swipe moves things with weight; a tap on an arrow goes one step, on a text most of a screen; a tap on the name goes back. An arrow at its end is faint. The arrows come once the arc has risen.
- **It gets bigger under a finger**, and what stands over it makes room: ui.c pad_lift(). With no pad the arc is as low as it was.
- **A tip** after a page's own line, the first time there is a pad: "Swipe down here to move around."
- **The poem's two circles** rest in the two corners of the bottom arc, as they fall in the web app, as big as there. The line that a word can be changed stands between them, always whole. A long poem goes by under his eyes, not behind them.
- **The letters round the edge** move more smoothly: those that are not in view are no longer drawn along.

## v1.1.450 (2026-12-26)

Jonemo has a new look, a code is in the center of its circle, and every coin opens in white on its own color. Everything the web app got since 1.1.447.

- **His look**: windblown hair, and with it a baseball cap or none, each with big round headphones, ear buds or neither. tools/looks.py makes all of it from the drawing he picked, for the puck and the web app at once. Settings > Display > Face has nine check marks now, and slides under a finger.
- **The screensaver** goes through all six looks, over three shows: main/show.c, dress_up(). It has the act with the ear buds, the cap that flies up while the headphones go on, and the eyelashes that he bats a few times and loses.
- **Open coins**: each coin's screen has its marble's own two colors, the code and the private key's code too. The colors are one list for both, in shared/styles.js coin_colours.
- **His eyes are a little lower** at the top of a screen, below the shine at the edge. ON THE PHONE and ON THE PUCK stand under them.
- **The poem's screen is turquoise** with dark writing, the other way round when Dark mode is switched, and its bottom arc and the circle that takes the poem are its inverse. One setting, poem.pair in shared/styles.js, to change at any time.
- **What he says about the bottom arc**: 
- main/roll.c, what will move a page from the bottom arc, is in but switched off (arc_wheel.on in shared/styles.js): its new look comes next.
- **One pair of eyes**. The sign for Home is a small bar bent along the rim. His eyes stay on the middle line of every screen or away, never beside a code. Where they may be is one list for both, in shared/styles.js hover.
- **The code of an address is in the exact center**, its squares as large as before, and the address over it.
- **The opening**: his eyes come once and stay the same ones all the way to Home.
- **The bulb** has no filament, and Dark mode is in his show too.
- **On my phone** shows a code that opens jonemo.com.
- **Sent?**: a line of its text could peek out from behind the circles. Mended.

## v1.1.447 (2026-12-26)

His eyes in the middle of the first screen, a clock, and everything the web app got since 1.1.442.

- **"Can you see this?"**: his eyes stand in the center, where Home has them, and a ring along the edge fills over the 10 seconds. "Screen setting 1 of 2" is above, the round button Tap here below, and a tap anywhere says yes. On the microphone's screen the eyes stand over the words.
- **The clock**: asked at the first setup, after the microphone, and under Settings > Display > Clock, on four wheels. It starts at the hour this file was made. The puck has no battery, so without power the clock stands still: it saves the time every half hour and when the screen goes dark, and goes on from the later of the two.
- **A poem's word changes where it stands**: a tap brings another at random, a finger up or down rolls through all that fit, and a hold opens the big wheel, five words tall, with a circle Random word.
- **A text longer than its place** scrolls under the finger, with a round down arrow and a mark at its end. The bar on the right edge is gone.
- **Settings > Interaction** is one page: four wheels as on Screensaver, and a ball that drops with every change and every tap, so that you see what a number does.
- **Dark mode in Settings** has the bulb of his show: lit in light mode, its outline alone in dark mode.
- **Rows of text** are about equally long on every screen, and none comes near the shaded edge. The rule is the web app's own (main/rows.c): 4,000 texts broke at the same places in both.
- **No circle rests on a text**, on any of 60 screens: in dark and light mode, in capitals and flat.
- **Update software** could stop the puck when Wi-Fi had failed to start once and the page was opened again. Mended.

## v1.1.442 (2026-12-26)

He dances on the puck. His whole show from the web app plays here now, and he looks the same everywhere.

- **His show is the screensaver**. After 5 seconds without a touch the circles fade away round his eyes, the eyes move to the middle, and then the rest of him comes, one thing after another: eyebrows, mouth, lashes, nose, hands, bow tie, hat, headphones. He juggles, lifts his hat, does tricks and dances, a little wilder each time. A tap on his eyes on Home starts it with the dancing. The circles that floated about are gone.
- **How long it takes.** A whole picture of him takes 20 thousandths of a second in an emulator of the chip, so about 50 a second. Both halves of the chip draw him, from the same list of shapes as the web app: 93 poses were compared with it, and 18 runs of the whole show, step by step.
- **Touching him**: the first touch brings back the light and shows one switch, a bulb: lit, with a Y in it and five rays, the lights stay on until the show ends. The next touch goes back to where you were. Dark mode isn't in the show, only in Settings.
- **He wakes up tired** when the puck is switched on, and after a long time in the dark.
- **How he looks**: a bow tie, a plain hat with its own check mark in Face, squarish headphones, no jacket and no earphones. The band of the headphones is taller now, so that it stands clear of his face, here and in the web app.
- **His eyes are at the top of every screen**, shut while the screensaver waits. On Seed deleted they had no bottom: a smile pushed the lower lids up. Mended in every mood.
- **He is your guide**: on a screen that needs it he says in a few words what to do. Settings > Guide turns it off.
- **Dark mode** in Settings: off, the two colors of every circle change places, and dark circles have the same shading as pale ones. Before, a dark circle had just a thin ring: Game and iPod.
- **Swiping up on the arc at the bottom always goes back**. A quick swipe was lost when the finger was gone before the screen had asked twice.
- **Settings has bigger circles**, from 37% of the screen to 55%, the most that fits with its name. Where they stand is worked out during the opening, so that Settings opens at once.
- **The circles stay still while you make a wallet**, and come straight back at a touch everywhere else.
- **On my phone** shows a code that opens the web app.
- Not in yet: the clock, the Interaction page with the falling balls, the big wheel for a poem's word, and a long poem that scrolls.

## v1.1.427 (2026-12-26)

All screens are one map of circles now, Back is always at the bottom, and his eyes are never flipped.

- His eyes have a light ball and a dark pupil on every screen. On a light screen the ball is a lighter tint of that screen, never white, with a thin line round it in the color of the words. Also the two small eyes in the arc at the bottom.
- A map of circles: what you tap comes over the screen, the screen it came from sinks into the arc at the bottom, and going back is the same move the other way. Back is always there, at the bottom, with the name of the screen it goes to. No arrows, no small round Back.
- Settings has moved from a circle on Home into the arc at the bottom. It comes up out of it and goes back down into it.
- Every rounded edge is 7.5% of its own circle: the screen, the marbles, the circles at the edge, the arcs and the coins.
- The arc at the bottom looks raised, not sunk: light circles had a dark band all the way round, also on the side that faces the light, and the edge of an arc was so wide that it ran through its name.
- Listening for a payment shows the app's own progress bar, the one from mixing a new wallet, with his eyes over it. The ring round the button is gone. Every other wait shows the same bar.
- Hold to sign is one button, the arc at the bottom. The bar fills while you hold, and Don't sign is at the left edge. Nothing is called Ready to sign any more.
- A payment's address stands on three rows, all the same length, in the letters of the rest of the puck, with no groups of four. Capitals are as each coin has them, letter for letter: 32 addresses of all 16 coins were compared with the web app.
- Addresses has all the coins from the start, with More coins as a circle above it that opens when you pick a coin up. An open coin has two carousels, the coins at the top and its addresses at the bottom.
- An address and its code are worked out by the chip's other half, so turning from one to the next doesn't wait for them, and nothing is worked out beside a move between screens.
- Short stops are gone: opening Addresses took 0.43 seconds before anything moved and takes about 0.1 now, and the pauses after an address opened and on the way back are gone. At the start of a move the name of a screen showed double for a moment. That is gone too.
- Listening for sound took 4.2 MB, more than half of the puck's memory, and with much of the rest in use it could crash as it started. It takes 2.5 MB now, for the same messages, and if there is ever too little room it says so in place of crashing. Found by a test that taps the puck wildly, before anyone met it.
- The screensaver's 5 seconds start once Home is there. They ran from power on, so with nothing touched the circles floated away a second after the opening.

## v1.1.426 (2026-12-26)

No more freezing, and smooth again. Given before it went to GitHub.

- The freeze (on Sign a payment, in the opening): since 1.1.425 the chip's second core sends the pictures to the screen, while the signal that a piece has gone still came to the first. In the maker's own code for the wire (ESP-IDF 5.4.2, mended in later ones) the two can then end up waiting for each other for ever, on any screen, by pure chance. A model with that very code stuck within 101 and 300 pieces, and never in 332,000 with both on one core. Now they are on one core.
- Nothing about the screen waits for ever any more, and LVGL no longer stops for good when one of its checks fails. A main loop that stands still for 12 seconds makes the puck start again. Settings > Extras > About then says what it was: "Last crash", how long after the start, and two numbers for the place in the code. Never what was on the screen.
- Smooth: a marble or coin with the dome was drawn through LVGL's own way to make pictures smaller, which took half of all the time since 1.1.423. Now it goes straight into the picture. In an emulator of the chip, a picture of Home with everything moving took 73 thousandths of a second in 1.1.425 and takes 19 now; going from one screen to the next went from about 50 to about 27, and less on the board, where both cores draw at the same time.
- The next picture is made beside the one that is still on its way, so nothing waits, and no half of one mixes with the other: that was left of the saw blade. What changed goes down the glass in one pass.
- The short stops are gone or much shorter: a coin's shading took up to 200 thousandths of a second to work out, eight times what it takes now, and where circles come to rest is kept from the last time. Home's own places are worked out before the opening starts.
- The chip's own fast memory was nearly full, less than 1 KB left at times. Tables that don't need it have moved out: about 80 KB more is free.
- No snow at power on: the screen's memory is cleared first, and the light comes on, softly, once the first picture is there. The light used to come first, in every version so far.
- He starts with only his eyes, no eyebrows and no mouth. A puck that still had the old start gets that too, once; a choice made on the Face page stays.

## v1.1.425 (2026-12-26)

A growing circle has a smooth edge.

- Why it looked like a saw blade: each picture was sent to the screen in nine strips, one after another, side by side on the panel. The screen kept showing itself in between, with some strips new and the rest old, so the edge of a moving circle had a step where they met, 4 to 7 pixels on average and up to 11, in 8 of 10 pictures the screen showed (worked out on a computer, tests/host/panel).
- Now a picture is finished first and then sent in one go, in 13 thousandths of a second, in the order the screen shows its rows. The next one is drawn meanwhile. Everything that moves goes this way: marbles, circles, the opening, the games.
- Both halves of the chip draw the way from one screen to the next, each one strip after another, so there are more pictures a second.
- Going from screen to screen takes 1.28 seconds in place of 1.6, and the arcs and marbles come in a fifth faster too.
- A circle on top hides the shading of the one below: the shading round the glass belongs to the screen, and circles, arcs and marbles lie over it with only their own. The circle that comes in keeps its rounded edge until it is the screen.
- Going back, the arc itself comes over; it no longer leaves a copy of itself behind on the old screen.
- Each of the 12 coins with a white logo turns into its own white when tapped, a breath of its color.
- Settings > Circle size is called Edge circles: how big the circles at the edge are.
- Mouth is one switch, and he smiles and frowns by himself now and then. A saved Smile counts as on.
- The opening's ball rests on the ring for 1.1 seconds, as up to 1.1.417, in place of 1.5.

## v1.1.424 (2026-12-26)

The map of connected circles: every screen is a circle, and the ones it leads to stand round it.

- On Home, and for the main choices of Display, Colors and Extras, the circles peek in from the edge of the glass. Tap one, or pull it in with a finger: it slides over and becomes the screen, in 1.6 seconds.
- Back is an arc on the side you came from, not always at the bottom: tap it, or pull the page away from it. Where a page needs its room, as with a QR code, the arc stays at the bottom.
- Nothing hides first: the new circle covers the glass, and only then do the arc and the edge circles push in and the others drop in and settle.
- Settings > Circle size: S, M, L for the circles at the edge. It starts on L.
- His eyes look where you touch and stay there for 6 seconds, then wander. The small eyes in an arc do the same. On Home he is in the middle.
- He starts with eyebrows and a mouth, everything else off; what was chosen on the Face page stays. Mouth and Smile are one choice there: No mouth, Mouth, Smile.
- Arcs are rounded on both sides, like a thick coin. The rounded edges are 10% of a coin's width, 7.5% of the screen's and 5% of an arc's.
- Add coins is called More coins again.
- Make a poem no longer uses more working memory than the puck sets aside for it.

## v1.1.423 (2026-12-26)

The dome: the round screen looks curved round its rim, in each screen's own color, and so do the marbles, the coins and the bottom arc.

- Settings > Display > Dome: Off, 1x, 2x, 3x, picked in its marble. It starts on 3x. The rounded edge is 12.5% of a coin's width and 6.25% of the screen's. Flat look turns it off.
- QR codes and addresses keep their plain colors: no square of a code changes at any strength.
- One carousel, the Screensaver's, for everything that turns: the times, Gravity, Fall time, Elasticity, Rotation, changing a word of the poem and finding a word. The word list still shows five words at a time, everything else three.

## v1.1.422 (2026-12-26)

The bottom arc reaches all the way to the edge of the glass: the thin line of the screen's own color under it, there since 1.1.409, is gone on every screen.

## v1.1.421 (2026-12-26)

No arrows anywhere, and Home is just his eyes and the marbles.

- The bottom arc shows only where it leads: the page's name, or the two eyes for Home, in the middle. Tap it, or swipe up from it.
- The address screen's two arrows, the iPod list's and My colors' two arrow buttons are gone. Addresses still move up and down with a finger. In My colors the whole palette stands as dots over the big color: swipe sideways, or tap a dot.
- Home has no Welcome and no arc; the marbles rest on the glass's rim.
- A tone of its own for every circle that looks domed is built in, but switched off, with nothing about it on any screen: it waits for the look of the coins' edge.

## v1.1.420 (2026-12-26)

The same as 1.1.419 apart from the version number: this release mends four pages of the web app.

## v1.1.419 (2026-12-26)

In the opening the first ball comes to a full stop on the ring again.

- It lands, bounces, and then lies still on the ring for about 0.7 seconds; only then does it drop in, as a movement of its own. In 1.1.418 the slower fall had left it only a moment there. The rest of the opening is as it was.
- tests/host/render11/rest.c measures the stop: its place on the glass may not change by a pixel.

## v1.1.418 (2026-12-26)

He can wear headphones, earphones or earbuds, as in web app 1.1.418, and the opening can be followed ball by ball.

- The opening: the ball falls slower, settles on the ring and drops into it; then each colored ball slides out from behind it, one after the other, growing as it comes. It takes about 4.4 seconds, a little over a second more than before.
- The balls become Home's marbles where they are, in the same colors: the colored ones are Create a wallet and I have a wallet, the first one is Settings. They grow in half the speed, and his eyes open as Home arrives.
- Face has three more check boxes: Headphones, Earphones and Earbuds, one pair at a time, all off to start with. The list scrolls under him.

## v1.1.417 (2026-12-26)

An address stands straight on its coin's color, one below the other, and every coin has its own logo's colors, as in web app 1.1.417.

- Tap a coin and the whole screen is that coin's: the QR code, a quarter bigger than before, and all the letters of the address, with no circle round them. Swipe up for the next address, down for the one before; a small arrow shows where there are more.
- The coins have the colors of their official logos (docs/coin-colors.json), and Add coins turns a tapped one to its inverse. An address screen is always dark on light, so that every phone reads the code.
- The round cards that turned are gone, with their code. Sizes and colors: shared/styles.js addresses and coin_colours.

## v1.1.416 (2026-12-26)

He can wear a jacket, a shirt and a tie, and Face is one page of check boxes, as in web app 1.1.416, from the same shared files (boxes in shared/menu.js face, shapes in shared/styles.js clothes and checks).

- Settings > Display > Face: a check box each for eyebrows, eyelashes, nose, mouth, smile, shirt, tie and jacket, with him at the top, changing as you check.
- Only his eyes are on to start with. A part you switched yourself before stays as you left it.
- On Home his clothes are behind the marbles, and they are put away while he stretches out to tell something.

## v1.1.415 (2026-12-25)

He makes faces, and he stretches out into a bar to tell something short, as in web app 1.1.415, from the same numbers (shared/styles.js face, moods and bar).

- His face stands over the title on screens that say how something went or ask for care: pleased, careful, puzzled, or working while the seed is made. The words are all still there, a little lower.
- While the puck listens, he comes in with "Part 2 of 5" and a line that fills round him, or "Play it again" when a part was missed, in the place of the line that was there.
- On Home he tells "Wallet ready" and "Payment signed" once, when no marble is in the way.
- "Hold to sign" sits a little higher in its arc, clear of the screen's edge.

## v1.1.414 (2026-12-25)

The bottom arc says where it leads, and he has eyebrows and eyelashes, as in web app 1.1.414, from the same shared files (names in shared/menu.js, looks in shared/styles.js bottom_arc and face).

- The arc shows an arrow and the name of the page it goes back to, in that page's color, or two small eyes when it leads Home. A long name gets smaller letters, and an arc with a second word (Next, Use, Add, Hold to sign) is cut a little right of the middle so that the name fits.
- Eyebrows and eyelashes, and a nose and a mouth that start off: Settings > Display > Face, one tap each, with him at the top. Asleep, his lashes point down.

## v1.1.413 (2026-12-25)

Addresses are round cards on a carousel that turns both ways, as in web app 1.1.413, from the same shared values (shared/styles.js carousel, turned as its wheel).

- Each address is a circle with the coin's logo, the number, the QR code and the address inside it. The next ones show at the sides, above and below, and only the rows that change are drawn.
- A warning on Check before you sign is a round card too, in place of the one with corners.

## v1.1.412 (2026-12-25)

The eyes close like someone asleep, and the wheels show more of the next number. As in web app 1.1.412, from the same shared files.

- One eyelid from above that rests low, for a blink and for sleep, drawn by eye_lids() from shared/styles.js eyelids.
- Number wheels are less dark at the sides: shared/styles.js wheel, ink_full_deg 40 and ink_none_deg 70. Sizes and spacing as before.

## v1.1.411 (2026-12-25)

Each Screensaver time counts from the last touch, and the first tap only brings back the light. As in web app 1.1.411, from the same shared files.

- Start screensaver, Dim screen and Screen off each count from the last touch, in any order, the lowest first. Show QR, once Extend QR time by, holds all three back while a code is on the screen or the puck is listening.
- New defaults 5, 10, 20 and 30 seconds. Times saved before are carried over once: a changed one becomes the sum it stood for, one at its old default takes the new default, and Off stays Off.
- On a screensaver gone dim or dark, the first tap brings the light back and the second ends the screensaver.
- Hearing the phone, and humming in Sing, count as using the puck, so the light stays on.
- Two old settings screens that nothing opened any more are gone from the code.

## v1.1.410 (2026-12-25)

The bottom arc's whole circle is part of the zoom. As in web app 1.1.410, from the same shared files.

- A second circle, of the bottom arc's own size and place on the marble (shared/styles.js bottom_arc), grows with the tapped marble and runs past the glass until only the arc is left. The next screen's arc is then in place already, and only its arrow fades in.
- Zooming out runs it backwards. The Game, Sing and iPod have no bottom arc, so they zoom without the circle.

## v1.1.409 (2026-12-25)

Marbles settle in 1 to 2 seconds, wheels look round, and Gravity is back. As in web app 1.1.409, from the same shared files.

- Physics: Fall time 0.5 s, Elasticity 0.5 and Inertia 1 to start with. Rests, rolling and settling go by the fall time (shared/styles.js motion: rest_hop, settle_falls), so a pile settles in 1 to 2 seconds. A throw keeps the finger's speed while gentle and is held back more and more when fast.
- Settings > Interaction > Gravity. It and Fall time turn one saved number, fall_time, in hundredths of a second; an older saved "fall" is taken over. A small marble drops beside the wheel after every change.
- Wheels: each number is drawn column by column on the round surface of a drum, as shared/styles.js wheel says. It is one small picture for each wheel instead of five turned labels, so there is less to draw.
- Screensaver settings: Start screensaver, Dim screen, Screen off, Extend QR time by, the wheels in the middle and "seconds" beside each.
- The screensaver runs in a slow world of its own and sets its pace so that a marble meets another about once every 1 to 2 seconds, on a full screen too.
- The bottom arc: its curve was a true circle, but it ran into the glass's edge, so it looked bitten off. The circle's own color now stays as a thin line all the way round, across the arc too, as in the web app since 1.1.402.
- Shut eyelids have the page's exact color; only the thin line where they meet shows.
- The address cards are shaded as they turn, and mixed pixel by pixel so that no stripes show. All 32 codes still read.

## v1.1.408 (2026-12-25)

The same as 1.1.404 on the puck; the web app shows its version in the corner again.

## v1.1.407 (2026-12-25)

The same as 1.1.404 on the puck; in the web app, paying with the puck stays in the circle.

## v1.1.406 (2026-12-25)

The same as 1.1.404 on the puck; in the web app, everything under Settings now stays in the circle.

## v1.1.405 (2026-12-25)

The same as 1.1.404 on the puck; the web app got a new way to change a word of the poem, as the puck has it.

## v1.1.404 (2026-12-25)

Marbles that fall like marbles, and the screensaver is back.

- One steady gravity from the moment a marble is let go, the same as in the web app: 1 second from the top of the circle
  to the bottom. The marbles in the Game fall the same way.
- Settings > Interaction: Inertia, Fall time (0.1 to 4 seconds, in place of Gravity) and Elasticity (0 to 1, the share of
  its height a bounce gives back; starts at 0.4, and 1 loses nothing).
- The screensaver is back: the eyes shut, then the marbles of the screen bounce around with an Elasticity of 1 until you
  touch it; then they slow down and sink to the bottom. Screens with words or codes only dim, as before.
- A coin goes into Add coins when it is dropped there or thrown at it, and flies over the coins in between.
- A thrown marble always comes back. Values: motion and saver in shared/styles.js, fall and elastic in shared/settings.js.

## v1.1.403 (2026-12-25)

Addresses on a carousel, and settings that switch with one tap.

- An address screen is a carousel, the wheel of the Screensaver settings: the coin's other addresses
  stick out, shaded, at the left and the right; swipe up or down for another coin. Arrows at the sides of the code show
  where there is more. The coin's icon and the address's number are at the top. Only the code in front can be scanned.
- The private key's eye is a marble. It asks first, as before.
- Flat look, Letters, Frame rate and Forget on restart switch with one tap of their marble, with the state under the name
. Flat look and Letters change the
  marbles where they lie. Which marbles are toggles is in shared/menu.js.
- Turning Forget on restart on deletes the seed kept on the puck, so with a seed kept it asks first. It used not to ask.
- The size, the colours and the turn of the carousel, and the coins' colours, come from shared/styles.js.

## v1.1.402 (2026-12-25)

Two eyelids that shut together.

- The eyes have two lids like visors, one from above and one from below, that meet in front, for a blink and
  for falling asleep and waking. The shape, the colours and the times come from shared/styles.js, as in the web app. The
  lids are drawn once for both eyes, and only while they move.
- The stroke round the circle in web app 1.1.402 is not needed here: the glass is the edge.

## v1.1.401 (2026-12-25)

One bottom arc, coins you drop, and marbles that lie still.

- The bottom arc is one size on every screen, the size Sound test had. It comes from shared/styles.js, and no screen can set its own any more. Buttons and words above it moved
  down with it, and "Hold to sign" fits its half.
- Settings > Interaction holds Inertia and Gravity. Gravity was called Attraction; its value is kept. Letters
  stays under Display.
- The iPod has no Back on it, so all of the wheel can be pressed; a long press exits, with the games' pop-up.
  The wheel has its play mark again. Turning the wheel never counts as a long press.
- Jitter under Addresses: the marbles, not the
  drawing. Packed close, they kept bouncing off each other by a hair until a 2.8 second limit stopped them, more so the
  longer a frame took. On every screen of marbles a slow touch no longer bounces, a slow frame moves them as a fast one
  does, and a pile at rest stands still, as in the Game since 1.1.398.
- Addresses starts with Bitcoin, Ethereum, XRP and Solana. Add coins, in place of Choose coins, has the others: tap as many
  as you want, a picked one turns light, then Add. Coins chosen before are kept.
- Drag or throw a coin into Add coins and it falls in, off the first screen. It waits under Add coins. A coin
  that only rolls against it stays, and so does the last coin.
- An address has one code, with no big one behind a tap. The codes of all 16 coins were read back right.
- Marbles no longer come to rest over a screen's title.
- Colors > Palettes: no ring round the palette that is on. Its name shows in full, the others are grayed.

## v1.1.400 (2026-12-25)

Smoother motion: what held the picture up is out of its way.

Found by reading how a frame reaches the screen. Four things made frames long and uneven:

- The screen sits turned by 90 degrees on this board, and a turned picture took a slow road: drawn in the slow outside
  memory, read back sideways, sent as one rectangle round everything that had moved, with nothing else done until it
  had gone. Now each piece is drawn and turned in the fast inside memory and goes out while the next is drawn. Angles
  that are not a quarter turn send only what changed, too.
- The touch chip sleeps when nobody touches it and then doesn't answer. Every ask, 60 times a second, waited for it and
  wrote error lines to the USB log, in between frames. A task of its own on the other core asks it now, without the log.
- The marbles and the picture ran on two clocks, 16 and 15 ms, so now and then a frame showed no step, or two. Each
  step is now drawn at once, one step a frame, in the menus, the Game and Sing.
- Sing waited for the microphone before each frame. It listens on the other core now.

Also: the big word tables of the poem moved to the outside memory and the picture's strips are 40 lines, which leaves the
inside memory, nearly full before, to the drawing; the cache for code is 32 KB, was 16; the page's sheen is laid in
wider strips.

- About shows how smooth the newest motion was, for the menus, the Game and Sing: frames a second, the time a frame
  takes, and the slowest one. Play first, then look. Display > Frame rate also shows the time spent drawing each frame.
- Display > Attraction works in the Game too.

## v1.1.399 (2026-12-25)

A flat look you can switch on, and plain address cards.

- Settings > Display > Flat look: On, every screen, marble, button and
  the bottom arc is one plain palette colour, with no sheen or shading. It changes at once. Off, the look so far, is
  how it starts. The setting (key "flat") and its marble come from the app's shared settings and menu files.
- An address and a private key are on one plain colour from edge to edge. They had been fading into the colour of the
  coin's marble, which also left a square showing round the code.
- Letters and Flat look are one shared screen part.

## v1.1.398 (2026-12-25)

A Back you can see and use on every screen, steady marbles, and the newest notes.

- Back: on every screen opened by tapping a marble, the bottom arc had stayed
  below the glass, so Settings, Create a wallet and some fifty more had no Back. The arc now rises by itself on every
  screen, and Back always goes exactly one screen back. The rule and the short list of screens without it are in the
  app's shared/menu.js (bottom_arc.no_back), and a screen that is neither on the list nor has a Back gets one by itself.
  Cancel, OK, Hide, Not yet and Home buttons are gone; Back does their work.
- Game and Sing have no arc: a long press leaves to Extras, one screen back, and "Long press to exit" shows for two
  seconds when they open. The iPod has the arc.
- Game: the marbles no longer shake. They move by the real clock, small touches don't bounce, and once they lie still
  they are left alone.
- Marbles you move drop back down when you let go; a thrown one slides first. The Welcome
  arc can no longer be dragged, and touching it moves nothing.
- Sing: the little marbles lie at the bottom while it is quiet and are blown up by your voice, the louder the higher
  and the bigger; before, a soft hum hardly moved them. Your marble follows the note more smoothly.
- Palettes: a new palette now colours the screens already open too, and each palette's marble shows that palette's own
  colour, as in the app. The one on now has its ring when the screen opens.
- Going back, the screen shrinks into its marble more slowly and gently at both ends: 560 ms, was 330. The time is in the
  app's shared/styles.js (zoom), for both.
- Poem: a line too long for its row is split near its middle, its rows sit close, and a real new line has a gap
. The rule is in shared/styles.js (poem).
- Watch key and every other screen with a big code: the whole screen, sun and all, is in the code's own two colours
.
- Brightness starts at 50%, from the app's shared/settings.js, on a new puck and after a factory reset.
- Check before you sign shows the amount and the whole address at once: Hold to sign moved onto the right half of the
  bottom arc, where it covered the address before.
- Typing words, word by word, uses the screen's own colours; its writing hardly showed on the dark blue. Long titles
  (How many words?, Word list practice) fit in one line inside the glass. Export and Show the private key show all
  their words. My colors counts right ("Color 1 of 9", not "1 of 1"). The Back of About and Update software can be seen.
- Two faults found while walking every screen by touch: Back from Make one stopped the puck, and every coin's marble
  opened Bitcoin's address.

## v1.1.397 (2026-12-25)

1.1.343-12 with the newest notes. The puck and the web app now take their menus, colours and the bottom
arc from the same files, and from now on every version holds both.

- One menu file for both: Home, Settings, Display, Sound, Security, Extras, Colors and Factory reset
  take their marbles, their order, their words, their titles and their looks from the app's shared/menu.js
  (tools/menu_data.mjs writes core/menu_defaults.h at each build). Only what each marble does is on the puck. A look
  is a palette colour, light or inverse; one taken on the screen, or too like the screen, gives way as in the app.
  The puck's own colour order and its mixing by name are gone from these screens.
- The default palette comes from the same file, so Settings is Lavender, Create a wallet Glacier and so on, on both.
- Settings has the colours of Home's Settings marble however you reach it, by tapping or by swiping, as in the app.
- The bottom arc has the web app's curve again: on marble screens it had been cut down to the largest
  marble's size, so it curved much more than on the other screens and in the app. It is the same arc everywhere now.
- The bottom arc (was the dome) takes its size, rise, delay and fade from the app's shared/styles.js
  (tools/styles11_data.mjs), and Back on it is the app's own thin arrow. Coming back to a screen, it is already up.
- No small round Back or X anywhere: Back is the bottom arc on every screen. On the seed screens the arc
  is split, Back on the left and Next on the right. Round buttons above it rest on it, a little smaller, and the poem
  ends above its two buttons.
- Screensaver has its title, and its rows' words come from the menu file. "With a QR code, wait another" has its own
  switch, as in the app: Off adds no wait.

## v1.1.343-12 (2026-12-25), development build, not on GitHub

1.1.343-11 with the newest notes.

- Screensaver is a screen of wheels again, as in 1.2.20, on 1.1's own settings: four rows, each with its
  words on two lines at the left (Screensaver / after, Dim / after, Off / after, With a QR code, / wait another) and a
  wheel of seconds, the wheels in one column down the middle. Slide a wheel, or tap a number beside the middle; 0 is
  off; each saves as it stops. The marbles that stood for each step are gone.
- No sleep sounds: the screen and its sounds are gone, and the eyes sleep in silence.
- The bottom dome: the wide marble at the foot of each screen rises slowly from below, its word fading in.
  On Home it says Welcome and does nothing when tapped; on every other screen it is Back, as a left arrow, the marbles
  resting on it. The pages' Done is the same arrow now.
- Marbles mix normal and inverse looks: each takes its palette pair light on dark or dark on light, by
  its own name, so a marble always looks the same, and never dark on a screen as dark.
- The eye outline is the page's own colour where the eyes are, so it can't be seen on the plain page and
  shows the eye's edge only when a marble is under it.
- Factory reset and the other "Hold for 3 seconds" questions: plain words in the screen's own colours, clear of the buttons, and the hold button in the screen's own pair.
  Warnings use the screen's pair inverted, never the fixed yellow. Factory reset > Delete seed and card already erases
  everything the puck keeps, as a full erase does, and the SD card too.
- No white anywhere: pressed buttons and marbles darken a touch towards their own words' colour, and chosen numbers
  and rows use the screen's own light.

## v1.1.343-11 (2026-12-25), development build, not on GitHub

1.1.343-10 with listening by sound made to start every time (Create a wallet > On my phone > Seed by sound worked, then I have a wallet > Seed by sound said).

- Back from Seed by sound always went to I have a wallet, even when it began under On my phone, so Seed by sound
  there was always the second start in a row. Back now goes to where it began.
- A second start right after the first could trip over the first: the first listening was still closing and could
  close the new microphone, and a start that failed left a used-up handle behind. Now a start waits for the last one
  to finish, the closing listening closes only its own microphone, a failed opening leaves nothing behind and is tried
  once more after a moment, and when the fast memory is short the listening runs from the slower memory.
- "No microphone" now shows only when the microphone itself won't open. If the puck runs short of memory, it says
  so instead, so it no longer sends you to set up a microphone that works.
- The eyes have a hairline outline in the screen's dark blue, outside each eye, so their edge shows when a light
  marble slides under them. The lid closes inside it, so the outline stays round through a blink.
- No version number at the bottom of the screens any more; it shows only in Settings > About.

## v1.1.343-10 (2026-12-25), development build, not on GitHub

Back to 1.1.343-9, the last good build, with one
fix: the colours the 1.2 test builds left on the puck are cleared once.

- On 1.1.343-9 the colours came out wrong. Flashing keeps saved settings, and 1.2 had saved its palette
  over the keys 1.1 reads, in another order (1.2: pl0, pl1.. light and pd0, pd1.. dark; 1.1: pl0 light, pl1 dark,
  in turn), so 1.1 took two light colours as a pair. On its first start this build finds 1.2's keys and removes every
  palette key, so the puck starts from the default palette, as a new puck does. Settings > Colours saves a new one as
  before. The seed, the screen and microphone choice and every other setting stay.
- Everything else is 1.1.343-9's own code: its screens, its styles and its phrase cleanup (1.2's new cleanup, which
  ignores punctuation, is left out, so a phrase gives the same wallet as on 1.1.343-9). The 1.2 work is kept in
  snapshot-1.2.23.

## v1.2.23 (2026-12-25), development build, not on GitHub

A full check of every screen, beside 1.1 and the app's shared styles, and what it found fixed.

- Update software is back under Settings, as in 1.1 (development build only): a code joins the phone to the puck's
  own Wi-Fi, a second code opens its page, an arc round the edge fills as the new version arrives, then the puck
  restarts. About had kept saying "with software updates over Wi-Fi" while the screen was missing. The offline build
  says "Offline build: no Wi-Fi in it".
- The signed payment shows as the biggest code, as the watch key, with what to do written above it. With two codes, a
  tap on the code shows the other one; the Next code marble sat over the code and is gone. Both codes read back.
- Spin a seed: the 32 numbers sit evenly round a ring centred above Back, so none crowd or run off the top; the mark
  points up from inside the ring, and 1.1's line is back: "Hold still to stop it. Each stop adds 5 bits, mixed with
  the chip's own noise." "Spin 1 of 26" no longer ends with a colon.
- Microphone shows what the chosen input hears now, as a live wave, as 1.1's setup did ("Talk, and keep the one that
  shows your voice"), with the same shared wave as Sing.
- Titles: a title that doesn't fit the narrow top of the glass gets smaller first, then sits a little lower where the
  glass is wider, so Check before you sign, Mnemonic phrase and Seed by sound are no longer cut at the edges.
- The poem gets smaller until all of it shows, so its last lines no longer hide under the marbles.
- Kept on the puck has the same title as every page, in place of a 28 pt heading that ran over two lines.
- My colors: the marbles are just their colours; "Turn" written on each of them is gone (the line at the top says it).
- Screensaver has no title and its four rows are centred between the top and Back.
- Sleep sounds has the same title as every page.
- The iPod shows five rows, all inside its small round screen; the sixth was cut by the edge.
- Learn's pages are at 14 pt, so the whole page shows with no scrolling.
- Word list practice is out of Extras until it comes back with the swipe typing; it was an empty "Coming next" page.
- Brightness and the update's progress share one edge arc.
- Marbles pop in with the app's shared timing (shared/styles.js: 300 ms, 55 ms apart); the zoom stays at 750 ms.

## v1.2.21 (2026-12-25), development build, not on GitHub

The eyes close with a lid like a helmet's visor.

- Each eye is a ball and its lid a shell that turns down over it. The lid's edge curves like the top of the
  eye at first, is straight halfway, then curves the other way until it lies along the bottom of the eye. Shut, the
  eye is fully closed, with no crescent left, and its edge shows as the sleeping arc.
- The lid is the screen's own colour, so it almost disappears, a touch lighter where it faces you so the
  turn still reads.
- The eyes fall asleep slowly with the screensaver and open quickly on a touch. A blink is the same lid, quickly down
  and up. Each eye is drawn smoothly on its own small canvas, by one shared piece.

## v1.2.20 (2026-12-25), development build, not on GitHub

The Screensaver screen in the new order, with its words beside the numbers.

- Settings > Screensaver goes in the order: Screensaver after, Dim after, Off after, then With a QR code,
  wait another. The puck follows that order too: first the screensaver (the eyes sleep and the sleep sounds play),
  then the screen dims, then it goes dark. Each step counts from the one before it that is on, and 0 turns a step
  off.
- Each step's words sit on the left of its seconds, and each row is centred. The swipers there are a smaller size of
  the same shared drum, so the words fit beside them.

## v1.2.19 (2026-12-25), development build, not on GitHub

Slower, clearer zooms, one size rule for every marble, gravity for every marble again, a bigger watch key code, and
screens that change in place.

- The zoom into a marble and back out is slower and easy to follow: the pressed marble grows with its
  word until it is the whole glass, then the screen inside shows through; Back shrinks it the same way into the
  marble where it rests. It takes 750 ms, and the marbles pop in more gently (450 ms, 80 ms apart). These times are
  in the shared styles, so the app moves the same way.
- New words, Next address, the next signed code, another palette and Make one again change the screen in place:
  the marbles stay where they are and Back stays put, with no animation.
- One size rule for every marble on every screen: the screens with
  words or a code used a second, smaller rule. Now every marble follows the same sizes, and on those screens they are
  only made smaller where the words above leave less room.
- Every marble feels the pull again: a thrown marble still
  glides as in 1.1, then falls back down like the rest, and one you put down falls too. While you move a marble,
  the resting ones feel the pull as well, so none is left hanging where another was.
- When Back has risen into place, it gives the marbles a little push up, the lower ones most, so you see that they
  move.
- The watch key's code fills the glass: the biggest square
  between the top line and Back, with "In the app: Scan watch key" in the title's place. Every code now sizes its
  modules alone, a whole number of pixels each, with the plain screen round them as the quiet edge.

## v1.2.18 (2026-12-25), development build, not on GitHub

Sing shows what it hears.

- Sing draws a live wave of the sound across the middle of the screen, behind the gates and your marble. It is the screen's writing colour, quietened, and comes
  from the same sound Sing already reads for the pitch, so the microphone is read once a frame as before. The wave
  is one shared piece, for any screen that shows what the puck hears.

## v1.2.17 (2026-12-25), development build, not on GitHub

Back rises into place, and the marbles under a poem, a code or a check are real marbles.

- The marbles under Your poem (Use this poem, Another poem), Write it down, an address, Check before you sign and
  the signed codes were fixed in place. They are now marbles like every other:
  they rest low on the Back dome, clear of the words, and can be pushed and thrown. They are a little bigger, so
  "Another poem" fits in one piece. Only the typing row stays fixed round its letters, until the swipe typing
  screen replaces it.
- A long title steps down in size until it fits on one line near the top of the glass, so "Check before you sign"
  no longer breaks.

- The Back dome slides up from below the edge of the glass, slowly, easing to a stop, with its arrow fading in as
  it comes. It does this the same way on every
  screen, in place of dropping from the top. Only the strip at the bottom is redrawn while it rises.

## v1.2.16 (2026-12-25), development build, not on GitHub

Back on the game, Sing and the iPod, 1.1's game gravity on the real clock, marbles that never overlap, and the
version number only under About.

- The version number is gone from every screen; it shows only in Settings > About.
- The arrow on the Back dome sits in the middle of the part of the dome you can see, on every screen.
- The game, Sing and the iPod have the Back dome. The game's marbles
  land on it and roll off its curve. A long press still leaves the game and Sing, and MENU still leaves the iPod.
  The iPod's play mark at the bottom made room for Back.
- The game's gravity is 1.1's, on the real clock: 1.1 took every frame as a sixtieth of a second, so any slower frame slowed gravity. At sixty
  frames a second it is exactly 1.1. The game and Sing draw on a plain colour, as in 1.1, so each frame is cheaper.
- Marbles never overlap: two marbles that are both holding still, resting or put down, now push apart
  too; before, they were left where they were.
- Smoother marble screens on the board: the Back dome no longer
  animates under moving marbles, since redrawing a 500-pixel circle every frame took the frames the marbles need.
  Coming to rest is judged by speed per second rather than per frame, so slow board frames still settle.

## v1.2.15 (2026-12-25), development build, not on GitHub

Back is one arrow on one dome everywhere, and the Screensaver is 1.1's again with a deeper drum.

- No Done anywhere: every screen that had Done now has
  the same Back dome as the marble screens, since settings save as they change. The dome shows a left arrow alone,
  with no word.
- Settings > Screensaver has 1.1's order and words again: Dim after, Screensaver after (another), Off
  after (another), With a QR code, wait another. "Another" shows only after a step that is on, and 0 turns a step
  off. The screen dims first, then the eyes sleep with the sleep sounds, then it goes dark.
- The swipers are centred on the screen, each with its words centred above it.
- A deeper drum: the side numbers sit further out, turn further away so they look narrower, shrink as
  they go back and shade into the screen's colour. Every number swiper uses this one drum.

## v1.2.14 (2026-12-25), development build, not on GitHub

Back is now the same big dome as Done, the Screensaver is chosen with the 1.1 swipers again, the marbles are calm
and thrown ones glide as in 1.1, Extras has the game, the iPod and Sing back, and the first start shows 1.1's
screen test again.

- Back is the Done dome with a back arrow: a big marble at the bottom of the glass with
  its word near the edge. The other marbles fall onto it and rest on its curve. Done and Back are drawn by one
  piece of code, so they always look alike. Typing keeps its small Back in the row of letters.
- Settings > Screensaver is the 1.1 swiper again: Fall asleep after, Dim after another, Go dark after
  another and With a QR code, wait another, each swiped up and down, then Done. Sleep sounds moved to Sound.
- No more jitter under Settings: a marble that has come to rest stays perfectly still until another
  marble knocks it or a finger moves one. On a render the Settings marbles stop moving in under a second.
- A thrown marble glides as in 1.1: it slides on with no
  pull, as far as Display > Inertia says, may fly past the edge and spring back, and then stays where it stopped.
  A marble put down without a throw stays there too. A touch on empty space stops a gliding marble where it is.
- Extras has the marble game, the iPod and Sing back from 1.1, in the screen's own colours. A long
  press leaves the game and Sing; MENU on the iPod's first list leaves it. Word list practice comes next.
- The first start shows 1.1's screen test again:  with a big Tap here and a
  count, trying the other screen setting every 5 seconds until you tap. It also shows after Sound > Set up again.

## v1.2.13 (2026-12-25), development build, not on GitHub

What looked right in 1.1 looks the same again, keeping only the agreed changes: no white, codes with no square, the two looks mixed, calmer marbles.

- The 1.1 opening: the ring draws itself, a ball falls onto it, the ring grows and the balls bounce inside it, then
  carry on as Home's marbles in one movement.
- The 1.1 eyes: two eyes 30 across at the top that follow the finger and look round; a blink is a lid that slides
  down over a round eye, not a flattened eye.
- Marbles, titles and footers drawn as in 1.1: each marble its own colour deepening a little at the bottom, its
  words at 1.1's sizes, titles in spaced capitals at 20 pt, footers small and muted.
- Display is marbles again, leading to 1.1's screens: the Brightness dial, the Rotation dial, Letters (Aa or AA),
  Inertia and Attraction, each with the Done dome dropping in at the bottom. Double-tap zoom is new there, and Frame
  rate is 1.1's frames-a-second counter again.
- Screensaver shows each time on its marble again, a tap moving it to the next, with 1.1's Sleep sounds screen.
- Colors shows the palette as a row of dots, Security has 1.1's words and Forget on restart, and About is 1.1's.
- A double tap on empty space zooms in round that point; a double tap again zooms back out. The marbles' feel is
  read from the shared styles, the same numbers as the app.

## v1.2.10 (2026-12-25), development build

The marbles are calmer, and the rest of Settings, Sign a payment and Seed by sound are built.

- Marbles fall together at about a third of the old pull, are soft from the start, and settle by themselves.
  Meeting slowly they lie still against each other with a little grip instead of bouncing; only a fast hit
  bounces. A marble moves on the screen only by whole steps and stops when it is slow, so once they rest they
  stay still.
- Display: Capital letters, Inertia, Attraction, Brightness and Rotation, with the camera-style picker.
- Colors: Palettes (Pastels, Nord, Catppuccin, Solarized, Dracula, the app's), Make one (seven colours from one
  hue), My colors (tap a colour to turn it). The palette is kept across restarts.
- Screensaver: Fall asleep (the eyes close, and sleep sounds play in headphones if on), then dim, then go dark,
  each with its own time; Wait longer on a code; Sleep sounds Off or one of five, a tap plays a sample.
- Sound: Sound test, Microphone (I2S or PDM), Set up again (asks first).
- Security: Kept on the puck, Export to SD, Delete the seed, Erase SD and Factory reset, each asking first.
- Learn: Phrase or seed?, Why it is safe, Verify it. Reset settings asks first and keeps the wallet.
- Sign a payment: the puck shows a new lock as a QR code, the app scans it and plays the payment. Check before
  you sign shows what is paid, to whom, the fee and the change, worked out from the payment itself, then Sign it
  shows the signed payment as one QR code, or two.
- Seed by sound and Load from SD open the wallet they bring.
- QR codes have no square behind them: the dark
  modules sit straight on the screen, and the screen's colour is the quiet zone round the code. A screen with a
  code is in a light look with dark writing at 7:1 or more; every code on the puck was read back by a decoder.
- No white anywhere. The picker's chosen number is the screen's own pair turned round, the version
  label is in the base pair, and coin marbles take palette looks like every other marble, with the logo in the
  marble's writing. A check in the build stops it if any colour outside the palettes and the base pair is used.

## v1.2.8 (2026-12-25), development build, not on GitHub

Create a wallet and Your wallet are built, all of them new 1.2 screens.

- Any text: Your poem shows a new poem made on the puck. Tap a word to swap it for another from the same list,
  Another poem makes a new one, and Use this poem goes on to Write it down.
- Write it down shows the words while the puck stretches them into the key (with how far it has got), then
  I wrote it down opens Your wallet.
- Type my own and Type the words: a ring of letters round the glass, with digits and signs behind 123. Typing
  words shows "Word 3 of 12" and up to three matching words to tap; none is picked for you. Use these words checks
  the count and that the words add up.
- Mnemonic phrase: 12 or 24 new words from the chip's random source, with New words to make others.
- Spin a seed: a wheel of 32 numbers you swipe and fling. Each stop is mixed with the time and the chip's random
  source; 26 spins make 12 words and 52 make 24.
- Your wallet: Coins, a marble per coin in its own colours with its logo, each opening its address as a QR code in
  Base blue on Base light blue, with Next address. Choose coins has a check mark for each of the 16 coins.
  Watch key shows the QR code that Scan watch key in the app reads. Private key asks first, then shows each
  chosen coin's key for 30 seconds and hides it. Hidden wallet types a passphrase on top of the words. Remove the
  wallet asks first. Seed words and Your phrase show what the wallet came from.
- A wallet kept on the puck opens at start.

## v1.2.6 (2026-12-25), development build, not on GitHub

The puck starts again as 1.2, with its screens written new from the approved screen map. No 1.1 screen code is used; the 1.1 interface is kept in old-1.1/ui.c for the
record. Only the words-to-seed math, sound transfer, storage and the board drivers stay.

- One screen table, the map: every screen is a node listing its marbles and where each goes. Home, Create a
  wallet (Any text, Mnemonic phrase, Spin a seed, On my phone), I have a wallet, Your wallet (Coins, Watch key,
  Seed words, Your phrase, Hidden wallet, Private key, Remove the wallet), Sign a payment and Settings (Display,
  Colors, Phrase, Screensaver, Sound, Security, Learn, Extras, Reset settings, About) are all there and can be
  walked through. Screens not built yet say what they will hold and "Built next".
- One marble part for every marble screen: real gravity scaled by Attraction, bouncing apart, settling, a touch
  beside them brakes them, a drag throws one and it glides on with the feel of Inertia.
- One way in: the pressed marble grows to fill the screen, the new screen is in that marble's colours, and its
  marbles pop out where they rest. One way out: Back, pinned at the bottom centre, plays the same zoom backwards
  into the marble you pressed. Going back, marbles start where they rested.
- Colours mix the two looks of each palette colour: normal, light with dark writing, and inverse,
  dark with light writing. No two marbles on a screen look alike, and none looks like the screen. Home is always
  Base blue.
- Sizes from the shared style list: the marble most needed is biggest, none bigger than the cap, Back always the
  same size, and every word fits its marble.
- Home has the eyes, which follow the finger, look round on their own and blink. With no wallet: Create a wallet,
  I have a wallet, Settings. With a wallet kept on the puck: Your wallet, Sign a payment, Settings (Watch key and
  Addresses are inside Your wallet, the app thread's pick).
- Settings > Phrase has the two check marks, Ignore punctuation and Ignore capitals, both on.
- Settings > About shows the version. The version is also at the bottom right of every screen.
- First start asks whether the picture is clear, with Try the other for the second kind of screen.
- Phrase cleanup, the same as the app's js/seed.js (like Electrum): NFKD, accents dropped,
  any run of spaces one space, no space between two Chinese, Japanese or Korean characters. Ignore capitals
  (on): lower case. Ignore punctuation (on): apostrophes dropped, and any other character that is not a letter,
  a number or a space counts as a space. Checked against the app's own code: the same for 20 phrases in all
  four settings, and the same seed words end to end (tests/host/norm-check.mjs). Tables by tools/fold_table.py.
- The poem word lists are made again from the app's v1.1.391 lists, with no word that splits into two words.
- Builds are numbered 1.2.N with the app, with no dash.

## v1.1.343-9 (2026-12-25), development build, not on GitHub

- Numbering: every circle version is now 1.1.N, so the headings from v1.0.318 on read v1.1.N. Builds
  already made keep the names they were made with. v1.0.317 stays the last square version.
- The default base pair, Base blue #1C2840 and Base light blue #C8D3EA, now comes from the app's shared/settings.js
  (SHARED_COLORS), the same place the app reads it. Pastels and the first start use it; the colours look the same.
- One style list for the app and the puck: the puck reads the app's shared/styles.js when it is built
  (tools/styles_data.mjs, scaled from the app's 390-wide phone to the 360 screen), as it reads the settings.
- Each screen opens in the colour of the marble you tapped, as in the app: the marble grows into the
  screen and the screen stays that colour, with its writing in the marble's dark colour. Back zooms out into that
  same marble, and the screen before shows in its own colour again. Home is always Base blue. QR codes stay Base
  blue on Base light blue on every screen.
- No two marbles on a screen look alike, and none looks like the screen: two colours closer than 25
  (redmean distance) count as one, and when the palette runs out of different ones the rest come from the default
  palette.
- No marble is bigger than the style's biggest size, 76 here, and Back is always the style's size at
  the bottom.
- Pickers look like the style's: the chosen one in a grey circle with white writing and, for numbers, an x after
  it, as "3x"; the others plain.
- Settings > Screensaver has a marble for each time, as in the app: Fall asleep, Dim, Go dark and With
  a code, the time written on each. A tap moves it on: 1 to 10 seconds, then 15 and 20, then every 10 seconds to 2
  minutes, then off. Each counts from the step before; with Fall asleep off he stays awake. Sleep sounds is on the
  same screen.

## v1.1.343-8 (2026-12-25), development build, not on GitHub

- Matching the app's v1.0.367:
  - Settings > Screensaver holds the timings and Sleep sounds. Sleep sounds has Off and On and five kinds, all low with
    no whistle: Soft breathing, Breathing with mm, Soft purr, Snore and Dreamy mix (the default). Tapping a kind
    picks it and plays 9 seconds of it. Off, he still falls asleep, quietly.
  - Display > Attraction, 1 to 5: how strongly the marbles fall (3, the default, is 0.65 of 1 g). Marbles bounce
    apart more (they keep 0.72 of their closing speed, was 0.45), and going back each gets its own random nudge.
  - The shared timings are longer: asleep after 30 s, dimmed 30 s later, off 60 s after that. The glide's friction
    now comes from the shared list too.
  - The version number is on a small light label. Extras > About no longer shows the GitHub address.

## v1.1.343-7 (2026-12-25), development build, not on GitHub

- Matching the app's v1.0.359 and v1.0.360:
  - Back sits at the bottom centre of the round screen on every screen. It doesn't fall, the other marbles can't push
    it, and when it's dragged away and let go it slides back to its spot.
  - The whistle after each snore is gone from the sleeping sounds (found it annoying); no high tones.
    New sleeping sounds come once one of the app's samples is picked.
  - The version number, alone and small, sits near the bottom edge, to the right, on every screen.

## v1.1.343-6 (2026-12-25), development build, not on GitHub

- Matching the app's v1.0.355 to v1.0.358:
  - Sleeping sounds are the app's new cartoon ones, the same tones made on the puck: a purring snore in and a tiny
    whistle out, a contented "hmm-mm" every third breath and a sleepy mumble every fifth, no hiss.
  - Zoomed into a marble, the screen's marbles pop out where they rest, one after another 55 ms apart, over 0.3 s
    with a small overshoot (the puck works out their resting places first, unseen).
  - The eyes fall asleep first, after sleep_s with no touch (5 s for now), and the sleeping sounds start; the screen
    dims dim_s later (5 s) and turns off off_s after that (10 s). These are the short test timings from the
    shared settings list.
  - The puck's touch screen senses one finger only, so it has no pinch.

## v1.1.343-5 (2026-12-25), development build, not on GitHub

- Zoomed into a marble, its screen's marbles pop out of the middle, small at first, growing to their size
  as they fly out, then settle; they no longer drop in from above. Coming back to a screen seen before, the marbles
  are where they were, as before. A growing marble now always reaches its full size, so no word is cut at its edge.

## v1.1.343-4 (2026-12-25), development build, not on GitHub

- The puck's defaults now come from the app's shared/settings.js: Letters, Inertia and its drag table, dim and off times, and Sleep sounds. tools/settings_data.mjs writes
  core/settings_defaults.h from it before each build. Sleep sounds is saved under the app's key, sleep_sounds.

## v1.1.343-3 (2026-12-25), development build, not on GitHub

- Sleeping sounds. Once the eyes have closed, soft, sweet breathing plays in headphones: in about
  1.5 s, out about 2 s with a quiet contented hum, never twice the same. Every few breaths something small happens at
  random: a rustle of turning over, a sleepy "mm-hm", or a tiny squeaky yawn. It fades in, and stops at once on
  waking. Settings > Sound > Sleep sounds turns it off (on by default). The board has no speaker, so it is heard
  only with headphones in the jack. All of it is made by the puck from formulas, no recordings.

## v1.1.343-2 (2026-12-25), development build, not on GitHub

- The same feel as the app. A hard throw can fly a marble off the edge of the screen; a pull like a spring
  always brings it back, and then it glides to a stop as before. Zooming into a marble and back out takes about a
  third of a second. A double tap beside the marbles goes up a level, the same as Back, with the same zoom out.

## v1.1.343 (2026-12-25), development build

- More inertia, and a setting for it. A thrown marble glides further by default, and Display > Inertia
  sets how far, from 1 (short) to 5 (long), picked like the iOS camera zoom. The default, 3, glides a little longer
  than before.

## v1.1.342 (2026-12-25), development build

- Sing, a microphone game in Settings > Extras. Hum or sing to fly a marble: a higher note lifts it, a
  lower one lets it down, and with no sound it sinks. Gates slide in from the right; float through their gaps for a
  point each, and touching a gate starts the count again. The little marbles behind are blown about by how loud you
  are. The range follows your voice, so a low or a high voice both work. Long press to leave. The pitch comes from
  the microphone with the YIN method (de Cheveigne and Kawahara, 2002), 80 to 1000 Hz.

## v1.1.341 (2026-12-25), development build

- Marble words are in normal case again, at the bigger size. Display > Letters switches them to
  capitals: Aa or AA, picked like the iOS camera zoom (the chosen one in a gray circle). A marble is now always wide
  enough for its longest word, so "Screensaver" no longer breaks.
- The update page lists every version ever released, newest first, each with its date, what changed and its
  SHA-256, and a link to download it. Each release writes release/versions.json for it.
- The eyes sleep: while the screen is dimmed or the screensaver runs, the lids close slowly; the waking
  touch opens them.

## v1.1.339 (2026-12-25), development build

- A touch hits the brakes. When the marbles are moving, floating in the screensaver or still settling, a
  touch anywhere slows them to a stop within a fraction of a second, and each stays where it stopped instead of
  falling back. In the screensaver that first touch only wakes the screen and stops them; the next tap presses.

## v1.1.338 (2026-12-25), development build

- An update page for the puck: https://odotan.github.io/cards/esp32/flash/ (Chrome or Edge on a computer, puck on
  its USB-C cable). It shows the newest version and the one on the puck, checks the file's SHA-256, and puts the
  newest on the puck, keeping its settings and a kept seed. With **Update by itself** on, every new version goes on
  while the page is open. It uses Espressif's esptool-js 0.7.1, copied unchanged into flash/. Each release now writes
  release/latest.json (version, file and SHA-256), which the page reads.
- A tapped marble zooms in: the marble itself, in its own colour (it no longer turns white), moves its
  centre to the screen's centre as it grows to fill the round screen, its word fading; the next screen shows through
  as it fades. Coming back, the screen's colour shrinks back into that marble.
- Marbles always come to rest within about three seconds, slowing smoothly; the physics follows the real clock, so a
  slow frame no longer stretches the settling out.
- Marbles take less of the screen (34% instead of 44%), so they have room and don't jostle.
- The screensaver on a marble screen lets the marbles float slowly, 20 to 45 px a second, turning gently now and
  then, for as long as it lasts, easy to read and tap. A touch ends it at once, and a finger held still
  on the screen keeps it from starting.
- New screen timing defaults: dim after 20 seconds, then off 40 seconds later, with no screensaver step.
  A puck with the older timings saved takes these once; Settings can still change them.

## v1.1.336 (2026-12-25), development build

- The poem is the app's new one (v1.0.334). Each pair of lines rhymes on plural things from the app's big lists,
  with one or two describing words, the second sometimes a simple colour ("muddy sleepy figurines", "fluffy red
  coats"), and the doing words come from its list of actions. There is no "a" or "an", and only the first line can
  start with a time. tools/poem_data.mjs now copies POEM_THINGS, POEM_DESCRIBE, POEM_SIMPLE_COLORS, POEM_ACTIONS and
  POEM_FROM_BIP39 from the app, and leaves out the words made from a BIP-39 word, as the app does by default. Every
  pick counts its bits as the app does. Checked with tests/host/poem-against-app.mjs: 20 puck poems give the same
  seed words in the app, and 15 of the app's poems give the same seed words on the puck.
- Changing a word in a poem takes from the same lists: tap a describing word, an action or a rhyme, and the roller
  shows others from that list. The rhyme roller says "Pick another rhyme".
- Marbles glide. Throw a marble and it slides on like an air-hockey puck, bouncing off the edge and
  the other marbles, then stops and stays where it ended. A fast throw slides about a second, a gentle one about
  half a second; a marble put down without a throw stays where it is put, as before.

## v1.1.333 (2026-12-25), development build

- **The eyes follow a finger.** While a finger is on the screen, dragging a marble or anywhere else, both pupils look
  at it, looking less far when it is close; without a touch they look around as before.
- **The eyes stay true circles.** A blink is now a lid that slides down and up over each eye, instead of squashing
  the eye flat for a moment.

## v1.1.331 (2026-12-25), development build

The animations from the late notes, and the rest of them.

- **The splash flows into Home.** The splash's balls are not left behind: when its ring has grown to the screen's
  edge, Home takes over with no fade, and the three balls carry on bouncing and swell into Home's three marbles,
  their words fading in.
- **The screensaver plays with the screen's own marbles.** On a screen of marbles, the screensaver throws them up
  and lets them bounce under lighter gravity; a touch ends it and they fall back and settle into the screen. Other screens keep the old ring screensaver.
- **A tapped marble grows to fill the screen,** then the next screen shows as the colour fades. Back is the
  exception and goes back at once.
- **The bottom Done dome grows as it falls:** a small marble at the top that swells past the screen's size and comes
  to rest at the rim, its word fading in.
- **The eyes look around.** Now and then both pupils glide together to a new spot, and once in a while they blink
.
- **Wheel numbers as in the iOS switcher** (ANY.network-iOS, Carousel3D.swift): a side number narrows by the
  cosine of its turn and also shrinks by 1 - turn/180.
- **Coin marbles at 7 to 1,** the palettes' rule (they were at 4.5 to 1).
- **More ways back:** Back on the watch key question, on "Sent?", and while the seed is being made (it stops and
  goes back to the text).

## v1.1.329 (2026-12-24), development build

The puck's part of the newest notes.

- **Word list: two edge domes at the sides.** Cancel and Written down are the big edge dome turned about 50 degrees
  to the lower left and the lower right, out of the way of the scrolling list, in place of the marbles.
- **Letters on the right.** The letter arc moved to the right-hand edge, where the iPhone's index is, in
  word typing and in typing your own text.
- **Screensaver without check marks.** Every step is always there; slide a step to 0 to turn it off.
  "With a QR code, wait another". Only one number shows each side of the middle one, narrower as on a wheel.
- **The mark is two eyes.** Two light circles with dark pupils looking up to the left, at the top of Home.
- **Bigger words.** Screen titles are bigger and lighter, and the marbles' words are in capitals, falling back to
  the usual letters when a long word would not fit.
- **Colors** has no title and no line above its marbles.
- **Settings:** "Seed and card" is now "Security"; the version and Wi-Fi line left Settings for Extras > About,
  which shows the version, the kind of build and where the source is.
- **Ready to sign** has a Back button, to Home.
- **Brightness** starts at 50%, and the "Slide round the ring" line is gone.
- **Game:** no words and no close button; a long press anywhere leaves, as a short note says before it fades. There
  is always room for one more marble: past 40 the oldest goes.
- **Coin marbles in high contrast.** Light logos and tickers on each coin's colour, deepened until the pair reaches
  at least 4.5 to 1, the contrast measure the palettes are checked with.

## v1.1.326 (2026-12-24), development build

- **Microphone picker as the iOS camera's zoom picker.** No dark pill around the two microphones. The one not chosen is
  just its number; the chosen one has a gray circle round it. Tap the other one, or swipe, and the circle moves to it
. This is how small either-or choices look on the puck from now on.

## v1.1.325 (2026-12-24), development build

- **Letters on a quarter arc at the left edge.** The full ring of letters is gone from Type my words and from typing
  your own text. The letters sit on a rounded band along the left edge, about seven at a time; slide them up or down
  with a finger and they follow it, then tap the one you want (the finger hides it, so it shows big in the middle
  too). Typing your own text has "space" after z. The A-B-C columns (List) stay as they were. The middle has more
  room now.

## v1.1.324 (2026-12-24), development build

- **Home mark back to option 4 as drawn.** The solid light puck with the small hole near its top, as on the preview
  picked, not in the middle; the hole sits on the up-down centre line, so the two sides mirror exactly.

## v1.1.323 (2026-12-24), development build

- **Change a word of the poem.** "Tap a word to change it" sits above the poem. Tap a describing word (a feeling
  or a colour) or a rhyming word, and a list of the others that fit there rolls up, with the word's line above it;
  Use puts the new word in, Keep leaves it. Only words from the app's lists, with no BIP-39 word and none already in
  the poem, so the poem still reads and still rhymes; "a" and "an" follow the new word. The seed comes from the poem
  as it stands when you tap Written down, so the words on your paper are the seed. Other words (names, verbs, the
  joining words) stay as they are.
- **Coin marbles: no white ring, logos in a matched colour.** Choose coins marks a coin you haven't chosen by making
  it faint, not by ringing the chosen ones. The logo and ticker on each coin marble are the marble's own colour made
  deep (or pale, on a dark marble), like the palette's pairs.

## v1.1.321 (2026-12-24), development build

- **Home mark is option 4**, from the four on the preview page: a solid light puck with the ball
  as a hole, the start-up ring and ball turned inside out. wanted: it "absolutely symmetric", so the hole
  sits right in the middle.
- **Coin logos on the coin marbles.** Addresses and Choose coins show each coin's logo in its ink colour, with the
  ticker small underneath. The logos are the app's own drawings already on the puck.

## v1.0.317 (2026-12-24), development build

- **Watch key points to the app's button.** The app's first screen has a "Scan watch key" link since v1.0.315,
  so the code screen now says "In the cards app, tap Scan watch key".
- Not tried on the board yet.

## v1.0.316 (2026-12-24), development build

Notes from trying v1.0.312 on the board.

- **Rotation as before, without the dial wheel.** The dial round the edge with its light mark at the top is back:
  turn it by the edge. The middle shows the angle, one step either side smaller and dimmer, on the plain page,
  with no wheel or shading behind; slide sideways there to step. Done is the dome at the bottom.
- **No banding in the page's shade.** The 16-bit screen showed the page's soft fade as stripes. The fade is now
  dithered: a 4 by 4 pattern mixes the two nearest shades pixel by pixel, so it reads as smooth. The number
  pickers lost their wheel shading too: numbers on the flat page, only dimmer to the sides.
- **Screensaver settings in one place.** "Screens with a code" left Display; its extra wait is the fourth row of
  the screensaver screen ("With a code, wait another"). The rows line up one above another, each with a plain check
  mark that is bright when on and faint when off, with no circle. Shorter words: Dim after, Screensaver after,
  Off after. Done is the dome at the bottom.
- **Home is only the choices.** No "Do you have a wallet already?", no version, dev or Wi-Fi line. At the top is
  the mark: the start-up ring with its ball on top, no word. The start-up animation has no word either. The
  version shows under Settings now. Four mark options are on the preview page.
- **Any text, and new names.** On this puck: Any text (first), Spin a seed, Mnemonic phrase (was New words).
  Any text offers Make me a poem or Type my own, with no word count to pick: either gives a 12-word seed, the
  same as the app. Type my own is new: a ring of letters with a space, the text in the middle, a word count,
  delete, Done and Back. I have a wallet now starts with Type my text, the same typing, for a seed from any
  words or a poem written on paper; then Type my words (a mnemonic), Seed by sound and Load from SD.
- **Back goes back one screen.** From the word count it goes to the screen before (it went Home); from a poem to
  Any text; from listening to where the listening started.
- **Bigger, shorter words.** Making the seed: the percentage large and one line, "Slow on purpose, so every guess
  at your text is slow too". The fingerprint screen: the fingerprint large, then "Write it by your words" or
  "Check it on your paper". The poem page lost its two small heading lines, so the poem has more room.
- **Watch key:** "Scan with the cards app" (a phone's camera app can't use it). The question asks whether the
  cards app has it yet.
- **Listening shows it is listening.** A live wave of what the microphone hears sits at the top, over "Scan, then
  play the chirps". The bottom dome says Back. The sound test has the wave too.
- **Addresses and Choose coins as marbles.** Every coin is a small marble in its logo's colour with its ticker
  (BTC, ETH, SOL...); tap one for its address card. Choose coins rings the chosen ones and stays open to tap more.
  Up to 18 marbles fit a screen now; past seven they are all one size.
- Left as is: the light square behind codes. It is the palette's light colour, not white, and keeps the codes
  scanning at once; a dark code on a light page is what phone readers expect.
- Not tried on the board yet.

## v1.0.314 (2026-12-24), development build

- **Update software moved into Settings**. Home keeps only the main choices: Sign a payment, Watch
  key, Addresses and Settings with a seed; Create a wallet, I have a wallet and Settings without one. Settings
  now has Display, Colors, Sound, Seed and card, Update software, Extras and Back, so a screen can hold seven
  marbles now.
- Not tried on the board yet.

## v1.0.313 (2026-12-24), development build

On screens where a code fills most of the display, the buttons are edge domes, the second standard
(marbles everywhere else). A dome is a big circle mostly off the screen, so it drops in like one.

- **Edge domes on code screens, dropping in.** Under a full-size code (signed payment, sound test, seed by sound,
  watch key, Wi-Fi) and on the address card and the private key, the button is the curved dome at the bottom rim
  again, in place of the small round button of v1.0.306. Each dome is a circle 500 pixels across: it falls from
  above the screen and bounces to rest with only its top showing at the rim.
- Not tried on the board yet.

## v1.0.312 (2026-12-24), development build

The Watch key screen's two round buttons look the same and don't drop in like the marbles.

- **Every pair of round buttons drops in.** On every two-choice screen (Watch key, Check before you sign, Delete
  the seed, Ready to sign, Sent, the word list and the rest) the two buttons fall in from above and bounce to rest,
  the main one a moment after the other, as the marbles do. A lone round button such as Next drops in the same way.
- **Sized by importance there too.** The main choice (on the right) is now 136 pixels across and the quiet one 112,
  in place of two of 128.
- Not tried on the board yet.

## v1.0.310 (2026-12-24), development build

The words "wipes it at the end" sounded as if the seed is written and then wiped. With Forget on restart on, the seed is
never written anywhere; it is only in memory and is gone when the puck restarts or is unplugged.

- **Clearer words for Forget on restart.** The fingerprint screen says "Never saved: gone when the puck restarts or
  is unplugged." The setting says "Seeds are never saved on the puck. They are gone when it restarts or is
  unplugged. Your paper is the only copy." Home's top line says "never saved, gone when unplugged" in place of
  "used once: wiped at the end". No screen says "wipes it at the end" any more.
- Not tried on the board yet.

## v1.0.309 (2026-12-24), development build

On the poem screens: wider lines, a way back, and say why making the seed is slow.

- **Poem lines reach almost to the rim.** Each line is as wide as the round screen is at its height, less a small
  margin, so lines wrap less. A 12-word poem now fits on one screen with no scrolling, no fade and no scroll bar;
  if it doesn't fit at 16 points it tries 14 before it scrolls. A longer poem still scrolls, with the bar on the
  right. New poem and Written down moved to small round buttons at the bottom, under the poem.
- **Back on the poem screen.** A small Back marble drops the poem and goes back to "On this puck".
- **Back on the fingerprint screen.** After a seed is made, typed, heard or loaded, a small Back next to Next drops
  it and goes Home without keeping it.
- **Why it's slow.** While the seed is made from the poem the screen says: "Slow on purpose: 200,000 rounds of
  SHA-256. Anyone trying to guess your poem has to do all of that work for every single guess, so guessing takes
  far longer."
- Preview only, for Tapping a word of the poem to change it (previews/poem-edit-a-word.png). Not built.
- Not tried on the board yet.

## v1.0.307 (2026-12-24), development build

Tapping a palette should put it on and stay on the Palettes screen, so he can try one after another.

- **Palettes stay open.** Tapping Nord, Dracula or any other palette puts it on straight away and the Palettes
  screen comes back in the new colours, with the marbles where they were and a light ring round the one now on.
  Tap the next to try it; Back leaves with the one that's on. The line under the title says so.
- **Long single words fit their marble.** A name like Catppuccin steps down a font size instead of breaking
  across two lines.
- Not tried on the board yet.

## v1.0.306 (2026-12-24), development build

Trying v1.0.303 on the board: move the marbles, spin the wheel from anywhere and as fast as the flick, no
old-style buttons anywhere, and American spelling.

- **Marbles can be moved.** Drag a marble anywhere and it stays where it is let go; the others roll out of its way
  and settle round it. Only a quick tap presses a marble: let go within 0.4 seconds, having moved less than 10
  pixels. A drag never presses, and a drag on a marble no longer counts as a swipe of the screen. The puck keeps
  where each screen's marbles were, placed ones included, until it restarts.
- **Spin a seed turns under the finger, anywhere.** The point under the finger moves with the finger at its own
  speed, out at the numbers or in the middle; in the middle a push sideways turns it like a hand on the hub.
  The speed limit went from 5 turns a second to 60, so flick after flick keeps adding speed, and only friction
  slows it. Six spokes and a hub in the middle turn with the wheel. Above about a turn and a half a second the
  numbers fade into a light blur ring, since at the screen's frame rate a number moving more than half a step
  each frame seems to jump or turn backwards. The close button is round.
- **Round buttons everywhere.** A single choice that used to be a flat pill is now a round button at the bottom,
  and two choices are the pair of round buttons. Under a full-size code (sound test, signed payment, Wi-Fi) the
  button is a small round one below the code. The address card's Back and the private key's Hide are small round
  buttons, clear of the code. The poem's New poem and Written down are round, at the lower sides. Left as they
  are: the coin lists (Addresses, Choose coins), since they can be long, and the iPod screen, which copies the
  iPod.
- **American spelling,** as in the app: Colors, My colors, Color 1 of 9.
- Not tried on the board yet.

## v1.0.305 (2026-12-24), development build

- **The palette matches the app's nine colours.** The app added two pairs in v1.0.293: Silver
  #E3E4E5 with Space Black #2E2C2E writing, and Starlight #F0E4D3 with Midnight #2E3642 writing. The puck's default
  palette and its "Pastels (the app's)" choice in Settings > Colours now have them too, so marbles can take nine
  colours. A palette already chosen in Settings > Colours stays as it is.
- Not tried on the board yet.

## v1.0.304 (2026-12-24), development build

New words as one list to scroll, no Keep or Use once question, and keep the seed by default.

- **New words in one list.** All the words are on one numbered list you scroll with a finger, with the scroll bar
  on the right, in place of pages of four. Rows fade toward the top and bottom. Cancel rests at the lower left.
  Written down rests at the lower right and shows once the list has been scrolled to the last word, so every word
  has been on the screen (12 words fit at once, so it shows straight away).
- **No Keep or Use once question.** After a seed is made, typed, heard or loaded, the fingerprint screen has one
  Next button. A new seed says "Write this next to your words", and a loaded one says "Check it matches your paper".
- **Kept on the puck by default**, in the puck's own storage and never on the SD card, so a new seed
  isn't lost by unplugging after money was sent to it. Settings > Seed and card > "Forget on restart" (off at
  first) makes seeds memory only. Turning it on deletes the kept seed from the puck; turning it off keeps the seed
  now in memory.
- Previews only, to pick from: marbles that settle at the sides of the list, and a sideways list.
- Not tried on the board yet.

## v1.0.303 (2026-12-24), development build

The buttons should be much bigger, and each one's size should show how much we want it pressed.

- **Sized by importance.** On every marble screen the first choice is now clearly the biggest and the rest step down
  in order, with Back smallest. The word count goes 12 (biggest), 24, 18, 15, 21. In Extras, Word list practice
  comes before the Game. The orders: Home with a seed: Sign a payment, Watch key, Addresses, Settings, Update software.
  Home without one: Create a wallet, I have a wallet, Update software, Settings. Create a wallet: On this puck, On my
  phone. Seed and card: Export to the SD card, Delete the seed, Erase the SD card, Factory reset. Factory reset: Keep
  the seed, Delete the seed, Delete seed and card.
- **Bigger buttons.** The biggest marble can now be 224 pixels across (was 192). The two round buttons on two-choice
  screens (Don't sign / Hold to sign, Cancel / Hold, Wipe / Listen) are 128 across (were 100), with bigger words, and
  a lone button such as "This one hears me" is 132 across. The microphone pill and line moved up to make room.
- Not tried on the board yet.

## v1.0.302 (2026-12-24), development build

Trying it on the board: Settings still had the old look, and the microphone screen should feel like the iPhone camera's lens picker.

- **Settings is marbles now,** like Home and Display. Thirteen rows were too many for one bowl, so they come in groups:
  Display, Colours, Sound (Microphone, Sound test, Set up again), Seed and card (Export to the SD card, Delete the
  seed, Erase the SD card, Factory reset) and Extras (Game, Word list practice, iPod). Palettes and the Factory reset
  question are marbles too. Only the coin lists (Addresses, Choose coins) stay lists, since they can hold many coins.
- **Microphone picker like the camera's:** a dark pill holding two circles. The chosen one grows with a small snap and
  turns light ("Mic 1"), the other stays small and dim ("2"). Tap one or swipe the pill to switch, with a click.
- **A lone bottom button is a round marble now,** such as "This one hears me", in place of the old flat dome. Under a
  full-size code the flat dome stays, so it doesn't cover the code.
- Not tried on the board yet.

## v1.0.301 (2026-12-24), development build

The marble game, on the puck, under Settings.

- **Settings > Game.** The round screen is a bowl of marbles in the palette's colours, falling at real gravity.
  Drag a finger through them to push them, or flick to throw them, and they bounce off each other and the edge.
  Tap empty space to drop in a new marble there (up to 24), or tap a marble to take it away. The small round X at
  the top goes back to Settings. Twelve marbles drop in to start.
- Not tried on the board yet.

## v1.0.300 (2026-12-24), development build

The frame-rate count should look like part of the app.

- **Frame rate** (Settings > Display > Frame rate): the count at the top has no box behind it and is no longer
  yellow. It is in a mid blue between the base's light and dark colours, so it reads on the navy screens and on
  the light disc behind codes, in the same font as the app's other numbers.
- Not tried on the board yet.

## v1.0.299 (2026-12-24), development build

Notes on the number pickers and on going back to a screen.

- **Numbers on a wheel.** The seconds (screensaver, screens with a code) and the rotation angle are painted on a
  small wheel turning on an upright axle, like an odometer on its side, about two and a half numbers wide. The
  numbers either side curve away round it, narrowing and darkening, and the wheel is shaded dark at its sides and
  lighter at the front. Slide it left or right as before.
- **Round toggles.** The screensaver steps' checkboxes are round, like the marbles.
- **"s" for seconds**, bigger, beside the wheel.
- **Screens with a code: no checkbox.** Slide the extra wait from 0 up; 0 means no longer than usual.
- **Going back to a screen** you've already seen, its marbles start where they came to rest and give a little
  jiggle, instead of all dropping in again. Only the first visit gets the full drop.
- Not tried on the board yet.

## v1.0.298 (2026-12-24), development build

The rotation screen should work like the screensaver's seconds, with nothing else on it.

- **Rotation.** Just the angle and its neighbours, sideways like the screensaver's seconds: the angle big in the
  middle, the ones 5 degrees either side smaller and fading towards the edge. Slide left or right anywhere (5 degrees
  for every 30 px; the straight angles pull the last 10 degrees in), or tap a side number. The dial, its mark, the
  plus and minus buttons and the "Turn round the edge, or slide the number" line are gone. Done stays at the bottom.
- Not tried on the board yet.

## v1.0.297 (2026-12-24), development build

The marbles hover down; make them fall like real ones.

- **Real gravity for the marbles.** They fell at 1,800 px/s², which on this 1.8-inch screen (45.7 mm across for
  360 px, 7.9 px a millimetre) is 0.23 m/s², about a fortieth of real gravity. Now it is 1 g: 9.8 m/s², which is
  77,000 px/s², so a marble crosses the screen in about a tenth of a second. They drop 80 ms apart instead of 150,
  bounce a little less, and the physics takes 16 small steps a frame so a fast marble never passes through another.
- Not tried on the board yet.

## v1.0.296 (2026-12-24), development build

Bigger marbles, and no "Tap to wake" line.

- **Bigger marbles.** Each screen's marbles keep their different sizes but grow together until they fill most of the
  round screen (about as full as marbles poured into a bowl get), up to 192 px across. Their words get bigger with
  them, and the screen's title and question stay on top, readable over the marbles.
- The screensaver options no longer end with the "Tap to wake" line.
- Not tried on the board yet.

## v1.0.294 (2026-12-24), development build

Notes on the screensaver, and the app's short Type live parts.

- **Screensaver.** Every few seconds a ball gets a sudden kick and flies up hard, nearly to the top of the ring,
  bouncing off the walls, then slowly settles back to its usual bounce. Two more balls, in the palette's second and
  third colours, come out of the main ball and bounce with it and off each other, each with kicks of its own.
- **Type live, short parts.** The puck now reads the app's new Type live parts (app v1.0.285): 0xC6, and 0xC7 when
  locked with the key the puck shows. Only the new letters travel, with the byte before them; the puck adds them
  to the text, skips a repeat, and shows " .. " where a piece was missed. Checked on the computer with sample
  parts made the app's way (plain ones); not yet tried with the phone and the board.
- Not tried on the board yet.

## v1.0.292 (2026-12-24), development build

Let people change the palette, add colours, and make one from well-known palettes.

- **Settings > Colours.** The palette now in use shows as a row of swatches, over four marbles:
  - **Palettes:** Pastels (the app's, the default), Nord, Catppuccin, Solarized and Dracula, each made into
    light and dark pairs. Tapping one switches the whole puck to it at once.
  - **Make one:** seven soft colours spread round the colour wheel from a starting colour (the golden angle,
    so neighbours never look alike), each with a deep ink of its own hue. Keep it, or try Another.
  - **My colours:** each colour in turn, big in the middle. Tap one of 24 colours round the rim (or the two
    greys) to change it, the arrows for the next colour, plus to add a colour (up to 10), minus to take one away.
    The first colour is the base: the screens take its dark colour and the main buttons its light one.
- A palette is the same shape as the app's PASTELS (pairs of light and dark), so the app can share them.
- Every colour on the puck now comes from the palette; the in-between shades are worked out from the base pair.
- Not tried on the board yet.

## v1.0.291 (2026-12-24), development build

Use the app's colours on the puck.

- **The marbles take the app's palette.** The main marble is Deep Blue (#C8D3EA with #1C2840 words); the others
  are Glacier, Lavender, Sage, Citrus and Burgundy, each its light colour with its own dark ink for the words,
  the same pairs as the app's cards (PASTELS in index.html). Back stays an outlined Deep Blue marble.
- The flat screens (typing, word list) use Deep Blue's dark #1C2840 exactly.
- previews/palette.png lists every colour the app and the puck use, with its hex value.
- Not tried on the board yet.

## v1.0.290 (2026-12-24), development build

Pick: the marble buttons are the puck's button style, and the puck starts with Create a wallet or I have a wallet.

- **Marble buttons.** A screen's choices are round buttons of different sizes, the biggest (light) the way most
  people go. They drop in one after another, bounce off each other and the round edge like rubber marbles in a
  bowl, and settle at the bottom. They can be tapped while they fall, and they drop the same way every time.
  Back is the small outlined marble with an arrow.
- **The first question.** With no seed, Home asks "Do you have a wallet already?" with two marbles:
  **Create a wallet** and **I have a wallet** (and Settings).
  - Create a wallet: **On this puck** (then Spin a seed, Make a poem or New words) or **On my phone** (make it in
    the app, write it down, then Seed by sound or Type the words).
  - I have a wallet: Type my words, Seed by sound, or Load from SD when the card has a seed file.
- With a seed, Home's choices (Sign a payment, Watch key, Addresses, Settings) are marbles too, and so are "How
  many words?" and Display. Long lists (Settings, coins, addresses) stay lists.
- Not tried on the board yet.

## v1.0.286 (2026-12-24), development build

**One version number from now on.** The puck now shares the app's version number (PAGE_VERSION in index.html)
instead of counting its own. Every release of either bumps it; a release that changes the puck
is `release/puck-v1.0.N.bin` with that same number, and the puck shows "puck v1.0.N". This release follows
v0.0.39 and is the app's v1.0.286 (the app's v1.0.285 changed only the app).

The day's notes, all in one release:

- **The letter ring and the word window on one screen.** From the first letter, every word that starts with
  the letters typed so far shows in a list that moves under a fixed window in the middle, and the list shrinks
  with each letter. All the letters typed for the word show at the top. The middle button is "Use" (takes the
  word in the window) once a letter is typed, and "List" (the A-B-C columns) before that.
- **No sharp lines.** The typing screen and the word list are one flat shade, and the list fades out softly at
  both ends instead of being cut off by a hard line. The buttons below no longer sit against an edge.
- **Brightness bar.** The unlit part is a clear pale track (it showed only as two thin lines before), and the
  sun is now the bar's knob: it sits at the end of the lit part and moves as you slide.
- **Screensaver on screens with a code.** Dimming, the screensaver and turning off now also happen on screens
  that show a code, after an extra wait (60 seconds to start with). Settings > Display > Screens with a code
  sets the extra wait, or turns it off so those screens stay lit as before.
- **iPod.** The click-wheel interface after the iPod's is back, under Settings > iPod. MENU at the top of its
  first list goes back to Settings.
- **Sound research.** docs/SOUND-RESEARCH.md: today's speed and why, what the overlapping-windows idea gives,
  fountain codes and Reed-Solomon, other open-source sound modems, and what to build first.
- New previews for ideas not built yet (marble buttons, a marble bowl, arcs around the code, letters on the
  left edge, the wallet flow) are on the preview page.
- Not tried on the board yet.

## v0.0.39 (2026-12-24), development build

Notes on the word list: it should feel like a window over the words.

- The bright box is now a fixed window in the middle of the screen. Swiping up or down moves the words under it, and swiping left or right now does the same: the columns of words slide under the window, and the window stays put. On release the nearest column settles into it.
- The whole word list screen is one flat shade for now: no sheen, no shading at the ends of the list or over the side columns, and flat buttons.
- Each side column's first word is the same size as the word in the window and sits in the window's row, so a column lines up exactly as it slides in.

## v0.0.38 (2026-12-24), development build

Note from typing words on the board.

- The letter ring no longer picks a word by itself. When the letters typed leave only one word (E then F leaves "effort"), that word shows as one big button and waits for a tap, so you see the word before it moves on to the next one.

## v0.0.37 (2026-12-24), development build

Notes from swiping the word columns on the board (v0.0.35).

- Swiping to the next letter now slides that column straight into the middle and stops there. Before, the columns slid all the way off the screen and the new letter faded in, so it looked like it overshot, vanished and came back.
- The letter headings sit further apart (125 px between columns instead of 96), on one line with the middle heading, and "Word 1 of 12" moved above them.
- The side columns' words are spaced like the list rows, so nothing jumps when the column lands in the middle.

## v0.0.36 (2026-12-24), development build

Notes from trying the screensaver settings on the board.

- **The whole row is the button**: the boxes didn't respond on the board. Each step's row (its box, its words
  and the space around them) is now one tap target that turns the step on or off. The box is drawn by the
  puck itself and is as tall as the words and the numbers together, about 52 pixels.
- **Just the numbers**: the seconds no longer sit on a wheel or a panel. The middle number is big and the
  ones either side are smaller and fade towards the edges. Drag sideways or tap a side number, as before;
  a drag on the numbers doesn't turn the step on or off.
- The poem keeps its one scroll bar on the right, as asked.
- Not tried on the board yet.

## v0.0.35 (2026-12-24), development build

Note on the brightness slider beside full-size codes.

- **The sun moves to the slider's middle**: on the watch key, the signed payment and every full-size code,
  the small sun now sits at the middle of the brightness slider, just inside its curve, instead of at its
  top end. It stays clear of the code's squares.
- Not tried on the board yet.

## v0.0.34 (2026-12-24), development build

Notes on the poem screen.

- The "end of the poem" line is gone.
- **Softer fades**: the dark fade at the top and bottom of the poem, and of every list, now rises from
  nothing at its edge and fades away again inward, so no hard line shows under "Anyone with it can spend".
- A preview of scroll bars on both the left and the right of the poem is drawn, not built.
- Not tried on the board yet.

## v0.0.33 (2026-12-24), development build

Note on the start-up animation.

- **The ball grows and shrinks**: once the ball is inside the ring, at start-up and in the screensaver, it
  swells to about 60 pixels across and back again, over and over, while it bounces. Its bounces keep to the
  ring's inside edge at every size.
- The other way, the ball growing with the ring up to a round button's size, is still in the code as a
  second style and can be switched on instead.
- Not tried on the board yet.

## v0.0.32 (2026-12-24), development build

Note on the word list: columns like a spreadsheet.

- **The side columns show their words**: instead of a letter at each side, the column to the left shows the
  first words of the letter before, and the column to the right the first words of the letter after, level
  with the chosen word and fading off towards the edge.
- **A heading row**: the column's letter sits at the top in the middle, with the letter before on its left
  and the letter after on its right.
- Swiping left or right moves the whole row of columns with the finger, headings too, and snaps to the next
  column. Tapping a side still steps to it.
- Not tried on the board yet.

## v0.0.31 (2026-12-24), development build

Note on the letter ring.

- **The touched letter shows big in the middle**: the finger covers the letter it is on, so while you touch
  the ring the letter also shows large in a round light in the middle of the screen. Let go when it is the
  one you want. A letter that no word starts with shows dark there.
- The magnify round the ring stays as it was.
- The puck now carries the 48-pixel font for this.
- Not tried on the board yet.

## v0.0.30 (2026-12-24), development build

Notes on typing a word.

- **Letter ring buttons**: the three buttons inside the ring (back one letter, the word list, cancel) are now
  round, 64 pixels across, set along the inside of the ring, instead of small pills.
- **Word list buttons**: "Letters" and "Use word" are the two round buttons, 100 across, as on every other
  two-choice screen. The list shows five words so they have room.
- **Side columns without a box**: the next letters' columns at the left and right now fade smoothly from the
  middle to darker at the edge, with no box round them. Tap a side or swipe, as before.
- The top and bottom shading of lists fades in without an edge on the new sheen.
- Not tried on the board yet.

## v0.0.29 (2026-12-24), development build

Pick for two-choice screens, and the app's soft sheen.

- **Two round buttons**: every screen with two choices at the bottom (Wipe the puck or Not yet, the payment
  check, Keep on the puck or Use once, Factory reset, Export, the phone steps) now has two round buttons
  100 pixels across, wholly on the screen, a little in from its edge and a little apart, so a tap can't land
  on both. The quiet choice is on the left, the main one on the right.
- **Soft sheen**: every screen's navy is lighter at the top and deepens towards the bottom, like the app's
  page, and every button has a slight shade, its colour deepening a little at the bottom, so it stands out.
- The ball that grows and shrinks in the start-up and the buttons that pop in are still previews only.
- Not tried on the board yet. The sheen is a simple top-to-bottom blend, which the screen draws cheaply,
  but its cost in frames hasn't been measured (Settings > Display > Frame rate shows it).

## v0.0.28 (2026-12-24), development build

Spin a seed made to feel like a real wheel.

- **Swipe anywhere on the screen**: a swipe turns the wheel the way it goes round the middle. Down on the
  right turns it clockwise, down on the left anticlockwise, and the same for up and sideways.
- **Swipe after swipe builds it up**: the wheel keeps its spin between swipes, and each swipe the same way
  adds to it, so five or ten swipes in a row keep it going faster. A swipe the other way slows it and then
  turns it round. A finger held still brakes it to a stop. It counts each time it comes to rest.
- **32 numbers** instead of 16, so each stop adds 5 bits: 26 stops for 12 words, up to 52 for 24 words.
  The chip's own noise is still mixed in at the end.
- Not tried on the board yet.

## v0.0.27 (2026-12-24), development build

Notes on the screensaver seconds and on Spin a seed.

- **Seconds on a sideways drum**: each screensaver step shows its seconds with the lower and higher numbers
  fading off to the left and right. Drag left for more, right for less, or tap a number at the side to step
  to it. Same steps as before: 1 second up to 10, then 15 and 20, then 10 seconds at a time. The minus and
  plus buttons are gone.
- Each step's box now sits beside its words, with the drum under them.
- **Spin a seed takes every flick**: the wheel used to ignore touches until a spin had fully stopped, which
  took about five seconds. Now a touch while it turns grabs it: flick again to spin it on, or let go to stop
  it where it is (that stop counts). A spin also slows down faster, about two seconds from a hard flick, so
  the next one comes sooner, and a gentler flick is enough.
- The small yellow ball on the wheel is gone; it only showed which way the wheel turned. The number under the
  pointer at the top now stays readable while the wheel spins.
- Not tried on the board yet.

## v0.0.26 (2026-12-24), development build

The screensaver settings in three steps, as asked.

- **Three steps, each with its own big box and seconds**: "Dim display after 30 seconds", "Show
  screensaver after another 5 seconds" and "Turn display off after another 5 seconds". Each one can be on
  or off by itself, and each counts from the step before it that is on. "another" shows only when an
  earlier step is on.
- The screensaver (the ball bouncing inside the ring) now starts at its own step, not when the screen
  dims. With dimming off it plays at full light.
- The minus and plus go in steps that fit the number: 1 second at a time up to 10, then 15 and 20, then
  10 seconds at a time (30, 40, 50 and so on, up to 600). Hold one to run.
- A tap on a line's words ticks its box too. "Tap to wake" is written at the bottom.
- New defaults: dim after 30, screensaver after another 5, off after another 5. A puck that already saved
  its own "off" seconds keeps them.
- Not tried on the board yet.

## v0.0.25 (2026-12-24), development build

Notes on two-choice screens, the screensaver settings and brightness.

- **Two matching choices**: every screen with two choices at the bottom (Wipe the puck or Not yet, Cancel
  or Show key, Keep on the puck or Use once, Factory reset, Export, the payment check and the phone steps)
  now splits the bottom dome down the middle into two halves of the same shape and size. The quiet choice
  is on the left in dark blue; the main one is on the right in light blue, or yellow for the hold-to-confirm
  ones.
- **Screensaver settings**: each line has a big box at its left, about 44 pixels, and a tap on the line's
  words ticks it too. The minus, the number with "seconds" under it, and the plus sit under the words.
  "Turn display off after another" now fits on one line.
- **Brightness**: the ring now runs from 0 to 100, so 50% sits exactly at the top. It still stops at 5%,
  in 5% steps. The small slider by the big scan code works the same way.
- Not tried on the board yet.

## v0.0.24 (2026-12-24), development build

The big code you get by tapping an address card, made clear.

- Every address card says "tap the code to show it big" under the logo.
- The big code's title is "Show to scan: Bitcoin #3" (the coin and number), and its button is "Back to the
  card".
- A small sun sits at the top of the brightness slider on the left of every full-size code, so it reads as
  the light. The slider itself is as before.
- Not tried on the board yet.

## v0.0.23 (2026-12-24), development build

Notes on the address cards.

- **Up and down for the next coin**: on a card, swipe left and right for the next and previous address, as
  before, and up and down for the next and previous coin at the same address number.
- **Choose coins** at the top of Addresses: tap coins to tick them; then the list and the up and down
  swipes go through the ticked coins only. None ticked shows them all.
- **Arrows at the rim** show which ways a card can be swiped: left and right, and up and down when there is
  more than one coin.
- **Tapping a card's code** still shows the same address as big as the screen, for an easier scan; it now
  says so ("Scan: Bitcoin #1 address") and its button goes back to the card.
- Not tried on the board yet.

## v0.0.22 (2026-12-24), development build

Smoother screens, a spin wheel that spins, and room for the poem.

- **Faster drawing when turned**: with the screen at 90 degrees (the new 0), every frame used to be resent
  whole, all 130,000 pixels. Now, for 90, 180 and 270, only the part that changed is sent, as when upright.
  The screen also refreshes up to about 60 times a second instead of 30, and the touch is read as often.
- **Frame rate** in Settings, Display: a small count at the top of every screen, frames sent each second.
- **Spin a seed**: the wheel follows the finger from anywhere but the very middle, the flick's speed is taken
  from its last tenth of a second, the speed is held to three turns a second so the eye can follow it, the
  numbers fade a little while it spins fast, and a bright mark on the wheel shows which way it turns.
- **The poem screen**: the warning ("Anyone with it can spend") is at the top in the warning colour, a bar on
  the right-hand rim shows where you are in the poem, the poem fades at the bottom while there is more, it
  ends with "end of the poem", and New poem and Written down are two small buttons.
- Previews of round buttons as slices (halves, thirds, quarters, sixths) in previews/, not built yet.
- Not tried on the board yet.

## v0.0.21 (2026-12-24), development build

The app's poem on the puck.

- **Make a poem** (Home): the puck makes a rhyming poem the way the app does, as strong as 12, 15, 18, 21
  or 24 seed words, from the app's own word lists (core/poem_data.c, made from the app's dictionaries by
  tools/poem_data.mjs, so bigger lists in the app drop in by running it again). Write it on paper, tap
  Written down, and the puck makes the seed from it the slow way, as the app does (PBKDF2-SHA256, 200,000
  rounds, salt "hiu-phrase-v1"), with a ring showing progress. Then Use once or Keep on the puck as for
  any seed. New poem makes another.
- **Checked against the app** (tests/host/poem-against-app.mjs, in the app's own js/page.js): 30 poems made
  on the puck give the same seed words in the app, and 30 poems made by the app give the same seed words on
  the puck, across all five lengths.
- Typing a poem back in on the puck is not here yet: it needs a keyboard for any text.
- Not tried on the board yet, so the stretch's time there is still to be measured.

## v0.0.20 (2026-12-24), development build

Notes on the letter dial, a new way to make a seed, and every seed length.

- **Letter ring**: the letters stay still round the rim, out to the screen's edge (no more thin outer
  stroke). Touch the rim and the letter under the finger swells, its neighbours a little, like the Mac's
  Dock; slide along to move it and lift to write it. The dial no longer turns.
- **Words in the middle sooner**: once two letters are typed, every word that still fits shows inside the
  ring to tap, scrolling if there are many; after one letter they show when there are 15 or fewer.
- The Backspace, List and Cancel buttons are smaller and sit inside the ring, clear of the letters.
- **Spin a seed** (Home): a wheel of 16 numbers flicked round the edge with momentum, slowing like a real
  prize wheel. Each stop adds 4 bits: 32 spins for 12 words, 64 for 24. Every stop, the flick's speed, the
  moment it was let go and the finger's path go into one SHA-256, and the chip's own noise is mixed in at
  the end, so a weak spin can never make the seed weaker than the chip alone.
- **Every seed length**: 12, 15, 18, 21 or 24 words, for Type your words, New seed and Spin a seed. The
  question is now just "How many words are in your seed?".
- **Word list columns**: the column follows the finger sideways and the next letter's column slides in;
  let go past a third of the way, or flick, and it moves on, otherwise it springs back. The next columns
  peek in at both sides with their letters (tap one too), the current letter is a big heading, and the
  confusing "121 to choose" is gone. The two buttons are small (Letters, to go back, and Use word), so the
  words get most of the screen.
- Chip scan and the Click wheel test are gone from Settings (the scan found no motion sensor on board).
- Not tried on the board yet.

## v0.0.19 (2026-12-24), development build

Notes after flashing v0.0.18's screens: rotation, the screensaver choices, a chip scan.

- **Settings survive a USB flash.** The settings and a seed kept on the puck now sit after the app slots in
  the flash (partitions.csv), where the single release file doesn't reach. Until v0.0.18 every USB flash of
  the release file wiped them. Flashing v0.0.19 itself still starts fresh once, because the table moves.
- **Rotation**: 0 is now the way the puck is held, which was 90 before, so a fresh puck starts the right way
  up. The screen is a dial like Brightness: turn a finger round the edge, or slide the number up or down, or
  tap + above it and - below it. 5-degree steps, and it snaps to 0, 90, 180 and 270 when within 10 degrees.
  The turn-left and turn-right icons are gone.
- **Screensaver choices are independent**: dim only, turn off only, or both. The second line reads "Turn
  display off after another" when both are on and "Turn display off after" when it is the only one. Both
  lines are the same size.
- **Brightness** moves in 5% steps.
- **Chip scan** in Settings lists every chip that answers on the touch chip's I2C wires, with a likely part
  for well-known addresses, to check whether this board has a motion sensor or a compass.
- Not tried on the board yet.

## v0.0.18 (2026-12-24), development build

Where the seed lives, a bouncing start-up and screensaver, and smoother screens.

- **Nothing goes on the SD card unless you ask** (docs/STORAGE.md). The backup is your words on paper.
  "Keep on the card" is now **Keep on the puck**: the seed stays in the puck's own flash and survives a
  restart, with no SD card needed. **Export to the SD card** in Settings writes `PUCK/SEED.TXT` after a
  warning, for a copy to take out and keep safe. The puck no longer reads the card at start-up: **Load from
  the SD card** on Home reads an exported copy when you tap it.
- **Delete the seed** deletes the copy inside the puck and does a real erase of the flash area, so no old
  copy stays behind. **Factory reset** asks: keep the seed, delete it, or delete it and erase the SD card.
- **Start-up**: the ring draws itself in the middle of the screen and the ball drops onto its line, with
  "puck" inside. Then the ring grows, the ball falls through the middle and bounces inside with real gravity,
  each bounce lower, until the ring is past the edge and the ball drops out.
- **Screensaver**: the same start, then the ring stops just inside the edge and the ball keeps bouncing
  inside it forever. Each bounce gets its speed back, so it never runs down.
- **Lists**: each row has a soft light sheen across its top.
- **Smoother drawing**: the screen is sent in 60-line strips instead of 40, so each frame takes fewer sends.
  If the memory for that isn't free, it falls back to 40.
- Not tried on the board yet. The yellow and pink strip at the bottom from v0.0.16 is still waiting to hear
  which screen it was on.

## v0.0.17 (2026-12-24), development build

The guided flow, and the notes on v0.0.16.

- **The flow between puck and phone** (docs/FLOW.md), after the routine with an old phone from a drawer.
  Each step says at the top where the next thing happens, ON THE PHONE or ON THE PUCK, then the one thing to
  do, with one main button: bring your seed, check the fingerprint, show the watch key (or "The phone has
  it"), Ready to sign, Listen, check and hold to sign, the signed code ("On the phone: scan this, then Send"),
  then Sent? and Wipe the puck.
- **Use once or Keep on the card.** After a seed is typed, heard or made, the puck asks. Use once (the main
  button) keeps the seed only in memory: it is never written to the card, the flow ends by wiping it, and
  turning the puck off wipes it too. Keep on the card saves it as before. Without a seed, Home is now "Bring
  your seed" and needs no SD card.
- **The bottom button is a dome**: the top of a large circle rising from the bottom edge, bulging up in the
  middle and taller than the old straight band. Only a touch inside the dome presses it.
- **Address cards**: the Back band is the card's own colour a shade deeper, not its colours swapped.
- **Lists turn like a watch bezel**: a finger going round the rim (the outer 40 pixels) turns the list,
  clockwise for further down; ordinary up and down swipes still scroll as before. Home and Settings sit side
  by side: swipe left on Home for Settings, right on Settings for Home.
- **Rotation**: turn-left and turn-right icons instead of arrows, and the picture can be turned by turning a
  finger round the edge, in 5-degree steps.
- **Auto-Lock** (the iOS name; was Sleep timer): "Dim display after 30 seconds" and "and turn off display
  after another 10 seconds", with seconds written out.
- Not tried on the board yet. On v0.0.16 there was a yellow and pink strip at the bottom of the screen on v0.0.16; it is
  not yet known which screen. If it was the address cards' swapped-colour Back band, it is gone.

## v0.0.16 (2026-12-24), development build

From notes on v0.0.14 and v0.0.15.

- **QR codes without the white square.** Every full-size code is now dark blue on the light blue, which fills
  the whole round screen; the code sits square in the middle with a 2-module margin (the QR standard asks
  for 4, but readers need far less on a plain surround). The app's reader (zxing) read all four drawn screens:
  watch key, signed payment, lock code and sound test. A round version with decorative dots out to the edge
  was tried and dropped at the word.
- **The watch key is one code**, not two: version 15 at 3 pixels a module fills the light area. It is dense,
  so in rough phone-camera tests it read as often as the old two-part code did; if a phone finds it slow,
  going back to two codes is a small change.
- **A check on every sound part.** New frames `0xC5 | id | index | count | up to 122 bytes | 2 bytes of
  SHA-256`: a damaged part is dropped alone and the next play only has to fill that part in; the whole
  message keeps its 4-byte SHA-256, and the puck stops listening as soon as that passes. The old `0xC4`
  frames still work. See docs/SOUND.md.
- **Addresses for all 16 of the app's coins**, in the app's order: Bitcoin, Ethereum, XRP, Solana, Tron,
  Dogecoin, Stellar, Zcash, Litecoin, NEAR, Cosmos, Algorand, Kaspa, VeChain, Dash, THORChain. The four
  ed25519 coins (Solana, Stellar, NEAR, Algorand) use SLIP-10 with trezor-crypto's ed25519; Kaspa uses its
  CashAddr. Addresses, paths and private keys for addresses 1 and 2 of every coin are the same as the app's own
  code makes (tests/host/coins-against-app.mjs, 32 of 32). Signing is still only Bitcoin, Ethereum,
  Dogecoin, Litecoin and Dash.
- **Address cards like the app's.** One solid colour from the app's palette (about half inverted), the coin's
  logo (the app's own drawings) and number, the address's QR code right on the card, and the address in
  three monospaced rows. Swipe left for the next address and right for the one before. Tap the QR code for a
  full-size one. The eye shows the back after a warning: the card's colours swapped, the private key's QR code,
  the key itself and its path. It turns back by itself after 10 seconds, and the key is wiped from memory
  when it goes.
- **The coin list** has each coin's logo and its own colour; Back is dark with an outline, so it never looks
  like a coin.
- **Settings:** Display, Microphone, Sound test (moved from Home), Word list practice (the letter dial and word
  list with nothing read or saved), Set up again, Click wheel test, Delete the seed, Erase the SD card,
  Factory reset. Each of the last three explains what goes, then needs the button held for 3 seconds while a
  ring fills. Delete overwrites the seed file with zeros, deletes it and wipes the keys from memory. Erase
  does that and then formats the whole card. Factory reset first asks whether to keep the seed, delete it or
  erase the card, then puts every setting back and restarts. An SD card moves its data about inside itself,
  so an old copy can survive in its chips: for full certainty, keep the card safe or destroy it.
- **No text cut off with "..."** anywhere: a line too long for its room gets a smaller font, and only then
  wraps. Every screen was drawn on the computer and checked.
- New outside code: trezor-crypto's ed25519-donna and cash_addr.c (same repository, tag and commit as the
  rest), and a monospaced font made from DejaVu Sans Mono with LVGL's lv_font_conv (see external/SOURCES.md).
- Not tried on the board yet.

## v0.0.15 (2026-12-24), development build

Fixes and changes from trying v0.0.14 on the board.

- **The bottom edge when the screen is turned.** Once turned, the round edge reaches a pixel or two past the
  picture LVGL draws, and those pixels came out black, so the bottom looked cut off flat. They now repeat
  the picture's edge, so the colour goes right to the end.
- **Smoother scrolling.** Upright, the puck draws the way v0.0.12 did again, in small strips in fast
  internal memory; the whole-frame drawing in slower PSRAM is only used while the screen is turned. The drum
  look no longer scales or fades the rows (each of those made LVGL draw a row twice); rows now get narrower
  and darker towards the ends, which costs almost nothing.
- **Sleep timer** (was Screen timeout): both times change in 1-second steps, and keep going while you hold
  + or -. The second line reads "Then off after another", since it counts from the dimming. Defaults stay
  30 and 10 seconds. The dimming now fades over 1.5 seconds (the chip's own fader); a tap brings it back
  quickly.
- **Settings tidied.** Settings: Display, Microphone, Set up again, Click wheel test. Display: Brightness,
  Rotation, Sleep timer.
- **The microphone is found by itself.** At setup, after you pick the screen setting, the puck listens on
  both microphone inputs: a real microphone gives a faint, always-changing hiss, an empty input reads zero,
  stuck or pinned. If only one sounds real, it's chosen with no question; if it isn't clear, the waveform
  screen asks as before. Settings > Microphone still lets you check or change it.
- **Update software's Wi-Fi password is 8 digits**, new and random each time, shown as two groups of four
  (type it without the space). A fixed password would let anyone nearby who knows it send the puck other
  software while the update screen is open.
- Not tried on the board yet.

## v0.0.14 (2026-12-24), development build

- **Type your words, with a letter dial.** With no seed on the card, Home has Type your words: pick 12 or
  24, then type each word from your paper. The 26 letters sit round the edge like a combination lock, A
  just left of 12 o'clock and Z just right of it; the letter in the light window at 12 o'clock is the one a
  tap writes, or tap a letter on the ring itself. Turn the dial by swiping anywhere: straight lines work (on
  the right side down turns it clockwise, on the left side up does, along the top right does, through the
  middle down or right does) and so does going round in a circle. It clicks and snaps to letters. Only
  letters that can come next in a BIP-39 word are lit; the grey ones are skipped. As soon as the letters
  settle the word (four at most, often fewer), it's written for you; when three or fewer words still fit,
  they show as buttons to tap. The back arrow takes back a letter, or the last word.
- **The word list.** List (or a tap on the letters) shows the words in columns, one for each first letter, or
  the words that fit what you've typed: swipe up and down in the column, left and right for the next letter.
  Use this word takes the one in the middle.
- When all the words are in, the puck checks the last word (it's a check on the others), shows the seed's
  fingerprint to compare with the app, and saves to the SD card on Save.
- **Lists look like a drum**, the row in the middle facing you and the rest leaning away, flatter, smaller
  and darker, with shadows at the top and bottom; the ends of a list give like a rubber band.
- **Start-up:** the puck's mark, a ring drawn round once with a dot dropping into place at 12 o'clock like a
  dial's mark, then the name, about a second and a half before Home.
- Typing a phrase (not BIP-39 words) on the puck isn't in yet: it needs the app's phrase-to-seed steps
  ported to the puck first. Checked on the computer with the real screen code (tests/host/screens,
  screens-v0.0.14.png). Not tried on the board yet.

## v0.0.13 (2026-12-24), development build

- **Addresses.** Home has Addresses: pick a coin and the puck shows its receiving address 1 (the same
  numbering as the phone's watch key), in groups of four, with its path. Next address steps through
  addresses 1 to 20; tap the address for a QR code of it. Checked on the computer with the standard test
  words (abandon ... about): Bitcoin address 1 is bc1qcr8te4kr609gcawutmrza0j4xv80jy8z306fyu and Ethereum
  address 1 is 0x9858EfFD232B4033E47d90003D41EC34EcaEda94, the published values for those words.
- **Menus you swipe anywhere.** The click wheel is gone from the puck's menus. Home, Addresses and Settings
  are a column of big rows: swipe up or down anywhere, the row in the middle is biggest, tap a row to open
  it. The click wheel experiment is still there, under Settings.
- **Settings:** Screen light; Screen angle, which turns the whole picture in 5-degree steps (with Upright to
  go back to 0), kept across restarts, and touches turn with it; Screen timeout with "Dim display after"
  (default 30 seconds) and under it "Turn off after" (default 10 more seconds), which only works while
  dimming is on; Microphone (the setup screen with the two microphones); Screen setting (starts the puck
  again with the setup countdown). A tap on a dimmed or dark screen only wakes it. Screens with a QR code,
  the listening screens and Update software stay lit.
- The board has no motion sensor (the seller's schematic shows none), so the angle stays where you set it.
- How the screen is drawn changed: LVGL now draws into one full frame, and the puck sends it to the screen
  in strips, turned when an angle is set. Not tried on the board yet.

## v0.0.12 (2026-12-24), development build

- **The file now says its own version.** The update page and the puck's "receiving" line read the version
  stored in the file's header, and that had stayed at 0.0.7 since v0.0.7: the build only read main/version.h
  once and didn't notice it change. So v0.0.8 to v0.0.11 called themselves "puck v0.0.7" on the update page,
  though each one was the right file (its SHA-256 matches, and the puck shows the right number once it runs).
  The build now reads version.h again every time it changes; checked in this file's header: 0.0.12.
- **Cancel during an update is safe.** Pressing Cancel while a file was arriving made the puck wait for the
  whole upload to end, so it looked frozen, and if the upload finished anyway, the puck could switch to it on
  the next restart. Now Cancel goes back home at once; the upload sees it within a moment and throws the
  half-written copy away. The puck only ever switches to a file that arrived whole, passed its check, and
  wasn't cancelled; anything else leaves it on the version it had. An upload that stalls gives up after 45
  seconds instead of waiting for ever.
- **An older file is refused** with "That file is v0.0.7, older than this puck's v0.0.12, so nothing
  changed", since that's almost always the wrong file picked by mistake.
- Includes everything in v0.0.11. Installs over Wi-Fi from v0.0.5 onwards. Not tried on the board yet.

## v0.0.11 (2026-12-24), development build

- **The Sound test keeps listening.** After each message it adds the text to what's on the screen and waits
  for the next one, until you press Done. The newest line stays at the bottom and older lines move up off the
  top. The phone plays a message over and over, so a repeat of the same message (same number, same text) is
  not added twice. Locked and unlocked sound both work, and the line at the top says how many were heard,
  whether they were locked, and the speed of the last one. Hebrew joins up across messages.
- **Live typing:** a message starting CARDS:TYPE1: is read the same way as CARDS:TEST1: (base32 of the
  typed text's UTF-8 bytes), for the app's live typing.
- **Screens made for the round display**, the way round watches do it: the main button is the bottom of the
  circle itself, a light band whose flat top sits above the round edge; a second choice is an outlined pill
  just above it; the text sits in the middle where the circle is widest, and only the text scrolls, never the
  buttons. Every screen with buttons uses it: errors, Check before you sign (Don't sign / Hold to sign),
  the seed words, New seed (two round 12 and 24 buttons), Seed heard, Screen light, setup, and the QR screens
  (a thinner band below the code).
- **Text is light on dark blue everywhere.** Some screens showed black text on the dark blue, because LVGL's
  own theme sets black text inside a container. The Sound test result screen with its Listen again button is
  gone, since the test now keeps listening.
- Checked on the computer: tests/host/screens draws every screen with the real LVGL and the real ui.c, as
  the puck would (screens-v0.0.11.png). Not tried on the board yet. Installs over Wi-Fi from v0.0.5, v0.0.7,
  v0.0.8, v0.0.9 or v0.0.10.

## v0.0.10 (2026-12-24), development build

- **Nothing is drawn on a QR code any more.** On every screen with a code (the lock, the sound test, the
  signed payment, the watch key, the Wi-Fi codes) the one line of text now sits above the code and the button
  below it. Before, a title or a "Part 1 of 2" line could run onto the code's top or bottom rows.
- **A wider white border.** Every code has at least 4 white dots of border on each side (it was 2), which is
  what the QR standard asks for and helps a camera find it. The full-size code is 254 pixels, the largest
  square that fits inside the round screen.
- **One code holds up to 667 characters** (was 758), so each dot stays 3 pixels wide. A longer text, like a
  watch key with five coins, goes as two codes that take turns. Before, it was one code with 2-pixel dots, which
  read only from a sharp picture.
- The signed payment's title now reads "Signed 1a2b3c4d, scan it", with the payment's first 8 characters.
- The Wi-Fi codes are 200 pixels, so the steps fit above and the network name and password below.
- Checked on the computer: each screen is drawn as the puck lays it out, then read with two standard
  decoders (zxing-cpp and OpenCV) as drawn, blurred, at half size, and both. The lock code and the Wi-Fi
  codes read in every view with zxing. Two-code watch keys read as drawn; blurred or half size they don't, so
  hold the phone closer for those. tests/host/qr_screen.c and qr_screen_check.py.
- Not tried on the board yet. Installs over Wi-Fi from v0.0.5, v0.0.7, v0.0.8 or v0.0.9.

## v0.0.9 (2026-12-24), development build

- **Screen light.** A short arc on the left edge of every screen that shows a QR code (the lock, the signed
  payment, the watch key, the Wi-Fi codes): slide it up for brighter, down for dimmer, since a very bright
  screen can wash out the code for a phone camera. Home also has **Screen light**, a full ring with the
  percentage. The setting is kept across restarts and across a new setup.
- Includes v0.0.8's full-size lock QR code. Installs over Wi-Fi from v0.0.5, v0.0.7 or v0.0.8.

## v0.0.8 (2026-12-24), development build

- **The lock QR code is now full size**, 246 pixels across like the payment codes, instead of 150 (about
  15 mm, too small for a phone camera to focus on). With its 33 dots across, each dot is 7 pixels, so it scans
  from further away. The instructions and Cancel moved under it to make room.
- Installs over Wi-Fi from v0.0.5 or v0.0.7.

## v0.0.7 (2026-12-24), development build

- **Locked sound now matches the app** (v1.0.260, js/sound.js). The puck still shows a new lock each time it
  listens (`CARDS:KEY1:` + the key in base32); the phone sends `0xE1 | key id | nonce | AES-256-GCM` of the
  usual message, in the same sound frames. The puck opens it with ESP-IDF's mbedtls (the ESP32-S3's AES
  hardware), checks it, and forgets the key. A sound locked with another key says so. Plain sound still works.
- Checked on the computer against the app's own test vector and against Node's Web Crypto, the way the app
  seals: the same bytes both ways, through the sound frames, wrong key and changed byte refused (19 checks).
- v0.0.6's ChaCha20-Poly1305 format is dropped (the app never used it), and its trezor-crypto files with it.
- Same memory layout: installs over Wi-Fi from v0.0.5 with Update software.

## v0.0.6 (2026-12-24), development build

- **Locked sound.** Each time the puck listens (Sign a payment, Seed by sound, Sound test) it makes a new
  random key and shows it as a QR code, the lock. The phone scans it and plays the sound encrypted with that
  key (ChaCha20-Poly1305, RFC 8439), so someone nearby who hears or records it learns nothing. The puck opens
  it, checks it, and forgets the key. A sound locked with another key does not open.
- Sound that comes unlocked still works for now, until the app locks it: the check screen then says the
  payment came unlocked, and the sound test says whether it was locked.
- ChaCha20-Poly1305 is trezor-crypto's (folder chacha20poly1305 at core/v2.13.2), copied unchanged and in
  external/HASHES.sha256. Checked on the computer against Node's own ChaCha20-Poly1305 (OpenSSL): the same
  bytes both ways, and a wrong key or one changed byte is refused (16 checks).
- Same memory layout as v0.0.5, so it installs over Wi-Fi with Update software.

## v0.0.5 (2026-12-24), development build

- **Hebrew on the puck.** The sound test shows Hebrew letters (they were squares) and lays out Hebrew
  right to left, mixed with English, by the Unicode rules. The font is DejaVu Sans 16 that comes with LVGL
  v9.2.2 (already checked file by file against its release), with LVGL's own right-to-left support turned on.
- **Text appears as it arrives.** In the sound test, the text shows part by part while the sound plays,
  marked "not checked yet", and the result screen says "checked" once the whole message has passed its
  SHA-256 check. Only the sound test does this; payments and seeds still show nothing until checked.
- First field result: the sound test on v0.0.2 worked on the puck with the app's new sound test.

## v0.0.4 (2026-12-24), development build

- The signed payment and the watch key now show as **one QR code** instead of several 140-character parts.
  The code is drawn larger (246 pixels, 3 pixels a dot) and holds up to 758 characters, which covers the
  watch key for all five coins (about 670) and a usual payment. Only a longer text is split, into as few
  codes as fit (two for most), shown in turn. The app's scanner already reads both, so the app is unchanged.
- Everything from v0.0.3: Update software over the puck's own Wi-Fi, the web page, two app slots with
  going back if a new version doesn't start. Flash v0.0.4 once by USB with erase all; after that, Wi-Fi.

## v0.0.3 (2026-12-24), development build

- **Update software over Wi-Fi**, so new versions no longer need the USB cable. On Home, open Update
  software: the puck turns on its own small Wi-Fi network (a new password each time) and shows a QR code
  to join it, then a QR code to open its page at 192.168.4.1. Choose the new puck .bin file there (the same
  file as for USB) and press Update. The puck checks the file is a puck version, writes it to its second
  app slot, checks the whole image, and restarts into it. If the new version doesn't start, it goes back to
  the one before. Wi-Fi is on only while that screen is open.
- The puck's web site also has a home page with what it runs (version, app slot, screen and microphone
  settings, SD card, free memory, time on), ready for more pages.
- Marked as the development build on screen: "puck v0.0.3 dev" with a Wi-Fi sign.
- The final offline build is the same source with sdkconfig.offline: no Wi-Fi code and no web page at all.
- New partition layout with two app slots, so v0.0.3 needs one more USB flash (erase all is fine; the SD
  card is not touched). After that, updates go over Wi-Fi.

## v0.0.2 (2026-12-24)

- New **Sound test** on Home: the puck listens and shows what it heard, so the sound link can be checked by
  hand. For the phone's test sound (`CARDS:TEST1:` + base32 of the typed text) it shows the text, its size
  in bytes, the number of parts, the seconds from the first part to the last, and how many parts came
  through damaged. A real payment sound works here too: the puck reports its size and timing and signs
  nothing. Listen again or Done.
- v0.0.1 started first time on the board: screen setup, microphone 1, the click wheel and listening work.

## v0.0.1 (2026-12-24)

First version: one firmware file for both board versions, `puck-v0.0.1.bin`.

- Setup on first start, picked by sight. Screen: the two screen settings take turns, each with a ring
  counting down from 10; tap the round "Tap here" button when the screen looks right. Microphone: a live
  waveform, a round button for each microphone, and "This one hears me". Both choices are saved and kept
  after restarts. Hold BOOT for 3 seconds to clear them and set up again (works with a black screen).
- Round design for the 360 x 360 circle, after round watches: rings round the edge for countdowns and
  progress, the main action as a capsule just above the bottom, lists that shrink and fade towards the edge.
- Home is a click wheel: slide round the edge to move through the choices (15 degrees a step), tap the
  middle to open. Signing is a long press that fills a ring.
- Click wheel experiment (Home, then Click wheel): iPod-style menus with a classic list, faster spins move
  further, no click at the ends of a list, tap the middle to choose, MENU at the top to go back.
- The click is made by the puck from a formula (noise burst plus two short tones), not copied from any
  recording, and plays on the headphone jack (PCM5100A on I2S 1). The board has no speaker.
- Screen settings from the seller's own files: version 1 is Espressif's default ST77916 table
  (ESP32_Display_Panel v0.1.4), version 2 is the table from the seller's version 2 demo.
- Wallet as before: seed on the SD card, payment heard by sound, signed byte-for-byte as the app does
  (86 checks on the computer), signed payment shown as QR codes.
- The release file is named just `puck-v0.0.1.bin`, and the screen shows "puck v0.0.1" (no board code).
- Not tried on the real board.

## Earlier test builds (not versions)

### Test build 0.2.0 (2026-12-24)

Checked against the seller's own files (JC3636W518EN zip). Every pin matched.

- The screen now starts with the seller's own settings instead of a community copy, which differed in
  about 45 values. Board version 1 uses Espressif's default ST77916 table (ESP32_Display_Panel v0.1.4, as
  the seller's version 1 demo does); board version 2 uses the table from the seller's version 2 demo.
  So there are now two firmware files, one for each board version.
- The microphone is found by itself: the puck tries the I2S microphone (version 1) or the PDM one
  (version 2) first, and the other if it hears nothing.
- Notes on the seller's zip in docs/SELLER-ZIP.md.
- Still not tried on the real board.

### Test build 0.1.0 (2026-12-24)

First version of the puck firmware, the offline signer for the Phrase to seed wallet on the Guition
JC3636W518 round ESP32-S3 screen.

- Reads the seed (BIP-39 words, optional passphrase) from `PUCK/SEED.TXT` on the SD card; makes a new
  seed from hardware noise and shows the words to write on paper; or takes a seed by sound.
- Hears the payment by sound (ggwave, frames described in docs/SOUND.md), with a ring that fills as parts
  arrive.
- Shows what the payment does, worked out on the puck: payees, amounts, network fee, change, warnings.
  Signs on a long press.
- Signs Bitcoin (native segwit), Litecoin, Dogecoin, Dash (P2PKH, earlier transactions checked against
  their ids) and Ethereum (EIP-1559), byte-for-byte as the app does.
- Shows the signed payment and the watch key as QR codes, several in turn when long, which the app's
  scanner already joins.
- No Wi-Fi or Bluetooth built in.
- Not yet tried on the real board.
