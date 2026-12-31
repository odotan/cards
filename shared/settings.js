// v1.0.352, v1.0.353: sleep timings and sleep sounds: one list of the settings and their defaults, the same for the app and the puck. The app reads
// it here; the puck's build reads the JSON between the two markers below (esp32/tools can parse it), so a change to a
// default here changes both. Keys match the puck's saved settings. on: who has a setting, as in shared/menu.js; without it both do. The web app
// never reads one that is not its own.
// stays: not touched when only the settings are reset after several crashes (esp32/main/safe.c); all the others go back to their defaults then
/* SHARED-SETTINGS-JSON */
window.SHARED_SETTINGS = {
  "brightness": { "on": ["puck"], "default": 50, "from": 1, "values": [1, 2, 3, 4, 5, 10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100], "catch": [50, 4], "note": "per cent, the steps of its wheel; whatever else is kept stands on the nearest one. catch: the arc beside a code holds a finger at that one for so much more on both sides, so the middle is easy to find; The default brightness should be 50%. Only on Jonemo: in the web app the phone has its own", "screen": "Settings > Display > Brightness" },
  "bulb": { "on": ["puck"], "default": 0, "values": [0, 1], "screen": "a tap on the bulb that comes as the screen dims", "note": "1: the light stays on while he sleeps, and the screen doesn't go off, until the next tap on it. Turning Dim puts it out. Only on Jonemo" },
  "caps": { "default": 0, "values": [0, 1], "screen": "Settings > General > Advanced > Capitals" },
  "keys_move": { "on": ["puck"], "default": 1, "values": [0, 1], "screen": "Settings > General > Advanced > Growing keys", "note": "Only on Jonemo: 1: the letters that are likelier next get larger on the keyboard, 0: only the places where they can be pressed do" },
  "bar_on": { "default": 1, "values": [0, 1], "screen": "Settings > General > Advanced > Bottom bar", "note": "0: there is no home bar on any page; a swipe up goes back all the same" },
  "bar_look": { "default": 1, "values": [0, 1], "screen": "Settings > General > Advanced > Solid", "note": "The home bar. 0, Solid: the circles rest on it, and roll down when it goes. 1, See-through: they lie behind it at the foot of the glass, and nothing moves for it" },
  "bar_fades": { "default": 1, "values": [0, 1], "screen": "Settings > General > Advanced > Fades", "note": "1: the home bar shows for a few seconds after a page came up, and then it is gone; a swipe up goes back all the same. 0: it stays" },
  "bar_glow": { "default": 0, "values": [0, 1], "screen": "Settings > General > Advanced > Glow", "note": "The home bar, and the one at the top of the first screen. 0: a plain line, 1: a line of light with a soft halo" },
  "flat": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Flat look", "note": "Give the flat option under settings. 1: screens, marbles and the bottom arc are one plain palette colour each, with no sheen, shading or shadow" },
  "guide": { "default": 1, "values": [0, 1], "screen": "Settings > Display > Show tips", "note": "What he says and when: shared/guide.js" },
  "view_down": { "default": 0, "from": -100, "to": 100, "web": true, "screen": "the bar under the round screen", "note": "How far the round screen is moved from the middle of the window, in per cent of the room there: 100 as low as it goes, -100 as high. Not kept: every load starts in the middle. shared/styles.js place" },
  "view_size": { "default": 95, "from": 10, "to": 400, "web": true, "screen": "Settings > General > Advanced > Size on screen", "note": "How much of the window's shorter side the round screen takes, in per cent; it opens at this and comes back to it. Web only: the puck's glass is its screen" },
  "light": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Invert colors", "note": "0: dark, as always. 1: the two colors of every circle change places, in one step, on every page and in every palette, a coin's own too. Only a page with a full-size code stays dark on light, for the camera that reads it" },
  "edge_size": { "default": 80, "from": 0, "to": 100, "screen": "Settings > General > Advanced > Simulator", "note": "How big the circles are that peek in from the edge, a slider since 1.1.482. shared/styles.js edges has the sizes; 28, 52 and 80 are what Small, Medium and Large were" },
  "hand": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Mirror", "note": "0: as drawn, 1: the circles stand the other way round, left and right, for a left hand" },
  "edge_gap": { "default": 0, "from": 0, "to": 100, "screen": "Settings > General > Advanced > Simulator", "note": "How far apart those circles stand; 0: they touch" },
  "edge_deep": { "default": 80, "from": 25, "to": 100, "screen": "Settings > General > Advanced > Simulator", "note": "How far in those circles come" },
  "gap": { "default": 14, "from": 0, "to": 100, "screen": "Settings > General > Advanced > Simulator", "note": "How far apart any two circles lie, in thousandths of the round screen's radius" },
  "size": { "default": 50, "from": 0, "to": 100, "screen": "Settings > General > Advanced > Simulator", "note": "How big the circles inside are; as far as there is room, and never too small for their words" },
  "attract": { "default": 0, "from": 0, "to": 100, "screen": "Settings > General > Advanced > Simulator", "note": "How hard the circles inside draw each other; 0: not at all" },
  "reach": { "default": 30, "from": 5, "to": 100, "screen": "Settings > General > Advanced > Simulator", "note": "From how far they do, in hundredths of the round screen's radius" },
  "circle_size": { "default": 2, "values": [0, 1, 2], "screen": "Settings > General > Advanced > Simulator", "note": "How big the circles are that peek in from the edge: Small, Medium, Large, the numbers in shared/styles.js map" },
  "brow": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Eyebrows", "note": "Only his eyes to start with, no eyebrows, no mouth; with eyebrows and a mouth in 1.1.424 and 1.1.425. A choice made on the Face page stays" },
  "lash": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Eyelashes" },
  "nose": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Nose" },
  "mouth": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Mouth", "note": "he does both by himself (shared/styles.js face.self). In 1.1.424 it was No mouth, Mouth or Smile; a saved Smile (2) is on" },
  "tie": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Bow tie", "note": "The parts of his settled look, and only those: the shirt, jacket, earphones and earbuds there were are gone; who had something in his ears gets the headphones" },
  "hair": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Hair", "note": "" },
  "hat": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Cap", "note": "" },
  "headphones": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Headphones" },
  "ears": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Ears", "note": "Bare ears, in his show too; the ear buds there were until 1.1.535 (buds) became them. earbuds and earphones are keys of old versions, which became headphones" },
  "hands": { "default": 1, "values": [0, 1], "screen": "Settings > Display > Screensaver > Parts > Hands", "note": "Jonemo's own, which come in with his show" },
  "av_who": { "default": 0, "values": [0, 1, 2], "screen": "Settings > Display > Screensaver", "note": "Who comes with the screensaver: 0 Jonemo, 1 the avatar made in Create avatar, 2 somebody new each time" },
  "av_parts": { "default": 65535, "screen": "Settings > Display > Screensaver > Parts", "note": "What an avatar that isn't Jonemo has on, a bit for each box in the order of shared/menu.js parts, the first one 1. Jonemo has a setting for each" },
  "show_clock": { "default": 0, "values": [0, 1], "screen": "Settings > Display > Screensaver > Show clock", "note": "The time comes on the screensaver, in one of five ways (js/clock-faces.js)" },
  "clock_kind": { "default": 0, "values": [0, 1, 2], "screen": "Settings > Display > Screensaver", "note": "0 the clocks with hands, 1 those with digits, 2 any of them; another one each time" },
  "clock_secs": { "default": 0, "values": [0, 1, 2, 3, 4], "screen": "Settings > Display > Screensaver > Seconds", "note": "How the clocks show the seconds, in the order of shared/menu.js seconds: 0 not at all" },
  "show_face": { "default": 1, "values": [0, 1], "screen": "Settings > Display > Screensaver > Show avatar", "note": "0: his face is nowhere, and his show does not come; what he has on is kept. The tips go on, in words and with his hand" },
  "inertia": { "default": 1, "values": [1, 2, 3, 4, 5], "drag": [7.0, 5.0, 3.2, 2.1, 1.3], "note": "how fast a thrown marble that touches the edge or another loses its speed, per second. 1 since ", "screen": "Settings > General > Advanced > Simulator" },
  "fall_time": { "default": 50, "values": [10, 15, 20, 25, 30, 35, 40, 45, 50, 55, 60, 65, 70, 75, 80, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145, 150, 155, 160], "screen": "Settings > General > Advanced > Simulator", "note": "in hundredths of a second: how long a marble takes to fall from the top of the circle to the bottom, from rest. The one number behind two wheels: Fall time shows it, and Gravity shows the pull it means, (50 / value) squared, so 1 is the default and more is stronger; turning either turns both. 0.5 seconds It was 1 second, under the key fall, in tenths. A saved fall is taken over unless it is that old default. 4 / seconds squared radii of the circle per second squared, on both" },
  "elastic": { "default": 5, "values": [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10], "screen": "Settings > General > Advanced > Simulator", "note": "in tenths. 5 It was 4, and 6 for a minute. The share of the height that comes back, so the speed after a bounce is its square root; 1 is by definition 100%: the same height every time. He picked 0.4 to start with" },
  "coins": { "stays": true, "default": 65535, "screen": "Addresses > Other coins", "note": "The coins under Addresses to start with, a bit for each in market cap order: Bitcoin 1, Ethereum 2, XRP 4 and on. All of them since 1.1.427 (all coins always shown, and one spot above for the ones taken out); a choice already made stays" },
  "tapzoom": { "default": 100, "values": [10, 20, 30, 50, 100, 200], "screen": "Settings > General > Advanced > Double-tap zoom" },
  "pin_wait": { "stays": true, "on": ["puck"], "default": 30, "values": [0, 30, 60, 120, 300], "screen": "Settings > Security > PIN code > Require PIN", "note": "Only on Jonemo: so many seconds after the screensaver starts, or after the screen goes dark where there is none, the PIN is asked for again; a longer time than before needs the PIN; 0: at once. Where the lights stay on, 5 minutes after the last touch" },
  "dim_on": { "on": ["puck"], "default": 1, "values": [0, 1], "screen": "Settings > Display > Brightness > Dim (0 = never)" },
  "sleep_s": { "on": ["puck"], "default": 30, "steps": [20, 30, 60, 90, 120], "from": 20, "note": "Dim screen after, on Settings > Display > Brightness: seconds after the last touch until the light goes down; only on Jonemo, since the web app never dims. steps: the seconds of all four, saver_s, off_s and qr_s too, each from its own lowest one on (from), and 0 for Never, the last choice of the first two; a code always has its time (qr_s of somebody who had it Off, saved as qr_on 0, is the default). A saved time that is none of them becomes the next longer one, and one longer than all the longest. Never with dim_on 0: the light stays up, and the screen still goes off at off_s. Once the screen is off nothing more shows until a touch. A waking tap presses nothing" },
  "upd_look": { "stays": true, "on": ["puck"], "default": 1, "values": [0, 1], "screen": "Settings > General > Software update", "note": "Check for updates, only on Jonemo: he looks at the start and about every minute, and loads what is new; before it goes on he asks. With 0 he never looks by himself, only when Check now is tapped" },
  "upd_auto": { "stays": true, "on": ["puck"], "default": 0, "values": [0, 1], "screen": "Settings > General > Software update", "note": "Auto update, only on Jonemo: what is new goes on by itself after a countdown of upd_count seconds, which a swipe up calls off. It turns upd_look on, and goes off with it" },
  "upd_count": { "stays": true, "on": ["puck"], "default": 20 },
  "saver_on": { "default": 1, "values": [0, 1] },
  "saver_s": { "default": 20, "from": 20, "note": "Start after, on Settings > Display > Screensaver: seconds after the last touch until he falls asleep and the screensaver plays. Never, the last choice, is saver_on 0. It has nothing to do with the light: it comes at Dim and Turn off screen at Never too, and before a screen that goes dark, which waits for ten seconds of it" },
  "off_on": { "on": ["puck"], "default": 1, "values": [0, 1] },
  "off_s": { "on": ["puck"], "default": 60, "from": 30, "note": "Turn off screen after, on Settings > Display > Brightness: seconds after the last touch until the screen goes dark. Where that would be no later than sleep_s or saver_s it is ten seconds after them" },
  "qr_s": { "default": 60, "from": 30, "note": "Turn off QR after, on Settings > Display > Brightness: while a QR code is on the screen (or the web's camera or the puck's microphone is waiting for one), neither happens until this many seconds after the last touch; then whatever is due happens" },
  "sleep_v": { "stays": true, "default": 7, "was": [30, 30, 60, 60], "was_5": [5, 10, 20, 30], "was_6": [20, 30, 60, 60], "note": "which meaning the saved times have. 7: dimming and falling asleep have one time, sleep_s; before, they were two, the second of them dim_s, and of a pair the longer one stays, so that nothing gets dark sooner; where either was off, or the light was kept on, it is Off. was_6, was_5, was: the defaults of 6, 5 and what came before, in the order sleep_s, dim_s, off_s, qr_s: a time still at its default of then takes the new one, once, and one that somebody chose stays. Before 5, dim_s counted from the start of sleep_s, off_s from the dimming, and qr_s was added in front: a changed one becomes the sum it stood for" }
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
