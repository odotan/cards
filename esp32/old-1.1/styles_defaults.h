/* styles_defaults.h - made by tools/styles_data.mjs from the app's shared/styles.js. Do not edit by hand. */
/* SHA-256 of shared/styles.js: f53a5a079894f7f36f383cc6fc4ad941c23e06761ae42861ec7a018c1b05c246 */
#pragma once
#define STY_MARBLE_MAX_R 76
#define STY_BACK_R 33
#define STY_BACK_GAP 7
#define STY_PICKER_GAP 9
#define STY_PICKER_OFF 28
#define STY_PICKER_ON 37
#define STY_PICKER_MARK "x"   /* an x after the chosen number (the puck's Montserrat has no multiplication sign) */
/* version label: base_dark on base_light */
#define STY_VERSION_RADIUS 8
#define STY_VERSION_INSET 9
#define STY_QR_QUIET 4
#define STY_LABEL_K 0.210f   /* words: this part of the marble's radius */
#define STY_NOTE_K 0.140f
#define STY_POP_MS 300
#define STY_POP_STAGGER 55
#define STY_POP_OVER 1.120f
#define STY_OPEN_MS 320
#define STY_TITLE_K 0.085f   /* the title: this part of the circle's radius */
#define STY_EYES_Y -0.560f
#define STY_EYES_GAP 0.130f
#define STY_EYES_R 0.100f
#define STY_EYES_PUPIL 0.042f
#define STY_PULL 24000.0f   /* px/s^2 on the 360 screen, before Attraction */
#define STY_DAMP 2.200f
#define STY_BOUNCE_ABOVE 120.0f   /* px/s: slower meetings stick */
#define STY_GRIP 0.300f
#define STY_REST_BELOW 8.0f   /* px/s: slower than this, it rests */
#define STY_COLOUR_SAME 25   /* two colours closer than this (redmean RGB distance) look the same (app v1.1.376) */
/* the 1.1 build's style values, for drawing 1.1 side by side only */
#define STY_PICKER_ON_BG 0x5A5F6A
#define STY_PICKER_ON_OPA 204
#define STY_PICKER_ON_INK 0xFFFFFF
#define STY_VERSION_BG 0xEEF2FA
