# Puck: going back to 1.1.343-9 and fixing only what was wrong

Written 2026-12-25 for the choice Ofir is weighing (05:37: "possibly we should go back to 1.1 and continue from
there and clean up the things that are not right"). Nothing here is released.

## What 1.1.343-9 already has that 1.2 lost or redrew

- Word entry: swipe left and right for A-B-C, up and down for the list, with the letters round it filtering the words.
- The coin cards with their arrows, the edge domes, the hold-to-confirm ring, the games (Word practice, Game, Sing,
  iPod), the screensaver's kicking balls, the 1.1 leaf screens (Brightness dial, Rotation dial, Letters, Inertia,
  Attraction, Sleep sounds, Screensaver times on marbles).
- 53 screens in all, in old-1.1/ui.c (5,080 lines).

## The fixes 1.1 needs (each agreed with Ofir), and where they go

| Fix | Where in 1.1 | Size |
|---|---|---|
| No white anywhere (05:14) | 10 `lv_color_white` (pressed states, a dome) and 8 near-white constants (picker ink, version label, coin inks) | small: each becomes the screen's own pair or the base pair |
| QR codes with no square (05:13) | one function, `draw_qr_on`, used by all 8 code screens | small: dark modules on the screen itself, screens with a code in a light look at 7:1 |
| Mix normal and inverse looks (04:46) | one function, `mm_pick_colour` | small |
| Calmer marbles (05:11) | `mm_tick`: pull from shared styles (24,000), slow meetings stick, grip, rest below 8 px/s, whole-step drawing | small |
| Electrum cleanup (04:39-04:41) | already in core/poem.c, which 1.1 calls; add Settings > Phrase with the two check marks | small |
| 1.2 numbering (04:33-04:36) | version.h and lb.sh/rel12.sh already do it | none |
| Colour check in the build | tools/colour_check.py, pointed at 1.1's colour tables | small |

## What 1.2 adds that would be carried onto 1.1

- From the map: Learn, Reset settings and About in Settings; Hidden wallet; Choose coins as check marks.
- Double tap on empty space zooms in (the app thread's pick); 1.1 used double tap for Back.
- Sign a payment: the lock code, then the check, then one or two codes; 1.1 already does most of this.
- The 1.2 work since the comparison (eyes, marble shade, fonts, Display and Screensaver as 1.1) shows the 1.1 look
  is the target either way.

## Recommendation

Go back to 1.1.343-9 as the base and apply the table above, one fix at a time, each checked against a 1.1 picture
of the same screen. It is less work than redrawing the rest of 1.1 inside 1.2, and nothing that was right moves.

## Back becomes the Done dome (Ofir 2026-12-25 05:44, from the side-by-side picture)

"maybe the back button should be the like the done button, maybe with a back arrow or something, and so we almost
always have the back button on the bottom like the done button... the done button is just yet another marble but
it's big, and it kind of over goes over the edge of the puck, and it has the word done on it written at near the edge."

- One part for every screen, app and puck: the 1.1 Done dome (a circle 500 across, its top 66 px above the bottom of
  the glass, in the screen's writing colour with the screen's colour for its words), with a back arrow and "Back"
  near its top edge. It drops in growing as it falls and rests at the rim, as Done does now.
- Leaf screens keep "Done" on it; screens that go up a level show the arrow and "Back".
- The other marbles are ordinary marbles that fall onto it and rest and bounce on its curve: in the physics it is one
  more fixed ball, so they settle in the bowl above it. The round 66 px Back marble goes.
- It is in shared/styles.js as one entry (size, how far it shows, colours, word, arrow), so both builds draw it from
  the same numbers.
