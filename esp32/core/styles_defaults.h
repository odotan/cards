/* styles_defaults.h - made by tools/styles11_data.mjs from the app's shared/styles.js. Do not edit by hand. */
/* SHA-256 of shared/styles.js: 069f709133a5ada2ccc2bedfc19b13defea72f54e5c78a3036b9ab5d84b5d213 */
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
#define STY_EDGE_LOOKS { { 0.8200f, 0.9200f, 0.0350f, 0.0000f, 5 }, { 0.8200f, 0.9000f, 0.0350f, 0.6000f, 3 }, { 0.8200f, 0.9000f, 0.0350f, 0.6000f, 3 } }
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
#define STY_CURVE_UP_DARK 0.3000f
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
#define STY_ROWS_WORDS_X -52
#define STY_ROWS_FIRST_Y -100
#define STY_ROWS_STEP_Y 58
#define STY_CAR_WORDS_RIGHT 59
#define STY_CAR_PIC 32
#define STY_CAR_FINGER 50
#define STY_CAR_TAP 8
#define STY_CAR_TALL_STEP_DEG 22.500f
#define STY_CAR_TALL_R 108
#define STY_CAR_TALL_FINGER 46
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
#define STY_MAP_F_NEAR 0.0800f
#define STY_MAP_F_SURE 0.1200f
#define STY_MAP_F_QUICK_MS 350.0000f
#define STY_MAP_F_GO 0.3300f
#define STY_MAP_F_BACK 0.2500f
#define STY_MAP_F_FLICK 1.1000f
#define STY_MAP_F_FLICK_BACK 0.6000f
#define STY_MAP_F_ARC_PX 22.0000f
#define STY_SV_KICK_GAP_MS 180
#define STY_SV_BACK_MS 450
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
#define STY_FACE_BROW_Y_LASH -1.6000f
#define STY_FACE_BROW_IN_X 0.7200f
#define STY_FACE_BROW_OUT_X 0.8200f
#define STY_FACE_BROW_ARCH 0.2600f
#define STY_FACE_BROW_OUT_Y 0.1000f
#define STY_FACE_BROW_W 0.2700f
#define STY_FACE_BROW_LIFT 0.7500f
#define STY_FACE_BROW_TILT_IN 0.5500f
#define STY_FACE_BROW_TILT_OUT 0.3500f
#define STY_FACE_BROW_SHUT_Y 0.1500f
#define STY_FACE_NOSE_Y 1.0600f
#define STY_FACE_NOSE_R 0.2250f
#define STY_FACE_MOUTH_Y 1.8000f
#define STY_FACE_MOUTH_Y_NOSE 2.1000f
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
#define STY_FACE_MOODS { { 0.0000f, 0.0000f, 0.4500f, 0.0000f, 0.0000f, 0.0000f, 0.7500f, 0.3500f, 0.0000f, 0.0000f, 0.0000f }, { 0.0000f, 0.0000f, 0.5200f, 0.3500f, 0.3500f, 0.0000f, 1.0000f, 0.3500f, 0.0000f, 0.0000f, 0.1300f }, { 0.7500f, -0.8600f, 0.4500f, 0.1000f, 0.5000f, 0.0000f, 0.5000f, -0.1000f, 0.0000f, 0.4500f, 0.0000f }, { 0.0000f, -0.5400f, 0.3800f, 0.3000f, 0.3000f, 0.0000f, 1.1500f, 1.0000f, 0.5000f, 0.0000f, 0.0000f }, { 0.0000f, 0.2100f, 0.3600f, 0.2000f, 0.2000f, 0.5000f, 0.8000f, -0.5500f, 0.0000f, 0.0000f, 0.0000f }, { -0.3200f, 0.0000f, 0.4000f, -0.2500f, 0.5500f, 0.0000f, 0.2200f, 0.0000f, 0.3200f, 0.1000f, 0.0000f }, { 0.0000f, 0.0000f, 0.4500f, -0.2000f, -0.2000f, 0.0000f, 0.3000f, 0.1000f, 0.1200f, 0.0000f, 0.0000f } }   /* rest, hear, work, good, care, huh, asleep */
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
#define STY_FACE_LASH_AT { 0.1000f, 0.5000f, 0.9200f }
#define STY_FACE_LASH_N 3
#define STY_FACE_LASH_LEN { 0.2000f, 0.2600f, 0.3100f }
#define STY_FACE_LASH_OPEN { 0.1600f, 0.1900f, 0.2100f }
#define STY_FACE_LASH_R { 0.0600f, 0.0320f }
#define STY_FACE_LASH_TURN { 0.7200f, 1.0000f }
#define STY_FACE_LASH_LINE 0.1000f
/* what he wears: shared/styles.js clothes says what each number is. A layer is part, kind (0 fill, 1 line), tone (0 ink, 1 page), edge (-1 none), first point, points, and its line's or edge's width in radii of an eye; a point is across, down, and from where: 0 the middle of his eyes and 2 the rest of his hat, in radii of an eye, 1 his neck, in units of his bow tie, below 0 that share of the top of his head */
#define STY_CLOTHES_PARTS { "tie", "headphones", "hat" }
#define STY_CLOTHES_PARTS_N 3
#define STY_CLOTHES_PX 21.000f
#define STY_CLOTHES_GAP 0.000f
#define STY_CLOTHES_EDGE 0.170f
#define STY_CLOTHES_ROOM 112.000f
#define STY_CLOTHES_ARCH 1.750f
#define STY_CLOTHES_RISE 0.400f
#define STY_CLOTHES_CROWN 0.750f
#define STY_CLOTHES_TIE_HIGH 0.950f
#define STY_CLOTHES_TIE_FREE 0.150f
#define STY_CLOTHES_HAT_BROW 2.400f
#define STY_CLOTHES_HAT_LASH 1.780f
#define STY_CLOTHES_HAT_EYE 1.400f
#define STY_CLOTHES_HAT_OVER_BAND 0.500f
#define STY_CLOTHES_HAT_HIGH 2.000f
#define STY_CLOTHES_NECK_MOUTH 2.620f
#define STY_CLOTHES_NECK_BOTH 0.220f
#define STY_CLOTHES_NECK_NOSE 2.550f
#define STY_CLOTHES_NECK_EYE 2.400f
#define STY_CLOTHES_OUT_HEADPHONES 3.550f
#define STY_CLOTHES_OUT_HAT 2.620f
#define STY_CLOTHES_LAYERS_N 10
#define STY_CLOTHES_POINTS_N 401
#define STY_CLOTHES_POINTS_MOST 65
#define STY_CLOTHES_POINTS { { 0.060f, 0.420f, 1.000f }, { 0.106f, 0.402f, 1.000f }, { 0.153f, 0.378f, 1.000f }, { 0.202f, 0.349f, 1.000f }, { 0.252f, 0.317f, 1.000f }, { 0.303f, 0.283f, 1.000f }, { 0.355f, 0.246f, 1.000f }, { 0.408f, 0.209f, 1.000f }, { 0.462f, 0.173f, 1.000f }, { 0.516f, 0.137f, 1.000f }, { 0.570f, 0.104f, 1.000f }, { 0.625f, 0.075f, 1.000f }, { 0.680f, 0.050f, 1.000f }, { 0.724f, 0.036f, 1.000f }, { 0.764f, 0.029f, 1.000f }, { 0.801f, 0.028f, 1.000f }, { 0.835f, 0.033f, 1.000f }, { 0.865f, 0.043f, 1.000f }, { 0.891f, 0.059f, 1.000f }, { 0.914f, 0.079f, 1.000f }, { 0.932f, 0.104f, 1.000f }, { 0.946f, 0.133f, 1.000f }, { 0.955f, 0.166f, 1.000f }, { 0.960f, 0.201f, 1.000f }, { 0.960f, 0.240f, 1.000f }, { 0.955f, 0.280f, 1.000f }, { 0.952f, 0.319f, 1.000f }, { 0.949f, 0.357f, 1.000f }, { 0.947f, 0.395f, 1.000f }, { 0.946f, 0.432f, 1.000f }, { 0.946f, 0.470f, 1.000f }, { 0.947f, 0.507f, 1.000f }, { 0.950f, 0.545f, 1.000f }, { 0.953f, 0.583f, 1.000f }, { 0.958f, 0.622f, 1.000f }, { 0.963f, 0.660f, 1.000f }, { 0.970f, 0.700f, 1.000f }, { 0.972f, 0.741f, 1.000f }, { 0.969f, 0.777f, 1.000f }, { 0.960f, 0.810f, 1.000f }, { 0.946f, 0.838f, 1.000f }, { 0.928f, 0.861f, 1.000f }, { 0.905f, 0.880f, 1.000f }, { 0.878f, 0.894f, 1.000f }, { 0.847f, 0.902f, 1.000f }, { 0.813f, 0.905f, 1.000f }, { 0.775f, 0.903f, 1.000f }, { 0.734f, 0.894f, 1.000f }, { 0.690f, 0.880f, 1.000f }, { 0.633f, 0.853f, 1.000f }, { 0.576f, 0.824f, 1.000f }, { 0.520f, 0.793f, 1.000f }, { 0.464f, 0.761f, 1.000f }, { 0.410f, 0.728f, 1.000f }, { 0.356f, 0.695f, 1.000f }, { 0.304f, 0.663f, 1.000f }, { 0.252f, 0.633f, 1.000f }, { 0.202f, 0.604f, 1.000f }, { 0.153f, 0.579f, 1.000f }, { 0.106f, 0.557f, 1.000f }, { 0.060f, 0.540f, 1.000f }, { -0.060f, 0.420f, 1.000f }, { -0.106f, 0.402f, 1.000f }, { -0.153f, 0.378f, 1.000f }, { -0.202f, 0.349f, 1.000f }, { -0.252f, 0.317f, 1.000f }, { -0.303f, 0.283f, 1.000f }, { -0.355f, 0.246f, 1.000f }, { -0.408f, 0.209f, 1.000f }, { -0.462f, 0.173f, 1.000f }, { -0.516f, 0.137f, 1.000f }, { -0.570f, 0.104f, 1.000f }, { -0.625f, 0.075f, 1.000f }, { -0.680f, 0.050f, 1.000f }, { -0.724f, 0.036f, 1.000f }, { -0.764f, 0.029f, 1.000f }, { -0.801f, 0.028f, 1.000f }, { -0.835f, 0.033f, 1.000f }, { -0.865f, 0.043f, 1.000f }, { -0.891f, 0.059f, 1.000f }, { -0.914f, 0.079f, 1.000f }, { -0.932f, 0.104f, 1.000f }, { -0.946f, 0.133f, 1.000f }, { -0.955f, 0.166f, 1.000f }, { -0.960f, 0.201f, 1.000f }, { -0.960f, 0.240f, 1.000f }, { -0.955f, 0.280f, 1.000f }, { -0.952f, 0.319f, 1.000f }, { -0.949f, 0.357f, 1.000f }, { -0.947f, 0.395f, 1.000f }, { -0.946f, 0.432f, 1.000f }, { -0.946f, 0.470f, 1.000f }, { -0.947f, 0.507f, 1.000f }, { -0.950f, 0.545f, 1.000f }, { -0.953f, 0.583f, 1.000f }, { -0.958f, 0.622f, 1.000f }, { -0.963f, 0.660f, 1.000f }, { -0.970f, 0.700f, 1.000f }, { -0.972f, 0.741f, 1.000f }, { -0.969f, 0.777f, 1.000f }, { -0.960f, 0.810f, 1.000f }, { -0.946f, 0.838f, 1.000f }, { -0.928f, 0.861f, 1.000f }, { -0.905f, 0.880f, 1.000f }, { -0.878f, 0.894f, 1.000f }, { -0.847f, 0.902f, 1.000f }, { -0.813f, 0.905f, 1.000f }, { -0.775f, 0.903f, 1.000f }, { -0.734f, 0.894f, 1.000f }, { -0.690f, 0.880f, 1.000f }, { -0.633f, 0.853f, 1.000f }, { -0.576f, 0.824f, 1.000f }, { -0.520f, 0.793f, 1.000f }, { -0.464f, 0.761f, 1.000f }, { -0.410f, 0.728f, 1.000f }, { -0.356f, 0.695f, 1.000f }, { -0.304f, 0.663f, 1.000f }, { -0.252f, 0.633f, 1.000f }, { -0.202f, 0.604f, 1.000f }, { -0.153f, 0.579f, 1.000f }, { -0.106f, 0.557f, 1.000f }, { -0.060f, 0.540f, 1.000f }, { 0.000f, 0.250f, 1.000f }, { 0.040f, 0.252f, 1.000f }, { 0.077f, 0.256f, 1.000f }, { 0.109f, 0.263f, 1.000f }, { 0.138f, 0.274f, 1.000f }, { 0.163f, 0.288f, 1.000f }, { 0.184f, 0.305f, 1.000f }, { 0.201f, 0.325f, 1.000f }, { 0.216f, 0.349f, 1.000f }, { 0.226f, 0.377f, 1.000f }, { 0.234f, 0.407f, 1.000f }, { 0.238f, 0.442f, 1.000f }, { 0.240f, 0.480f, 1.000f }, { 0.238f, 0.518f, 1.000f }, { 0.234f, 0.553f, 1.000f }, { 0.226f, 0.583f, 1.000f }, { 0.216f, 0.611f, 1.000f }, { 0.201f, 0.635f, 1.000f }, { 0.184f, 0.655f, 1.000f }, { 0.163f, 0.672f, 1.000f }, { 0.138f, 0.686f, 1.000f }, { 0.109f, 0.697f, 1.000f }, { 0.077f, 0.704f, 1.000f }, { 0.040f, 0.709f, 1.000f }, { 0.000f, 0.710f, 1.000f }, { 0.000f, 0.710f, 1.000f }, { -0.040f, 0.709f, 1.000f }, { -0.077f, 0.704f, 1.000f }, { -0.109f, 0.697f, 1.000f }, { -0.138f, 0.686f, 1.000f }, { -0.163f, 0.672f, 1.000f }, { -0.184f, 0.655f, 1.000f }, { -0.201f, 0.635f, 1.000f }, { -0.216f, 0.611f, 1.000f }, { -0.226f, 0.583f, 1.000f }, { -0.234f, 0.553f, 1.000f }, { -0.238f, 0.518f, 1.000f }, { -0.240f, 0.480f, 1.000f }, { -0.238f, 0.442f, 1.000f }, { -0.234f, 0.407f, 1.000f }, { -0.226f, 0.377f, 1.000f }, { -0.216f, 0.349f, 1.000f }, { -0.201f, 0.325f, 1.000f }, { -0.184f, 0.305f, 1.000f }, { -0.163f, 0.288f, 1.000f }, { -0.138f, 0.274f, 1.000f }, { -0.109f, 0.263f, 1.000f }, { -0.077f, 0.256f, 1.000f }, { -0.040f, 0.252f, 1.000f }, { 0.000f, 0.250f, 1.000f }, { 2.950f, -0.500f, 0.000f }, { 2.947f, -0.500f, -0.065f }, { 2.937f, -0.500f, -0.121f }, { 2.921f, -0.500f, -0.175f }, { 2.898f, -0.500f, -0.226f }, { 2.869f, -0.500f, -0.276f }, { 2.834f, -0.500f, -0.325f }, { 2.793f, -0.500f, -0.372f }, { 2.745f, -0.500f, -0.418f }, { 2.691f, -0.500f, -0.462f }, { 2.632f, -0.500f, -0.505f }, { 2.566f, -0.500f, -0.546f }, { 2.494f, -0.500f, -0.586f }, { 2.417f, -0.500f, -0.624f }, { 2.334f, -0.500f, -0.661f }, { 2.246f, -0.500f, -0.696f }, { 2.153f, -0.500f, -0.730f }, { 2.054f, -0.500f, -0.761f }, { 1.950f, -0.500f, -0.791f }, { 1.842f, -0.500f, -0.819f }, { 1.729f, -0.500f, -0.846f }, { 1.611f, -0.500f, -0.870f }, { 1.489f, -0.500f, -0.892f }, { 1.363f, -0.500f, -0.912f }, { 1.232f, -0.500f, -0.931f }, { 1.097f, -0.500f, -0.947f }, { 0.958f, -0.500f, -0.961f }, { 0.815f, -0.500f, -0.973f }, { 0.668f, -0.500f, -0.983f }, { 0.515f, -0.500f, -0.990f }, { 0.357f, -0.500f, -0.996f }, { 0.190f, -0.500f, -0.999f }, { 0.000f, -0.500f, -1.000f }, { -0.190f, -0.500f, -0.999f }, { -0.357f, -0.500f, -0.996f }, { -0.515f, -0.500f, -0.990f }, { -0.668f, -0.500f, -0.983f }, { -0.815f, -0.500f, -0.973f }, { -0.958f, -0.500f, -0.961f }, { -1.097f, -0.500f, -0.947f }, { -1.232f, -0.500f, -0.931f }, { -1.363f, -0.500f, -0.912f }, { -1.489f, -0.500f, -0.892f }, { -1.611f, -0.500f, -0.870f }, { -1.729f, -0.500f, -0.846f }, { -1.842f, -0.500f, -0.819f }, { -1.950f, -0.500f, -0.791f }, { -2.054f, -0.500f, -0.761f }, { -2.153f, -0.500f, -0.730f }, { -2.246f, -0.500f, -0.696f }, { -2.334f, -0.500f, -0.661f }, { -2.417f, -0.500f, -0.624f }, { -2.494f, -0.500f, -0.586f }, { -2.566f, -0.500f, -0.546f }, { -2.632f, -0.500f, -0.505f }, { -2.691f, -0.500f, -0.462f }, { -2.745f, -0.500f, -0.418f }, { -2.793f, -0.500f, -0.372f }, { -2.834f, -0.500f, -0.325f }, { -2.869f, -0.500f, -0.276f }, { -2.898f, -0.500f, -0.226f }, { -2.921f, -0.500f, -0.175f }, { -2.937f, -0.500f, -0.121f }, { -2.947f, -0.500f, -0.065f }, { -2.950f, -0.500f, 0.000f }, { 3.050f, -0.830f, 0.000f }, { 3.123f, -0.824f, 0.000f }, { 3.194f, -0.805f, 0.000f }, { 3.260f, -0.774f, 0.000f }, { 3.320f, -0.732f, 0.000f }, { 3.372f, -0.680f, 0.000f }, { 3.414f, -0.620f, 0.000f }, { 3.445f, -0.554f, 0.000f }, { 3.464f, -0.483f, 0.000f }, { 3.470f, -0.410f, 0.000f }, { 3.470f, 0.650f, 0.000f }, { 3.464f, 0.723f, 0.000f }, { 3.445f, 0.794f, 0.000f }, { 3.414f, 0.860f, 0.000f }, { 3.372f, 0.920f, 0.000f }, { 3.320f, 0.972f, 0.000f }, { 3.260f, 1.014f, 0.000f }, { 3.194f, 1.045f, 0.000f }, { 3.123f, 1.064f, 0.000f }, { 3.050f, 1.070f, 0.000f }, { 2.850f, 1.070f, 0.000f }, { 2.777f, 1.064f, 0.000f }, { 2.706f, 1.045f, 0.000f }, { 2.640f, 1.014f, 0.000f }, { 2.580f, 0.972f, 0.000f }, { 2.528f, 0.920f, 0.000f }, { 2.486f, 0.860f, 0.000f }, { 2.455f, 0.794f, 0.000f }, { 2.436f, 0.723f, 0.000f }, { 2.430f, 0.650f, 0.000f }, { 2.430f, -0.410f, 0.000f }, { 2.436f, -0.483f, 0.000f }, { 2.455f, -0.554f, 0.000f }, { 2.486f, -0.620f, 0.000f }, { 2.528f, -0.680f, 0.000f }, { 2.580f, -0.732f, 0.000f }, { 2.640f, -0.774f, 0.000f }, { 2.706f, -0.805f, 0.000f }, { 2.777f, -0.824f, 0.000f }, { 2.850f, -0.830f, 0.000f }, { -3.050f, -0.830f, 0.000f }, { -3.123f, -0.824f, 0.000f }, { -3.194f, -0.805f, 0.000f }, { -3.260f, -0.774f, 0.000f }, { -3.320f, -0.732f, 0.000f }, { -3.372f, -0.680f, 0.000f }, { -3.414f, -0.620f, 0.000f }, { -3.445f, -0.554f, 0.000f }, { -3.464f, -0.483f, 0.000f }, { -3.470f, -0.410f, 0.000f }, { -3.470f, 0.650f, 0.000f }, { -3.464f, 0.723f, 0.000f }, { -3.445f, 0.794f, 0.000f }, { -3.414f, 0.860f, 0.000f }, { -3.372f, 0.920f, 0.000f }, { -3.320f, 0.972f, 0.000f }, { -3.260f, 1.014f, 0.000f }, { -3.194f, 1.045f, 0.000f }, { -3.123f, 1.064f, 0.000f }, { -3.050f, 1.070f, 0.000f }, { -2.850f, 1.070f, 0.000f }, { -2.777f, 1.064f, 0.000f }, { -2.706f, 1.045f, 0.000f }, { -2.640f, 1.014f, 0.000f }, { -2.580f, 0.972f, 0.000f }, { -2.528f, 0.920f, 0.000f }, { -2.486f, 0.860f, 0.000f }, { -2.455f, 0.794f, 0.000f }, { -2.436f, 0.723f, 0.000f }, { -2.430f, 0.650f, 0.000f }, { -2.430f, -0.410f, 0.000f }, { -2.436f, -0.483f, 0.000f }, { -2.455f, -0.554f, 0.000f }, { -2.486f, -0.620f, 0.000f }, { -2.528f, -0.680f, 0.000f }, { -2.580f, -0.732f, 0.000f }, { -2.640f, -0.774f, 0.000f }, { -2.706f, -0.805f, 0.000f }, { -2.777f, -0.824f, 0.000f }, { -2.850f, -0.830f, 0.000f }, { -1.720f, -0.060f, 2.000f }, { -1.698f, -0.230f, 2.000f }, { -1.676f, -0.415f, 2.000f }, { -1.648f, -0.610f, 2.000f }, { -1.607f, -0.808f, 2.000f }, { -1.547f, -1.006f, 2.000f }, { -1.460f, -1.195f, 2.000f }, { -1.340f, -1.371f, 2.000f }, { -1.179f, -1.528f, 2.000f }, { -0.972f, -1.660f, 2.000f }, { -0.711f, -1.762f, 2.000f }, { -0.389f, -1.827f, 2.000f }, { 0.000f, -1.850f, 2.000f }, { 0.389f, -1.827f, 2.000f }, { 0.711f, -1.762f, 2.000f }, { 0.972f, -1.660f, 2.000f }, { 1.179f, -1.528f, 2.000f }, { 1.340f, -1.371f, 2.000f }, { 1.460f, -1.195f, 2.000f }, { 1.547f, -1.006f, 2.000f }, { 1.607f, -0.808f, 2.000f }, { 1.648f, -0.610f, 2.000f }, { 1.676f, -0.415f, 2.000f }, { 1.698f, -0.230f, 2.000f }, { 1.720f, -0.060f, 2.000f }, { -1.720f, -0.060f, 2.000f }, { -1.698f, -0.230f, 2.000f }, { -1.676f, -0.415f, 2.000f }, { -1.648f, -0.610f, 2.000f }, { -1.607f, -0.808f, 2.000f }, { -1.547f, -1.006f, 2.000f }, { -1.460f, -1.195f, 2.000f }, { -1.340f, -1.371f, 2.000f }, { -1.179f, -1.528f, 2.000f }, { -0.972f, -1.660f, 2.000f }, { -0.711f, -1.762f, 2.000f }, { -0.389f, -1.827f, 2.000f }, { 0.000f, -1.850f, 2.000f }, { 0.389f, -1.827f, 2.000f }, { 0.711f, -1.762f, 2.000f }, { 0.972f, -1.660f, 2.000f }, { 1.179f, -1.528f, 2.000f }, { 1.340f, -1.371f, 2.000f }, { 1.460f, -1.195f, 2.000f }, { 1.547f, -1.006f, 2.000f }, { 1.607f, -0.808f, 2.000f }, { 1.648f, -0.610f, 2.000f }, { 1.676f, -0.415f, 2.000f }, { 1.698f, -0.230f, 2.000f }, { 1.720f, -0.060f, 2.000f }, { -2.520f, -0.200f, 2.000f }, { -2.205f, -0.139f, 2.000f }, { -1.890f, -0.086f, 2.000f }, { -1.575f, -0.042f, 2.000f }, { -1.260f, -0.005f, 2.000f }, { -0.945f, 0.023f, 2.000f }, { -0.630f, 0.044f, 2.000f }, { -0.315f, 0.056f, 2.000f }, { 0.000f, 0.060f, 2.000f }, { 0.315f, 0.056f, 2.000f }, { 0.630f, 0.044f, 2.000f }, { 0.945f, 0.023f, 2.000f }, { 1.260f, -0.005f, 2.000f }, { 1.575f, -0.042f, 2.000f }, { 1.890f, -0.086f, 2.000f }, { 2.205f, -0.139f, 2.000f }, { 2.520f, -0.200f, 2.000f }, { -2.520f, -0.200f, 2.000f }, { -2.205f, -0.139f, 2.000f }, { -1.890f, -0.086f, 2.000f }, { -1.575f, -0.042f, 2.000f }, { -1.260f, -0.005f, 2.000f }, { -0.945f, 0.023f, 2.000f }, { -0.630f, 0.044f, 2.000f }, { -0.315f, 0.056f, 2.000f }, { 0.000f, 0.060f, 2.000f }, { 0.315f, 0.056f, 2.000f }, { 0.630f, 0.044f, 2.000f }, { 0.945f, 0.023f, 2.000f }, { 1.260f, -0.005f, 2.000f }, { 1.575f, -0.042f, 2.000f }, { 1.890f, -0.086f, 2.000f }, { 2.205f, -0.139f, 2.000f }, { 2.520f, -0.200f, 2.000f } }
#define STY_CLOTHES_LAYERS { { 0, 0, 1, 0, 0, 61, 0.170f }, { 0, 0, 1, 0, 61, 61, 0.170f }, { 0, 0, 1, 0, 122, 50, 0.170f }, { 1, 1, 0, -1, 172, 65, 0.270f }, { 1, 0, 0, -1, 237, 40, 0.170f }, { 1, 0, 0, -1, 277, 40, 0.170f }, { 2, 0, 1, -1, 317, 25, 0.170f }, { 2, 1, 0, -1, 342, 25, 0.190f }, { 2, 0, 1, -1, 367, 17, 0.170f }, { 2, 1, 0, -1, 384, 17, 0.190f } }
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
/* his show: how long the screen takes to fade round his eyes, they to come to the middle, and all to come back; and where its two switches stand, on the 360 glass from its middle */
#define STY_SHOW_FADE_MS 1100
#define STY_SHOW_MOVE_MS 2600
#define STY_SHOW_BACK_MS 800
#define STY_SWITCH_X 27.00f
#define STY_SWITCH_Y 146.00f
#define STY_SWITCH_TAP 30.00f
#define STY_SWITCH_LINE 2.00f
#define STY_SWITCH_CLEAR 2.00f
#define STY_SWITCH_ICON 1.18f
#define STY_TEXT_EDGE 0.840f   /* no letter further out than this, in radii: the rounded edge begins at .85 */
#define STY_TEXT_EVEN 0.220f
#define STY_TEXT_MORE 2
#define STY_DROPS_R 0.105f
#define STY_DROPS_X 0.720f
#define STY_DROPS_MOST 7
#define STY_DROPS_GAP_MS 160
#define STY_DROPS_FIRST_MS 450
#define STY_DROPS_PUSH 1.600f
#define STY_DROPS_INK 0.400f
#define STY_DROPS_LEAVE_MS 250
#define STY_SCROLL_ARROW_R 19
#define STY_SCROLL_ARROW_UP 12
#define STY_SCROLL_END_W 28
#define STY_SCROLL_END_H 2
#define STY_SCROLL_PAGE 0.75f
#define STY_CLEAR_GAP 3
#define STY_CLEAR_STEP 0.94
#define STY_CLEAR_LEAST 34
#define STY_CLEAR_TRIES 14
#define STY_SWAP_HOLD_MS 450
#define STY_SWAP_MOVE_PX 7
#define STY_SWAP_TAP_MS 460
#define STY_SWAP_THROUGH 3
#define STY_SWAP_DIM 0.8
#define STY_SWAP_DIM_SPEED 16
#define STY_SWAP_WIDE_SPEED 12
