// v1.0.352, v1.0.353: sleep timings and sleep sounds: one list of the settings and their defaults, the same for the app and the puck. The app reads
// it here; the puck's build reads the JSON between the two markers below (esp32/tools can parse it), so a change to a
// default here changes both. Keys match the puck's saved settings.
/* SHARED-SETTINGS-JSON */
window.SHARED_SETTINGS = {
  "brightness": { "default": 50, "from": 5, "to": 100, "step": 5, "catch": [50, 4], "note": "per cent, 5 to 100; catch: it holds a finger at that one for so much more on both sides, so the middle is easy to find; The default brightness should be 50%. Only on Jonemo: in the web app the phone has its own", "screen": "Settings > Brightness" },
  "kept": { "default": 0, "values": [0, 1], "screen": "the lights, past the last of dim_s steps", "note": "1: the lights stay on, and nothing dims. Only on Jonemo" },
  "caps": { "default": 0, "values": [0, 1], "screen": "Extras > Advanced > Capitals" },
  "flat": { "default": 0, "values": [0, 1], "screen": "Settings > Flat look", "note": "Give the flat option under settings. 1: screens, marbles and the bottom arc are one plain palette colour each, with no sheen, shading or shadow" },
  "guide": { "default": 1, "values": [0, 1], "screen": "Settings > Tips", "note": "What he says and when: shared/guide.js" },
  "view_down": { "default": 0, "from": -100, "to": 100, "web": true, "screen": "the bar under the round screen", "note": "How far the round screen is moved from the middle of the window, in per cent of the room there: 100 as low as it goes, -100 as high. shared/styles.js place" },
  "view_size": { "default": 95, "from": 10, "to": 400, "web": true, "screen": "Extras > Advanced > Size on screen", "note": "How much of the window's shorter side the round screen takes, in per cent; it opens at this and comes back to it. Web only: the puck's glass is its screen" },
  "light": { "default": 0, "values": [0, 1], "screen": "Settings > Invert colors, and the switch in his show", "note": "0: dark, as always. 1: the two colors of every circle change places, in one step, on every page and in every palette, a coin's own too. Only a page with a full-size code stays dark on light, for the camera that reads it" },
  "dome": { "default": 3, "values": [0, 1, 2, 3], "screen": "Extras > Advanced > Dome", "note": "How domed the round screen looks: 0 off, 1x gentle, 2x medium, 3x strong (shared/styles.js dome). With Flat look on there is none" },
  "shade_light": { "default": 100, "values": [0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150], "screen": "Extras > Advanced > Shading > Light", "note": "Task 17. In per cent of the shading as it was drawn up to then, which is 100 in all three: here the light edge of every circle and of the round screen, at the top left; it goes with Dome, whose strength it leaves as it is" },
  "shade_dark": { "default": 100, "values": [0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150], "screen": "Extras > Advanced > Shading > Dark", "note": "the dark edge, at the bottom right" },
  "shade_fade": { "default": 100, "values": [0, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150], "screen": "Extras > Advanced > Shading > Fade", "note": "how much a page itself goes from lighter at its top to darker at its foot; also with Dome off" },
  "edge_size": { "default": 80, "from": 0, "to": 100, "screen": "Extras > Advanced > Simulator", "note": "How big the circles are that peek in from the edge, a slider since 1.1.482. shared/styles.js edges has the sizes; 28, 52 and 80 are what Small, Medium and Large were" },
  "sign_now": { "default": 0, "values": [0, 1], "screen": "Extras > Advanced > Icon as now", "note": "The icon of Invert colors, a tiny Home. 0: as it looks after a tap, 1: as it looks now" },
  "hand": { "default": 0, "values": [0, 1], "screen": "Extras > Advanced > Left hand", "note": "0: right hand, 1: left. For a left hand the circles stand the other way round, left and right" },
  "shade_curve": { "default": 0, "values": [0, 1, 2], "screen": "Extras > Advanced > Shading > Curve", "note": "0: every circle comes out towards you, 1: every one goes in, 2: the light ones come out and the dark ones go in" },
  "edge_gap": { "default": 0, "from": 0, "to": 100, "screen": "Extras > Advanced > Simulator", "note": "How far apart those circles stand; 0: they touch" },
  "edge_deep": { "default": 80, "from": 25, "to": 100, "screen": "Extras > Advanced > Simulator", "note": "How far in those circles come" },
  "gap": { "default": 14, "from": 0, "to": 100, "screen": "Extras > Advanced > Simulator", "note": "How far apart any two circles lie, in thousandths of the round screen's radius" },
  "size": { "default": 50, "from": 0, "to": 100, "screen": "Extras > Advanced > Simulator", "note": "How big the circles inside are; as far as there is room, and never too small for their words" },
  "attract": { "default": 0, "from": 0, "to": 100, "screen": "Extras > Advanced > Simulator", "note": "How hard the circles inside draw each other; 0: not at all" },
  "reach": { "default": 30, "from": 5, "to": 100, "screen": "Extras > Advanced > Simulator", "note": "From how far they do, in hundredths of the round screen's radius" },
  "circle_size": { "default": 2, "values": [0, 1, 2], "screen": "Extras > Advanced > Simulator", "note": "How big the circles are that peek in from the edge: Small, Medium, Large, the numbers in shared/styles.js map" },
  "brow": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Eyebrows", "note": "Only his eyes to start with, no eyebrows, no mouth; with eyebrows and a mouth in 1.1.424 and 1.1.425. A choice made on the Face page stays" },
  "lash": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Eyelashes" },
  "nose": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Nose" },
  "mouth": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Mouth", "note": "he does both by himself (shared/styles.js face.self). In 1.1.424 it was No mouth, Mouth or Smile; a saved Smile (2) is on" },
  "tie": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Bow tie", "note": "The parts of his settled look, and only those: the shirt, jacket, earphones and earbuds there were are gone; who had something in his ears gets the headphones" },
  "hair": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Hair", "note": "" },
  "hat": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Cap", "note": "" },
  "headphones": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Headphones" },
  "buds": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Ear buds", "note": "earbuds and earphones are keys of old versions, which became headphones" },
  "show_buds": { "default": 0, "values": [0, 1], "screen": "Extras > Face > Show: ears", "note": "Whether his ears, with the ear buds in, come into his show. Off to start with since 1.1.480: no ear buds and no ears in the main show, only the big headphones (2026-12-28)" },
  "show_headphones": { "default": 1, "values": [0, 1], "screen": "Extras > Face > Show: phones", "note": "The same for the headphones" },
  "inertia": { "default": 1, "values": [1, 2, 3, 4, 5], "drag": [7.0, 5.0, 3.2, 2.1, 1.3], "note": "how fast a thrown marble that touches the edge or another loses its speed, per second. 1 since ", "screen": "Extras > Advanced > Simulator" },
  "fall_time": { "default": 50, "values": [10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150, 155, 160], "screen": "Extras > Advanced > Simulator", "note": "in hundredths of a second: how long a marble takes to fall from the top of the circle to the bottom, from rest. The one number behind two wheels: Fall time shows it, and Gravity shows the pull it means, (50 / value) squared, so 1 is the default and more is stronger; turning either turns both. 0.5 seconds It was 1 second, under the key fall, in tenths. A saved fall is taken over unless it is that old default. 4 / seconds squared radii of the circle per second squared, on both" },
  "elastic": { "default": 5, "values": [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10], "screen": "Extras > Advanced > Simulator", "note": "in tenths. 5 It was 4, and 6 for a minute. The share of the height that comes back, so the speed after a bounce is its square root; 1 is by definition 100%: the same height every time. He picked 0.4 to start with" },
  "coins": { "default": 65535, "screen": "Addresses > Other coins", "note": "The coins under Addresses to start with, a bit for each in market cap order: Bitcoin 1, Ethereum 2, XRP 4 and on. All of them since 1.1.427 (all coins always shown, and one spot above for the ones taken out); a choice already made stays" },
  "tapzoom": { "default": 100, "values": [10, 20, 30, 50, 100, 200], "screen": "Extras > Advanced > Double-tap zoom" },
  "dim_on": { "default": 1, "values": [0, 1], "screen": "Settings > Screensaver > Start screensaver (0 = off)" },
  "sleep_s": { "default": 20, "steps": [5, 10, 15, 20, 30, 60, 90, 120], "from": 5, "note": "Start screensaver: seconds after the last touch. steps: the seconds of all four, dim_s, off_s and qr_s too, each from its own lowest one on (from), and 0 for Off. A time saved before that is none of them becomes the next longer one, and one longer than all the longest. Where Screen off and Dim screen are the same it dims first, and goes off ten seconds later. Sleep_s, dim_s and off_s each count on their own and may come in any order; once the screen is off nothing more shows until a touch. On a screensaver gone dim or dark the first tap brings the light back and the second ends it; any other wake takes one tap, and a waking tap presses nothing. Defaults: start 20, dim 30, dark 60, with a QR code 60" },
  "dim_s": { "default": 30, "from": 10, "note": "Dim screen, on Settings > Screensaver and in the lights: seconds after the last touch, one of the steps of sleep_s; past the last one the light stays on. Only on Jonemo" },
  "upd_look": { "default": 1, "values": [0, 1], "screen": "Settings > Software update", "note": "Check for updates, only on Jonemo: he looks at the start and about every minute, and loads what is new; before it goes on he asks. With 0 he never looks by himself, only when Check now is tapped" },
  "upd_auto": { "default": 0, "values": [0, 1], "screen": "Settings > Software update", "note": "Auto update, only on Jonemo: what is new goes on by itself after a countdown of upd_count seconds, which a swipe up calls off. It turns upd_look on, and goes off with it" },
  "upd_count": { "default": 30 },
  "off_on": { "default": 1, "values": [0, 1] },
  "off_s": { "default": 60, "from": 20, "note": "Screen off: seconds after the last touch (the web page goes dark, the puck turns its light off)" },
  "qr_on": { "default": 1, "values": [0, 1], "note": "Show QR is on (0 when its wheel is set to Off)" },
  "qr_s": { "default": 60, "from": 30, "note": "Show QR: while a QR code is on the screen (or the web's camera or the puck's microphone is waiting for one), none of the three happens until this many seconds after the last touch; then whatever is due happens" },
  "sleep_v": { "default": 6, "was": [30, 30, 60, 60], "was_5": [5, 10, 20, 30], "note": "which meaning the four saved times have. 6: as 5, with the defaults of 1.1.471; a time still at its default of 5 (was_5) takes the new one, once, and one he chose himself stays. 5: each counts from the last touch (1.1.411). Before, dim_s counted from the screensaver, off_s from the dimming, and qr_s was added in front; was: their defaults then, in the order sleep_s, dim_s, off_s, qr_s. Older saved times are carried over once: one still at its old default takes the new default, one he changed becomes the sum it stood for, at the nearest step on the wheel, and a row that was Off stays Off and adds nothing" }
};
/* END-SHARED-SETTINGS-JSON */

/* v1.0.368: the default base colours, fixed in code.
   v1.0.371: each palette has its own base pair; these two are the default pair, used by Pastels.
   their names are Base blue and Base light blue. They are Deep Blue from Apple's iPhone 17 Pro colours, picked for the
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
