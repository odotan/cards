// v1.0.352 (Ofir 03:04), v1.0.353: sleep timings and sleep sounds (Ofir 03:06): one list of the settings and their defaults, the same for the app and the puck. The app reads
// it here; the puck's build reads the JSON between the two markers below (esp32/tools can parse it), so a change to a
// default here changes both. Keys match the puck's saved settings.
/* SHARED-SETTINGS-JSON */
window.SHARED_SETTINGS = {
  "ignore_punct": { "default": 1, "values": [0, 1], "names": ["Counts", "Ignored"], "screen": "Settings > Phrase > Ignore punctuation", "note": "Ofir 2026-12-25 04:41: a check mark, on by default; on drops apostrophes and turns other punctuation into spaces; symbols and emoji still count. Electrum keeps punctuation" },
  "ignore_caps": { "default": 1, "values": [0, 1], "names": ["Counts", "Ignored"], "screen": "Settings > Phrase > Ignore capitals", "note": "Ofir 2026-12-25 04:41: a check mark, on by default, like Electrum; accents are always ignored and extra spaces always become one" },
  "caps": { "default": 0, "values": [0, 1], "names": ["Normal", "Capitals"], "screen": "Display > Letters" },
  "inertia": { "default": 3, "values": [1, 2, 3, 4, 5], "drag": [7.0, 5.0, 3.2, 2.1, 1.3], "friction": [320, 240, 170, 115, 75], "note": "friction is the puck's steady slow-down while gliding, px/s^2; the app uses drag only", "screen": "Display > Inertia" },
  "attract": { "default": 3, "values": [1, 2, 3, 4, 5], "scale": [0.35, 0.5, 0.65, 0.85, 1.1], "screen": "Display > Attraction", "note": "Ofir 2026-12-25 03:35: how hard gravity pulls the marbles together; scale times the app's full gravity (3600 px/s^2 at the app's size); the old feel was 1.0; collisions now keep 0.72 of the closing speed as bounce, not 0.5" },
  "tapzoom": { "default": 30, "values": [10, 20, 30, 50, 100, 200], "screen": "Display > Double-tap zoom" },
  "dim_on": { "default": 1, "values": [0, 1], "screen": "Display > Screensaver" },
  "sleep_s": { "default": 30, "note": "seconds with no touch before the eyes fall asleep (and the sleep sounds start); Ofir 2026-12-25 03:30 asked for longer than the 5 s test" },
  "dim_s": { "default": 30, "note": "seconds after falling asleep before the screen dims" },
  "off_on": { "default": 1, "values": [0, 1] },
  "off_s": { "default": 60, "note": "seconds after dimming before the screen goes dark (the puck turns it off)" },
  "sleep_sounds": { "default": 1, "values": [0, 1], "names": ["Off", "On"], "screen": "Screensaver > Sleep sounds", "note": "off means he still sleeps, quietly" },
  "sleep_kind": { "default": 4, "values": [0, 1, 2, 3, 4], "names": ["Soft breathing", "Breathing with mm", "Soft purr", "Snore", "Dreamy mix"], "screen": "Screensaver > Sleep sounds", "note": "Ofir 2026-12-25 03:31; tap a kind to pick it and hear a preview; Dreamy mix = soft breathing with a rare sigh, lip smack, giggle, yawn or mumble; no whistles or high tones" }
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
