// v1.0.352 (Ofir 03:04), v1.0.353: sleep timings and sleep sounds (Ofir 03:06): one list of the settings and their defaults, the same for the app and the puck. The app reads
// it here; the puck's build reads the JSON between the two markers below (esp32/tools can parse it), so a change to a
// default here changes both. Keys match the puck's saved settings.
/* SHARED-SETTINGS-JSON */
window.SHARED_SETTINGS = {
  "caps": { "default": 0, "values": [0, 1], "names": ["Normal", "Capitals"], "screen": "Display > Letters" },
  "inertia": { "default": 3, "values": [1, 2, 3, 4, 5], "drag": [7.0, 5.0, 3.2, 2.1, 1.3], "friction": [320, 240, 170, 115, 75], "note": "friction is the puck's steady slow-down while gliding, px/s^2; the app uses drag only", "screen": "Display > Inertia" },
  "tapzoom": { "default": 30, "values": [10, 20, 30, 50, 100, 200], "screen": "Display > Double-tap zoom" },
  "dim_on": { "default": 1, "values": [0, 1], "screen": "Display > Screensaver" },
  "sleep_s": { "default": 5, "note": "seconds with no touch before the eyes fall asleep (and the sleep sounds start); short for testing (Ofir 2026-12-25 03:16)" },
  "dim_s": { "default": 5, "note": "seconds after falling asleep before the screen dims; short for testing (was 20)" },
  "off_on": { "default": 1, "values": [0, 1] },
  "off_s": { "default": 10, "note": "seconds after dimming before the screen goes dark (the puck turns it off); short for testing (was 40)" },
  "sleep_sounds": { "default": 1, "values": [0, 1], "names": ["Off", "On"], "screen": "Sound > Sleep sounds" }
};
/* END-SHARED-SETTINGS-JSON */
