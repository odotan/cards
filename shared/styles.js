/* v1.1.378 (Ofir 2026-12-25 03:57): "We should really, really, really have, like style sheets describing how things
   should look, and we should only refer to those style sheets."
   One list of how the app's parts look, for the app (js/circle.js reads it) and the puck build (its copy step reads the
   JSON between the markers, as with shared/settings.js). New screens take their looks from here. Sizes are in the
   app's units (a 390-wide phone; the puck scales them to its 360 screen). Colours named base_* come from the palette's
   base pair (shared/settings.js has the default pair). */
/* SHARED-STYLES-JSON */
window.SHARED_STYLES = {
  "marble": { "max_r": 82, "min_label_px": 13, "label_px": 0.21, "note_px": 0.14, "shade": "soft sheen: 16% toward base light at the upper left, 10% toward its own writing colour at the rim", "colours": "no two on a screen look alike, none like the screen's own colour; only palette colours and their inverses, never white (Ofir 2026-12-25 05:14)",
    "looks": { "normal": "the palette colour's light fill with its dark writing", "inverse": "the palette colour's dark fill with its light writing",
      "mix": "Ofir 2026-12-25 04:46: every screen mixes the two looks, so no screen is all light or all dark. The biggest marble takes the look that stands out most from the screen; the rest alternate, biggest first",
      "contrast": "a marble's writing keeps at least 4.5:1 against its fill; its fill differs from the screen's by redmean 25 or more" } },
  "physics": { "pull": 24000, "pull_note": "px/s^2 at the rim of a 360 screen, scaled to the circle's size and by Attraction; less toward the centre", "damping": 2.2, "bounce_above": 120, "grip": 0.3, "rest_below": 8, "note": "from the puck (1.2.10), one source for both: marbles bounce only when they meet faster than bounce_above px/s, slide with grip on contact, and stop dead below rest_below px/s so they never jitter" },
  "pop": { "ms": 300, "stagger_ms": 55, "overshoot": 1.12, "from": "each marble grows out of the place where it will rest" },
  "open": { "ms": 320, "ease": "cubic in and out", "how": "the pressed marble zooms up until it is the screen, in its own colour and look; Back is the same zoom run backwards from the view as it is" },
  "title": { "px": 0.085, "weight": 650, "place": "upper part of the circle, in the screen's writing colour, capitals", "home": "no title: the eyes" },
  "eyes": { "y": -0.56, "gap": 0.13, "r": 0.1, "pupil": 0.042, "look": "look round on their own, follow a finger, blink now and then" },
  "back": { "r": 36, "place": "bottom centre of the circle", "gap": 8, "look": "outline ring and a left chevron in the screen's writing colour" },
  "outer_circle": { "scale": 10, "colour": "base_light" },
  "home_circle": { "colour": "base_dark" },
  "version_label": { "place": "bottom right of the screen, inside the safe area", "inset": 10, "font_px": 12, "weight": 600, "colour": "base_dark", "background": "base_light", "radius": 9, "pad": [4, 7], "text": "number only, no v" },
  "picker": { "frame": "none", "gap": 10, "off": { "size": 30, "background": "transparent", "colour": "#FFFFFFD9", "font_px": 12 }, "on": { "size": 40, "background": "#5A5F6ACC", "colour": "#FFFFFF", "font_px": 13, "mark": "x" }, "labels": ["0.5", "1"], "note": "Ofir 04:00, the only toggle interface: like the iOS camera zoom picker; 0.5 on the left, 1 on the right, plain numbers, no frame or pill; the tapped one gets a grey circle and an x (0.5x, 1x): unselected is a plain number, selected is the number with a mark in a grey circle; tap moves it" },
  "icons": { "style": "plain line", "stroke": 1.6, "colour": "the card's writing colour", "close": "X with no circle" },
  "scan_view": { "shape": "circle", "centre": "the circle's centre", "diameter": "min(circle radius x 1.25, screen width - 24, screen height x 0.5)", "show": ["camera picture", "outline round a found code", "front/back camera button at the bottom middle, grey circle when the front camera is on"], "never": ["square guide", "text", "lens buttons: the scanner starts on 1 and, if nothing is read in 4 s, tries 0.5 once, then stays (Ofir 04:09, 04:18); the front camera never swaps"], "messages": "under the circle, not in the window" },
  "zoom": { "pinch": "zooms round the point between the fingers and follows them", "release": "stays where it was left, no snap back", "pan": "one finger on empty space moves the view", "steady": "a pinch never opens a screen and nothing jumps (Ofir 04:11); the camera stays on while pinching", "back": "let go below 0.6 of full size on a screen past the first and it goes Back, with the Back button's own zoom, from exactly where the view was (Ofir 04:14)", "reset": "opening a screen or going Back puts the view straight" },
  "qr_display": { "modules": "the screen's writing colour", "background": "the screen itself, no square behind the code (Ofir 2026-12-25 05:13)", "screen": "a screen with a QR always takes the light look, so the code is dark dots on light", "quiet_zone": 4, "note": "one QR, two at most" }
};
/* END-SHARED-STYLES-JSON */
