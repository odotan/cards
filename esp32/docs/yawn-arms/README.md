# His yawn: arms out to the sides (Ofir, Dec 26, 21:11), for 1.1.471, web app and both Jonemos

His words: "it doesn't actually look like it's yawning, because like when you stretch out your hands, you stretch them out kind of sideways at... maybe 20 or 30 degree angle upwards, and he looks like he's stretching his arms like at a 70 or 80% upwards angle."

`yawn-arms.patch`, made against web 1.1.470 and main/show.c of 1.1.469. In the folder that holds both phrase-to-seed and puck-firmware: `patch -p1 < puck-firmware/docs/yawn-arms/yawn-arms.patch`

What changes, the same numbers on both sides:
- `wakeLong` / `a_wake_long`: his arms come up from below, swing straight out to his sides, 25 degrees up, tremble there about a second, then drop. Before, only two fists went straight up.
- New: he has arms while he stretches, and only then. They are the hand's own pencil line, carried on from the wrist to the shoulder (`drawHand` / `draw_hand`; two points more). `ARM` / `ARM_...`: shoulder, length, angle, speed. `reach(H)` sets both hands every step; `arms` says up or down since when; `armsAway` / `arms_away` takes them away, also when a touch cuts the waking short.
- Waking is 0.26 seconds longer, about 3.1 in all. A touch still ends it at once.
- `a_yawn` (the yawn inside the show) is left as it is: there one hand goes to his mouth, no arm goes up.
- `t_stretch` in show.c is gone, nothing else used it.

Checked:
- `tests/host/show/wake_test.mjs` (new, with wake_host.c; comes with the patch): every point of his hands and arms, web against show.c, every step, and a touch at every fifth step: 0.005 px apart at most, no arm or hand left behind, no fault from the compiler's memory checks.
- Three whole shows on the web (260 seconds each): picture for picture the same as before.
- On Home where he wakes in his own place, smaller and higher (`sw.here`), the arms still start and end under the rim.
- Cost on the device: two hands as before, each two points longer; nothing else moves then but his face.
- By the way: tests/host/show/show_test.mjs no longer builds, with or without this patch: moves.c doesn't know him_dress, show_wake and switch_open as they are now.

The preview page (docs/saver-show-preview.html, version 15) is now made from the app's own files, so it can't fall behind any more: `node docs/saver-show-tools/build.js "9:30 PM"`.
