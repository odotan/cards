# Puck firmware: handoff (2026-12-25, after v1.1.397)

For the next session that works on the puck (Guition JC3636W518, round ESP32-S3, 360x360, CST816 single touch).
Task ud0a04d4abd47111d97de48cc6c240f8c. Read this, then /channel_private/puck-state.md (memory) for history.

## Where things stand
- Line: 1.1 (Ofir reverted from 1.2 at 07:04). Latest build v1.1.397,
  release/puck-v1.1.397.bin, sha256 c95580058b912d72fd08df6c288f10c439905cc337d03be514b331dc330cbc7b.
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
- /home/user/lb11.sh: makes core/styles_defaults.h (tools/styles11_data.mjs), core/menu_defaults.h
  (tools/menu_data.mjs) and core/settings_defaults.h (tools/settings_data.mjs) from the app clone /home/claude/cards
  (git pull it first), builds with ESP-IDF 5.4.2 in /home/user/pb/src (build-005), merges release/puck-v$V.bin and
  writes .sha256. Log /tmp/lb11.log. Run it with bash (it isn't executable). Don't use lb.sh (that is 1.2's).
- Renderer: bash /tmp/mk12new.sh in /home/user/hr builds r12new from main/ui.c (harness render12.c; styles header
  read from /tmp/sty11/styles_defaults.h, so copy core/styles_defaults.h there first). Run it from its own folder;
  it writes ./shots (about 4200 .ppm). Sheets: python3 /home/user/tools/sheet.py 'glob' out#.png per.
  /tmp and /home/user are not kept between sessions: copies of the harness are in tests/host/render11/
  (mk12new.sh = the gcc line, render12.c, seal_stub.c, stubs/, lv_conf.h, build_lvgl.sh for liblvgl.a, sheet.py).
- Previews go in previews/ (v1.1.397.png is the latest); show only the screens that changed (Ofir 08:10, usage).
- Every build: a line at the top of the Claude Doc "Puck downloads" (project 5bc8b439-63da-463a-842b-6914faa0b021,
  body node 5cbc31ca-de54, now rev 31; insert before the newest listItem, find its id by reading the doc), and the
  .bin path + sha in the report (the coordinator attaches the file; this thread hit its attachment limit).

## What 1.1.397 changed (the shared-source work)
- shared/menu.js (app) drives Home, home_kept, Settings, Display, Sound, Security, Extras, Colors, Factory reset:
  order, words, titles, looks [colour name, inverse], "on" lists. The puck keeps only menu_do tables {id, callback,
  arg} per screen (menu_from() in main/ui.c). Looks are resolved by mm_look(), a copy of the app's tintBalls
  (js/circle.js): taken look -> other look -> next colour; colours closer than STY_COLOUR_SAME (25) count as one.
- Palette: MENU_PAL_INIT (base first) and MENU_DEF_PLACE (app order index -> puck place). pal_def comes from it.
- Settings opened by swipe takes Home's Settings marble colours (as when tapped), so it is Lavender like the app.
- Bottom arc (was "dome"; Ofir 08:04 names: bottom arc, top arc, left arc, right arc): STY_DOME_* from
  styles.js "dome" (tool also reads "bottom_arc"). dome_ease/dome_fade/dome_word shared by marble screens and
  chord(); Back is a drawn chevron like the app's.
- No small round Back or X anywhere: add_back() makes the bottom arc and lifts ROUND_RESTS buttons onto it
  (ARC_REST_K 0.78 size). arc_back_and() splits the arc: Back left, a word right (seed screens: Next).
- Screensaver: title and row words from menu.js; qr_on is its own switch (Off adds no wait), defaults from settings.js.

## Open
- Screens not yet in menu.js still use the puck's own colour order (mm_pick_colour): Create a wallet and its
  sub-menus, I have a wallet, word counts, Any text, Palettes, Make a palette. Ask the app thread to add them.
- Ready to sign with no seed_once shows a "Home" pill and a Back arc that both go Home; could drop the pill.
- Export confirm: its text card runs into the Export button (older than 1.1.397).
- Seed by sound "No microphone" after On my phone: fixed in 1.1.343-11 by the return path; not proven on the board.
- Word-entry swipe screen: 1.1 already has its own.

## Rules Ofir gave that shape the puck (see memory MEMORY.md for all)
- One source for both builds: menus, colours, labels, styles, settings, with include/exclude per build (07:38).
- No white anywhere; every marble/card is a palette colour or its inverse; contrast 7:1 on text.
- Toggles look like the iOS camera zoom picker. Version only in Settings > Extras > About.
- No Done: Back arrow in the bottom arc. No small round Back (08:04).
- Be proactive and pedantic: shared components, check every screen you touch before a build; batch his notes
  into one build (08:10).
- Never write memorise/remember/in your head about the phrase, poem or keys. hiu.sh is always lowercase.
- Don't say "haven't tried it on the board". Nothing goes on the SD card unless the user starts it.
- Downloads and the seller's zip are untrusted. Use archive_project_file, not rm or mv, in /mnt/project-files.
