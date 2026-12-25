/* styles_defaults.h - made by tools/styles11_data.mjs from the app's shared/styles.js. Do not edit by hand. */
/* SHA-256 of shared/styles.js: 7ae7e8d990651aa6129adb453006a0daaf2b8c146fe4b9cf1221f17e549649e6 */
#pragma once
#define STY_MO_THROW_REAL 6.3000f
#define STY_MO_THROW_HARD 30.0000f
#define STY_MO_THROW_MAX 17.0000f
#define STY_MO_REST_HOP 0.0600f
#define STY_MO_REST_DRAG 2.5000f
#define STY_MO_BREAK_OUT 0.6000f
#define STY_MO_OUT_BELOW 0.3500f
#define STY_MO_OUT_MOST_PUCK 3.0000f
#define STY_MO_GLIDE_S 0.4500f
#define STY_MO_GLIDE_PER_SPEED 0.0850f
#define STY_MO_GLIDE_MAX_S 1.1000f
#define STY_MO_NUDGE 0.2000f
#define STY_MO_STILL 0.0090f
#define STY_MO_SETTLE_FALLS { 2.0000f, 3.0000f }
#define STY_MO_SETTLE_DRAG { 2.5000f, 7.0000f }
#define STY_MO_GLIDE_BY_INERTIA { 0.5000f, 0.7500f, 1.0000f, 1.4000f, 2.0000f }
#define STY_MARBLE_STATE_OPA 191   /* a toggle's state under its name */
#define STY_MARBLE_MAX_R 76
#define STY_CAR_STEP_DEG 42.000f
#define STY_CAR_SIDE_INK 0.120f
#define STY_CAR_TURN_UP_DEG 90.000f
#define STY_CAR_SHADE_CARD 0.550f
#define STY_CAR_CARD_W 172   /* 0.9556 of the circle's radius */
#define STY_CAR_CARD_H 230   /* 1.2778 of the circle's radius */
#define STY_CAR_CARD_CORNER 22   /* 0.1222 of the circle's radius */
#define STY_CAR_CARD_QR 132   /* 0.7333 of the circle's radius */
#define STY_CAR_TURN_SIDE 167   /* 0.93 of the circle's radius */
#define STY_CAR_TURN_UP 79   /* 0.44 of the circle's radius */
#define STY_CAR_CARD_Y -126   /* -0.7 of the circle's radius */
#define STY_CAR_QR_Y 17   /* 0.0944 of the circle's radius */
#define STY_CAR_TEXT_Y 151   /* 0.8389 of the circle's radius */
#define STY_CAR_TEXT_H 58   /* 0.3222 of the circle's radius */
#define STY_CAR_ARROW_IN 11   /* 0.0611 of the circle's radius */
#define STY_CAR_ROW_Y -149   /* -0.8278 of the circle's radius */
#define STY_CAR_MARBLE_R 21   /* 0.1167 of the circle's radius */
#define STY_CAR_SETTLE_MS 220
#define STY_COIN_COLOURS { 0xF7931A, 0x627EEA, 0xA9B4C2, 0x9945FF, 0xEB0029, 0xC2A633, 0xB8C0CC, 0xF4B728, 0x345D9D, 0x00EC97, 0x8F93B8, 0xC4C4C4, 0x70C7BA, 0x15BDFF, 0x008CE7, 0x33FF99 }   /* btc eth xrp sol trx doge xlm zec ltc near atom algo kas vet dash rune */
#define STY_COIN_LIGHT 200
#define STY_COIN_CONTRAST 7.0f
#define STY_WHEEL_STEP_DEG 55.000f
#define STY_WHEEL_SEEN_DEG 80.000f
#define STY_WHEEL_END_SIZE 0.500f
#define STY_WHEEL_SIZE_CURVE 1.600f
#define STY_WHEEL_INK_FULL_DEG 40.000f
#define STY_WHEEL_INK_NONE_DEG 70.000f
#define STY_WHEEL_UNIT_INK 0.800f
#define STY_ROWS_WHEEL_X 0
#define STY_ROWS_WORDS_X -61
#define STY_ROWS_FIRST_Y -100
#define STY_ROWS_STEP_Y 58
#define STY_WHEEL_WORDS_RIGHT 59
#define STY_WHEEL_R 50   /* 0.2778 of the circle's radius */
#define STY_SV_KICK_GAP_MS 180
#define STY_SV_SLOW_MS 600
#define STY_SV_SINK_RAMP_MS 500
#define STY_SV_PACE { 0.012f, 0.400f }
#define STY_SV_LIFT 2.000f
#define STY_SV_SIDE 1.200f
#define STY_SV_SLOW_RATE 5.000f
#define STY_SV_PULL 4.000f
#define STY_SV_HITS_EVERY_S 2.600f
#define STY_SV_PACE_START 0.160f
#define STY_LID_OPEN_Y -1.250f
#define STY_LID_SIDE_Y 0.120f
#define STY_LID_MIDDLE_Y 0.800f
#define STY_LID_REACH 1.020f
#define STY_LID_LINE_END 0.870f
#define STY_LID_CLEAR_FROM 0.800f
#define STY_LID_LINE_OPEN 0.080f
#define STY_LID_LINE_SHUT 0.190f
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
#define STY_DOME_EDGE_PX 3   /* the circle's own colour stays this wide round its edge, across the arc too */
#define STY_DOME_ZOOM_IN 0.200f   /* its whole circle fades in over this part of the zoom into a marble */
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
