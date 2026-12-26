/* styles_defaults.h - made by tools/styles11_data.mjs from the app's shared/styles.js. Do not edit by hand. */
/* SHA-256 of shared/styles.js: eb8047ded6cad05fe3188af9aab306a3643fd535fc0a83f762c21c04031524c1 */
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
#define STY_OPEN_RING_MS 900.000f
#define STY_OPEN_DROP_MS 700.000f
#define STY_OPEN_GROW_MS 2300.000f
#define STY_OPEN_GRAVITY 1100.000f
#define STY_OPEN_SWELL_PX 34.000f
#define STY_OPEN_SWELL_MS 2400.000f
#define STY_OPEN_SLIDE_MS 550.000f
#define STY_OPEN_FROM 0.350f
#define STY_OPEN_SPEED 80.000f
#define STY_OPEN_HOME_PX 130.000f
#define STY_OPEN_GROW { 12.000f, 12.700f }
#define STY_OPEN_SPLIT_MS { 650.000f, 1250.000f }
#define STY_EDGE 0.0750f   /* every rounded edge, of its own circle's width */
#define STY_EDGE_LOOKS { { 0.8200f, 0.9200f, 0.0350f, 0.0000f, 5 }, { 0.8200f, 0.9000f, 0.0350f, 0.6000f, 3 }, { 0.8200f, 0.9300f, 0.0350f, 0.6000f, 2 } }
#define STY_CURVE_DARK_BELOW 0.5000f
#define STY_EDGE_MOST 0.0890f
#define STY_EDGE_LIT_FROM -0.1500f
#define STY_EDGE_LIT_TO 0.3500f
#define STY_EDGE_AWAY 1.4000f
#define STY_CURVE_STEEP 0.9700f
#define STY_CURVE_UP 0.1700f
#define STY_CURVE_TOP 0.9850f
#define STY_CURVE_DEEPER 0.5000f
#define STY_CURVE_RICH 0.3500f
#define STY_CURVE_LEAST 0.0700f
#define STY_CURVE_WARM 0.7000f
#define STY_CURVE_CODE_CLEAR 0.0100f
#define STY_CURVE_CODE_SOFT 0.0500f
#define STY_CURVE_LIGHT_X -0.6000f
#define STY_CURVE_LIGHT_Y -0.8000f
#define STY_CURVE_DOWN 0.0600f
#define STY_CURVE_DOWN_L 0.2400f
#define STY_CURVE_STRENGTHS { 0.0000f, 0.3333f, 0.6667f, 1.0000f }
#define STY_PDOT_Y -85   /* My colors: the palette's dots */
#define STY_PDOT_R 5.40f
#define STY_PDOT_ON 8.28f
#define STY_PDOT_GAP 18.90f
#define STY_PDOT_ROOM 216.00f
#define STY_ADR_COINS_Y -148   /* -0.82 of the circle's radius */
#define STY_ADR_NUMBERS_Y 110   /* 0.611 of the circle's radius */
#define STY_ADR_CODE_TOP -119   /* -0.661 of the circle's radius */
#define STY_ADR_CODE_BOTTOM 32   /* 0.179 of the circle's radius */
#define STY_ADR_MARBLE_R 21   /* 0.1167 of the circle's radius */
#define STY_ADR_PAGE 270   /* 1.5 of the circle's radius */
#define STY_ADR_PAGE_DOWN 207   /* 1.15 of the circle's radius */
#define STY_ADR_TURN_AT 0.20f
#define STY_ADR_SETTLE_MS 220
#define STY_COIN_FILLS { 0xF7931A, 0x627EEA, 0x23292F, 0x9945FF, 0xDC062B, 0xC2A633, 0xFDDA24, 0xF4B728, 0x345D9D, 0x00EC97, 0x2E3148, 0x2D2DF1, 0x70C7BA, 0x15BDFF, 0x008DE4, 0x1C2731 }   /* btc eth xrp sol trx doge xlm zec ltc near atom algo kas vet dash rune */
#define STY_COIN_INKS { 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0x000000, 0x231F20, 0xFFFFFF, 0x000000, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0xFFFFFF, 0x33FF99 }
#define STY_COIN_INVERSE { { 0xFDE8DA, 0xC17314 }, { 0xE7E8FE, 0x627EEA }, { 0xF6F9FC, 0x23292F }, { 0xF5EAFD, 0x9945FF }, { 0xFCECEC, 0xDC062B }, { 0xF7F6E0, 0xA38B2B }, { 0x000000, 0xFDDA24 }, { 0x231F20, 0xF4B728 }, { 0xE4EAF2, 0x345D9D }, { 0x000000, 0x00EC97 }, { 0xF3F2F7, 0x2E3148 }, { 0xEAEFFE, 0x2D2DF1 }, { 0xE8F9F3, 0x55978D }, { 0xE1F5FE, 0x1093C7 }, { 0xD9EEFF, 0x008ADF }, { 0x33FF99, 0x1C2731 } }   /* as a tap turns it: fill, ink */
#define STY_COIN_ADDRESS { { 0xF7931A, 0x2C1A05 }, { 0xECF0FC, 0x5067C0 }, { 0xE5E5E6, 0x23292F }, { 0xF3E9FF, 0x8A3EE6 }, { 0xFBE1E6, 0xCF0628 }, { 0xC2A633, 0x231E09 }, { 0xFDDA24, 0x2E2706 }, { 0xF4B728, 0x2C2107 }, { 0xE7ECF3, 0x345D9D }, { 0x00EC97, 0x002A1B }, { 0xE6E6E9, 0x2E3148 }, { 0xE6E6FD, 0x2D2DF1 }, { 0x70C7BA, 0x142421 }, { 0x15BDFF, 0x04222E }, { 0x008DE4, 0x001929 }, { 0x33FF99, 0x1C2731 } }   /* its address screen: fill, ink */
#define STY_CAR_STEP_DEG 55.000f
#define STY_CAR_SEEN_DEG 80.000f
#define STY_CAR_END_SIZE 0.500f
#define STY_CAR_SIZE_CURVE 1.600f
#define STY_CAR_INK_FULL_DEG 40.000f
#define STY_CAR_INK_NONE_DEG 70.000f
#define STY_CAR_UNIT_INK 0.800f
#define STY_ROWS_WHEEL_X 0
#define STY_ROWS_WORDS_X -61
#define STY_ROWS_FIRST_Y -100
#define STY_ROWS_STEP_Y 58
#define STY_CAR_WORDS_RIGHT 59
#define STY_CAR_PIC 32
#define STY_CAR_FINGER 50
#define STY_CAR_TAP 8
#define STY_CAR_FIVE_STEP_DEG 27.500f
#define STY_CAR_FIVE_R 70
#define STY_CAR_FIVE_FINGER 32
#define STY_CAR_DRAG 2.20f
#define STY_CAR_SNAP_SPEED 2.50f
#define STY_CAR_SETTLE 14.00f
#define STY_CAR_FASTEST 45.00f
#define STY_CAR_R 50   /* 0.2778 of the circle's radius */
#define STY_MAP_SIZES { { 0.4000f, 0.2670f }, { 0.4800f, 0.3600f }, { 0.5800f, 0.4600f } }
#define STY_MAP_LEAST 0.2670f
#define STY_ARC_R 1.3900f
#define STY_ARC_TOP 0.7333f
#define STY_MAP_BOUNCE 0.2500f
#define STY_MAP_GAP 0.0140f
#define STY_MAP_APART 0.0800f
#define STY_MAP_ENTER 0.6200f
#define STY_MAP_CALM_AT 0.8000f
#define STY_MAP_MOST 3.0000f
#define STY_MAP_FALL_S 0.5000f
#define STY_MAP_CALM_1 1.0000f
#define STY_MAP_CALM_2 3.0000f
#define STY_MAP_STEPS 240
#define STY_MAP_ITER 12
#define STY_MAP_AGAIN_MS 320
#define STY_MAP_DROP_MS 760
#define STY_MAP_FADE_MS 200
#define STY_MAP_HAND_MS 1100
#define STY_MAP_HOME_MS 900
#define STY_WAY_MS 1280
#define STY_WAY_TURN 0.1200f
#define STY_WAY_ROUND 0.4600f
#define STY_WAY_FLAT 0.8200f
#define STY_WAY_LEAVE 0.5000f
#define STY_WAY_EDGE 0.5000f
#define STY_WAY_DROP 0.3800f
#define STY_WAY_GO 2.6000f
#define STY_WAY_COVER 0.6200f
#define STY_MAP_INSIDE 0.3400f
#define STY_MAP_SAVER_R 57.6f
#define STY_MAP_EYES 0.1500f
#define STY_MAP_OUT 0.0400f
#define STY_MAP_F_START 0.0600f
#define STY_MAP_F_GO 0.3300f
#define STY_MAP_F_BACK 0.2500f
#define STY_MAP_F_FLICK 1.1000f
#define STY_MAP_F_FLICK_BACK 0.6000f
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
#define STY_LOOK_HOLD_MS 6000
#define STY_LOOK_NEAR 0.3333f
#define STY_LOOK_PACE 9.0f
#define STY_LOOK_EASE 24.0f
#define STY_LOOK_GLANCE_MIN 1200
#define STY_LOOK_GLANCE_MAX 3600
#define STY_LOOK_BLINK_MIN 2500
#define STY_LOOK_BLINK_MAX 6500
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
#define STY_PICK_STEP 29
#define STY_PICK_SIZE 28
#define STY_PICK_NAME_Y -0.360f
#define STY_PICK_Y 0.140f
#define STY_PICK_WHY_Y 0.160f
#define STY_PICKER_MARK "x"   /* an x after the chosen number (the puck's Montserrat has no multiplication sign) */
#define STY_PICKER_ON_BG 0x5A5F6A   /* the grey circle of the chosen number (Ofir 2026-12-24 22:16); its writing is the screen's own light, never white */
#define STY_PICKER_ON_OPA 204
#define STY_QR_QUIET 4
#define STY_COLOUR_SAME 25   /* two colours closer than this (redmean RGB distance) look the same (app v1.1.376) */
#define STY_DOME_R 250   /* the bottom dome's radius (Ofir 07:28) */
#define STY_DOME_TOP 312   /* its top edge on the 360 px screen */
#define STY_DOME_ZOOM_IN 0.200f   /* its whole circle fades in over this part of the zoom into a marble */
#define STY_DOME_RISE_MS 560
#define STY_DOME_DELAY_MS 96
#define STY_DOME_FADE_FROM 0.350f   /* its word fades in over this part of the rise */
#define STY_DOME_FADE_TO 1.000f
#define STY_DOME_WORD_PX 14   /* its message */
#define STY_METER_W 150
#define STY_METER_H 8
#define STY_METER_GAP 5
#define STY_METER_MS 200
#define STY_METER_EYES_PX 11
#define STY_METER_EYES_ROOM 22
#define STY_METER_TRACK 0.1800f
#define STY_METER_Y 50   /* the bar's middle, from the top of the glass */
#define STY_METER_EYES_Y 27
#define STY_SIDE_R 0.4200f   /* of the glass's radius */
#define STY_SIDE_PEEK 0.3000f   /* of the glass's radius */
#define STY_SIDE_SMALL 0.2400f   /* of the glass's radius */
#define STY_SIDE_Y -0.0200f   /* of the glass's radius */
#define STY_SIDE_LOW 0.4600f   /* of the glass's radius */
#define STY_COINS_BASE 0.2100f
#define STY_COINS_SHARE 0.2400f
#define STY_COINS_BIGGEST 1.5000f
#define STY_ADDRESS_PX 24.0f
#define STY_ADDRESS_CODE_PX 16.0f
#define STY_ADDRESS_ROWS 3
#define STY_ADDRESS_ROWS_CODE 2
#define STY_ADDRESS_ROOM 1.3333f
#define STY_ADDRESS_LINE 0.9300f
#define STY_ADDRESS_CODE_Y 0.3145f
#define STY_ADDRESS_CODE_GAP 0.1050f
#define STY_ADDRESS_CODE_EDGE 0.0550f
#define STY_ARC_NEARER 0.1400f   /* a coin held: the circle it can go into comes this much nearer, of the glass's radius */
#define STY_COINS_READ_MS 1400
#define STY_COINS_TURN_MS 220
#define STY_COINS_LINE_Y -0.7000f
#define STY_DOME_WAIT_MS 800   /* after the way back has led Home, the arc there, now Settings, takes no press for this long */
#define STY_DOME_ALIKE 26   /* two colours closer than this are the same to the eye: the arc turns its pair round */
#define STY_DOME_EYES_PX 19   /* how high the two eyes are that stand for Home */
#define STY_ZOOM_OPEN_MS 264   /* a tapped marble grows into its screen */
#define STY_ZOOM_BACK_MS 448   /* Back: the screen shrinks into its marble, starting and ending gently (Ofir 2026-12-25 08:32) */
#define STY_POEM_GAP_EM 0.500f   /* between two real lines of the poem, a part of the writing's size (Ofir 2026-12-25 08:24) */
/* his face: shared/styles.js face says what each is */
#define STY_FACE_EYE_PX 15.0000f
#define STY_FACE_EYE_Y 38.0000f
#define STY_FACE_TOP_GAP 13.0000f
#define STY_FACE_ROOM 54.0000f
#define STY_FACE_APART 1.2000f
#define STY_FACE_EDGE 0.0667f
#define STY_FACE_PUPIL 0.4500f
#define STY_FACE_LOOK 0.4200f
#define STY_FACE_ON_LIGHT_TINT 0.6000f
#define STY_FACE_ON_LIGHT_LINE 0.1000f
#define STY_FACE_ON_LIGHT_MIN 1.3000f
#define STY_FACE_SMALL_R 0.6200f
#define STY_FACE_SMALL_X -0.3500f
#define STY_FACE_SMALL_Y 0.3500f
#define STY_FACE_TOPS_BROW 2.3000f
#define STY_FACE_TOPS_LASH 1.4500f
#define STY_FACE_TOPS_EYE 1.0000f
#define STY_FACE_BOTTOMS_MOUTH 2.6000f
#define STY_FACE_BOTTOMS_NOSE 1.4500f
#define STY_FACE_BOTTOMS_EYE 1.0000f
#define STY_FACE_BROW_Y -1.5000f
#define STY_FACE_BROW_Y_LASH -1.7200f
#define STY_FACE_BROW_IN_X 0.7200f
#define STY_FACE_BROW_OUT_X 0.8200f
#define STY_FACE_BROW_ARCH 0.2600f
#define STY_FACE_BROW_OUT_Y 0.1000f
#define STY_FACE_BROW_W 0.2700f
#define STY_FACE_BROW_LIFT 0.7500f
#define STY_FACE_BROW_TILT_IN 0.5500f
#define STY_FACE_BROW_TILT_OUT 0.3500f
#define STY_FACE_BROW_SHUT_Y 0.1500f
#define STY_FACE_NOSE_X 0.2700f
#define STY_FACE_NOSE_Y 1.1200f
#define STY_FACE_NOSE_TIP 1.5500f
#define STY_FACE_NOSE_W 0.1700f
#define STY_FACE_MOUTH_Y 1.8000f
#define STY_FACE_MOUTH_Y_NOSE 2.1500f
#define STY_FACE_MOUTH_BEND 0.6200f
#define STY_FACE_MOUTH_W 0.1800f
#define STY_FACE_MOUTH_OPEN_UP 0.3500f
#define STY_FACE_REST_BL 0.0000f
#define STY_FACE_REST_BR 0.0000f
#define STY_FACE_REST_MW 0.7500f
#define STY_FACE_REST_MC 0.3500f
#define STY_FACE_REST_MO 0.0000f
#define STY_FACE_ASLEEP_BL -0.2000f
#define STY_FACE_ASLEEP_BR -0.2000f
#define STY_FACE_ASLEEP_MW 0.3000f
#define STY_FACE_ASLEEP_MC 0.1000f
#define STY_FACE_ASLEEP_MO 0.1200f
#define STY_FACE_MOODS { { 0.0000f, 0.0000f, 0.0000f, 0.4500f, 0.0000f, 0.0000f, 0.0000f, 0.7500f, 0.3500f, 0.0000f, 0.0000f, 0.0000f }, { 0.0000f, 0.0000f, 0.0000f, 0.5200f, 0.3500f, 0.3500f, 0.0000f, 1.0000f, 0.3500f, 0.0000f, 0.0000f, 0.1300f }, { 0.0000f, 0.7500f, -0.8600f, 0.4500f, 0.1000f, 0.5000f, 0.0000f, 0.5000f, -0.1000f, 0.0000f, 0.4500f, 0.0000f }, { 1.0000f, 0.0000f, -0.5400f, 0.3800f, 0.3000f, 0.3000f, 0.0000f, 1.1500f, 1.0000f, 0.5000f, 0.0000f, 0.0000f }, { 0.0000f, 0.0000f, 0.2100f, 0.3600f, 0.2000f, 0.2000f, 0.5000f, 0.8000f, -0.5500f, 0.0000f, 0.0000f, 0.0000f }, { 0.0000f, -0.3200f, 0.0000f, 0.4000f, -0.2500f, 0.5500f, 0.0000f, 0.2200f, 0.0000f, 0.3200f, 0.1000f, 0.0000f }, { 0.0000f, 0.0000f, 0.0000f, 0.4500f, -0.2000f, -0.2000f, 0.0000f, 0.3000f, 0.1000f, 0.1200f, 0.0000f, 0.0000f } }   /* rest, hear, work, good, care, huh, asleep */
#define STY_FACE_SELF { { 0.6000f, 0.9500f, 1.0000f }, { 0.4000f, 0.8000f, -0.6000f } }   /* with a mouth on he does these by himself: how often each, mw, mc */
#define STY_FACE_SELF_N 2
#define STY_FACE_SELF_EVERY_MIN 5000
#define STY_FACE_SELF_EVERY_MAX 12000
#define STY_FACE_SELF_FOR_MIN 1800
#define STY_FACE_SELF_FOR_MAX 3500
#define STY_FACE_SELF_EASE 5.0000f
#define STY_FACE_FOLLOW 11.0000f
#define STY_FACE_BAR_Y 56.0000f
#define STY_FACE_BAR_H 58.0000f
#define STY_FACE_BAR_LOW_H 44.0000f
#define STY_FACE_BAR_EYE_PX 11.0000f
#define STY_FACE_BAR_ROOM 46.0000f
#define STY_FACE_BAR_FACE_W 5.3000f
#define STY_FACE_BAR_PAD 26.0000f
#define STY_FACE_BAR_GAP 7.0000f
#define STY_FACE_BAR_WORD_PX 14.0000f
#define STY_FACE_BAR_RING_REST 0.3500f
#define STY_FACE_BAR_SPEED 8.0000f
#define STY_FACE_BAR_HOLD_MS 2600.0000f
#define STY_FACE_BAR_EDGE_GAP 6.0000f
#define STY_FACE_BAR_LINE 1.5000f
#define STY_FACE_BAR_RING 3.0000f
#define STY_FACE_LASH_AT { -0.8000f, -0.4000f, 0.0000f, 0.4000f, 0.8000f }
#define STY_FACE_LASH_N 5
#define STY_FACE_LASH_FAN 0.9500f
#define STY_FACE_LASH_LEN 0.3600f
#define STY_FACE_LASH_LEN_OUT 0.1000f
#define STY_FACE_LASH_LEAN 0.1200f
#define STY_FACE_LASH_W 0.1300f
/* what he wears: shared/styles.js clothes says what each number is; a layer is part, without, kind (fill, line, dots, curve), tone, edge, points, unit, first point, width; a point is across, down, and from where */
#define STY_CLOTHES_PARTS { "shirt", "tie", "jacket", "headphones", "earphones", "earbuds" }
#define STY_CLOTHES_PARTS_N 6
#define STY_CLOTHES_PX 11.000f
#define STY_CLOTHES_GAP 3.000f
#define STY_CLOTHES_EDGE 0.130f
#define STY_CLOTHES_CROWN 0.750f
#define STY_CLOTHES_POINTS { { 0.000f, 0.300f, 1 }, { 0.900f, 0.300f, 1 }, { 2.900f, 0.950f, 1 }, { 3.400f, 1.300f, 1 }, { 3.650f, 2.000f, 1 }, { 3.700f, 4.200f, 1 }, { 0.000f, 4.350f, 1 }, { -3.700f, 4.200f, 1 }, { -3.650f, 2.000f, 1 }, { -3.400f, 1.300f, 1 }, { -2.900f, 0.950f, 1 }, { -0.900f, 0.300f, 1 }, { 0.000f, 1.500f, 1 }, { 0.000f, 2.450f, 1 }, { 0.000f, 3.400f, 1 }, { 0.000f, 0.500f, 1 }, { 0.360f, 0.550f, 1 }, { 0.200f, 1.200f, 1 }, { 0.360f, 3.300f, 1 }, { 0.000f, 3.800f, 1 }, { -0.360f, 3.300f, 1 }, { -0.200f, 1.200f, 1 }, { -0.360f, 0.550f, 1 }, { -0.240f, 1.200f, 1 }, { 0.240f, 1.200f, 1 }, { 0.720f, -0.100f, 1 }, { 0.980f, 0.420f, 1 }, { 0.620f, 1.400f, 1 }, { 0.000f, 0.550f, 1 }, { -0.720f, -0.100f, 1 }, { -0.980f, 0.420f, 1 }, { -0.620f, 1.400f, 1 }, { 0.000f, 0.550f, 1 }, { 1.200f, 0.280f, 1 }, { 3.050f, 0.950f, 1 }, { 3.600f, 1.300f, 1 }, { 3.920f, 2.000f, 1 }, { 4.000f, 4.250f, 1 }, { 0.000f, 4.450f, 1 }, { 0.000f, 3.300f, 1 }, { -1.200f, 0.280f, 1 }, { -3.050f, 0.950f, 1 }, { -3.600f, 1.300f, 1 }, { -3.920f, 2.000f, 1 }, { -4.000f, 4.250f, 1 }, { 0.000f, 4.450f, 1 }, { 0.000f, 3.300f, 1 }, { 1.200f, 0.280f, 1 }, { 2.050f, 1.500f, 1 }, { 1.580f, 1.750f, 1 }, { 1.780f, 2.050f, 1 }, { 0.000f, 3.300f, 1 }, { -1.200f, 0.280f, 1 }, { -2.050f, 1.500f, 1 }, { -1.580f, 1.750f, 1 }, { -1.780f, 2.050f, 1 }, { 0.000f, 3.300f, 1 }, { 0.360f, 3.700f, 1 }, { 2.950f, -0.500f, 0 }, { 2.950f, -0.100f, 2 }, { 1.750f, -0.500f, 2 }, { 0.000f, -0.500f, 2 }, { -1.750f, -0.500f, 2 }, { -2.950f, -0.100f, 2 }, { -2.950f, -0.500f, 0 }, { 3.030f, -0.830f, 0 }, { 3.250f, -0.770f, 0 }, { 3.410f, -0.610f, 0 }, { 3.470f, -0.390f, 0 }, { 3.470f, 0.630f, 0 }, { 3.410f, 0.850f, 0 }, { 3.250f, 1.010f, 0 }, { 3.030f, 1.070f, 0 }, { 2.870f, 1.070f, 0 }, { 2.650f, 1.010f, 0 }, { 2.490f, 0.850f, 0 }, { 2.430f, 0.630f, 0 }, { 2.430f, -0.390f, 0 }, { 2.490f, -0.610f, 0 }, { 2.650f, -0.770f, 0 }, { 2.870f, -0.830f, 0 }, { -3.030f, -0.830f, 0 }, { -3.250f, -0.770f, 0 }, { -3.410f, -0.610f, 0 }, { -3.470f, -0.390f, 0 }, { -3.470f, 0.630f, 0 }, { -3.410f, 0.850f, 0 }, { -3.250f, 1.010f, 0 }, { -3.030f, 1.070f, 0 }, { -2.870f, 1.070f, 0 }, { -2.650f, 1.010f, 0 }, { -2.490f, 0.850f, 0 }, { -2.430f, 0.630f, 0 }, { -2.430f, -0.390f, 0 }, { -2.490f, -0.610f, 0 }, { -2.650f, -0.770f, 0 }, { -2.870f, -0.830f, 0 }, { 2.720f, -0.620f, 0 }, { 2.720f, 0.860f, 0 }, { -2.720f, -0.620f, 0 }, { -2.720f, 0.860f, 0 }, { 2.780f, 0.700f, 0 }, { 2.780f, 1.700f, 0 }, { 1.900f, 1.700f, 1 }, { 0.300f, 2.600f, 1 }, { 0.000f, 3.400f, 1 }, { -2.780f, 0.700f, 0 }, { -2.780f, 1.700f, 0 }, { -1.900f, 1.700f, 1 }, { -0.300f, 2.600f, 1 }, { 0.000f, 3.400f, 1 }, { 0.000f, 3.400f, 1 }, { 0.000f, 4.100f, 1 }, { 0.700f, 4.100f, 1 }, { 0.550f, 4.800f, 1 }, { 2.780f, 0.100f, 0 }, { 2.780f, 0.780f, 0 }, { -2.780f, 0.100f, 0 }, { -2.780f, 0.780f, 0 }, { 3.120f, 0.020f, 0 }, { 3.080f, 0.210f, 0 }, { 2.970f, 0.360f, 0 }, { 2.810f, 0.450f, 0 }, { 2.630f, 0.450f, 0 }, { 2.470f, 0.360f, 0 }, { 2.360f, 0.210f, 0 }, { 2.320f, 0.020f, 0 }, { 2.360f, -0.170f, 0 }, { 2.470f, -0.320f, 0 }, { 2.630f, -0.410f, 0 }, { 2.810f, -0.410f, 0 }, { 2.970f, -0.320f, 0 }, { 3.080f, -0.170f, 0 }, { -3.120f, 0.020f, 0 }, { -3.080f, 0.210f, 0 }, { -2.970f, 0.360f, 0 }, { -2.810f, 0.450f, 0 }, { -2.630f, 0.450f, 0 }, { -2.470f, 0.360f, 0 }, { -2.360f, 0.210f, 0 }, { -2.320f, 0.020f, 0 }, { -2.360f, -0.170f, 0 }, { -2.470f, -0.320f, 0 }, { -2.630f, -0.410f, 0 }, { -2.810f, -0.410f, 0 }, { -2.970f, -0.320f, 0 }, { -3.080f, -0.170f, 0 }, { 2.720f, 0.000f, 0 }, { -2.720f, 0.000f, 0 }, { 2.950f, 0.000f, 0 }, { 2.820f, 1.000f, 0 }, { -2.950f, 0.000f, 0 }, { -2.820f, 1.000f, 0 }, { 3.200f, -0.050f, 0 }, { 3.150f, 0.130f, 0 }, { 3.030f, 0.280f, 0 }, { 2.840f, 0.360f, 0 }, { 2.640f, 0.360f, 0 }, { 2.450f, 0.280f, 0 }, { 2.330f, 0.130f, 0 }, { 2.280f, -0.050f, 0 }, { 2.330f, -0.230f, 0 }, { 2.450f, -0.380f, 0 }, { 2.640f, -0.460f, 0 }, { 2.840f, -0.460f, 0 }, { 3.030f, -0.380f, 0 }, { 3.150f, -0.230f, 0 }, { -3.200f, -0.050f, 0 }, { -3.150f, 0.130f, 0 }, { -3.030f, 0.280f, 0 }, { -2.840f, 0.360f, 0 }, { -2.640f, 0.360f, 0 }, { -2.450f, 0.280f, 0 }, { -2.330f, 0.130f, 0 }, { -2.280f, -0.050f, 0 }, { -2.330f, -0.230f, 0 }, { -2.450f, -0.380f, 0 }, { -2.640f, -0.460f, 0 }, { -2.840f, -0.460f, 0 }, { -3.030f, -0.380f, 0 }, { -3.150f, -0.230f, 0 }, { 2.860f, -0.100f, 0 }, { -2.860f, -0.100f, 0 } }
#define STY_CLOTHES_LAYERS { { 0, -1, 0, 0, 1, 12, 0, 0, 0.130f }, { 0, 1, 2, 1, -1, 3, 0, 12, 0.260f }, { 1, -1, 0, 2, -1, 8, 0, 15, 0.130f }, { 1, -1, 1, 3, -1, 2, 0, 23, 0.130f }, { 0, -1, 0, 0, 1, 4, 0, 25, 0.130f }, { 0, -1, 0, 0, 1, 4, 0, 29, 0.130f }, { 2, -1, 0, 1, 0, 7, 0, 33, 0.130f }, { 2, -1, 0, 1, 0, 7, 0, 40, 0.130f }, { 2, -1, 1, 0, -1, 5, 0, 47, 0.130f }, { 2, -1, 1, 0, -1, 5, 0, 52, 0.130f }, { 2, -1, 2, 0, -1, 1, 0, 57, 0.260f }, { 3, -1, 3, 4, 5, 7, 1, 58, 0.270f }, { 3, -1, 0, 4, 5, 16, 0, 65, 0.130f }, { 3, -1, 0, 4, 5, 16, 0, 81, 0.130f }, { 3, -1, 1, 5, -1, 2, 1, 97, 0.100f }, { 3, -1, 1, 5, -1, 2, 1, 99, 0.100f }, { 4, -1, 3, 0, 1, 5, 1, 101, 0.150f }, { 4, -1, 3, 0, 1, 5, 1, 106, 0.150f }, { 4, -1, 3, 0, 1, 4, 1, 111, 0.150f }, { 4, -1, 1, 0, 1, 2, 1, 115, 0.300f }, { 4, -1, 1, 0, 1, 2, 1, 117, 0.300f }, { 4, -1, 0, 0, 1, 14, 0, 119, 0.130f }, { 4, -1, 0, 0, 1, 14, 0, 133, 0.130f }, { 4, -1, 2, 1, -1, 1, 1, 147, 0.260f }, { 4, -1, 2, 1, -1, 1, 1, 148, 0.260f }, { 5, -1, 1, 0, 1, 2, 1, 149, 0.380f }, { 5, -1, 1, 0, 1, 2, 1, 151, 0.380f }, { 5, -1, 0, 0, 1, 14, 0, 153, 0.130f }, { 5, -1, 0, 0, 1, 14, 0, 167, 0.130f }, { 5, -1, 2, 1, -1, 1, 1, 181, 0.200f }, { 5, -1, 2, 1, -1, 1, 1, 182, 0.200f } }
#define STY_CHECK_SHOW 4
#define STY_CHECK_COLS 2
#define STY_CHECK_X { -133, 18 }
#define STY_CHECK_Y -23
#define STY_CHECK_ROW 37.800f
#define STY_CHECK_BOX 20
#define STY_CHECK_RADIUS 6
#define STY_CHECK_LINE 2
#define STY_CHECK_GAP 9
#define STY_CHECK_MARK { { -0.270f, 0.020f }, { -0.080f, 0.210f }, { 0.280f, -0.190f } }
