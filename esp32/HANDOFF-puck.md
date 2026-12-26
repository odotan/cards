# Jonemo's software: handoff (2026-12-26, 22:10, after v1.1.474)

NOW (everything further down is history, older numbers and paths in it no longer hold)
- Live: web, big and small Jonemo 1.1.474. One counter for all three; the next number is 1.1.475. Next in: spin-tray/port (#20) with its text-page.patch, then the web recorder.
- One source: this folder for both boards (main/, boards.c tells them apart; sdkconfig.defaults.esp32c3 and partitions for the small one), shared/ of the web app for menus, styles, settings and the guide.
- Build: big `A=/mnt/project-files/phrase-to-seed IDF_PYTHON_CHECK_CONSTRAINTS=no bash /home/user/lb11.sh`, small `bash /home/user/small.sh`, after `bash /home/user/gen.sh` when shared files changed. A changed sdkconfig default must also go into the build folder's sdkconfig.
- Release: relj.py V "big" "small", pushboth.sh V, commitpush.sh V; GitHub signs both files by itself (key only in GitHub's secrets, never here). Web only: pushweb.sh V.
- Updates over Wi-Fi: main/newer.c, net.c, update.c. It reads release/latest-big.json from GitHub's main branch, takes only a signed, whole, newer file, and marks a version good after 8 s; a crashing one gives way to the old one, and after two tries it is left alone. The small one has one slot and uses jonemo.com/install.

For the next session that works on the puck (Guition JC3636W518, round ESP32-S3, 360x360, CST816 single touch).
Task ud0a04d4abd47111d97de48cc6c240f8c. Read this, then /channel_private/puck-state.md (memory) for history.

## Where things stand
- Line: 1.1 (Ofir reverted from 1.2 at 07:04). Latest build v1.1.427 (426 and 427 not pushed yet: one push with 428 and 429), web + esp32/,
  release/puck-v1.1.427.bin, sha256 170212366d04ec046e2fb2ec707a447e65eac45a5e9e58315a91278a43065907.
- The paused 1.2 work is in snapshot-1.2.23/ and fresh/ (also on the app repo's branch rebuild-1.2). Don't build it.
- Source of truth for the puck: this folder. old-1.1/ holds 1.1.343-9's ui.c and styles header, for comparison.

## One codebase, one version (Ofir 08:05-08:06)
- Every release is ONE commit in the app repo (github ODOTAN/cards) holding the web app and the puck (esp32/).
  The app thread (session_01NJgsxoDa5A9aAEY46ZERkY) owns the commit and picks the number N.
- Flow: the app thread messages the number N, you set main/version.h to "1.1.N" and the top CHANGELOG heading to
  "## v1.1.N (date)", build with lb11.sh, write release/latest.json, run tools/versions.py, then message it
  "puck N ready" with the sha. It copies this folder into esp32/:
  tar cf - --exclude=__pycache__ --exclude='puck-v*-*.bin*' --exclude=snapshot-1.2.23 -C /mnt/project-files/puck-firmware . | (cd esp32 && tar xf -)
- Web-only releases still get a puck file at N. No dash builds (1.1.343-N) any more; no separate puck pushes.
- Commits are Ofir's only: author and committer "Ofir <3214133+ODOTAN@users.noreply.github.com>", no Co-Authored-By.

## Build and check
- /home/user/lb11.sh (copy in tests/host/render11/lb11.sh): makes core/styles_defaults.h (tools/styles11_data.mjs), core/menu_defaults.h
  (tools/menu_data.mjs) and core/settings_defaults.h (tools/settings_data.mjs) from the app clone /home/claude/cards, or from A=/mnt/project-files/phrase-to-seed (the app thread's staged release)
  (git pull it first), builds with ESP-IDF 5.4.2 in /home/user/pb/src (build-005), merges release/puck-v$V.bin and
  writes .sha256. Log /tmp/lb11.log. Run it with bash (it isn't executable). Don't use lb.sh (that is 1.2's).
- Renderer: bash /tmp/mk12new.sh in /home/user/hr builds r12new from main/ui.c (harness render12.c; styles header
  read from /tmp/sty11/styles_defaults.h, so copy core/styles_defaults.h there first). Run it from its own folder;
  it writes ./shots (about 4200 .ppm). Sheets: python3 /home/user/tools/sheet.py 'glob' out#.png per.
  /tmp and /home/user are not kept between sessions: copies of the harness are in tests/host/render11/
  (mk12new.sh = the gcc line, render12.c, seal_stub.c, stubs/, lv_conf.h, build_lvgl.sh for liblvgl.a, sheet.py).
- Previews go in previews/ (v1.1.398*.png are the latest); show only the screens that changed (Ofir 08:10, usage).
- Every build: a line at the top of the Claude Doc "Puck downloads" (project 5bc8b439-63da-463a-842b-6914faa0b021,
  body node 5cbc31ca-de54, now rev 32; insert before the newest listItem, find its id by reading the doc), and the
  .bin path + sha in the report (the coordinator attaches the file; this thread hit its attachment limit).

## What 1.1.427 changed
- ui.c: every screen of circles has its arc at the bottom (Back; on Home, Settings), one film for in and back, `cover` for what comes out of the arc. scene_t keeps the old screen's own arc, name and eyes, as head_l and eye_w belong to the next screen by the time its picture is made.
- circles.c: circles_settle keeps 24 layouts and has a lock; circles_soon works one out on core 1 beforehand (map_soon, coins_soon, addresses_soon).
- Address pages: ap_code on a task of its own on core 1, letters on LVGL's side; nothing while fm.on. address.c is the one way an address is cut into rows, js/circle-address.js on the web.
- His eyes: eyes_look in film.c and draw() in js/circle-face.js are the one place that says which color is the ball; shared/styles.js face.on_light.
- components/ggwave/puck.cpp builds ggwave with 1216 frames in place of 2048; only Fast and Fastest are listened for. sound_start makes room first (ui_spare).
- dome.c: one map for every screen, a code no longer has its own.
- Tests: tests/host/emulator (shim.keep walks, shim.monkey taps wildly), render11/nw.c, nu.c, mv.c, ca.c, na.c, pull.c, qrs.c.

## What 1.1.426 changed
- See the CHANGELOG: both of the wire's halves on one core, crash.c, the light after the first picture, only his eyes to start with.

## What 1.1.425 changed
- main/display.c: every picture is finished in one frame in the outside memory, laid out as the panel's own rows, and a task on core 1 (send_task) sends what changed; put_piece turns each piece into it and waits for rows that still have to go. display_paint draws a whole picture past LVGL on both cores (help_task), in bands down the panel's rows; film_show in ui.c uses it. No strip goes out by itself any more. Any other angle than a quarter turn works as before.
- main/film.c: film_ready works out what each row needs once a picture, film_rows only reads it. main/dome.c: dome_lay goes on a screen's own ground (glass_shade in ui.c), not over the finished picture, and dome_keep is gone; dome_edge_ready before two cores draw.
- shared/styles.js: moves.faster divides every time of going from screen to screen, puck and web; map.cover and cover_back are 1; coin_colours has 12 whites; face.self.
- Web: ground() and fillBall(..., grows) in circle.js, lay() in circle-dome.js.
- Tests: tests/host/panel (README there), render11/cw.c taps every coin under More coins.

## What 1.1.424 changed
- The map (docs/circles-map-build.md), on the puck only; the web app's comes in the next version. main/circles.c settles the circles, main/film.c draws the way between two screens straight into the drawing memory (LV_USE_SNAPSHOT is on for the picture of the old screen), and in ui.c: arc_* and came_* (where Back stands and what was pressed), map_lay and head_fits (where the circles, the name and his eyes go), show and film_* (the way in and back), arrive_* and mm_arrive (what pushes and drops in after it), page_fit (a page beside its arc), pull_* (a finger pulling). Which circles peek in: EDGE in make-shared-menu.py, item.edge in shared/menu.js. Numbers: shared/styles.js map and look.
- Arcs: dome_edge in main/dome.c, arc() in js/circle-dome.js, setting arc_edge.
- The face: mouth is 0, 1 or 2 and smile is gone; brow and mouth start on. face_load carries old choices over and face_keep saves all of them with any change; the web app the same (FACE_KEYS in circle.js).
- Tests: pull.c (a finger pulls screens in), walk12.c follows the arc wherever it is, mp.c takes pictures along a path of names, tm.c times the slow parts.

## What 1.1.423 changed
- Dome on: shared/settings.js dome 3, screen_edge 625 and coin_edge 1250 (hundredths of a per cent of the width, no marble for the two yet). main/dome.c, js/circle-dome.js. Pictures: tests/host/render11/ed.c, puck12/dome-screens.mjs.
- One carousel: main/carousel.c/.h (carousel_make, carousel_set, carousel_fill) and js/carousel.js (window.CAROUSEL), numbers in shared/styles.js carousel; five: true keeps five in view, for the word lists. lv_roller, drum_*, word_window and the web's word_wheel are gone. Tests: car.c, car2.c, puck12/carousels.mjs.
- main/circles.c/.h and shared/styles.js map: where the circles of the coming map settle; not built in yet.

## What 1.1.422 changed
- An arc always reaches the rim: dome_edge() and bottom_arc.edge_px are gone; web toRim() clips a pixel past the circle. outer_circle.line_px is the web's line round the 10 times circle.

## What 1.1.421 changed
- No arrows: dome_back() draws only the page's name or the small eyes; a swipe up from the arc is Back. My colors: myc_dots, shared/styles.js palette_dots. Home is on shared/menu.js bottom_arc.no_back; row_is_dome() and message arcs are gone. Tests na.c, ar.c, walk12.c.
- Dome (main/dome.c, shared/styles.js dome, ball_make() in ui.c; web js/circle-dome.js, fillBall(), overGlass()): complete but off: settings.js dome default 0, and its marble is a comment in make-shared-menu.py. To switch on: uncomment it, default 2, settle dome.coin; tests dm.c, dc.c, dome-setting.mjs.

## What 1.1.420 changed
- Only the number; the web app's four reading pages were mended (js/circle.js gives api.wheel to them).

## What 1.1.419 changed
- Opening: only grow_ms in shared/styles.js opening (2650), so that the ball rests on the ring; test rest.c.

## What 1.1.418 changed
- Opening: shared/styles.js opening (all its times and speeds), mk_split in ui.c; the screensaver's mk.loop keeps its own numbers. mm_hand's order is Home's marbles' order.
- Ears: shared/styles.js clothes.parts, settings keys headphones, earphones, earbuds; checks with the same group in shared/menu.js turn each other off. The check list is a scroll container (check_page), on the web rollStep in circle.js.

## What 1.1.417 changed
- Addresses: ap_* in ui.c and paintAddress/grabAddress/sheet in js/circle-wallet.js, sizes in shared/styles.js addresses. Three pages drawn once and moved by whole pixels. The round cards (cr_*) are gone.
- Coin colors: shared/styles.js coin_colours has fill, ink, inverse, address and source for each coin. A marble's into is the color of the screen it opens, and the zoom goes from one to the other.

## What 1.1.416 changed
- Face page: check_make/check_draw in ui.c and drawChecks/grabCheck in js/circle.js draw any page of check boxes (shared/menu.js checks, shared/styles.js checks). face_on(k) and HE.has() count Smile as a mouth.
- Clothes: layers of points in shared/styles.js clothes, drawn by him_dress in ui.c (one small picture, behind the marbles) and dress() in js/circle-face.js. render11/su.c shows every mix.

## What 1.1.415 changed
- Moods: MOOD_* in ui.c in the order of STY_FACE_MOODS; body_with(s, bottom, mood) is a column with him over the title, screen_note takes the mood first. Web: mood on a screen in js/circle.js and circle-wallet.js.
- The bar: him_says(screen, words, mood, part) for something that goes on, him_tell(words, mood) for news on Home (bar_* and him_step in ui.c); web says() and tell() in js/circle.js, drawn by bar() in js/circle-face.js. Words too long for the room are written as plain text, as before.
- render11/sy.c shows the bar and its rules, walk12.c fails when his face is over anything to read (ALLFACE=1 with everything on). Web: puck12/says-home.mjs, says-pay.mjs (with fake-net-sends.mjs, nothing real is sent), says-sound.mjs, faces-all.mjs.
- The address screen waits for his pick of a drawing; the round cards stay until then.

## What 1.1.414 changed
- Bottom arc: arc_leads in ui.c is the one table of what each Back opens (page name and colours; a new Back callback needs a row, or the walk test fails), dome_back draws the arrow and the name or the eyes, arc_split cuts at STY_DOME_SPLIT. Web: leads(), arcPair, backTo in js/circle.js. Names come from bottom_arc.pages in phrase-to-seed-tools/make-shared-menu.py. walk12.c and puck12/arc-names.mjs hold every arc against the screen Back opens.
- His face: face_draw in ui.c and js/circle-face.js, numbers in shared/styles.js face, settings brow, lash, nose, mouth. render11/fc.c shows every mix awake and asleep. The web file already takes the parameters for faces (lids, brows, mouth), which come next.
- Web only: hidden wallet and passphrase in the circle, js/circle-hidden.js over WALLET_UI.hidden and .pass, shared with the Classic pop-ups. Tests: puck12/face-hidden.mjs, hidden-check.mjs.
- Waiting for his yes: the address wheel in docs/address-wheel-preview.html, which replaces the round cards. Next after that: faces and the stretching bar.

## What 1.1.413 changed
- Addresses: round cards, cr_draw_card, cr_put and cr_paint in ui.c, card(), put() and paintCarousel in js/circle-wallet.js; sizes in shared/styles.js carousel, turning and fading by its wheel values. note() (warnings on Check before you sign) is a circle too. Looks: puck12/addresses-look.mjs, render11/pc.c, nt.c; codes: puck12/addresses-codes.mjs, render11/qrs.c with qrs-read.mjs; every web screen: puck12/every-screen.mjs.
- Left as they are: the Classic view and its pop-ups (the square version he kept), the iPod's list, the rounded windows of the word wheels, the Long press to exit pill.
- Decided (Ofir 12:03): the screen is not kept lit longer while words show.

## What 1.1.412 changed
- Eyelids: eye_lids() in ui.c and the eyes in js/circle.js, one low lid from shared/styles.js eyelids. Wheel shading: wheel.ink_*_deg; the web's wheel of words has its own in word_wheel. Looks: puck12/eyes-shut.mjs, puck12/wheels-look.mjs, render11/ey.c.
- Waiting for Ofir: eyebrows, lashes, nose, mouth and faces (docs/faces-preview.html), the name in the bottom arc (previews/bottom-arc-names.png).

## What 1.1.411 changed
- Screensaver times: sleep_due/sleep_check in ui.c, sleepTick/poke in js/circle.js. sleep_stage is now display_sleep's level (0, 1 dim, 2 off). saver_held / held: between the first tap (light) and the second (ends it). saver_carry / saverCarry: older saved times, once (sleep_v 5).
- A web screen with a QR code is marked code: true (circle-wallet.js); the puck's have keep_awake.
- Tests: render11/so.inc, and phrase-to-seed-tools/puck12/sleep-order.mjs with SLEEPS=1. whole.mjs keeps every other web test awake.

## What 1.1.410 changed
- The bottom arc's whole circle in the zoom: zoom_arc_make/zoom_arc_place beside the growing marble, arc_up / mm_arc_up = the next screen's arc is in place already, only its word fades in. Web: zoomArc() in circle.js. Test: tests/host/render11/za.inc and phrase-to-seed-tools/puck12/zoom-arc.mjs.

## What 1.1.409 changed
- Physics by the fall time (0.5 s), throws eased (mo_eased), Gravity and Fall time one number (fall_time). Wheels drawn by drum_write() from shared/styles.js wheel.
- Screensaver pace (mm_pace) set from the hits it counts. dome_edge(): the thin line across the bottom arc. Lids in sheen_at() colours.

## What 1.1.408 changed
- Web only: the version is in the bottom right corner again (#cz_ver in js/circle.js, shared/styles.js version_label). The puck shows it only in About.

## What 1.1.407 changed
- Web only: paying from a watch key in the circle (js/circle-wallet.js puck, puckpay, payqr; the player is js/circle-sound.js player()). Test: phrase-to-seed-tools/puck12/puck-pay.mjs, with a signed payment made in the test and a network that refuses to send.
- Hidden wallet and passphrase are only in Classic view; the circle has no way to them yet.

## What 1.1.406 changed
- Web only: js/circle-pages.js (reading pages; words from js/wallet-ui.js pages(), sizes shared/styles.js reading) and js/circle-sound.js (Sound test; liveTyper in wallet-ui.js). Tests: phrase-to-seed-tools/puck12/pages.mjs, sound-test.mjs.

## What 1.1.405 changed
- Web only: js/circle-poem.js, the word wheel (Ofir 09:38), over js/page.js APP_POEM. Sizes: shared/styles.js word_wheel. Whole-app test: phrase-to-seed-tools/puck12/poem-words.mjs.

## What 1.1.404 changed
- Marble physics: mm_tick in ui.c and step()/one() in js/circle.js are the same model. Gravity = 4 R / fall², bounce = sqrt(elasticity), an energy thermostat at 1 (mo_keep). A marble past the edge (out) meets no other and is pulled back to the circle. Values: shared/styles.js motion; out_most (web) and out_most_puck.
- aimed: a coin thrown at Add coins. Only an aimed or held coin can go in; it flies over the others.
- Screensaver: saver_show/saver_hide, mm_saver (running), mm_sink (after the touch). Values: shared/styles.js saver.
- Fall time and Elasticity: screen_fall, screen_elastic, one tenths_picker wheel. The saved Gravity level is not read any more.
- Host tests: gr.c (throws, bounces), st.c (settling), sv.c (screensaver), ix.c (Interaction).

## What 1.1.403 changed
- Address carousel: cr_* in ui.c, one canvas picture with 5 cards in PSRAM; carousel(deg, r) is the wheel for the Screensaver's numbers too. Values: shared/styles.js carousel, coin_colours. Host tests: tests/host/render11/ca.c, qrs.c.
- Toggles: "toggle" on an item in shared/menu.js. menu_do takes on (its state) and asks (a question first); menu_item .on/.state; mm_word() writes a marble's name and state; mm_radii() sizes; mm_again() after Letters changes. page_face() paints a page flat or with its sheen. Host test: tg.c.
- Web: js/circle-wallet.js is the wallet inside the circle; circle.js calls it through CW. Whole-app test: phrase-to-seed-tools/puck12/whole.mjs.

## What 1.1.402 changed
- Eyelids: eye_lids() draws both lids into one shared 30x30 buffer from STY_LID_* (shared/styles.js eyelids), only when lid_t changes. Web: eyes() in js/circle.js, same rule. Host test: tests/host/render11/ey.c.
- Web only: bottom_arc.edge_px, the stroke round the circle; Inertia friction line in js/circle.js restored.

## What 1.1.401 changed
- Arc: arc_make()/add_back()/arc_back_and()/arc_split() take no top; DOME_TOP is shared/styles.js bottom_arc.top (312).
  round_main() is the one round main button (was chord() with ACT_TOP). chord, ACT_TOP and ACT_TOP_QR are gone.
- mm_tick: contact rules as gm_tick's (slow, roll, soft overlap), steps of 1 ms or less, a rest check every 250 ms.
  mm_settle_unseen() drops the marbles again, up to 6 times, when one rests over the words.
- Tunnel: mm_tunnel, mm_tunnel_takes, mm_eat(). Set by screen_addresses; mm_items is the list, one for one with mm[].
- menu_item.here: a tap acts in place (Add coins). Key "coins": 0 means the starting set, SET_DEF_COINS (15).
- wheel.c hold: a long press with the finger still. menu.js no_back has ipod.
- Host tests: aj.c (trembling per 250 ms at 16, 33, 50 ms a frame), ac.c (Add coins), tn.c (dropping coins), qrs.c + dq.mjs (codes).

## What 1.1.400 changed (jitter)
- display.c has three ways out: UPRIGHT, QUARTER (the usual: Rotation 0 is a 90-degree turn) and ANY_ANGLE. QUARTER draws
  into strip 0 and turns into strip 1, all in internal memory. The cause was worked out from the code, not measured:
  ask Ofir for the About numbers (Menus, Game, Sing: fps, ms, slowest). Goal 16 to 17 ms.
- mm_play, gm_play, sg_play: step, then lv_refr_now(). Touch (touch.c) and Sing's pitch (audio_rx.cpp mic_pitch_start)
  are tasks on core 1.
- Internal memory: 77 KB left after linking (36 KB before). LV_ATTRIBUTE_FAST_MEM_USE_IRAM costs 63 KB: don't.
  Build settings changed in sdkconfig.defaults; an old build-005/sdkconfig needs the same edits.
- pf.c counts the changed pixels and host time of a frame for menus, Game and Sing.
- If it still jitters: draw on both cores (LV_USE_OS FREERTOS, 2 draw units), or the panel's own sync if it is wired.

## What 1.1.398 changed
- Back: marble screens opened by a zoom never ran their physics timer, so the arc stayed below the glass. It now rises by
  its own animation (mm_arc_rise). show() adds a Back to any screen that has neither the arc nor an id in MENU_NO_BACK
  (shared/menu.js bottom_arc.no_back). Back goes exactly one screen back.
- Walk test: tests/host/render11/walk12.c taps every marble on every screen, checks the arc is up and that Back returns to
  the screen it came from ("0 failures"). SHOTS=1 writes a picture of each. Run it before every build. pv.c/pv.inc: small
  behaviour checks (Welcome drag, a marble let go, the Game at rest, Sing quiet and loud, palettes).
- Games: no arc, long press to Extras (game_exit), pop-up from shared/menu.js (MENU_GAME_POPUP). iPod has the arc.
- Screens with a big code are drawn between code_page() and code_page_end(), wholly in the base pair.
- Palettes: pal_begin()/pal_end() round every palette change recolour the open screens (as circle.js repaint()).
- Zoom times and the poem gap come from shared/styles.js (STY_ZOOM_*, STY_POEM_GAP_EM).
- 1.1.399: Settings > Display > Flat look, key "flat" in shared/settings.js, default 0, on both builds (ui.c `flat`,
  circle.js GLOSS and html.flat). FLAT=1 ./walk draws every screen flat: look at those too when you change a screen.
- Check a payment: Hold to sign is the right half of the arc, so the whole address shows.
- Build: dl.espressif.com can be blocked; install ESP-IDF's Python parts from PyPI and set IDF_PYTHON_CHECK_CONSTRAINTS=no.

## What 1.1.397 changed (the shared-source work)
- shared/menu.js (app) drives Home, home_kept, Settings, Display, Sound, Security, Extras, Colors, Factory reset:
  order, words, titles, looks [colour name, inverse], "on" lists. The puck keeps only menu_do tables {id, callback,
  arg} per screen (menu_from() in main/ui.c). Looks are resolved by mm_look(), a copy of the app's tintBalls
  (js/circle.js): taken look -> other look -> next colour; colours closer than STY_COLOUR_SAME (25) count as one.
- Palette: MENU_PAL_INIT (base first) and MENU_DEF_PLACE (app order index -> puck place). pal_def comes from it.
- Settings opened by swipe takes Home's Settings marble colours (as when tapped), so it is Lavender like the app.
- Bottom arc: marble_menu once capped it at r 112 like a marble (fixed in 1.1.397, Ofir 08:15).
- Bottom arc (was "dome"; Ofir 08:04 names: bottom arc, top arc, left arc, right arc): STY_DOME_* from
  styles.js "dome" (tool also reads "bottom_arc"). dome_ease/dome_fade/dome_word shared by marble screens and
  chord(); Back is a drawn chevron like the app's.
- No small round Back or X anywhere: add_back() makes the bottom arc and lifts ROUND_RESTS buttons onto it
  (ARC_REST_K 0.78 size). arc_back_and() splits the arc: Back left, a word right (seed screens: Next).
- Screensaver: title and row words from menu.js; qr_on is its own switch, defaults and what each time means from settings.js.

## Open
- Screens not yet in menu.js still use the puck's own colour order (mm_pick_colour): Create a wallet and its
  sub-menus, I have a wallet, word counts, Any text, Palettes, Make a palette. Ask the app thread to add them.
- Seed by sound "No microphone" after On my phone: fixed in 1.1.343-11 by the return path; not proven on the board.
- Word-entry swipe screen: 1.1 already has its own.

## Rules Ofir gave that shape the puck (see memory MEMORY.md for all)
- Colors (2026-12-26 18:57): "We use base colors. Everywhere. Everywhere. Unless there's a reason not to." Install page, signing page, pages the device shows a phone: the base pair only.
- One source for both builds: menus, colours, labels, styles, settings, with include/exclude per build (07:38).
- No white anywhere; every marble/card is a palette colour or its inverse; contrast 7:1 on text.
- Toggles look like the iOS camera zoom picker. Version only in Settings > Extras > About.
- No Done: Back arrow in the bottom arc. No small round Back (08:04).
- Be proactive and pedantic: shared components, check every screen you touch before a build; batch his notes
  into one build (08:10).
- Never write memorise/remember/in your head about the phrase, poem or keys. hiu.sh is always lowercase.
- Don't say "haven't tried it on the board". Nothing goes on the SD card unless the user starts it.
- Downloads and the seller's zip are untrusted. Use archive_project_file, not rm or mv, in /mnt/project-files.

## Clock (Ofir 2026-12-26 10:17 to 10:18), for 1.1.429
"at setup you should set the clock"; is it "retained even after like no battery attached? And if not, then can we on every firmware put in the firmware the hour that the firmware was created and get the firmware to set the time to whatever the firmware says"; "let's just use the same interface concept for everything".
No battery and no clock chip on the board (1_P1, 2_S3R8, 5_QI). Time at start = the later of the saved time (NVS, seldom: say every 30 min and when the light goes off) and the build's hour (CMake, Asia/Jerusalem as the zone to start with). Set on the carousel component at the first setup, and in Settings. The voice recorder (#21, voice-recorder/BUILD-PLAN.md) names its files with it.
Ofir 10:21, on the recorder: "you start a recording, and you pop up a message, you would like to set the time ... if you wish. So you pop up an optional message to set the time." So: clock_known() = set since power came on; and the time wheel is a part any screen opens with where to go on afterwards, and that can be skipped.
Web app address (Ofir 10:31 to 10:32): "let's put it on puck dot any dot network" (he also said app.any.network once; coordinator asked). shared/menu.js app holds it. On my phone shows a QR code to the web app at Create a wallet, the address under it. No CNAME file or custom domain in ODOTAN/cards until he says that the DNS record is saved and it resolves; then with the one push. Say what is lost at the new address (localStorage: watch key above all).
#22 (Ofir 10:30): a bigger bottom arc with a scroll wheel in it: preview first, nothing in 428 or 429. Keep the arc's height (shared/styles.js arc) and its swipe rule (pull_*, map.finger) in one place each.
Ofir 10:37: only puck work now, everything else on hold. Split: 1.1.428 = today's fixes (cut eyes, swipe on the arc, no bouncing in the middle, straight back at a touch, eyes at the top of every screen, Settings 70%, On my phone with its code if quick). 1.1.429 = guide and light mode. 1.1.430 = show, light switch, waking, clock. Then the one push. The guide's and light's code is already in ui.c, off, and their two circles are kept out of Settings until 429 (menu.js "later").
Ofir 10:42 (replaces the split of 10:37): "I just need one final version": 1.1.428 holds everything (fixes, On my phone, guide, light, show, light switch, waking, clock). Hand over only the last file; a part that holds things up or makes it less smooth stays out, tell the coordinator. Not in it: the recorder, the scroll wheel, Wi-Fi updates.
Web, 1.1.428 (Ofir 10:44): the circle takes 95% of the screen's width by default, the whole circle always in view, centered, no sideways scroll; one number in shared/styles.js; check 320, 360, 390, 430 px and the iPhone's browser bars.
Web zoom (Ofir 10:47): a setting, slider 10 to 400% of the screen's SHORTER side, default 95 ("if you selected 95%, then it's almost the entire width or height of the screen"); the app opens at it and comes back to it. Display, web only. Double tap on an empty spot in the circle zooms in there; once zoomed in it zooms back out; double tap outside goes to the default. A tap on a circle or arc acts at once. Zoomed: one finger on an empty spot moves the picture, pinch works, the arc and Settings stay reachable at 400%. Check whether the puck's own double tap still works and tell. Don't hold the puck's file for it.
Ofir 10:48: "let's prioritize the web app. Before anything. Even before the puck." Order now: the web side of each item, then the puck. Also: look over live 1.1.425 and 1.1.427 at phone size; get the 1.1.427 commit ready, push only on his yes through the coordinator.
1.1.427 pushed 10:52 (6adddc4), live. How: bk/main427, core427, web427 over the current folder in the clone, tools with the 428 lines taken out. From now on every finished web version is pushed when checked (Ofir 10:48: "the latest version of the web app should be online as soon as possible"); the puck file is still one final one.
Web first item (Ofir 10:50): a mask: nothing outside the round screen, at rest and in every move, any size; replaces the rule that thrown marbles fly outside it.
#22 scroll wheel: yes (Ofir 10:51), after the build being finished; plan in /mnt/project-files/arc-wheel (9 mm, 6 s).
1.1.428 pushed 10:58 (1abf065): WEB ONLY (mask, one circle size, 95%). So the final puck file gets the next free number, not 428. Push the web alone with /home/user/pushweb.sh V (NOT="files to leave out", message in /tmp/msg). Next (Ofir 10:55): "push to Git as soon as I can see him dancing": the show in the web app, docs/saver-show-build.md. Then Extras: Game and iPod shaded unlike the others (Ofir 10:59, on 1.1.427, probably the puck).

## 1.1.442 (2026-12-26 13:10): his show on the puck; pushed with the web app (cbe191f), given to Ofir
- main/him.c (vector painter of him, 2400 points, row lists), main/show.c (hand port of js/circle-show.js, compared step by step: node tests/host/show/show_test.mjs), ui.c "his show, the screensaver" (struct sw). Whole pictures by display_paint on both cores, LVGL's invalidation off meanwhile. sw.pic lives in internal memory only while he plays (him_new(true), him_free at the end); all other pictures of him in PSRAM.
- The show has ONE switch, the bulb with a Y (10:52); dark mode is only in Settings (10:48). His band: styles clothes.rise .4 (10:48). Dark mode's icon in Settings (web and puck, next version): docs/switch-icons cut4 light, cut4L dark, one 180 degree flip.
- Settings is worked out at the start by settings_soon (five sizes tried, 0.9 s before). Look for "SLOW" over 200 ms in the emulator's log before a release.
- Release: /home/user/pushboth.sh, then /home/user/commitpush.sh V. Emulator: /home/user/q442b.sh (his show, wild taps), qb.sh + qr.sh. An evening's rule: web list first, then the next puck file (clock, Interaction page, tall wheel, poem scroll and words in place, guide on the web).

## 1.1.447, what is new in the code
- `main/rows.c`: where a text breaks and where a row may stand (`rows_fit`, `rows_half`), the same rule as the web app's `js/circle-rows.js`; `tests/host/rows/rows_test.mjs` compares the two. In `ui.c` every screen goes through `texts_even()` in `show()`; a label whose text changes later is said with `label_says`.
- `main/clock.c`: no battery and no clock chip, so the time is the later of `PUCK_BUILT` (`main/version.h`, set to the hour of each build, Israel time) and the last one saved.
- `core/bulb_data.h` is made by `tools/bulb_data.mjs` from the web app's bulb. `more_make()` is the round down arrow, the end mark and the fading rows of any text longer than its place.
- Update software: the access point is made once (`ap`), also after a start that failed. Wi-Fi's memory is not given back when it stops: worth doing with the updates over Wi-Fi (#16).
- Checks on a computer: the walk through every screen, with and without the guide, in light, capitals and flat (`NOGUIDE`, `SHOTS`, `K_light=1`, `K_caps=1`, `K_flat=1`), prints BAD, ON TEXT, EDGE, UNEVEN. The caret `_` while typing, `Scan, then` and the outer letter columns of the word list are known and fine.
- Wild taps in the emulator can press "Set the screen up again", which restarts on purpose: the run prints `RESTART asked for at`.

v1.1.452, the pad (replaces the metal wheel): main/roll.c/.h and js/circle-roll.js, two ways each; numbers shared/styles.js arc_pad, bottom_arc.top (arc only for a tap), arc_pad.top (with a pad), arc_pad.held_top (under a finger). In ui.c a screen says pad_room() before anything takes its place over the arc, then arc_turns(0 sideways / 1 up and down, object, read, turn) before show(); pad_lift(object, pixels) for what makes room while the arc is tall; dome_top and arc_top are this screen's. A page that turns out too long gets its pad in pad_late(). arc_corner() is where a circle rests in the arc's corner. Hold to sign has no pad and keeps the round arrow (more_tick). Tests: hr/pd.c and hr/pe.c (taps, swipes, growth), emulator qb/shim.pad1 and shim.pad2, web phrase-to-seed-tools/puck12/arc-pad.mjs.
v1.1.451 is only the web's link picture (docs/link-dropped.py, number 1, seed 13); there is no puck file with that number.
