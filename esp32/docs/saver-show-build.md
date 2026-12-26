# His screensaver show: what the preview has, for building it later
Preview only (Dec 26). Waits for Ofir's OK. Nothing in the app or the puck was changed.
- Page: docs/saver-show-preview.html, made by `node docs/saver-show-tools/build.js "4:15 AM"` from show.js (the show), page.src.html (the page) and the app's own shared/styles.js and js/circle-face.js, so his face and clothes are the app's.
- show.js: every moving number is a spring told where to go; an act is a list of "go there, wait", which on the puck is a table. Acts: rise, hello, chat, hatOn, lift, toss, sneeze, marble, tie, music, yawn, hatOff, rest. A rest of 3 to 7 seconds between any two; the order is shuffled, never the same twice in a row.
- New drawings: hat (a dome, a band, a brim), hand (a palm, three fingers, a thumb, all round-ended lines), sleeve (one thick curve from below the rim, with a cuff; none without shirt or jacket).
- Hat with headphones: the hat goes over the band, the cups stay out below the brim. Lifting it leaves the headphones on.
- Hat is a new check box on Display > Face (the app has none yet). Switching it off makes him take it off.
- Two mends of circle-face.js are in build.js (`mend`): a faint ring was left round a shut eye. Carry them over.
- A touch: he drops what he does (a hat in his hand goes back on), looks at the finger and stays on it for 4 seconds. In the app a touch ends the screensaver.
- With the marbles (our suggestion, not asked yet by Ofir): the show first, then he yawns and shuts his eyes and the marbles bounce as now.
- Cost on 360 x 360 at 30 frames a second, measured on the page's own drawing (tools/cost.cjs, two seeds, 40 seconds each): a frame changes about 2% of the pixels, 7% on busy ones, 12 to 13% at most. The one box round all changes is about a third of the screen, half on busy ones. So redraw his parts, not one box. Nothing measured on the board.
- No sound, no memory of note: about 40 springs and no pictures.
