# Domed screen: numbers for the build (a setting: Ofir 2026-12-26 03:03)

Preview: docs/dome-preview.html. All formulas are its `dome()`, `cover()`, `under()` (puck) and `sheet()` (web); copy them.

- The setting: Off, 1×, 2×, 3× in the app's picker, starts on 2×, rim only. Below, Gentle is 1×, Medium 2×, Strong 3×. Lengths are parts of the circle's radius, so web and puck share them (a "dome" entry in shared/styles.js).
- Rim only: the curve starts at 0.82 (an address code's corners reach 0.81), shine at 0.92, 0.035 wide. Further in: 0.50, 0.84, 0.095, dark x 0.82.
- Dark / light: Gentle 0.32 / 0.08, Medium 0.64 / 0.15, Strong 0.95 / 0.21. Medium takes at most 42% of the color at the very rim (lower right) and adds at most 15% light (upper left).
- Curve: t = (r - from) / (1 - from); dark x (1 - sqrt(1 - (0.97 t)^2)), 30% less on the side toward the light (-0.6, -0.8).
- Setting: Flat look on = no dome, whatever the strength is set to.
- Codes: rim only never touches an address code. Full-screen codes (Watch key, signed payment, sound key: QR_PX 254) have corners at the rim itself: no dome there. "Further in" must go back to rim only on any screen with a code.

## Puck
- One still picture, one byte a pixel (5 bits dark, 3 bits light), 129,600 bytes in PSRAM, worked out once and again only when the strength changes. An 8x8 dot pattern is worked into it, so no bands in 16-bit color.
- Don't make it an LVGL image on the top layer: LVGL would mix it again over everything that moves. Lay it on in display.c flush(), on the strip in internal memory, before it is swapped or turned: UPRIGHT and QUARTER on px at area a. ANY_ANGLE draws into a frame that is kept, so there lay it on in send_turned() on the pixel read from frame[sy, sx], never in the frame, or it would darken again each time.
- Each pixel: one multiply and one add for all three colors (SPREAD 0x07E0F81F). Keep first and last touched x per row and skip the middle: rim only touches 26% of the glass (26,537 pixels), further in 61%.
- Cost, estimated at 15 to 20 clock ticks a pixel and not timed on the board: rim only about 2 ms when the whole screen changes, well under 1 ms while a few marbles move, of a 16 ms frame; further in about 4 to 5 ms. Check with About's frame times.
- Changing the strength or Flat look: redraw the whole screen once.

## Web
- The same dome as one see-through picture over the circle (drawImage), made once per size and strength.
- The dome belongs to the glass: it stays still while marbles, screens and the zoom move under it. Zoomed out, it stays on the circle's edge.

## Checked on the preview's own code
- Every pixel of the address code and 4 px round it is unchanged at every strength; the code reads at all of them, puck and web.
- Writing against its ground: 5.1 to 1 or better at the rim, 4.5 to 1 at worst with Strong, further in.
- 8x8 averages stay within 2 of 255 of the exact curve on four colors, so no bands.
