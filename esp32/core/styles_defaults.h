/* styles_defaults.h - made by tools/styles11_data.mjs from the app's shared/styles.js. Do not edit by hand. */
/* SHA-256 of shared/styles.js: 47487b4a929d88d197bfea55c092925d2bde298f33e0a19e3e510b3767488e4f */
#pragma once
#define STY_MARBLE_MAX_R 76
#define STY_LID_SHADE 0.100f
#define STY_LID_SHADE_FRONT 0.220f
#define STY_LID_EDGE 0.620f
#define STY_LID_BLINK_DOWN_MS 160
#define STY_LID_BLINK_UP_MS 200
#define STY_LID_SLEEP_MS 1500
#define STY_LID_WAKE_MS 280
#define STY_CHOICE_QUIET 158   /* the writing of a marble that isn't the one on: this much of its writing colour, of 255, in its own colour (Ofir 2026-12-25 09:23) */
#define STY_PICKER_GAP 9
#define STY_PICKER_OFF 28
#define STY_PICKER_ON 37
#define STY_PICKER_MARK "x"   /* an x after the chosen number (the puck's Montserrat has no multiplication sign) */
#define STY_PICKER_ON_BG 0x5A5F6A   /* the grey circle of the chosen number (Ofir 2026-12-24 22:16); its writing is the screen's own light, never white */
#define STY_PICKER_ON_OPA 204
#define STY_QR_QUIET 4
#define STY_COLOUR_SAME 25   /* two colours closer than this (redmean RGB distance) look the same (app v1.1.376) */
#define STY_DOME_R 250   /* the bottom dome's radius (Ofir 07:28) */
#define STY_DOME_TOP 312   /* its top edge on the 360 px screen */
#define STY_DOME_RISE_MS 700
#define STY_DOME_DELAY_MS 120
#define STY_DOME_FADE_FROM 0.350f   /* its word fades in over this part of the rise */
#define STY_DOME_FADE_TO 1.000f
#define STY_DOME_WORD_PX 14   /* its message */
#define STY_DOME_ARROW_PX 12   /* the Back arrow: a chevron this tall each way from its middle, drawn as a line */
#define STY_DOME_ARROW_STROKE 2
#define STY_ZOOM_OPEN_MS 330   /* a tapped marble grows into its screen */
#define STY_ZOOM_BACK_MS 560   /* Back: the screen shrinks into its marble, starting and ending gently (Ofir 2026-12-25 08:32) */
#define STY_POEM_GAP_EM 0.500f   /* between two real lines of the poem, a part of the writing's size (Ofir 2026-12-25 08:24) */
