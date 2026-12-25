// v1.0.352 (Ofir 03:04), v1.0.353: sleep timings and sleep sounds (Ofir 03:06): one list of the settings and their defaults, the same for the app and the puck. The app reads
// it here; the puck's build reads the JSON between the two markers below (esp32/tools can parse it), so a change to a
// default here changes both. Keys match the puck's saved settings.
/* SHARED-SETTINGS-JSON */
window.SHARED_SETTINGS = {
  "brightness": { "default": 50, "note": "per cent, 5 to 100; Ofir 2026-12-25 08:26: the default brightness should be 50%. The puck only: a web page cannot set a screen's light", "screen": "Display > Brightness" },
  "caps": { "default": 0, "values": [0, 1], "screen": "Display > Letters" },
  "flat": { "default": 0, "values": [0, 1], "screen": "Display > Flat look", "note": "Ofir 2026-12-25 08:45: give the flat option under settings. 1: screens, marbles and the bottom arc are one plain palette colour each, with no sheen, shading or shadow" },
  "inertia": { "default": 3, "values": [1, 2, 3, 4, 5], "drag": [7.0, 5.0, 3.2, 2.1, 1.3], "note": "how fast a thrown marble that touches the edge or another loses its speed, per second", "screen": "Interaction > Inertia" },
  "fall": { "default": 10, "values": [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40], "screen": "Interaction > Fall time", "note": "in tenths of a second: how long a marble takes to fall from the top of the circle to the bottom, from rest. Ofir 2026-12-25 10:10: 'let's make the fall time 1 second', and 10:13, the settings are the fall time and Elasticity. It took the place of Gravity, 1 to 5; one sets the other: 4 / seconds squared radii of the circle per second squared, on both" },
  "elastic": { "default": 4, "values": [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10], "screen": "Interaction > Elasticity", "note": "in tenths. Ofir 2026-12-25 09:56: 'the percentage of returned energy. So if you bounce it from 1 meter, how high would it bounce? ... from 0 to 1'. The share of the height that comes back, so the speed after a bounce is its square root; 1 is by definition 100%: the same height every time. He picked 0.4 to start with (10:13)" },
  "coins": { "default": 15, "screen": "Addresses > Add coins", "note": "Ofir 2026-12-25 09:17. The puck: the coins under Addresses on a new puck, a bit for each in market cap order: Bitcoin 1, Ethereum 2, XRP 4, Solana 8. The web app starts with Bitcoin and adds one at a time" },
  "tapzoom": { "default": 30, "values": [10, 20, 30, 50, 100, 200], "screen": "Display > Double-tap zoom" },
  "dim_on": { "default": 1, "values": [0, 1], "screen": "Settings > Screensaver > Screensaver after (0 = off)" },
  "sleep_s": { "default": 30, "note": "seconds with no touch before the eyes fall asleep (and the sleep sounds start); Ofir 2026-12-25 03:30 asked for longer than the 5 s test" },
  "dim_s": { "default": 30, "note": "seconds after falling asleep before the screen dims" },
  "off_on": { "default": 1, "values": [0, 1] },
  "off_s": { "default": 60, "note": "seconds after dimming before the screen goes dark (the puck turns it off)" },
  "qr_on": { "default": 1, "values": [0, 1], "note": "the With a QR code wait is on (0 when its wheel is set to Off); the puck's key too" },
  "qr_s": { "default": 60, "note": "with a QR code on the screen, seconds added before falling asleep (Settings > Screensaver > With a QR code, wait another); 0 adds none" },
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
