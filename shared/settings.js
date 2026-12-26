// v1.0.352 (Ofir 03:04), v1.0.353: sleep timings and sleep sounds (Ofir 03:06): one list of the settings and their defaults, the same for the app and the puck. The app reads
// it here; the puck's build reads the JSON between the two markers below (esp32/tools can parse it), so a change to a
// default here changes both. Keys match the puck's saved settings.
/* SHARED-SETTINGS-JSON */
window.SHARED_SETTINGS = {
  "brightness": { "default": 50, "note": "per cent, 5 to 100; Ofir 2026-12-25 08:26: the default brightness should be 50%. The puck only: a web page cannot set a screen's light", "screen": "Display > Brightness" },
  "caps": { "default": 0, "values": [0, 1], "screen": "Display > Letters" },
  "flat": { "default": 0, "values": [0, 1], "screen": "Display > Flat look", "note": "Ofir 2026-12-25 08:45: give the flat option under settings. 1: screens, marbles and the bottom arc are one plain palette colour each, with no sheen, shading or shadow" },
  "dome": { "default": 3, "values": [0, 1, 2, 3], "screen": "Display > Dome", "note": "Ofir 2026-12-26 02:54: 'some kind of shading... on the circumference of the screen... like those flare buttons... They're curved', 03:03: 'give me a setting for the domed screen', 04:15: 'dome should be 3x'. How domed the round screen looks: 0 off, 1x gentle, 2x medium, 3x strong (shared/styles.js dome). With Flat look on there is none" },
  "screen_edge": { "default": 750, "values": [100, 2500], "screen": "Display", "note": "How wide the rounded edge of a domed screen is: in hundredths of a per cent of its width, 1 to 25 per cent (Ofir 2026-12-26 03:44 to 03:51: 'for the screen edge, I like it thin', then 'can you give it to me as a proportion?', 04:31: 'coin edge 10% screen edge 7.5% and arc edge 5%'). It has no marble yet: how he wants to set it is open" },
  "coin_edge": { "default": 1000, "values": [100, 2500], "screen": "Display", "note": "The same for the coins (Ofir 03:39: 'maybe like instead of like 1/5 of the width being rounded, maybe 1/10 or even less', 03:44: 'let's keep it medium', 04:31: 10%). Other marbles keep shared/styles.js dome.marble" },
  "arc_edge": { "default": 500, "values": [100, 2500], "screen": "Display", "note": "The arcs' own rounded edge, on both sides: at the screen's rim and along the arc's inner side, like a thick coin (Ofir 2026-12-26 04:31: 'Both', 'arc edge 5%'). He is still trying values" },
  "circle_size": { "default": 2, "values": [0, 1, 2], "screen": "Settings > Edge circles", "note": "How big the circles are that peek in from the edge: Small, Medium, Large, the numbers in shared/styles.js map (Ofir 2026-12-26 03:32: 'regarding small, medium, and large, let's make that an option in the settings screen')" },
  "brow": { "default": 1, "values": [0, 1], "screen": "Display > Face > Eyebrows", "note": "Ofir 2026-12-25 11:49: 'can we give him some eyebrows... optionally like in the settings'. On to start with, with the mouth, everything else off, since 2026-12-26 04:51 ('Yes, the defaults are the same' as in the screensaver show, which starts with a mouth and eyebrows); only the eyes before (02:08). A choice made on the Face page stays" },
  "lash": { "default": 0, "values": [0, 1], "screen": "Display > Face > Eyelashes" },
  "nose": { "default": 0, "values": [0, 1], "screen": "Display > Face > Nose" },
  "mouth": { "default": 1, "values": [0, 1], "screen": "Display > Face > Mouth", "note": "Ofir 2026-12-26 05:15: 'Just have mouth, and the mouth sometimes smiles, obviously', 'And sometimes frowns, right?': he does both by himself (shared/styles.js face.self). In 1.1.424 it was No mouth, Mouth or Smile; a saved Smile (2) is on" },
  "shirt": { "default": 0, "values": [0, 1], "screen": "Display > Face > Shirt", "note": "Ofir 2026-12-26 02:09: 'Let's add options to add a suit like to add a jacket, a shirt, and tie'" },
  "tie": { "default": 0, "values": [0, 1], "screen": "Display > Face > Tie" },
  "jacket": { "default": 0, "values": [0, 1], "screen": "Display > Face > Jacket" },
  "headphones": { "default": 0, "values": [0, 1], "screen": "Display > Face > Headphones", "note": "Ofir 2026-12-26 02:34: 'big headphones', 'wired headphones', 'wireless earbuds', 'a very simplistic drawing'. One pair at a time: checking one unchecks the other two" },
  "earphones": { "default": 0, "values": [0, 1], "screen": "Display > Face > Earphones" },
  "earbuds": { "default": 0, "values": [0, 1], "screen": "Display > Face > Earbuds" },
  "inertia": { "default": 1, "values": [1, 2, 3, 4, 5], "drag": [7.0, 5.0, 3.2, 2.1, 1.3], "note": "how fast a thrown marble that touches the edge or another loses its speed, per second. 1 since Ofir 2026-12-25 10:52: 'the settings I selected, let's make those default'", "screen": "Interaction > Inertia" },
  "fall_time": { "default": 50, "values": [10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150, 155, 160], "screen": "Interaction > Fall time and Gravity", "note": "in hundredths of a second: how long a marble takes to fall from the top of the circle to the bottom, from rest. The one number behind two wheels (Ofir 2026-12-25 10:46: 'Gravity should be in this screen as well'): Fall time shows it, and Gravity shows the pull it means, (50 / value) squared, so 1 is the default and more is stronger; turning either turns both. 0.5 seconds since Ofir 10:44 and 10:45: 'things are taking way too long to settle, like 3, 4 seconds', 'it should be 1 to 2 seconds'; it was 1 second (10:10), under the key fall, in tenths. A saved fall is taken over unless it is that old default. 4 / seconds squared radii of the circle per second squared, on both" },
  "elastic": { "default": 5, "values": [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10], "screen": "Interaction > Elasticity", "note": "in tenths. 5 since Ofir 10:53: 'fall time 0.5, elasticity 0.5, inertia 1'; it was 4, and 6 for a minute (10:52). Ofir 2026-12-25 09:56: 'the percentage of returned energy. So if you bounce it from 1 meter, how high would it bounce? ... from 0 to 1'. The share of the height that comes back, so the speed after a bounce is its square root; 1 is by definition 100%: the same height every time. He picked 0.4 to start with (10:13)" },
  "coins": { "default": 15, "screen": "Addresses > More coins", "note": "Ofir 2026-12-25 09:17. The puck: the coins under Addresses on a new puck, a bit for each in market cap order: Bitcoin 1, Ethereum 2, XRP 4, Solana 8. The web app starts with Bitcoin and adds one at a time" },
  "tapzoom": { "default": 30, "values": [10, 20, 30, 50, 100, 200], "screen": "Display > Double-tap zoom" },
  "dim_on": { "default": 1, "values": [0, 1], "screen": "Settings > Screensaver > Start screensaver (0 = off)" },
  "sleep_s": { "default": 5, "note": "Start screensaver: seconds after the last touch. Ofir 2026-12-25 11:28: 'whatever those seconds say is when that happens after... the last touch', 'whatever is the lowest is actually what happens first'. sleep_s, dim_s and off_s each count on their own and may come in any order; once the screen is off nothing more shows until a touch. On a screensaver gone dim or dark the first tap brings the light back and the second ends it (Ofir 11:33); any other wake takes one tap, and a waking tap presses nothing. Defaults, 11:30: '5, 10, 20, 30 are the defaults'" },
  "dim_s": { "default": 10, "note": "Dim screen: seconds after the last touch; 0 is Off" },
  "off_on": { "default": 1, "values": [0, 1] },
  "off_s": { "default": 20, "note": "Screen off: seconds after the last touch (the web page goes dark, the puck turns its light off)" },
  "qr_on": { "default": 1, "values": [0, 1], "note": "Show QR is on (0 when its wheel is set to Off)" },
  "qr_s": { "default": 30, "note": "Show QR: while a QR code is on the screen (or the web's camera or the puck's microphone is waiting for one), none of the three happens until this many seconds after the last touch; then whatever is due happens" },
  "sleep_v": { "default": 5, "was": [30, 30, 60, 60], "note": "which meaning the four saved times have. 5: each counts from the last touch (1.1.411). Before, dim_s counted from the screensaver, off_s from the dimming, and qr_s was added in front; was: their defaults then, in the order sleep_s, dim_s, off_s, qr_s. Older saved times are carried over once: one still at its old default takes the new default, one he changed becomes the sum it stood for, at the nearest step on the wheel, and a row that was Off stays Off and adds nothing" },
  "sleep_sounds": { "default": 0, "values": [0, 1], "names": ["Off", "On"], "note": "Ofir 2026-12-25 07:32: sleep sounds removed from the web app and the puck; kept here only until the puck no longer reads it, then delete" },
  "sleep_kind": { "default": 4, "values": [0, 1, 2, 3, 4], "names": ["Soft breathing", "Breathing with mm", "Soft purr", "Snore", "Dreamy mix"], "note": "removed with sleep_sounds (Ofir 07:32); was Ofir 2026-12-25 03:31; tap a kind to pick it and hear a preview; Dreamy mix = soft breathing with a rare sigh, lip smack, giggle, yawn or mumble; no whistles or high tones" }
};
/* END-SHARED-SETTINGS-JSON */

/* v1.0.368 (Ofir 2026-12-25 03:37): the default base colours, fixed in code.
   v1.0.371 (Ofir 03:39): each palette has its own base pair; these two are the default pair, used by Pastels.
   Ofir names them Base blue and Base light blue. They are Deep Blue from Apple's iPhone 17 Pro colours, picked for the
   card colours in v1.0.134; since v1.0.142 the Generate button has always been Base blue with Base light blue writing. Base blue is the
   Generate button and the first screen's circle, the light one is the page, the Generate button's writing and the
   big circle outside. */
/* SHARED-COLORS-JSON */
window.SHARED_COLORS = {
  "default_base_blue": "#1C2840",
  "default_base_light_blue": "#C8D3EA",
  "from": "Deep Blue, iPhone 17 Pro"
};
/* END-SHARED-COLORS-JSON */
