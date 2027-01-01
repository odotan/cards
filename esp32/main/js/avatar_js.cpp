/* made by tools/js2cpp.mjs from shared/, js/circle-face.js, js/his-hand.js, js/clock-faces.js, js/avatar-parts.js, js/avatar-moves.js, js/avatar-body.js, js/avatar-draw.js, js/avatar-stage.js, js/avatar-round.js, js/circle-avatar.js: don't change it here, change the script. (acorn 8.18.0) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {
"#1C2840", "#C8D3EA", "Deep Blue, iPhone 17 Pro", "default_base_blue", "default_base_light_blue", "from", "SHARED_COLORS", "Create another avatar", "Somebody new", "Swipe for a new one", "Person", "Moves", "Random", "of", "Select", "He's on your screensaver now", "Style", "Size", "Height", "Build", "Length", "Apart", "Sleeves", "Color", "Trim", "style", "size", "height", "build", "len", "apart", "sleeve", "color", "trim", "small", "big", "short", "tall", "slim", "broad", "long", "close", "who", "hint", "person", "move", "random", "use", "used", "attrs", "ends", "title", "items", "words", "avatar", "screens", "SHARED_MENU", "name_y", "name_px", "beside_px", "beside", "gap", "style_y", "style_px", "arc_r", "arc_y", "shade", "words_y", "words_h", "words_px", "side_x", "side", "dot", "hold_ms", "hold_low", "random_r", "random_px", "random_w", "side_peek", "beside_side", "use_off", "use_px", "used_s", "used_px", "used_w", "whole_s", "row_s", "r", "peek", "y", "low", "brow", "lash", "eye", "mouth", "nose", "y_lash", "in_x", "out_x", "arch", "out_y", "w", "lift", "tilt_in", "tilt_out", "shut_y", "at", "open", "turn", "line", "y_nose", "bend", "open_up", "bl", "br", "mw", "mc", "mo", "look", "line_min", "pr", "wave", "px", "py", "mx", "tilt", "hear", "work", "good", "care", "calm", "huh", "faces", "every_ms", "for_ms", "ease", "h", "low_h", "eye_px", "room", "face_w", "pad", "word_px", "ring", "ring_rest", "speed", "edge_gap", "eye_y", "top_gap", "edge", "pupil", "tops", "bottoms", "rest", "asleep", "on_light", "moods", "self", "follow", "title_gap", "bar", "open_y", "side_y", "middle_y", "reach", "line_end", "clear_from", "blink_down_ms", "blink_up_ms", "sleep_ms", "wake_ms", "tie", "headphones", "hat", "hair", "ears", "step", "high", "grip", "both", "fill", "pair", "page", "ink", "part", "kind", "form", "tone", "pts", "whole", "one", "beside_hat", "under_hat", "half", "parts", "contact", "band", "tie_high", "tie_free", "neck", "out", "layers", "shut", "point", "folds", "track", "ms", "eyes_y", "eyes_px", "eyes_room", "rows", "wheel", "dial", "left", "right", "wide", "up", "off", "much", "x", "sign", "sign_gap", "stand", "dots_y", "stays_s", "fades_s", "veil", "go", "end", "pace", "secs", "circles", "shades", "step_deg", "first", "mark", "pen", "colon", "title_y", "title_px", "saver", "clocks", "avatars", "hands", "page_wheel", "front", "face", "eyelids", "clothes", "hand", "meter", "live", "SHARED_STYLES", "t", "e", "forEach", "beginPath", "moveTo", "arc", "save", "round", "lineJoin", "lineCap", "lineWidth", "fillStyle", "strokeStyle", "closePath", "stroke", "restore", "tm", "push", "unshift", "lineTo", "CLOCK_SMALL", "time", "eyes", "lid", "lidR", "clip", "globalAlpha", "fillRect", "butt", "lk", "quadraticCurveTo", "nk", "font", "measureText", "width", "roundRect", "textAlign", "middle", "textBaseline", "fillText", "0px", "letterSpacing", "center", "includes", "map", "concat", "reverse", "on", "filter", "slice", "draw", "smile", "seat", "place", "wears", "dress", "dressed", "down", "CL", "barFits", "meterHigh", "mood", "top", "bottom", "MOODS", "BAR", "has", "smallWide", "REST", "sleepy", "CIRCLE_FACE", "U", "bezierCurveTo", "pointing", "HIS_HAND", "translate", "rotate", "scale", "#1C2841", "#C8D3EB", "#7A859D", "CLOCK_DIGITS", "seconds", "glide", "him", "M", "H", "T", "fly", "Y", "n", "v", "was", "X", "sx", "air", "lean", "nod", "hour", "minute", "second", "paint", "CLOCK_FACE", "s", "c", "body", "find", "id", "styles", "indexOf", "pal", "Man", "Round", "Windblown", "Rings", "brows", "Soft", "Button", "Smile", "beard", "None", "glasses", "phones", "Big round", "wear", "#D9483B", "shirt", "T-shirt", "#F4F6FB", "Bow tie", "pants", "Jeans", "#3D63B8", "shoes", "Sneakers", "marks", "#E86FA0", "hold", "Plain", "Woman", "Oval", "Ponytail", "Lashes", "Arched", "late", "Bob", "Long", "Long waves", "High bun", "Pigtails", "Braids", "Space buns", "Curls", "Afro", "Side part", "Dreadlocks", "Top knot", "Side tail", "Half up", "Long with bangs", "Short waves", "Short", "Buzz cut", "Quiff", "Spikes", "Mohawk", "Bowl", "Bald", "Mullet", "Shaved sides", "Cornrows", "Straight", "Pointed", "Almond", "Big", "Cat", "Grin", "Laugh", "Smirk", "Side line", "Triangle", "Dress", "Jacket", "Shorts", "Heels", "Boots", "Cartoon", "", "flatMap", "A", "#F9DCC4", "#F3C9A5", "#E8B088", "#D9966B", "#C17F55", "#A06540", "#7E4B2E", "#5C3522", "#3F2419", "#A9BBDD", "#8FB8DE", "#9CCB9A", "#C7A6E0", "#F2A7B8", "#17130F", "#3B2417", "#5E3A21", "#8A5A2F", "#B98242", "#E2B866", "#F3DFA6", "#B5482A", "#D9693B", "#8C8F98", "#DCDFE6", "#7C5CD6", "#2F8FD8", "#2FA58A", "#3E2A1C", "#6B4423", "#A8752E", "#5B7F3A", "#2F9E77", "#3A86D1", "#7FB4E6", "#7A5CC9", "#7C8794", "#C2415B", "#E0A21B", "#E0607E", "#F08FA6", "#8E2F3F", "#B5563C", "#30343D", "#8C939F", "#4FA3E0", "#5E8C4A", "#A9C25D", "#F2C53D", "#EE8A3C", "#F5B5C8", "#C2A6EA", "#D9B98A", "skin", "lips", "Mittens", "White gloves", "Boxing gloves", "Robot", "Hooks", "Body", "all", "Skin", "name", "view", "colorName", "Face", "head", "Square", "Wide", "Full", "Hair", "Eyes", "Sleepy", "Dots", "Smiling", "Stars", "Wink", "Hearts", "Swirls", "Buttons", "Angry", "Eyebrows", "Bushy", "Thin", "Cross", "Worried", "One brow", "Nose", "Big and round", "Hook", "Turned up", "Clown", "Mouth", "Full lips", "Small", "Tongue out", "Surprised", "Sad", "Gap tooth", "Whistle", "Wavy", "Big teeth", "Fangs", "Beard", "Stubble", "Mustache", "Handlebar", "Goatee", "Full beard", "Long beard", "Sideburns", "Chin strap", "Soul patch", "Cheeks", "Blush", "Freckles", "Beauty spot", "War paint", "Plaster", "Whiskers", "Tear", "Ears", "Earrings", "Hoops", "Glasses", "Sunglasses", "Cat eye", "Half moon", "Monocle", "Visor", "Ski goggles", "Eye patch", "Headphones", "Ear buds", "With a wire", "With a mic", "Cat ears", "Hat", "Baseball cap", "Cap backwards", "Knitted", "Top hat", "Fedora", "Cowboy", "Straw hat", "Bucket hat", "Beret", "Crown", "Party hat", "Wizard", "Headband", "Hard hat", "Chef", "Captain", "Bunny ears", "Flowers", "Propeller", "Halo", "Winter hat", "Horns", "Helmet", "Shirt", "chest", "Long sleeves", "Buttoned", "Hoodie", "Tank top", "Stripes", "Karate suit", "Sweater", "Jersey", "Overalls", "Heart", "Star", "Vest", "Checked", "Rainbow", "Neck", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Pearls", "Hands", "Open", "Fists", "Thumbs up", "Peace", "Paws", "Claws", "Pants", "legs", "Joggers", "Flared", "Tights", "Skirt", "Long skirt", "Striped side", "Cargo", "Ripped", "Kilt", "Tutu", "Shoes", "feet", "High tops", "Tall boots", "Dress shoes", "Sandals", "Roller skates", "Slippers", "Barefoot", "Cowboy boots", "Flippers", "Ballet shoes", "Bunny slippers", "Holding", "Balloon", "Microphone", "Flower", "Marble", "Magic wand", "Flag", "Umbrella", "Ice cream", "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789", "join", "AVATAR_DRAW", "other", "PARTS", "COLORS", "ATTR", "ENDS", "sliders", "palette", "auto", "MAN", "WOMAN", "copy", "change", "dice", "code", "read", "AVATAR_PARTS", "b", "L", "R", "l", "k", "o", "lin", "number", "Dance ", "Dance", "group", "keys", "loop", "z", "p", "idle", "Stand", "Easy", "Wave", "bow", "Bow", "clap", "Clap", "sit", "Sit down", "stay", "cross", "Sit cross-legged", "lie", "Lie down", "sleep", "Sleep", "faint", "Fall over", "limp", "jump", "Jump", "star", "Star jumps", "back", "Backflip", "Front flip", "Cartwheel", "Handstand", "tramp", "Trampoline", "Push-ups", "spin", "Spin around", "Turn", "pirouette", "Pirouette", "kungfu", "Kung fu", "Fight", "karate", "Karate", "box", "Shadow boxing", "disco", "Disco", "prance", "Prance", "twist", "The twist", "robot", "moonwalk", "Moonwalk", "cancan", "High kicks", "hips", "Hip swing", "run", "Run", "break", "Breakdance", "kick", "Roundhouse kick", "Flying kick", "blocks", "Blocks and strikes", "sideflip", "Side flip", "rope", "Skip rope", "splits", "Jump into the splits", "tree", "Yoga tree", "kneel", "Kneel", "cheer", "Cheer", "laugh", "slip", "Slip and fall", "Headbanging", "guitar", "Air guitar", "arms", "Arm wave", "salsa", "Salsa", "worm", "The worm", "windmill", "Windmill", "STAND", "list", "get", "dance", "flip", "AVATAR_MOVES", "woman", "leg", "torso", "arm", "shoulder", "hip", "ankle", "thick", "limb", "q", "P", "over", "av", "D", "held", "fade", "strings", "hem", "ghost", "next", "wild", "limpFor", "hide", "bones", "hang", "set", "play", "hangs", "u", "some", "f", "way", "drag", "stiff", "old", "waist", "i", "grab", "pull", "drop", "lap", "function", "then", "goal", "q0", "show", "frames", "HIP", "CHEST", "HEAD", "SL", "SR", "EL", "ER", "HL", "HR", "PL", "PR", "KL", "KR", "FL", "FR", "NOSE", "make", "twin", "still", "sizes", "total", "add", "sub", "unit", "mid", "mix", "cl", "soft", "I", "AVATAR_BODY", "ellipse", "a", "K", "put", "see", "pt", "away", "locks", "bob", "lock", "curl", "mullet", "tail", "waves", "pig", "braid", "dread", "scarf", "cape", "wire", "#", "toString", "padStart", "0", "#8FA0C4", "#141C30", "fat", "afro", "buns", "curls", "spikes", "mohawk", "none", "thin", "sides", "plain", "crop", "tufts", "quiff", "#0B101C", "#D9738A", "#5A1420", "#E4677C", "#E9C25A", "rgba(200,211,234,.28)", "rgba(244,246,251,.5)", "#F2D6C8", "#4A1522", "#E9C9A2", "blink", "length", "reduce", "sort", "F", "C", "pop", "bare", "heel", "shaft", "wheels", "sole", "dark", "strap", "lace", "bunny", "fluff", "flare", "cuff", "stripe", "pocket", "rip", "check", "thumbs", "#C76A7F", "bib", "vest", "loose", "rainbow", "checks", "dots", "stripes", "knit", "jacket", "jersey", "slides", "tank", "hood", "gi", "buttons", "collar", "heart", "#B98A22", "#D9A15E", "S", "B", "by", "parted", "bowl", "full", "camera", "tint", "lum", "DARK", "LIGHT", "PALE", "alone", "start", "alive", "AVATAR_LIFE", "AVATAR_HAS", "HOUR_NEAR", "clock", "ride", "stop", "since", "FACE", "seen", "clearRect", "glass", "AVATAR_STAGE", "findIndex", "600 ", "px ", "now", "row", "axis", "trail", "v0", "c0", "shift", "to", "side_r", "ArrowLeft", "ArrowRight", "ArrowDown", " ", "vibrate", "ready", "rgba(10,16,30,", ")", "rgba(0,0,0,", "rgba(200,211,234,.72)", "rgba(90,95,106,.86)", "rgba(200,211,234,.82)", "rgba(28,40,64,.3)", "Developer", "Inter, -apple-system, system-ui, sans-serif", " \302\267 ", "attr", "MOVES", "anyone", "press", "aim", "key", "AVATAR_SCREEN", "jonemo.avatar", "getItem", "setItem", "circle", "cx", "cy", "no_eyes", "balls", "tick", "leave", "BOUNCE", "bounce_see", "bounce_seen", "bounce_go", "bounce_on", "bounce_step", "bounce_off", "bounce_u", "bounce_v", "bounce_since", "bounce_x", "bounce_y", "bounce_a", "bounce_k", "bounce_mid", "outline", "fresh", "done", "toward", "bumped", "getTransform", "room_x", "room_y", "room_k", "stage", "made", "probe", "CIRCLE_AVATAR"
};
JS_OUT static const Str *W[1072];
JS_OUT static const Str *KT_[2058]; JS_OUT static const Str **KT[369];
static const uint16_t KI[] = { 3, 3, 4, 5, 9, 25, 26, 27, 28, 29, 30, 31, 32, 33, 6, 26, 27, 28, 29, 30, 31, 10, 42, 43, 44, 45, 46, 13, 47, 48, 49, 50, 3, 51, 52, 53, 1, 54, 1, 55, 32, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 71, 50, 72, 73, 74, 46, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 5, 87, 88, 34, 89, 90, 3, 91, 92, 93, 3, 94, 95, 93, 11, 89, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 6, 106, 29, 107, 87, 108, 109, 2, 89, 87, 5, 89, 110, 111, 101, 112, 5, 113, 114, 115, 116, 117, 2, 87, 118, 2, 109, 119, 6, 113, 114, 120, 115, 116, 121, 7, 122, 123, 113, 114, 115, 116, 124, 7, 123, 120, 113, 114, 115, 116, 117, 7, 113, 114, 125, 120, 123, 115, 116, 4, 113, 114, 115, 116, 8, 113, 114, 122, 120, 115, 116, 117, 124, 6, 126, 127, 128, 129, 130, 131, 2, 115, 116, 4, 132, 133, 134, 135, 15, 89, 136, 137, 138, 139, 140, 141, 61, 142, 109, 143, 144, 145, 73, 146, 23, 138, 147, 148, 139, 30, 149, 150, 118, 151, 152, 91, 92, 95, 94, 153, 154, 34, 155, 156, 157, 158, 159, 160, 11, 161, 162, 163, 164, 109, 165, 166, 167, 168, 169, 170, 7, 5, 176, 91, 92, 174, 172, 173, 7, 174, 91, 92, 93, 177, 178, 102, 4, 94, 179, 95, 93, 4, 172, 175, 173, 174, 6, 184, 185, 186, 187, 149, 188, 5, 184, 185, 186, 187, 188, 6, 184, 185, 186, 187, 101, 188, 14, 194, 195, 122, 149, 139, 193, 196, 174, 197, 198, 173, 199, 200, 201, 6, 107, 202, 203, 204, 109, 26, 10, 101, 136, 205, 61, 142, 206, 89, 207, 208, 209, 10, 210, 211, 212, 213, 214, 215, 122, 216, 217, 34, 4, 90, 71, 37, 218, 7, 219, 176, 122, 183, 89, 220, 221, 14, 222, 57, 58, 223, 224, 225, 226, 72, 217, 227, 228, 5, 229, 230, 3, 222, 231, 232, 3, 60, 90, 139, 7, 222, 211, 226, 177, 233, 234, 235, 2, 26, 224, 5, 177, 236, 61, 237, 72, 10, 238, 239, 240, 241, 242, 243, 194, 244, 245, 34, 8, 54, 71, 246, 247, 248, 249, 250, 251, 2, 254, 89, 4, 122, 101, 254, 215, 3, 183, 193, 182, 3, 106, 253, 206, 4, 91, 92, 95, 94, 32, 217, 303, 94, 304, 305, 306, 307, 243, 308, 309, 216, 310, 200, 311, 160, 312, 250, 313, 157, 135, 314, 315, 316, 317, 318, 319, 34, 320, 321, 322, 158, 159, 3, 303, 326, 26, 8, 219, 89, 87, 71, 324, 202, 203, 109, 4, 122, 123, 116, 115, 7, 219, 89, 87, 347, 344, 348, 315, 7, 219, 89, 87, 71, 324, 202, 203, 9, 122, 123, 349, 350, 113, 114, 115, 116, 117, 6, 340, 341, 346, 342, 216, 106, 3, 343, 345, 344, 2, 338, 339, 2, 176, 354, 1, 357, 1, 253, 19, 358, 246, 174, 275, 368, 95, 94, 372, 175, 374, 375, 173, 379, 199, 383, 386, 388, 390, 243, 1, 356, 3, 356, 357, 26, 5, 496, 174, 275, 497, 377, 5, 498, 499, 500, 501, 502, 7, 360, 506, 507, 363, 508, 49, 361, 5, 360, 506, 507, 49, 361, 6, 360, 506, 507, 363, 49, 361, 7, 360, 506, 397, 507, 363, 49, 361, 21, 674, 675, 676, 677, 184, 13, 678, 679, 680, 249, 33, 681, 682, 683, 684, 46, 685, 686, 687, 32, 25, 12, 136, 219, 356, 689, 101, 343, 690, 691, 692, 87, 693, 117, 4, 216, 690, 691, 136, 5, 360, 506, 699, 700, 701, 21, 136, 219, 702, 690, 691, 692, 87, 689, 356, 101, 343, 89, 703, 694, 346, 693, 254, 117, 216, 348, 695, 2, 690, 691, 4, 136, 690, 691, 343, 3, 219, 356, 343, 6, 136, 219, 356, 690, 691, 343, 3, 136, 219, 356, 1, 701, 4, 691, 356, 343, 117, 3, 691, 356, 343, 7, 689, 136, 702, 690, 691, 343, 254, 3, 690, 691, 117, 4, 690, 691, 136, 117, 6, 136, 689, 702, 690, 691, 89, 8, 136, 689, 702, 692, 87, 690, 691, 89, 9, 136, 689, 702, 692, 87, 690, 691, 89, 343, 1, 714, 6, 136, 689, 702, 690, 691, 693, 6, 136, 692, 87, 693, 690, 691, 8, 136, 689, 692, 87, 693, 690, 691, 254, 7, 136, 692, 87, 693, 690, 691, 254, 6, 136, 89, 703, 690, 691, 343, 5, 136, 689, 89, 690, 691, 2, 692, 136, 4, 690, 691, 692, 87, 5, 690, 691, 692, 87, 343, 3, 254, 117, 690, 6, 136, 689, 89, 254, 690, 691, 8, 136, 702, 692, 87, 89, 254, 690, 691, 3, 254, 690, 691, 5, 254, 690, 691, 117, 689, 5, 690, 691, 254, 689, 356, 6, 690, 691, 254, 689, 356, 136, 1, 723, 6, 136, 689, 702, 690, 691, 343, 3, 136, 348, 117, 5, 136, 692, 87, 348, 117, 3, 136, 690, 691, 2, 136, 689, 4, 136, 690, 691, 348, 7, 136, 690, 691, 692, 87, 348, 117, 5, 136, 690, 691, 692, 87, 6, 136, 690, 691, 692, 87, 348, 9, 136, 689, 690, 691, 692, 87, 343, 348, 695, 1, 89, 6, 136, 89, 703, 348, 695, 689, 2, 89, 703, 5, 89, 703, 136, 690, 691, 1, 703, 5, 136, 89, 703, 348, 695, 7, 216, 136, 690, 691, 692, 87, 695, 1, 346, 3, 346, 87, 356, 2, 346, 694, 3, 346, 694, 692, 1, 694, 5, 216, 136, 690, 691, 694, 2, 356, 692, 2, 692, 87, 3, 692, 87, 694, 2, 694, 692, 4, 136, 689, 690, 691, 2, 136, 348, 3, 136, 348, 695, 4, 136, 703, 690, 691, 5, 136, 689, 703, 690, 691, 7, 216, 136, 703, 89, 690, 691, 343, 8, 216, 136, 703, 89, 690, 691, 343, 254, 5, 136, 101, 690, 691, 689, 4, 690, 691, 89, 695, 4, 690, 691, 89, 136, 7, 136, 87, 690, 691, 693, 692, 695, 6, 136, 692, 87, 690, 691, 693, 6, 136, 89, 690, 691, 87, 693, 4, 136, 692, 87, 693, 5, 690, 691, 101, 89, 117, 4, 690, 691, 101, 89, 5, 691, 690, 101, 89, 117, 4, 691, 690, 101, 89, 7, 136, 692, 87, 690, 691, 693, 356, 7, 136, 89, 348, 692, 87, 690, 691, 9, 136, 89, 348, 692, 87, 690, 691, 689, 117, 5, 690, 691, 689, 343, 254, 4, 136, 692, 87, 89, 3, 689, 343, 254, 4, 690, 691, 101, 117, 3, 690, 691, 101, 8, 136, 692, 87, 690, 691, 356, 343, 117, 7, 136, 692, 87, 690, 691, 356, 343, 2, 691, 690, 5, 136, 689, 691, 690, 117, 4, 136, 689, 691, 690, 4, 136, 89, 692, 87, 6, 136, 89, 692, 87, 690, 101, 7, 136, 89, 692, 87, 691, 101, 117, 6, 136, 89, 219, 356, 692, 87, 8, 219, 691, 690, 356, 136, 692, 87, 117, 6, 219, 691, 690, 136, 692, 87, 7, 219, 691, 690, 356, 136, 692, 87, 4, 136, 87, 690, 691, 9, 136, 348, 692, 87, 690, 691, 356, 343, 117, 9, 136, 101, 89, 219, 690, 691, 692, 87, 693, 6, 136, 690, 691, 692, 87, 693, 2, 101, 343, 4, 690, 691, 356, 343, 6, 89, 689, 690, 691, 343, 136, 3, 346, 692, 87, 5, 346, 692, 87, 690, 691, 5, 346, 89, 690, 691, 695, 4, 346, 89, 690, 691, 5, 346, 89, 691, 690, 692, 6, 136, 87, 689, 690, 691, 117, 7, 219, 356, 136, 690, 691, 692, 87, 6, 219, 136, 690, 691, 692, 87, 7, 89, 689, 136, 692, 87, 690, 691, 7, 216, 136, 703, 702, 690, 691, 695, 6, 216, 694, 136, 690, 691, 695, 6, 136, 692, 87, 690, 691, 101, 6, 136, 87, 692, 691, 690, 101, 5, 136, 689, 690, 691, 693, 3, 692, 87, 89, 8, 136, 694, 89, 689, 690, 691, 692, 87, 3, 89, 692, 87, 4, 89, 692, 87, 693, 5, 89, 694, 692, 87, 695, 7, 136, 689, 694, 89, 690, 691, 693, 7, 89, 690, 691, 689, 692, 87, 343, 2, 136, 89, 5, 136, 89, 101, 692, 87, 7, 136, 89, 692, 87, 690, 691, 695, 9, 136, 89, 692, 87, 356, 690, 691, 117, 695, 7, 136, 89, 692, 87, 356, 690, 691, 2, 346, 89, 7, 346, 89, 689, 692, 87, 690, 691, 8, 346, 89, 689, 136, 692, 87, 690, 691, 9, 346, 89, 136, 348, 692, 87, 690, 691, 695, 10, 346, 89, 136, 348, 689, 692, 87, 690, 691, 117, 1, 689, 5, 136, 348, 695, 694, 346, 9, 136, 694, 346, 348, 695, 690, 691, 692, 87, 5, 136, 694, 346, 690, 691, 2, 694, 346, 7, 136, 692, 87, 690, 691, 348, 117, 5, 136, 692, 87, 690, 691, 6, 136, 689, 692, 87, 690, 691, 8, 136, 692, 87, 693, 690, 691, 254, 356, 7, 136, 692, 87, 89, 689, 690, 691, 8, 136, 692, 87, 89, 691, 690, 117, 343, 7, 136, 692, 87, 89, 691, 690, 343, 5, 136, 690, 691, 348, 117, 4, 136, 690, 691, 117, 5, 689, 690, 691, 117, 254, 6, 689, 136, 690, 691, 117, 254, 6, 689, 690, 691, 117, 254, 343, 7, 346, 89, 689, 87, 692, 691, 690, 8, 346, 89, 703, 87, 692, 690, 691, 117, 10, 346, 89, 703, 136, 87, 692, 690, 691, 117, 348, 9, 346, 89, 703, 136, 87, 692, 690, 691, 117, 5, 136, 689, 343, 690, 691, 6, 136, 689, 343, 690, 691, 254, 5, 136, 689, 691, 101, 117, 4, 136, 689, 691, 101, 7, 136, 689, 691, 101, 117, 254, 343, 3, 690, 691, 219, 4, 690, 691, 356, 136, 3, 690, 691, 136, 8, 219, 356, 101, 136, 690, 691, 692, 87, 3, 89, 136, 216, 6, 703, 689, 690, 691, 343, 346, 7, 703, 689, 136, 690, 691, 343, 346, 8, 703, 689, 136, 690, 691, 692, 87, 346, 7, 703, 689, 690, 691, 692, 87, 346, 6, 703, 689, 136, 690, 691, 346, 5, 703, 689, 690, 691, 346, 6, 136, 689, 89, 346, 690, 691, 5, 703, 136, 216, 695, 343, 8, 136, 689, 89, 703, 690, 691, 692, 87, 5, 89, 692, 87, 690, 691, 9, 136, 689, 89, 703, 690, 691, 692, 87, 693, 5, 796, 797, 798, 799, 800, 13, 802, 39, 803, 804, 510, 805, 199, 806, 807, 808, 193, 809, 810, 3, 811, 812, 813, 2, 254, 117, 21, 814, 815, 811, 344, 45, 253, 145, 723, 816, 345, 817, 246, 818, 819, 213, 820, 821, 822, 823, 728, 824, 2, 818, 819, 3, 87, 830, 832, 4, 87, 830, 832, 357, 4, 510, 606, 249, 807, 2, 838, 703, 16, 849, 850, 851, 852, 853, 854, 855, 856, 857, 858, 859, 860, 861, 862, 863, 864, 20, 865, 866, 867, 306, 106, 868, 869, 848, 200, 870, 871, 72, 872, 29, 873, 874, 875, 876, 715, 877, 12, 880, 87, 830, 832, 357, 881, 882, 883, 884, 215, 815, 885, 4, 219, 89, 880, 689, 3, 835, 833, 118, 1, 118, 3, 118, 833, 245, 2, 118, 245, 2, 118, 833, 9, 300, 106, 343, 176, 834, 101, 184, 118, 245, 10, 300, 106, 343, 176, 834, 101, 184, 118, 835, 833, 9, 300, 106, 343, 176, 834, 216, 101, 184, 118, 5, 837, 215, 177, 40, 184, 8, 369, 424, 396, 526, 527, 528, 529, 530, 9, 932, 815, 933, 193, 496, 143, 832, 245, 71, 3, 972, 219, 89, 7, 365, 393, 399, 511, 512, 425, 513, 8, 914, 90, 177, 975, 71, 976, 315, 977, 3, 109, 905, 916, 3, 109, 905, 915, 3, 109, 905, 912, 2, 109, 905, 3, 109, 905, 917, 3, 109, 905, 909, 3, 109, 905, 908, 3, 109, 905, 906, 2, 109, 910, 3, 109, 905, 886, 3, 109, 905, 907, 4, 109, 905, 912, 907, 4, 109, 905, 915, 886, 4, 109, 905, 907, 886, 4, 109, 905, 917, 913, 3, 109, 905, 210, 28, 366, 414, 415, 407, 416, 417, 405, 406, 418, 419, 398, 399, 400, 394, 401, 402, 403, 408, 404, 420, 409, 421, 410, 411, 422, 423, 412, 413, 24, 373, 582, 583, 584, 585, 586, 587, 588, 589, 590, 591, 592, 593, 594, 595, 596, 597, 598, 599, 600, 601, 602, 603, 604, 2, 31, 90, 4, 31, 90, 967, 968, 4, 31, 90, 961, 905, 4, 31, 90, 965, 905, 3, 31, 90, 964, 3, 31, 90, 959, 3, 31, 90, 308, 5, 31, 90, 966, 905, 955, 4, 31, 90, 960, 905, 4, 31, 90, 962, 905, 3, 31, 90, 953, 3, 31, 90, 958, 3, 31, 90, 220, 4, 31, 90, 961, 954, 5, 31, 90, 957, 968, 967, 3, 31, 90, 956, 18, 380, 607, 608, 435, 609, 610, 611, 434, 612, 613, 614, 615, 517, 616, 617, 618, 619, 620, 2, 939, 942, 3, 939, 942, 937, 3, 939, 940, 937, 3, 38, 939, 940, 2, 38, 936, 4, 935, 941, 939, 940, 4, 937, 938, 942, 939, 2, 905, 944, 1, 935, 4, 38, 937, 939, 940, 2, 38, 40, 2, 38, 941, 2, 905, 943, 14, 387, 650, 438, 651, 652, 437, 653, 654, 655, 656, 657, 658, 659, 660, 14, 384, 638, 512, 639, 436, 640, 641, 642, 643, 644, 645, 646, 647, 619, 6, 439, 630, 632, 633, 603, 369, 10, 303, 829, 978, 979, 980, 310, 673, 981, 982, 983, 1, 176, 2, 814, 824, 2, 118, 928, 2, 122, 123, 4, 176, 290, 984, 337, 3, 176, 290, 337, 2, 45, 844, 2, 985, 986, 2, 174, 386, 8, 246, 335, 336, 193, 351, 352, 353, 42, 5, 176, 882, 354, 940, 228, 1, 45, 10, 703, 1002, 253, 1003, 5, 1004, 1005, 1006, 1007, 816, 2, 101, 973, 2, 833, 1009, 4, 184, 973, 974, 215, 2, 880, 253, 4, 880, 219, 89, 101, 4, 360, 506, 507, 49, 2, 42, 358, 7, 54, 106, 316, 53, 118, 48, 47, 2, 45, 216, 8, 297, 51, 1040, 1041, 354, 839, 1042, 1043, 10, 883, 995, 227, 300, 176, 992, 830, 344, 993, 354, 2, 300, 217, 14, 54, 42, 194, 990, 335, 336, 193, 351, 352, 353, 994, 997, 935, 991, 4, 1042, 354, 1043, 940, 2, 54, 1068, 6, 55, 1068, 1069, 686, 319, 1070 };
JS_OUT static uint8_t C[2376];
JS_OUT static V G[250];
#define PT_404 G[0]
#define cl_405 G[1]
#define smooth_406 G[2]
#define draw_407 G[3]
#define DARK_453 G[4]
#define LIGHT_454 G[5]
#define HALF_455 G[6]
#define PT_456 G[7]
#define cl_458 G[8]
#define mix_459 G[9]
#define ease_460 G[10]
#define px_461 G[11]
#define py_462 G[12]
#define DIGITS_463 G[13]
#define digit_464 G[14]
#define number_465 G[15]
#define disc_466 G[16]
#define bar_467 G[17]
#define ring_468 G[18]
#define part_469 G[19]
#define ball_472 G[20]
#define seconds_473 G[21]
#define COLORS_783 G[22]
#define GLOVES_784 G[23]
#define STYLE_785 G[24]
#define COLOR_786 G[25]
#define TRIM_787 G[26]
#define PARTS_788 G[27]
#define ATTR_789 G[28]
#define ENDS_790 G[29]
#define part_791 G[30]
#define of_792 G[31]
#define sliders_793 G[32]
#define palette_794 G[33]
#define col_795 G[34]
#define set_796 G[35]
#define MAN_797 G[36]
#define WOMAN_798 G[37]
#define copy_799 G[38]
#define change_800 G[39]
#define dice_801 G[40]
#define random_802 G[41]
#define ABC_803 G[42]
#define list_804 G[43]
#define fields_805 G[44]
#define isSlider_806 G[45]
#define code_807 G[46]
#define read_808 G[47]
#define hand_809 G[48]
#define STAND_914 G[49]
#define q_915 G[50]
#define M_916 G[51]
#define flip_917 G[52]
#define move_918 G[53]
#define both_919 G[54]
#define GUARD_920 G[55]
#define UP_921 G[56]
#define FISTS_922 G[57]
#define LIE_923 G[58]
#define DOWN_924 G[59]
#define LAND_925 G[60]
#define TUCK_926 G[61]
#define WHEEL_927 G[62]
#define HAND_928 G[63]
#define TOE_929 G[64]
#define HORSE_930 G[65]
#define FRONT_931 G[66]
#define RB_932 G[67]
#define G1_933 G[68]
#define CRAB_934 G[69]
#define HEADS_935 G[70]
#define W2_936 G[71]
#define GTR_937 G[72]
#define FLAT_938 G[73]
#define BACK_939 G[74]
#define made_940 G[75]
#define dance_941 G[76]
#define UPS_942 G[77]
#define cl_1057 G[78]
#define mix_1058 G[79]
#define soft_1059 G[80]
#define add_1060 G[81]
#define sub_1061 G[82]
#define dot_1062 G[83]
#define len_1063 G[84]
#define unit_1064 G[85]
#define cross_1065 G[86]
#define mid_1066 G[87]
#define HIP_1067 G[88]
#define CHEST_1068 G[89]
#define HEAD_1069 G[90]
#define SL_1070 G[91]
#define SR_1071 G[92]
#define EL_1072 G[93]
#define ER_1073 G[94]
#define HL_1074 G[95]
#define HR_1075 G[96]
#define PL_1076 G[97]
#define PR_1077 G[98]
#define KL_1078 G[99]
#define KR_1079 G[100]
#define FL_1080 G[101]
#define FR_1081 G[102]
#define NOSE_1082 G[103]
#define sizes_1083 G[104]
#define total_1084 G[105]
#define bend_1085 G[106]
#define place_1086 G[107]
#define rest_1087 G[108]
#define heart_1088 G[109]
#define between_1089 G[110]
#define at_1090 G[111]
#define BONES_1091 G[112]
#define APART_1092 G[113]
#define FIRM_1093 G[114]
#define make_1094 G[115]
#define pull_1095 G[116]
#define tick_1096 G[117]
#define frames_1097 G[118]
#define out_1098 G[119]
#define settle_1099 G[120]
#define put_1100 G[121]
#define copy_1101 G[122]
#define ROOT_1102 G[123]
#define WAY_1103 G[124]
#define IDEAL_1104 G[125]
#define WAS_1105 G[126]
#define SPOT_1106 G[127]
#define speeds_1107 G[128]
#define balloon_1108 G[129]
#define string_1109 G[130]
#define skirt_1110 G[131]
#define hangs_1111 G[132]
#define twin_1112 G[133]
#define still_1113 G[134]
#define P_1641 G[135]
#define Y_1642 G[136]
#define I_1643 G[137]
#define add_1644 G[138]
#define sub_1645 G[139]
#define dot_1646 G[140]
#define unit_1647 G[141]
#define len_1648 G[142]
#define mid_1649 G[143]
#define mix_1650 G[144]
#define cl_1651 G[145]
#define HOUSE_1654 G[146]
#define DARK_1655 G[147]
#define LIGHT_1656 G[148]
#define PALE_1657 G[149]
#define rgb_1658 G[150]
#define tint_1659 G[151]
#define lum_1660 G[152]
#define down_1661 G[153]
#define other_1662 G[154]
#define trim_1663 G[155]
#define TALL_1664 G[156]
#define g_1665 G[157]
#define S_1666 G[158]
#define ox_1667 G[159]
#define oy_1668 G[160]
#define at_1669 G[161]
#define line_1670 G[162]
#define area_1671 G[163]
#define ball_1672 G[164]
#define oval_1673 G[165]
#define bez_1674 G[166]
#define curve_1675 G[167]
#define some_1676 G[168]
#define headOf_1677 G[169]
#define on_1678 G[170]
#define cap_1679 G[171]
#define rings_1680 G[172]
#define smooth_1681 G[173]
#define mid2_1682 G[174]
#define step_1683 G[175]
#define SIDE_1684 G[176]
#define edge_1685 G[177]
#define LINE_1686 G[178]
#define HAIR_1687 G[179]
#define HATS_1688 G[180]
#define long_1689 G[181]
#define big_1690 G[182]
#define hangs_1691 G[183]
#define strand_1692 G[184]
#define tufts_1693 G[185]
#define BASE_1694 G[186]
#define TIPS_1695 G[187]
#define FRONT_1696 G[188]
#define DROP_1697 G[189]
#define hairTop_1698 G[190]
#define locks_1699 G[191]
#define seg_1700 G[192]
#define star_1701 G[193]
#define heart_1702 G[194]
#define eye_1703 G[195]
#define brow_1704 G[196]
#define nose_1705 G[197]
#define mouth_1706 G[198]
#define beard_1707 G[199]
#define ear_1708 G[200]
#define glasses_1709 G[201]
#define marks_1710 G[202]
#define face_1711 G[203]
#define phones_1712 G[204]
#define HOME_1713 G[205]
#define hat_1714 G[206]
#define torsoOf_1715 G[207]
#define under_1716 G[208]
#define hull_1717 G[209]
#define trunk_1718 G[210]
#define RAINBOW_1719 G[211]
#define SHIRT_1720 G[212]
#define SHOE_1721 G[213]
#define PANTS_1722 G[214]
#define leg_1723 G[215]
#define shoe_1724 G[216]
#define GRIP_1725 G[217]
#define hands_1726 G[218]
#define arm_1727 G[219]
#define body_1728 G[220]
#define hem_1729 G[221]
#define q0_1730 G[222]
#define cape_1731 G[223]
#define tie_1732 G[224]
#define hold_1733 G[225]
#define draw_1734 G[226]
#define camera_1735 G[227]
#define P_3363 G[228]
#define Y_3364 G[229]
#define V_3365 G[230]
#define M_3366 G[231]
#define mix_3368 G[232]
#define any_3369 G[233]
#define idle_3370 G[234]
#define rest_3371 G[235]
#define again_3372 G[236]
#define start_3373 G[237]
#define alive_3374 G[238]
#define BOXES_3375 G[239]
#define NOTHING_3376 G[240]
#define less_3377 G[241]
#define PAGE_3379 G[242]
#define LINES_3380 G[243]
#define jonemo_3381 G[244]
#define other_3382 G[245]
#define HOUR_NEAR_3385 G[246]
#define VIEW_3387 G[247]
#define FRONT_3389 G[248]
#define soft_3390 G[249]
static float TAU_457;
static float EDGE_470;
static float BALL_471;
static float PI_1053;
static float TAU_1054;
static int G_1055;
static float DT_1056;
static float PI_1652;
static float TAU_1653;
static int R_3367;
static int E_3378;
static int FACE_S_3383;
static float OPENS_S_3384;
static float HEAD_3386;
static float TRIP_S_3388;
static V part1(void);
static V part2(void);
static V part3(void);
static V part5(void);
static V part6(void);
static V part7(void);
static V part8(void);
static V part9(void);
static V part10(void);
static V part11(void);
static V part12(void);
static V part13(void);
static V part14(void);
static V part15(void);
static V part16(void);
static V part17(void);
static V part18(void);
static V part19(void);
static V part20(void);
static V part21(void);
static V part22(void);
static V part23(void);
static V part24(void);
static V part25(void);
static V part26(void);
static V part27(void);
static V part28(void);
static V part29(void);
static V part30(void);
static V part31(void);
static V part32(void);
static V part33(void);
static V part34(void);
static V part35(void);
static V part36(void);
static V part37(void);
static V part38(void);
static V part39(void);
static V part40(void);
static V part41(void);
static V part42(void);
static V part43(void);
static V part44(void);
static V part45(void);
static V part47(void);
static V part48(void);
static V part49(void);
static V part50(void);
static V part51(void);
static void s2(void);
static V b9(V *E, float dt_57, V can_58);
static V w9(V *E, int n, const V *A);
static V b24(V *E, V h_73, float k_74, V worn_75);
static V w24(V *E, int n, const V *A);
static V b30(V *E, V p_108, float j_109);
static V w30(V *E, int n, const V *A);
static V b29(V *E, float q_100, V i_101);
static V w29(V *E, int n, const V *A);
static V b28(V *E, V x_89, V at_90, float e_91, float u_92, V shut_93, V lidY_94, V grow_95);
static V w28(V *E, int n, const V *A);
static V b32(V *E, float d_122, V back_123);
static V w32(V *E, int n, const V *A);
static V b31(V g_113, V x_114, float y_115, float w_116, V s_117, V o_118, V line_119, V ink_120);
static V w31(V *E, int n, const V *A);
static V b34(V *E, V q_143, V i_144);
static V w34(V *E, int n, const V *A);
static V b35(V *E, V q_145);
static V w35(V *E, int n, const V *A);
static V b33(V *E, V x_126, V cx_127, V cy_128, float e_129, V p_130, V ink_131, V back_132, V w_133);
static V w33(V *E, int n, const V *A);
static V b37(V *E, V ex_162, float u_163, float v_164);
static V w37(V *E, int n, const V *A);
static V b38(V *E, float w_165, V path_166);
static V w38(V *E, int n, const V *A);
static V b39(V *E, float q_174);
static V w39(V *E, int n, const V *A);
static V b40(V *E, float w_177);
static V w40(V *E, int n, const V *A);
static V b41(V *E, V a_184, V b_185);
static V w41(V *E, int n, const V *A);
static V b42(V *E);
static V w42(V *E, int n, const V *A);
static V b36(V *E, V x_146, V cx_147, V cy_148, V e_149, V p_150, V h_151, V ink_152, V dark_153, V back_154);
static V w36(V *E, int n, const V *A);
static V b45(V *E, V x_195, V text_196, float room_197, V font_198, V k_199, V q_200, float h_201);
static V w45(V *E, int n, const V *A);
static V b47(V *E);
static V w47(V *E, int n, const V *A);
static bool b46(V *E, V x_206, float cx_207, V y_208, V h_209, V k_210, V open_211, V from_212, V p_213, V q_214, V text_215, V room_216, V font_217, V ink_218, V dark_219, V back_220);
static V w46(V *E, int n, const V *A);
static V b49(V *E, V l_251);
static V w49(V *E, int n, const V *A);
static V b48(V *E, V x_231, V cx_232, float y_233, float k_234, float a_235, V part_236, V p_237, V q_238, V text_239, V font_240, V ink_241, V dark_242, V back_243);
static V w48(V *E, int n, const V *A);
static V b52(V *E, V p_376, V hair_274);
static V w52(V *E, int n, const V *A);
static V b53(V p_381);
static V w53(V *E, int n, const V *A);
static V b54(V *E, V q_281);
static V w54(V *E, int n, const V *A);
static V b55(V *E, V r_282, V i_283);
static V w55(V *E, int n, const V *A);
static V b51(V *E, V x_253, V cx_254, V y_255, float c_256, V on_257, V ink_258, V dark_259, V back_260, V ey_261, float e_262, V h_263, V raise_264, float grow_265);
static V w51(V *E, int n, const V *A);
static float b58(V *E, V x_296, V cx_297, V cy_298, float h_299, V ink_300, V dark_301);
static V w58(V *E, int n, const V *A);
static float b5(float a_49, float b_50, float t_51);
static V w5(V *E, int n, const V *A);
static float b6(V v_52, float a_53, float b_54);
static V w6(V *E, int n, const V *A);
static V b7(V *E, V n_55);
static V w7(V *E, int n, const V *A);
static V b8(V q_56);
static V w8(V *E, int n, const V *A);
static bool b10(V *E);
static V w10(V *E, int n, const V *A);
static bool b11(V *E);
static V w11(V *E, int n, const V *A);
static V b12(V *E);
static V w12(V *E, int n, const V *A);
static V b13(V *E);
static V w13(V *E, int n, const V *A);
static V b15(V *E, V q_61);
static V w15(V *E, int n, const V *A);
static V b14(V *E);
static V w14(V *E, int n, const V *A);
static V b16(V *E, V h_62, V on_63);
static V w16(V *E, int n, const V *A);
static V b17(V *E, V h_64, V on_65);
static V w17(V *E, int n, const V *A);
static V b18(V *E, V h_66);
static V w18(V *E, int n, const V *A);
static V b19(V *E, V h_67, V on_68);
static V w19(V *E, int n, const V *A);
static V b21(V *E, V q_70);
static V w21(V *E, int n, const V *A);
static float b20(V *E, V on_69);
static V w20(V *E, int n, const V *A);
static V b22(V *E, V h_71);
static V w22(V *E, int n, const V *A);
static V b23(V *E, V h_72);
static V w23(V *E, int n, const V *A);
static float b25(V c_80);
static V w25(V *E, int n, const V *A);
static float b27(V *E, V m_88);
static V w27(V *E, int n, const V *A);
static V b26(V p_82, float n_83);
static V w26(V *E, int n, const V *A);
static V b43(V *E, V q_192);
static V w43(V *E, int n, const V *A);
static float b44(V *E, float e_193, float k_194);
static V w44(V *E, int n, const V *A);
static float b50(V *E, float k_252);
static V w50(V *E, int n, const V *A);
static V b56(V *E, V h_284, V p_285);
static V w56(V *E, int n, const V *A);
static V b57(V *E, V x_286, V cx_287, V ey_288, V e_289, V on_290, V ink_291, V dark_292, V back_293, V h_294, V p_295);
static V w57(V *E, int n, const V *A);
static float b59(V *E, float h_303);
static V w59(V *E, int n, const V *A);
static V b4(V api_1);
static V w4(V *E, int n, const V *A);
static void s60(void);
static float b63(V v_408);
static V w63(V *E, int n, const V *A);
static V b67(V *E, V p_440);
static V w67(V *E, int n, const V *A);
static V b65(V *E, V i_412);
static V w65(V *E, int n, const V *A);
static V b64(V x_409, V P_410);
static V w64(V *E, int n, const V *A);
static V b69(V *E, V k_432);
static V w69(V *E, int n, const V *A);
static V b68(V *E, V o_430, V i_431);
static V w68(V *E, int n, const V *A);
static V b70(V *E, V k_435);
static V w70(V *E, int n, const V *A);
static V b66(V x_418, V H_419, V ink_420, V back_421);
static V w66(V *E, int n, const V *A);
static V b71(V x_436, V H_437, V ink_438, V back_439);
static V w71(V *E, int n, const V *A);
static void s72(void);
static V b81(V *E, V q_495, V i_496);
static V w81(V *E, int n, const V *A);
static V b80(V g_484, V n_485, V x_486, V y_487, float h_488, float pen_489, V ink_490, V r_491, V sx_492, V rim_493);
static V w80(V *E, int n, const V *A);
static V b82(V g_497, float v_498, V two_499, float x_500, V y_501, float h_502, V pen_503, V gap_504, V ink_505);
static V w82(V *E, int n, const V *A);
static V b83(V g_508, V x_509, V y_510, V r_511, V c_512);
static V w83(V *E, int n, const V *A);
static float b78(V a_480, float r_481);
static V w78(V *E, int n, const V *A);
static float b79(V a_482, float r_483);
static V w79(V *E, int n, const V *A);
static V b88(V g_549, V a_550, V r_551);
static V w88(V *E, int n, const V *A);
static float b75(V v_474);
static V w75(V *E, int n, const V *A);
static float b77(V v_478);
static V w77(V *E, int n, const V *A);
static float b76(float a_475, float b_476, float k_477);
static V w76(V *E, int n, const V *A);
static V b86(V g_525, float a_526, V f_527);
static V w86(V *E, int n, const V *A);
static V b85(V g_519, V x_520, V y_521, V r_522, V w_523, V c_524);
static V w85(V *E, int n, const V *A);
static V b90(V *E);
static V w90(V *E, int n, const V *A);
static V b84(V g_513, V a_514, V r0_515, V r1_516, V pen_517, V c_518);
static V w84(V *E, int n, const V *A);
static V b89(V g_552, V how_553, V glide_554, float s_555, V from_556);
static V w89(V *E, int n, const V *A);
static V b87(V g_529, V t_530, float x_531, V y_532, float e_533, V ink_534);
static V w87(V *E, int n, const V *A);
static V b98(V *E, V w_605);
static V w98(V *E, int n, const V *A);
static V b97(V *E, V g_594, V a_595, float tip_596, V U_597, V full_598);
static V w97(V *E, int n, const V *A);
static V b99(V *E, V g_608, V s_609);
static V w99(V *E, int n, const V *A);
static V b100(V *E, V g_614, V s_615);
static V w100(V *E, int n, const V *A);
static V b102(V *E);
static V w102(V *E, int n, const V *A);
static V b101(V *E, V g_618, V s_619);
static V w101(V *E, int n, const V *A);
static V b104(V *E, V v_632, V i_633);
static V w104(V *E, int n, const V *A);
static V b103(V *E, V g_626, V s_627);
static V w103(V *E, int n, const V *A);
static V b105(V *E, float i_634, V target_635);
static V w105(V *E, int n, const V *A);
static V b107(V *E, V v_663, V i_664);
static V w107(V *E, int n, const V *A);
static V b109(V *E, V i_677);
static V w109(V *E, int n, const V *A);
static V b110(V *E, V i_678, V j_679, V k_680);
static V w110(V *E, int n, const V *A);
static V b108(V *E, V e_667);
static V w108(V *E, int n, const V *A);
static V b106(V *E, V g_650, V s_651);
static V w106(V *E, int n, const V *A);
static V b92(V g_586, V H_587, V ink_588, V back_589);
static V w92(V *E, int n, const V *A);
static float b93(V *E, float q_590);
static V w93(V *E, int n, const V *A);
static V b94(V *E);
static V w94(V *E, int n, const V *A);
static V b95(V v_592);
static V w95(V *E, int n, const V *A);
static V b96(V *E);
static V w96(V *E, int n, const V *A);
static V b111(V *E, V dt_684);
static V w111(V *E, int n, const V *A);
static V b112(V *E, V g_688);
static V w112(V *E, int n, const V *A);
static V b91(V opt_563);
static V w91(V *E, int n, const V *A);
static V part53(void);
static V part54(void);
static V part55(void);
static V part56(void);
static V part57(void);
static V part58(void);
static void s113(void);
static V b127(V a_825);
static V w127(V *E, int n, const V *A);
static bool b117(V *E, V p_811);
static V w117(V *E, int n, const V *A);
static V b116(V id_810);
static V w116(V *E, int n, const V *A);
static V b118(V id_812, V name_813);
static V w118(V *E, int n, const V *A);
static bool b120(V a_815);
static V w120(V *E, int n, const V *A);
static V b119(V p_814);
static V w119(V *E, int n, const V *A);
static V b124(V a_824);
static V w124(V *E, int n, const V *A);
static V b123(V id_820, V style_821, V c_822, V more_823);
static V w123(V *E, int n, const V *A);
static V b122(V pal_818, V hex_819);
static V w122(V *E, int n, const V *A);
static V b125();
static V w125(V *E, int n, const V *A);
static V b126();
static V w126(V *E, int n, const V *A);
static V b128(V av_826, V id_827, V attr_828, V v_829);
static V w128(V *E, int n, const V *A);
static float b130(V *E);
static V w130(V *E, int n, const V *A);
V js_dice(V);
static V b129(float seed_835);
static V w129(V *E, int n, const V *A);
static float b132(V *E, float n_847);
static V w132(V *E, int n, const V *A);
static float b133(V *E, float w_848);
static V w133(V *E, int n, const V *A);
static V b134(V *E, V l_849);
static V w134(V *E, int n, const V *A);
static V b135(V *E, V id_852, V p_903);
static V w135(V *E, int n, const V *A);
static V b136(V *E, V id_854, float chance_855);
static V w136(V *E, int n, const V *A);
static V b131(V seed_838);
static V w131(V *E, int n, const V *A);
static V b139(V *E, V a_858);
static V w139(V *E, int n, const V *A);
static V b138(V p_857);
static V w138(V *E, int n, const V *A);
static V b137(V l_856);
static V w137(V *E, int n, const V *A);
static bool b149(V p_872);
static V w149(V *E, int n, const V *A);
static bool b145(V k_864);
static V w145(V *E, int n, const V *A);
static V b148(V text_868);
static V w148(V *E, int n, const V *A);
static V b121(V p_816, V attr_817);
static V w121(V *E, int n, const V *A);
static bool b140(V p_859);
static V w140(V *E, int n, const V *A);
static bool b141(V p_860);
static V w141(V *E, int n, const V *A);
static V b142(V p_861);
static V w142(V *E, int n, const V *A);
static V b143(V p_862);
static V w143(V *E, int n, const V *A);
static bool b144(V p_863);
static V w144(V *E, int n, const V *A);
static V b147(V *E, V p_911);
static V w147(V *E, int n, const V *A);
static V b146(V av_865);
static V w146(V *E, int n, const V *A);
static V b150(V av_878);
static V w150(V *E, int n, const V *A);
static V b151(V av_879, V id_880, V attr_881);
static V w151(V *E, int n, const V *A);
static V b152(V av_882, V id_883);
static V w152(V *E, int n, const V *A);
static V b153(V av_884, V id_885);
static V w153(V *E, int n, const V *A);
static V b154(V av_886, V id_887);
static V w154(V *E, int n, const V *A);
static V part59(void);
static void s155(void);
static float b166(V *E, float a_972, float b_973);
static V w166(V *E, int n, const V *A);
static V b167(V *E);
static V w167(V *E, int n, const V *A);
static V b169(V *E, V m_983);
static V w169(V *E, int n, const V *A);
static V b158(V p_995);
static V w158(V *E, int n, const V *A);
static V b168(V *E);
static V w168(V *E, int n, const V *A);
static V b170(V *E, V P_984, V dt_985);
static V w170(V *E, int n, const V *A);
static V b159(V P_944);
static V w159(V *E, int n, const V *A);
static V b171();
static V w171(V *E, int n, const V *A);
static V b165(V seed_961);
static V w165(V *E, int n, const V *A);
static V b161(V p_1022);
static V w161(V *E, int n, const V *A);
static V b160(V id_945, V name_946, V group_947, V keys_948, V more_949);
static V w160(V *E, int n, const V *A);
static V b163(V *E, V p_1027);
static V w163(V *E, int n, const V *A);
static V b162(V len_952, V keys_953, V on_954);
static V w162(V *E, int n, const V *A);
static V b164(V p_1040);
static V w164(V *E, int n, const V *A);
static bool b173(V *E, V m_994);
static V w173(V *E, int n, const V *A);
static V b172(V id_993);
static V w172(V *E, int n, const V *A);
static V part61(void);
static V part62(void);
static V part63(void);
static V part64(void);
static V part65(void);
static V part69(void);
static V part75(void);
static V part76(void);
static V part81(void);
static V part82(void);
static V part83(void);
static V part86(void);
static V part87(void);
static V part88(void);
static V part94(void);
static V part96(void);
static V part97(void);
static V part99(void);
static V part100(void);
static V part103(void);
static V part104(void);
static void s174(void);
static float b178(float a_1117, float b_1118, float k_1119);
static V w178(V *E, int n, const V *A);
static V b187(V av_1136);
static V w187(V *E, int n, const V *A);
static V b181(V a_1124, V b_1125);
static V w181(V *E, int n, const V *A);
static float b183(V a_1128);
static V w183(V *E, int n, const V *A);
static V b184(V a_1129, V or_1130);
static V w184(V *E, int n, const V *A);
static V b180(V a_1121, V b_1122, float k_1123);
static V w180(V *E, int n, const V *A);
static float b182(V a_1126, V b_1127);
static V w182(V *E, int n, const V *A);
static V b185(V a_1132, V b_1133);
static V w185(V *E, int n, const V *A);
static V b189(V a_1145, V t_1146, float l_1147, V pole_1148);
static V w189(V *E, int n, const V *A);
static float b177(float v_1114, float a_1115, float b_1116);
static V w177(V *E, int n, const V *A);
static V b191(V i_1198, V D_1199);
static V w191(V *E, int n, const V *A);
static V b190(V P_1152, V D_1153);
static V w190(V *E, int n, const V *A);
static float b194(V *E, V v_1206, V i_1207);
static V w194(V *E, int n, const V *A);
static V b193(V a_1201, V b_1202, V k_1203);
static V w193(V *E, int n, const V *A);
static float b179(float k_1120);
static V w179(V *E, int n, const V *A);
static float b192(V q_1200);
static V w192(V *E, int n, const V *A);
static V b195(V M_1208, float t_1209, V D_1210, V carry_1211);
static V w195(V *E, int n, const V *A);
static V b196(V D_1229);
static V w196(V *E, int n, const V *A);
static V b197(V D_1230);
static V w197(V *E, int n, const V *A);
static V b199(V *E, V a_1233);
static V w199(V *E, int n, const V *A);
static V b201(V v_1237);
static V w201(V *E, int n, const V *A);
static V b200(V *E, V M_1235, V then_1236);
static V w200(V *E, int n, const V *A);
static V b203(V *E, V s_1241, V i_1242);
static V w203(V *E, int n, const V *A);
static bool b204(V s_1245);
static V w204(V *E, int n, const V *A);
static V b217(V r_1308, V u_1309, V or_1310);
static V w217(V *E, int n, const V *A);
static V b216(V q_1303, V D_1304);
static V w216(V *E, int n, const V *A);
static V b220(V a_1317, V F_1318, float x_1319, float y_1320, float z_1321, float k_1322);
static V w220(V *E, int n, const V *A);
static V b218(V F_1311, V v_1312, float k_1313);
static V w218(V *E, int n, const V *A);
static V b221(V a_1328, V b_1329);
static V w221(V *E, int n, const V *A);
static V b222(V u_1331, V a_1332, V was_1333, V most_1334);
static V w222(V *E, int n, const V *A);
static V b223(V s_1336);
static V w223(V *E, int n, const V *A);
static V b225();
static V w225(V *E, int n, const V *A);
static V b224(V s_1348, V f_1349, V F_1350, V D_1351);
static V w224(V *E, int n, const V *A);
static V b226(V H_1409, V f_1410, V q_1411);
static V w226(V *E, int n, const V *A);
static V b227(V B_1436, V G0_1437);
static V w227(V *E, int n, const V *A);
static V b219(V B_1314);
static V w219(V *E, int n, const V *A);
static V b202(V *E);
static V w202(V *E, int n, const V *A);
static V b205(V *E, V p_1246);
static V w205(V *E, int n, const V *A);
static V b206(V *E, V p_1252);
static V w206(V *E, int n, const V *A);
static V b207(V *E);
static V w207(V *E, int n, const V *A);
static V b212(V *E, V v_1278, V i_1279);
static V w212(V *E, int n, const V *A);
static V b213(V v_1280);
static V w213(V *E, int n, const V *A);
static V b214();
static V w214(V *E, int n, const V *A);
static V b215(V a_1281);
static V w215(V *E, int n, const V *A);
static V b210(V a_1254, V b_1255, float l_1256, V both_1257);
static V w210(V *E, int n, const V *A);
static V b211(V B_1263);
static V w211(V *E, int n, const V *A);
static V b208(V *E, V dt_1253);
static V w208(V *E, int n, const V *A);
static V b209(V *E);
static V w209(V *E, int n, const V *A);
static V b198(V av_1231);
static V w198(V *E, int n, const V *A);
static V b229(V *E);
static V w229(V *E, int n, const V *A);
static V b230(V *E);
static V w230(V *E, int n, const V *A);
static V b228(V B_1446, V av_1447);
static V w228(V *E, int n, const V *A);
static V b232();
static V w232(V *E, int n, const V *A);
static V b231(V av_1453, V move_1454, float t_1455, V show_1456);
static V w231(V *E, int n, const V *A);
static V b186(V a_1134, V b_1135);
static V w186(V *E, int n, const V *A);
static V b188(V D_1144);
static V w188(V *E, int n, const V *A);
static void s233(void);
static V b245(V p_1756, V w_1757, V c_1758, V close_1759);
static V w245(V *E, int n, const V *A);
static V b246(V p_1761, V c_1762, V round_1763);
static V w246(V *E, int n, const V *A);
static V b247(V x_1765, V y_1766, V r_1767, V c_1768);
static V w247(V *E, int n, const V *A);
static V b248(V x_1769, V y_1770, V a_1771, V b_1772, V turn_1773, V c_1774);
static V w248(V *E, int n, const V *A);
static V b256(V *E, V v_1835);
static V w256(V *E, int n, const V *A);
static V b244(V p_1755);
static V w244(V *E, int n, const V *A);
static V b257(V *E, float x_1836, float y_1837);
static V w257(V *E, int n, const V *A);
static V b258(V *E, float x_1838, float y_1839, float z_1840);
static V w258(V *E, int n, const V *A);
static V b259(V *E, V x_1841, V y_1842, V z_1843);
static V w259(V *E, int n, const V *A);
static V b255(V B_1814);
static V w255(V *E, int n, const V *A);
static V b260(V H_1846, V x_1847, V y_1848, float size_1849, V fn_1850, V z_1851);
static V w260(V *E, int n, const V *A);
static V b262(V *E, V q_1881);
static V w262(V *E, int n, const V *A);
static V b263(V q_1883);
static V w263(V *E, int n, const V *A);
static float b264(V *E, float a_1885);
static V w264(V *E, int n, const V *A);
static V b265(V *E, V q_1886);
static V w265(V *E, int n, const V *A);
static V b261(V H_1857, V height_1858, float fat_1859, V c_1860, V under_1861);
static V w261(V *E, int n, const V *A);
static V b267(V *E, V p_2929);
static V w267(V *E, int n, const V *A);
static V b268(V __1899, V i_1900);
static V w268(V *E, int n, const V *A);
static V b269(V *E, V e_1901);
static V w269(V *E, int n, const V *A);
static V b266(V H_1891, V list_1892, V c_1893);
static V w266(V *E, int n, const V *A);
static V b279(float v_1937);
static V w279(V *E, int n, const V *A);
static V b280(float v_1938);
static V w280(V *E, int n, const V *A);
static V b282(V *E, V at_1952, V n_1953, float step_1954, float w_1955, V more_1956);
static V w282(V *E, int n, const V *A);
static V b283(V a_1957, V y_1958, float r_1959);
static V w283(V *E, int n, const V *A);
static V b281(V av_1939, V D_1940);
static V w281(V *E, int n, const V *A);
static float b285(V *E, V j_1998);
static V w285(V *E, int n, const V *A);
static V b237(V *E, V i_1737);
static V w237(V *E, int n, const V *A);
static V b236(V h_1736);
static V w236(V *E, int n, const V *A);
static V b239(V *E, V v_1743, V i_1744);
static V w239(V *E, int n, const V *A);
V js_tint(V, V, V);
static V b238(V a_1738, V b_1739, V k_1740);
static V w238(V *E, int n, const V *A);
V js_lum(V);
static float b240(V h_1745);
static V w240(V *E, int n, const V *A);
static V b241(V h_1749, V k_1750);
static V w241(V *E, int n, const V *A);
static V b284(V s_1983, V c_1984);
static V w284(V *E, int n, const V *A);
static float b287(V *E, V j_2018);
static V w287(V *E, int n, const V *A);
static float b288(V *E, V j_2022);
static V w288(V *E, int n, const V *A);
static V b286(V tips_2005, V base_2006, float bend_2007);
static V w286(V *E, int n, const V *A);
static V b290(V *E, V v_2035);
static V w290(V *E, int n, const V *A);
static V b291(V *E, V t_2090);
static V w291(V *E, int n, const V *A);
static V b292(V *E, V t_2091);
static V w292(V *E, int n, const V *A);
static V b293(V *E, V t_2094, V i_2095);
static V w293(V *E, int n, const V *A);
static V b294(V *E, V t_2097);
static V w294(V *E, int n, const V *A);
static V b295(V *E, V t_2098, V i_2099);
static V w295(V *E, int n, const V *A);
static V b296(V *E, V t_2100);
static V w296(V *E, int n, const V *A);
static V b297(V *E, V t_2104);
static V w297(V *E, int n, const V *A);
static V b271(V a_1921, V b_1922);
static V w271(V *E, int n, const V *A);
static V b270(V p_1908, float n_1909);
static V w270(V *E, int n, const V *A);
static V b289(V B_2023, V H_2024, V back_2025);
static V w289(V *E, int n, const V *A);
static V b300(V c_2111, V w_2112, V p_2969);
static V w300(V *E, int n, const V *A);
static V b302(float r_2120);
static V w302(V *E, int n, const V *A);
static V b242(V h_1751);
static V w242(V *E, int n, const V *A);
static V b301(float r_2115, float k_2116);
static V w301(V *E, int n, const V *A);
static V b303(V kind_2121, V m_2122, V c_2123, V skin_2124, float shut_2125, V look_2126);
static V w303(V *E, int n, const V *A);
static V b304(V kind_2141, V m_2142, V c_2143);
static V w304(V *E, int n, const V *A);
static V b305(V kind_2145, V c_2146, V dark_2147);
static V w305(V *E, int n, const V *A);
static V b307(V *E, V w_2155, float h_2156, V y_2157, V teeth_2158);
static V w307(V *E, int n, const V *A);
static V b306(V kind_2148, V c_2149, V ink_2150, float open_2151);
static V w306(V *E, int n, const V *A);
static V b272(float a_1923, V l_1924);
static V w272(V *E, int n, const V *A);
static V b310(V *E, V a_2170);
static V w310(V *E, int n, const V *A);
static V b309(V top_2168, V side_2169);
static V w309(V *E, int n, const V *A);
static V b311(V *E);
static V w311(V *E, int n, const V *A);
static V b312(V *E, V t_2174);
static V w312(V *E, int n, const V *A);
static V b313(V *E);
static V w313(V *E, int n, const V *A);
static V b314(V *E);
static V w314(V *E, int n, const V *A);
static V b315(V *E);
static V w315(V *E, int n, const V *A);
static V b316(V *E, V p_3005);
static V w316(V *E, int n, const V *A);
static V b317(V *E, V q_2183);
static V w317(V *E, int n, const V *A);
static V b308(V B_2161, V H_2162, V L_2163);
static V w308(V *E, int n, const V *A);
static V b318(V B_2184, V H_2185, float m_2186, V near_2187);
static V w318(V *E, int n, const V *A);
static V b320(V *E);
static V w320(V *E, int n, const V *A);
static V b321(V *E, V p_3006);
static V w321(V *E, int n, const V *A);
static bool b322(V q_2213);
static V w322(V *E, int n, const V *A);
static V b323(V *E, V q_2214);
static V w323(V *E, int n, const V *A);
static V b324(V *E);
static V w324(V *E, int n, const V *A);
static V b319(V B_2195, V H_2196);
static V w319(V *E, int n, const V *A);
static V b326(V *E);
static V w326(V *E, int n, const V *A);
static V b325(V B_2223, V H_2224, V skin_2225);
static V w325(V *E, int n, const V *A);
static V b328(V *E, V b_2240);
static V w328(V *E, int n, const V *A);
static V b329(V *E, V b_2241);
static V w329(V *E, int n, const V *A);
static V b331(V *E);
static V w331(V *E, int n, const V *A);
static V b330(V *E, V b_2242);
static V w330(V *E, int n, const V *A);
static V b333(V *E);
static V w333(V *E, int n, const V *A);
static V b332(V *E, V b_2244);
static V w332(V *E, int n, const V *A);
static V b335(V *E);
static V w335(V *E, int n, const V *A);
static V b334(V *E, V b_2248);
static V w334(V *E, int n, const V *A);
static V b337(V *E);
static V w337(V *E, int n, const V *A);
static V b336(V *E, V b_2254);
static V w336(V *E, int n, const V *A);
static V b327(V B_2234, V L_2235);
static V w327(V *E, int n, const V *A);
static V b339(V *E, float m_2267, float x_2268, float w_2269, float h_2270, float d_2271, V col_2272, float round_2273);
static V w339(V *E, int n, const V *A);
static V b340(V *E, V p_3046);
static V w340(V *E, int n, const V *A);
static V b341(V *E, V p_3047);
static V w341(V *E, int n, const V *A);
static V b342(V *E, V t_2304);
static V w342(V *E, int n, const V *A);
static V b343(V *E, V t_2306);
static V w343(V *E, int n, const V *A);
static V b338(V B_2256, V H_2257, V back_2258);
static V w338(V *E, int n, const V *A);
static V b243(V av_1752, V id_1753, V c_1754);
static V w243(V *E, int n, const V *A);
static V b345(V *E, float k_2324, V y_2325);
static V w345(V *E, int n, const V *A);
static V b347(V *E);
static V w347(V *E, int n, const V *A);
static V b346(V *E, V y_2326, V r_2327, V z0_2328, V col_2329, V hole_2330);
static V w346(V *E, int n, const V *A);
static V b349(V *E, V p_3056);
static V w349(V *E, int n, const V *A);
static V b348(V *E, float m_2331, V col_2332);
static V w348(V *E, int n, const V *A);
static V b350(V *E, V r_2345, V y_2346, V col_2347, float w_2348);
static V w350(V *E, int n, const V *A);
static V b351(V *E, float h_2353, float r_2354);
static V w351(V *E, int n, const V *A);
static V b352(V *E, V x_2362, V i_2363);
static V w352(V *E, int n, const V *A);
static float b353(V *E);
static V w353(V *E, int n, const V *A);
static float b354(V *E, float a_2367);
static V w354(V *E, int n, const V *A);
static float b355(V *E, float a_2368);
static V w355(V *E, int n, const V *A);
static float b356(V *E, V a_2369);
static V w356(V *E, int n, const V *A);
static V b357(V *E, V t_2373);
static V w357(V *E, int n, const V *A);
static V b358(V *E, V t_2387);
static V w358(V *E, int n, const V *A);
static V b359(V q_2388, V t_2389);
static V w359(V *E, int n, const V *A);
static float b360(V a_2390, V b_2391);
static V w360(V *E, int n, const V *A);
static V b362(V *E, V q_2394);
static V w362(V *E, int n, const V *A);
static V b361(V *E, V p_3063);
static V w361(V *E, int n, const V *A);
static V b363(V *E);
static V w363(V *E, int n, const V *A);
static V b364(V *E, V t_2409);
static V w364(V *E, int n, const V *A);
static V b365(V *E, V t_2429);
static V w365(V *E, int n, const V *A);
static V b366(V *E, V t_2433);
static V w366(V *E, int n, const V *A);
static V b251(V *E, V j_1795);
static V w251(V *E, int n, const V *A);
static V b250(V a_1788, V e_1789, V b_1790, float n_1791, float k_1792);
static V w250(V *E, int n, const V *A);
static V b367(V a_2435);
static V w367(V *E, int n, const V *A);
static V b368(V *E, V p_3103);
static V w368(V *E, int n, const V *A);
static V b344(V B_2307, V H_2308, V back_2309);
static V w344(V *E, int n, const V *A);
static float b370(V *E, float v_2462);
static V w370(V *E, int n, const V *A);
static V b371(V *E, V v_2463);
static V w371(V *E, int n, const V *A);
static V b372(V *E, V v_2464);
static V w372(V *E, int n, const V *A);
static V b373(V *E, float v_2469);
static V w373(V *E, int n, const V *A);
static V b374(V *E, V v_2470, V a_2471, V more_2472);
static V w374(V *E, int n, const V *A);
static V b375(V *E, V v_2478, float n_2479, V more_2480);
static V w375(V *E, int n, const V *A);
static V b369(V B_2447);
static V w369(V *E, int n, const V *A);
static float b378(V a_2496, V b_2497);
static V w378(V *E, int n, const V *A);
static float b379(V o_2498, V a_2499, V b_2500);
static V w379(V *E, int n, const V *A);
static V b377(V p_2493);
static V w377(V *E, int n, const V *A);
static V b381(V *E, V v_2515);
static V w381(V *E, int n, const V *A);
static V b380(V T_2504, V v0_2505, V v1_2506, float more_2507, V c_2508, float round_2509);
static V w380(V *E, int n, const V *A);
static V b383(V *E, V c_2540);
static V w383(V *E, int n, const V *A);
static V b388(V *E, V c_2587);
static V w388(V *E, int n, const V *A);
static V b254(V *E, V v_1811, V j_1812);
static V w254(V *E, int n, const V *A);
static V b253(V *E, float t_1808);
static V w253(V *E, int n, const V *A);
static V b252(V p_1802, V a_1803, V b_1804);
static V w252(V *E, int n, const V *A);
static V b389(V p_2592);
static V w389(V *E, int n, const V *A);
static V b387(V *E, V b_2575);
static V w387(V *E, int n, const V *A);
static V b386(V B_2560, V m_2561, V L_2562, V far_2563, V over_2564);
static V w386(V *E, int n, const V *A);
static V b385(V *E, V v_2556);
static V w385(V *E, int n, const V *A);
static V b384(V *E, V b_2541);
static V w384(V *E, int n, const V *A);
static V b382(V B_2530, V m_2531, V L_2532, V far_2533);
static V w382(V *E, int n, const V *A);
static V b391(V *E, V x0_2627, V y0_2628, V x1_2629, V y1_2630, V w_2631, V col_2632);
static V w391(V *E, int n, const V *A);
static V b392(V *E, V x_2633, V w_2634, V col_2635);
static V w392(V *E, int n, const V *A);
static V b390(V B_2602, V m_2603, V far_2604);
static V w390(V *E, int n, const V *A);
static V b394(V *E, V c_2663);
static V w394(V *E, int n, const V *A);
static V b395(V *E, V b_2664);
static V w395(V *E, int n, const V *A);
static V b396(V *E, V b_2665);
static V w396(V *E, int n, const V *A);
static V b376(V c_2492);
static V w376(V *E, int n, const V *A);
static V b397(V *E, V b_2666);
static V w397(V *E, int n, const V *A);
static V b398(V *E, V b_2682);
static V w398(V *E, int n, const V *A);
static V b393(V B_2652, V m_2653, V L_2654, V far_2655);
static V w393(V *E, int n, const V *A);
static V b400(V *E, V b_2689);
static V w400(V *E, int n, const V *A);
static V b402(V *E, V v_2703, V a_2704, V k_2705);
static V w402(V *E, int n, const V *A);
static V b403(V *E, V v_2707, float w_2708, V col_2709);
static V w403(V *E, int n, const V *A);
static V b404(V *E, V v_2714, V a_2715);
static V w404(V *E, int n, const V *A);
static V b405(V *E, V v_2723);
static V w405(V *E, int n, const V *A);
static V b406(V *E, float d_2733, V w_2734, V col_2735);
static V w406(V *E, int n, const V *A);
static V b401(V *E, V b_2691);
static V w401(V *E, int n, const V *A);
static V b399(V B_2683, V L_2684, V T_2685);
static V w399(V *E, int n, const V *A);
static V b408(V s_2767, V p_2768);
static V w408(V *E, int n, const V *A);
static V b409(V s_2769, V p_2770);
static V w409(V *E, int n, const V *A);
static V b407(V B_2759);
static V w407(V *E, int n, const V *A);
static bool b412(V s_2779);
static V w412(V *E, int n, const V *A);
static V b411(V B_2775);
static V w411(V *E, int n, const V *A);
static V b410(V b_2773, V i_2774);
static V w410(V *E, int n, const V *A);
static V b415(V *E, V v_2798);
static V w415(V *E, int n, const V *A);
static V b416(V *E, V v_2799, V fn_2800);
static V w416(V *E, int n, const V *A);
static V b417(V *E);
static V w417(V *E, int n, const V *A);
static V b418(V *E);
static V w418(V *E, int n, const V *A);
static V b419(V *E, V v0_2803, V v1_2804, float n_2805, float w_2806, V col_2807);
static V w419(V *E, int n, const V *A);
static V b420(V *E);
static V w420(V *E, int n, const V *A);
static V b421(V *E, V q_2820, float i_2821);
static V w421(V *E, int n, const V *A);
static V b422(V *E);
static V w422(V *E, int n, const V *A);
static V b414(V *E, V b_2787);
static V w414(V *E, int n, const V *A);
static V b413(V B_2784, V L_2785, V T_2786);
static V w413(V *E, int n, const V *A);
static V b424(V *E, float k_2838);
static V w424(V *E, int n, const V *A);
static V b425(V *E, V k_2839, V fn_2840);
static V w425(V *E, int n, const V *A);
static bool b426(V v_2846);
static V w426(V *E, int n, const V *A);
static V b427(V *E);
static V w427(V *E, int n, const V *A);
static V b428(V *E);
static V w428(V *E, int n, const V *A);
static V b429(V *E);
static V w429(V *E, int n, const V *A);
static V b430(V *E);
static V w430(V *E, int n, const V *A);
static V b431(V *E);
static V w431(V *E, int n, const V *A);
static V b423(V B_2824);
static V w423(V *E, int n, const V *A);
static V b433(V *E, V part_2876, V fn_2877);
static V w433(V *E, int n, const V *A);
static bool b434(V *E, V m_2878);
static V w434(V *E, int n, const V *A);
static bool b435(V *E, V m_2879);
static V w435(V *E, int n, const V *A);
static bool b436(V *E, V m_2880);
static V w436(V *E, int n, const V *A);
static V b299(V *E, V s_2109, float i_2110);
static V w299(V *E, int n, const V *A);
static V b298(V B_2106, V front_2107);
static V w298(V *E, int n, const V *A);
static V b438(V b_2883);
static V w438(V *E, int n, const V *A);
static V b437(V *E);
static V w437(V *E, int n, const V *A);
static V b441(V *E, V s_2885);
static V w441(V *E, int n, const V *A);
static V b440(V b_2884);
static V w440(V *E, int n, const V *A);
static V b439(V *E);
static V w439(V *E, int n, const V *A);
static V b443(V *E, V b_2887);
static V w443(V *E, int n, const V *A);
static V b444(V *E, V b_2888);
static V w444(V *E, int n, const V *A);
static V b445(V *E, V b_2889);
static V w445(V *E, int n, const V *A);
static V b446(V *E, V b_2891);
static V w446(V *E, int n, const V *A);
static V b447(V *E, V b_2894);
static V w447(V *E, int n, const V *A);
static V b448(V *E, V b_2896);
static V w448(V *E, int n, const V *A);
static V b449(V *E, V b_2897);
static V w449(V *E, int n, const V *A);
static V b450(V b_2898);
static V w450(V *E, int n, const V *A);
static V b451(V b_2899);
static V w451(V *E, int n, const V *A);
static V b452(V *E, V b_2900);
static V w452(V *E, int n, const V *A);
static V b453(V *E, V b_2901);
static V w453(V *E, int n, const V *A);
static V b442(V *E);
static V w442(V *E, int n, const V *A);
static V b454(V b_2904);
static V w454(V *E, int n, const V *A);
static V b455(V b_2905);
static V w455(V *E, int n, const V *A);
static V b432(V ctx_2853, V B_2854, V cam_2855, V slide_2856);
static V w432(V *E, int n, const V *A);
static V b456(V B_2909, V view_2910, float R_2911, float cx_2912, V cy_2913, float follow_2914);
static V w456(V *E, int n, const V *A);
static V b249(V a_1775, V b_1776, V c_1777, V d_1778, float n_1779);
static V w249(V *E, int n, const V *A);
static V b274(V *E, V a_1932);
static V w274(V *E, int n, const V *A);
static V b273(V p_3361);
static V w273(V *E, int n, const V *A);
static V b275(V a_1933);
static V w275(V *E, int n, const V *A);
static V b276(V a_1934);
static V w276(V *E, int n, const V *A);
static V b277(V a_1935);
static V w277(V *E, int n, const V *A);
static V b278(V a_1936);
static V w278(V *E, int n, const V *A);
static V part107(void);
static V part108(void);
static V part109(void);
static V part110(void);
static V part111(void);
static void s457(void);
static V b466(V *E, V B_3397, V dt_3398, V at_3399);
static V w466(V *E, int n, const V *A);
static V b465();
static V w465(V *E, int n, const V *A);
static V b467(V av_3402, V on_3403);
static V w467(V *E, int n, const V *A);
static V b470(V *E, V g_3421, V x_3422, V y_3423, V r_3424, V lx_3425, V ly_3426);
static V w470(V *E, int n, const V *A);
static V b471(V *E, V g_3427, V x_3428, V y_3429, float k_3430, V p_3431);
static V w471(V *E, int n, const V *A);
static V b472(V *E, V dt_3436);
static V w472(V *E, int n, const V *A);
static V b473(V *E, V g_3437, V r_3438, V eye_3439, V lx_3440, V ly_3441);
static V w473(V *E, int n, const V *A);
static V b474(V *E, V g_3442);
static V w474(V *E, int n, const V *A);
static V b469(V FACE_3414);
static V w469(V *E, int n, const V *A);
static V b476(V *E, V g_3457, V x_3458, V y_3459, V r_3460);
static V w476(V *E, int n, const V *A);
static V b477(V *E, V dt_3461);
static V w477(V *E, int n, const V *A);
static V b478(V *E, V g_3462, V r_3463, V eye_3464, V lx_3465, V ly_3466);
static V w478(V *E, int n, const V *A);
static V b479(V *E, V g_3467, V x_3468, V y_3469, float k_3470, V p_3471);
static V w479(V *E, int n, const V *A);
static V b475(V B_3453);
static V w475(V *E, int n, const V *A);
static float b460(float n_3391);
static V w460(V *E, int n, const V *A);
static V b463(V *E);
static V w463(V *E, int n, const V *A);
static V b462(V *E);
static V w462(V *E, int n, const V *A);
static V b461(V m_3392);
static V w461(V *E, int n, const V *A);
static V b464(V B_3393, V m_3394);
static V w464(V *E, int n, const V *A);
static float b468(V av_3410);
static V w468(V *E, int n, const V *A);
static bool b480(V minute_3472, float second_3473);
static V w480(V *E, int n, const V *A);
static float b481(float t_3474);
static V w481(V *E, int n, const V *A);
static V b485(V *E, V av_3506);
static V w485(V *E, int n, const V *A);
static V b487(V *E);
static V w487(V *E, int n, const V *A);
static V b488(V *E);
static V w488(V *E, int n, const V *A);
static V b489(V *E, V dt_3513);
static V w489(V *E, int n, const V *A);
static V b490(V *E);
static V w490(V *E, int n, const V *A);
static bool b483(V m_3504);
static V w483(V *E, int n, const V *A);
static bool b484(V m_3505);
static V w484(V *E, int n, const V *A);
static V b486(V *E, V g_3508);
static V w486(V *E, int n, const V *A);
static V b491(V *E, V dt_3516);
static V w491(V *E, int n, const V *A);
static V b492(V *E, V parts_3523);
static V w492(V *E, int n, const V *A);
static V b494(V *E);
static V w494(V *E, int n, const V *A);
static V b495(V *E, V f_3531);
static V w495(V *E, int n, const V *A);
static V b496(V *E);
static V w496(V *E, int n, const V *A);
static V b498(V *E);
static V w498(V *E, int n, const V *A);
static V b497(V *E);
static V w497(V *E, int n, const V *A);
static V b499(V *E);
static V w499(V *E, int n, const V *A);
static V b500(V *E);
static V w500(V *E, int n, const V *A);
static V b501(V *E);
static V w501(V *E, int n, const V *A);
static V b493(V *E, V g_3524, V x_3525, V y_3526, V k_3527);
static V w493(V *E, int n, const V *A);
static bool b502(V *E);
static V w502(V *E, int n, const V *A);
static V b503(V *E);
static V w503(V *E, int n, const V *A);
static V b482(V opt_3475);
static V w482(V *E, int n, const V *A);
static void s504(void);
static V b516(V *E, V way_3655);
static V w516(V *E, int n, const V *A);
static V b517(V *E, V av_3657);
static V w517(V *E, int n, const V *A);
static V b518(V *E, V way_3658);
static V w518(V *E, int n, const V *A);
static V b519(V *E, V i_3660);
static V w519(V *E, int n, const V *A);
static V b521(V *E, V i_3663, V a_3664);
static V w521(V *E, int n, const V *A);
static bool b523(V p_3667);
static V w523(V *E, int n, const V *A);
static V b524(V *E);
static V w524(V *E, int n, const V *A);
static V b522(V *E);
static V w522(V *E, int n, const V *A);
static V b525(V *E, V i_3668);
static V w525(V *E, int n, const V *A);
static V b526(V *E, V p_3669);
static V w526(V *E, int n, const V *A);
static float b528(V *E, V s_3672);
static V w528(V *E, int n, const V *A);
static V b527(V *E);
static V w527(V *E, int n, const V *A);
static V b536(V *E);
static V w536(V *E, int n, const V *A);
static V b537(V *E, V p_3676);
static V w537(V *E, int n, const V *A);
static V b538(V *E, V p_3678);
static V w538(V *E, int n, const V *A);
static V b539(V *E);
static V w539(V *E, int n, const V *A);
static V b543(V *E);
static V w543(V *E, int n, const V *A);
static V b542(V *E, V p_3705);
static V w542(V *E, int n, const V *A);
static V b544(V *E, V k_3711);
static V w544(V *E, int n, const V *A);
static V b545(V *E, V t_3714, V x_3715, V y_3716, V px_3717, V weight_3718, V c_3719, V a_3720);
static V w545(V *E, int n, const V *A);
static V b548(V *E);
static V w548(V *E, int n, const V *A);
static V b549(V *E, V dt_3731);
static V w549(V *E, int n, const V *A);
static V b551(V *E, V r_3758, V w_3759, V c_3760);
static V w551(V *E, int n, const V *A);
static float b552(float v_3761);
static V w552(V *E, int n, const V *A);
static float b553(V *E, V i_3764, V big_3765);
static V w553(V *E, int n, const V *A);
static V b554(V *E, float i_3766);
static V w554(V *E, int n, const V *A);
static V b555(V *E, V i_3767, V x_3768);
static V w555(V *E, int n, const V *A);
static V b556(V *E, V n_3800);
static V w556(V *E, int n, const V *A);
static V b557(V *E, V l_3801);
static V w557(V *E, int n, const V *A);
static V b558(V s_3802, V v_3803);
static V w558(V *E, int n, const V *A);
static V b559(V *E, float v_3804, V i_3805);
static V w559(V *E, int n, const V *A);
static V b560(V *E, V l_3806, V i_3807);
static V w560(V *E, int n, const V *A);
static V b550(V *E, V ctx_3737);
static V w550(V *E, int n, const V *A);
static bool b508(V *E, V m_3651);
static V w508(V *E, int n, const V *A);
static V b507(V *E, V n_3650);
static V w507(V *E, int n, const V *A);
static V b509(V *E);
static V w509(V *E, int n, const V *A);
static V b510(V *E);
static V w510(V *E, int n, const V *A);
static bool b511(V *E);
static V w511(V *E, int n, const V *A);
static V b512(V *E);
static V w512(V *E, int n, const V *A);
static V b513(V *E, float i_3652);
static V w513(V *E, int n, const V *A);
static float b514(V *E, float i_3653);
static V w514(V *E, int n, const V *A);
static V b515(V *E, float i_3654);
static V w515(V *E, int n, const V *A);
static V b520(V *E, V m_3662);
static V w520(V *E, int n, const V *A);
static float b529(V *E, V i_3673);
static V w529(V *E, int n, const V *A);
static V b530(V *E, V p_3674);
static V w530(V *E, int n, const V *A);
static V b531(V *E);
static V w531(V *E, int n, const V *A);
static float b532(V *E);
static V w532(V *E, int n, const V *A);
static V b533(V *E);
static V w533(V *E, int n, const V *A);
static bool b534(V *E);
static V w534(V *E, int n, const V *A);
static V b535(V *E);
static V w535(V *E, int n, const V *A);
static V b540(V *E);
static V w540(V *E, int n, const V *A);
static V b541(V *E, V p_3703);
static V w541(V *E, int n, const V *A);
static V b546(V *E, V t_3721, V i_3722, V n_3723);
static V w546(V *E, int n, const V *A);
static V b547(V *E);
static V w547(V *E, int n, const V *A);
static V b561(V *E);
static V w561(V *E, int n, const V *A);
static V b562(V *E);
static V w562(V *E, int n, const V *A);
static V b563(V *E);
static V w563(V *E, int n, const V *A);
static V b564(V *E);
static V w564(V *E, int n, const V *A);
static V b565(V *E, V av_3822);
static V w565(V *E, int n, const V *A);
static bool b567(V *E, V s_3825);
static V w567(V *E, int n, const V *A);
static V b566(V *E, V id_3823, V a_3824);
static V w566(V *E, int n, const V *A);
static bool b569(V *E, V m_3827);
static V w569(V *E, int n, const V *A);
static V b568(V *E, V id_3826);
static V w568(V *E, int n, const V *A);
static V b570(V *E, V v_3828);
static V w570(V *E, int n, const V *A);
static V b571(V *E);
static V w571(V *E, int n, const V *A);
static V b506(V p_3829);
static V w506(V *E, int n, const V *A);
static void s572(void);
static V b575(V *E);
static V w575(V *E, int n, const V *A);
static V b576(V *E);
static V w576(V *E, int n, const V *A);
static V b578(V *E);
static V w578(V *E, int n, const V *A);
static V b579(V *E);
static V w579(V *E, int n, const V *A);
static V b577(V *E);
static V w577(V *E, int n, const V *A);
static V b580(V *E, float x_3897, float y_3898);
static V w580(V *E, int n, const V *A);
static V b582(V *E, V x_3902, float cx_3903, float cy_3904, float R_3905);
static V w582(V *E, int n, const V *A);
static V b584(V *E, V p_3908, V q_3909);
static V w584(V *E, int n, const V *A);
static V b585(V *E);
static V w585(V *E, int n, const V *A);
static V b583(V *E, V x_3906, V y_3907);
static V w583(V *E, int n, const V *A);
static bool b586(V *E, V dt_3910);
static V w586(V *E, int n, const V *A);
static V b587(V *E);
static V w587(V *E, int n, const V *A);
static V b581(V *E);
static V w581(V *E, int n, const V *A);
static V b589(V *E, V him_3912, V base_3913);
static V w589(V *E, int n, const V *A);
static bool b590(V *E);
static V w590(V *E, int n, const V *A);
static V b591(V *E, V him_3914, V base_3915);
static V w591(V *E, int n, const V *A);
static bool b592(V *E);
static V w592(V *E, int n, const V *A);
static V b593(V *E, V dt_3916);
static V w593(V *E, int n, const V *A);
static V b594(V *E);
static V w594(V *E, int n, const V *A);
static V b595(V *E);
static V w595(V *E, int n, const V *A);
static V b596(V *E);
static V w596(V *E, int n, const V *A);
static V b597(V *E);
static V w597(V *E, int n, const V *A);
static V b598(V *E, V g_3917, V him_3918);
static V w598(V *E, int n, const V *A);
static V b599();
static V w599(V *E, int n, const V *A);
static bool b600();
static V w600(V *E, int n, const V *A);
static V b601(V *E, V him_3919, V base_3920);
static V w601(V *E, int n, const V *A);
static bool b602(V *E);
static V w602(V *E, int n, const V *A);
static V b603(V *E, V dt_3922);
static V w603(V *E, int n, const V *A);
static V b604(V *E);
static V w604(V *E, int n, const V *A);
static V b605(V *E);
static V w605(V *E, int n, const V *A);
static V b606(V *E);
static V w606(V *E, int n, const V *A);
static V b607(V *E);
static V w607(V *E, int n, const V *A);
static V b608(V *E, V g_3923, V him_3924);
static V w608(V *E, int n, const V *A);
static V b588(V *E);
static V w588(V *E, int n, const V *A);
static V b610(V *E, V q_3932);
static V w610(V *E, int n, const V *A);
static bool b611();
static V w611(V *E, int n, const V *A);
static V b613(V *E);
static V w613(V *E, int n, const V *A);
static V b614(V *E);
static V w614(V *E, int n, const V *A);
static V b615(V *E);
static V w615(V *E, int n, const V *A);
static V b616(V *E);
static V w616(V *E, int n, const V *A);
static V b617(V *E);
static V w617(V *E, int n, const V *A);
static V b612(V *E);
static V w612(V *E, int n, const V *A);
static bool b618(V *E, V dt_3934);
static V w618(V *E, int n, const V *A);
static V b619(V *E, V x_3935, float cx_3936, float cy_3937, float R_3938);
static V w619(V *E, int n, const V *A);
static V b620();
static V w620(V *E, int n, const V *A);
static V b621(V *E);
static V w621(V *E, int n, const V *A);
static V b609(V *E, V nobody_3926);
static V w609(V *E, int n, const V *A);
static bool b622(V *E);
static V w622(V *E, int n, const V *A);
static V b623(V *E);
static V w623(V *E, int n, const V *A);
static V b624(V *E);
static V w624(V *E, int n, const V *A);
static V b625(V *E);
static V w625(V *E, int n, const V *A);
static V b574(V api_3884);
static V w574(V *E, int n, const V *A);
static void s626(void);
static __attribute__((noinline)) V part1(void) { return js_objlit(KT[6], Vs({ js_objlit(KT[5], Vs({ js_objlit(KT[4], Vs({ S(W[7]), js_arr(nullptr, 0), js_objlit(KT[3], Vs({ S(W[8]), S(W[9]), S(W[10]), S(W[11]), S(W[12]), S(W[13]), S(W[14]), S(W[15]), js_objlit(KT[1], Vs({ S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]), S(W[23]), S(W[24]) }), 9), js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[38]), S(W[39]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2), js_arr(Vs({ S(W[41]), S(W[30]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2) }), 6) }), 10) }), 3) }), 1) }), 1); }
static __attribute__((noinline)) V part2(void) { return js_objlit(KT[24], Vs({ js_objlit(KT[18], Vs({ N(0.35f), N(0.35f), N(0.52f), N((float)(1)), N(0.35f), N(0.13f) }), 6), js_objlit(KT[19], Vs({ N(0.75f), N((-0.86f)), N(0.1f), N(0.5f), N(0.5f), N((-0.1f)), N(0.45f) }), 7), js_objlit(KT[20], Vs({ N((-0.54f)), N(0.38f), N(0.3f), N(0.3f), N(1.15f), N((float)(1)), N(0.5f) }), 7), js_objlit(KT[21], Vs({ N(0.2f), N(0.2f), N(0.5f), N(0.36f), N(0.21f), N(0.8f), N((-0.55f)) }), 7), js_objlit(KT[22], Vs({ N(0.1f), N(0.1f), N(0.7f), N((float)(0)) }), 4), js_objlit(KT[23], Vs({ N((-0.25f)), N(0.55f), N((-0.32f)), N(0.4f), N(0.22f), N((float)(0)), N(0.32f), N(0.1f) }), 8) }), 6); }
static __attribute__((noinline)) V part3(void) { return js_objlit(KT[28], Vs({ N((float)(15)), N((float)(45)), N((float)(13)), N((float)(54)), N(1.2f), N(0.0667f), N(0.45f), N(0.42f), js_objlit(KT[9], Vs({ N(2.3f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[10], Vs({ N(2.9f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[11], Vs({ N((-1.5f)), N((-1.6f)), N(0.72f), N(0.82f), N(0.26f), N(0.1f), N(0.27f), N(0.75f), N(0.55f), N(0.35f), N(0.15f) }), 11), js_objlit(KT[12], Vs({ js_arr(Vs({ N(0.1f), N(0.5f), N(0.92f) }), 3), js_arr(Vs({ N(0.2f), N(0.26f), N(0.31f) }), 3), js_arr(Vs({ N(0.16f), N(0.19f), N(0.21f) }), 3), js_arr(Vs({ N(0.06f), N(0.032f) }), 2), js_arr(Vs({ N(0.72f), N((float)(1)) }), 2), N(0.1f) }), 6), js_objlit(KT[13], Vs({ N(1.06f), N(0.225f) }), 2), js_objlit(KT[14], Vs({ N(2.1f), N(2.4f), N(0.62f), N(0.18f), N(0.35f) }), 5), js_objlit(KT[15], Vs({ N((float)(0)), N((float)(0)), N(0.75f), N(0.35f), N((float)(0)) }), 5), js_objlit(KT[15], Vs({ N((-0.2f)), N((-0.2f)), N(0.3f), N(0.1f), N(0.12f) }), 5), js_objlit(KT[16], Vs({ N(0.62f), js_arr(Vs({ N((-0.35f)), N(0.35f) }), 2) }), 2), js_objlit(KT[17], Vs({ N(0.1f), N(1.3f) }), 2), part2(), js_objlit(KT[26], Vs({ js_arr(Vs({ js_arr(Vs({ N(0.6f), js_objlit(KT[25], Vs({ N(0.95f), N((float)(1)) }), 2) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[25], Vs({ N(0.5f), N((float)(0)) }), 2) }), 2) }), 2), js_arr(Vs({ N((float)(5000)), N((float)(12000)) }), 2), js_arr(Vs({ N((float)(1800)), N((float)(3500)) }), 2), N((float)(5)) }), 4), N((float)(11)), N((float)(20)), js_objlit(KT[27], Vs({ N((float)(56)), N((float)(58)), N((float)(44)), N((float)(11)), N((float)(46)), N(5.3f), N((float)(26)), N((float)(7)), N((float)(14)), N(1.5f), N((float)(3)), N(0.35f), N((float)(8)), N((float)(2600)), N((float)(6)) }), 15) }), 23); }
static __attribute__((noinline)) V part5(void) { return js_arr(Vs({ js_arr(Vs({ N(0.06f), N(0.42f) }), 2), js_arr(Vs({ N(0.1058f), N(0.4018f) }), 2), js_arr(Vs({ N(0.1531f), N(0.378f) }), 2), js_arr(Vs({ N(0.2019f), N(0.3495f) }), 2), js_arr(Vs({ N(0.2519f), N(0.3174f) }), 2), js_arr(Vs({ N(0.3029f), N(0.2826f) }), 2), js_arr(Vs({ N(0.355f), N(0.2462f) }), 2), js_arr(Vs({ N(0.4079f), N(0.2092f) }), 2), js_arr(Vs({ N(0.4615f), N(0.1726f) }), 2), js_arr(Vs({ N(0.5156f), N(0.1373f) }), 2), js_arr(Vs({ N(0.5702f), N(0.1045f) }), 2), js_arr(Vs({ N(0.625f), N(0.075f) }), 2), js_arr(Vs({ N(0.68f), N(0.05f) }), 2), js_arr(Vs({ N(0.7235f), N(0.036f) }), 2), js_arr(Vs({ N(0.7639f), N(0.0287f) }), 2), js_arr(Vs({ N(0.8011f), N(0.0277f) }), 2), js_arr(Vs({ N(0.8348f), N(0.0326f) }), 2), js_arr(Vs({ N(0.8649f), N(0.0431f) }), 2), js_arr(Vs({ N(0.8912f), N(0.0587f) }), 2), js_arr(Vs({ N(0.9136f), N(0.0792f) }), 2), js_arr(Vs({ N(0.9319f), N(0.1041f) }), 2), js_arr(Vs({ N(0.9458f), N(0.133f) }), 2), js_arr(Vs({ N(0.9552f), N(0.1655f) }), 2), js_arr(Vs({ N(0.96f), N(0.2013f) }), 2), js_arr(Vs({ N(0.96f), N(0.24f) }), 2), js_arr(Vs({ N(0.9554f), N(0.2796f) }), 2), js_arr(Vs({ N(0.9517f), N(0.3185f) }), 2), js_arr(Vs({ N(0.9489f), N(0.3569f) }), 2), js_arr(Vs({ N(0.947f), N(0.3948f) }), 2), js_arr(Vs({ N(0.9461f), N(0.4325f) }), 2), js_arr(Vs({ N(0.9462f), N(0.47f) }), 2), js_arr(Vs({ N(0.9474f), N(0.5075f) }), 2), js_arr(Vs({ N(0.9496f), N(0.5452f) }), 2), js_arr(Vs({ N(0.953f), N(0.5831f) }), 2), js_arr(Vs({ N(0.9575f), N(0.6215f) }), 2), js_arr(Vs({ N(0.9631f), N(0.6604f) }), 2), js_arr(Vs({ N(0.97f), N(0.7f) }), 2), js_arr(Vs({ N(0.9721f), N(0.7406f) }), 2), js_arr(Vs({ N(0.9687f), N(0.7772f) }), 2), js_arr(Vs({ N(0.96f), N(0.8097f) }), 2), js_arr(Vs({ N(0.9463f), N(0.8378f) }), 2), js_arr(Vs({ N(0.9279f), N(0.8613f) }), 2), js_arr(Vs({ N(0.905f), N(0.88f) }), 2), js_arr(Vs({ N(0.878f), N(0.8937f) }), 2), js_arr(Vs({ N(0.847f), N(0.9022f) }), 2), js_arr(Vs({ N(0.8125f), N(0.9053f) }), 2), js_arr(Vs({ N(0.7746f), N(0.9028f) }), 2), js_arr(Vs({ N(0.7337f), N(0.8944f) }), 2), js_arr(Vs({ N(0.69f), N(0.88f) }), 2), js_arr(Vs({ N(0.6327f), N(0.8534f) }), 2), js_arr(Vs({ N(0.576f), N(0.8243f) }), 2), js_arr(Vs({ N(0.5198f), N(0.7931f) }), 2), js_arr(Vs({ N(0.4644f), N(0.7607f) }), 2), js_arr(Vs({ N(0.4099f), N(0.7278f) }), 2), js_arr(Vs({ N(0.3563f), N(0.695f) }), 2), js_arr(Vs({ N(0.3037f), N(0.663f) }), 2), js_arr(Vs({ N(0.2522f), N(0.6326f) }), 2), js_arr(Vs({ N(0.202f), N(0.6044f) }), 2), js_arr(Vs({ N(0.1532f), N(0.5791f) }), 2), js_arr(Vs({ N(0.1058f), N(0.5574f) }), 2), js_arr(Vs({ N(0.06f), N(0.54f) }), 2) }), 61); }
static __attribute__((noinline)) V part6(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[180]), S(W[181]), S(W[182]), S(W[183]), part5() }), 6); }
static __attribute__((noinline)) V part7(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.25f) }), 2), js_arr(Vs({ N(0.0404f), N(0.2515f) }), 2), js_arr(Vs({ N(0.0768f), N(0.2559f) }), 2), js_arr(Vs({ N(0.1092f), N(0.2634f) }), 2), js_arr(Vs({ N(0.1378f), N(0.2741f) }), 2), js_arr(Vs({ N(0.1626f), N(0.2879f) }), 2), js_arr(Vs({ N(0.1837f), N(0.305f) }), 2), js_arr(Vs({ N(0.2014f), N(0.3254f) }), 2), js_arr(Vs({ N(0.2156f), N(0.3493f) }), 2), js_arr(Vs({ N(0.2264f), N(0.3766f) }), 2), js_arr(Vs({ N(0.234f), N(0.4074f) }), 2), js_arr(Vs({ N(0.2385f), N(0.4419f) }), 2), js_arr(Vs({ N(0.24f), N(0.48f) }), 2), js_arr(Vs({ N(0.2385f), N(0.5181f) }), 2), js_arr(Vs({ N(0.234f), N(0.5526f) }), 2), js_arr(Vs({ N(0.2264f), N(0.5834f) }), 2), js_arr(Vs({ N(0.2156f), N(0.6107f) }), 2), js_arr(Vs({ N(0.2014f), N(0.6346f) }), 2), js_arr(Vs({ N(0.1837f), N(0.655f) }), 2), js_arr(Vs({ N(0.1626f), N(0.6721f) }), 2), js_arr(Vs({ N(0.1378f), N(0.6859f) }), 2), js_arr(Vs({ N(0.1092f), N(0.6966f) }), 2), js_arr(Vs({ N(0.0768f), N(0.7041f) }), 2), js_arr(Vs({ N(0.0404f), N(0.7085f) }), 2), js_arr(Vs({ N((float)(0)), N(0.71f) }), 2) }), 25); }
static __attribute__((noinline)) V part8(void) { return js_objlit(KT[34], Vs({ S(W[171]), S(W[180]), S(W[189]), S(W[182]), S(W[183]), part7() }), 6); }
static __attribute__((noinline)) V part9(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.917f)), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.479f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.984f)), N((-1.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.104f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.917f)), N((-0.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.895f)), N((-1.287f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.84f)), N((-1.624f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.752f)), N((-1.926f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.631f)), N((-2.195f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.531f)), N((-2.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.417f)), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.356f)), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.28f)), N((-2.303f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.189f)), N((-2.227f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.042f)), N((-2.435f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.973f)), N((-2.65f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.876f)), N((-2.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.75f)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.703f)), N((-2.759f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.632f)), N((-2.616f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.537f)), N((-2.488f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.417f)), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.348f)), N((-2.617f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.255f)), N((-2.802f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.139f)), N((-2.93f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-1))), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N((-0.967f)), N((-2.79f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.901f)), N((-2.595f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.801f)), N((-2.415f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.667f)), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.609f)), N((-2.544f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.521f)), N((-2.781f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.401f)), N((-2.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-3.083f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.194f)), N((-2.878f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.105f)), N((-2.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.015f), N((-2.524f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.167f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.224f), N((-2.571f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.299f), N((-2.712f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.391f), N((-2.8f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-2.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.541f), N((-2.655f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.61f), N((-2.491f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.708f), N((-2.342f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-2.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.893f), N((-2.492f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-2.719f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.101f), N((-2.888f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.21f), N((-2.977f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.25f), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N(1.355f), N((-2.753f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.472f), N((-2.581f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.62f), N((-2.431f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.75f), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.78f), N((-2.556f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.831f), N((-2.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.905f), N((-2.847f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(2)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.038f), N((-2.728f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.107f), N((-2.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.205f), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.382f), N((-2.389f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.44f), N((-2.477f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.507f), N((-2.514f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.545f), N((-2.108f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.573f), N((-1.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.67f), N((-1.358f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((float)((-1))), N((float)(0)) }), 3), js_arr(Vs({ N(2.821f), N((-1.38f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.848f), N((-1.535f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-1.623f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.109f), N((-1.705f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.271f), N((-1.788f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.401f), N((-1.914f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.5f), N((-2.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.279f), N((-2.229f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.094f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.945f), N((-2.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((-2.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.096f), N((-2.749f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.208f), N((-2.811f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.308f), N((-2.887f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.396f), N((-2.978f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.471f), N((-3.082f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.583f), N((-3.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.255f), N((-3.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.938f), N((-3.344f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.63f), N((-3.404f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-3.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.503f), N((-3.57f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.654f), N((-3.656f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.786f), N((-3.758f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.9f), N((-3.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.995f), N((-4.008f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-4.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.128f), N((-4.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.81f), N((-4.31f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.427f), N((-4.177f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.018f), N((-4.102f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.583f), N((-4.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.76f), N((-4.217f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.909f), N((-4.362f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.033f), N((-4.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.129f), N((-4.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.199f), N((-4.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.243f), N((-5.071f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.26f), N((-5.279f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.25f), N((-5.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.111f), N((-5.314f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.956f), N((-5.143f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.783f), N((-4.986f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.594f), N((-4.844f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.387f), N((-4.715f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.164f), N((-4.602f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.924f), N((-4.502f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.667f), N((-4.417f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.786f), N((-4.593f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.877f), N((-4.773f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.94f), N((-4.956f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.975f), N((-5.142f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-5.331f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.96f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.911f), N((-5.718f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-5.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.775f), N((-5.717f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.695f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.593f), N((-5.337f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.469f), N((-5.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.322f), N((-4.982f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.154f), N((-4.815f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.037f)), N((-4.654f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.89f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.3f)), N((-5.242f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.375f)), N((-5.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.475f)), N((-5.556f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.6f)), N((-5.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.75f)), N((-5.833f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.72f)), N((-5.66f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.714f)), N((-5.482f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.73f)), N((-5.3f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.771f)), N((-5.115f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.835f)), N((-4.925f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.922f)), N((-4.732f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.167f)), N((-4.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.216f)), N((-4.518f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.283f)), N((-4.686f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.37f)), N((-4.837f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.475f)), N((-4.971f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.599f)), N((-5.087f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.742f)), N((-5.186f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.903f)), N((-5.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-5.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((-5.208f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.938f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.76f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.588f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((float)((-4))), N((float)(0)) }), 3), js_arr(Vs({ N((-2.097f)), N((-4.144f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.205f)), N((-4.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.324f)), N((-4.371f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.454f)), N((-4.454f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.595f)), N((-4.517f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.747f)), N((-4.559f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.91f)), N((-4.582f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.083f)), N((-4.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-4.497f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.87f)), N((-4.393f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.79f)), N((-4.273f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.729f)), N((-4.135f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.686f)), N((-3.981f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.661f)), N((-3.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.667f)), N((-3.417f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.877f)), N((-3.561f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.1f)), N((-3.637f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.335f)), N((-3.645f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-3.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.456f)), N((-3.527f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.344f)), N((-3.451f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.247f)), N((-3.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-3.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.102f)), N((-3.105f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.052f)), N((-2.951f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-3))), N((-2.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.174f)), N((-2.586f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.329f)), N((-2.546f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.466f)), N((-2.461f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.464f)), N((-2.323f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.354f)), N((-2.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.255f)), N((-2.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.089f)), N((-2.073f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.021f)), N((-1.958f)), N((float)(0)) }), 3) }), 204); }
static __attribute__((noinline)) V part10(void) { return js_objlit(KT[35], Vs({ S(W[174]), S(W[180]), S(W[190]), S(W[183]), part9() }), 5); }
static __attribute__((noinline)) V part11(void) { return js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33); }
static __attribute__((noinline)) V part12(void) { return js_objlit(KT[36], Vs({ S(W[172]), S(W[109]), S(W[190]), S(W[182]), N(0.7f), part11() }), 6); }
static __attribute__((noinline)) V part13(void) { return js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33); }
static __attribute__((noinline)) V part14(void) { return js_objlit(KT[36], Vs({ S(W[172]), S(W[109]), S(W[190]), S(W[183]), N(0.375f), part13() }), 6); }
static __attribute__((noinline)) V part15(void) { return js_arr(Vs({ js_arr(Vs({ N((-4.8f)), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N(0.302f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N((-4.8f)), N(0.771f), N((float)(2)) }), 3) }), 19); }
static __attribute__((noinline)) V part16(void) { return js_objlit(KT[35], Vs({ S(W[192]), S(W[180]), S(W[190]), S(W[182]), part15() }), 5); }
static __attribute__((noinline)) V part17(void) { return js_arr(Vs({ js_arr(Vs({ N(2.583f), N((-0.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.717f), N((-0.713f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-0.855f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-0.926f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N((-0.929f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.442f), N((-0.867f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.596f), N((-0.741f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.708f), N((-0.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.765f), N((-0.305f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.75f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(3.689f), N(0.253f), N((float)(0)) }), 3), js_arr(Vs({ N(3.599f), N(0.444f), N((float)(0)) }), 3), js_arr(Vs({ N(3.49f), N(0.594f), N((float)(0)) }), 3), js_arr(Vs({ N(3.373f), N(0.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N(0.851f), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(3.066f), N(1.126f), N((float)(0)) }), 3), js_arr(Vs({ N(2.941f), N(1.176f), N((float)(0)) }), 3), js_arr(Vs({ N(2.812f), N(1.156f), N((float)(0)) }), 3), js_arr(Vs({ N(2.698f), N(1.074f), N((float)(0)) }), 3), js_arr(Vs({ N(2.615f), N(0.936f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(0.75f), N((float)(0)) }), 3) }), 22); }
static __attribute__((noinline)) V part18(void) { return js_objlit(KT[36], Vs({ S(W[175]), S(W[109]), S(W[181]), S(W[183]), N(0.21f), part17() }), 6); }
static __attribute__((noinline)) V part19(void) { return js_arr(Vs({ js_arr(Vs({ N(4.667f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N((-0.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.667f), N((-0.833f)), N((float)(0)) }), 3) }), 28); }
static __attribute__((noinline)) V part20(void) { return js_objlit(KT[35], Vs({ S(W[172]), S(W[180]), S(W[181]), S(W[182]), part19() }), 5); }
static __attribute__((noinline)) V part21(void) { return js_arr(Vs({ js_arr(Vs({ N(4.542f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N((-0.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.542f), N((-0.875f)), N((float)(0)) }), 3) }), 28); }
static __attribute__((noinline)) V part22(void) { return js_objlit(KT[35], Vs({ S(W[172]), S(W[180]), S(W[181]), S(W[183]), part21() }), 5); }
static __attribute__((noinline)) V part23(void) { return js_arr(Vs({ js_arr(Vs({ N(2.958f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-1.062f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.958f), N((-1.062f)), N((float)(0)) }), 3) }), 20); }
static __attribute__((noinline)) V part24(void) { return js_objlit(KT[35], Vs({ S(W[172]), S(W[180]), S(W[181]), S(W[183]), part23() }), 5); }
static __attribute__((noinline)) V part25(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27); }
static __attribute__((noinline)) V part26(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[183]), part25() }), 5); }
static __attribute__((noinline)) V part27(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27); }
static __attribute__((noinline)) V part28(void) { return js_objlit(KT[36], Vs({ S(W[173]), S(W[109]), S(W[190]), S(W[183]), N(0.25f), part27() }), 6); }
static __attribute__((noinline)) V part29(void) { return js_arr(Vs({ js_arr(Vs({ N(0.208f), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.208f)), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.549f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.549f)), N((float)(2)) }), 3) }), 14); }
static __attribute__((noinline)) V part30(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[183]), part29() }), 5); }
static __attribute__((noinline)) V part31(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-1.271f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.483f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.228f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.483f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-1.271f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part32(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[182]), part31() }), 5); }
static __attribute__((noinline)) V part33(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.31f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-1.319f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.435f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.18f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.435f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-1.319f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part34(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[183]), part33() }), 5); }
static __attribute__((noinline)) V part35(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-1.371f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.381f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.126f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.381f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-1.371f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part36(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[182]), part35() }), 5); }
static __attribute__((noinline)) V part37(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.272f)), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.225f)), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.174f)), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.118f)), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.059f)), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.585f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.059f), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.118f), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.174f), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.225f), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.272f), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.24f), N((-1.449f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.205f), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.127f), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.086f), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.043f), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.043f)), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.086f)), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.127f)), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.205f)), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.24f)), N((-1.449f)), N((float)(2)) }), 3) }), 24); }
static __attribute__((noinline)) V part38(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[183]), part37() }), 5); }
static __attribute__((noinline)) V part39(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3) }), 37); }
static __attribute__((noinline)) V part40(void) { return js_objlit(KT[36], Vs({ S(W[173]), S(W[109]), S(W[190]), S(W[182]), N(0.46f), part39() }), 6); }
static __attribute__((noinline)) V part41(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3) }), 36); }
static __attribute__((noinline)) V part42(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[182]), part41() }), 5); }
static __attribute__((noinline)) V part43(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.927f)), N(0.452f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.624f)), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.271f)), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.872f)), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.436f)), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.972f)), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.491f)), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.01f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.491f), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.972f), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N(1.436f), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N(1.872f), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N(2.271f), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N(2.624f), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N(2.948f), N(0.458f), N((float)(2)) }), 3), js_arr(Vs({ N(2.97f), N(0.457f), N((float)(2)) }), 3), js_arr(Vs({ N(3.01f), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N(3.036f), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N(3.041f), N(0.383f), N((float)(2)) }), 3), js_arr(Vs({ N(3.034f), N(0.34f), N((float)(2)) }), 3), js_arr(Vs({ N(2.934f), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N(2.767f), N((-0.1f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.566f), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.327f), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.055f), N((-0.581f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.755f), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.432f), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.095f), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.734f), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.368f), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.002f)), N((-0.958f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.368f)), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.734f)), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.095f)), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.432f)), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.755f)), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.063f)), N((-0.577f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.327f)), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.566f)), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.777f)), N((-0.088f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.934f)), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.041f)), N(0.361f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.036f)), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.01f)), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.97f)), N(0.457f), N((float)(2)) }), 3) }), 45); }
static __attribute__((noinline)) V part44(void) { return js_objlit(KT[35], Vs({ S(W[173]), S(W[180]), S(W[190]), S(W[193]), part43() }), 5); }
static __attribute__((noinline)) V part45(void) { return js_arr(Vs({ part6(), part8(), part10(), js_objlit(KT[35], Vs({ S(W[191]), S(W[180]), S(W[181]), S(W[182]), js_arr(Vs({ js_arr(Vs({ N(2.37f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N(3.4f), N((float)(2)) }), 3), js_arr(Vs({ N(2.37f), N(3.4f), N((float)(2)) }), 3) }), 4) }), 5), part12(), part14(), part16(), part18(), part20(), part22(), part24(), part26(), part28(), part30(), part32(), part34(), part36(), part38(), part40(), part42(), part44() }), 21); }
static __attribute__((noinline)) V part47(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2), js_arr(Vs({ N((-0.524f)), N((-0.281f)) }), 2), js_arr(Vs({ N((-0.598f)), N((-0.575f)) }), 2), js_arr(Vs({ N((-0.478f)), N((-0.708f)) }), 2), js_arr(Vs({ N((-0.308f)), N((-0.653f)) }), 2), js_arr(Vs({ N((-0.225f)), N((-0.362f)) }), 2), js_arr(Vs({ N((-0.148f)), N((-0.136f)) }), 2), js_arr(Vs({ N((-0.13f)), N((-0.453f)) }), 2), js_arr(Vs({ N((-0.119f)), N((-0.807f)) }), 2), js_arr(Vs({ N(0.038f), N((-0.905f)) }), 2), js_arr(Vs({ N(0.192f), N((-0.802f)) }), 2), js_arr(Vs({ N(0.19f), N((-0.447f)) }), 2), js_arr(Vs({ N(0.196f), N((-0.116f)) }), 2), js_arr(Vs({ N(0.36f), N((-0.571f)) }), 2), js_arr(Vs({ N(0.527f), N((-0.619f)) }), 2), js_arr(Vs({ N(0.639f), N((-0.486f)) }), 2), js_arr(Vs({ N(0.561f), N((-0.216f)) }), 2), js_arr(Vs({ N(0.515f), N(0.25f) }), 2), js_arr(Vs({ N(0.37f), N(0.54f) }), 2), js_arr(Vs({ N(0.08f), N(0.655f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.6f) }), 2), js_arr(Vs({ N((-0.38f)), N(0.45f) }), 2), js_arr(Vs({ N((-0.824f)), N(0.117f) }), 2), js_arr(Vs({ N((-0.833f)), N((-0.05f)) }), 2), js_arr(Vs({ N((-0.683f)), N((-0.126f)) }), 2), js_arr(Vs({ N((-0.45f)), N(0.02f) }), 2), js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2) }), 27); }
static __attribute__((noinline)) V part48(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.35f)), N((float)(0)) }), 2), js_arr(Vs({ N((-0.335f)), N((-0.07f)) }), 2), js_arr(Vs({ N((-0.3f)), N((-0.13f)) }), 2), js_arr(Vs({ N((-0.25f)), N((-0.18f)) }), 2), js_arr(Vs({ N((-0.19f)), N((-0.213f)) }), 2), js_arr(Vs({ N((-0.125f)), N((-0.23f)) }), 2), js_arr(Vs({ N((-0.06f)), N((-0.236f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27); }
static __attribute__((noinline)) V part49(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.303f)), N((-0.185f)) }), 2), js_arr(Vs({ N((-0.289f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.274f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.17f)), N((-1.147f)) }), 2), js_arr(Vs({ N((-0.067f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.059f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.052f)), N((-0.215f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27); }
static __attribute__((noinline)) V part50(void) { return js_objlit(KT[38], Vs({ part47(), part48(), part49(), js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N(0.081f), N((-0.007f)) }), 2), js_arr(Vs({ N(0.111f), N(0.141f) }), 2) }), 2), js_arr(Vs({ js_arr(Vs({ N(0.259f), N(0.052f) }), 2), js_arr(Vs({ N(0.259f), N(0.185f) }), 2) }), 2) }), 2), N(0.115f), N(1.36f) }), 6); }
static __attribute__((noinline)) V part51(void) { return js_objlit(KT[49], Vs({ N((-0.76f)), N((float)(23)), js_objlit(KT[40], Vs({ js_arr(Vs({ N((-0.52f)), N((-0.225f)), N(0.07f), N(0.365f) }), 4), js_arr(Vs({ N(0.29f), N((float)(45)), N(0.45f) }), 3), js_arr(Vs({ N(0.07f), N(0.012f) }), 2), N((-0.38f)), N(0.38f), N(0.74f), N((float)(20)), N(0.055f), N(0.32f), N(0.72f) }), 10), js_objlit(KT[43], Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3), N(0.655f), N((float)(20)), N(0.55f), N((float)(2)), N(0.4f), js_objlit(KT[41], Vs({ js_arr(Vs({ N(0.32f), N(0.5f) }), 2), js_arr(Vs({ N(0.62f), N(0.82f) }), 2), js_arr(Vs({ N(0.44f), N(0.24f) }), 2), N((float)(1)) }), 4), js_arr(Vs({ N(0.016f), N(0.07f) }), 2), N(0.35f), N(0.16f), N(0.3f), N(1.3f), N((float)(11)), js_objlit(KT[42], Vs({ N(0.87f), N(0.2f), N((float)(16)), N(0.75f), N(0.79f), js_arr(Vs({ N(0.036f), N(0.018f), N(0.012f) }), 3), N(0.075f) }), 7) }), 14), js_objlit(KT[44], Vs({ js_arr(Vs({ N((float)(0)), N((-0.13f)), N(0.62f) }), 3), js_arr(Vs({ js_arr(Vs({ N((-0.33f)), N(0.66f), N(0.2f) }), 3), js_arr(Vs({ N(0.24f), N(0.63f), N(0.26f) }), 3) }), 2), js_arr(Vs({ N(0.4f), N((float)(1)) }), 2) }), 3), js_objlit(KT[45], Vs({ N(1.15f), N(1.5f), N(1.3f) }), 3), js_objlit(KT[46], Vs({ js_arr(Vs({ N(0.08f), N(0.06f), N(0.72f) }), 3), js_arr(Vs({ N((-0.39f)), N(0.05f), N((float)(1)), N((float)(22)) }), 4), js_arr(Vs({ N(0.75f), N((-0.85f)), N(0.1f) }), 3), N(1.42f), N((float)(20)), N((float)(3)), N(1.15f) }), 7), js_arr(Vs({ N((float)(0)), N(0.12f), N(0.7f), N((float)(24)) }), 4), js_objlit(KT[47], Vs({ N(0.5f), N((float)(9)) }), 2), js_objlit(KT[48], Vs({ N(1.5f), N(0.15f), N(0.17f), N(0.34f), N(0.09f) }), 5) }), 10); }
/* the script avatar-shared.js */
static void s2(void) {
set(js_global("window"), W[6], js_objlit(KT[0], Vs({ S(W[0]), S(W[1]), S(W[2]) }), 3), &C[0]);
set(js_global("window"), W[56], part1(), &C[1]);
set(js_global("window"), W[252], js_objlit(KT[50], Vs({ js_objlit(KT[7], Vs({ N((-0.86f)), N(0.122f), N(0.072f), N(0.52f), N(0.115f), N((-0.725f)), N(0.076f), N(1.82f), N((-2.455f)), js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4), N(0.595f), N(0.146f), N(0.074f), N((-0.76f)), js_arr(Vs({ N((-0.06f)), N(0.33f) }), 2), N(0.19f), N(0.2f), N((float)(360)), N(0.5f), js_arr(Vs({ N((-0.76f)), N((-0.4f)) }), 2), N(0.06f), N(0.064f), N(0.2f), N(0.45f), N(0.82f), N(0.55f), N(0.092f), N(2.6f), N(0.07f), N(1.06f), N(1.8f), N((float)(4)) }), 32), js_objlit(KT[8], Vs({ N(0.42f), N(0.3f), N(0.24f), N((-0.02f)), N(0.46f) }), 5), part3(), js_objlit(KT[29], Vs({ N((-1.25f)), N(0.12f), N(0.8f), N(1.02f), js_arr(Vs({ N(0.08f), N(0.19f) }), 2), N(0.87f), N(0.8f), N((float)(160)), N((float)(200)), N((float)(1500)), N((float)(280)) }), 11), js_objlit(KT[37], Vs({ js_arr(Vs({ S(W[171]), S(W[172]), S(W[173]), S(W[174]), S(W[175]) }), 5), js_objlit(KT[30], Vs({ N((-2.4f)), N(0.1f), js_arr(Vs({ NUL_(), NUL_(), N(0.17f), N(1.52f), N(1.55f), N(1.6f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.6f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.63f), N(1.57f), N(1.55f), N(1.5f), NUL_(), NUL_(), NUL_() }), 49), js_arr(Vs({ NUL_(), NUL_(), N(0.8f), N(0.72f), N(0.68f), N(0.72f), N(1.07f), N((float)(1)), N(0.93f), N(0.95f), N(1.18f), N(1.13f), N((float)(1)), N((float)(1)), N(0.97f), N(0.95f), N(0.93f), N(0.85f), N(0.8f), N(0.7f), N(0.57f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(0.63f), N(0.72f), N(0.82f), N(0.88f), N(0.93f), N(0.95f), N(0.97f), N((float)(1)), N((float)(1)), N(1.18f), N(0.97f), N(0.95f), N(0.93f), N(1.02f), N(1.1f), N(0.7f), N(0.7f), N(0.75f), N(0.78f), NUL_(), NUL_() }), 49), js_arr(Vs({ N(4.4f), N(4.35f), N(4.25f), N(4.13f), N(5.3f), N(5.25f), N(5.2f), N(5.15f), N(5.08f), N(4.97f), N(4.85f), N(4.7f), N(4.4f), N(4.45f), N(4.63f), N(4.8f), N(5.08f), N(5.78f), N(5.67f), N(5.58f), N(5.42f), N(5.2f), N(4.55f), N(4.63f), N(4.7f), N(4.78f), N(4.88f), N(4.97f), N(5.1f), N(5.22f), N(5.38f), N(5.58f), N(5.85f), N(5.7f), N(4.53f), N(4.58f), N(4.63f), N(4.67f), N(4.72f), N(4.8f), N(4.85f), N(4.92f), N(5.03f), N(5.1f), N(5.2f), N(5.33f), N(5.45f), N(4.15f), N(4.17f) }), 49), js_arr(Vs({ N(3.67f), N(3.75f), N(3.83f), N(3.9f), N(3.95f), N(4.03f), N(4.08f), N(4.13f), N(4.17f), N(4.2f), N(4.25f), N(4.28f), N(4.33f), N(4.35f), N(4.38f), N(4.4f), N(4.42f), N(4.45f), N(4.45f), N(4.47f), N(4.47f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.47f), N(4.47f), N(4.45f), N(4.42f), N(4.4f), N(4.4f), N(4.38f), N(4.35f), N(4.3f), N(4.28f), N(4.25f), N(4.2f), N(4.15f), N(4.1f), N(4.05f), N((float)(4)), N(3.95f), N(3.88f), N(3.83f), N(3.73f), N(3.65f) }), 49), js_arr(Vs({ N(1.55f), N(1.65f), N(1.75f), N(1.85f), N(1.93f), N((float)(2)), N(2.05f), N(2.1f), N(2.15f), N(2.2f), N(2.25f), N(2.28f), N(2.33f), N(2.35f), N(2.38f), N(2.4f), N(2.42f), N(2.45f), N(2.45f), N(2.48f), N(2.48f), N(2.5f), N(2.55f), N(2.65f), N(2.67f), N(2.63f), N(2.5f), N(2.5f), N(2.48f), N(2.48f), N(2.45f), N(2.45f), N(2.42f), N(2.4f), N(2.38f), N(2.35f), N(2.3f), N(2.28f), N(2.22f), N(2.2f), N(2.15f), N(2.1f), N(2.05f), N(1.97f), N(1.9f), N(1.82f), N(1.72f), N(1.62f), N(1.5f) }), 49) }), 7), N((float)(21)), N(0.17f), N((float)(126)), N(0.5f), N(4.52f), N(5.95f), N(0.95f), N(0.24f), js_objlit(KT[31], Vs({ N(3.5f), N(2.8f), N(1.95f), N(1.55f), N(2.7f), N(2.95f), N(0.5f) }), 7), js_objlit(KT[32], Vs({ N(3.05f), N(0.22f), N(2.55f), N(2.4f) }), 4), js_objlit(KT[33], Vs({ N(4.56f), N(3.9f), N(3.1f), N(3.62f) }), 4), part45() }), 14), part50(), js_objlit(KT[39], Vs({ N((float)(150)), N((float)(8)), N(0.18f), N((float)(5)), N((float)(13)), N((float)(200)), N((float)((-130))), N((float)((-153))), N((float)(11)), N((float)(22)) }), 10), part51() }), 8), &C[2]);

}
/* self, circle-face.js:13 */
static V b9(V *E, float dt_57, V can_58) {
if ((!tru(can_58) || !tru(get(js_call(E[0].o->v[0], 0, nullptr), W[94], &C[3])))) { set(E[1].o->v[0], W[106], val((-1)), &C[4]);
set(E[1].o->v[0], W[206], val(0), &C[5]);
return UNDEF; }
({ V t_304 = E[1].o->v[0];  auto t_306 = js_add(get(t_304, W[253], &C[6]), (dt_57 * (float)(1000))); set(t_304, W[253], t_306, &C[6]); (void)0; });
if ((tru(get(E[1].o->v[0], W[206], &C[7])) && ((num(get(E[1].o->v[0], W[253], &C[8])) < num(get(E[1].o->v[0], W[206], &C[9])))))) { return UNDEF; }
if ((tru(get(E[1].o->v[0], W[206], &C[10])) && ((num(get(E[1].o->v[0], W[106], &C[11])) < (float)(0))))) { float r_59 = js_random(); (void)r_59;
set(E[1].o->v[0], W[106], val(0), &C[12]);
while ((((num(get(E[1].o->v[0], W[106], &C[13])) < (js_len(get(E[2].o->v[0], W[132], &C[14])) - (float)(1)))) && ((r_59 >= num(idx(idx(get(E[2].o->v[0], W[132], &C[15]), get(E[1].o->v[0], W[106], &C[16])), 0)))))) { r_59 -= num(idx(idx(get(E[2].o->v[0], W[132], &C[17]), ({ V t_307 = E[1].o->v[0];  float t_309 = num(get(t_307, W[106], &C[18])); set(t_307, W[106], N(t_309 + 1), &C[18]); t_309; })), 0)); } } else { set(E[1].o->v[0], W[106], val((-1)), &C[19]); }
set(E[1].o->v[0], W[253], val(0), &C[20]);
set(E[1].o->v[0], W[206], js_call(E[3].o->v[0], 1, Vs({ (((num(get(E[1].o->v[0], W[106], &C[21])) < (float)(0))) ? get(E[2].o->v[0], W[133], &C[22]) : get(E[2].o->v[0], W[134], &C[23])) })), &C[24]);
return UNDEF;
}
static V w9(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b9(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* place, circle-face.js:30 */
static V b24(V *E, V h_73, float k_74, V worn_75) {
V on_76 = (tru(worn_75) ? js_call(E[0].o->v[0], 0, nullptr) : js_arr(nullptr, 0)); (void)on_76;
V a_77 = js_call(E[1].o->v[0], 2, Vs({ h_73, on_76 })); (void)a_77;
V b_78 = js_call(E[2].o->v[0], 2, Vs({ h_73, on_76 })); (void)b_78;
float e_79 = mn(num(get(E[3].o->v[0], W[138], &C[25])), (num((tru(js_len(on_76)) ? get(E[4].o->v[0], W[139], &C[26]) : get(E[3].o->v[0], W[139], &C[27]))) / num(js_add(a_77, b_78)))); (void)e_79;
return js_objlit(KT[51], Vs({ N((e_79 * k_74)), N((mx(num(get(E[3].o->v[0], W[147], &C[28])), num(js_add(get(E[3].o->v[0], W[148], &C[29]), (num(a_77) * e_79)))) * k_74)) }), 2);
return UNDEF;
}
static V w24(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b24(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* a function, circle-face.js:42 */
static V b30(V *E, V p_108, float j_109) {
V t_310 = js_call(E[0], 2, Vs({ N((num(E[1]) * num(idx(p_108, 0)))), idx(p_108, 1) })); V X_110 = idx(t_310, 0); (void)X_110; V Y_111 = idx(t_310, 1); (void)Y_111;
float r_112 = (num(js_call(E[2].o->v[0], 3, Vs({ idx(get(E[3], W[87], &C[38]), 0), idx(get(E[3], W[87], &C[39]), 1), N((j_109 / (float)(36))) }))) * num(E[4])); (void)r_112;
(void)js_mcall(E[5], W[257], M_moveTo, 2, Vs({ js_add(X_110, r_112), Y_111 }));
(void)js_mcall(E[5], W[258], M_arc, 5, Vs({ X_110, Y_111, N(r_112), N((float)(0)), E[6].o->v[0] }));
return UNDEF;
}
static V w30(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b30(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-face.js:39 */
static V b29(V *E, float q_100, V i_101) {
V X_102 = js_call(E[0].o->v[0], 3, Vs({ N(sinf(q_100)), N((q_100 * 0.95f)), E[1] })); (void)X_102;
V m_103 = js_arr(Vs({ X_102, N(mx((-sqrtf(mx((float)(0), ((float)(1) - (num(X_102) * num(X_102)))))), num(js_call(E[2], 1, Vs({ X_102 }))))) }), 2); (void)m_103;
float l_104 = (num(((tru(E[3])) ? js_add(idx(get(E[4], W[29], &C[35]), i_101), get(E[4], W[109], &C[36])) : idx(get(E[4], W[107], &C[37]), i_101))) * num(E[5])); (void)l_104;
V d_105 = ((tru(E[3])) ? js_arr(Vs({ N(((0.05f + (0.35f * q_100)) * l_104)), N((0.95f * l_104)) }), 2) : js_arr(Vs({ N((sinf(q_100) * l_104)), N(((-cosf(q_100)) * l_104)) }), 2)); (void)d_105;
V a_106 = js_arr(Vs({ js_add(idx(m_103, 0), (num(idx(d_105, 0)) * 0.75f)), js_add(idx(m_103, 1), (num(idx(d_105, 1)) * 0.75f)) }), 2); (void)a_106;
V line_107 = js_call(E[6].o->v[0], 2, Vs({ js_arr(Vs({ m_103, a_106, js_arr(Vs({ js_add(js_add(idx(a_106, 0), (num(idx(d_105, 0)) * 0.05f)), (((tru(E[3])) ? 0.15f : 0.3f) * l_104)), N((num(js_add(idx(a_106, 1), (num(idx(d_105, 1)) * 0.05f))) - (((tru(E[3])) ? (float)(0) : 0.25f) * l_104))) }), 2) }), 3), N((float)(36)) })); (void)line_107;
(void)js_mcall(E[7], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(line_107, W[255], M_forEach, 1, Vs({ js_fn(w30, Vs({ E[8], val(num(E[9])), O(E[0].o), E[4], val(num(E[10])), E[7], O(E[11].o) }), 7) }));
(void)js_mcall(E[7], W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w29(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b29(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lashes, circle-face.js:36 */
static V b28(V *E, V x_89, V at_90, float e_91, float u_92, V shut_93, V lidY_94, V grow_95) {
V LASH_96 = get(E[0].o->v[0], W[92], &C[30]); (void)LASH_96;
float s_97 = mx((float)(0), mn((float)(1), ((num(shut_93) - num(idx(get(LASH_96, W[108], &C[31]), 0))) / (num(idx(get(LASH_96, W[108], &C[32]), 1)) - num(idx(get(LASH_96, W[108], &C[33]), 0)))))); (void)s_97;
bool down_98 = (s_97 > 0.5f); (void)down_98;
float k_99 = (fabsf((((float)(2) * s_97) - (float)(1))) * mx((float)(0), num(grow_95))); (void)k_99;
if (((k_99 < 0.08f))) { return UNDEF; }
(void)js_mcall(get(LASH_96, W[106], &C[34]), W[255], M_forEach, 1, Vs({ js_fn(w29, Vs({ O(E[1].o), shut_93, lidY_94, val(down_98), LASH_96, val(k_99), O(E[2].o), x_89, at_90, val(u_92), val(e_91), O(E[3].o) }), 12) }));
return UNDEF;
}
static V w28(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b28(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* arc, circle-face.js:48 */
static V b32(V *E, float d_122, V back_123) {
float r_124 = (((num(E[0]) * num(E[0])) + (d_122 * d_122)) / ((float)(2) * d_122)); (void)r_124;
float a_125 = atan2f(num(E[0]), (r_124 - d_122)); (void)a_125;
(void)js_mcall(E[1], W[258], M_arc, 6, Vs({ E[2], N((((num(E[3]) - num(E[4])) + d_122) - r_124)), N(r_124), N(((3.14159265f / (float)(2)) + (tru(back_123) ? (-a_125) : a_125))), N(((3.14159265f / (float)(2)) + (tru(back_123) ? a_125 : (-a_125)))), B((!tru(back_123))) }));
return UNDEF;
}
static V w32(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b32(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* smile, circle-face.js:47 */
static V b31(V g_113, V x_114, float y_115, float w_116, V s_117, V o_118, V line_119, V ink_120) {
V arc_121 = js_fn(w32, Vs({ val(w_116), g_113, x_114, val(y_115), s_117 }), 5); (void)arc_121;
(void)js_mcall(g_113, W[259], M_save, 0, nullptr);
set(g_113, W[262], ({ auto t_311 = S(W[260]); set(g_113, W[261], t_311, &C[40]); t_311; }), &C[41]);
set(g_113, W[263], line_119, &C[42]);
set(g_113, W[265], ({ auto t_312 = ink_120; set(g_113, W[264], t_312, &C[43]); t_312; }), &C[44]);
(void)js_mcall(g_113, W[256], M_beginPath, 0, nullptr);
(void)js_call(arc_121, 1, Vs({ s_117 }));
if (((num(o_118) > (0.02f * w_116)))) { (void)js_call(arc_121, 2, Vs({ js_add(s_117, o_118), B(true) }));
(void)js_mcall(g_113, W[266], M_closePath, 0, nullptr);
(void)js_mcall(g_113, W[180], M_fill, 0, nullptr); }
(void)js_mcall(g_113, W[267], M_stroke, 0, nullptr);
(void)js_mcall(g_113, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w31(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b31((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* a function, circle-face.js:54 */
static V b34(V *E, V q_143, V i_144) {
if (tru(i_144)) { (void)({ V t_316 = E[0]; V t_317 = ({ V t_318 = js_arr(nullptr, 0); js_push_all(t_318, q_143); t_318; }); js_mcall(t_316, W[272], M_lineTo, t_317.o->n, t_317.o->v); }); } else { (void)({ V t_319 = E[0]; V t_320 = ({ V t_321 = js_arr(nullptr, 0); js_push_all(t_321, q_143); t_321; }); js_mcall(t_319, W[257], M_moveTo, t_320.o->n, t_320.o->v); }); }
return UNDEF;
}
static V w34(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b34(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:54 */
static V b35(V *E, V q_145) {
return ({ V t_322 = E[0]; V t_323 = ({ V t_324 = js_arr(nullptr, 0); js_push_all(t_324, q_145); t_324; }); js_mcall(t_322, W[272], M_lineTo, t_323.o->n, t_323.o->v); });
}
static V w35(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b35(E, (n > 0 ? A[0] : UNDEF))); }
/* mouth, circle-face.js:51 */
static V b33(V *E, V x_126, V cx_127, V cy_128, float e_129, V p_130, V ink_131, V back_132, V w_133) {
if (w_133.t == T_UNDEF) w_133 = get(get(E[0].o->v[0], W[94], &C[45]), W[101], &C[46]); V T_134 = js_arr(nullptr, 0); (void)T_134;
V B_135 = js_arr(nullptr, 0); (void)B_135;
V wave_136 = ({ auto t_313 = get(p_130, W[121], &C[47]); tru(t_313) ? t_313 : N((float)(0)); }); (void)wave_136;
V tm_137 = ({ auto t_314 = get(p_130, W[269], &C[48]); tru(t_314) ? t_314 : N((float)(0)); }); (void)tm_137;
{ int i_138 = 0; (void)i_138; for (; ((i_138 <= 28)); i_138++) { float t_139 = (((float)(i_138) / (float)(14)) - (float)(1)); (void)t_139;
float b_140 = (((num(get(p_130, W[116], &C[49])) * num(get(get(E[0].o->v[0], W[94], &C[50]), W[111], &C[51]))) * (0.5f - (t_139 * t_139))) + (((num(wave_136) * sinf(((t_139 * (float)(8)) + (num(tm_137) * (float)(9))))) * ((float)(1) - (t_139 * t_139))) * (0.6f + (0.4f * sinf((num(tm_137) * 5.3f)))))); (void)b_140;
float o_141 = (num(get(p_130, W[117], &C[52])) * sqrtf(((float)(1) - (t_139 * t_139)))); (void)o_141;
V X_142 = js_add(cx_127, (num(js_add((t_139 * num(get(p_130, W[115], &C[53]))), get(p_130, W[124], &C[54]))) * e_129)); (void)X_142;
(void)js_mcall(T_134, W[270], M_push, 1, Vs({ js_arr(Vs({ X_142, js_add(cy_128, ((b_140 - (o_141 * num(get(get(E[0].o->v[0], W[94], &C[55]), W[112], &C[56])))) * e_129)) }), 2) }));
(void)js_mcall(B_135, W[271], M_unshift, 1, Vs({ js_arr(Vs({ X_142, js_add(cy_128, ((b_140 + o_141) * e_129)) }), 2) })); } }
(void)js_mcall(x_126, W[259], M_save, 0, nullptr);
set(x_126, W[262], ({ auto t_315 = S(W[260]); set(x_126, W[261], t_315, &C[57]); t_315; }), &C[58]);
(void)js_mcall(x_126, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(T_134, W[255], M_forEach, 1, Vs({ js_fn(w34, Vs({ x_126 }), 1) }));
if (((num(get(p_130, W[117], &C[59])) > 0.02f))) { (void)js_mcall(B_135, W[255], M_forEach, 1, Vs({ js_fn(w35, Vs({ x_126 }), 1) }));
(void)js_mcall(x_126, W[266], M_closePath, 0, nullptr);
set(x_126, W[264], back_132, &C[60]);
(void)js_mcall(x_126, W[180], M_fill, 0, nullptr); }
set(x_126, W[263], val((num(w_133) * e_129)), &C[61]);
set(x_126, W[265], ink_131, &C[62]);
(void)js_mcall(x_126, W[267], M_stroke, 0, nullptr);
(void)js_mcall(x_126, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w33(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b33(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* at, circle-face.js:61 */
static V b37(V *E, V ex_162, float u_163, float v_164) {
return js_arr(Vs({ js_add(ex_162, (u_163 * num(E[0]))), js_add(E[1], (v_164 * num(E[0]))) }), 2);
}
static V w37(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b37(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* line, circle-face.js:61 */
static V b38(V *E, float w_165, V path_166) {
(void)js_mcall(E[0], W[256], M_beginPath, 0, nullptr);
(void)js_call(path_166, 0, nullptr);
set(E[0], W[263], val((w_165 * num(E[1]))), &C[65]);
set(E[0], W[265], E[2], &C[66]);
(void)js_mcall(E[0], W[267], M_stroke, 0, nullptr);
return UNDEF;
}
static V w38(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b38(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lidY, circle-face.js:65 */
static V b39(V *E, float q_174) {
return js_add(E[0], ((num(E[1]) - num(E[0])) * powr((q_174 / num(get(E[2].o->v[0], W[164], &C[79]))), (float)(2))));
}
static V w39(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b39(E, (n > 0 ? num(A[0]) : NAN))); }
/* edge, circle-face.js:71 */
static V b40(V *E, float w_177) {
{ int i_178 = (-20); (void)i_178; for (; ((i_178 <= 20)); i_178++) { float q_179 = (((float)(i_178) / (float)(20)) * w_177); (void)q_179;
V a_180 = js_call(E[0], 3, Vs({ E[1], N(q_179), js_call(E[2], 1, Vs({ N(q_179) })) })); (void)a_180;
if ((((float)(i_178) == (float)((-20))))) { (void)({ V t_338 = E[3]; V t_339 = ({ V t_340 = js_arr(nullptr, 0); js_push_all(t_340, a_180); t_340; }); js_mcall(t_338, W[257], M_moveTo, t_339.o->n, t_339.o->v); }); } else { (void)({ V t_341 = E[3]; V t_342 = ({ V t_343 = js_arr(nullptr, 0); js_push_all(t_343, a_180); t_343; }); js_mcall(t_341, W[272], M_lineTo, t_342.o->n, t_342.o->v); }); } } }
return UNDEF;
}
static V w40(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b40(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:78 */
static V b41(V *E, V a_184, V b_185) {
return js_call(E[0], 3, Vs({ E[1], a_184, b_185 }));
}
static V w41(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b41(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:80 */
static V b42(V *E) {
(void)({ V t_362 = E[0]; V t_363 = ({ V t_364 = js_arr(nullptr, 0); js_push_all(t_364, js_call(E[1], 3, Vs({ E[2], N(((-num(E[3])) * num(get(E[4], W[97], &C[133])))), N((num(E[5]) + num(E[6]))) }))); t_364; }); js_mcall(t_362, W[257], M_moveTo, t_363.o->n, t_363.o->v); });
(void)({ V t_365 = E[0]; V t_366 = ({ V t_367 = js_arr(nullptr, 0); js_push_all(t_367, js_call(E[1], 3, Vs({ E[2], N((float)(0)), N(((num(E[5]) - num(get(E[4], W[99], &C[134]))) + ((num(E[6]) + num(E[7])) / (float)(3)))) }))); js_push_all(t_367, js_call(E[1], 3, Vs({ E[2], N((num(E[3]) * num(get(E[4], W[98], &C[135])))), js_add(js_add(num(E[5]), get(E[4], W[100], &C[136])), num(E[7])) }))); t_367; }); js_mcall(t_365, W[283], M_quadraticCurveTo, t_366.o->n, t_366.o->v); });
return UNDEF;
}
static V w42(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b42(E)); }
/* draw, circle-face.js:58 */
static V b36(V *E, V x_146, V cx_147, V cy_148, V e_149, V p_150, V h_151, V ink_152, V dark_153, V back_154) {
if (tru(js_call(E[0].o->v[0], 0, nullptr))) { return UNDEF; }
if (tru(js_call(E[1].o->v[0], 0, nullptr))) { (void)js_mcall(js_global("window"), W[273], M_none, 6, Vs({ x_146, js_mcall(E[2], W[274], M_none, 0, nullptr), cx_147, cy_148, e_149, ink_152 }));
return UNDEF; }
(void)js_mcall(x_146, W[259], M_save, 0, nullptr);
set(x_146, W[262], ({ auto t_325 = S(W[260]); set(x_146, W[261], t_325, &C[63]); t_325; }), &C[64]);
bool day_155 = (num(js_call(E[3].o->v[0], 1, Vs({ dark_153 }))) > num(js_call(E[3].o->v[0], 1, Vs({ ink_152 })))); (void)day_155;
V eye_156 = ((day_155) ? dark_153 : ink_152); (void)eye_156;
V pupil_157 = ((day_155) ? ink_152 : dark_153); (void)pupil_157;
V at_158 = js_fn(w37, Vs({ e_149, cy_148 }), 2); (void)at_158;
V line_159 = js_fn(w38, Vs({ x_146, e_149, ink_152 }), 3); (void)line_159;
V its_160 = (tru(get(E[2], W[275], &C[67])) ? js_mcall(E[2], W[275], M_none, 0, nullptr) : NUL_()); (void)its_160;
V alone_161 = ({ auto t_326 = ({ auto t_327 = ({ auto t_328 = ({ auto t_329 = ({ auto t_330 = ({ auto t_331 = back_154; tru(t_331) ? B(!eq(get(E[2], W[149], &C[68]), B(false))) : t_331; }); tru(t_330) ? B((!tru(get(h_151, W[91], &C[69])))) : t_330; }); tru(t_329) ? B((!tru(get(h_151, W[92], &C[70])))) : t_329; }); tru(t_328) ? B((!tru(get(h_151, W[95], &C[71])))) : t_328; }); tru(t_327) ? B((!tru(get(h_151, W[94], &C[72])))) : t_327; }); tru(t_326) ? B((!tru(js_len(js_call(E[4].o->v[0], 0, nullptr))))) : t_326; }); (void)alone_161;
{ V l_332 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_332.t != T_OBJ || l_332.o->kind != K_ARR) js_bad("for of"); else for (int i_333 = 0; i_333 < l_332.o->n; i_333++) { V u_167 = l_332.o->v[i_333]; (void)u_167; { V t_168 = (((num(u_167) < (float)(0))) ? get(p_150, W[276], &C[73]) : get(p_150, W[277], &C[74])); (void)t_168;
float shut_169 = ((num(t_168) * num(t_168)) * ((float)(3) - ((float)(2) * num(t_168)))); (void)shut_169;
V side_170 = js_call(E[5].o->v[0], 3, Vs({ get(E[6].o->v[0], W[161], &C[75]), get(E[6].o->v[0], W[162], &C[76]), N(shut_169) })); (void)side_170;
V mid_171 = js_call(E[5].o->v[0], 3, Vs({ get(E[6].o->v[0], W[161], &C[77]), get(E[6].o->v[0], W[163], &C[78]), N(shut_169) })); (void)mid_171;
V lidY_172 = js_fn(w39, Vs({ mid_171, side_170, O(E[6].o) }), 3); (void)lidY_172;
V ex_173 = js_add(cx_147, ((num(u_167) * num(get(E[7].o->v[0], W[30], &C[80]))) * num(e_149))); (void)ex_173;
if (tru(alone_161)) { (void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(x_146, W[258], M_arc, 5, Vs({ ex_173, cy_148, e_149, N((float)(0)), E[8].o->v[0] }));
set(x_146, W[263], val((((float)(2) * num(get(E[7].o->v[0], W[149], &C[81]))) * num(e_149))), &C[82]);
set(x_146, W[265], back_154, &C[83]);
(void)js_mcall(x_146, W[267], M_stroke, 0, nullptr); }
if (tru(its_160)) { (void)js_mcall(E[2], W[93], M_none, 12, Vs({ x_146, its_160, u_167, ex_173, cy_148, e_149, N(shut_169), N(((num(get(p_150, W[122], &C[84])) * num(get(E[7].o->v[0], W[118], &C[85]))) / 0.28f)), N(((num(get(p_150, W[123], &C[86])) * num(get(E[7].o->v[0], W[118], &C[87]))) / 0.28f)), ink_152, dark_153, back_154 }));
continue; }
(void)js_mcall(x_146, W[259], M_save, 0, nullptr);
(void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(x_146, W[258], M_arc, 5, Vs({ ex_173, cy_148, e_149, N((float)(0)), E[8].o->v[0] }));
set(x_146, W[264], eye_156, &C[88]);
if (((shut_169 < 0.97f))) { (void)js_mcall(x_146, W[180], M_fill, 0, nullptr); }
(void)js_mcall(x_146, W[278], M_clip, 0, nullptr);
(void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)({ V t_335 = x_146; V t_336 = ({ V t_337 = js_arr(nullptr, 0); js_push_all(t_337, js_call(at_158, 3, Vs({ ex_173, N((num(get(p_150, W[122], &C[89])) * num(get(E[7].o->v[0], W[118], &C[90])))), N((num(get(p_150, W[123], &C[91])) * num(get(E[7].o->v[0], W[118], &C[92])))) }))); js_push(t_337, N((num(get(p_150, W[120], &C[93])) * num(e_149)))); js_push(t_337, N((float)(0))); js_push(t_337, E[8].o->v[0]); t_337; }); js_mcall(t_335, W[258], M_arc, t_336.o->n, t_336.o->v); });
set(x_146, W[264], pupil_157, &C[94]);
(void)js_mcall(x_146, W[180], M_fill, 0, nullptr);
if (((num(t_168) > (float)(0)))) { V edge_175 = js_fn(w40, Vs({ at_158, ex_173, lidY_172, x_146 }), 4); (void)edge_175;
float all_176 = ((shut_169 - num(get(E[6].o->v[0], W[166], &C[95]))) / ((float)(1) - num(get(E[6].o->v[0], W[166], &C[96])))); (void)all_176;
set(x_146, W[264], ({ auto t_344 = back_154; tru(t_344) ? t_344 : dark_153; }), &C[97]);
if (((all_176 > (float)(0)))) { (void)js_mcall(x_146, W[259], M_save, 0, nullptr);
({ V t_345 = x_146;  auto t_347 = (num(get(t_345, W[279], &C[98])) * all_176); set(t_345, W[279], val(t_347), &C[98]); (void)0; });
(void)js_mcall(x_146, W[280], M_fillRect, 4, Vs({ N((num(ex_173) - num(e_149))), N((num(cy_148) - num(e_149))), N(((float)(2) * num(e_149))), N(((float)(2) * num(e_149))) }));
(void)js_mcall(x_146, W[268], M_restore, 0, nullptr); }
(void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)js_call(edge_175, 1, Vs({ get(E[6].o->v[0], W[164], &C[99]) }));
(void)({ V t_348 = x_146; V t_349 = ({ V t_350 = js_arr(nullptr, 0); js_push_all(t_350, js_call(at_158, 3, Vs({ ex_173, N(1.1f), N((-1.1f)) }))); t_350; }); js_mcall(t_348, W[272], M_lineTo, t_349.o->n, t_349.o->v); });
(void)({ V t_351 = x_146; V t_352 = ({ V t_353 = js_arr(nullptr, 0); js_push_all(t_353, js_call(at_158, 3, Vs({ ex_173, N((-1.1f)), N((-1.1f)) }))); t_353; }); js_mcall(t_351, W[272], M_lineTo, t_352.o->n, t_352.o->v); });
(void)js_mcall(x_146, W[266], M_closePath, 0, nullptr);
(void)js_mcall(x_146, W[180], M_fill, 0, nullptr);
(void)js_mcall(x_146, W[259], M_save, 0, nullptr);
({ V t_354 = x_146;  auto t_356 = (num(get(t_354, W[279], &C[100])) * mn((float)(1), (shut_169 * (float)(4)))); set(t_354, W[279], val(t_356), &C[100]); (void)0; });
(void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)js_call(edge_175, 1, Vs({ get(E[6].o->v[0], W[165], &C[101]) }));
set(x_146, W[263], val((num(js_call(E[5].o->v[0], 3, Vs({ idx(get(E[6].o->v[0], W[109], &C[102]), 0), idx(get(E[6].o->v[0], W[109], &C[103]), 1), N(shut_169) }))) * num(e_149))), &C[104]);
set(x_146, W[265], ink_152, &C[105]);
(void)js_mcall(x_146, W[267], M_stroke, 0, nullptr);
(void)js_mcall(x_146, W[268], M_restore, 0, nullptr); }
(void)js_mcall(x_146, W[268], M_restore, 0, nullptr);
if ((((num(t_168) > 0.02f)) && ((num(side_170) > (float)((-1)))))) { float a_181 = asinf(num(js_call(E[9].o->v[0], 3, Vs({ side_170, N((float)((-1))), N((float)(1)) })))); (void)a_181;
(void)js_mcall(x_146, W[259], M_save, 0, nullptr);
set(x_146, W[265], ({ auto t_357 = back_154; tru(t_357) ? t_357 : dark_153; }), &C[106]);
set(x_146, W[263], val((0.047f * num(e_149))), &C[107]);
set(x_146, W[262], S(W[281]), &C[108]);
(void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(x_146, W[258], M_arc, 5, Vs({ ex_173, cy_148, js_add(e_149, (0.013f * num(e_149))), N((3.14159265f - a_181)), js_add(a_181, E[8].o->v[0]) }));
(void)js_mcall(x_146, W[267], M_stroke, 0, nullptr);
(void)js_mcall(x_146, W[268], M_restore, 0, nullptr); }
if (((day_155) && ((shut_169 < 0.97f)))) { float a_182 = asinf(num(js_call(E[9].o->v[0], 3, Vs({ side_170, N((float)((-1))), N((float)(1)) })))); (void)a_182;
float w_183 = mx(num(get(get(E[7].o->v[0], W[155], &C[109]), W[119], &C[110])), (num(get(get(E[7].o->v[0], W[155], &C[111]), W[109], &C[112])) * num(e_149))); (void)w_183;
(void)js_mcall(x_146, W[259], M_save, 0, nullptr);
set(x_146, W[262], S(W[281]), &C[113]);
(void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)({ V t_358 = x_146; V t_359 = ({ V t_360 = js_arr(nullptr, 0); js_push(t_360, ex_173); js_push(t_360, cy_148); js_push(t_360, N((num(e_149) - (w_183 / (float)(2))))); js_push_all(t_360, (((num(side_170) > (float)((-1)))) ? js_arr(Vs({ N(a_182), N((3.14159265f - a_182)) }), 2) : js_arr(Vs({ N((float)(0)), E[8].o->v[0] }), 2))); t_360; }); js_mcall(t_358, W[258], M_arc, t_359.o->n, t_359.o->v); });
set(x_146, W[263], val(w_183), &C[114]);
set(x_146, W[265], ink_152, &C[115]);
(void)js_mcall(x_146, W[267], M_stroke, 0, nullptr);
(void)js_mcall(x_146, W[268], M_restore, 0, nullptr); }
if (tru(get(h_151, W[92], &C[116]))) { set(x_146, W[264], ink_152, &C[117]);
(void)js_call(E[10].o->v[0], 7, Vs({ x_146, js_fn(w41, Vs({ at_158, ex_173 }), 2), e_149, u_167, N(shut_169), lidY_172, ({ auto t_361 = get(p_150, W[282], &C[118]); t_361.t > T_NULL ? t_361 : N((float)(1)); }) })); }
if (tru(get(h_151, W[91], &C[119]))) { V B_186 = get(E[7].o->v[0], W[91], &C[120]); (void)B_186;
float y_187 = ((num((tru(get(h_151, W[92], &C[121])) ? get(B_186, W[96], &C[122]) : get(B_186, W[89], &C[123]))) - (num((((num(u_167) < (float)(0))) ? get(p_150, W[113], &C[124]) : get(p_150, W[114], &C[125]))) * num(get(B_186, W[102], &C[126])))) + (((num(t_168) > 0.5f)) ? (num(get(B_186, W[105], &C[127])) * mn((float)(1), ((num(t_168) - 0.5f) * (float)(4)))) : (float)(0))); (void)y_187;
float i_188 = ((-num(get(p_150, W[125], &C[128]))) * num(get(B_186, W[103], &C[129]))); (void)i_188;
float o_189 = (num(get(p_150, W[125], &C[130])) * num(get(B_186, W[104], &C[131]))); (void)o_189;
(void)js_call(line_159, 2, Vs({ get(B_186, W[101], &C[132]), js_fn(w42, Vs({ x_146, at_158, ex_173, u_167, B_186, val(y_187), val(i_188), val(o_189) }), 8) })); } } } }
if (tru(get(h_151, W[95], &C[137]))) { V t_368 = js_call(at_158, 3, Vs({ cx_147, N((float)(0)), get(get(E[7].o->v[0], W[95], &C[138]), W[89], &C[139]) })); V X_190 = idx(t_368, 0); (void)X_190; V Y_191 = idx(t_368, 1); (void)Y_191;
set(x_146, W[264], ink_152, &C[140]);
(void)js_mcall(x_146, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(x_146, W[258], M_arc, 5, Vs({ X_190, Y_191, N(mx((float)(0), ((num(get(get(E[7].o->v[0], W[95], &C[141]), W[87], &C[142])) * num(e_149)) * num(({ auto t_369 = get(p_150, W[284], &C[143]); t_369.t > T_NULL ? t_369 : N((float)(1)); }))))), N((float)(0)), E[8].o->v[0] }));
(void)js_mcall(x_146, W[180], M_fill, 0, nullptr); }
if (tru(get(h_151, W[94], &C[144]))) { (void)js_call(E[11].o->v[0], 7, Vs({ x_146, cx_147, js_add(cy_148, (num((tru(get(h_151, W[95], &C[145])) ? get(get(E[7].o->v[0], W[94], &C[146]), W[110], &C[147]) : get(get(E[7].o->v[0], W[94], &C[148]), W[89], &C[149]))) * num(e_149))), e_149, p_150, ink_152, ({ auto t_370 = back_154; tru(t_370) ? t_370 : dark_153; }) })); }
(void)js_mcall(x_146, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w36(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b36(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* barFits, circle-face.js:90 */
static V b45(V *E, V x_195, V text_196, float room_197, V font_198, V k_199, V q_200, float h_201) {
float e_202 = (mn(num(get(E[0].o->v[0], W[138], &C[150])), (((num(get(E[0].o->v[0], W[139], &C[151])) * h_201) / (num(get(E[0].o->v[0], W[136], &C[152])) * num(k_199))) / num(js_call(E[1].o->v[0], 1, Vs({ q_200 }))))) * num(k_199)); (void)e_202;
{ V l_371 = js_arr(Vs({ get(E[0].o->v[0], W[142], &C[153]), N((num(get(E[0].o->v[0], W[142], &C[154])) - (float)(1))), N((num(get(E[0].o->v[0], W[142], &C[155])) - (float)(2))) }), 3); if (l_371.t != T_OBJ || l_371.o->kind != K_ARR) js_bad("for of"); else for (int i_372 = 0; i_372 < l_371.o->n; i_372++) { V px_203 = l_371.o->v[i_372]; (void)px_203; { set(x_195, W[285], js_call(font_198, 1, Vs({ px_203 })), &C[156]);
V w_204 = get(js_mcall(x_195, W[286], M_measureText, 1, Vs({ text_196 })), W[287], &C[157]); (void)w_204;
V fw_205 = js_call(E[2].o->v[0], 2, Vs({ N(e_202), k_199 })); (void)fw_205;
if (((num(js_add(js_add(fw_205, w_204), (num(get(E[0].o->v[0], W[141], &C[158])) * num(k_199)))) <= room_197))) { return js_objlit(KT[52], Vs({ px_203, w_204, N(e_202), js_add(js_add(fw_205, w_204), (num(get(E[0].o->v[0], W[141], &C[159])) * num(k_199))) }), 4); } } } }
return NUL_();
return UNDEF;
}
static V w45(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b45(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* pill, circle-face.js:94 */
static V b47(V *E) {
(void)js_mcall(E[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[288], M_roundRect, 5, Vs({ N(num(E[1])), N((num(E[2]) - (num(E[3]) / (float)(2)))), E[4], E[3], N((num(E[3]) / (float)(2))) }));
return UNDEF;
}
static V w47(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b47(E)); }
/* bar, circle-face.js:91 */
static bool b46(V *E, V x_206, float cx_207, V y_208, V h_209, V k_210, V open_211, V from_212, V p_213, V q_214, V text_215, V room_216, V font_217, V ink_218, V dark_219, V back_220) {
V f_221 = js_call(E[0].o->v[0], 7, Vs({ x_206, text_215, room_216, font_217, k_210, q_214, h_209 })); (void)f_221;
if (!tru(f_221)) { return (false); }
V e_222 = (tru(from_212) ? js_call(E[1].o->v[0], 3, Vs({ get(from_212, W[254], &C[160]), get(f_221, W[254], &C[161]), open_211 })) : get(f_221, W[254], &C[162])); (void)e_222;
V fw_223 = js_call(E[2].o->v[0], 2, Vs({ e_222, k_210 })); (void)fw_223;
V w_224 = (tru(from_212) ? js_call(E[1].o->v[0], 3, Vs({ js_add(fw_223, ((float)(6) * num(k_210))), get(f_221, W[215], &C[163]), open_211 })) : N((num(get(f_221, W[215], &C[164])) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_211 })))))); (void)w_224;
V hh_225 = (tru(from_212) ? js_call(E[1].o->v[0], 3, Vs({ N(mn(num(h_209), ((num(js_call(E[3].o->v[0], 1, Vs({ q_214 }))) * num(e_222)) + ((float)(6) * num(k_210))))), h_209, open_211 })) : N((num(h_209) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_211 })))))); (void)hh_225;
V my_226 = (tru(from_212) ? js_call(E[1].o->v[0], 3, Vs({ get(from_212, W[89], &C[165]), y_208, open_211 })) : y_208); (void)my_226;
float L_227 = (cx_207 - (num(w_224) / (float)(2))); (void)L_227;
V a0_228 = get(x_206, W[279], &C[166]); (void)a0_228;
V pill_229 = js_fn(w47, Vs({ x_206, val(L_227), my_226, hh_225, w_224 }), 5); (void)pill_229;
float a_230 = (num(a0_228) * num(js_call(E[4].o->v[0], 1, Vs({ N((num(open_211) * 1.5f)) })))); (void)a_230;
(void)js_mcall(x_206, W[259], M_save, 0, nullptr);
set(x_206, W[279], val(a_230), &C[167]);
(void)js_call(pill_229, 0, nullptr);
set(x_206, W[264], back_220, &C[168]);
(void)js_mcall(x_206, W[180], M_fill, 0, nullptr);
set(x_206, W[265], ink_218, &C[169]);
set(x_206, W[263], val((num(get(E[5].o->v[0], W[109], &C[170])) * num(k_210))), &C[171]);
(void)js_call(pill_229, 0, nullptr);
(void)js_mcall(x_206, W[267], M_stroke, 0, nullptr);
(void)js_call(pill_229, 0, nullptr);
(void)js_mcall(x_206, W[278], M_clip, 0, nullptr);
set(x_206, W[279], val((num(a0_228) * num(js_call(E[4].o->v[0], 1, Vs({ N(((num(open_211) * (float)(2)) - (float)(1))) }))))), &C[172]);
set(x_206, W[264], ink_218, &C[173]);
set(x_206, W[285], js_call(font_217, 1, Vs({ get(f_221, W[122], &C[174]) })), &C[175]);
set(x_206, W[289], S(W[213]), &C[176]);
set(x_206, W[291], S(W[290]), &C[177]);
(void)js_mcall(x_206, W[292], M_fillText, 3, Vs({ text_215, js_add(js_add(L_227, fw_223), (num(get(E[5].o->v[0], W[61], &C[178])) * num(k_210))), js_add(my_226, 0.5f) }));
(void)js_mcall(x_206, W[268], M_restore, 0, nullptr);
if (!tru(from_212)) { (void)js_mcall(x_206, W[259], M_save, 0, nullptr);
set(x_206, W[279], val(a_230), &C[179]); }
(void)js_call(E[6].o->v[0], 9, Vs({ x_206, N(((L_227 + (num(fw_223) / (float)(2))) + (num(js_call(E[1].o->v[0], 3, Vs({ N((float)(3)), N((float)(4)), open_211 }))) * num(k_210)))), N((num(my_226) - (((num(js_call(E[7].o->v[0], 1, Vs({ q_214 }))) - num(js_call(E[8].o->v[0], 1, Vs({ q_214 })))) / (float)(2)) * num(e_222)))), e_222, p_213, q_214, ink_218, dark_219, back_220 }));
if (!tru(from_212)) { (void)js_mcall(x_206, W[268], M_restore, 0, nullptr); }
return (true);
return 0;
}
static V w46(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b46(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF), (n > 13 ? A[13] : UNDEF), (n > 14 ? A[14] : UNDEF))); }
/* pill, circle-face.js:104 */
static V b49(V *E, V l_251) {
(void)js_mcall(E[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[288], M_roundRect, 5, Vs({ N((num(E[1]) - (num(E[2]) / (float)(2)))), N((num(E[3]) - (num(E[4]) / (float)(2)))), l_251, N(num(E[4])), N((num(E[4]) / (float)(2))) }));
(void)js_mcall(E[0], W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w49(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b49(E, (n > 0 ? A[0] : UNDEF))); }
/* meter, circle-face.js:103 */
static V b48(V *E, V x_231, V cx_232, float y_233, float k_234, float a_235, V part_236, V p_237, V q_238, V text_239, V font_240, V ink_241, V dark_242, V back_243) {
float u_244 = ((k_234 * (float)(390)) / (float)(360)); (void)u_244;
float w_245 = (num(get(E[0].o->v[0], W[101], &C[180])) * u_244); (void)w_245;
float h_246 = (num(get(E[0].o->v[0], W[136], &C[181])) * u_244); (void)h_246;
float e_247 = (mn(num(get(E[0].o->v[0], W[208], &C[182])), (num(get(E[0].o->v[0], W[209], &C[183])) / num(js_call(E[1].o->v[0], 1, Vs({ q_238 }))))) * u_244); (void)e_247;
float by_248 = (y_233 - ((num(js_add(js_add((((num(get(E[0].o->v[0], W[207], &C[184])) - num(get(E[0].o->v[0], W[89], &C[185]))) - num(get(E[0].o->v[0], W[208], &C[186]))) + (num(get(E[0].o->v[0], W[136], &C[187])) / (float)(2))), get(E[0].o->v[0], W[61], &C[188])), get(E[0].o->v[0], W[142], &C[189]))) / (float)(2)) * u_244)); (void)by_248;
V a0_249 = get(x_231, W[279], &C[190]); (void)a0_249;
V pill_250 = js_fn(w49, Vs({ x_231, cx_232, val(w_245), val(by_248), val(h_246) }), 5); (void)pill_250;
(void)js_mcall(x_231, W[259], M_save, 0, nullptr);
set(x_231, W[264], ink_241, &C[191]);
set(x_231, W[279], val(((num(a0_249) * a_235) * num(get(E[0].o->v[0], W[205], &C[192])))), &C[193]);
(void)js_call(pill_250, 1, Vs({ N(w_245) }));
set(x_231, W[279], val((num(a0_249) * a_235)), &C[194]);
if (((num(part_236) > (float)(0)))) { (void)js_call(pill_250, 1, Vs({ N(mx(h_246, (w_245 * num(js_call(E[2].o->v[0], 1, Vs({ part_236 })))))) })); }
set(x_231, W[294], S(W[293]), &C[195]);
set(x_231, W[285], js_call(font_240, 1, Vs({ N(((num(get(E[0].o->v[0], W[142], &C[196])) * (float)(390)) / (float)(360))) })), &C[197]);
set(x_231, W[289], S(W[295]), &C[198]);
set(x_231, W[291], S(W[290]), &C[199]);
(void)js_mcall(x_231, W[292], M_fillText, 3, Vs({ text_239, cx_232, N((by_248 + (num(js_add(js_add((num(get(E[0].o->v[0], W[136], &C[200])) / (float)(2)), get(E[0].o->v[0], W[61], &C[201])), (num(get(E[0].o->v[0], W[142], &C[202])) * 0.6f))) * u_244))) }));
(void)js_call(E[3].o->v[0], 9, Vs({ x_231, cx_232, N(((by_248 + ((num(get(E[0].o->v[0], W[207], &C[203])) - num(get(E[0].o->v[0], W[89], &C[204]))) * u_244)) - (((num(js_call(E[4].o->v[0], 1, Vs({ q_238 }))) - num(js_call(E[5].o->v[0], 1, Vs({ q_238 })))) / (float)(2)) * e_247))), N(e_247), p_237, q_238, ink_241, dark_242, back_243 }));
(void)js_mcall(x_231, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w48(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b48(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF))); }
/* at, circle-face.js:116 */
static V b52(V *E, V p_376, V hair_274) {
V u_271 = idx(p_376, 0); (void)u_271; V v_272 = idx(p_376, 1); (void)v_272; V w_273 = idx(p_376, 2); (void)w_273; return (tru(hair_274) ? js_arr(Vs({ js_add(E[0], ((num(u_271) * (0.5f + (0.5f * num(E[1])))) * num(E[2]))), js_add(E[3], (((num(E[4].o->v[0]) - num(E[5])) + ((num(v_272) - num(E[4].o->v[0])) * num(E[1]))) * num(E[2]))) }), 2) : ((eq(w_273, N((float)(0)))) ? js_arr(Vs({ js_add(E[0], (num(u_271) * num(E[2]))), js_add(E[3], (num(v_272) * num(E[2]))) }), 2) : ((eq(w_273, N((float)(2)))) ? js_arr(Vs({ js_add(E[0], (num(u_271) * num(E[2]))), js_add(E[3], ((num(v_272) - num(E[6])) * num(E[2]))) }), 2) : js_arr(Vs({ js_add(E[0], (num(u_271) * num(E[7]))), js_add(E[8], (num(v_272) * num(E[7]))) }), 2))));
}
static V w52(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b52(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:118 */
static V b53(V p_381) {
V u_277 = idx(p_381, 0); (void)u_277; V v_278 = idx(p_381, 1); (void)v_278; V w_279 = idx(p_381, 2); (void)w_279; return js_arr(Vs({ N((-num(u_277))), v_278, w_279 }), 3);
}
static V w53(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b53((n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:120 */
static V b54(V *E, V q_281) {
return js_call(E[0], 2, Vs({ q_281, B(eq(get(E[1], W[184], &C[223]), S(W[174]))) }));
}
static V w54(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b54(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:120 */
static V b55(V *E, V r_282, V i_283) {
if (tru(i_283)) { (void)({ V t_386 = E[0]; V t_387 = ({ V t_388 = js_arr(nullptr, 0); js_push_all(t_388, r_282); t_388; }); js_mcall(t_386, W[272], M_lineTo, t_387.o->n, t_387.o->v); }); } else { (void)({ V t_389 = E[0]; V t_390 = ({ V t_391 = js_arr(nullptr, 0); js_push_all(t_391, r_282); t_391; }); js_mcall(t_389, W[257], M_moveTo, t_390.o->n, t_390.o->v); }); }
return UNDEF;
}
static V w55(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b55(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dress, circle-face.js:114 */
static V b51(V *E, V x_253, V cx_254, V y_255, float c_256, V on_257, V ink_258, V dark_259, V back_260, V ey_261, float e_262, V h_263, V raise_264, float grow_265) {
if (raise_264.t == T_UNDEF) raise_264 = N((float)(0)); V shown_266 = get(x_253, W[279], &C[205]); (void)shown_266;
V tone_267 = js_objlit(KT[53], Vs({ ink_258, ink_258, ({ auto t_374 = back_260; tru(t_374) ? t_374 : dark_259; }) }), 3); (void)tone_267;
V rest_268 = (tru(js_mcall(on_257, W[296], M_includes, 1, Vs({ S(W[173]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_263, on_257 })), raise_264) : N((float)(0))); (void)rest_268;
V all_269 = ((tru(js_mcall(on_257, W[296], M_includes, 1, Vs({ S(W[173]) }))) && (tru(js_mcall(on_257, W[296], M_includes, 1, Vs({ S(W[174]) }))) || tru(js_mcall(on_257, W[296], M_includes, 1, Vs({ S(W[172]) }))))) ? ({ V t_375 = js_arr(nullptr, 0); js_push_all(t_375, on_257); js_push(t_375, S(W[192])); js_push_all(t_375, (tru(js_mcall(on_257, W[296], M_includes, 1, Vs({ S(W[174]) }))) ? js_arr(Vs({ S(W[191]) }), 1) : js_arr(nullptr, 0))); t_375; }) : on_257); (void)all_269;
V at_270 = js_fn(w52, Vs({ cx_254, val(grow_265), val(e_262), ey_261, O(E[1].o), raise_264, rest_268, val(c_256), y_255 }), 9); (void)at_270;
(void)js_mcall(x_253, W[259], M_save, 0, nullptr);
set(x_253, W[262], ({ auto t_377 = S(W[260]); set(x_253, W[261], t_377, &C[206]); t_377; }), &C[207]);
{ V l_378 = get(E[2].o->v[0], W[201], &C[208]); if (l_378.t != T_OBJ || l_378.o->kind != K_ARR) js_bad("for of"); else for (int i_379 = 0; i_379 < l_378.o->n; i_379++) { V l_275 = l_378.o->v[i_379]; (void)l_275; { if ((!tru(js_mcall(all_269, W[296], M_includes, 1, Vs({ get(l_275, W[184], &C[209]) }))) || ((eq(get(l_275, W[184], &C[210]), S(W[174]))) && ((grow_265 < 0.03f))))) { continue; }
V flip_276 = js_mcall(get(l_275, W[188], &C[211]), W[297], M_map, 1, Vs({ js_fn(w53, nullptr, 0) })); (void)flip_276;
{ V l_382 = ((eq(get(l_275, W[186], &C[212]), S(W[189]))) ? js_arr(Vs({ js_mcall(get(l_275, W[188], &C[213]), W[298], M_concat, 1, Vs({ js_mcall(flip_276, W[299], M_reverse, 0, nullptr) })) }), 1) : ((eq(get(l_275, W[186], &C[214]), S(W[181]))) ? js_arr(Vs({ get(l_275, W[188], &C[215]), flip_276 }), 2) : js_arr(Vs({ get(l_275, W[188], &C[216]) }), 1))); if (l_382.t != T_OBJ || l_382.o->kind != K_ARR) js_bad("for of"); else for (int i_383 = 0; i_383 < l_382.o->n; i_383++) { V pts_280 = l_382.o->v[i_383]; (void)pts_280; { set(x_253, W[279], ((eq(get(l_275, W[187], &C[217]), S(W[193]))) ? N((num(shown_266) * num(get(E[2].o->v[0], W[193], &C[218])))) : shown_266), &C[219]);
set(x_253, W[264], ({ auto t_385 = idx(tone_267, get(l_275, W[187], &C[220])); set(x_253, W[265], t_385, &C[221]); t_385; }), &C[222]);
(void)js_mcall(x_253, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(js_mcall(pts_280, W[297], M_map, 1, Vs({ js_fn(w54, Vs({ at_270, l_275 }), 2) })), W[255], M_forEach, 1, Vs({ js_fn(w55, Vs({ x_253 }), 1) }));
if ((eq(get(l_275, W[185], &C[224]), S(W[109])))) { set(x_253, W[263], val((num(get(l_275, W[101], &C[225])) * e_262)), &C[226]);
(void)js_mcall(x_253, W[267], M_stroke, 0, nullptr);
continue; }
(void)js_mcall(x_253, W[266], M_closePath, 0, nullptr);
(void)js_mcall(x_253, W[180], M_fill, 0, nullptr);
if (tru(get(l_275, W[149], &C[227]))) { set(x_253, W[265], idx(tone_267, get(l_275, W[149], &C[228])), &C[229]);
set(x_253, W[263], val((num(get(E[2].o->v[0], W[149], &C[230])) * e_262)), &C[231]);
(void)js_mcall(x_253, W[267], M_stroke, 0, nullptr); } } } } } } }
(void)js_mcall(x_253, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w51(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b51(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? num(A[9]) : NAN), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 && A[12].t != T_UNDEF ? num(A[12]) : (float)(1)))); }
/* small, circle-face.js:129 */
static float b58(V *E, V x_296, V cx_297, V cy_298, float h_299, V ink_300, V dark_301) {
float r_302 = (h_299 * num(get(get(E[0].o->v[0], W[34], &C[232]), W[87], &C[233]))); (void)r_302;
(void)js_call(E[1].o->v[0], 9, Vs({ x_296, cx_297, cy_298, N(r_302), ({ V t_392 = js_objlit(nullptr, nullptr, 0); js_assign(t_392, E[2].o->v[0]); js_put(t_392, W[122], N((num(idx(get(get(E[0].o->v[0], W[34], &C[234]), W[118], &C[235]), 0)) / num(get(E[0].o->v[0], W[118], &C[236]))))); js_put(t_392, W[123], N((num(idx(get(get(E[0].o->v[0], W[34], &C[237]), W[118], &C[238]), 1)) / num(get(E[0].o->v[0], W[118], &C[239]))))); t_392; }), E[3].o->v[0], ink_300, dark_301, NUL_() }));
return (((float)(2) * num(js_add(get(E[0].o->v[0], W[30], &C[240]), (float)(1)))) * r_302);
return 0;
}
static V w58(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b58(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* mx, circle-face.js:7 */
static float b5(float a_49, float b_50, float t_51) {
return (a_49 + ((b_50 - a_49) * t_51));
}
static V w5(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b5((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* cl, circle-face.js:7 */
static float b6(V v_52, float a_53, float b_54) {
return mx(a_53, mn(b_54, num(v_52)));
}
static V w6(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b6((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* mood, circle-face.js:10 */
static V b7(V *E, V n_55) {
return ({ V t_394 = js_objlit(nullptr, nullptr, 0); js_assign(t_394, E[0].o->v[0]); js_assign(t_394, ((!tru(idx(E[1], n_55)) && ((num(get(E[2].o->v[0], W[106], &C[252])) >= (float)(0)))) ? idx(idx(get(E[3].o->v[0], W[132], &C[253]), get(E[2].o->v[0], W[106], &C[254])), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_394, ({ auto t_395 = idx(E[1], n_55); tru(t_395) ? t_395 : js_objlit(nullptr, nullptr, 0); })); t_394; });
}
static V w7(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b7(E, (n > 0 ? A[0] : UNDEF))); }
/* some, circle-face.js:12 */
static V b8(V q_56) {
return js_add(idx(q_56, 0), (js_random() * (num(idx(q_56, 1)) - num(idx(q_56, 0)))));
}
static V w8(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b8((n > 0 ? A[0] : UNDEF))); }
/* off, circle-face.js:18 */
static bool b10(V *E) {
return !!(tru(get(E[0], W[217], &C[255])) && tru(js_mcall(E[0], W[217], M_none, 0, nullptr)));
}
static V w10(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b10(E)); }
/* clock, circle-face.js:19 */
static bool b11(V *E) {
return !!(tru(get(E[0], W[274], &C[256])) && tru(js_mcall(E[0], W[274], M_none, 0, nullptr)));
}
static V w11(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b11(E)); }
/* has, circle-face.js:20 */
static V b12(V *E) {
bool on_60 = (!tru(js_call(E[0].o->v[0], 0, nullptr)) && !tru(js_call(E[1].o->v[0], 0, nullptr))); (void)on_60;
return js_objlit(KT[55], Vs({ ({ auto t_396 = B(on_60); tru(t_396) ? js_mcall(E[2], W[300], M_none, 1, Vs({ S(W[91]) })) : t_396; }), ({ auto t_397 = B(on_60); tru(t_397) ? js_mcall(E[2], W[300], M_none, 1, Vs({ S(W[92]) })) : t_397; }), ({ auto t_398 = B(on_60); tru(t_398) ? js_mcall(E[2], W[300], M_none, 1, Vs({ S(W[95]) })) : t_398; }), ({ auto t_399 = B(on_60); tru(t_399) ? js_mcall(E[2], W[300], M_none, 1, Vs({ S(W[94]) })) : t_399; }) }), 4);
return UNDEF;
}
static V w12(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b12(E)); }
/* hands, circle-face.js:21 */
static V b13(V *E) {
return ({ auto t_400 = B((!tru(js_call(E[0].o->v[0], 0, nullptr)) && !tru(js_call(E[1].o->v[0], 0, nullptr)))); tru(t_400) ? js_mcall(E[2], W[300], M_none, 1, Vs({ S(W[243]) })) : t_400; });
}
static V w13(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b13(E)); }
/* a function, circle-face.js:22 */
static V b15(V *E, V q_61) {
return js_mcall(E[0], W[300], M_none, 1, Vs({ q_61 }));
}
static V w15(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b15(E, (n > 0 ? A[0] : UNDEF))); }
/* wears, circle-face.js:22 */
static V b14(V *E) {
return ((tru(js_call(E[0].o->v[0], 0, nullptr)) || tru(js_call(E[1].o->v[0], 0, nullptr))) ? js_arr(nullptr, 0) : js_mcall(get(E[2].o->v[0], W[194], &C[257]), W[301], M_filter, 1, Vs({ js_fn(w15, Vs({ E[3] }), 1) })));
}
static V w14(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b14(E)); }
/* seat, circle-face.js:24 */
static V b16(V *E, V h_62, V on_63) {
return idx(get(E[0].o->v[0], W[173], &C[258]), (tru(js_mcall(on_63, W[296], M_includes, 1, Vs({ S(W[174]) }))) ? S(W[174]) : (tru(get(h_62, W[91], &C[259])) ? S(W[91]) : (tru(get(h_62, W[92], &C[260])) ? S(W[92]) : S(W[93])))));
}
static V w16(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b16(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* up, circle-face.js:25 */
static V b17(V *E, V h_64, V on_65) {
return (tru(js_mcall(on_65, W[296], M_includes, 1, Vs({ S(W[173]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_64, on_65 })), get(get(E[1].o->v[0], W[173], &C[261]), W[177], &C[262])) : N(mx(mx(num(js_call(E[2].o->v[0], 1, Vs({ h_64 }))), num((tru(js_mcall(on_65, W[296], M_includes, 1, Vs({ S(W[172]) }))) ? get(E[1].o->v[0], W[196], &C[263]) : N((float)(0))))), num((tru(js_mcall(on_65, W[296], M_includes, 1, Vs({ S(W[174]) }))) ? get(E[1].o->v[0], W[174], &C[264]) : N((float)(0)))))));
}
static V w17(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b17(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* neck, circle-face.js:26 */
static V b18(V *E, V h_66) {
return (tru(get(h_66, W[94], &C[265])) ? js_add(get(get(E[0].o->v[0], W[199], &C[266]), W[94], &C[267]), (tru(get(h_66, W[95], &C[268])) ? get(get(E[0].o->v[0], W[199], &C[269]), W[179], &C[270]) : N((float)(0)))) : (tru(get(h_66, W[95], &C[271])) ? get(get(E[0].o->v[0], W[199], &C[272]), W[95], &C[273]) : get(get(E[0].o->v[0], W[199], &C[274]), W[93], &C[275])));
}
static V w18(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b18(E, (n > 0 ? A[0] : UNDEF))); }
/* down, circle-face.js:27 */
static V b19(V *E, V h_67, V on_68) {
return (tru(js_mcall(on_68, W[296], M_includes, 1, Vs({ S(W[171]) }))) ? js_add(js_call(E[0], 1, Vs({ h_67 })), ((num(get(E[1].o->v[0], W[197], &C[276])) * num(get(E[1].o->v[0], W[122], &C[277]))) / (float)(15))) : js_call(E[2].o->v[0], 1, Vs({ h_67 })));
}
static V w19(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b19(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:27 */
static V b21(V *E, V q_70) {
return ({ auto t_403 = idx(get(E[0].o->v[0], W[200], &C[279]), q_70); tru(t_403) ? t_403 : N((float)(0)); });
}
static V w21(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b21(E, (n > 0 ? A[0] : UNDEF))); }
/* out, circle-face.js:27 */
static float b20(V *E, V on_69) {
return ({ V t_401 = ({ V t_402 = js_arr(nullptr, 0); js_push(t_402, js_add(get(E[0].o->v[0], W[30], &C[278]), (float)(1))); js_push_all(t_402, js_mcall(on_69, W[297], M_map, 1, Vs({ js_fn(w21, Vs({ O(E[1].o) }), 1) }))); t_402; }); js_minmax(true, t_401.o->n, t_401.o->v); });
}
static V w20(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b20(E, (n > 0 ? A[0] : UNDEF))); }
/* top, circle-face.js:28 */
static V b22(V *E, V h_71) {
return (tru(get(h_71, W[91], &C[280])) ? get(get(E[0].o->v[0], W[151], &C[281]), W[91], &C[282]) : (tru(get(h_71, W[92], &C[283])) ? get(get(E[0].o->v[0], W[151], &C[284]), W[92], &C[285]) : get(get(E[0].o->v[0], W[151], &C[286]), W[93], &C[287])));
}
static V w22(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b22(E, (n > 0 ? A[0] : UNDEF))); }
/* bottom, circle-face.js:28 */
static V b23(V *E, V h_72) {
return (tru(get(h_72, W[94], &C[288])) ? get(get(E[0].o->v[0], W[152], &C[289]), W[94], &C[290]) : (tru(get(h_72, W[95], &C[291])) ? get(get(E[0].o->v[0], W[152], &C[292]), W[95], &C[293]) : get(get(E[0].o->v[0], W[152], &C[294]), W[93], &C[295])));
}
static V w23(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b23(E, (n > 0 ? A[0] : UNDEF))); }
/* light, circle-face.js:32 */
static float b25(V c_80) {
V v_81 = N(js_parseint(js_mcall(c_80, W[302], M_slice, 1, Vs({ N((float)(1)) })), (float)(16))); (void)v_81;
return ((((float)((int32_t)num(v_81) >> (int32_t)(float)(16)) * 0.3f) + ((float)((int32_t)(float)((int32_t)num(v_81) >> (int32_t)(float)(8)) & (int32_t)(float)(255)) * 0.59f)) + ((float)((int32_t)num(v_81) & (int32_t)(float)(255)) * 0.11f));
return 0;
}
static V w25(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b25((n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:35 */
static float b27(V *E, V m_88) {
return ((((num(idx(idx(E[0], 0), m_88)) * num(E[1])) * num(E[1])) + ((((float)(2) * num(idx(idx(E[0], 1), m_88))) * num(E[1])) * num(E[2]))) + ((num(idx(idx(E[0], 2), m_88)) * num(E[2])) * num(E[2])));
}
static V w27(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b27(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, circle-face.js:35 */
static V b26(V p_82, float n_83) {
V l_84 = js_arr(nullptr, 0); (void)l_84;
{ int i_85 = 0; (void)i_85; for (; (((float)(i_85) <= n_83)); i_85++) { float t_86 = ((float)(i_85) / n_83); (void)t_86;
float v_87 = ((float)(1) - t_86); (void)v_87;
(void)js_mcall(l_84, W[270], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[297], M_map, 1, Vs({ js_fn(w27, Vs({ p_82, val(v_87), val(t_86) }), 3) })) })); } }
return l_84;
return UNDEF;
}
static V w26(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b26((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* span, circle-face.js:88 */
static V b43(V *E, V q_192) {
return js_add(js_call(E[0].o->v[0], 1, Vs({ q_192 })), js_call(E[1].o->v[0], 1, Vs({ q_192 })));
}
static V w43(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b43(E, (n > 0 ? A[0] : UNDEF))); }
/* faceWide, circle-face.js:89 */
static float b44(V *E, float e_193, float k_194) {
return (tru(js_call(E[0].o->v[0], 0, nullptr)) ? (((num(get(E[1].o->v[0], W[141], &C[296])) - ((float)(2) * num(get(E[1].o->v[0], W[61], &C[297])))) / (float)(2)) * k_194) : (num(get(E[1].o->v[0], W[140], &C[298])) * e_193));
}
static V w44(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b44(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* meterHigh, circle-face.js:109 */
static float b50(V *E, float k_252) {
return (((num(js_add((num(js_add(js_add(js_add((num(get(E[0].o->v[0], W[136], &C[301])) / (float)(2)), get(E[0].o->v[0], W[61], &C[302])), get(E[0].o->v[0], W[142], &C[303])), get(E[0].o->v[0], W[89], &C[304]))) - num(get(E[0].o->v[0], W[207], &C[305]))), get(E[0].o->v[0], W[208], &C[306]))) * k_252) * (float)(390)) / (float)(360));
}
static V w50(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b50(E, (n > 0 ? num(A[0]) : NAN))); }
/* lips, circle-face.js:126 */
static V b56(V *E, V h_284, V p_285) {
return ((tru(get(h_284, W[94], &C[307])) && tru(p_285)) ? js_add(js_add(js_add((tru(get(h_284, W[95], &C[308])) ? get(get(E[0].o->v[0], W[94], &C[309]), W[110], &C[310]) : get(get(E[0].o->v[0], W[94], &C[311]), W[89], &C[312])), ((fabsf(num(get(p_285, W[116], &C[313]))) * num(get(get(E[0].o->v[0], W[94], &C[314]), W[111], &C[315]))) / (float)(2))), mx((float)(0), num(get(p_285, W[117], &C[316])))), (num(get(get(E[0].o->v[0], W[94], &C[317]), W[101], &C[318])) / (float)(2))) : N((float)(0)));
}
static V w56(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b56(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dressed, circle-face.js:127 */
static V b57(V *E, V x_286, V cx_287, V ey_288, V e_289, V on_290, V ink_291, V dark_292, V back_293, V h_294, V p_295) {
return js_call(E[0].o->v[0], 12, Vs({ x_286, cx_287, js_add(ey_288, (mx(num(js_call(E[1], 1, Vs({ h_294 }))), num(js_add(js_call(E[2], 2, Vs({ h_294, p_295 })), get(E[3].o->v[0], W[198], &C[319])))) * num(e_289))), N(((num(get(E[3].o->v[0], W[122], &C[320])) * num(e_289)) / (float)(15))), on_290, ink_291, dark_292, back_293, ey_288, e_289, h_294, N(((tru(get(h_294, W[91], &C[321])) && tru(p_295)) ? ((num(js_add(get(p_295, W[113], &C[322]), get(p_295, W[114], &C[323]))) / (float)(2)) * num(get(get(E[4].o->v[0], W[91], &C[324]), W[102], &C[325]))) : (float)(0))) }));
}
static V w57(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b57(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* smallWide, circle-face.js:130 */
static float b59(V *E, float h_303) {
return ((((float)(2) * num(js_add(get(E[0].o->v[0], W[30], &C[326]), (float)(1)))) * h_303) * num(get(get(E[0].o->v[0], W[34], &C[327]), W[87], &C[328])));
}
static V w59(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b59(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:5 */
static V b4(V api_1) {
Obj *F_2 = box(UNDEF); Obj *LID_3 = box(UNDEF); Obj *TAU_4 = box(UNDEF); Obj *mx_5 = box(UNDEF); Obj *cl_6 = box(UNDEF); Obj *REST_7 = box(UNDEF); Obj *BAR_9 = box(UNDEF); Obj *CL_10 = box(UNDEF); Obj *SELF_11 = box(UNDEF); Obj *by_12 = box(UNDEF); Obj *some_14 = box(UNDEF); Obj *off_16 = box(UNDEF); Obj *clock_17 = box(UNDEF); Obj *has_18 = box(UNDEF); Obj *wears_20 = box(UNDEF); Obj *seat_21 = box(UNDEF); Obj *up_22 = box(UNDEF); Obj *down_24 = box(UNDEF); Obj *top_26 = box(UNDEF); Obj *bottom_27 = box(UNDEF); Obj *light_29 = box(UNDEF); Obj *curve_30 = box(UNDEF); Obj *lashes_31 = box(UNDEF); Obj *mouth_33 = box(UNDEF); Obj *draw_34 = box(UNDEF); Obj *span_35 = box(UNDEF); Obj *faceWide_36 = box(UNDEF); Obj *barFits_37 = box(UNDEF); Obj *MT_39 = box(UNDEF); Obj *ROOT_42 = box(UNDEF); Obj *dress_43 = box(UNDEF); Obj *NONE_46 = box(UNDEF); V self_15 = js_fn(w9, Vs({ O(has_18), O(by_12), O(SELF_11), O(some_14) }), 4); (void)self_15; V place_28 = js_fn(w24, Vs({ O(wears_20), O(up_22), O(down_24), O(F_2), O(CL_10) }), 5); (void)place_28; bset(lashes_31, js_fn(w28, Vs({ O(F_2), O(mx_5), O(curve_30), O(TAU_4) }), 4)); V smile_32 = js_fn(w31, nullptr, 0); (void)smile_32; bset(mouth_33, js_fn(w33, Vs({ O(F_2) }), 1)); bset(draw_34, js_fn(w36, Vs({ O(off_16), O(clock_17), api_1, O(light_29), O(wears_20), O(mx_5), O(LID_3), O(F_2), O(TAU_4), O(cl_6), O(lashes_31), O(mouth_33) }), 12)); bset(barFits_37, js_fn(w45, Vs({ O(BAR_9), O(span_35), O(faceWide_36) }), 3)); V bar_38 = js_fn(w46, Vs({ O(barFits_37), O(mx_5), O(faceWide_36), O(span_35), O(cl_6), O(BAR_9), O(draw_34), O(bottom_27), O(top_26) }), 9); (void)bar_38; V meter_40 = js_fn(w48, Vs({ O(MT_39), O(span_35), O(cl_6), O(draw_34), O(bottom_27), O(top_26) }), 6); (void)meter_40; bset(dress_43, js_fn(w51, Vs({ O(seat_21), O(ROOT_42), O(CL_10) }), 3)); V small_47 = js_fn(w58, Vs({ O(F_2), O(draw_34), O(REST_7), O(NONE_46) }), 4); (void)small_47; 
bset(F_2, get(get(js_global("window"), W[252], &C[241]), W[246], &C[242]));
bset(LID_3, get(get(js_global("window"), W[252], &C[243]), W[247], &C[244]));
bset(TAU_4, val((3.14159265f * (float)(2))));
bset(mx_5, js_fn(w5, nullptr, 0));
bset(cl_6, js_fn(w6, nullptr, 0));
bset(REST_7, ({ V t_393 = js_objlit(nullptr, nullptr, 0); js_put(t_393, W[276], N((float)(0))); js_put(t_393, W[277], N((float)(0))); js_put(t_393, W[122], N((float)(0))); js_put(t_393, W[123], N((float)(0))); js_put(t_393, W[120], get(F_2->v[0], W[150], &C[245])); js_put(t_393, W[125], N((float)(0))); js_put(t_393, W[124], N((float)(0))); js_put(t_393, W[121], N((float)(0))); js_put(t_393, W[269], N((float)(0))); js_assign(t_393, get(F_2->v[0], W[153], &C[246])); t_393; }));
V MOODS_8 = get(F_2->v[0], W[156], &C[247]); (void)MOODS_8;
bset(BAR_9, get(F_2->v[0], W[160], &C[248]));
bset(CL_10, get(get(js_global("window"), W[252], &C[249]), W[248], &C[250]));
bset(SELF_11, get(F_2->v[0], W[157], &C[251]));
bset(by_12, js_objlit(KT[54], Vs({ N((float)((-1))), N((float)(0)), N((float)(0)) }), 3));
V mood_13 = js_fn(w7, Vs({ O(REST_7), MOODS_8, O(by_12), O(SELF_11) }), 4); (void)mood_13;
bset(some_14, js_fn(w8, nullptr, 0));

bset(off_16, js_fn(w10, Vs({ api_1 }), 1));
bset(clock_17, js_fn(w11, Vs({ api_1 }), 1));
bset(has_18, js_fn(w12, Vs({ O(off_16), O(clock_17), api_1 }), 3));
V hands_19 = js_fn(w13, Vs({ O(off_16), O(clock_17), api_1 }), 3); (void)hands_19;
bset(wears_20, js_fn(w14, Vs({ O(off_16), O(clock_17), O(CL_10), api_1 }), 4));
bset(seat_21, js_fn(w16, Vs({ O(CL_10) }), 1));
bset(up_22, js_fn(w17, Vs({ O(seat_21), O(CL_10), O(top_26) }), 3));
V neck_23 = js_fn(w18, Vs({ O(CL_10) }), 1); (void)neck_23;
bset(down_24, js_fn(w19, Vs({ neck_23, O(CL_10), O(bottom_27) }), 3));
V out_25 = js_fn(w20, Vs({ O(F_2), O(CL_10) }), 2); (void)out_25;
bset(top_26, js_fn(w22, Vs({ O(F_2) }), 1));
bset(bottom_27, js_fn(w23, Vs({ O(F_2) }), 1));

bset(light_29, js_fn(w25, nullptr, 0));
bset(curve_30, js_fn(w26, nullptr, 0));




bset(span_35, js_fn(w43, Vs({ O(top_26), O(bottom_27) }), 2));
bset(faceWide_36, js_fn(w44, Vs({ O(off_16), O(BAR_9) }), 2));


bset(MT_39, get(get(js_global("window"), W[252], &C[299]), W[250], &C[300]));

V meterHigh_41 = js_fn(w50, Vs({ O(MT_39) }), 1); (void)meterHigh_41;
bset(ROOT_42, val((-2.2f)));

V lips_44 = js_fn(w56, Vs({ O(F_2) }), 1); (void)lips_44;
V dressed_45 = js_fn(w57, Vs({ O(dress_43), neck_23, lips_44, O(CL_10), O(F_2) }), 5); (void)dressed_45;
bset(NONE_46, js_objlit(nullptr, nullptr, 0));

V smallWide_48 = js_fn(w59, Vs({ O(F_2) }), 1); (void)smallWide_48;
return js_objlit(KT[56], Vs({ off_16->v[0], draw_34->v[0], mouth_33->v[0], smile_32, seat_21->v[0], place_28, wears_20->v[0], hands_19, dress_43->v[0], dressed_45, up_22->v[0], down_24->v[0], out_25, CL_10->v[0], bar_38, barFits_37->v[0], meter_40, meterHigh_41, self_15, get(SELF_11->v[0], W[135], &C[329]), mood_13, top_26->v[0], bottom_27->v[0], MOODS_8, BAR_9->v[0], has_18->v[0], small_47, smallWide_48, REST_7->v[0], get(F_2->v[0], W[154], &C[330]), get(F_2->v[0], W[158], &C[331]), get(F_2->v[0], W[159], &C[332]) }), 32);
return UNDEF;
}
static V w4(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b4((n > 0 ? A[0] : UNDEF))); }
/* the script circle-face.js */
static void s60(void) {
set(js_global("window"), W[323], js_fn(w4, nullptr, 0), &C[333]);

}
/* cl, his-hand.js:4 */
static float b63(V v_408) {
return mx((float)(0), mn((float)(1), num(v_408)));
}
static V w63(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b63((n > 0 ? A[0] : UNDEF))); }
/* at, his-hand.js:8 */
static V b67(V *E, V p_440) {
V u_428 = idx(p_440, 0); (void)u_428; V v_429 = idx(p_440, 1); (void)v_429; return js_arr(Vs({ js_add(get(E[0], W[219], &C[338]), ((((num(u_428) * num(get(E[0], W[71], &C[339]))) * num(E[1])) - (num(v_429) * num(E[2]))) * num(get(E[0], W[324], &C[340])))), js_add(get(E[0], W[89], &C[341]), ((((num(u_428) * num(get(E[0], W[71], &C[342]))) * num(E[2])) + (num(v_429) * num(E[1]))) * num(get(E[0], W[324], &C[343])))) }), 2);
}
static V w67(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b67(E, (n > 0 ? A[0] : UNDEF))); }
/* p, his-hand.js:5 */
static V b65(V *E, V i_412) {
return idx(E[0], mx((float)(0), mn((js_len(E[0]) - (float)(1)), num(i_412))));
}
static V w65(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b65(E, (n > 0 ? A[0] : UNDEF))); }
/* smooth, his-hand.js:5 */
static V b64(V x_409, V P_410) {
V p_411 = js_fn(w65, Vs({ P_410 }), 1); (void)p_411;
(void)js_mcall(x_409, W[256], M_beginPath, 0, nullptr);
(void)({ V t_443 = x_409; V t_444 = ({ V t_445 = js_arr(nullptr, 0); js_push_all(t_445, idx(P_410, 0)); t_445; }); js_mcall(t_443, W[257], M_moveTo, t_444.o->n, t_444.o->v); });
{ int i_413 = 0; (void)i_413; for (; (((float)((i_413 + 1)) < js_len(P_410))); i_413++) { V a_414 = js_call(p_411, 1, Vs({ N((float)((i_413 - 1))) })); (void)a_414; V b_415 = js_call(p_411, 1, Vs({ N((float)(i_413)) })); (void)b_415; V c_416 = js_call(p_411, 1, Vs({ N((float)((i_413 + 1))) })); (void)c_416; V d_417 = js_call(p_411, 1, Vs({ N((float)((i_413 + 2))) })); (void)d_417;
(void)({ V t_446 = x_409; V t_447 = ({ V t_448 = js_arr(nullptr, 0); js_push(t_448, js_add(idx(b_415, 0), ((num(idx(c_416, 0)) - num(idx(a_414, 0))) / (float)(6)))); js_push(t_448, js_add(idx(b_415, 1), ((num(idx(c_416, 1)) - num(idx(a_414, 1))) / (float)(6)))); js_push(t_448, N((num(idx(c_416, 0)) - ((num(idx(d_417, 0)) - num(idx(b_415, 0))) / (float)(6))))); js_push(t_448, N((num(idx(c_416, 1)) - ((num(idx(d_417, 1)) - num(idx(b_415, 1))) / (float)(6))))); js_push_all(t_448, c_416); t_448; }); js_mcall(t_446, W[325], M_bezierCurveTo, t_447.o->n, t_447.o->v); }); } }
return UNDEF;
}
static V w64(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b64((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b69(V *E, V k_432) {
return js_add(idx(E[0], k_432), ((num(js_add(idx(idx(get(PT_404, W[202], &C[353]), E[1]), k_432), ((num(idx(idx(get(PT_404, W[203], &C[354]), E[1]), k_432)) - num(idx(idx(get(PT_404, W[202], &C[355]), E[1]), k_432))) * num(E[2])))) - num(idx(E[0], k_432))) * num(E[3])));
}
static V w69(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b69(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b68(V *E, V o_430, V i_431) {
return js_call(E[0], 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[297], M_map, 1, Vs({ js_fn(w69, Vs({ o_430, i_431, val(num(E[1])), val(num(E[2])) }), 4) })) }));
}
static V w68(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b68(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:11 */
static V b70(V *E, V k_435) {
return js_add(idx(E[0], k_435), ((num(idx(E[1], k_435)) - num(idx(E[0], k_435))) * num(E[2])));
}
static V w70(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b70(E, (n > 0 ? A[0] : UNDEF))); }
/* draw, his-hand.js:7 */
static V b66(V x_418, V H_419, V ink_420, V back_421) {
float co_422 = cosf(num(get(H_419, W[87], &C[334]))); (void)co_422;
float si_423 = sinf(num(get(H_419, W[87], &C[335]))); (void)si_423;
float c_424 = b63(get(H_419, W[202], &C[336])); (void)c_424;
float f_425 = b63(get(H_419, W[203], &C[337])); (void)f_425;
V at_426 = js_fn(w67, Vs({ H_419, val(co_422), val(si_423) }), 3); (void)at_426;
(void)js_mcall(x_418, W[259], M_save, 0, nullptr);
set(x_418, W[262], ({ auto t_441 = S(W[260]); set(x_418, W[261], t_441, &C[344]); t_441; }), &C[345]);
set(x_418, W[265], ink_420, &C[346]);
set(x_418, W[264], back_421, &C[347]);
set(x_418, W[263], val(((num(get(PT_404, W[109], &C[348])) * num(get(H_419, W[324], &C[349]))) * num(({ auto t_442 = get(H_419, W[109], &C[350]); tru(t_442) ? t_442 : N((float)(1)); })))), &C[351]);
(void)b64(x_418, js_mcall(get(PT_404, W[107], &C[352]), W[297], M_map, 1, Vs({ js_fn(w68, Vs({ at_426, val(f_425), val(c_424) }), 3) })));
(void)js_mcall(x_418, W[180], M_fill, 0, nullptr);
(void)js_mcall(x_418, W[267], M_stroke, 0, nullptr);
float fold_427 = b63(N((((float)(2) * c_424) - (float)(1)))); (void)fold_427;
if (((fold_427 > (float)(0)))) { { V l_449 = get(PT_404, W[204], &C[356]); if (l_449.t != T_OBJ || l_449.o->kind != K_ARR) js_bad("for of"); else for (int i_450 = 0; i_450 < l_449.o->n; i_450++) { V t_451 = l_449.o->v[i_450]; V a_433 = idx(t_451, 0); (void)a_433; V b_434 = idx(t_451, 1); (void)b_434; { (void)b64(x_418, js_arr(Vs({ js_call(at_426, 1, Vs({ a_433 })), js_call(at_426, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[297], M_map, 1, Vs({ js_fn(w70, Vs({ a_433, b_434, val(fold_427) }), 3) })) })) }), 2));
(void)js_mcall(x_418, W[267], M_stroke, 0, nullptr); } } } }
(void)js_mcall(x_418, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w66(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b66((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, his-hand.js:13 */
static V b71(V x_436, V H_437, V ink_438, V back_439) {
return b66(x_436, ({ V t_452 = js_objlit(nullptr, nullptr, 0); js_put(t_452, W[202], N((float)(1))); js_put(t_452, W[203], N((float)(1))); js_assign(t_452, H_437); t_452; }), ink_438, back_439);
}
static V w71(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b71((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* the script his-hand.js */
static void s72(void) {
draw_407 = js_fn(w66, nullptr, 0); 
PT_404 = get(get(js_global("window"), W[252], &C[357]), W[249], &C[358]);
cl_405 = js_fn(w63, nullptr, 0);
smooth_406 = js_fn(w64, nullptr, 0);

set(js_global("window"), W[327], js_objlit(KT[57], Vs({ draw_407, js_fn(w71, nullptr, 0), get(PT_404, W[26], &C[359]) }), 3), &C[360]);

}
/* a function, clock-faces.js:28 */
static V b81(V *E, V q_495, V i_496) {
if (!tru(i_496)) { (void)js_mcall(E[0], W[257], M_moveTo, 2, Vs({ idx(q_495, 0), idx(q_495, 1) })); } else { if (((js_len(q_495) == (float)(2)))) { (void)js_mcall(E[0], W[272], M_lineTo, 2, Vs({ idx(q_495, 0), idx(q_495, 1) })); } else { if (((js_len(q_495) == (float)(6)))) { (void)js_mcall(E[0], W[325], M_bezierCurveTo, 6, Vs({ idx(q_495, 0), idx(q_495, 1), idx(q_495, 2), idx(q_495, 3), idx(q_495, 4), idx(q_495, 5) })); } else { (void)js_mcall(E[0], W[266], M_closePath, 0, nullptr); } } }
return UNDEF;
}
static V w81(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b81(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* digit, clock-faces.js:26 */
static V b80(V g_484, V n_485, V x_486, V y_487, float h_488, float pen_489, V ink_490, V r_491, V sx_492, V rim_493) {
float k_494 = (h_488 / (float)(100)); (void)k_494;
(void)js_mcall(g_484, W[259], M_save, 0, nullptr);
(void)js_mcall(g_484, W[328], M_translate, 2, Vs({ x_486, y_487 }));
if (tru(r_491)) { (void)js_mcall(g_484, W[329], M_rotate, 1, Vs({ r_491 })); }
(void)js_mcall(g_484, W[330], M_scale, 2, Vs({ N((k_494 * mx(0.04f, num(sx_492)))), N(k_494) }));
(void)js_mcall(g_484, W[328], M_translate, 2, Vs({ N((float)((-30))), N((float)((-50))) }));
set(g_484, W[262], ({ auto t_691 = S(W[260]); set(g_484, W[261], t_691, &C[361]); t_691; }), &C[362]);
(void)js_mcall(g_484, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(idx(DIGITS_463, n_485), W[255], M_forEach, 1, Vs({ js_fn(w81, Vs({ g_484 }), 1) }));
if (tru(rim_493)) { set(g_484, W[265], DARK_453, &C[363]);
set(g_484, W[263], val(((pen_489 + (float)(9)) / k_494)), &C[364]);
(void)js_mcall(g_484, W[267], M_stroke, 0, nullptr); }
set(g_484, W[265], ink_490, &C[365]);
set(g_484, W[263], val((pen_489 / k_494)), &C[366]);
(void)js_mcall(g_484, W[267], M_stroke, 0, nullptr);
(void)js_mcall(g_484, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w80(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b80((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* number, clock-faces.js:31 */
static V b82(V g_497, float v_498, V two_499, float x_500, V y_501, float h_502, V pen_503, V gap_504, V ink_505) {
V wide_506 = js_add((h_502 * 0.6f), gap_504); (void)wide_506;
V both_507 = ({ auto t_692 = two_499; tru(t_692) ? t_692 : B((v_498 > (float)(9))); }); (void)both_507;
if (tru(both_507)) { (void)b80(g_497, N(floorf((v_498 / (float)(10)))), N((x_500 - (num(wide_506) / (float)(2)))), y_501, h_502, num(pen_503), ink_505, N((float)(0)), N((float)(1)), B(false)); }
(void)b80(g_497, N(fmodf(v_498, (float)(10))), N((tru(both_507) ? (x_500 + (num(wide_506) / (float)(2))) : x_500)), y_501, h_502, num(pen_503), ink_505, N((float)(0)), N((float)(1)), B(false));
return UNDEF;
}
static V w82(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b82((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* disc, clock-faces.js:32 */
static V b83(V g_508, V x_509, V y_510, V r_511, V c_512) {
if (((num(r_511) <= (float)(0)))) { return UNDEF; }
set(g_508, W[264], c_512, &C[367]);
(void)js_mcall(g_508, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_508, W[258], M_arc, 5, Vs({ x_509, y_510, r_511, N((float)(0)), N(TAU_457) }));
(void)js_mcall(g_508, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w83(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b83((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* px, clock-faces.js:9 */
static float b78(V a_480, float r_481) {
return (sinf(num(a_480)) * r_481);
}
static V w78(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b78((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* py, clock-faces.js:9 */
static float b79(V a_482, float r_483) {
return ((-cosf(num(a_482))) * r_483);
}
static V w79(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b79((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* ball, clock-faces.js:45 */
static V b88(V g_549, V a_550, V r_551) {
if (((num(r_551) > (float)(0)))) { (void)({ auto a_693 = g_549; auto a_694 = N(b78(a_550, EDGE_470)); auto a_695 = N(b79(a_550, EDGE_470)); auto a_696 = js_add(r_551, 3.5f); auto a_697 = DARK_453; b83(a_693, a_694, a_695, a_696, a_697); });
(void)({ auto a_698 = g_549; auto a_699 = N(b78(a_550, EDGE_470)); auto a_700 = N(b79(a_550, EDGE_470)); auto a_701 = r_551; auto a_702 = LIGHT_454; b83(a_698, a_699, a_700, a_701, a_702); }); }
return UNDEF;
}
static V w88(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b88((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* cl, clock-faces.js:9 */
static float b75(V v_474) {
return mx((float)(0), mn((float)(1), num(v_474)));
}
static V w75(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b75((n > 0 ? A[0] : UNDEF))); }
/* ease, clock-faces.js:9 */
static float b77(V v_478) {
float k_479 = b75(v_478); (void)k_479;
return ((k_479 * k_479) * ((float)(3) - ((float)(2) * k_479)));
return 0;
}
static V w77(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b77((n > 0 ? A[0] : UNDEF))); }
/* mix, clock-faces.js:9 */
static float b76(float a_475, float b_476, float k_477) {
return (a_475 + ((b_476 - a_475) * k_477));
}
static V w76(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b76((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* part, clock-faces.js:35 */
static V b86(V g_525, float a_526, V f_527) {
V was_528 = get(g_525, W[279], &C[368]); (void)was_528;
set(g_525, W[279], val((num(was_528) * a_526)), &C[369]);
(void)js_call(f_527, 0, nullptr);
set(g_525, W[279], was_528, &C[370]);
return UNDEF;
}
static V w86(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b86((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* ring, clock-faces.js:34 */
static V b85(V g_519, V x_520, V y_521, V r_522, V w_523, V c_524) {
set(g_519, W[265], c_524, &C[371]);
set(g_519, W[263], w_523, &C[372]);
(void)js_mcall(g_519, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_519, W[258], M_arc, 5, Vs({ x_520, y_521, r_522, N((float)(0)), N(TAU_457) }));
(void)js_mcall(g_519, W[267], M_stroke, 0, nullptr);
return UNDEF;
}
static V w85(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b85((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, clock-faces.js:50 */
static V b90(V *E) {
return b85(E[0], N((float)(0)), N((float)(0)), N((float)(174)), N((float)(6)), LIGHT_454);
}
static V w90(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b90(E)); }
/* bar, clock-faces.js:33 */
static V b84(V g_513, V a_514, V r0_515, V r1_516, V pen_517, V c_518) {
set(g_513, W[265], c_518, &C[376]);
set(g_513, W[263], pen_517, &C[377]);
set(g_513, W[262], S(W[260]), &C[378]);
(void)js_mcall(g_513, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_513, W[257], M_moveTo, 2, Vs({ N(b78(a_514, num(r0_515))), N(b79(a_514, num(r0_515))) }));
(void)js_mcall(g_513, W[272], M_lineTo, 2, Vs({ N(b78(a_514, num(r1_516))), N(b79(a_514, num(r1_516))) }));
(void)js_mcall(g_513, W[267], M_stroke, 0, nullptr);
return UNDEF;
}
static V w84(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b84((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* seconds, clock-faces.js:46 */
static V b89(V g_552, V how_553, V glide_554, float s_555, V from_556) {
float n_557 = floorf(s_555); (void)n_557;
float f_558 = (s_555 - n_557); (void)f_558;
float a_559 = ((n_557 / (float)(60)) * TAU_457); (void)a_559;
if (((eq(how_553, N((float)(1)))) && !tru(glide_554))) { if (((f_558 < 0.22f))) { (void)b88(g_552, N((a_559 - (TAU_457 / (float)(60)))), N((BALL_471 * ((float)(1) - b77(N((f_558 / 0.22f))))))); }
(void)b88(g_552, N(a_559), N((BALL_471 * (((f_558 < 0.22f)) ? (b77(N((f_558 / 0.22f))) * 1.15f) : b76(1.15f, (float)(1), b77(N(((f_558 - 0.22f) / 0.15f)))))))); }
if (((eq(how_553, N((float)(1)))) && tru(glide_554))) { (void)b88(g_552, N(((s_555 / (float)(60)) * TAU_457)), N(BALL_471)); }
if ((eq(how_553, N((float)(2))))) { float to_560 = (tru(glide_554) ? s_555 : (tru(n_557) ? ((n_557 - (float)(1)) + b77(N((f_558 / 0.22f)))) : (float)(0))); (void)to_560;
(void)b86(g_552, 0.16f, js_fn(w90, Vs({ g_552 }), 1));
set(g_552, W[263], val(6), &C[373]);
set(g_552, W[262], S(W[260]), &C[374]);
set(g_552, W[265], LIGHT_454, &C[375]);
float top_561 = ((-TAU_457) / (float)(4)); (void)top_561;
if (((s_555 < 0.8f))) { (void)js_mcall(g_552, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_552, W[258], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(((b77(N((s_555 / 0.8f))) * TAU_457) + top_561)), N((TAU_457 + top_561)) }));
(void)js_mcall(g_552, W[267], M_stroke, 0, nullptr); }
(void)js_mcall(g_552, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_552, W[258], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(top_561), N((mx(0.001f, ((to_560 / (float)(60)) * TAU_457)) + top_561)) }));
(void)js_mcall(g_552, W[267], M_stroke, 0, nullptr); }
if (((eq(how_553, N((float)(3)))) && tru(glide_554))) { (void)b84(g_552, N(((s_555 / (float)(60)) * TAU_457)), from_556, N((float)(168)), N(2.6f), LIGHT_454); }
if (((eq(how_553, N((float)(3)))) && !tru(glide_554))) { float k_562 = (((f_558 < 0.14f)) ? (b77(N((f_558 / 0.14f))) * 1.12f) : ((float)(1) + ((0.12f * expf(((-(f_558 - 0.14f)) * (float)(22)))) * cosf(((f_558 - 0.14f) * (float)(40)))))); (void)k_562;
(void)b84(g_552, N(((((n_557 - (float)(1)) + k_562) / (float)(60)) * TAU_457)), from_556, N((float)(168)), N(2.6f), LIGHT_454); }
return UNDEF;
}
static V w89(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b89((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, clock-faces.js:38 */
static V b87(V g_529, V t_530, float x_531, V y_532, float e_533, V ink_534) {
V Z_535 = get(get(get(js_global("window"), W[252], &C[382]), W[251], &C[383]), W[34], &C[384]); (void)Z_535;
float h_536 = (num(get(Z_535, W[177], &C[385])) * e_533); (void)h_536;
float w_537 = (0.6f * h_536); (void)w_537;
V D_538 = ((((num(idx(t_530, 0)) > (float)(9))) || tru(idx(t_530, 2))) ? js_arr(Vs({ N(floorf((num(idx(t_530, 0)) / (float)(10)))), N(fmodf(num(idx(t_530, 0)), (float)(10))) }), 2) : js_arr(Vs({ idx(t_530, 0) }), 1)); (void)D_538;
float gap_539 = (num(get(Z_535, W[61], &C[386])) * h_536); (void)gap_539;
float mid_540 = (num(get(Z_535, W[237], &C[387])) * h_536); (void)mid_540;
float step_541 = (w_537 + gap_539); (void)step_541;
float all_542 = ((((js_len(D_538) + (float)(2)) * w_537) + (js_len(D_538) * gap_539)) + mid_540); (void)all_542;
float at_543 = ((x_531 - (all_542 / (float)(2))) + (w_537 / (float)(2))); (void)at_543;
{ V l_703 = D_538; if (l_703.t != T_OBJ || l_703.o->kind != K_ARR) js_bad("for of"); else for (int i_704 = 0; i_704 < l_703.o->n; i_704++) { V n_545 = l_703.o->v[i_704]; (void)n_545; { (void)b80(g_529, n_545, N(at_543), y_532, h_536, (num(get(Z_535, W[236], &C[388])) * h_536), ink_534, N((float)(0)), N((float)(1)), B(false));
at_543 += step_541; } } }
float edge_544 = ((at_543 - gap_539) - (w_537 / (float)(2))); (void)edge_544;
{ V l_706 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_706.t != T_OBJ || l_706.o->kind != K_ARR) js_bad("for of"); else for (int i_707 = 0; i_707 < l_706.o->n; i_707++) { V s_546 = l_706.o->v[i_707]; (void)s_546; { (void)b83(g_529, N((edge_544 + (mid_540 / (float)(2)))), js_add(y_532, ((num(s_546) * 0.2f) * h_536)), N((num(get(Z_535, W[72], &C[389])) * h_536)), ink_534); } } }
{ V l_709 = js_arr(Vs({ js_arr(Vs({ N(floorf((num(idx(t_530, 1)) / (float)(10)))), N((float)(0)) }), 2), js_arr(Vs({ N(fmodf(num(idx(t_530, 1)), (float)(10))), N((float)(1)) }), 2) }), 2); if (l_709.t != T_OBJ || l_709.o->kind != K_ARR) js_bad("for of"); else for (int i_710 = 0; i_710 < l_709.o->n; i_710++) { V t_711 = l_709.o->v[i_710]; V n_547 = idx(t_711, 0); (void)n_547; V i_548 = idx(t_711, 1); (void)i_548; { (void)b80(g_529, n_547, N((((edge_544 + mid_540) + (w_537 / (float)(2))) + (num(i_548) * step_541))), y_532, h_536, (num(get(Z_535, W[236], &C[390])) * h_536), ink_534, N((float)(0)), N((float)(1)), B(false)); } } }
return UNDEF;
}
static V w87(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b87((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* H, clock-faces.js:62 */
static V b98(V *E, V w_605) {
return js_objlit(KT[58], Vs({ N(num(E[0])), N(num(E[1])), E[2], N((float)(num(E[3]))), E[4], N((float)(1)), N((float)(1)), w_605 }), 8);
}
static V w98(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b98(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, clock-faces.js:61 */
static V b97(V *E, V g_594, V a_595, float tip_596, V U_597, V full_598) {
int side_599 = (((sinf(num(a_595)) >= (-0.000001f))) ? 1 : (-1)); (void)side_599;
float off_600 = ((0.17f * num(U_597)) * (float)(side_599)); (void)off_600;
float line_601 = (tru(full_598) ? 1.9f : 1.1f); (void)line_601;
float x_602 = (b78(a_595, (tip_596 - (1.2f * num(U_597)))) + (off_600 * cosf(num(a_595)))); (void)x_602;
float y_603 = (b79(a_595, (tip_596 - (1.2f * num(U_597)))) + (off_600 * sinf(num(a_595)))); (void)y_603;
V H_604 = js_fn(w98, Vs({ val(x_602), val(y_603), a_595, val(side_599), U_597 }), 5); (void)H_604;
(void)js_call(E[0].o->v[0], 4, Vs({ g_594, js_call(H_604, 1, Vs({ N((line_601 + (69.6f / num(U_597)))) })), DARK_453, DARK_453 }));
(void)js_call(E[0].o->v[0], 4, Vs({ g_594, js_call(H_604, 1, Vs({ N(line_601) })), LIGHT_454, (tru(full_598) ? LIGHT_454 : DARK_453) }));
if (!tru(full_598)) { return UNDEF; }
(void)js_mcall(g_594, W[259], M_save, 0, nullptr);
(void)js_mcall(g_594, W[328], M_translate, 2, Vs({ N(x_602), N(y_603) }));
(void)js_mcall(g_594, W[329], M_rotate, 1, Vs({ a_595 }));
(void)js_mcall(g_594, W[330], M_scale, 2, Vs({ N(((float)(side_599) * num(U_597))), U_597 }));
set(g_594, W[265], DARK_453, &C[392]);
set(g_594, W[263], val(0.1f), &C[393]);
set(g_594, W[262], S(W[260]), &C[394]);
{ V l_712 = get(PT_456, W[204], &C[395]); if (l_712.t != T_OBJ || l_712.o->kind != K_ARR) js_bad("for of"); else for (int i_713 = 0; i_713 < l_712.o->n; i_713++) { V t_714 = l_712.o->v[i_713]; V p_606 = idx(t_714, 0); (void)p_606; V q_607 = idx(t_714, 1); (void)q_607; { (void)js_mcall(g_594, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_594, W[257], M_moveTo, 2, Vs({ idx(p_606, 0), idx(p_606, 1) }));
(void)js_mcall(g_594, W[272], M_lineTo, 2, Vs({ idx(q_607, 0), idx(q_607, 1) }));
(void)js_mcall(g_594, W[267], M_stroke, 0, nullptr); } } }
(void)js_mcall(g_594, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_594, W[257], M_moveTo, 2, Vs({ N((-0.29f)), N(0.06f) }));
(void)js_mcall(g_594, W[272], M_lineTo, 2, Vs({ N((-0.155f)), N(0.19f) }));
(void)js_mcall(g_594, W[267], M_stroke, 0, nullptr);
(void)js_mcall(g_594, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w97(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b97(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* hands, clock-faces.js:66 */
static V b99(V *E, V g_608, V s_609) {
V T_610 = js_call(E[0].o->v[0], 0, nullptr); (void)T_610;
V quiet_611 = js_mcall(E[1], W[335], M_none, 0, nullptr); (void)quiet_611;
V glide_612 = js_mcall(E[1], W[336], M_none, 0, nullptr); (void)glide_612;
if (((num(quiet_611) > (float)(1)))) { (void)b89(g_608, quiet_611, glide_612, num(s_609), N((float)((tru(E[2].o->v[0]) ? 74 : 12)))); }
{ int i_613 = 0; (void)i_613; for (; ((i_613 < 12)); i_613++) { (void)({ auto a_715 = g_608; auto a_716 = N(b78(N((((float)(i_613) * TAU_457) / (float)(12))), 174.5f)); auto a_717 = N(b79(N((((float)(i_613) * TAU_457) / (float)(12))), 174.5f)); auto a_718 = N((tru((i_613 % 3)) ? 2.6f : (tru(quiet_611) ? ((eq(quiet_611, N((float)(2)))) ? 2.9f : (float)(4)) : (float)(5)))); auto a_719 = ((tru((i_613 % 3)) || tru(quiet_611)) ? HALF_455 : LIGHT_454); b83(a_715, a_716, a_717, a_718, a_719); }); } }
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[337], M_none, 5, Vs({ g_608, N((float)(0)), N((float)(5)), N(0.44f), js_objlit(KT[59], Vs({ N(b78(get(T_610, W[338], &C[396]), 0.8f)), N(b79(get(T_610, W[338], &C[397]), 0.8f)), N(0.8f), N(0.9f) }), 4) })); } else { (void)b83(g_608, N((float)(0)), N((float)(0)), N((float)(7)), LIGHT_454); }
(void)js_call(E[3].o->v[0], 5, Vs({ g_608, get(T_610, W[338], &C[398]), N((float)(165)), N(23.5f), B(false) }));
(void)js_call(E[3].o->v[0], 5, Vs({ g_608, get(T_610, W[339], &C[399]), N((float)(125)), N(29.5f), B(true) }));
if ((eq(quiet_611, N((float)(1))))) { (void)b89(g_608, quiet_611, glide_612, num(s_609), N((float)(0))); }
return UNDEF;
}
static V w99(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b99(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bars, clock-faces.js:72 */
static V b100(V *E, V g_614, V s_615) {
V T_616 = js_call(E[0].o->v[0], 0, nullptr); (void)T_616;
{ int i_617 = 0; (void)i_617; for (; ((i_617 < 60)); i_617++) { if (tru((i_617 % 5))) { (void)({ auto a_720 = g_614; auto a_721 = N(b78(N((((float)(i_617) * TAU_457) / (float)(60))), (float)(171))); auto a_722 = N(b79(N((((float)(i_617) * TAU_457) / (float)(60))), (float)(171))); auto a_723 = N(1.4f); auto a_724 = HALF_455; b83(a_720, a_721, a_722, a_723, a_724); }); } else { if (tru((i_617 % 15))) { (void)b84(g_614, N((((float)(i_617) * TAU_457) / (float)(60))), N((float)(147)), N((float)(160)), N((float)(6)), LIGHT_454); } else { (void)({ auto a_726 = g_614; auto a_727 = ({ auto t_725 = ((float)(i_617) / (float)(5)); tru(t_725) ? t_725 : (float)(12); }); auto a_728 = B(false); auto a_729 = b78(N((((float)(i_617) * TAU_457) / (float)(60))), (float)(149)); auto a_730 = N(b79(N((((float)(i_617) * TAU_457) / (float)(60))), (float)(149))); auto a_731 = (float)(27); auto a_732 = N(5.4f); auto a_733 = N((float)(5)); auto a_734 = LIGHT_454; b82(a_726, a_727, a_728, a_729, a_730, a_731, a_732, a_733, a_734); }); } } } }
(void)({ auto a_735 = g_614; auto a_736 = js_mcall(E[1], W[335], M_none, 0, nullptr); auto a_737 = js_mcall(E[1], W[336], M_none, 0, nullptr); auto a_738 = num(s_615); auto a_739 = N((float)(43)); b89(a_735, a_736, a_737, a_738, a_739); });
(void)b84(g_614, get(T_616, W[338], &C[400]), N((float)(43)), N((float)(121)), N((float)(17)), DARK_453);
(void)b84(g_614, get(T_616, W[338], &C[401]), N((float)(43)), N((float)(121)), N((float)(9)), LIGHT_454);
(void)b84(g_614, get(T_616, W[339], &C[402]), N((float)(43)), N((float)(82)), N((float)(27)), DARK_453);
(void)b84(g_614, get(T_616, W[339], &C[403]), N((float)(43)), N((float)(82)), N((float)(19)), LIGHT_454);
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[290], M_none, 5, Vs({ g_614, N((float)(40)), N((float)(15)), N(b78(get(T_616, W[338], &C[404]), (float)(1))), N(b79(get(T_616, W[338], &C[405]), (float)(1))) })); } else { (void)b83(g_614, N((float)(0)), N((float)(0)), N((float)(9)), LIGHT_454); }
return UNDEF;
}
static V w100(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b100(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:78 */
static V b102(V *E) {
(void)b85(E[0], N((float)(0)), N((float)(0)), N((float)(72)), N((float)(3)), LIGHT_454);
(void)b85(E[0], N((float)(0)), N((float)(0)), N((float)(138)), N((float)(3)), LIGHT_454);
return UNDEF;
}
static V w102(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b102(E)); }
/* rolling, clock-faces.js:77 */
static V b101(V *E, V g_618, V s_619) {
V T_620 = js_call(E[0].o->v[0], 0, nullptr); (void)T_620;
(void)b86(g_618, 0.2f, js_fn(w102, Vs({ g_618 }), 1));
{ int i_625 = 0; (void)i_625; for (; ((i_625 < 12)); i_625++) { (void)({ auto a_740 = g_618; auto a_741 = N(b78(N((((float)(i_625) * TAU_457) / (float)(12))), (float)(138))); auto a_742 = N(b79(N((((float)(i_625) * TAU_457) / (float)(12))), (float)(138))); auto a_743 = N((tru((i_625 % 3)) ? (float)(3) : 5.5f)); auto a_744 = HALF_455; b83(a_740, a_741, a_742, a_743, a_744); }); } }
(void)({ auto a_745 = g_618; auto a_746 = js_mcall(E[1], W[335], M_none, 0, nullptr); auto a_747 = js_mcall(E[1], W[336], M_none, 0, nullptr); auto a_748 = num(s_619); auto a_749 = N((float)(43)); b89(a_745, a_746, a_747, a_748, a_749); });
float X_621 = b78(get(T_620, W[339], &C[406]), (float)(72)); (void)X_621;
float Y_622 = b79(get(T_620, W[339], &C[407]), (float)(72)); (void)Y_622;
float x_623 = b78(get(T_620, W[338], &C[408]), (float)(138)); (void)x_623;
float y_624 = b79(get(T_620, W[338], &C[409]), (float)(138)); (void)y_624;
(void)b83(g_618, N(X_621), N(Y_622), N((float)(40)), DARK_453);
(void)b83(g_618, N(X_621), N(Y_622), N((float)(36)), LIGHT_454);
(void)b82(g_618, num(js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] }))), B(false), X_621, N(Y_622), (float)(34), N((float)(7)), N((float)(8)), DARK_453);
(void)b83(g_618, N(x_623), N(y_624), N((float)(34)), DARK_453);
(void)b85(g_618, N(x_623), N(y_624), N(28.3f), N(3.5f), LIGHT_454);
(void)b82(g_618, num(E[4].o->v[0]), B(true), x_623, N(y_624), (float)(25), N((float)(5)), N((float)(6)), LIGHT_454);
if (tru(E[5].o->v[0])) { (void)js_mcall(E[5].o->v[0], W[290], M_none, 5, Vs({ g_618, N((float)(32)), N(11.5f), N(b78(get(T_620, W[338], &C[410]), (float)(1))), N(b79(get(T_620, W[338], &C[411]), (float)(1))) })); }
return UNDEF;
}
static V w101(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b101(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:85 */
static V b104(V *E, V v_632, V i_633) {
if ((tru(E[0]) && !tru(i_633))) { return UNDEF; }
(void)b80(E[1], ((tru(E[2])) ? idx(E[3].o->v[0], i_633) : v_632), N((float)(((tru(E[0]) && (eq(i_633, N((float)(1))))) ? 0 : (tru(fmodf(num(i_633), (float)(2))) ? 46 : (-46))))), N((float)((((num(i_633) < (float)(2))) ? (-90) : 90))), (float)(88), (float)((((num(i_633) < (float)(2))) ? 19 : 10)), LIGHT_454, N((float)(0)), N(((eq(idx(E[3].o->v[0], i_633), v_632)) ? (float)(1) : num(E[4]))), B(false));
return UNDEF;
}
static V w104(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b104(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, clock-faces.js:83 */
static V b103(V *E, V g_626, V s_627) {
V now_628 = js_call(E[0].o->v[0], 0, nullptr); (void)now_628;
bool half_629 = (num(E[1].o->v[0]) < 0.5f); (void)half_629;
(void)({ auto a_750 = g_626; auto a_751 = js_mcall(E[2], W[335], M_none, 0, nullptr); auto a_752 = js_mcall(E[2], W[336], M_none, 0, nullptr); auto a_753 = num(s_627); auto a_754 = N((float)(148)); b89(a_750, a_751, a_752, a_753, a_754); });
float wide_630 = (((num(E[1].o->v[0]) < (float)(1))) ? fabsf(cosf((b77(E[1].o->v[0]) * 3.14159265f))) : (float)(1)); (void)wide_630;
V one_631 = ({ auto t_755 = ({ auto t_756 = get(E[2], W[193], &C[412]); tru(t_756) ? B(eq(idx(now_628, 0), N((float)(0)))) : t_756; }); tru(t_755) ? B((!(half_629) || (eq(idx(E[3].o->v[0], 0), N((float)(0)))))) : t_755; }); (void)one_631;
(void)js_mcall(now_628, W[255], M_forEach, 1, Vs({ js_fn(w104, Vs({ one_631, g_626, val(half_629), O(E[3].o), val(wide_630) }), 5) }));
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[290], M_none, 5, Vs({ g_626, N((float)(40)), N(23.5f), N(0.3f), N((-0.2f)) })); } else { (void)b83(g_626, N((float)((-16))), N((float)(0)), N((float)(8)), LIGHT_454);
(void)b83(g_626, N((float)(16)), N((float)(0)), N((float)(8)), LIGHT_454); }
return UNDEF;
}
static V w103(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b103(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* column, clock-faces.js:88 */
static V b105(V *E, float i_634, V target_635) {
V t_757 = E[0].o->v[0]; V T_636 = get(t_757, W[340], &C[413]); (void)T_636; V fly_637 = get(t_757, W[341], &C[414]); (void)fly_637;
V q_638 = idx(E[1].o->v[0], i_634); (void)q_638;
V n_639 = val(floorf(((num(E[2].o->v[0]) / num(T_636)) - num(idx(get(E[0].o->v[0], W[106], &C[415]), i_634))))); (void)n_639;
float u_640 = (((num(E[2].o->v[0]) / num(T_636)) - num(idx(get(E[0].o->v[0], W[106], &C[416]), i_634))) - num(n_639)); (void)u_640;
V y_641 = idx(get(E[0].o->v[0], W[342], &C[417]), i_634); (void)y_641;
float r_642 = (float)(0); (void)r_642;
float sx_643 = (float)(1); (void)sx_643;
if (((eq(n_639, js_add(E[3].o->v[0], (float)(1)))) && (((u_640 + (float)(1)) < num(js_add((float)(1), fly_637)))))) { n_639 = E[3].o->v[0];
u_640 += (float)(1); }
bool up_644 = eq(n_639, E[3].o->v[0]); (void)up_644;
float k_645 = (u_640 / num(((up_644) ? js_add((float)(1), fly_637) : fly_637))); (void)k_645;
bool air_646 = (((k_645 < (float)(1))) && ((num(n_639) >= (float)(0)))); (void)air_646;
if (((num(n_639) > num(get(q_638, W[343], &C[418]))))) { set(q_638, W[343], n_639, &C[419]);
set(q_638, W[345], get(q_638, W[344], &C[420]), &C[421]);
if (!((num(n_639) < num(E[3].o->v[0])))) { set(q_638, W[344], target_635, &C[422]); } }
V v_647 = get(q_638, W[344], &C[423]); (void)v_647;
if ((air_646)) { float p_648 = ((up_644) ? (((k_645 < 0.21f)) ? (k_645 / 0.42f) : (((k_645 > 0.79f)) ? (0.5f + ((k_645 - 0.79f) / 0.42f)) : 0.5f)) : k_645); (void)p_648;
float over_649 = ((up_644) ? b75(N(((((num(E[2].o->v[0]) / num(T_636)) - num(E[3].o->v[0])) - 1.12f) / 0.24f))) : b75(N(((k_645 - 0.36f) / 0.28f)))); (void)over_649;
y_641 = val((num(y_641) - (((num(get(E[0].o->v[0], W[216], &C[424])) * (float)(4)) * p_648) * ((float)(1) - p_648))));
r_642 = ((((float)((tru(fmodf(i_634, (float)(2))) ? 1 : (-1))) * 0.16f) * sinf((k_645 * TAU_457))) * ((up_644) ? 0.5f : (float)(1)));
if (((up_644) && ((p_648 == 0.5f)))) { y_641 = js_add(y_641, ((float)(3) * sinf(((num(E[2].o->v[0]) * (float)(9)) + i_634)))); }
if ((!eq(get(q_638, W[344], &C[425]), get(q_638, W[345], &C[426])))) { sx_643 = fabsf(cosf((over_649 * 3.14159265f)));
if (((over_649 < 0.5f))) { v_647 = get(q_638, W[345], &C[427]); } } } else { if (((num(n_639) >= (float)(0)))) { y_641 = js_add(y_641, ((float)(9) * sinf(((3.14159265f * (u_640 - num(fly_637))) / ((float)(1) - num(fly_637)))))); } }
return js_objlit(KT[60], Vs({ idx(get(E[0].o->v[0], W[346], &C[428]), i_634), y_641, N(r_642), N(sx_643), v_647, B(air_646), N(((air_646) ? ((float)(1) - (fabsf((num(y_641) - (num(idx(get(E[0].o->v[0], W[342], &C[429]), i_634)) - num(get(E[0].o->v[0], W[216], &C[430]))))) / num(get(E[0].o->v[0], W[216], &C[431])))) : (float)(0))) }), 7);
return UNDEF;
}
static V w105(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b105(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:98 */
static V b107(V *E, V v_663, V i_664) {
return js_call(E[0].o->v[0], 2, Vs({ i_664, v_663 }));
}
static V w107(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b107(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* Y, clock-faces.js:100 */
static V b109(V *E, V i_677) {
return (tru(get(idx(E[0], i_677), W[348], &C[438])) ? idx(get(E[1].o->v[0], W[342], &C[439]), i_677) : get(idx(E[0], i_677), W[89], &C[440]));
}
static V w109(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b109(E, (n > 0 ? A[0] : UNDEF))); }
/* way, clock-faces.js:100 */
static V b110(V *E, V i_678, V j_679, V k_680) {
return js_arr(Vs({ N(b76(num(get(idx(E[0], i_678), W[219], &C[441])), num(get(idx(E[0], j_679), W[219], &C[442])), b77(k_680))), N((({ auto a_771 = num(js_call(E[1], 1, Vs({ i_678 }))); auto a_772 = num(js_call(E[1], 1, Vs({ j_679 }))); auto a_773 = b77(k_680); b76(a_771, a_772, a_773); }) + ((float)(10) * sinf((3.14159265f * num(k_680)))))) }), 2);
}
static V w110(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b110(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, clock-faces.js:99 */
static V b108(V *E, V e_667) {
int a_668 = (((num(e_667) < (float)(0))) ? 0 : 3); (void)a_668;
int b_669 = (((num(e_667) < (float)(0))) ? 1 : 2); (void)b_669;
float n_670 = floorf(((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[106], &C[436]), a_668)))); (void)n_670;
float u_671 = (((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[106], &C[437]), a_668))) - n_670); (void)u_671;
V Y_672 = js_fn(w109, Vs({ E[3], O(E[2].o) }), 2); (void)Y_672;
V way_673 = js_fn(w110, Vs({ E[3], Y_672 }), 2); (void)way_673;
V p_674 = (((u_671 < (0.5f - num(E[4])))) ? js_call(way_673, 3, Vs({ N((float)(a_668)), N((float)(b_669)), N((u_671 / (0.5f - num(E[4])))) })) : (((u_671 < 0.5f)) ? js_arr(Vs({ get(idx(E[3], b_669), W[219], &C[443]), js_call(Y_672, 1, Vs({ N((float)(b_669)) })) }), 2) : (((u_671 < num(E[5]))) ? js_call(way_673, 3, Vs({ N((float)(b_669)), N((float)(a_668)), N(((u_671 - 0.5f) / (num(E[5]) - 0.5f))) })) : js_arr(Vs({ get(idx(E[3], a_668), W[219], &C[444]), js_call(Y_672, 1, Vs({ N((float)(a_668)) })) }), 2)))); (void)p_674;
float free_675 = ((num(E[0].o->v[0]) / num(E[1])) - num(js_add(js_add(E[6].o->v[0], idx(get(E[2].o->v[0], W[106], &C[445]), a_668)), 0.5f))); (void)free_675;
float k_676 = (((num(E[6].o->v[0]) >= (float)(0))) ? b77(N(mn(b75(N((free_675 / 0.22f))), b75(N(((num(js_add(E[5], 0.5f)) - free_675) / 0.2f)))))) : (float)(0)); (void)k_676;
if (((num(e_667) < (float)(0)))) { bset(E[7].o, val(k_676)); }
return js_objlit(KT[61], Vs({ N(b76(num(idx(p_674, 0)), (num(e_667) * (float)(132)), k_676)), N(b76(num(js_add(idx(p_674, 1), (float)(51))), (float)(62), k_676)), N(((k_676 * num(e_667)) * (0.3f + (0.16f * sinf((num(E[0].o->v[0]) * (float)(14))))))), e_667, N((float)(27)), N((float)(0)), N((float)(0)) }), 7);
return UNDEF;
}
static V w108(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b108(E, (n > 0 ? A[0] : UNDEF))); }
/* juggles, clock-faces.js:97 */
static V b106(V *E, V g_650, V s_651) {
V t_760 = E[0].o->v[0]; V T_652 = get(t_760, W[340], &C[432]); (void)T_652; V fly_653 = get(t_760, W[341], &C[433]); (void)fly_653;
V now_654 = js_call(E[1].o->v[0], 0, nullptr); (void)now_654;
V D_655 = js_mcall(now_654, W[297], M_map, 1, Vs({ js_fn(w107, Vs({ O(E[2].o) }), 1) })); (void)D_655;
float hold_656 = ((float)(1) - num(fly_653)); (void)hold_656;
(void)({ auto a_763 = g_650; auto a_764 = js_mcall(E[3], W[335], M_none, 0, nullptr); auto a_765 = js_mcall(E[3], W[336], M_none, 0, nullptr); auto a_766 = num(s_651); auto a_767 = N((float)(148)); b89(a_763, a_764, a_765, a_766, a_767); });
float lx_657 = (float)(0); (void)lx_657;
float ly_658 = (float)(0); (void)ly_658;
float sum_659 = (float)(0); (void)sum_659;
Obj *wide_660 = box(val(0));
{ V l_768 = D_655; if (l_768.t != T_OBJ || l_768.o->kind != K_ARR) js_bad("for of"); else for (int i_769 = 0; i_769 < l_768.o->n; i_769++) { V d_665 = l_768.o->v[i_769]; (void)d_665; { float w_666 = powr(mx(0.05f, num(get(d_665, W[315], &C[434]))), (float)(3)); (void)w_666;
lx_657 += (num(get(d_665, W[219], &C[435])) * w_666);
ly_658 += w_666;
sum_659 += w_666; } } }
V H_661 = js_mcall(js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2), W[297], M_map, 1, Vs({ js_fn(w108, Vs({ O(E[4].o), T_652, O(E[0].o), D_655, val(hold_656), fly_653, O(E[5].o), O(wide_660) }), 8) })); (void)H_661;
float tap_662 = fmodf(((num(E[4].o->v[0]) / num(T_652)) * (float)(4)), (float)(1)); (void)tap_662;
(void)js_mcall(E[6].o->v[0], W[337], M_none, 5, Vs({ g_650, N((float)(0)), N((float)(92)), N(0.47f), js_objlit(KT[62], Vs({ N((mx((float)((-1)), mn((float)(1), ((lx_657 / sum_659) / (float)(85)))) * 0.75f)), N(((-0.85f) + (0.1f * num(wide_660->v[0])))), N(((0.045f * sinf((((num(E[4].o->v[0]) / num(T_652)) * TAU_457) * (float)(2)))) * ((float)(1) - num(wide_660->v[0])))), N((((float)(5) * expf(((-tap_662) * (float)(5)))) * ((float)(1) - num(wide_660->v[0])))), N(b76(0.35f, 0.95f, num(wide_660->v[0]))), N(b76(0.35f, 0.95f, num(wide_660->v[0]))), N(b76(0.85f, 0.75f, num(wide_660->v[0]))), N(b76(0.75f, 0.6f, num(wide_660->v[0]))), N((0.5f * num(wide_660->v[0]))) }), 9) }));
{ int i_681 = 0; (void)i_681; for (; ((i_681 < 2)); i_681++) { (void)b83(g_650, N((float)(0)), N(((float)(((-92) + (i_681 * 30))) - ((float)(5) * fabsf(sinf((((num(E[4].o->v[0]) / num(T_652)) + ((float)(i_681) * 0.25f)) * TAU_457)))))), N(6.5f), LIGHT_454); } }
{ V l_774 = H_661; if (l_774.t != T_OBJ || l_774.o->kind != K_ARR) js_bad("for of"); else for (int i_775 = 0; i_775 < l_774.o->n; i_775++) { V q_682 = l_774.o->v[i_775]; (void)q_682; { (void)js_call(E[7].o->v[0], 4, Vs({ g_650, q_682, LIGHT_454, DARK_453 })); } } }
{ V l_777 = D_655; if (l_777.t != T_OBJ || l_777.o->kind != K_ARR) js_bad("for of"); else for (int i_778 = 0; i_778 < l_777.o->n; i_778++) { V d_683 = l_777.o->v[i_778]; (void)d_683; { (void)b80(g_650, get(d_683, W[344], &C[446]), get(d_683, W[219], &C[447]), get(d_683, W[89], &C[448]), (float)(66), (float)(13), LIGHT_454, get(d_683, W[87], &C[449]), get(d_683, W[347], &C[450]), B(true)); } } }
return UNDEF;
}
static V w106(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b106(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hand, clock-faces.js:56 */
static V b92(V g_586, V H_587, V ink_588, V back_589) {
return js_mcall(get(js_global("window"), W[327], &C[452]), W[303], M_none, 4, Vs({ g_586, H_587, ink_588, back_589 }));
}
static V w92(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b92((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* shown, clock-faces.js:57 */
static float b93(V *E, float q_590) {
return (tru(get(E[0], W[193], &C[453])) ? ({ auto t_782 = fmodf(q_590, (float)(12)); tru(t_782) ? t_782 : (float)(12); }) : q_590);
}
static V w93(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b93(E, (n > 0 ? num(A[0]) : NAN))); }
/* four, clock-faces.js:57 */
static V b94(V *E) {
V H_591 = js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })); (void)H_591;
return js_arr(Vs({ N(floorf((num(H_591) / (float)(10)))), N(fmodf(num(H_591), (float)(10))), N(floorf((num(E[2].o->v[0]) / (float)(10)))), N(fmodf(num(E[2].o->v[0]), (float)(10))) }), 4);
return UNDEF;
}
static V w94(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b94(E)); }
/* a function, clock-faces.js:57 */
static V b95(V v_592) {
return js_objlit(KT[64], Vs({ N((float)((-1))), v_592, v_592 }), 3);
}
static V w95(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b95((n > 0 ? A[0] : UNDEF))); }
/* dial, clock-faces.js:58 */
static V b96(V *E) {
float M_593 = ((num(E[0].o->v[0]) - (float)(1)) + b77(E[1].o->v[0])); (void)M_593;
return js_objlit(KT[65], Vs({ N(((M_593 / (float)(60)) * TAU_457)), N((((fmodf(num(E[2].o->v[0]), (float)(12)) + (M_593 / (float)(60))) / (float)(12)) * TAU_457)) }), 2);
return UNDEF;
}
static V w96(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b96(E)); }
/* a function, clock-faces.js:108 */
static V b111(V *E, V dt_684) {
bset(E[0].o, js_add(E[0].o->v[0], dt_684));
bset(E[1].o, val(mn((float)(1), num(js_add(E[1].o->v[0], (num(dt_684) * (float)(2)))))));
V s_685 = js_mcall(E[2], W[353], M_none, 0, nullptr); (void)s_685;
if ((!eq(s_685, E[3].o->v[0]))) { bset(E[3].o, s_685);
bset(E[4].o, val(0)); } else { bset(E[4].o, val(mn(0.999f, num(js_add(E[4].o->v[0], dt_684))))); }
V H_686 = js_mcall(E[2], W[351], M_none, 0, nullptr); (void)H_686;
V M_687 = js_mcall(E[2], W[352], M_none, 0, nullptr); (void)M_687;
if (((!eq(H_686, E[5].o->v[0])) || (!eq(M_687, E[6].o->v[0])))) { bset(E[7].o, js_call(E[8].o->v[0], 0, nullptr));
bset(E[5].o, H_686);
bset(E[6].o, M_687);
bset(E[1].o, val(0));
if ((!tru(M_687) && (eq(get(E[2], W[246], &C[454]), N((float)(4)))))) { bset(E[9].o, val((floorf((num(E[0].o->v[0]) / num(get(E[10].o->v[0], W[340], &C[455])))) + (float)(1)))); } }
return UNDEF;
}
static V w111(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b111(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:112 */
static V b112(V *E, V g_688) {
V s_689 = js_add(E[0].o->v[0], E[1].o->v[0]); (void)s_689;
V f_690 = get(E[2], W[246], &C[456]); (void)f_690;
if ((eq(f_690, N((float)(0))))) { (void)js_call(E[3].o->v[0], 2, Vs({ g_688, s_689 })); } else { if ((eq(f_690, N((float)(1))))) { (void)js_call(E[4].o->v[0], 2, Vs({ g_688, s_689 })); } else { if ((eq(f_690, N((float)(2))))) { (void)js_call(E[5].o->v[0], 2, Vs({ g_688, s_689 })); } else { if (((eq(f_690, N((float)(3)))) || !tru(E[6].o->v[0]))) { (void)js_call(E[7].o->v[0], 2, Vs({ g_688, s_689 })); } else { (void)js_call(E[8].o->v[0], 2, Vs({ g_688, s_689 })); } } } }
return UNDEF;
}
static V w112(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b112(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:55 */
static V b91(V opt_563) {
Obj *who_564 = box(UNDEF); Obj *hand_565 = box(UNDEF); Obj *h_566 = box(UNDEF); Obj *m_567 = box(UNDEF); Obj *turn_570 = box(UNDEF); Obj *old_571 = box(UNDEF); Obj *t_572 = box(UNDEF); Obj *hour_573 = box(UNDEF); Obj *J_574 = box(UNDEF); Obj *shown_575 = box(UNDEF); Obj *four_576 = box(UNDEF); Obj *col_577 = box(UNDEF); Obj *dial_578 = box(UNDEF); Obj *arm_579 = box(UNDEF); Obj *hands_580 = box(UNDEF); Obj *bars_581 = box(UNDEF); Obj *rolling_582 = box(UNDEF); Obj *big_583 = box(UNDEF); Obj *column_584 = box(UNDEF); Obj *juggles_585 = box(UNDEF); bset(arm_579, js_fn(w97, Vs({ O(hand_565) }), 1)); bset(hands_580, js_fn(w99, Vs({ O(dial_578), opt_563, O(who_564), O(arm_579) }), 4)); bset(bars_581, js_fn(w100, Vs({ O(dial_578), opt_563, O(who_564) }), 3)); bset(rolling_582, js_fn(w101, Vs({ O(dial_578), opt_563, O(shown_575), O(h_566), O(m_567), O(who_564) }), 6)); bset(big_583, js_fn(w103, Vs({ O(four_576), O(turn_570), opt_563, O(old_571), O(who_564) }), 5)); bset(column_584, js_fn(w105, Vs({ O(J_574), O(col_577), O(t_572), O(hour_573) }), 4)); bset(juggles_585, js_fn(w106, Vs({ O(J_574), O(four_576), O(column_584), opt_563, O(t_572), O(hour_573), O(who_564), O(hand_565) }), 8)); V t_780 = opt_563; bset(who_564, get(t_780, W[42], &C[451]));
bset(hand_565, js_fn(w92, nullptr, 0));
bset(h_566, js_mcall(opt_563, W[351], M_none, 0, nullptr));
bset(m_567, js_mcall(opt_563, W[352], M_none, 0, nullptr));
Obj *whole_568 = box(js_mcall(opt_563, W[353], M_none, 0, nullptr));
Obj *frac_569 = box(val(0));
bset(turn_570, val(1));
bset(old_571, js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 4));
bset(t_572, val(0));
bset(hour_573, val((-9)));
bset(J_574, js_objlit(KT[63], Vs({ N(1.25f), N(0.74f), js_arr(Vs({ N((float)((-113))), N((float)((-41))), N((float)(41)), N((float)(113)) }), 4), js_arr(Vs({ N((float)(0)), N((float)((-45))), N((float)((-45))), N((float)(0)) }), 4), N((float)(74)), js_arr(Vs({ N((float)(0)), N(0.5f), N(0.75f), N(0.25f) }), 4) }), 6));
bset(shown_575, js_fn(w93, Vs({ opt_563 }), 1));
bset(four_576, js_fn(w94, Vs({ O(shown_575), O(h_566), O(m_567) }), 3));
bset(col_577, js_mcall(js_call(four_576->v[0], 0, nullptr), W[297], M_map, 1, Vs({ js_fn(w95, nullptr, 0) })));
bset(dial_578, js_fn(w96, Vs({ O(m_567), O(turn_570), O(h_566) }), 3));







return js_objlit(KT[66], Vs({ js_fn(w111, Vs({ O(t_572), O(turn_570), opt_563, O(whole_568), O(frac_569), O(h_566), O(m_567), O(old_571), O(four_576), O(hour_573), O(J_574) }), 11), js_fn(w112, Vs({ O(whole_568), O(frac_569), opt_563, O(hands_580), O(bars_581), O(rolling_582), O(who_564), O(big_583), O(juggles_585) }), 9) }), 2);
return UNDEF;
}
static V w91(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b91((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part53(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(4)), N((float)(16)) }), 2), js_arr(Vs({ N((float)(9)), N((float)(5)), N((float)(18)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(38)), N((float)(45)), N((float)(47)), N((float)(26)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(47)), N((float)(59)), N((float)(57)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(89)), N((float)(46)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(81)) }), 6) }), 7); }
static __attribute__((noinline)) V part54(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(54)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(11)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(7)), N((float)(45)) }), 2), js_arr(Vs({ N((float)(14)), N((float)(38)), N((float)(22)), N((float)(35)), N((float)(31)), N((float)(35)) }), 6), js_arr(Vs({ N((float)(48)), N((float)(35)), N((float)(60)), N((float)(48)), N((float)(60)), N((float)(67)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(87)), N((float)(47)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(82)) }), 6) }), 7); }
static __attribute__((noinline)) V part55(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(46)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(17)), N((float)(1)), N((float)(41)), N((float)(1)), N((float)(68)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(87)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(87)), N((float)(59)), N((float)(69)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(51)), N((float)(47)), N((float)(39)), N((float)(31)), N((float)(39)) }), 6), js_arr(Vs({ N((float)(18)), N((float)(39)), N((float)(6)), N((float)(47)), N((float)(2)), N((float)(61)) }), 6) }), 6); }
static __attribute__((noinline)) V part56(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(47)) }), 2), js_arr(Vs({ N((float)(15)), N((float)(47)), N((float)(5)), N((float)(37)), N((float)(5)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(5)), N((float)(10)), N((float)(15)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(37)), N((float)(45)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(47)), N((float)(1)), N((float)(57)), N((float)(1)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(89)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(89)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(57)), N((float)(47)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(nullptr, 0) }), 10); }
static __attribute__((noinline)) V part57(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(14)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(38)), N((float)(83)), N((float)(59)), N((float)(59)), N((float)(59)), N((float)(32)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(13)), N((float)(47)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(0)), N((float)(1)), N((float)(13)), N((float)(1)), N((float)(31)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(49)), N((float)(13)), N((float)(61)), N((float)(29)), N((float)(61)) }), 6), js_arr(Vs({ N((float)(42)), N((float)(61)), N((float)(54)), N((float)(53)), N((float)(58)), N((float)(39)) }), 6) }), 6); }
static __attribute__((noinline)) V part58(void) { return js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(52)), N((float)(0)), N((float)(60)), N((float)(22)), N((float)(60)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(78)), N((float)(52)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(8)), N((float)(100)), N((float)(0)), N((float)(78)), N((float)(0)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(0)), N((float)(22)), N((float)(8)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(nullptr, 0) }), 6), js_arr(Vs({ js_arr(Vs({ N((float)(13)), N((float)(19)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(100)) }), 2) }), 3), js_arr(Vs({ js_arr(Vs({ N((float)(3)), N((float)(26)) }), 2), js_arr(Vs({ N((float)(5)), N((float)(9)), N((float)(16)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(46)), N((float)(0)), N((float)(57)), N((float)(11)), N((float)(57)), N((float)(27)) }), 6), js_arr(Vs({ N((float)(57)), N((float)(41)), N((float)(48)), N((float)(52)), N((float)(34)), N((float)(66)) }), 6), js_arr(Vs({ N((float)(2)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(60)), N((float)(100)) }), 2) }), 6), part53(), js_arr(Vs({ js_arr(Vs({ N((float)(44)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(44)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(70)) }), 2), js_arr(Vs({ N((float)(62)), N((float)(70)) }), 2) }), 4), part54(), part55(), js_arr(Vs({ js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(59)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(100)) }), 2) }), 3), part56(), part57() }), 10); }
/* the script clock-faces.js */
static void s113(void) {
digit_464 = js_fn(w80, nullptr, 0); number_465 = js_fn(w82, nullptr, 0); seconds_473 = js_fn(w89, nullptr, 0); 
DARK_453 = S(W[331]);
LIGHT_454 = S(W[332]);
HALF_455 = S(W[333]);
PT_456 = get(get(js_global("window"), W[252], &C[379]), W[249], &C[380]);
TAU_457 = ((float)(2) * 3.14159265f);
cl_458 = js_fn(w75, nullptr, 0);
mix_459 = js_fn(w76, nullptr, 0);
ease_460 = js_fn(w77, nullptr, 0);
px_461 = js_fn(w78, nullptr, 0);
py_462 = js_fn(w79, nullptr, 0);
DIGITS_463 = part58();
set(js_global("window"), W[334], DIGITS_463, &C[381]);


disc_466 = js_fn(w83, nullptr, 0);
bar_467 = js_fn(w84, nullptr, 0);
ring_468 = js_fn(w85, nullptr, 0);
part_469 = js_fn(w86, nullptr, 0);
set(js_global("window"), W[273], js_fn(w87, nullptr, 0), &C[391]);
EDGE_470 = 172.5f;
BALL_471 = 5.5f;
ball_472 = js_fn(w88, nullptr, 0);

set(js_global("window"), W[355], js_fn(w91, nullptr, 0), &C[457]);

}
/* copy, avatar-parts.js:52 */
static V b127(V a_825) {
return js_copy(a_825);
}
static V w127(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b127((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:42 */
static bool b117(V *E, V p_811) {
return (eq(get(p_811, W[360], &C[462]), E[0]));
}
static V w117(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b117(E, (n > 0 ? A[0] : UNDEF))); }
/* part, avatar-parts.js:42 */
static V b116(V id_810) {
return js_mcall(PARTS_788, W[359], M_find, 1, Vs({ js_fn(w117, Vs({ id_810 }), 1) }));
}
static V w116(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b116((n > 0 ? A[0] : UNDEF))); }
/* of, avatar-parts.js:42 */
static V b118(V id_812, V name_813) {
return js_mcall(get(b116(id_812), W[361], &C[463]), W[362], M_indexOf, 1, Vs({ name_813 }));
}
static V w118(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b118((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:43 */
static bool b120(V a_815) {
return (((!eq(a_815, STYLE_785)) && (!eq(a_815, COLOR_786))) && (!eq(a_815, TRIM_787)));
}
static V w120(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b120((n > 0 ? A[0] : UNDEF))); }
/* sliders, avatar-parts.js:43 */
static V b119(V p_814) {
return js_mcall(get(p_814, W[49], &C[466]), W[301], M_filter, 1, Vs({ js_fn(w120, nullptr, 0) }));
}
static V w119(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b119((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:46 */
static V b124(V a_824) {
return js_arr(Vs({ a_824, N(0.5f) }), 2);
}
static V w124(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b124((n > 0 ? A[0] : UNDEF))); }
/* set, avatar-parts.js:46 */
static V b123(V id_820, V style_821, V c_822, V more_823) {
return ({ V t_889 = js_objlit(nullptr, nullptr, 0); js_put(t_889, W[356], N(mx((float)(0), num(b118(id_820, style_821))))); js_assign(t_889, (tru(get(b116(id_820), W[363], &C[464])) ? js_objlit(KT[67], Vs({ N(mx((float)(0), num(c_822))) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_889, (tru(js_mcall(get(b116(id_820), W[49], &C[465]), W[296], M_includes, 1, Vs({ TRIM_787 }))) ? js_objlit(KT[68], Vs({ N((float)(0)) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_889, js_fromEntries(js_mcall(b119(b116(id_820)), W[297], M_map, 1, Vs({ js_fn(w124, nullptr, 0) })))); js_assign(t_889, more_823); t_889; });
}
static V w123(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b123((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* col, avatar-parts.js:46 */
static V b122(V pal_818, V hex_819) {
return js_mcall(idx(COLORS_783, pal_818), W[362], M_indexOf, 1, Vs({ hex_819 }));
}
static V w122(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b122((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* MAN, avatar-parts.js:47 */
static V b125() {
return js_objlit(KT[69], Vs({ b123(S(W[358]), S(W[364]), N((float)(2)), UNDEF), b123(S(W[246]), S(W[365]), UNDEF, UNDEF), b123(S(W[174]), S(W[366]), N((float)(0)), UNDEF), b123(S(W[275]), S(W[367]), N((float)(0)), UNDEF), b123(S(W[368]), S(W[369]), N((float)(0)), UNDEF), b123(S(W[95]), S(W[370]), UNDEF, UNDEF), b123(S(W[94]), S(W[371]), N((float)(0)), UNDEF), b123(S(W[372]), S(W[373]), N((float)(0)), UNDEF), b123(S(W[175]), S(W[365]), UNDEF, UNDEF), b123(S(W[374]), S(W[373]), N((float)(0)), UNDEF), b123(S(W[375]), S(W[376]), b122(S(W[377]), S(W[378])), UNDEF), b123(S(W[173]), S(W[373]), b122(S(W[377]), S(W[378])), UNDEF), b123(S(W[379]), S(W[380]), b122(S(W[377]), S(W[381])), UNDEF), b123(S(W[199]), S(W[382]), N((float)(0)), UNDEF), b123(S(W[383]), S(W[384]), b122(S(W[377]), S(W[385])), UNDEF), b123(S(W[386]), S(W[387]), b122(S(W[377]), S(W[378])), UNDEF), b123(S(W[388]), S(W[373]), b122(S(W[377]), S(W[389])), UNDEF), b123(S(W[390]), S(W[373]), b122(S(W[377]), S(W[378])), UNDEF), b123(S(W[243]), S(W[391]), N((float)(0)), UNDEF) }), 19);
}
static V w125(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b125()); }
/* WOMAN, avatar-parts.js:51 */
static V b126() {
return ({ V t_888 = js_objlit(nullptr, nullptr, 0); js_assign(t_888, b125()); js_put(t_888, W[358], b123(S(W[358]), S(W[392]), N((float)(2)), UNDEF)); js_put(t_888, W[246], b123(S(W[246]), S(W[393]), UNDEF, UNDEF)); js_put(t_888, W[174], b123(S(W[174]), S(W[394]), N((float)(0)), UNDEF)); js_put(t_888, W[275], b123(S(W[275]), S(W[395]), N((float)(0)), UNDEF)); js_put(t_888, W[368], b123(S(W[368]), S(W[396]), N((float)(0)), UNDEF)); js_put(t_888, W[94], b123(S(W[94]), S(W[371]), N((float)(1)), UNDEF)); t_888; });
}
static V w126(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b126()); }
/* change, avatar-parts.js:53 */
static V b128(V av_826, V id_827, V attr_828, V v_829) {
V a_830 = b127(av_826); (void)a_830;
if ((eq(attr_828, STYLE_785))) { attr_828 = S(W[356]); }
if ((eq(attr_828, COLOR_786))) { attr_828 = S(W[357]); }
if ((eq(attr_828, TRIM_787))) { attr_828 = S(W[253]); }
if ((((eq(id_827, S(W[358]))) && (eq(attr_828, S(W[356])))) && (!eq(v_829, get(get(a_830, W[358], &C[458]), W[356], &C[459]))))) { V was_831 = (tru(get(get(a_830, W[358], &C[460]), W[356], &C[461])) ? b126() : b125()); (void)was_831;
V now_832 = (tru(v_829) ? b126() : b125()); (void)now_832;
{ V l_890 = PARTS_788; if (l_890.t != T_OBJ || l_890.o->kind != K_ARR) js_bad("for of"); else for (int i_891 = 0; i_891 < l_890.o->n; i_891++) { V p_833 = l_890.o->v[i_891]; (void)p_833; { if (((!eq(get(p_833, W[360], &C[467]), S(W[358]))) && (eq(js_json(idx(a_830, get(p_833, W[360], &C[468]))), js_json(idx(was_831, get(p_833, W[360], &C[469]))))))) { setidx(a_830, get(p_833, W[360], &C[471]), idx(now_832, get(p_833, W[360], &C[470]))); } } } } }
if (((eq(id_827, S(W[174]))) && (eq(attr_828, S(W[357]))))) { { V l_893 = js_arr(Vs({ S(W[368]), S(W[372]) }), 2); if (l_893.t != T_OBJ || l_893.o->kind != K_ARR) js_bad("for of"); else for (int i_894 = 0; i_894 < l_893.o->n; i_894++) { V k_834 = l_893.o->v[i_894]; (void)k_834; { if ((eq(get(idx(a_830, k_834), W[357], &C[472]), get(get(a_830, W[174], &C[473]), W[357], &C[474])))) { set(idx(a_830, k_834), W[357], v_829, &C[475]); } } } } }
setidx(idx(a_830, id_827), attr_828, v_829);
return a_830;
return UNDEF;
}
static V w128(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b128((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-parts.js:61 */
static float b130(V *E) {
bset(E[0].o, val((float)((int32_t)num(js_add(E[0].o->v[0], 1831565813.f)) | (int32_t)(float)(0))));
float q_837 = (float)((int32_t)(float)((int32_t)num(E[0].o->v[0]) ^ (int32_t)(float)((uint32_t)(int32_t)num(E[0].o->v[0]) >> (int32_t)(float)(15))) * (int32_t)(float)((int32_t)(float)(1) | (int32_t)num(E[0].o->v[0]))); (void)q_837;
q_837 = (float)((int32_t)(q_837 + (float)((int32_t)(float)((int32_t)q_837 ^ (int32_t)(float)((uint32_t)(int32_t)q_837 >> (int32_t)(float)(7))) * (int32_t)(float)((int32_t)(float)(61) | (int32_t)q_837))) ^ (int32_t)q_837);
return ((float)((uint32_t)(int32_t)(float)((int32_t)q_837 ^ (int32_t)(float)((uint32_t)(int32_t)q_837 >> (int32_t)(float)(14))) >> (int32_t)(float)(0)) / 4294967296.f);
return 0;
}
static V w130(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b130(E)); }
/* dice, avatar-parts.js:61 */
static V b129(float seed_835) {
return js_dice(val(seed_835));
}
static V w129(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b129((n > 0 ? num(A[0]) : NAN))); }
/* any, avatar-parts.js:63 */
static float b132(V *E, float n_847) {
return floorf((num(js_call(E[0], 0, nullptr)) * n_847));
}
static V w132(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b132(E, (n > 0 ? num(A[0]) : NAN))); }
/* near, avatar-parts.js:63 */
static float b133(V *E, float w_848) {
return mx((float)(0), mn((float)(1), (0.5f + ((num(js_add(js_call(E[0], 0, nullptr), js_call(E[0], 0, nullptr))) - (float)(1)) * w_848))));
}
static V w133(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b133(E, (n > 0 && A[0].t != T_UNDEF ? num(A[0]) : 0.3f))); }
/* one, avatar-parts.js:63 */
static V b134(V *E, V l_849) {
return idx(l_849, js_call(E[0], 1, Vs({ N(js_len(l_849)) })));
}
static V w134(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b134(E, (n > 0 ? A[0] : UNDEF))); }
/* pick, avatar-parts.js:65 */
static V b135(V *E, V id_852, V p_903) {
V names_853 = p_903; (void)names_853; set(idx(E[0], id_852), W[356], b118(id_852, js_call(E[1], 1, Vs({ names_853 }))), &C[488]);
return UNDEF;
}
static V w135(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b135(E, (n > 0 ? A[0] : UNDEF), js_arr(n > 1 ? A + 1 : nullptr, n > 1 ? n - 1 : 0))); }
/* none, avatar-parts.js:65 */
static V b136(V *E, V id_854, float chance_855) {
if (((num(js_call(E[0], 0, nullptr)) < chance_855))) { set(idx(E[1], id_854), W[356], b118(id_854, S(W[373])), &C[489]); }
return UNDEF;
}
static V w136(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b136(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* random, avatar-parts.js:62 */
static V b131(V seed_838) {
V d_839 = b129(num(seed_838)); (void)d_839;
V av_840 = js_objlit(nullptr, nullptr, 0); (void)av_840;
V any_841 = js_fn(w132, Vs({ d_839 }), 1); (void)any_841;
V near_842 = js_fn(w133, Vs({ d_839 }), 1); (void)near_842;
V one_843 = js_fn(w134, Vs({ any_841 }), 1); (void)one_843;
bool woman_844 = (num(js_call(d_839, 0, nullptr)) < 0.5f); (void)woman_844;
{ V l_897 = PARTS_788; if (l_897.t != T_OBJ || l_897.o->kind != K_ARR) js_bad("for of"); else for (int i_898 = 0; i_898 < l_897.o->n; i_898++) { V p_850 = l_897.o->v[i_898]; (void)p_850; { if ((eq(get(p_850, W[397], &C[476]), N((float)(2))))) { continue; }
setidx(av_840, get(p_850, W[360], &C[478]), js_objlit(KT[70], Vs({ js_call(any_841, 1, Vs({ N(js_len(get(p_850, W[361], &C[477]))) })) }), 1));
if (tru(get(p_850, W[363], &C[479]))) { set(idx(av_840, get(p_850, W[360], &C[481])), W[357], js_call(any_841, 1, Vs({ N(js_len(idx(COLORS_783, get(p_850, W[363], &C[480])))) })), &C[482]); }
{ V l_900 = b119(p_850); if (l_900.t != T_OBJ || l_900.o->kind != K_ARR) js_bad("for of"); else for (int i_901 = 0; i_901 < l_900.o->n; i_901++) { V a_851 = l_900.o->v[i_901]; (void)a_851; { setidx(idx(av_840, get(p_850, W[360], &C[483])), a_851, js_call(near_842, 1, Vs({ N(0.45f) }))); } } }
if (tru(js_mcall(get(p_850, W[49], &C[484]), W[296], M_includes, 1, Vs({ TRIM_787 })))) { set(idx(av_840, get(p_850, W[360], &C[486])), W[253], (((num(js_call(d_839, 0, nullptr)) < 0.55f)) ? N((float)(0)) : js_add((float)(1), js_call(any_841, 1, Vs({ N(js_len(get(COLORS_783, W[377], &C[485]))) })))), &C[487]); } } } }
V pick_845 = js_fn(w135, Vs({ av_840, one_843 }), 2); (void)pick_845;
V none_846 = js_fn(w136, Vs({ d_839, av_840 }), 2); (void)none_846;
set(get(av_840, W[358], &C[490]), W[356], val(((woman_844) ? 1 : 0)), &C[491]);
set(get(av_840, W[358], &C[492]), W[27], js_call(near_842, 1, Vs({ N(0.5f) })), &C[493]);
set(get(av_840, W[358], &C[494]), W[357], (((num(js_call(d_839, 0, nullptr)) < 0.93f)) ? js_call(any_841, 1, Vs({ N((float)(9)) })) : js_add((float)(9), js_call(any_841, 1, Vs({ N((float)(6)) })))), &C[495]);
if (((num(js_call(d_839, 0, nullptr)) < 0.8f))) { if ((woman_844)) { (void)js_call(pick_845, 18, Vs({ S(W[174]), S(W[398]), S(W[399]), S(W[400]), S(W[394]), S(W[401]), S(W[402]), S(W[403]), S(W[404]), S(W[405]), S(W[406]), S(W[407]), S(W[408]), S(W[409]), S(W[410]), S(W[411]), S(W[412]), S(W[413]) })); } else { (void)js_call(pick_845, 18, Vs({ S(W[174]), S(W[366]), S(W[414]), S(W[415]), S(W[407]), S(W[416]), S(W[417]), S(W[405]), S(W[406]), S(W[418]), S(W[419]), S(W[408]), S(W[420]), S(W[421]), S(W[422]), S(W[423]), S(W[409]), S(W[413]) })); } }
set(get(av_840, W[174], &C[496]), W[357], (((num(js_call(d_839, 0, nullptr)) < 0.8f)) ? js_call(any_841, 1, Vs({ N((float)(12)) })) : js_add((float)(12), js_call(any_841, 1, Vs({ N((float)(5)) })))), &C[497]);
set(get(av_840, W[368], &C[502]), W[357], ({ auto t_904 = get(get(av_840, W[174], &C[498]), W[357], &C[499]); set(get(av_840, W[372], &C[500]), W[357], t_904, &C[501]); t_904; }), &C[503]);
(void)js_call(none_846, 2, Vs({ S(W[368]), N(0.02f) }));
if (((eq(get(get(av_840, W[368], &C[504]), W[356], &C[505]), b118(S(W[368]), S(W[373])))) && ((num(js_call(d_839, 0, nullptr)) < 0.8f)))) { (void)js_call(pick_845, 3, Vs({ S(W[368]), S(W[369]), S(W[424]) })); }
(void)js_call(none_846, 2, Vs({ S(W[372]), N(((woman_844) ? (float)(1) : 0.55f)) }));
if (!(woman_844)) { (void)js_call(pick_845, 4, Vs({ S(W[175]), S(W[365]), S(W[365]), S(W[425]) })); }
if (((eq(get(get(av_840, W[175], &C[506]), W[356], &C[507]), N((float)(1)))) && ((num(js_call(d_839, 0, nullptr)) < 0.7f)))) { set(get(av_840, W[175], &C[508]), W[356], val(0), &C[509]); }
if (((woman_844) && ((num(js_call(d_839, 0, nullptr)) < 0.6f)))) { (void)js_call(pick_845, 5, Vs({ S(W[275]), S(W[395]), S(W[426]), S(W[427]), S(W[428]) })); }
set(get(av_840, W[94], &C[510]), W[357], ((woman_844) ? js_call(any_841, 1, Vs({ N((float)(6)) })) : (((num(js_call(d_839, 0, nullptr)) < 0.85f)) ? N((float)(0)) : js_call(any_841, 1, Vs({ N((float)(4)) })))), &C[511]);
if (((num(js_call(d_839, 0, nullptr)) < 0.6f))) { (void)js_call(pick_845, 5, Vs({ S(W[94]), S(W[371]), S(W[429]), S(W[430]), S(W[431]) })); }
(void)js_call(none_846, 2, Vs({ S(W[95]), N(0.5f) }));
if ((eq(get(get(av_840, W[95], &C[512]), W[356], &C[513]), b118(S(W[95]), S(W[373]))))) { (void)js_call(pick_845, 4, Vs({ S(W[95]), S(W[370]), S(W[432]), S(W[433]) })); }
(void)js_call(none_846, 2, Vs({ S(W[374]), N(0.7f) }));
(void)js_call(none_846, 2, Vs({ S(W[388]), N(0.68f) }));
(void)js_call(none_846, 2, Vs({ S(W[390]), N(0.78f) }));
(void)js_call(none_846, 2, Vs({ S(W[375]), N(0.5f) }));
(void)js_call(none_846, 2, Vs({ S(W[173]), N(0.55f) }));
(void)js_call(none_846, 2, Vs({ S(W[199]), N(0.55f) }));
if (!(woman_844)) { if ((eq(get(get(av_840, W[379], &C[514]), W[356], &C[515]), b118(S(W[379]), S(W[434]))))) { (void)js_call(pick_845, 3, Vs({ S(W[379]), S(W[380]), S(W[435]) })); }
if ((js_retest("kirt|Tutu", idx(get(b116(S(W[383])), W[361], &C[516]), get(get(av_840, W[383], &C[517]), W[356], &C[518]))))) { (void)js_call(pick_845, 3, Vs({ S(W[383]), S(W[384]), S(W[436]) })); }
if ((eq(get(get(av_840, W[386], &C[519]), W[356], &C[520]), b118(S(W[386]), S(W[437]))))) { (void)js_call(pick_845, 3, Vs({ S(W[386]), S(W[387]), S(W[438]) })); } }
set(av_840, W[243], js_objlit(KT[71], Vs({ (((num(js_call(d_839, 0, nullptr)) < 0.5f)) ? b118(S(W[243]), js_call(one_843, 1, Vs({ js_arr(Vs({ S(W[391]), S(W[439]) }), 2) }))) : js_call(any_841, 1, Vs({ N(js_len(get(b116(S(W[243])), W[361], &C[521]))) }))), (((num(js_call(d_839, 0, nullptr)) < 0.8f)) ? N((float)(0)) : js_add((float)(1), js_call(any_841, 1, Vs({ N(js_len(get(COLORS_783, W[377], &C[522]))) })))), js_call(near_842, 1, Vs({ N(0.45f) })) }), 3), &C[523]);
if ((eq(get(get(av_840, W[383], &C[524]), W[357], &C[525]), get(get(av_840, W[379], &C[526]), W[357], &C[527])))) { set(get(av_840, W[383], &C[531]), W[357], val(fmodf(num(js_add(get(get(av_840, W[379], &C[528]), W[357], &C[529]), (float)(3))), js_len(get(COLORS_783, W[377], &C[530])))), &C[532]); }
return av_840;
return UNDEF;
}
static V w131(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b131((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b139(V *E, V a_858) {
return js_arr(Vs({ get(E[0], W[360], &C[536]), a_858 }), 2);
}
static V w139(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b139(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b138(V p_857) {
return ({ V t_906 = js_arr(nullptr, 0); js_push(t_906, js_arr(Vs({ get(p_857, W[360], &C[533]), S(W[356]) }), 2)); js_push_all(t_906, (tru(get(p_857, W[363], &C[534])) ? js_arr(Vs({ js_arr(Vs({ get(p_857, W[360], &C[535]), S(W[357]) }), 2) }), 1) : js_arr(nullptr, 0))); js_push_all(t_906, js_mcall(b119(p_857), W[297], M_map, 1, Vs({ js_fn(w139, Vs({ p_857 }), 1) }))); t_906; });
}
static V w138(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b138((n > 0 ? A[0] : UNDEF))); }
/* list, avatar-parts.js:81 */
static V b137(V l_856) {
return js_mcall(l_856, W[441], M_flatMap, 1, Vs({ js_fn(w138, nullptr, 0) }));
}
static V w137(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b137((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:85 */
static bool b149(V p_872) {
return !tru(get(p_872, W[397], &C[537]));
}
static V w149(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b149((n > 0 ? A[0] : UNDEF))); }
/* isSlider, avatar-parts.js:82 */
static bool b145(V k_864) {
return ((js_len(k_864) > (float)(1)));
}
static V w145(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b145((n > 0 ? A[0] : UNDEF))); }
/* read, avatar-parts.js:84 */
static V b148(V text_868) {
V t_869 = js_mcall(S(js_tostr(({ auto t_905 = text_868; tru(t_905) ? t_905 : S(W[440]); }))), W[33], M_trim, 0, nullptr); (void)t_869;
float least_870 = ((float)(1) + js_len(b137(js_mcall(PARTS_788, W[301], M_filter, 1, Vs({ js_fn(w149, nullptr, 0) }))))); (void)least_870;
if ((((!eq(idx(t_869, 0), S(W[442]))) || ((js_len(t_869) < least_870))) || ((js_len(t_869) > (js_len(fields_805) + (float)(1)))))) { return NUL_(); }
V av_871 = b125(); (void)av_871;
{ int i_873 = 0; (void)i_873; for (; (((float)(i_873) < (js_len(t_869) - (float)(1)))); i_873++) { V t_907 = idx(fields_805, i_873); V id_874 = idx(t_907, 0); (void)id_874; V k_875 = idx(t_907, 1); (void)k_875;
V n_876 = js_mcall(ABC_803, W[362], M_indexOf, 1, Vs({ idx(t_869, (i_873 + 1)) })); (void)n_876;
V p_877 = b116(id_874); (void)p_877;
if (((((((num(n_876) < (float)(0))) || ((eq(k_875, S(W[356]))) && ((num(n_876) >= js_len(get(p_877, W[361], &C[538])))))) || ((eq(k_875, S(W[357]))) && ((num(n_876) >= js_len(idx(COLORS_783, get(p_877, W[363], &C[539]))))))) || ((eq(k_875, S(W[253]))) && ((num(n_876) > js_len(get(COLORS_783, W[377], &C[540])))))) || ((b145(k_875)) && ((num(n_876) > (float)(50)))))) { return NUL_(); }
setidx(idx(av_871, id_874), k_875, ((b145(k_875)) ? N((num(n_876) / (float)(50))) : n_876)); } }
return av_871;
return UNDEF;
}
static V w148(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b148((n > 0 ? A[0] : UNDEF))); }
/* palette, avatar-parts.js:43 */
static V b121(V p_816, V attr_817) {
return ((eq(attr_817, TRIM_787)) ? ({ V t_909 = js_arr(nullptr, 0); js_push(t_909, S(W[440])); js_push_all(t_909, get(COLORS_783, W[377], &C[543])); t_909; }) : idx(COLORS_783, get(p_816, W[363], &C[544])));
}
static V w121(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b121((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b140(V p_859) {
return !tru(get(p_859, W[397], &C[545]));
}
static V w140(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b140((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b141(V p_860) {
return (eq(get(p_860, W[397], &C[546]), N((float)(1))));
}
static V w141(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b141((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b142(V p_861) {
return js_mcall(get(p_861, W[49], &C[547]), W[296], M_includes, 1, Vs({ TRIM_787 }));
}
static V w142(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b142((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b143(V p_862) {
return js_arr(Vs({ get(p_862, W[360], &C[548]), S(W[253]) }), 2);
}
static V w143(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b143((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b144(V p_863) {
return (eq(get(p_863, W[397], &C[549]), N((float)(2))));
}
static V w144(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b144((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:83 */
static V b147(V *E, V p_911) {
V id_866 = idx(p_911, 0); (void)id_866; V k_867 = idx(p_911, 1); (void)k_867; return idx(ABC_803, mx((float)(0), mn((js_len(ABC_803) - (float)(1)), num(((b145(k_867)) ? N(rnd((num(idx(idx(E[0], id_866), k_867)) * (float)(50)))) : idx(idx(E[0], id_866), k_867))))));
}
static V w147(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b147(E, (n > 0 ? A[0] : UNDEF))); }
/* code, avatar-parts.js:83 */
static V b146(V av_865) {
return js_add(S(W[442]), js_mcall(js_mcall(fields_805, W[297], M_map, 1, Vs({ js_fn(w147, Vs({ av_865 }), 1) })), W[671], M_join, 1, Vs({ S(W[440]) })));
}
static V w146(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b146((n > 0 ? A[0] : UNDEF))); }
/* hand, avatar-parts.js:89 */
static V b150(V av_878) {
return ({ auto t_912 = ({ auto t_913 = idx(get(COLORS_783, W[243], &C[550]), get(get(av_878, W[243], &C[551]), W[357], &C[552])); tru(t_913) ? t_913 : idx(GLOVES_784, idx(get(b116(S(W[243])), W[361], &C[553]), get(get(av_878, W[243], &C[554]), W[356], &C[555]))); }); tru(t_912) ? t_912 : idx(get(COLORS_783, W[496], &C[556]), get(get(av_878, W[358], &C[557]), W[357], &C[558])); });
}
static V w150(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b150((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b151(V av_879, V id_880, V attr_881) {
return ((eq(attr_881, TRIM_787)) ? js_mcall(get(js_global("window"), W[672], &C[559]), W[673], M_none, 1, Vs({ idx(idx(COLORS_783, get(b116(id_880), W[363], &C[560])), get(idx(av_879, id_880), W[357], &C[561])) })) : ((eq(id_880, S(W[243]))) ? b150(av_879) : idx(get(COLORS_783, W[496], &C[562]), get(get(av_879, W[358], &C[563]), W[357], &C[564]))));
}
static V w151(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b151((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b152(V av_882, V id_883) {
return (tru(get(idx(av_882, id_883), W[253], &C[565])) ? idx(get(COLORS_783, W[377], &C[566]), (num(get(idx(av_882, id_883), W[253], &C[567])) - (float)(1))) : NUL_());
}
static V w152(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b152((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b153(V av_884, V id_885) {
return idx(idx(COLORS_783, get(b116(id_885), W[363], &C[568])), get(idx(av_884, id_885), W[357], &C[569]));
}
static V w153(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b153((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b154(V av_886, V id_887) {
return idx(get(b116(id_887), W[361], &C[570]), get(idx(av_886, id_887), W[356], &C[571]));
}
static V w154(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b154((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
static __attribute__((noinline)) V part59(void) { return js_objlit(KT[72], Vs({ js_arr(Vs({ S(W[443]), S(W[444]), S(W[445]), S(W[446]), S(W[447]), S(W[448]), S(W[449]), S(W[450]), S(W[451]), S(W[452]), S(W[453]), S(W[454]), S(W[455]), S(W[456]), S(W[0]) }), 15), js_arr(Vs({ S(W[0]), S(W[457]), S(W[458]), S(W[459]), S(W[460]), S(W[461]), S(W[462]), S(W[463]), S(W[464]), S(W[465]), S(W[466]), S(W[467]), S(W[389]), S(W[468]), S(W[469]), S(W[470]), S(W[452]) }), 17), js_arr(Vs({ S(W[0]), S(W[471]), S(W[472]), S(W[473]), S(W[474]), S(W[475]), S(W[476]), S(W[477]), S(W[478]), S(W[479]), S(W[480]), S(W[481]) }), 12), js_arr(Vs({ S(W[440]), S(W[480]), S(W[482]), S(W[483]), S(W[484]), S(W[485]), S(W[468]), S(W[0]) }), 8), js_arr(Vs({ S(W[0]), S(W[452]), S(W[381]), S(W[486]), S(W[487]), S(W[385]), S(W[488]), S(W[470]), S(W[489]), S(W[490]), S(W[491]), S(W[492]), S(W[378]), S(W[484]), S(W[389]), S(W[493]), S(W[468]), S(W[494]), S(W[460]), S(W[495]) }), 20) }), 5); }
/* the script avatar-parts.js */
static void s155(void) {
change_800 = js_fn(w128, nullptr, 0); dice_801 = js_fn(w129, nullptr, 0); random_802 = js_fn(w131, nullptr, 0); read_808 = js_fn(w148, nullptr, 0); 
COLORS_783 = part59();
set(COLORS_783, W[243], ({ V t_908 = js_arr(nullptr, 0); js_push(t_908, S(W[440])); js_push_all(t_908, get(COLORS_783, W[377], &C[541])); t_908; }), &C[542]);
GLOVES_784 = js_objlit(KT[73], Vs({ S(W[378]), S(W[381]), S(W[378]), S(W[487]), S(W[487]) }), 5);
STYLE_785 = S(W[25]);
COLOR_786 = S(W[32]);
TRIM_787 = S(W[33]);
PARTS_788 = js_arr(Vs({ js_objlit(KT[74], Vs({ S(W[358]), S(W[503]), js_arr(Vs({ S(W[504]) }), 1), S(W[496]), S(W[505]), js_arr(Vs({ STYLE_785, S(W[27]), S(W[28]), COLOR_786 }), 4), js_arr(Vs({ S(W[364]), S(W[392]) }), 2) }), 7), js_objlit(KT[75], Vs({ S(W[246]), S(W[509]), js_arr(Vs({ S(W[510]), N(1.75f) }), 2), js_arr(Vs({ STYLE_785, S(W[26]) }), 2), js_arr(Vs({ S(W[365]), S(W[393]), S(W[399]), S(W[511]), S(W[512]), S(W[425]), S(W[513]) }), 7) }), 5), js_objlit(KT[76], Vs({ S(W[174]), S(W[514]), js_arr(Vs({ S(W[174]), N(2.35f) }), 2), S(W[174]), js_arr(Vs({ STYLE_785, S(W[29]), S(W[26]), COLOR_786 }), 4), js_arr(Vs({ S(W[366]), S(W[414]), S(W[415]), S(W[407]), S(W[416]), S(W[417]), S(W[405]), S(W[406]), S(W[418]), S(W[419]), S(W[398]), S(W[399]), S(W[400]), S(W[394]), S(W[401]), S(W[402]), S(W[403]), S(W[408]), S(W[404]), S(W[420]), S(W[409]), S(W[421]), S(W[410]), S(W[411]), S(W[422]), S(W[423]), S(W[412]), S(W[413]) }), 28) }), 6), js_objlit(KT[76], Vs({ S(W[275]), S(W[515]), js_arr(Vs({ S(W[510]), N(1.45f) }), 2), S(W[275]), js_arr(Vs({ STYLE_785, S(W[26]), S(W[30]), COLOR_786 }), 4), js_arr(Vs({ S(W[367]), S(W[365]), S(W[427]), S(W[426]), S(W[395]), S(W[516]), S(W[517]), S(W[518]), S(W[428]), S(W[519]), S(W[520]), S(W[521]), S(W[522]), S(W[523]), S(W[524]) }), 15) }), 6), js_objlit(KT[76], Vs({ S(W[368]), S(W[525]), js_arr(Vs({ S(W[510]), N(1.45f) }), 2), S(W[174]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[369]), S(W[424]), S(W[396]), S(W[526]), S(W[527]), S(W[528]), S(W[529]), S(W[530]), S(W[373]) }), 9) }), 6), js_objlit(KT[75], Vs({ S(W[95]), S(W[531]), js_arr(Vs({ S(W[510]), N(1.45f) }), 2), js_arr(Vs({ STYLE_785, S(W[26]) }), 2), js_arr(Vs({ S(W[370]), S(W[432]), S(W[433]), S(W[399]), S(W[512]), S(W[532]), S(W[533]), S(W[534]), S(W[517]), S(W[373]), S(W[535]), S(W[428]) }), 12) }), 5), js_objlit(KT[76], Vs({ S(W[94]), S(W[536]), js_arr(Vs({ S(W[510]), N(1.45f) }), 2), S(W[497]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[371]), S(W[429]), S(W[430]), S(W[431]), S(W[424]), S(W[537]), S(W[538]), S(W[539]), S(W[540]), S(W[541]), S(W[542]), S(W[543]), S(W[544]), S(W[545]), S(W[546]) }), 15) }), 6), js_objlit(KT[76], Vs({ S(W[372]), S(W[547]), js_arr(Vs({ S(W[510]), N(1.6f) }), 2), S(W[174]), js_arr(Vs({ STYLE_785, S(W[29]), COLOR_786 }), 3), js_arr(Vs({ S(W[373]), S(W[548]), S(W[549]), S(W[550]), S(W[551]), S(W[552]), S(W[553]), S(W[554]), S(W[555]), S(W[556]) }), 10) }), 6), js_objlit(KT[77], Vs({ S(W[388]), S(W[557]), N((float)(1)), js_arr(Vs({ S(W[510]), N(1.45f) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[373]), S(W[558]), S(W[559]), S(W[560]), S(W[561]), S(W[562]), S(W[519]), S(W[563]), S(W[564]) }), 9) }), 7), js_objlit(KT[75], Vs({ S(W[175]), S(W[565]), js_arr(Vs({ S(W[510]), N(1.6f) }), 2), js_arr(Vs({ STYLE_785, S(W[26]) }), 2), js_arr(Vs({ S(W[365]), S(W[425]), S(W[566]), S(W[567]) }), 4) }), 5), js_objlit(KT[76], Vs({ S(W[374]), S(W[568]), js_arr(Vs({ S(W[510]), N(1.5f) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[373]), S(W[365]), S(W[511]), S(W[569]), S(W[570]), S(W[571]), S(W[572]), S(W[519]), S(W[573]), S(W[521]), S(W[574]), S(W[575]) }), 12) }), 6), js_objlit(KT[76], Vs({ S(W[375]), S(W[576]), js_arr(Vs({ S(W[510]), N(1.9f) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[373]), S(W[376]), S(W[511]), S(W[538]), S(W[577]), S(W[578]), S(W[579]), S(W[580]) }), 8) }), 6), js_objlit(KT[76], Vs({ S(W[173]), S(W[581]), js_arr(Vs({ S(W[173]), N(2.45f) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786, TRIM_787 }), 4), js_arr(Vs({ S(W[373]), S(W[582]), S(W[583]), S(W[584]), S(W[585]), S(W[586]), S(W[587]), S(W[588]), S(W[589]), S(W[590]), S(W[591]), S(W[592]), S(W[593]), S(W[594]), S(W[595]), S(W[596]), S(W[597]), S(W[598]), S(W[599]), S(W[600]), S(W[601]), S(W[602]), S(W[603]), S(W[604]) }), 24) }), 6), js_objlit(KT[76], Vs({ S(W[379]), S(W[605]), js_arr(Vs({ S(W[606]), N(2.2f) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), S(W[31]), COLOR_786, TRIM_787 }), 5), js_arr(Vs({ S(W[380]), S(W[607]), S(W[608]), S(W[435]), S(W[609]), S(W[610]), S(W[611]), S(W[434]), S(W[612]), S(W[613]), S(W[614]), S(W[615]), S(W[517]), S(W[616]), S(W[617]), S(W[618]), S(W[619]), S(W[620]) }), 18) }), 6), js_objlit(KT[76], Vs({ S(W[199]), S(W[621]), js_arr(Vs({ S(W[606]), N(1.6f) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[373]), S(W[382]), S(W[622]), S(W[623]), S(W[624]), S(W[625]), S(W[626]), S(W[627]), S(W[599]), S(W[628]) }), 10) }), 6), js_objlit(KT[77], Vs({ S(W[243]), S(W[629]), N((float)(2)), js_arr(Vs({ S(W[243]), N(2.05f) }), 2), S(W[243]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[391]), S(W[439]), S(W[630]), S(W[631]), S(W[632]), S(W[633]), S(W[603]), S(W[369]), S(W[498]), S(W[499]), S(W[500]), S(W[634]), S(W[635]), S(W[501]), S(W[502]) }), 15) }), 7), js_objlit(KT[76], Vs({ S(W[383]), S(W[636]), js_arr(Vs({ S(W[637]), N((float)(2)) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), S(W[29]), COLOR_786, TRIM_787 }), 5), js_arr(Vs({ S(W[384]), S(W[638]), S(W[512]), S(W[639]), S(W[436]), S(W[640]), S(W[641]), S(W[642]), S(W[643]), S(W[644]), S(W[645]), S(W[646]), S(W[647]), S(W[619]) }), 14) }), 6), js_objlit(KT[76], Vs({ S(W[386]), S(W[648]), js_arr(Vs({ S(W[649]), N(1.3f) }), 2), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786, TRIM_787 }), 4), js_arr(Vs({ S(W[387]), S(W[650]), S(W[438]), S(W[651]), S(W[652]), S(W[437]), S(W[653]), S(W[654]), S(W[655]), S(W[656]), S(W[657]), S(W[658]), S(W[659]), S(W[660]) }), 14) }), 6), js_objlit(KT[77], Vs({ S(W[390]), S(W[661]), N((float)(1)), js_arr(Vs({ S(W[504]) }), 1), S(W[377]), js_arr(Vs({ STYLE_785, S(W[26]), COLOR_786 }), 3), js_arr(Vs({ S(W[373]), S(W[662]), S(W[663]), S(W[664]), S(W[665]), S(W[666]), S(W[667]), S(W[668]), S(W[669]) }), 9) }), 7) }), 19);
ATTR_789 = js_objlit(KT[1], Vs({ S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]), S(W[23]), S(W[24]) }), 9);
ENDS_790 = js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[38]), S(W[39]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2), js_arr(Vs({ S(W[41]), S(W[30]) }), 2), js_arr(Vs({ S(W[36]), S(W[40]) }), 2) }), 6);
part_791 = js_fn(w116, nullptr, 0);
of_792 = js_fn(w118, nullptr, 0);
sliders_793 = js_fn(w119, nullptr, 0);
palette_794 = js_fn(w121, nullptr, 0);
col_795 = js_fn(w122, nullptr, 0);
set_796 = js_fn(w123, nullptr, 0);
MAN_797 = js_fn(w125, nullptr, 0);
WOMAN_798 = js_fn(w126, nullptr, 0);
copy_799 = js_fn(w127, nullptr, 0);



ABC_803 = S(W[670]);
list_804 = js_fn(w137, nullptr, 0);
fields_805 = ({ V t_910 = js_arr(nullptr, 0); js_push_all(t_910, b137(js_mcall(PARTS_788, W[301], M_filter, 1, Vs({ js_fn(w140, nullptr, 0) })))); js_push_all(t_910, b137(js_mcall(PARTS_788, W[301], M_filter, 1, Vs({ js_fn(w141, nullptr, 0) })))); js_push_all(t_910, js_mcall(js_mcall(PARTS_788, W[301], M_filter, 1, Vs({ js_fn(w142, nullptr, 0) })), W[297], M_map, 1, Vs({ js_fn(w143, nullptr, 0) }))); js_push_all(t_910, b137(js_mcall(PARTS_788, W[301], M_filter, 1, Vs({ js_fn(w144, nullptr, 0) })))); t_910; });
isSlider_806 = js_fn(w145, nullptr, 0);
code_807 = js_fn(w146, nullptr, 0);

hand_809 = js_fn(w150, nullptr, 0);
set(js_global("window"), W[688], js_objlit(KT[78], Vs({ PARTS_788, COLORS_783, ATTR_789, ENDS_790, part_791, of_792, sliders_793, palette_794, js_fn(w151, nullptr, 0), hand_809, js_fn(w152, nullptr, 0), MAN_797, WOMAN_798, copy_799, change_800, random_802, dice_801, code_807, read_808, js_fn(w153, nullptr, 0), js_fn(w154, nullptr, 0) }), 21), &C[572]);

}
/* from, avatar-moves.js:102 */
static float b166(V *E, float a_972, float b_973) {
return (a_972 + ((b_973 - a_972) * num(js_call(E[0], 0, nullptr))));
}
static V w166(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b166(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* hand, avatar-moves.js:103 */
static V b167(V *E) {
V a_974 = js_call(E[0], 2, Vs({ N((-1.2f)), N(1.65f) })); (void)a_974;
V l_975 = js_call(E[0], 2, Vs({ N(0.62f), N(0.98f) })); (void)l_975;
V f_976 = js_call(E[0], 2, Vs({ N((-0.15f)), N(0.5f) })); (void)f_976;
return js_arr(Vs({ N(((cosf(num(a_974)) * num(l_975)) * ((float)(1) - (fabsf(num(f_976)) * 0.3f)))), N((sinf(num(a_974)) * num(l_975))), f_976 }), 3);
return UNDEF;
}
static V w167(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b167(E)); }
/* foot, avatar-moves.js:104 */
static V b169(V *E, V m_983) {
return ((eq(N((float)(num(E[0]))), m_983)) ? js_arr(Vs({ js_call(E[1], 2, Vs({ N(0.05f), N(0.55f) })), js_call(E[1], 2, Vs({ N(0.1f), N(0.6f) })), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.45f) })) }), 3) : js_arr(Vs({ (tru(num(E[0])) ? js_call(E[1], 2, Vs({ N(0.02f), N(0.1f) })) : E[2]), N((float)(0)), N((float)(0)) }), 3));
}
static V w169(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b169(E, (n > 0 ? A[0] : UNDEF))); }
/* q, avatar-moves.js:10 */
static V b158(V p_995) {
V o_943 = p_995; (void)o_943; return ({ V t_997 = ({ V t_998 = js_arr(nullptr, 0); js_push(t_998, js_objlit(nullptr, nullptr, 0)); js_push(t_998, STAND_914); js_push_all(t_998, o_943); t_998; }); V t_996 = idx(t_997, 0); for (int i_ = 1; i_ < t_997.o->n; i_++) js_assign(t_996, t_997.o->v[i_]); t_996; });
}
static V w158(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b158(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* pose, avatar-moves.js:104 */
static V b168(V *E) {
bool low_977 = (num(js_call(E[0], 0, nullptr)) < 0.3f); (void)low_977;
int up_978 = (((num(js_call(E[0], 0, nullptr)) < 0.45f)) ? 0 : (((num(js_call(E[0], 0, nullptr)) < 0.5f)) ? 1 : 2)); (void)up_978;
V w_979 = js_call(E[1], 2, Vs({ N(0.12f), N(0.34f) })); (void)w_979;
V foot_980 = js_fn(w169, Vs({ val(up_978), E[1], w_979 }), 3); (void)foot_980;
V R_981 = js_call(E[2], 0, nullptr); (void)R_981;
V L_982 = (((num(js_call(E[0], 0, nullptr)) < 0.35f)) ? R_981 : js_call(E[2], 0, nullptr)); (void)L_982;
return b158(js_arr(Vs({ js_objlit(KT[79], Vs({ ((low_977) ? js_call(E[1], 2, Vs({ N(0.62f), N(0.78f) })) : js_call(E[1], 2, Vs({ N(0.86f), N(0.97f) }))), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.1f) })), js_call(E[1], 2, Vs({ N((-0.24f)), N(0.24f) })), js_call(E[1], 2, Vs({ N((-0.12f)), N(0.25f) })), js_call(E[1], 2, Vs({ N((-0.5f)), N(0.5f) })), js_arr(Vs({ js_call(E[1], 2, Vs({ N((-0.15f)), N(0.15f) })), js_call(E[1], 2, Vs({ N((-0.3f)), N(0.3f) })), js_call(E[1], 2, Vs({ N((-0.4f)), N(0.4f) })) }), 3), L_982, R_981, js_call(foot_980, 1, Vs({ N((float)(1)) })), js_call(foot_980, 1, Vs({ N((float)(2)) })), js_call(E[1], 2, Vs({ N((float)(0)), N(1.2f) })), N((((num(js_call(E[0], 0, nullptr)) < 0.3f)) ? 0.4f : (float)(0))) }), 12) }), 1));
return UNDEF;
}
static V w168(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b168(E)); }
/* put, avatar-moves.js:105 */
static V b170(V *E, V P_984, V dt_985) {
P_984 = ({ V t_999 = js_objlit(nullptr, nullptr, 0); js_assign(t_999, P_984); js_put(t_999, W[89], js_add(get(P_984, W[89], &C[574]), E[0].o->v[0])); t_999; });
(void)js_mcall(E[1], W[270], M_push, 1, Vs({ ({ V t_1000 = js_objlit(nullptr, nullptr, 0); js_put(t_1000, W[253], E[2].o->v[0]); js_assign(t_1000, P_984); t_1000; }) }));
bset(E[2].o, js_add(E[2].o->v[0], dt_985));
return UNDEF;
}
static V w170(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b170(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* flip, avatar-moves.js:11 */
static V b159(V P_944) {
return ({ V t_1001 = js_objlit(nullptr, nullptr, 0); js_assign(t_1001, P_944); js_put(t_1001, W[690], get(P_944, W[691], &C[575])); js_put(t_1001, W[691], get(P_944, W[690], &C[576])); js_put(t_1001, W[692], get(P_944, W[87], &C[577])); js_put(t_1001, W[87], get(P_944, W[692], &C[578])); js_put(t_1001, W[219], N((-num(get(P_944, W[219], &C[579]))))); js_put(t_1001, W[356], N((-num(get(P_944, W[356], &C[580]))))); js_put(t_1001, W[101], N((-num(get(P_944, W[101], &C[581]))))); js_put(t_1001, W[343], js_arr(Vs({ idx(get(P_944, W[343], &C[582]), 0), N((-num(idx(get(P_944, W[343], &C[583]), 1)))), N((-num(idx(get(P_944, W[343], &C[584]), 2)))) }), 3)); js_put(t_1001, W[89], N((-num(get(P_944, W[89], &C[585]))))); js_put(t_1001, W[694], N((-num(get(P_944, W[694], &C[586]))))); js_put(t_1001, W[346], N((-num(get(P_944, W[346], &C[587]))))); t_1001; });
}
static V w159(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b159((n > 0 ? A[0] : UNDEF))); }
/* UPS, avatar-moves.js:118 */
static V b171() {
return b158(js_arr(Vs({ UP_921, js_objlit(KT[80], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), N(0.97f) }), 4) }), 2));
return UNDEF;
}
static V w171(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b171()); }
/* dance, avatar-moves.js:100 */
static V b165(V seed_961) {
if (tru(idx(made_940, seed_961))) { return idx(made_940, seed_961); }
V d_962 = js_mcall(get(js_global("window"), W[688], &C[573]), W[685], M_none, 1, Vs({ js_add(seed_961, (float)(7)) })); (void)d_962;
V from_963 = js_fn(w166, Vs({ d_962 }), 1); (void)from_963;
V keys_964 = js_arr(nullptr, 0); (void)keys_964;
float B_965 = 0.46f; (void)B_965;
Obj *t_966 = box(val(0));
Obj *turn_967 = box(val(0));
V hand_968 = js_fn(w167, Vs({ from_963 }), 1); (void)hand_968;
V pose_969 = js_fn(w168, Vs({ d_962, from_963, hand_968 }), 3); (void)pose_969;
V put_970 = js_fn(w170, Vs({ O(turn_967), keys_964, O(t_966) }), 3); (void)put_970;
{ int bar_986 = 0; (void)bar_986; for (; ((bar_986 < 8)); bar_986++) { V A_987 = js_call(pose_969, 0, nullptr); (void)A_987;
V C_988 = (((num(js_call(d_962, 0, nullptr)) < 0.6f)) ? b159(A_987) : js_call(pose_969, 0, nullptr)); (void)C_988;
V kind_989 = js_call(d_962, 0, nullptr); (void)kind_989;
if (((num(kind_989) < 0.16f))) { (void)js_call(put_970, 2, Vs({ ({ V t_1002 = js_objlit(nullptr, nullptr, 0); js_assign(t_1002, A_987); js_put(t_1002, W[136], N(0.7f)); js_put(t_1002, W[692], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1002, W[87], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1002; }), N((B_965 * 0.5f)) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1003 = js_objlit(nullptr, nullptr, 0); js_assign(t_1003, A_987); js_put(t_1003, W[136], N((float)(1))); js_put(t_1003, W[348], N((float)(1))); t_1003; }), N((B_965 * 0.55f)) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1004 = js_objlit(nullptr, nullptr, 0); js_assign(t_1004, C_988); js_put(t_1004, W[348], N((float)(1))); js_put(t_1004, W[136], N(0.85f)); js_put(t_1004, W[692], js_arr(Vs({ js_call(from_963, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_963, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1004, W[87], js_arr(Vs({ js_call(from_963, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_963, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); t_1004; }), N((B_965 * 0.55f)) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1005 = js_objlit(nullptr, nullptr, 0); js_assign(t_1005, C_988); js_put(t_1005, W[136], N(0.9f)); js_put(t_1005, W[692], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1005, W[87], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1005; }), N((B_965 * 0.4f)) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1006 = js_objlit(nullptr, nullptr, 0); js_assign(t_1006, C_988); js_put(t_1006, W[136], N(0.7f)); js_put(t_1006, W[692], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1006, W[87], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1006; }), N(B_965) })); } else { if (((num(kind_989) < 0.32f))) { int m_990 = (((num(js_call(d_962, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_990;
(void)js_call(put_970, 2, Vs({ A_987, N(B_965) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1007 = js_objlit(nullptr, nullptr, 0); js_assign(t_1007, C_988); js_put(t_1007, W[692], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1007, W[87], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); js_put(t_1007, W[695], N((float)(1))); t_1007; }), N((B_965 * 1.5f)) }));
bset(turn_967, js_add(turn_967->v[0], (float)((m_990 * (((num(js_call(d_962, 0, nullptr)) < 0.4f)) ? 2 : 1)))));
(void)js_call(put_970, 2, Vs({ ({ V t_1008 = js_objlit(nullptr, nullptr, 0); js_assign(t_1008, C_988); js_put(t_1008, W[692], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1008, W[87], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); t_1008; }), N((B_965 * 0.5f)) })); } else { if (((num(kind_989) < 0.42f))) { int m_991 = (((num(js_call(d_962, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_991;
(void)js_call(put_970, 2, Vs({ ({ V t_1009 = js_objlit(nullptr, nullptr, 0); js_assign(t_1009, b171()); js_put(t_1009, W[136], N(0.9f)); js_put(t_1009, W[695], N((float)(1))); js_put(t_1009, W[694], N((0.06f * (float)(m_991)))); t_1009; }), N(B_965) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1010 = js_objlit(nullptr, nullptr, 0); js_assign(t_1010, b171()); js_put(t_1010, W[692], js_arr(Vs({ js_call(from_963, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_963, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_963, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_1010, W[87], js_arr(Vs({ js_call(from_963, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_963, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_963, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_1010, W[694], N((0.5f * (float)(m_991)))); t_1010; }), N(B_965) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1011 = js_objlit(nullptr, nullptr, 0); js_assign(t_1011, b171()); js_put(t_1011, W[692], js_arr(Vs({ js_call(from_963, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_963, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1011, W[87], js_arr(Vs({ js_call(from_963, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_963, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1011, W[694], N((0.5f * (float)(m_991)))); t_1011; }), N(B_965) }));
(void)js_call(put_970, 2, Vs({ ({ V t_1012 = js_objlit(nullptr, nullptr, 0); js_assign(t_1012, b171()); js_put(t_1012, W[694], N((float)((1 * m_991)))); js_put(t_1012, W[692], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1012, W[87], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); t_1012; }), N(B_965) }));
set(idx(keys_964, (js_len(keys_964) - (float)(1))), W[217], val(m_991), &C[588]); } else { (void)js_call(put_970, 2, Vs({ A_987, N(B_965) }));
(void)js_call(put_970, 2, Vs({ C_988, N(B_965) }));
if (((num(js_call(d_962, 0, nullptr)) < 0.5f))) { (void)js_call(put_970, 2, Vs({ A_987, N(B_965) }));
(void)js_call(put_970, 2, Vs({ C_988, N(B_965) })); } } } } } }
V over_971 = val(0); (void)over_971;
{ V l_1013 = keys_964; if (l_1013.t != T_OBJ || l_1013.o->kind != K_ARR) js_bad("for of"); else for (int i_1014 = 0; i_1014 < l_1013.o->n; i_1014++) { V K_992 = l_1013.o->v[i_1014]; (void)K_992; { ({ V t_1016 = K_992;  auto t_1018 = js_add(get(t_1016, W[694], &C[589]), over_971); set(t_1016, W[694], t_1018, &C[589]); (void)0; });
if (tru(get(K_992, W[217], &C[590]))) { over_971 = js_add(over_971, get(K_992, W[217], &C[591])); } } } }
(void)js_mcall(keys_964, W[270], M_push, 1, Vs({ ({ V t_1019 = js_objlit(nullptr, nullptr, 0); js_assign(t_1019, idx(keys_964, 0)); js_put(t_1019, W[253], t_966->v[0]); js_put(t_1019, W[89], js_add(get(idx(keys_964, 0), W[89], &C[592]), turn_967->v[0])); js_put(t_1019, W[694], js_add(get(idx(keys_964, 0), W[694], &C[593]), over_971)); t_1019; }) }));
return ({ auto t_1020 = js_objlit(KT[81], Vs({ js_add(S(W[696]), seed_961), js_add(S(W[697]), seed_961), S(W[698]), keys_964, N((float)(1)) }), 5); setidx(made_940, seed_961, t_1020); t_1020; });
return UNDEF;
}
static V w165(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b165((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:12 */
static V b161(V p_1022) {
V t_950 = idx(p_1022, 0); (void)t_950; V o_951 = js_slice(p_1022, 1); (void)o_951; return ({ V t_1023 = js_objlit(nullptr, nullptr, 0); js_put(t_1023, W[253], t_950); js_assign(t_1023, ({ V t_1024 = ({ V t_1025 = js_arr(nullptr, 0); js_push_all(t_1025, o_951); t_1025; }); w158(nullptr, t_1024.o->n, t_1024.o->v); })); t_1023; });
}
static V w161(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b161((n > 0 ? A[0] : UNDEF))); }
/* move, avatar-moves.js:12 */
static V b160(V id_945, V name_946, V group_947, V keys_948, V more_949) {
return js_mcall(M_916, W[270], M_push, 1, Vs({ ({ V t_1021 = js_objlit(nullptr, nullptr, 0); js_put(t_1021, W[360], id_945); js_put(t_1021, W[506], name_946); js_put(t_1021, W[699], group_947); js_put(t_1021, W[700], js_mcall(keys_948, W[297], M_map, 1, Vs({ js_fn(w161, nullptr, 0) }))); js_put(t_1021, W[701], N((float)(0))); js_assign(t_1021, more_949); t_1021; }) }));
}
static V w160(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b160((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-moves.js:14 */
static V b163(V *E, V p_1027) {
V t_955 = idx(p_1027, 0); (void)t_955; V o_956 = js_slice(p_1027, 1); (void)o_956; V P_957 = b159(({ V t_1028 = ({ V t_1029 = js_arr(nullptr, 0); js_push_all(t_1029, o_956); t_1029; }); w158(nullptr, t_1028.o->n, t_1028.o->v); })); (void)P_957;
{ V l_1030 = js_keys(E[0]); for (int i_1031 = 0; i_1031 < l_1030.o->n; i_1031++) { V n_958 = l_1030.o->v[i_1031]; (void)n_958; { ({ V t_1032 = P_957; auto t_1033 = n_958; auto t_1034 = js_add(idx(t_1032, t_1033), idx(E[0], n_958)); setidx(t_1032, t_1033, t_1034); (void)0; }); } } }
return js_arr(Vs({ js_add(t_955, E[1]), P_957 }), 2);
return UNDEF;
}
static V w163(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b163(E, (n > 0 ? A[0] : UNDEF))); }
/* both, avatar-moves.js:14 */
static V b162(V len_952, V keys_953, V on_954) {
if (on_954.t == T_UNDEF) on_954 = js_objlit(nullptr, nullptr, 0); return ({ V t_1026 = js_arr(nullptr, 0); js_push_all(t_1026, keys_953); js_push_all(t_1026, js_mcall(keys_953, W[297], M_map, 1, Vs({ js_fn(w163, Vs({ on_954, len_952 }), 2) }))); t_1026; });
}
static V w162(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b162((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-moves.js:69 */
static V b164(V p_1040) {
V t_959 = idx(p_1040, 0); (void)t_959; V o_960 = js_slice(p_1040, 1); (void)o_960; return ({ V t_1041 = js_arr(nullptr, 0); js_push(t_1041, t_959); js_push_all(t_1041, o_960); js_push(t_1041, js_objlit(KT[125], Vs({ N(0.2f) }), 1)); t_1041; });
}
static V w164(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b164((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static bool b173(V *E, V m_994) {
return (eq(get(m_994, W[360], &C[594]), E[0]));
}
static V w173(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b173(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static V b172(V id_993) {
return ({ auto t_1052 = js_mcall(M_916, W[359], M_find, 1, Vs({ js_fn(w173, Vs({ id_993 }), 1) })); tru(t_1052) ? t_1052 : idx(M_916, 0); });
}
static V w172(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b172((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part61(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(1.1f), js_objlit(KT[84], Vs({ N(0.955f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.03f), N((float)(0)), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[85], Vs({ N(0.05f), N(0.03f), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 3) }), 2), js_arr(Vs({ N(3.3f), js_objlit(KT[86], Vs({ N(0.955f), N(0.05f), N(0.03f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 6) }), 2), js_arr(Vs({ N(4.4f), js_objlit(KT[85], Vs({ N((-0.05f)), N((-0.03f)), js_arr(Vs({ N((float)(0)), N((-0.06f)), N((-0.15f)) }), 3) }), 3) }), 2), js_arr(Vs({ N(5.5f), js_objlit(KT[87], Vs({ N(0.955f), N((-0.05f)), N((-0.03f)) }), 3) }), 2), js_arr(Vs({ N(6.6f) }), 1) }), 7); }
static __attribute__((noinline)) V part62(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), js_objlit(KT[89], Vs({ js_arr(Vs({ N(0.42f), N(0.72f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.12f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.55f), js_objlit(KT[89], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[89], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[90], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[90], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[90], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.8f) }), 1) }), 8); }
static __attribute__((noinline)) V part63(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.55f), js_objlit(KT[91], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[91], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.75f) }), 1) }), 4); }
static __attribute__((noinline)) V part64(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[94], Vs({ N(0.5f), N(0.5f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), N(0.05f) }), 6) }), 2), js_arr(Vs({ N(1.05f), js_objlit(KT[95], Vs({ N(0.05f), N(0.12f), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[95], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[96], Vs({ N(0.05f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f), js_arr(Vs({ N((float)(0)), N(0.14f), N((-0.3f)) }), 3) }), 9) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[95], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2) }), 6); }
static __attribute__((noinline)) V part65(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[98], Vs({ N(0.5f), N(0.4f), N((-0.05f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[99], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[100], Vs({ N(0.06f), N((-0.04f)), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(4.2f), js_objlit(KT[101], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 7) }), 2) }), 5); }
static __attribute__((noinline)) V part69(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.18f), js_objlit(KT[119], Vs({ N(0.82f), N(0.15f) }), 2) }), 2), js_arr(Vs({ N(0.26f), js_objlit(KT[120], Vs({ N(0.98f), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.42f), js_objlit(KT[121], Vs({ N(0.93f), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), N((float)(1)), N(0.5f) }), 7) }), 2), js_arr(Vs({ N(0.56f), js_objlit(KT[122], Vs({ N(0.9f), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[122], Vs({ N(0.8f), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[123], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(1.02f) }), 1) }), 8); }
static __attribute__((noinline)) V part75(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[147], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.45f), js_objlit(KT[148], Vs({ N((float)(1)), N(0.97f), N(0.235f), N(0.22f), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 8) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[147], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 3); }
static __attribute__((noinline)) V part76(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), js_objlit(KT[149], Vs({ N(0.88f), N((-0.6f)), js_arr(Vs({ N(0.8f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N(0.7f) }), 3), N(0.1f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[150], Vs({ js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), N(0.25f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(1.7f), js_objlit(KT[150], Vs({ js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), N(2.75f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[151], Vs({ js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), N((float)(3)), N(0.92f) }), 4) }), 2), js_arr(Vs({ N(2.5f), js_objlit(KT[125], Vs({ N((float)(3)) }), 1) }), 2) }), 6); }
static __attribute__((noinline)) V part81(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[177], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[178], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[179], Vs({ N((-0.06f)), js_arr(Vs({ N((-0.45f)), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N((-0.12f)), N(0.94f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[178], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part82(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[180], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), js_objlit(KT[181], Vs({ N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.14f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.17f), N(0.5f), N(0.36f) }), 3), js_arr(Vs({ N(0.3f), N((-0.15f)), N(0.52f) }), 3), js_arr(Vs({ N(0.36f), N((-0.7f)), N((-0.38f)) }), 3), N(0.05f), js_arr(Vs({ N((-0.06f)), N(0.08f), N((float)(0)) }), 3), N(0.35f) }), 9) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[180], Vs({ N(0.95f), js_arr(Vs({ N(0.16f), N(0.28f), N(0.3f) }), 3), js_arr(Vs({ N(0.28f), N((-0.4f)), N(0.42f) }), 3), js_arr(Vs({ N(0.32f), N((-0.78f)), N((-0.26f)) }), 3) }), 4) }), 2) }), 3); }
static __attribute__((noinline)) V part83(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[182], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2), js_arr(Vs({ N(0.2f), js_objlit(KT[183], Vs({ N(0.74f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part86(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[118], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[180], Vs({ N(0.98f), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[118], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[192], Vs({ N(0.99f), js_arr(Vs({ N(0.12f), N(0.98f), N(0.72f) }), 3), N((-0.16f)), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), N(0.6f) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part87(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[193], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[194], Vs({ N((float)(0)), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part88(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[195], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[195], Vs({ N(0.2f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.08f), N(0.02f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.08f), N(0.42f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.1f) }), 3) }), 7) }), 2) }), 2); }
static __attribute__((noinline)) V part94(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[118], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.08f), js_objlit(KT[120], Vs({ N(0.99f), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[123], Vs({ N(0.97f), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[118], Vs({ N(0.95f), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[118], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2) }), 5); }
static __attribute__((noinline)) V part96(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.7f), js_objlit(KT[99], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[101], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(2.8f), js_objlit(KT[226], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N(0.05f) }), 8) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[226], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N((-0.05f)) }), 8) }), 2) }), 5); }
static __attribute__((noinline)) V part97(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.6f), js_objlit(KT[227], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), N(0.1f), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.5f) }), 3), js_arr(Vs({ N(0.2f), N((-0.8f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[228], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.1f), N(0.1f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), N(0.3f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[229], Vs({ N(0.57f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.12f), N(0.14f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.1f), N((float)(0)) }), 3) }), 7) }), 2) }), 4); }
static __attribute__((noinline)) V part99(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[232], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[233], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[232], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[233], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[234], Vs({ N((-0.22f)), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[232], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2) }), 6); }
static __attribute__((noinline)) V part100(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[214], Vs({ N((-0.3f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.35f), js_objlit(KT[235], Vs({ N((-0.1f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[236], Vs({ N((float)(0)), N(0.2f), N((-0.06f)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(0.72f), js_objlit(KT[237], Vs({ N(0.05f), N(0.2f), N((-0.17f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.5f), N(0.8f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.6f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[238], Vs({ N(0.05f), N(0.2f), N((-0.24f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.4f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.3f), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)) }), 9) }), 2) }), 5); }
static __attribute__((noinline)) V part103(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[244], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2), js_arr(Vs({ N(0.22f), js_objlit(KT[245], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.44f), js_objlit(KT[246], Vs({ js_arr(Vs({ N(0.95f), N((-0.15f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(0.66f), js_objlit(KT[245], Vs({ js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.88f), js_objlit(KT[244], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N((-0.25f)), N((float)(0)) }), 3), N(0.05f) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[245], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.32f), js_objlit(KT[246], Vs({ js_arr(Vs({ N(0.95f), N((-0.12f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(1.54f), js_objlit(KT[245], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.76f), js_objlit(KT[244], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2) }), 9); }
static __attribute__((noinline)) V part104(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[247], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[247], Vs({ N((-0.08f)), N(0.1f), N((-0.2f)), N(0.9f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N(0.03f), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.6f), js_objlit(KT[247], Vs({ N(0.06f), N((-0.06f)), N(0.1f), N(0.93f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 3); }
/* the script avatar-moves.js */
static void s174(void) {
dance_941 = js_fn(w165, nullptr, 0); UPS_942 = js_fn(w171, nullptr, 0); 
STAND_914 = js_objlit(KT[82], Vs({ N(0.975f), N((float)(0)), N((float)(0)), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 21);
q_915 = js_fn(w158, nullptr, 0);
M_916 = js_arr(nullptr, 0);
flip_917 = js_fn(w159, nullptr, 0);
move_918 = js_fn(w160, nullptr, 0);
both_919 = js_fn(w162, nullptr, 0);
GUARD_920 = js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.42f) }), 3) }), 2);
UP_921 = js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3), js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3) }), 2);
FISTS_922 = js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3) }), 2);
(void)b160(S(W[704]), S(W[705]), S(W[706]), part61(), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[121]), S(W[707]), S(W[706]), part62(), UNDEF);
(void)b160(S(W[708]), S(W[709]), S(W[706]), part63(), UNDEF);
(void)b160(S(W[710]), S(W[711]), S(W[706]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[92], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2), js_arr(Vs({ N(0.16f), js_objlit(KT[93], Vs({ js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), N(0.95f), N(0.4f) }), 4) }), 2), js_arr(Vs({ N(0.32f), js_objlit(KT[92], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2) }), 3), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[712]), S(W[713]), S(W[706]), part64(), js_objlit(KT[97], Vs({ js_arr(Vs({ N(2.6f), N((float)(4)) }), 2) }), 1));
(void)b160(S(W[715]), S(W[716]), S(W[706]), part65(), js_objlit(KT[97], Vs({ js_arr(Vs({ N(2.6f), N(4.2f) }), 2) }), 1));
LIE_923 = js_objlit(KT[102], Vs({ N(0.98f), N(0.23f), N((-0.25f)), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.55f)) }), 3) }), 6);
(void)b160(S(W[717]), S(W[718]), S(W[706]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[103], Vs({ N(0.45f), N(0.4f), N(0.12f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 5) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[95], Vs({ N(0.06f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), N(0.2f) }), 8) }), 2), js_arr(Vs({ N(1.6f), LIE_923, js_objlit(KT[104], Vs({ js_arr(Vs({ N(0.16f), N((float)(0)), N(0.1f) }), 3), N(0.8f) }), 2) }), 3), js_arr(Vs({ N(2.4f), LIE_923, js_objlit(KT[105], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3), js_arr(Vs({ N(3.8f), LIE_923, js_objlit(KT[106], Vs({ js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.7f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(5.2f), LIE_923, js_objlit(KT[105], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3) }), 7), js_objlit(KT[97], Vs({ js_arr(Vs({ N(2.4f), N(5.2f) }), 2) }), 1));
(void)b160(S(W[719]), S(W[720]), S(W[706]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[107], Vs({ N(0.5f), N(0.8f), js_arr(Vs({ N(0.5f), N(0.8f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[108], Vs({ N(0.45f), N(0.5f), N(0.12f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.4f), js_objlit(KT[109], Vs({ N(0.06f), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(2.1f), LIE_923, js_objlit(KT[110], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.7f), LIE_923, js_objlit(KT[111], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), N(0.35f), N((-0.05f)) }), 5) }), 3), js_arr(Vs({ N(5.3f), LIE_923, js_objlit(KT[110], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3) }), 6), js_objlit(KT[97], Vs({ js_arr(Vs({ N(2.1f), N(5.3f) }), 2) }), 1));
(void)b160(S(W[721]), S(W[722]), S(W[706]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[112], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.12f)), N(0.15f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[113], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.25f)), N(0.3f), N(0.9f) }), 6) }), 2) }), 2), js_objlit(KT[114], Vs({ N((float)(1)) }), 1));
DOWN_924 = js_objlit(KT[115], Vs({ N(0.6f), N(0.55f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N((-0.3f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
LAND_925 = js_objlit(KT[115], Vs({ N(0.64f), N(0.45f), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N((-0.25f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
(void)b160(S(W[724]), S(W[725]), S(W[725]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_924 }), 2), js_arr(Vs({ N(0.44f), UP_921, js_objlit(KT[116], Vs({ N((float)(1)), N((float)(1)), N(0.6f) }), 3) }), 3), js_arr(Vs({ N(0.78f), UP_921, js_objlit(KT[117], Vs({ N(0.85f), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), N((float)(1)), N(0.6f) }), 5) }), 3), js_arr(Vs({ N(1.12f), js_objlit(KT[118], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.26f), LAND_925 }), 2), js_arr(Vs({ N(1.6f) }), 1) }), 7), UNDEF);
(void)b160(S(W[726]), S(W[727]), S(W[725]), part69(), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
TUCK_926 = js_objlit(KT[124], Vs({ N(0.52f), N(0.75f), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)), N((float)(1)) }), 9);
(void)b160(S(W[728]), S(W[729]), S(W[725]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[125], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_924, js_objlit(KT[125], Vs({ N(0.19f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_921, js_objlit(KT[126], Vs({ N((float)(1)), N(0.2f), N((-0.05f)), N((float)(1)), N((float)(1)), N((-0.15f)) }), 6) }), 3), js_arr(Vs({ N(0.7f), TUCK_926, js_objlit(KT[127], Vs({ N(0.2f), N((-0.36f)) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_926, js_objlit(KT[127], Vs({ N(0.2f), N((-0.76f)) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[128], Vs({ N(0.2f), N((-0.97f)), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_925, js_objlit(KT[127], Vs({ N(0.2f), N((float)((-1))) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1035 = js_objlit(nullptr, nullptr, 0); js_put(t_1035, W[89], N(0.1f)); js_put(t_1035, W[703], N((float)((-1)))); js_assign(t_1035, UP_921); js_put(t_1035, W[117], N(0.5f)); t_1035; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[129], Vs({ N((float)((-1))) }), 1) }), 2) }), 9), UNDEF);
(void)b160(S(W[245]), S(W[730]), S(W[725]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[125], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_924, js_objlit(KT[125], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_921, js_objlit(KT[130], Vs({ N((float)(1)), N(0.2f), N(0.06f), N((float)(1)), N((float)(1)) }), 5) }), 3), js_arr(Vs({ N(0.7f), TUCK_926, js_objlit(KT[127], Vs({ N(0.2f), N(0.36f) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_926, js_objlit(KT[127], Vs({ N(0.2f), N(0.76f) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[128], Vs({ N(0.2f), N(0.98f), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_925, js_objlit(KT[127], Vs({ N(0.2f), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1036 = js_objlit(nullptr, nullptr, 0); js_put(t_1036, W[89], N(0.1f)); js_put(t_1036, W[703], N((float)(1))); js_assign(t_1036, UP_921); js_put(t_1036, W[117], N(0.5f)); t_1036; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[129], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
WHEEL_927 = js_objlit(KT[131], Vs({ N((float)(1)), N(0.9f), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b160(S(W[211]), S(W[731]), S(W[725]), b162(N(2.1f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[132], Vs({ N((-0.55f)) }), 1) }), 2), js_arr(Vs({ N(0.35f), UP_921, js_objlit(KT[133], Vs({ N((-0.6f)), js_arr(Vs({ N(0.3f), N(0.12f), N((float)(0)) }), 3), N((-0.08f)) }), 3) }), 3), js_arr(Vs({ N(0.55f), WHEEL_927, js_objlit(KT[134], Vs({ N((-0.42f)), N(0.1f) }), 2) }), 3), js_arr(Vs({ N(1.35f), WHEEL_927, js_objlit(KT[134], Vs({ N(0.42f), N(0.9f) }), 2) }), 3), js_arr(Vs({ N(1.6f), UP_921, js_objlit(KT[135], Vs({ N(0.55f), N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.05f), js_objlit(KT[134], Vs({ N(0.55f), N((float)(1)) }), 2) }), 2) }), 6), js_objlit(KT[136], Vs({ N((float)(1)) }), 1)), UNDEF);
HAND_928 = js_objlit(KT[137], Vs({ N((float)(1)), N(0.98f), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), N(0.5f) }), 5);
(void)b160(S(W[249]), S(W[732]), S(W[725]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), UP_921, js_objlit(KT[138], Vs({ N(0.1f), js_arr(Vs({ N(0.3f), N(0.1f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.95f), HAND_928, js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.1f), N(0.2f) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.4f), HAND_928, js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.9f), HAND_928, js_objlit(KT[140], Vs({ js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), N(0.51f) }), 3) }), 3), js_arr(Vs({ N(2.4f), HAND_928, js_objlit(KT[140], Vs({ js_arr(Vs({ N(0.05f), N(0.02f), N(0.35f) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N((-0.35f)) }), 3), N(0.49f) }), 3) }), 3), js_arr(Vs({ N(2.9f), HAND_928, js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.5f), UP_921, js_objlit(KT[141], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N((float)(4)), js_objlit(KT[136], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
(void)b160(S(W[733]), S(W[734]), S(W[725]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[142], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), UP_921, js_objlit(KT[143], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.55f), js_objlit(KT[121], Vs({ N(0.8f), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), N((float)(1)), N(0.7f) }), 7) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[118], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[142], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(1.24f), UP_921, js_objlit(KT[144], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(1.48f), TUCK_926, js_objlit(KT[129], Vs({ N((-0.35f)) }), 1) }), 3), js_arr(Vs({ N(1.86f), TUCK_926, js_objlit(KT[129], Vs({ N((-0.75f)) }), 1) }), 3), js_arr(Vs({ N(2.1f), js_objlit(KT[145], Vs({ N(0.95f), N((float)((-1))), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.24f), js_objlit(KT[146], Vs({ N(0.7f), N(0.2f), N((float)((-1))), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 5) }), 2) }), 10), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[270]), S(W[735]), S(W[725]), part75(), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[736]), S(W[737]), S(W[738]), part76(), UNDEF);
TOE_929 = js_objlit(KT[152], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), N((float)(2)), js_arr(Vs({ N(0.02f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b160(S(W[739]), S(W[740]), S(W[738]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[153], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.25f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.7f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), TOE_929, js_objlit(KT[125], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(2.3f), TOE_929, js_objlit(KT[125], Vs({ N((float)(4)) }), 1) }), 3), js_arr(Vs({ N(2.7f), js_objlit(KT[154], Vs({ N(0.9f), N((float)(4)), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(3.2f), js_objlit(KT[125], Vs({ N((float)(4)) }), 1) }), 2) }), 6), UNDEF);
HORSE_930 = js_objlit(KT[155], Vs({ N(0.66f), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), N(1.6f) }), 4);
(void)b160(S(W[741]), S(W[742]), S(W[743]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FISTS_922 }), 2), js_arr(Vs({ N(0.4f), HORSE_930, FISTS_922 }), 3), js_arr(Vs({ N(0.6f), HORSE_930, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.8f), HORSE_930, js_objlit(KT[157], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f) }), 4) }), 3), js_arr(Vs({ N(0.95f), HORSE_930, js_objlit(KT[158], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(1.2f), HORSE_930, js_objlit(KT[159], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)) }), 4) }), 3), js_arr(Vs({ N(1.55f), js_objlit(KT[153], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), N(0.6f) }), 6) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[160], Vs({ N(0.97f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.52f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.36f), N(0.05f) }), 3), N(0.6f), N(0.05f) }), 7) }), 2), js_arr(Vs({ N(2.25f), js_objlit(KT[103], Vs({ N(0.7f), N(0.25f), N(0.18f), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3) }), 5) }), 2), js_arr(Vs({ N(2.37f), js_objlit(KT[161], Vs({ N((float)(1)), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.5f) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.56f), js_objlit(KT[162], Vs({ N(0.85f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.12f), N(0.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.08f), N(0.86f), N(0.8f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N((-0.4f)) }), 3), N((-0.2f)), N(0.8f) }), 9) }), 2), js_arr(Vs({ N(2.9f), ({ V t_1037 = js_objlit(nullptr, nullptr, 0); js_put(t_1037, W[136], N(0.85f)); js_put(t_1037, W[89], N(0.15f)); js_put(t_1037, W[692], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_put(t_1037, W[87], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.25f) }), 3)); js_assign(t_1037, GUARD_920); t_1037; }) }), 2), js_arr(Vs({ N(3.1f), HORSE_930, GUARD_920, js_objlit(KT[125], Vs({ N(0.1f) }), 1) }), 4), js_arr(Vs({ N(3.7f), js_objlit(KT[83], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.2f)), N(0.55f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.2f)), N(0.55f) }), 3) }), 2) }), 2), js_arr(Vs({ N(4.1f), js_objlit(KT[163], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.25f)), N(0.5f) }), 3), N(0.4f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(4.6f) }), 1) }), 16), UNDEF);
FRONT_931 = js_objlit(KT[164], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.36f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((-0.3f)) }), 3), N(0.17f) }), 4);
(void)b160(S(W[744]), S(W[745]), S(W[743]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[165], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N(0.85f) }), 1), js_arr(Vs({ N(1.1f), FRONT_931, js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.12f), N((float)(0)), N(0.6f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.35f), FRONT_931, js_objlit(KT[166], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)), N(0.6f) }), 4) }), 3), js_arr(Vs({ N(1.6f), FRONT_931, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)) }), 3) }), 3), js_arr(Vs({ N(1.75f), FRONT_931, js_objlit(KT[166], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f), N(0.6f) }), 4) }), 3), js_arr(Vs({ N((float)(2)), FRONT_931, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f) }), 3) }), 3), js_arr(Vs({ N(2.25f), ({ V t_1038 = js_objlit(nullptr, nullptr, 0); js_put(t_1038, W[136], N(0.97f)); js_put(t_1038, W[692], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1038, W[87], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_1038, GUARD_920); js_put(t_1038, W[89], N((float)(0))); t_1038; }) }), 2), js_arr(Vs({ N(2.42f), js_objlit(KT[168], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.95f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3), N(0.8f) }), 8) }), 2), js_arr(Vs({ N(2.72f), js_objlit(KT[169], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.97f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.95f), ({ V t_1039 = js_objlit(nullptr, nullptr, 0); js_put(t_1039, W[136], N(0.97f)); js_put(t_1039, W[692], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1039, W[87], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_1039, GUARD_920); t_1039; }) }), 2), js_arr(Vs({ N(3.2f), HORSE_930, js_objlit(KT[170], Vs({ js_arr(Vs({ N(0.2f), N(0.85f), N(0.3f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.4f), HORSE_930, js_objlit(KT[171], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.8f) }), 5) }), 3), js_arr(Vs({ N(3.8f), HORSE_930, js_objlit(KT[172], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(4.2f) }), 1), js_arr(Vs({ N(4.6f), js_objlit(KT[165], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N((float)(5)) }), 1) }), 18), UNDEF);
(void)b160(S(W[746]), S(W[747]), S(W[743]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_920, js_objlit(KT[173], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.14f), GUARD_920, js_objlit(KT[174], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N(0.35f) }), 6) }), 3), js_arr(Vs({ N(0.32f), GUARD_920, js_objlit(KT[173], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.46f), GUARD_920, js_objlit(KT[175], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N((-0.5f)), N(0.4f) }), 7) }), 3), js_arr(Vs({ N(0.66f), GUARD_920, js_objlit(KT[176], Vs({ N(0.74f), N(0.1f), N((-0.12f)), N((-0.25f)), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(0.86f), GUARD_920, js_objlit(KT[176], Vs({ N(0.74f), N(0.1f), N(0.12f), N(0.25f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(1.02f), GUARD_920, js_objlit(KT[175], Vs({ N(0.95f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.1f), N(0.8f), N(0.45f) }), 3), N((-0.5f)), N(0.5f) }), 7) }), 3), js_arr(Vs({ N(1.3f), GUARD_920, js_objlit(KT[173], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3) }), 8), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[748]), S(W[749]), S(W[698]), js_mcall(b162(N((float)(1)), part81(), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[177], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[750]), S(W[751]), S(W[698]), js_mcall(b162(N(0.42f), part82(), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.84f), js_objlit(KT[180], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[752]), S(W[753]), S(W[698]), js_mcall(b162(N(0.4f), part83(), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), js_objlit(KT[182], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
RB_932 = js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), js_arr(Vs({ N(0.55f), N((-0.55f)), N(0.3f) }), 3) }), 2);
(void)b160(S(W[754]), S(W[501]), S(W[698]), js_mcall(b162(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), RB_932, js_objlit(KT[184], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.12f), RB_932, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.5f), RB_932, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.6f), RB_932, js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.95f), RB_932, js_objlit(KT[185], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3) }), 5), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), RB_932, js_objlit(KT[184], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
G1_933 = js_objlit(KT[186], Vs({ N(0.22f), N(0.12f), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N((-0.05f)), N((float)(0)), N((float)(0)) }), 3), N(0.93f) }), 6);
(void)b160(S(W[755]), S(W[756]), S(W[698]), b162(N(3.6f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), G1_933, js_objlit(KT[187], Vs({ N(0.5f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(0.5f), G1_933, js_objlit(KT[188], Vs({ N(0.25f), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.55f), G1_933, js_objlit(KT[188], Vs({ N(0.24f), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.05f), G1_933, js_objlit(KT[187], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.1f), G1_933, js_objlit(KT[187], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.6f), G1_933, js_objlit(KT[188], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.65f), G1_933, js_objlit(KT[188], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.15f), G1_933, js_objlit(KT[187], Vs({ N((-0.5f)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.2f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.35f), js_objlit(KT[189], Vs({ N((-0.5f)), N(0.22f), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(3.1f), js_objlit(KT[190], Vs({ N((-0.5f)), N((-1.2f)), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3) }), 4) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[191], Vs({ N((-0.5f)), N((-1.22f)), js_arr(Vs({ N((-0.05f)), N((float)(1)), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.05f), N((float)(0)) }), 3) }), 5) }), 2) }), 11), js_objlit(KT[125], Vs({ N((float)((-1))) }), 1)), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[757]), S(W[758]), S(W[698]), js_mcall(b162(N((float)(1)), part86(), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[118], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[759]), S(W[760]), S(W[698]), js_mcall(b162(N(0.5f), part87(), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(1)), js_objlit(KT[193], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[761]), S(W[762]), S(W[698]), js_mcall(js_mcall(b162(N(0.27f), part88(), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.54f), js_objlit(KT[195], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2) }), 1) })), W[297], M_map, 1, Vs({ js_fn(w164, nullptr, 0) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
CRAB_934 = js_objlit(KT[196], Vs({ N((float)(1)), N(0.32f), N((-0.12f)), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), N((float)(1)) }), 7);
HEADS_935 = js_objlit(KT[197], Vs({ N(0.5f), N(0.5f), N(0.97f), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), N((float)(1)) }), 6);
(void)b160(S(W[763]), S(W[764]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[118], Vs({ N(0.85f), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[198], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N(0.3f) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[118], Vs({ N(0.92f), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[199], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N((-0.3f)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[200], Vs({ N(0.6f), N(0.6f), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(1.25f), CRAB_934, js_objlit(KT[201], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(1.6f), CRAB_934, js_objlit(KT[201], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.5f) }), 3) }), 3), js_arr(Vs({ N(1.95f), CRAB_934, js_objlit(KT[201], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(2.3f), CRAB_934, js_objlit(KT[201], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(1.5f) }), 3) }), 3), js_arr(Vs({ N(2.6f), js_objlit(KT[202], Vs({ N(0.4f), N(0.1f), N(1.8f), N(0.4f), js_arr(Vs({ N(0.4f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N(0.2f), N(0.2f) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), HEADS_935, js_objlit(KT[203], Vs({ N((float)(2)), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.5f), HEADS_935, js_objlit(KT[204], Vs({ N(3.2f), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), N((float)(2)) }), 4) }), 3), js_arr(Vs({ N(4.2f), HEADS_935, js_objlit(KT[203], Vs({ N((float)(5)), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(4.5f), HEADS_935, js_objlit(KT[205], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.2f), HEADS_935, js_objlit(KT[205], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.6f), js_objlit(KT[206], Vs({ N(0.5f), N(0.4f), N((float)(0)), N((float)(5)), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N((float)(6)), js_objlit(KT[207], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(6.8f), js_objlit(KT[207], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(7.2f), js_objlit(KT[125], Vs({ N((float)(5)) }), 1) }), 2) }), 19), UNDEF);
W2_936 = js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3) }), 2);
(void)b160(S(W[765]), S(W[766]), S(W[743]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_920, js_objlit(KT[208], Vs({ N(0.9f), N(0.08f) }), 2) }), 3), js_arr(Vs({ N(0.3f), GUARD_920, js_objlit(KT[209], Vs({ N(0.8f), N(0.1f), N((-0.5f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.5f), js_objlit(KT[210], Vs({ N(0.98f), N(0.22f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N(0.5f) }), 3), js_arr(Vs({ N(0.5f), N((-0.2f)), N((-0.3f)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[211], Vs({ N(0.99f), N(0.5f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.75f), N(0.98f), N(0.15f) }), 3), N((-0.6f)), js_arr(Vs({ N(0.4f), N(0.2f), N(0.6f) }), 3), js_arr(Vs({ N(0.7f), N((-0.4f)), N((-0.3f)) }), 3), N(0.9f), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.9f), js_objlit(KT[212], Vs({ N(0.98f), N(0.95f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.5f), N(0.1f) }), 3), N((-0.2f)), js_arr(Vs({ N(0.5f), N((float)(0)), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.15f), GUARD_920, js_objlit(KT[173], Vs({ N(0.82f), N(1.08f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(1.7f), GUARD_920, js_objlit(KT[208], Vs({ N(0.9f), N(1.08f) }), 2) }), 3) }), 7), UNDEF);
(void)b160(S(W[341]), S(W[767]), S(W[743]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[213], Vs({ N((-0.5f)), N(0.2f) }), 2) }), 2), js_arr(Vs({ N(0.18f), js_objlit(KT[214], Vs({ N((-0.42f)), N(0.2f), N(0.2f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.35f) }), 3), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[215], Vs({ N((-0.28f)), N(0.2f), N(0.2f), N(0.86f), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[216], Vs({ N((-0.18f)), N(0.2f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[217], Vs({ N(0.12f), N(0.2f), N(0.8f), N((float)(1)), N((-0.35f)), js_arr(Vs({ N(0.1f), N(0.35f), N((-0.15f)) }), 3), js_arr(Vs({ N(0.06f), N(0.72f), N(0.92f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.1f)), N(0.6f) }), 3), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(1.08f), ({ V t_1042 = js_objlit(nullptr, nullptr, 0); js_put(t_1042, W[346], N(0.42f)); js_put(t_1042, W[89], N(0.2f)); js_put(t_1042, W[136], N(0.82f)); js_put(t_1042, W[692], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.2f) }), 3)); js_put(t_1042, W[87], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_assign(t_1042, GUARD_920); t_1042; }) }), 2), js_arr(Vs({ N(1.3f), ({ V t_1043 = js_objlit(nullptr, nullptr, 0); js_put(t_1043, W[346], N(0.45f)); js_put(t_1043, W[89], N(0.2f)); js_put(t_1043, W[136], N(0.7f)); js_put(t_1043, W[692], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3)); js_put(t_1043, W[87], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3)); js_assign(t_1043, GUARD_920); t_1043; }) }), 2), js_arr(Vs({ N(1.9f), js_objlit(KT[213], Vs({ N(0.45f), N(0.1f) }), 2) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[213], Vs({ N((-0.5f)), N((-0.1f)) }), 2) }), 2) }), 9), UNDEF);
(void)b160(S(W[768]), S(W[769]), S(W[743]), js_mcall(b162(N(1.2f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), HORSE_930, FISTS_922 }), 3), js_arr(Vs({ N(0.2f), HORSE_930, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.45f), HORSE_930, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.6f), HORSE_930, js_objlit(KT[166], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N((-0.05f)), N(0.55f) }), 3), N((-0.5f)), N(0.5f) }), 4) }), 3), js_arr(Vs({ N(0.8f), HORSE_930, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3), js_arr(Vs({ N(1.05f), HORSE_930, js_objlit(KT[167], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3) }), 6), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(2.4f), HORSE_930, FISTS_922 }), 3) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[770]), S(W[771]), S(W[725]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_924, js_objlit(KT[218], Vs({ N(0.3f) }), 1) }), 3), js_arr(Vs({ N(0.45f), UP_921, js_objlit(KT[219], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N(0.03f), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(0.68f), js_objlit(KT[220], Vs({ N(0.55f), N(0.36f), N(0.15f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[220], Vs({ N(0.55f), N(0.78f), N(0.32f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(1.2f), js_objlit(KT[221], Vs({ N(0.9f), N(0.98f), N(0.45f), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_925, js_objlit(KT[222], Vs({ N((float)(1)), N(0.45f) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1044 = js_objlit(nullptr, nullptr, 0); js_put(t_1044, W[694], N((float)(1))); js_put(t_1044, W[346], N(0.45f)); js_assign(t_1044, UP_921); js_put(t_1044, W[117], N(0.5f)); t_1044; }) }), 2), js_arr(Vs({ N(2.3f), js_objlit(KT[222], Vs({ N((float)(1)), N(0.45f) }), 2) }), 2), js_arr(Vs({ N(2.9f), js_objlit(KT[222], Vs({ N((float)(1)), N((float)(0)) }), 2) }), 2) }), 10), UNDEF);
(void)b160(S(W[772]), S(W[773]), S(W[725]), part94(), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[774]), S(W[775]), S(W[725]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.28f), DOWN_924 }), 2), js_arr(Vs({ N(0.42f), UP_921, js_objlit(KT[143], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.72f), UP_921, js_objlit(KT[223], Vs({ N(0.7f), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 7) }), 3), js_arr(Vs({ N(1.02f), js_objlit(KT[224], Vs({ N(0.3f), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.2f), ({ V t_1045 = js_objlit(nullptr, nullptr, 0); js_put(t_1045, W[136], N(0.04f)); js_put(t_1045, W[692], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1045, W[87], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_1045, UP_921); js_put(t_1045, W[117], N(0.5f)); t_1045; }) }), 2), js_arr(Vs({ N((float)(2)), ({ V t_1046 = js_objlit(nullptr, nullptr, 0); js_put(t_1046, W[136], N(0.04f)); js_put(t_1046, W[692], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1046, W[87], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_1046, UP_921); js_put(t_1046, W[117], N(0.5f)); t_1046; }) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[225], Vs({ N(0.6f), N(0.5f), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)) }), 1) }), 9), UNDEF);
(void)b160(S(W[776]), S(W[777]), S(W[706]), part96(), js_objlit(KT[97], Vs({ js_arr(Vs({ N(1.6f), N((float)(4)) }), 2) }), 1));
(void)b160(S(W[778]), S(W[779]), S(W[706]), part97(), js_objlit(KT[97], Vs({ js_arr(Vs({ N(1.6f), N((float)(3)) }), 2) }), 1));
(void)b160(S(W[780]), S(W[781]), S(W[706]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), ({ V t_1047 = js_objlit(nullptr, nullptr, 0); js_put(t_1047, W[136], N(0.84f)); js_assign(t_1047, W2_936); js_put(t_1047, W[690], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1047, W[691], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); t_1047; }) }), 2), js_arr(Vs({ N(0.1f), js_objlit(KT[230], Vs({ N((float)(1)), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[231], Vs({ N(0.96f), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), N(0.8f) }), 4) }), 2), js_arr(Vs({ N(0.5f), ({ V t_1048 = js_objlit(nullptr, nullptr, 0); js_put(t_1048, W[136], N(0.84f)); js_assign(t_1048, W2_936); js_put(t_1048, W[690], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1048, W[691], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1048, W[117], N(0.5f)); t_1048; }) }), 2) }), 4), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[782]), S(W[430]), S(W[706]), part99(), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[783]), S(W[784]), S(W[706]), part100(), js_objlit(KT[114], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[510]), S(W[785]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), W2_936, js_objlit(KT[239], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.18f), W2_936, js_objlit(KT[240], Vs({ N(0.84f), N(0.6f), js_arr(Vs({ N(0.6f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 6) }), 3), js_arr(Vs({ N(0.42f), W2_936, js_objlit(KT[239], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3) }), 3), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
GTR_937 = ({ V t_1049 = js_objlit(nullptr, nullptr, 0); js_put(t_1049, W[690], js_arr(Vs({ N(0.62f), N((-0.02f)), N(0.45f) }), 3)); js_assign(t_1049, W2_936); js_put(t_1049, W[87], js_arr(Vs({ N(0.3f), N((float)(0)), N(0.1f) }), 3)); t_1049; });
(void)b160(S(W[786]), S(W[787]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GTR_937, js_objlit(KT[241], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.12f), GTR_937, js_objlit(KT[241], Vs({ N(0.84f), N((-0.05f)), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.24f), GTR_937, js_objlit(KT[242], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.36f), GTR_937, js_objlit(KT[242], Vs({ N(0.8f), N(0.15f), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.6f), GTR_937, js_objlit(KT[243], Vs({ N(0.78f), N((-0.4f)), js_arr(Vs({ N(0.5f), N(0.75f), N(0.2f) }), 3), N(0.1f), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 3), js_arr(Vs({ N(0.84f), GTR_937, js_objlit(KT[242], Vs({ N(0.8f), N(0.2f), js_arr(Vs({ N((-0.02f)), N((-0.7f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N((float)(1)), GTR_937, js_objlit(KT[241], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3) }), 7), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[788]), S(W[789]), S(W[698]), part103(), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
(void)b160(S(W[790]), S(W[791]), S(W[698]), js_mcall(b162(N(0.9f), part104(), UNDEF), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(1.8f), js_objlit(KT[247], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 1) })), js_objlit(KT[88], Vs({ N((float)(1)) }), 1));
FLAT_938 = js_objlit(KT[248], Vs({ N(0.23f), N(0.97f), N((float)(1)) }), 3);
(void)b160(S(W[792]), S(W[793]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FLAT_938, js_objlit(KT[249], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((-0.4f)) }), 6) }), 3), js_arr(Vs({ N(0.25f), FLAT_938, js_objlit(KT[250], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3), N((-0.3f)) }), 7) }), 3), js_arr(Vs({ N(0.5f), FLAT_938, js_objlit(KT[251], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N((-0.2f)) }), 8) }), 3), js_arr(Vs({ N(0.75f), FLAT_938, js_objlit(KT[252], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), N((-0.1f)) }), 7) }), 3), js_arr(Vs({ N((float)(1)), FLAT_938, js_objlit(KT[249], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)) }), 6) }), 3), js_arr(Vs({ N(1.25f), FLAT_938, js_objlit(KT[253], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), N(0.1f) }), 6) }), 3), js_arr(Vs({ N(1.5f), FLAT_938, js_objlit(KT[251], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N(0.2f) }), 8) }), 3), js_arr(Vs({ N(1.75f), FLAT_938, js_objlit(KT[254], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), N(0.3f) }), 5) }), 3), js_arr(Vs({ N((float)(2)), FLAT_938, js_objlit(KT[249], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N(0.4f) }), 6) }), 3), js_arr(Vs({ N(2.5f), js_objlit(KT[255], Vs({ N(0.4f), N(0.6f), N(0.15f), N(0.4f), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[132], Vs({ N(0.3f) }), 1) }), 2), js_arr(Vs({ N(3.6f), js_objlit(KT[132], Vs({ N((-0.4f)) }), 1) }), 2) }), 12), UNDEF);
BACK_939 = js_objlit(KT[256], Vs({ N((-0.23f)), N(0.45f), N((float)(0)), N((float)(1)), js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3) }), 5);
(void)b160(S(W[794]), S(W[795]), S(W[698]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[142], Vs({ N(0.7f), N(0.4f), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[257], Vs({ N(0.3f), N(0.4f), N(0.1f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.7f), BACK_939, js_objlit(KT[258], Vs({ N(0.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.6f), BACK_939, js_objlit(KT[258], Vs({ N(3.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N((float)(3)), js_objlit(KT[259], Vs({ N(0.3f), N(0.4f), N(3.15f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[103], Vs({ N(0.7f), N(0.3f), N((float)(3)), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(3.7f), ({ V t_1050 = js_objlit(nullptr, nullptr, 0); js_put(t_1050, W[89], N((float)(3))); js_put(t_1050, W[690], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1050, W[691], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1050, W[689], N((-0.14f))); js_assign(t_1050, W2_936); t_1050; }) }), 2), js_arr(Vs({ N(4.4f), ({ V t_1051 = js_objlit(nullptr, nullptr, 0); js_put(t_1051, W[89], N((float)(3))); js_put(t_1051, W[690], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1051, W[691], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1051, W[689], N((-0.14f))); js_assign(t_1051, W2_936); t_1051; }) }), 2), js_arr(Vs({ N(4.8f), js_objlit(KT[125], Vs({ N((float)(3)) }), 1) }), 2) }), 9), UNDEF);
made_940 = js_objlit(nullptr, nullptr, 0);


set(js_global("window"), W[801], js_objlit(KT[260], Vs({ STAND_914, M_916, js_fn(w172, nullptr, 0), dance_941, flip_917 }), 5), &C[595]);

}
/* mix, avatar-body.js:6 */
static float b178(float a_1117, float b_1118, float k_1119) {
return (a_1117 + ((b_1118 - a_1117) * k_1119));
}
static V w178(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b178((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* sizes, avatar-body.js:12 */
static V b187(V av_1136) {
V b_1137 = get(av_1136, W[358], &C[596]); (void)b_1137;
V tall_1138 = get(b_1137, W[27], &C[597]); (void)tall_1138;
bool woman_1139 = eq(get(b_1137, W[356], &C[598]), N((float)(1))); (void)woman_1139;
float broad_1140 = b178(0.72f, 1.34f, num(get(b_1137, W[28], &C[599]))); (void)broad_1140;
float leg_1141 = ((float)(3) * b178(0.5f, 1.42f, num(tall_1138))); (void)leg_1141;
float torso_1142 = ((float)(2) * b178(0.74f, 1.24f, num(tall_1138))); (void)torso_1142;
float head_1143 = b178(1.08f, 1.5f, num(get(get(av_1136, W[246], &C[600]), W[26], &C[601]))); (void)head_1143;
return js_objlit(KT[261], Vs({ B(woman_1139), N(broad_1140), N(leg_1141), N(torso_1142), N(head_1143), N(mx((2.62f * b178(0.72f, 1.26f, num(tall_1138))), ((head_1143 * (float)(2)) + 0.75f))), N(0.16f), N((((woman_1139) ? 0.68f : 0.84f) * broad_1140)), N((((woman_1139) ? 0.4f : 0.34f) * broad_1140)), N(0.24f), ((woman_1139) ? js_arr(Vs({ N(0.74f), N(0.56f), N(0.66f), N(0.7f) }), 4) : js_arr(Vs({ N(0.62f), N(0.62f), N(0.78f), N(0.86f) }), 4)), N(broad_1140), N(b178(0.86f, 1.16f, num(get(b_1137, W[28], &C[602])))) }), 13);
return UNDEF;
}
static V w187(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b187((n > 0 ? A[0] : UNDEF))); }
/* sub, avatar-body.js:7 */
static V b181(V a_1124, V b_1125) {
return js_arr(Vs({ N((num(idx(a_1124, 0)) - num(idx(b_1125, 0)))), N((num(idx(a_1124, 1)) - num(idx(b_1125, 1)))), N((num(idx(a_1124, 2)) - num(idx(b_1125, 2)))) }), 3);
}
static V w181(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b181((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* len, avatar-body.js:7 */
static float b183(V a_1128) {
return hyp(num(idx(a_1128, 0)), num(idx(a_1128, 1)), num(idx(a_1128, 2)));
}
static V w183(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b183((n > 0 ? A[0] : UNDEF))); }
/* unit, avatar-body.js:8 */
static V b184(V a_1129, V or_1130) {
if (or_1130.t == T_UNDEF) or_1130 = js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3); float l_1131 = b183(a_1129); (void)l_1131;
return (((l_1131 < 0.00001f)) ? or_1130 : js_arr(Vs({ N((num(idx(a_1129, 0)) / l_1131)), N((num(idx(a_1129, 1)) / l_1131)), N((num(idx(a_1129, 2)) / l_1131)) }), 3));
return UNDEF;
}
static V w184(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b184((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* add, avatar-body.js:7 */
static V b180(V a_1121, V b_1122, float k_1123) {
return js_arr(Vs({ js_add(idx(a_1121, 0), (num(idx(b_1122, 0)) * k_1123)), js_add(idx(a_1121, 1), (num(idx(b_1122, 1)) * k_1123)), js_add(idx(a_1121, 2), (num(idx(b_1122, 2)) * k_1123)) }), 3);
}
static V w180(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b180((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* dot, avatar-body.js:7 */
static float b182(V a_1126, V b_1127) {
return (((num(idx(a_1126, 0)) * num(idx(b_1127, 0))) + (num(idx(a_1126, 1)) * num(idx(b_1127, 1)))) + (num(idx(a_1126, 2)) * num(idx(b_1127, 2))));
}
static V w182(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b182((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cross, avatar-body.js:8 */
static V b185(V a_1132, V b_1133) {
return js_arr(Vs({ N(((num(idx(a_1132, 1)) * num(idx(b_1133, 2))) - (num(idx(a_1132, 2)) * num(idx(b_1133, 1))))), N(((num(idx(a_1132, 2)) * num(idx(b_1133, 0))) - (num(idx(a_1132, 0)) * num(idx(b_1133, 2))))), N(((num(idx(a_1132, 0)) * num(idx(b_1133, 1))) - (num(idx(a_1132, 1)) * num(idx(b_1133, 0))))) }), 3);
}
static V w185(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b185((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bend, avatar-body.js:21 */
static V b189(V a_1145, V t_1146, float l_1147, V pole_1148) {
V v_1149 = b181(t_1146, a_1145); (void)v_1149;
float d_1150 = b183(v_1149); (void)d_1150;
if (((d_1150 > (1.995f * l_1147)))) { v_1149 = b184(v_1149, UNDEF);
t_1146 = b180(a_1145, v_1149, (1.995f * l_1147));
d_1150 = (1.995f * l_1147); }
v_1149 = b184(v_1149, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3));
V p_1151 = b180(pole_1148, v_1149, (-b182(pole_1148, v_1149))); (void)p_1151;
p_1151 = b184(p_1151, b184(b185(v_1149, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)));
return js_arr(Vs({ b180(b180(a_1145, v_1149, (d_1150 / (float)(2))), p_1151, sqrtf(mx((float)(0), ((l_1147 * l_1147) - ((d_1150 * d_1150) / (float)(4)))))), t_1146 }), 2);
return UNDEF;
}
static V w189(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b189((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* cl, avatar-body.js:6 */
static float b177(float v_1114, float a_1115, float b_1116) {
return (((v_1114 < a_1115)) ? a_1115 : (((v_1114 > b_1116)) ? b_1116 : v_1114));
}
static V w177(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b177((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* rest, avatar-body.js:44 */
static V b191(V i_1198, V D_1199) {
return ((eq(i_1198, HEAD_1069)) ? N((num(get(D_1199, W[510], &C[646])) * 1.02f)) : ((eq(i_1198, HIP_1067)) ? N(0.42f) : ((eq(i_1198, CHEST_1068)) ? N(0.5f) : (((eq(i_1198, HL_1074)) || (eq(i_1198, HR_1075))) ? N(0.24f) : (((eq(i_1198, FL_1080)) || (eq(i_1198, FR_1081))) ? get(D_1199, W[808], &C[647]) : N((((eq(i_1198, SL_1070)) || (eq(i_1198, SR_1071))) ? 0.32f : 0.2f)))))));
}
static V w191(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b191((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* place, avatar-body.js:25 */
static V b190(V P_1152, V D_1153) {
V hip_1154 = js_arr(Vs({ N((num(get(P_1152, W[219], &C[603])) * num(get(D_1153, W[803], &C[604])))), js_add((num(get(P_1152, W[136], &C[605])) * num(get(D_1153, W[803], &C[606]))), get(D_1153, W[808], &C[607])), N((num(get(P_1152, W[702], &C[608])) * num(get(D_1153, W[803], &C[609])))) }), 3); (void)hip_1154;
float cb_1155 = cosf(num(get(P_1152, W[689], &C[610]))); (void)cb_1155;
float sb_1156 = sinf(num(get(P_1152, W[689], &C[611]))); (void)sb_1156;
float cs_1157 = cosf(num(get(P_1152, W[356], &C[612]))); (void)cs_1157;
float ss_1158 = sinf(num(get(P_1152, W[356], &C[613]))); (void)ss_1158;
V up_1159 = js_arr(Vs({ N(ss_1158), N((cs_1157 * cb_1155)), N((cs_1157 * sb_1156)) }), 3); (void)up_1159;
V r_1160 = js_arr(Vs({ N(cosf(num(get(P_1152, W[101], &C[614])))), N((float)(0)), N((-sinf(num(get(P_1152, W[101], &C[615]))))) }), 3); (void)r_1160;
r_1160 = b184(b180(r_1160, up_1159, (-b182(r_1160, up_1159))), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3));
V f_1161 = b185(r_1160, up_1159); (void)f_1161;
V chest_1162 = b180(hip_1154, up_1159, num(get(D_1153, W[804], &C[616]))); (void)chest_1162;
V q_1163 = js_newarr(N((float)(16))); (void)q_1163;
V t_1460 = get(P_1152, W[343], &C[617]); V nod_1164 = idx(t_1460, 0); (void)nod_1164; V tilt_1165 = idx(t_1460, 1); (void)tilt_1165; V turn_1166 = idx(t_1460, 2); (void)turn_1166;
V hu_1167 = ({ auto a_1461 = b180(up_1159, f_1161, tanf(b177(num(nod_1164), (-1.2f), 1.2f))); auto a_1462 = r_1160; auto a_1463 = tanf(b177(num(tilt_1165), (-1.2f), 1.2f)); b180(a_1461, a_1462, a_1463); }); (void)hu_1167;
hu_1167 = b184(hu_1167, UNDEF);
V hf_1168 = b180(f_1161, r_1160, tanf(b177(num(turn_1166), (-1.3f), 1.3f))); (void)hf_1168;
hf_1168 = b184(b180(hf_1168, hu_1167, (-b182(hf_1168, hu_1167))), f_1161);
setidx(q_1163, HIP_1067, hip_1154);
setidx(q_1163, CHEST_1068, chest_1162);
setidx(q_1163, HEAD_1069, b180(chest_1162, hu_1167, num(js_add(get(D_1153, W[199], &C[618]), get(D_1153, W[510], &C[619])))));
setidx(q_1163, NOSE_1082, b180(idx(q_1163, HEAD_1069), hf_1168, num(get(D_1153, W[510], &C[620]))));
{ V l_1464 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_1464.t != T_OBJ || l_1464.o->kind != K_ARR) js_bad("for of"); else for (int i_1465 = 0; i_1465 < l_1464.o->n; i_1465++) { V m_1181 = l_1464.o->v[i_1465]; (void)m_1181; { int s_1182 = (tru(m_1181) ? 1 : (-1)); (void)s_1182;
V a_1183 = (tru(m_1181) ? get(P_1152, W[691], &C[621]) : get(P_1152, W[690], &C[622])); (void)a_1183;
V g_1184 = (tru(m_1181) ? get(P_1152, W[87], &C[623]) : get(P_1152, W[692], &C[624])); (void)g_1184;
V sh_1185 = b180(b180(chest_1162, up_1159, (-0.24f)), r_1160, ((float)(s_1182) * num(get(D_1153, W[806], &C[625])))); (void)sh_1185;
V hj_1186 = b180(hip_1154, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3), ((float)(s_1182) * num(get(D_1153, W[807], &C[626])))); (void)hj_1186;
V pole_1187 = b180(b180(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1161, (-0.7f)), r_1160, ((float)(s_1182) * 0.7f)); (void)pole_1187;
({ V t_1467 = pole_1187; auto t_1468 = 1; auto t_1469 = (num(idx(t_1467, t_1468)) - 0.25f); setidx(t_1467, t_1468, val(t_1469)); (void)0; });
V t_1470 = b189(sh_1185, b180(b180(b180(sh_1185, r_1160, (((float)(s_1182) * num(idx(a_1183, 0))) * num(get(D_1153, W[805], &C[627])))), up_1159, (num(idx(a_1183, 1)) * num(get(D_1153, W[805], &C[628])))), f_1161, (num(idx(a_1183, 2)) * num(get(D_1153, W[805], &C[629])))), (num(get(D_1153, W[805], &C[630])) / (float)(2)), pole_1187); V e_1188 = idx(t_1470, 0); (void)e_1188; V h_1189 = idx(t_1470, 1); (void)h_1189;
V t_1471 = b189(hj_1186, js_arr(Vs({ N(((float)(s_1182) * ((num(idx(g_1184, 0)) * num(get(D_1153, W[803], &C[631]))) + (float)((((num(idx(g_1184, 0)) > (float)(0))) ? 0 : 0))))), js_add((num(idx(g_1184, 1)) * num(get(D_1153, W[803], &C[632]))), get(D_1153, W[808], &C[633])), N((num(idx(g_1184, 2)) * num(get(D_1153, W[803], &C[634])))) }), 3), (num(get(D_1153, W[803], &C[635])) / (float)(2)), js_arr(Vs({ N(((float)(s_1182) * num(js_add(0.22f, get(P_1152, W[693], &C[636]))))), N((float)(0)), N((float)(1)) }), 3)); V k_1190 = idx(t_1471, 0); (void)k_1190; V a2_1191 = idx(t_1471, 1); (void)a2_1191;
setidx(q_1163, js_add(SL_1070, m_1181), sh_1185);
setidx(q_1163, js_add(EL_1072, m_1181), e_1188);
setidx(q_1163, js_add(HL_1074, m_1181), h_1189);
setidx(q_1163, js_add(PL_1076, m_1181), hj_1186);
setidx(q_1163, js_add(KL_1078, m_1181), k_1190);
setidx(q_1163, js_add(FL_1080, m_1181), a2_1191); } } }
V c_1169 = js_arr(Vs({ N((float)(0)), js_add(js_add(get(D_1153, W[808], &C[637]), (num(get(D_1153, W[803], &C[638])) * num(get(P_1152, W[136], &C[639])))), (0.3f * num(get(D_1153, W[804], &C[640])))), N((float)(0)) }), 3); (void)c_1169;
float ap_1170 = (num(get(P_1152, W[703], &C[641])) * TAU_1054); (void)ap_1170;
float ao_1171 = (num(get(P_1152, W[694], &C[642])) * TAU_1054); (void)ao_1171;
float ay_1172 = (num(get(P_1152, W[89], &C[643])) * TAU_1054); (void)ay_1172;
float cp_1173 = cosf(ap_1170); (void)cp_1173;
float sp_1174 = sinf(ap_1170); (void)sp_1174;
float co_1175 = cosf(ao_1171); (void)co_1175;
float so_1176 = sinf(ao_1171); (void)so_1176;
float cy_1177 = cosf(ay_1172); (void)cy_1177;
float sy_1178 = sinf(ay_1172); (void)sy_1178;
float low_1179 = 1000000000.f; (void)low_1179;
float reach_1180 = 1000000000.f; (void)reach_1180;
{ int i_1192 = 0; (void)i_1192; for (; ((i_1192 < 16)); i_1192++) { V t_1472 = idx(q_1163, i_1192); V x_1193 = idx(t_1472, 0); (void)x_1193; V y_1194 = idx(t_1472, 1); (void)y_1194; V z_1195 = idx(t_1472, 2); (void)z_1195;
y_1194 = val((num(y_1194) - num(idx(c_1169, 1))));
{ auto t_1473 = ((num(y_1194) * cp_1173) - (num(z_1195) * sp_1174)); auto t_1474 = ((num(y_1194) * sp_1174) + (num(z_1195) * cp_1173)); y_1194 = val(t_1473); z_1195 = val(t_1474); }
{ auto t_1475 = ((num(x_1193) * co_1175) + (num(y_1194) * so_1176)); auto t_1476 = (((-num(x_1193)) * so_1176) + (num(y_1194) * co_1175)); x_1193 = val(t_1475); y_1194 = val(t_1476); }
{ auto t_1477 = ((num(x_1193) * cy_1177) + (num(z_1195) * sy_1178)); auto t_1478 = (((-num(x_1193)) * sy_1178) + (num(z_1195) * cy_1177)); x_1193 = val(t_1477); z_1195 = val(t_1478); }
setidx(q_1163, i_1192, js_arr(Vs({ js_add(x_1193, ((num(get(P_1152, W[346], &C[644])) * num(get(D_1153, W[803], &C[645]))) * 1.2f)), js_add(y_1194, idx(c_1169, 1)), z_1195 }), 3));
if (((((eq(N((float)(i_1192)), HL_1074)) || (eq(N((float)(i_1192)), HR_1075))) || (eq(N((float)(i_1192)), EL_1072))) || (eq(N((float)(i_1192)), ER_1073)))) { reach_1180 = mn(reach_1180, (num(idx(idx(q_1163, i_1192), 1)) - num(b191(N((float)(i_1192)), D_1153)))); } else { if ((!eq(N((float)(i_1192)), NOSE_1082))) { low_1179 = mn(low_1179, (num(idx(idx(q_1163, i_1192), 1)) - num(b191(N((float)(i_1192)), D_1153)))); } } } }
low_1179 = mn(low_1179, b178(low_1179, reach_1180, num(get(P_1152, W[216], &C[648]))));
{ V l_1479 = js_arr(Vs({ EL_1072, ER_1073, HL_1074, HR_1075 }), 4); if (l_1479.t != T_OBJ || l_1479.o->kind != K_ARR) js_bad("for of"); else for (int i_1480 = 0; i_1480 < l_1479.o->n; i_1480++) { V i_1196 = l_1479.o->v[i_1480]; (void)i_1196; { setidx(idx(q_1163, i_1196), 1, val(mx(num(idx(idx(q_1163, i_1196), 1)), num(js_add(low_1179, b191(i_1196, D_1153)))))); } } }
{ V l_1482 = q_1163; if (l_1482.t != T_OBJ || l_1482.o->kind != K_ARR) js_bad("for of"); else for (int i_1483 = 0; i_1483 < l_1482.o->n; i_1483++) { V v_1197 = l_1482.o->v[i_1483]; (void)v_1197; { ({ V t_1485 = v_1197; auto t_1486 = 1; auto t_1487 = (num(idx(t_1485, t_1486)) - low_1179); setidx(t_1485, t_1486, val(t_1487)); (void)0; }); } } }
return q_1163;
return UNDEF;
}
static V w190(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b190((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:48 */
static float b194(V *E, V v_1206, V i_1207) {
return b178(num(idx(idx(E[0], E[1]), i_1207)), num(v_1206), num(E[2]));
}
static V w194(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b194(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* between, avatar-body.js:48 */
static V b193(V a_1201, V b_1202, V k_1203) {
V o_1204 = js_objlit(nullptr, nullptr, 0); (void)o_1204;
{ V l_1488 = js_keys(b_1202); for (int i_1489 = 0; i_1489 < l_1488.o->n; i_1489++) { V n_1205 = l_1488.o->v[i_1489]; (void)n_1205; { setidx(o_1204, n_1205, ((eq(S(js_typeof(idx(b_1202, n_1205))), S(W[696]))) ? N(b178(num(idx(a_1201, n_1205)), num(idx(b_1202, n_1205)), num(k_1203))) : ((({ V t_1490 = idx(b_1202, n_1205); t_1490.t == T_OBJ && t_1490.o->kind == K_ARR; })) ? js_mcall(idx(b_1202, n_1205), W[297], M_map, 1, Vs({ js_fn(w194, Vs({ a_1201, n_1205, k_1203 }), 3) })) : idx(b_1202, n_1205)))); } } }
return o_1204;
return UNDEF;
}
static V w193(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b193((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* soft, avatar-body.js:6 */
static float b179(float k_1120) {
return ((k_1120 * k_1120) * ((float)(3) - ((float)(2) * k_1120)));
}
static V w179(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b179((n > 0 ? num(A[0]) : NAN))); }
/* heart, avatar-body.js:45 */
static float b192(V q_1200) {
return (num(js_add(idx(idx(q_1200, HIP_1067), 1), idx(idx(q_1200, CHEST_1068), 1))) / (float)(2));
}
static V w192(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b192((n > 0 ? A[0] : UNDEF))); }
/* at, avatar-body.js:49 */
static V b195(V M_1208, float t_1209, V D_1210, V carry_1211) {
V K_1212 = get(M_1208, W[700], &C[649]); (void)K_1212;
V end_1213 = get(idx(K_1212, (js_len(K_1212) - (float)(1))), W[253], &C[650]); (void)end_1213;
int i_1214 = 0; (void)i_1214;
while (((((float)(i_1214) < (js_len(K_1212) - (float)(2)))) && ((num(get(idx(K_1212, (i_1214 + 1)), W[253], &C[651])) <= t_1209)))) { (void)i_1214++; }
V a_1215 = idx(K_1212, i_1214); (void)a_1215;
V b_1216 = ({ auto t_1491 = idx(K_1212, (i_1214 + 1)); tru(t_1491) ? t_1491 : a_1215; }); (void)b_1216;
float k_1217 = b177(((t_1209 - num(get(a_1215, W[253], &C[652]))) / mx(0.0001f, (num(get(b_1216, W[253], &C[653])) - num(get(a_1215, W[253], &C[654]))))), (float)(0), (float)(1)); (void)k_1217;
V P_1218 = b193(a_1215, b_1216, N((tru(get(a_1215, W[695], &C[655])) ? k_1217 : b179(k_1217)))); (void)P_1218;
if ((tru(carry_1211) && (eq(get(M_1208, W[360], &C[656]), S(W[704]))))) { set(P_1218, W[691], js_arr(Vs({ js_add(idx(get(P_1218, W[691], &C[657]), 0), 0.24f), js_add(idx(get(P_1218, W[691], &C[658]), 1), 0.6f), js_add(idx(get(P_1218, W[691], &C[659]), 2), 0.42f) }), 3), &C[660]);
if (((num(carry_1211) > (float)(1)))) { set(P_1218, W[691], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[661]);
set(P_1218, W[690], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[662]); } }
V q_1219 = b190(P_1218, D_1210); (void)q_1219;
if (tru(get(a_1215, W[348], &C[663]))) { int i0_1220 = i_1214; (void)i0_1220;
int i1_1221 = (i_1214 + 1); (void)i1_1221;
while ((((i0_1220 > 0)) && tru(get(idx(K_1212, (i0_1220 - 1)), W[348], &C[664])))) { (void)i0_1220--; }
while (((((float)(i1_1221) < (js_len(K_1212) - (float)(1)))) && tru(get(idx(K_1212, i1_1221), W[348], &C[665])))) { (void)i1_1221++; }
V t0_1222 = get(idx(K_1212, i0_1220), W[253], &C[666]); (void)t0_1222;
V t1_1223 = get(idx(K_1212, i1_1221), W[253], &C[667]); (void)t1_1223;
float u_1224 = ((t_1209 - num(t0_1222)) / (num(t1_1223) - num(t0_1222))); (void)u_1224;
float y0_1225 = b192(b190(idx(K_1212, i0_1220), D_1210)); (void)y0_1225;
float y1_1226 = b192(b190(idx(K_1212, i1_1221), D_1210)); (void)y1_1226;
float y_1227 = ((b178(y0_1225, y1_1226, u_1224) + ((((float)(G_1055) / (float)(2)) * (t_1209 - num(t0_1222))) * (num(t1_1223) - t_1209))) - b192(q_1219)); (void)y_1227;
{ V l_1492 = q_1219; if (l_1492.t != T_OBJ || l_1492.o->kind != K_ARR) js_bad("for of"); else for (int i_1493 = 0; i_1493 < l_1492.o->n; i_1493++) { V v_1228 = l_1492.o->v[i_1493]; (void)v_1228; { ({ V t_1495 = v_1228; auto t_1496 = 1; auto t_1497 = js_add(idx(t_1495, t_1496), y_1227); setidx(t_1495, t_1496, t_1497); (void)0; }); } } } }
return js_objlit(KT[262], Vs({ q_1219, P_1218, B((t_1209 >= num(end_1213))) }), 3);
return UNDEF;
}
static V w195(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b195((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* BONES, avatar-body.js:60 */
static V b196(V D_1229) {
return js_arr(Vs({ js_arr(Vs({ HIP_1067, CHEST_1068, get(D_1229, W[804], &C[673]) }), 3), js_arr(Vs({ CHEST_1068, HEAD_1069, js_add(get(D_1229, W[199], &C[674]), get(D_1229, W[510], &C[675])) }), 3), js_arr(Vs({ HEAD_1069, NOSE_1082, get(D_1229, W[510], &C[676]) }), 3), js_arr(Vs({ SL_1070, SR_1071, N(((float)(2) * num(get(D_1229, W[806], &C[677])))) }), 3), js_arr(Vs({ CHEST_1068, SL_1070, N(hyp(0.24f, num(get(D_1229, W[806], &C[678])))) }), 3), js_arr(Vs({ CHEST_1068, SR_1071, N(hyp(0.24f, num(get(D_1229, W[806], &C[679])))) }), 3), js_arr(Vs({ PL_1076, PR_1077, N(((float)(2) * num(get(D_1229, W[807], &C[680])))) }), 3), js_arr(Vs({ HIP_1067, PL_1076, get(D_1229, W[807], &C[681]) }), 3), js_arr(Vs({ HIP_1067, PR_1077, get(D_1229, W[807], &C[682]) }), 3), js_arr(Vs({ CHEST_1068, PL_1076, N(hyp(num(get(D_1229, W[804], &C[683])), num(get(D_1229, W[807], &C[684])))) }), 3), js_arr(Vs({ CHEST_1068, PR_1077, N(hyp(num(get(D_1229, W[804], &C[685])), num(get(D_1229, W[807], &C[686])))) }), 3), js_arr(Vs({ HIP_1067, SL_1070, N(hyp((num(get(D_1229, W[804], &C[687])) - 0.24f), num(get(D_1229, W[806], &C[688])))) }), 3), js_arr(Vs({ HIP_1067, SR_1071, N(hyp((num(get(D_1229, W[804], &C[689])) - 0.24f), num(get(D_1229, W[806], &C[690])))) }), 3), js_arr(Vs({ SL_1070, EL_1072, N((num(get(D_1229, W[805], &C[691])) / (float)(2))) }), 3), js_arr(Vs({ SR_1071, ER_1073, N((num(get(D_1229, W[805], &C[692])) / (float)(2))) }), 3), js_arr(Vs({ EL_1072, HL_1074, N((num(get(D_1229, W[805], &C[693])) / (float)(2))) }), 3), js_arr(Vs({ ER_1073, HR_1075, N((num(get(D_1229, W[805], &C[694])) / (float)(2))) }), 3), js_arr(Vs({ PL_1076, KL_1078, N((num(get(D_1229, W[803], &C[695])) / (float)(2))) }), 3), js_arr(Vs({ PR_1077, KR_1079, N((num(get(D_1229, W[803], &C[696])) / (float)(2))) }), 3), js_arr(Vs({ KL_1078, FL_1080, N((num(get(D_1229, W[803], &C[697])) / (float)(2))) }), 3), js_arr(Vs({ KR_1079, FR_1081, N((num(get(D_1229, W[803], &C[698])) / (float)(2))) }), 3), js_arr(Vs({ SL_1070, HEAD_1069, N(hyp(num(js_add(js_add(get(D_1229, W[199], &C[699]), get(D_1229, W[510], &C[700])), 0.24f)), num(get(D_1229, W[806], &C[701])))) }), 3), js_arr(Vs({ SR_1071, HEAD_1069, N(hyp(num(js_add(js_add(get(D_1229, W[199], &C[702]), get(D_1229, W[510], &C[703])), 0.24f)), num(get(D_1229, W[806], &C[704])))) }), 3), js_arr(Vs({ CHEST_1068, NOSE_1082, N(hyp(num(js_add(get(D_1229, W[199], &C[705]), get(D_1229, W[510], &C[706]))), num(get(D_1229, W[510], &C[707])))) }), 3) }), 24);
}
static V w196(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b196((n > 0 ? A[0] : UNDEF))); }
/* APART, avatar-body.js:61 */
static V b197(V D_1230) {
return js_arr(Vs({ js_arr(Vs({ HL_1074, SL_1070, N(0.5f) }), 3), js_arr(Vs({ HR_1075, SR_1071, N(0.5f) }), 3), js_arr(Vs({ FL_1080, PL_1076, N((num(get(D_1230, W[803], &C[710])) * 0.8f)) }), 3), js_arr(Vs({ FR_1081, PR_1077, N((num(get(D_1230, W[803], &C[711])) * 0.8f)) }), 3), js_arr(Vs({ KL_1078, KR_1079, N(0.3f) }), 3), js_arr(Vs({ HEAD_1069, HIP_1067, N(((num(get(D_1230, W[804], &C[712])) * 0.9f) + (num(get(D_1230, W[510], &C[713])) * 0.5f))) }), 3), js_arr(Vs({ KL_1078, CHEST_1068, N((num(get(D_1230, W[804], &C[714])) * 1.1f)) }), 3), js_arr(Vs({ KR_1079, CHEST_1068, N((num(get(D_1230, W[804], &C[715])) * 1.1f)) }), 3), js_arr(Vs({ HL_1074, HEAD_1069, js_add(get(D_1230, W[510], &C[716]), 0.2f) }), 3), js_arr(Vs({ HR_1075, HEAD_1069, js_add(get(D_1230, W[510], &C[717]), 0.2f) }), 3), js_arr(Vs({ NOSE_1082, HIP_1067, N((num(get(D_1230, W[804], &C[718])) * 0.7f)) }), 3) }), 11);
}
static V w197(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b197((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:66 */
static V b199(V *E, V a_1233) {
V D_1234 = get(E[0], W[815], &C[668]); (void)D_1234;
set(E[0], W[814], a_1233, &C[669]);
set(E[0], W[815], b187(a_1233), &C[670]);
if ((tru(get(E[0], W[811], &C[671])) && (!eq(js_json(D_1234), js_json(get(E[0], W[815], &C[672])))))) { set(E[0], W[825], b196(get(E[0], W[815], &C[708])), &C[709]);
set(E[0], W[30], b197(get(E[0], W[815], &C[719])), &C[720]); }
(void)js_mcall(E[0], W[826], M_none, 0, nullptr);
return UNDEF;
}
static V w199(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b199(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b201(V v_1237) {
return ({ V t_1498 = js_arr(nullptr, 0); js_push_all(t_1498, v_1237); t_1498; });
}
static V w201(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b201((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b200(V *E, V M_1235, V then_1236) {
set(E[0], W[345], (tru(get(E[0], W[811], &C[722])) ? js_mcall(get(E[0], W[811], &C[723]), W[297], M_map, 1, Vs({ js_fn(w201, nullptr, 0) })) : NUL_()), &C[724]);
set(E[0], W[817], val((tru(get(E[0], W[345], &C[725])) ? 0 : 1)), &C[726]);
set(E[0], W[45], M_1235, &C[727]);
set(E[0], W[253], val(0), &C[728]);
set(E[0], W[821], ({ auto t_1499 = then_1236; tru(t_1499) ? t_1499 : NUL_(); }), &C[729]);
if ((tru(get(E[0], W[723], &C[730])) && !tru(get(E[0], W[816], &C[731])))) { set(E[0], W[728], ({ auto t_1500 = get(E[0], W[728], &C[732]); tru(t_1500) ? t_1500 : N(0.001f); }), &C[733]); }
return UNDEF;
}
static V w200(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b200(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b203(V *E, V s_1241, V i_1242) {
V o_1243 = idx(E[0], i_1242); (void)o_1243;
V keep_1244 = ({ auto t_1501 = ({ auto t_1502 = o_1243; tru(t_1502) ? B(eq(get(o_1243, W[343], &C[741]), get(s_1241, W[343], &C[742]))) : t_1502; }); tru(t_1501) ? B(eq(get(o_1243, W[185], &C[743]), get(s_1241, W[185], &C[744]))) : t_1501; }); (void)keep_1244;
return ({ V t_1503 = js_objlit(nullptr, nullptr, 0); js_assign(t_1503, s_1241); js_put(t_1503, W[703], (tru(keep_1244) ? get(o_1243, W[703], &C[745]) : NUL_())); js_put(t_1503, W[830], (tru(keep_1244) ? get(o_1243, W[830], &C[746]) : NUL_())); t_1503; });
return UNDEF;
}
static V w203(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b203(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static bool b204(V s_1245) {
return !tru(get(s_1245, W[703], &C[756]));
}
static V w204(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b204((n > 0 ? A[0] : UNDEF))); }
/* fr, avatar-body.js:107 */
static V b217(V r_1308, V u_1309, V or_1310) {
u_1309 = b184(u_1309, UNDEF);
r_1308 = b184(b180(r_1308, u_1309, (-b182(r_1308, u_1309))), or_1310);
return js_objlit(KT[266], Vs({ r_1308, u_1309, b185(r_1308, u_1309) }), 3);
return UNDEF;
}
static V w217(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b217((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* frames, avatar-body.js:106 */
static V b216(V q_1303, V D_1304) {
V fr_1305 = js_fn(w217, nullptr, 0); (void)fr_1305;
V hu_1306 = b184(b181(idx(q_1303, HEAD_1069), idx(q_1303, CHEST_1068)), UNDEF); (void)hu_1306;
V hf_1307 = b184(({ auto a_1507 = b181(idx(q_1303, NOSE_1082), idx(q_1303, HEAD_1069)); auto a_1508 = hu_1306; auto a_1509 = (-b182(b181(idx(q_1303, NOSE_1082), idx(q_1303, HEAD_1069)), hu_1306)); b180(a_1507, a_1508, a_1509); }), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)); (void)hf_1307;
return js_objlit(KT[268], Vs({ js_objlit(KT[267], Vs({ b185(hu_1306, hf_1307), hu_1306, hf_1307, idx(q_1303, HEAD_1069) }), 4), ({ V t_1510 = js_objlit(nullptr, nullptr, 0); js_assign(t_1510, js_call(fr_1305, 3, Vs({ b181(idx(q_1303, SR_1071), idx(q_1303, SL_1070)), b181(idx(q_1303, CHEST_1068), idx(q_1303, HIP_1067)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1510, W[357], idx(q_1303, CHEST_1068)); t_1510; }), ({ V t_1511 = js_objlit(nullptr, nullptr, 0); js_assign(t_1511, js_call(fr_1305, 3, Vs({ b181(idx(q_1303, SR_1071), idx(q_1303, SL_1070)), b181(idx(q_1303, CHEST_1068), idx(q_1303, HIP_1067)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1511, W[357], idx(q_1303, HR_1075)); t_1511; }), ({ V t_1512 = js_objlit(nullptr, nullptr, 0); js_assign(t_1512, js_call(fr_1305, 3, Vs({ b181(idx(q_1303, PR_1077), idx(q_1303, PL_1076)), b181(idx(q_1303, CHEST_1068), idx(q_1303, HIP_1067)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1512, W[357], idx(q_1303, HIP_1067)); t_1512; }) }), 4);
return UNDEF;
}
static V w216(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b216((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-body.js:115 */
static V b220(V a_1317, V F_1318, float x_1319, float y_1320, float z_1321, float k_1322) {
V c_1323 = get(F_1318, W[357], &C[770]); (void)c_1323;
V r_1324 = get(F_1318, W[87], &C[771]); (void)r_1324;
V u_1325 = get(F_1318, W[830], &C[772]); (void)u_1325;
V f_1326 = get(F_1318, W[832], &C[773]); (void)f_1326;
{ int j_1327 = 0; (void)j_1327; for (; ((j_1327 < 3)); j_1327++) { setidx(a_1317, j_1327, js_add(idx(c_1323, j_1327), ((((num(idx(r_1324, j_1327)) * x_1319) + (num(idx(u_1325, j_1327)) * y_1320)) + (num(idx(f_1326, j_1327)) * z_1321)) * k_1322))); } }
return a_1317;
return UNDEF;
}
static V w220(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b220((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN))); }
/* out, avatar-body.js:110 */
static V b218(V F_1311, V v_1312, float k_1313) {
return js_arr(Vs({ js_add(idx(get(F_1311, W[357], &C[779]), 0), ((((num(idx(get(F_1311, W[87], &C[780]), 0)) * num(idx(v_1312, 0))) + (num(idx(get(F_1311, W[830], &C[781]), 0)) * num(idx(v_1312, 1)))) + (num(idx(get(F_1311, W[832], &C[782]), 0)) * num(idx(v_1312, 2)))) * k_1313)), js_add(idx(get(F_1311, W[357], &C[783]), 1), ((((num(idx(get(F_1311, W[87], &C[784]), 1)) * num(idx(v_1312, 0))) + (num(idx(get(F_1311, W[830], &C[785]), 1)) * num(idx(v_1312, 1)))) + (num(idx(get(F_1311, W[832], &C[786]), 1)) * num(idx(v_1312, 2)))) * k_1313)), js_add(idx(get(F_1311, W[357], &C[787]), 2), ((((num(idx(get(F_1311, W[87], &C[788]), 2)) * num(idx(v_1312, 0))) + (num(idx(get(F_1311, W[830], &C[789]), 2)) * num(idx(v_1312, 1)))) + (num(idx(get(F_1311, W[832], &C[790]), 2)) * num(idx(v_1312, 2)))) * k_1313)) }), 3);
}
static V w218(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b218((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* copy, avatar-body.js:115 */
static V b221(V a_1328, V b_1329) {
{ int j_1330 = 0; (void)j_1330; for (; ((j_1330 < 3)); j_1330++) { setidx(a_1328, j_1330, idx(b_1329, j_1330)); } }
return UNDEF;
}
static V w221(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b221((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* speeds, avatar-body.js:116 */
static V b222(V u_1331, V a_1332, V was_1333, V most_1334) {
{ int j_1335 = 0; (void)j_1335; for (; ((j_1335 < 3)); j_1335++) { setidx(u_1331, j_1335, val(b177(((num(idx(a_1332, j_1335)) - num(idx(was_1333, j_1335))) / DT_1056), (-num(most_1334)), num(most_1334)))); } }
return UNDEF;
}
static V w222(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b222((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* balloon, avatar-body.js:117 */
static V b223(V s_1336) {
V e_1337 = idx(get(s_1336, W[703], &C[799]), get(s_1336, W[343], &C[800])); (void)e_1337;
V u_1338 = idx(get(s_1336, W[830], &C[801]), get(s_1336, W[343], &C[802])); (void)u_1338;
float most_1339 = (num(get(s_1336, W[343], &C[803])) * num(get(s_1336, W[176], &C[804]))); (void)most_1339;
(void)b221(WAS_1105, e_1337);
({ V t_1518 = u_1338; auto t_1519 = 1; auto t_1520 = js_add(idx(t_1518, t_1519), (((float)(G_1055) * num(get(s_1336, W[216], &C[805]))) * DT_1056)); setidx(t_1518, t_1519, t_1520); (void)0; });
{ int j_1342 = 0; (void)j_1342; for (; ((j_1342 < 3)); j_1342++) { ({ V t_1521 = u_1338; auto t_1522 = j_1342; auto t_1523 = (num(idx(t_1521, t_1522)) * ((float)(1) - (num(get(s_1336, W[834], &C[806])) * DT_1056))); setidx(t_1521, t_1522, val(t_1523)); (void)0; });
({ V t_1524 = e_1337; auto t_1525 = j_1342; auto t_1526 = js_add(idx(t_1524, t_1525), (num(idx(u_1338, j_1342)) * DT_1056)); setidx(t_1524, t_1525, t_1526); (void)0; }); } }
float l_1340 = ({ auto t_1527 = hyp((num(idx(e_1337, 0)) - num(idx(ROOT_1102, 0))), (num(idx(e_1337, 1)) - num(idx(ROOT_1102, 1))), (num(idx(e_1337, 2)) - num(idx(ROOT_1102, 2)))); tru(t_1527) ? t_1527 : 0.00001f; }); (void)l_1340;
if (((l_1340 > most_1339))) { { int j_1343 = 0; (void)j_1343; for (; ((j_1343 < 3)); j_1343++) { setidx(e_1337, j_1343, js_add(idx(ROOT_1102, j_1343), (((num(idx(e_1337, j_1343)) - num(idx(ROOT_1102, j_1343))) / l_1340) * most_1339))); } } }
if (((num(idx(e_1337, 1)) < (float)(1)))) { setidx(e_1337, 1, val(1)); }
(void)b222(u_1338, e_1337, WAS_1105, N((float)(14)));
float slack_1341 = (mx((float)(0), (most_1339 - l_1340)) * 0.5f); (void)slack_1341;
(void)b221(idx(get(s_1336, W[703], &C[807]), 0), ROOT_1102);
{ int i_1344 = 1; (void)i_1344; for (; (((float)(i_1344) < num(get(s_1336, W[343], &C[808])))); i_1344++) { float k_1345 = ((float)(i_1344) / num(get(s_1336, W[343], &C[809]))); (void)k_1345;
V a_1346 = idx(get(s_1336, W[703], &C[810]), i_1344); (void)a_1346;
{ int j_1347 = 0; (void)j_1347; for (; ((j_1347 < 3)); j_1347++) { setidx(a_1346, j_1347, val(b178(num(idx(ROOT_1102, j_1347)), num(idx(e_1337, j_1347)), k_1345))); } }
({ V t_1528 = a_1346; auto t_1529 = 1; auto t_1530 = (num(idx(t_1528, t_1529)) - ((((slack_1341 * (float)(4)) * k_1345) * ((float)(1) - k_1345)) * 0.6f)); setidx(t_1528, t_1529, val(t_1530)); (void)0; }); } }
return UNDEF;
}
static V w223(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b223((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:123 */
static V b225() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w225(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b225()); }
/* string, avatar-body.js:122 */
static V b224(V s_1348, V f_1349, V F_1350, V D_1351) {
V p_1352 = get(s_1348, W[703], &C[811]); (void)p_1352;
V n_1353 = get(s_1348, W[343], &C[812]); (void)n_1353;
V step_1354 = get(s_1348, W[176], &C[813]); (void)step_1354;
float slow_1355 = ((float)(1) - (num(get(s_1348, W[834], &C[814])) * DT_1056)); (void)slow_1355;
V stiff_1356 = ({ auto t_1531 = get(s_1348, W[835], &C[815]); tru(t_1531) ? t_1531 : N((float)(0)); }); (void)stiff_1356;
int front_1357 = (tru(get(s_1348, W[245], &C[816])) ? 1 : 0); (void)front_1357;
if (!tru(get(s_1348, W[836], &C[817]))) { set(s_1348, W[836], js_mcall(p_1352, W[297], M_map, 1, Vs({ js_fn(w225, nullptr, 0) })), &C[818]); }
V old_1358 = get(s_1348, W[836], &C[819]); (void)old_1358;
{ int i_1371 = 0; (void)i_1371; for (; (((float)(i_1371) <= num(n_1353))); i_1371++) { (void)b221(idx(old_1358, i_1371), idx(p_1352, i_1371)); } }
(void)b221(idx(p_1352, 0), ROOT_1102);
if (tru(stiff_1356)) { V w_1372 = get(s_1348, W[833], &C[820]); (void)w_1372;
V c_1373 = get(f_1349, W[357], &C[821]); (void)c_1373;
(void)b220(WAY_1103, f_1349, num(idx(w_1372, 0)), num(idx(w_1372, 1)), num(idx(w_1372, 2)), (float)(1));
{ int j_1374 = 0; (void)j_1374; for (; ((j_1374 < 3)); j_1374++) { ({ V t_1532 = WAY_1103; auto t_1533 = j_1374; auto t_1534 = (num(idx(t_1532, t_1533)) - num(idx(c_1373, j_1374))); setidx(t_1532, t_1533, val(t_1534)); (void)0; }); } } }
{ int i_1375 = 1; (void)i_1375; for (; (((float)(i_1375) <= num(n_1353))); i_1375++) { V a_1376 = idx(p_1352, i_1375); (void)a_1376;
V b_1377 = idx(p_1352, (i_1375 - 1)); (void)b_1377;
V u_1378 = idx(get(s_1348, W[830], &C[822]), i_1375); (void)u_1378;
({ V t_1535 = u_1378; auto t_1536 = 1; auto t_1537 = (num(idx(t_1535, t_1536)) - (((float)(G_1055) * 0.8f) * DT_1056)); setidx(t_1535, t_1536, val(t_1537)); (void)0; });
{ int j_1379 = 0; (void)j_1379; for (; ((j_1379 < 3)); j_1379++) { ({ V t_1538 = u_1378; auto t_1539 = j_1379; auto t_1540 = (num(idx(t_1538, t_1539)) * slow_1355); setidx(t_1538, t_1539, val(t_1540)); (void)0; });
({ V t_1541 = a_1376; auto t_1542 = j_1379; auto t_1543 = js_add(idx(t_1541, t_1542), (num(idx(u_1378, j_1379)) * DT_1056)); setidx(t_1541, t_1542, t_1543); (void)0; }); } }
if (tru(stiff_1356)) { V x_1380 = idx(WAY_1103, 0); (void)x_1380;
V y_1381 = idx(WAY_1103, 1); (void)y_1381;
V z_1382 = idx(WAY_1103, 2); (void)z_1382;
if (((i_1375 > 1))) { V c_1384 = idx(p_1352, (i_1375 - 2)); (void)c_1384;
x_1380 = val(((num(idx(b_1377, 0)) - num(idx(c_1384, 0))) + (num(x_1380) * 0.3f)));
y_1381 = val(((num(idx(b_1377, 1)) - num(idx(c_1384, 1))) + (num(y_1381) * 0.3f)));
z_1382 = val(((num(idx(b_1377, 2)) - num(idx(c_1384, 2))) + (num(z_1382) * 0.3f))); }
float l_1383 = hyp(num(x_1380), num(y_1381), num(z_1382)); (void)l_1383;
if (((l_1383 < 0.00001f))) { x_1380 = val(0);
y_1381 = val(1);
z_1382 = val(0); } else { x_1380 = val((num(x_1380) / l_1383));
y_1381 = val((num(y_1381) / l_1383));
z_1382 = val((num(z_1382) / l_1383)); }
({ V t_1544 = a_1376; auto t_1545 = 0; auto t_1546 = js_add(idx(t_1544, t_1545), ((num(js_add(idx(b_1377, 0), (num(x_1380) * num(step_1354)))) - num(idx(a_1376, 0))) * num(stiff_1356))); setidx(t_1544, t_1545, t_1546); (void)0; });
({ V t_1547 = a_1376; auto t_1548 = 1; auto t_1549 = js_add(idx(t_1547, t_1548), ((num(js_add(idx(b_1377, 1), (num(y_1381) * num(step_1354)))) - num(idx(a_1376, 1))) * num(stiff_1356))); setidx(t_1547, t_1548, t_1549); (void)0; });
({ V t_1550 = a_1376; auto t_1551 = 2; auto t_1552 = js_add(idx(t_1550, t_1551), ((num(js_add(idx(b_1377, 2), (num(z_1382) * num(step_1354)))) - num(idx(a_1376, 2))) * num(stiff_1356))); setidx(t_1550, t_1551, t_1552); (void)0; }); } } }
V hc_1359 = get(get(F_1350, W[510], &C[823]), W[357], &C[824]); (void)hc_1359;
V cc_1360 = get(get(F_1350, W[606], &C[825]), W[357], &C[826]); (void)cc_1360;
V cu_1361 = get(get(F_1350, W[606], &C[827]), W[830], &C[828]); (void)cu_1361;
V cf_1362 = get(get(F_1350, W[606], &C[829]), W[832], &C[830]); (void)cf_1362;
V cr_1363 = get(get(F_1350, W[606], &C[831]), W[87], &C[832]); (void)cr_1363;
float hx_1364 = (num(idx(hc_1359, 0)) * (float)(1)); (void)hx_1364;
float hy_1365 = (num(idx(hc_1359, 1)) * (float)(1)); (void)hy_1365;
float hz_1366 = (num(idx(hc_1359, 2)) * (float)(1)); (void)hz_1366;
float r_1367 = (num(get(D_1351, W[510], &C[833])) * (tru(front_1357) ? 0.98f : 1.04f)); (void)r_1367;
V wide_1368 = js_add(get(D_1351, W[806], &C[834]), 0.15f); (void)wide_1368;
float deep0_1369 = (0.55f * num(get(D_1351, W[809], &C[835]))); (void)deep0_1369;
float foot_1370 = ((-num(get(D_1351, W[804], &C[836]))) - 0.4f); (void)foot_1370;
{ int m_1385 = 2; (void)m_1385; for (; tru(m_1385--); ) { { int i_1386 = 1; (void)i_1386; for (; (((float)(i_1386) <= num(n_1353))); i_1386++) { V a_1387 = idx(p_1352, i_1386); (void)a_1387;
V b_1388 = idx(p_1352, (i_1386 - 1)); (void)b_1388;
float bx_1389 = (num(idx(b_1388, 0)) * (float)(1)); (void)bx_1389;
float by_1390 = (num(idx(b_1388, 1)) * (float)(1)); (void)by_1390;
float bz_1391 = (num(idx(b_1388, 2)) * (float)(1)); (void)bz_1391;
float x_1392 = (num(idx(a_1387, 0)) - bx_1389); (void)x_1392;
float y_1393 = (num(idx(a_1387, 1)) - by_1390); (void)y_1393;
float z_1394 = (num(idx(a_1387, 2)) - bz_1391); (void)z_1394;
float k_1395 = (num(step_1354) / ({ auto t_1553 = hyp(x_1392, y_1393, z_1394); tru(t_1553) ? t_1553 : 0.00001f; })); (void)k_1395;
x_1392 = (bx_1389 + (x_1392 * k_1395));
y_1393 = (by_1390 + (y_1393 * k_1395));
z_1394 = (bz_1391 + (z_1394 * k_1395));
float dx_1396 = (x_1392 - hx_1364); (void)dx_1396;
float dy_1397 = (y_1393 - hy_1365); (void)dy_1397;
float dz_1398 = (z_1394 - hz_1366); (void)dz_1398;
float l_1399 = hyp(dx_1396, dy_1397, dz_1398); (void)l_1399;
if (((l_1399 < r_1367))) { k_1395 = (r_1367 / ({ auto t_1554 = l_1399; tru(t_1554) ? t_1554 : 0.00001f; }));
x_1392 = (hx_1364 + (dx_1396 * k_1395));
y_1393 = (hy_1365 + (dy_1397 * k_1395));
z_1394 = (hz_1366 + (dz_1398 * k_1395)); }
float ex_1400 = (x_1392 - num(idx(cc_1360, 0))); (void)ex_1400;
float ey_1401 = (y_1393 - num(idx(cc_1360, 1))); (void)ey_1401;
float ez_1402 = (z_1394 - num(idx(cc_1360, 2))); (void)ez_1402;
float up_1403 = (((ex_1400 * num(idx(cu_1361, 0))) + (ey_1401 * num(idx(cu_1361, 1)))) + (ez_1402 * num(idx(cu_1361, 2)))); (void)up_1403;
if ((((up_1403 < 0.1f)) && ((up_1403 > foot_1370)))) { float o_1404 = (((ex_1400 * num(idx(cf_1362, 0))) + (ey_1401 * num(idx(cf_1362, 1)))) + (ez_1402 * num(idx(cf_1362, 2)))); (void)o_1404;
float t_1405 = ((((ex_1400 * num(idx(cr_1363, 0))) + (ey_1401 * num(idx(cr_1363, 1)))) + (ez_1402 * num(idx(cr_1363, 2)))) / num(wide_1368)); (void)t_1405;
float d_1406 = (deep0_1369 * sqrtf(mx((float)(0), ((float)(1) - (t_1405 * t_1405))))); (void)d_1406;
float g_1407 = (tru(front_1357) ? mx((float)(0), (d_1406 - o_1404)) : mn((float)(0), ((-d_1406) - o_1404))); (void)g_1407;
x_1392 += (num(idx(cf_1362, 0)) * g_1407);
y_1393 += (num(idx(cf_1362, 1)) * g_1407);
z_1394 += (num(idx(cf_1362, 2)) * g_1407); }
setidx(a_1387, 0, val(x_1392));
setidx(a_1387, 1, val((((y_1393 < 0.08f)) ? 0.08f : y_1393)));
setidx(a_1387, 2, val(z_1394)); } } } }
{ int i_1408 = 1; (void)i_1408; for (; (((float)(i_1408) <= num(n_1353))); i_1408++) { (void)b222(idx(get(s_1348, W[830], &C[837]), i_1408), idx(p_1352, i_1408), idx(old_1358, i_1408), N((float)(40))); } }
return UNDEF;
}
static V w224(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b224((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* skirt, avatar-body.js:143 */
static V b226(V H_1409, V f_1410, V q_1411) {
int N_1412 = 8; (void)N_1412;
V c_1413 = get(f_1410, W[357], &C[839]); (void)c_1413;
float l_1414 = hyp((num(get(H_1409, W[215], &C[840])) - num(get(H_1409, W[837], &C[841]))), num(js_add(get(H_1409, W[40], &C[842]), get(H_1409, W[177], &C[843])))); (void)l_1414;
if (!tru(get(H_1409, W[703], &C[844]))) { set(H_1409, W[703], js_arr(nullptr, 0), &C[845]);
set(H_1409, W[830], js_arr(nullptr, 0), &C[846]);
{ int i_1415 = 0; (void)i_1415; for (; ((i_1415 < N_1412)); i_1415++) { float a_1416 = (((float)(i_1415) / (float)(N_1412)) * TAU_1054); (void)a_1416;
(void)js_mcall(get(H_1409, W[703], &C[847]), W[270], M_push, 1, Vs({ b220(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1410, (cosf(a_1416) * num(get(H_1409, W[215], &C[848]))), (-num(get(H_1409, W[40], &C[849]))), (sinf(a_1416) * num(get(H_1409, W[215], &C[850]))), (float)(1)) }));
(void)js_mcall(get(H_1409, W[830], &C[851]), W[270], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (!tru(get(H_1409, W[315], &C[852]))) { set(H_1409, W[315], js_arr(nullptr, 0), &C[853]);
{ int i_1417 = 0; (void)i_1417; for (; ((i_1417 < N_1412)); i_1417++) { (void)js_mcall(get(H_1409, W[315], &C[854]), W[270], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
{ int i_1418 = 0; (void)i_1418; for (; ((i_1418 < N_1412)); i_1418++) { float ca_1419 = cosf((((float)(i_1418) / (float)(N_1412)) * TAU_1054)); (void)ca_1419;
float sa_1420 = sinf((((float)(i_1418) / (float)(N_1412)) * TAU_1054)); (void)sa_1420;
V w_1421 = b220(idx(get(H_1409, W[315], &C[855]), i_1418), f_1410, (ca_1419 * num(get(H_1409, W[837], &C[856]))), num(get(H_1409, W[177], &C[857])), ((sa_1420 * num(get(H_1409, W[837], &C[858]))) * 0.8f), (float)(1)); (void)w_1421;
V p_1422 = idx(get(H_1409, W[703], &C[859]), i_1418); (void)p_1422;
V u_1423 = idx(get(H_1409, W[830], &C[860]), i_1418); (void)u_1423;
(void)b220(IDEAL_1104, f_1410, (ca_1419 * num(get(H_1409, W[215], &C[861]))), (-num(get(H_1409, W[40], &C[862]))), ((sa_1420 * num(get(H_1409, W[215], &C[863]))) * 0.85f), (float)(1));
(void)b221(WAS_1105, p_1422);
({ V t_1555 = u_1423; auto t_1556 = 1; auto t_1557 = (num(idx(t_1555, t_1556)) - (((float)(G_1055) * 0.5f) * DT_1056)); setidx(t_1555, t_1556, val(t_1557)); (void)0; });
{ int j_1426 = 0; (void)j_1426; for (; ((j_1426 < 3)); j_1426++) { ({ V t_1558 = u_1423; auto t_1559 = j_1426; auto t_1560 = js_add(idx(t_1558, t_1559), (((num(idx(IDEAL_1104, j_1426)) - num(idx(p_1422, j_1426))) * (float)(110)) * DT_1056)); setidx(t_1558, t_1559, t_1560); (void)0; });
({ V t_1561 = u_1423; auto t_1562 = j_1426; auto t_1563 = (num(idx(t_1561, t_1562)) * ((float)(1) - ((float)(7) * DT_1056))); setidx(t_1561, t_1562, val(t_1563)); (void)0; });
({ V t_1564 = p_1422; auto t_1565 = j_1426; auto t_1566 = js_add(idx(t_1564, t_1565), (num(idx(u_1423, j_1426)) * DT_1056)); setidx(t_1564, t_1565, t_1566); (void)0; }); } }
{ int m_1427 = 0; (void)m_1427; for (; ((m_1427 < 4)); m_1427++) { V a_1428 = idx(q_1411, (((m_1427 < 2)) ? KL_1078 : KR_1079)); (void)a_1428;
V b_1429 = idx(q_1411, (((m_1427 < 2)) ? FL_1080 : FR_1081)); (void)b_1429;
{ int j_1434 = 0; (void)j_1434; for (; ((j_1434 < 3)); j_1434++) { setidx(SPOT_1106, j_1434, val((tru((m_1427 % 2)) ? (num(js_add(idx(a_1428, j_1434), idx(b_1429, j_1434))) / (float)(2)) : (num(idx(a_1428, j_1434)) * (float)(1))))); } }
float x_1430 = (num(idx(p_1422, 0)) - num(idx(SPOT_1106, 0))); (void)x_1430;
float y_1431 = (num(idx(p_1422, 1)) - num(idx(SPOT_1106, 1))); (void)y_1431;
float z_1432 = (num(idx(p_1422, 2)) - num(idx(SPOT_1106, 2))); (void)z_1432;
float d_1433 = hyp(x_1430, y_1431, z_1432); (void)d_1433;
if (((d_1433 < 0.5f))) { if (((d_1433 < 0.00001f))) { setidx(p_1422, 1, js_add(idx(SPOT_1106, 1), 0.5f)); } else { setidx(p_1422, 0, js_add(idx(SPOT_1106, 0), ((x_1430 / d_1433) * 0.5f)));
setidx(p_1422, 1, js_add(idx(SPOT_1106, 1), ((y_1431 / d_1433) * 0.5f)));
setidx(p_1422, 2, js_add(idx(SPOT_1106, 2), ((z_1432 / d_1433) * 0.5f))); } } } }
float e_1424 = ({ auto t_1567 = hyp((num(idx(p_1422, 0)) - num(idx(w_1421, 0))), (num(idx(p_1422, 1)) - num(idx(w_1421, 1))), (num(idx(p_1422, 2)) - num(idx(w_1421, 2)))); tru(t_1567) ? t_1567 : 0.00001f; }); (void)e_1424;
float k_1425 = (b177(e_1424, (l_1414 * 0.8f), (l_1414 * 1.02f)) / e_1424); (void)k_1425;
{ int j_1435 = 0; (void)j_1435; for (; ((j_1435 < 3)); j_1435++) { setidx(p_1422, j_1435, js_add(idx(w_1421, j_1435), ((num(idx(p_1422, j_1435)) - num(idx(w_1421, j_1435))) * k_1425))); } }
if (((num(idx(p_1422, 1)) < 0.1f))) { setidx(p_1422, 1, val(0.1f)); }
(void)b222(u_1423, p_1422, WAS_1105, N((float)(40))); } }
return UNDEF;
}
static V w226(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b226((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hangs, avatar-body.js:156 */
static V b227(V B_1436, V G0_1437) {
if ((!tru(js_len(get(B_1436, W[818], &C[762]))) && !tru(get(B_1436, W[819], &C[763])))) { return UNDEF; }
V F_1438 = ({ auto t_1513 = G0_1437; tru(t_1513) ? t_1513 : b216(get(B_1436, W[811], &C[764]), get(B_1436, W[815], &C[765])); }); (void)F_1438;
V D_1439 = get(B_1436, W[815], &C[766]); (void)D_1439;
{ V l_1514 = get(B_1436, W[818], &C[767]); if (l_1514.t != T_OBJ || l_1514.o->kind != K_ARR) js_bad("for of"); else for (int i_1515 = 0; i_1515 < l_1514.o->n; i_1515++) { V s_1440 = l_1514.o->v[i_1515]; (void)s_1440; { V f_1441 = idx(F_1438, get(s_1440, W[300], &C[768])); (void)f_1441;
V v_1442 = get(s_1440, W[106], &C[769]); (void)v_1442;
(void)b220(ROOT_1102, f_1441, num(idx(v_1442, 0)), num(idx(v_1442, 1)), num(idx(v_1442, 2)), num(((eq(get(s_1440, W[300], &C[774]), S(W[510]))) ? get(D_1439, W[510], &C[775]) : N((float)(1)))));
if (!tru(get(s_1440, W[703], &C[776]))) { V way_1443 = ({ auto t_1517 = get(s_1440, W[833], &C[777]); tru(t_1517) ? t_1517 : (tru(get(s_1440, W[216], &C[778])) ? js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3) : NUL_()); }); (void)way_1443;
V to_1444 = (tru(way_1443) ? b184(b181(b218(f_1441, way_1443, (float)(1)), get(f_1441, W[357], &C[791])), UNDEF) : js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3)); (void)to_1444;
set(s_1440, W[703], js_arr(nullptr, 0), &C[792]);
set(s_1440, W[830], js_arr(nullptr, 0), &C[793]);
{ int i_1445 = 0; (void)i_1445; for (; (((float)(i_1445) <= num(get(s_1440, W[343], &C[794])))); i_1445++) { (void)js_mcall(get(s_1440, W[703], &C[795]), W[270], M_push, 1, Vs({ b180(ROOT_1102, to_1444, ((float)(i_1445) * num(get(s_1440, W[176], &C[796])))) }));
(void)js_mcall(get(s_1440, W[830], &C[797]), W[270], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (tru(get(s_1440, W[216], &C[798]))) { (void)b223(s_1440); } else { (void)b224(s_1440, f_1441, F_1438, D_1439); } } } }
if (tru(get(B_1436, W[819], &C[838]))) { (void)b226(get(B_1436, W[819], &C[864]), get(F_1438, W[807], &C[865]), get(B_1436, W[811], &C[866])); }
return UNDEF;
}
static V w227(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b227((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* settle, avatar-body.js:112 */
static V b219(V B_1314) {
V F_1315 = b216(get(B_1314, W[811], &C[760]), get(B_1314, W[815], &C[761])); (void)F_1315;
{ int i_1316 = 0; (void)i_1316; for (; ((i_1316 < 60)); i_1316++) { (void)b227(B_1314, F_1315); } }
return UNDEF;
}
static V w219(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b219((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b202(V *E) {
V H_1238 = (tru(get(js_global("window"), W[672], &C[735])) ? js_mcall(get(js_global("window"), W[672], &C[736]), W[829], M_none, 2, Vs({ get(E[0], W[814], &C[737]), get(E[0], W[815], &C[738]) })) : js_objlit(KT[265], Vs({ js_arr(nullptr, 0), NUL_() }), 2)); (void)H_1238;
V old_1239 = get(E[0], W[818], &C[739]); (void)old_1239;
set(E[0], W[818], js_mcall(get(H_1238, W[818], &C[740]), W[297], M_map, 1, Vs({ js_fn(w203, Vs({ old_1239 }), 1) })), &C[747]);
V h_1240 = get(E[0], W[819], &C[748]); (void)h_1240;
set(E[0], W[819], (tru(get(H_1238, W[819], &C[749])) ? ({ V t_1504 = js_objlit(nullptr, nullptr, 0); js_assign(t_1504, get(H_1238, W[819], &C[750])); js_put(t_1504, W[703], ({ auto t_1505 = h_1240; tru(t_1505) ? get(h_1240, W[703], &C[751]) : t_1505; })); js_put(t_1504, W[830], ({ auto t_1506 = h_1240; tru(t_1506) ? get(h_1240, W[830], &C[752]) : t_1506; })); t_1504; }) : NUL_()), &C[753]);
if ((tru(get(E[0], W[811], &C[754])) && (tru(js_mcall(get(E[0], W[818], &C[755]), W[831], M_some, 1, Vs({ js_fn(w204, nullptr, 0) }))) || (tru(get(E[0], W[819], &C[757])) && !tru(get(get(E[0], W[819], &C[758]), W[703], &C[759])))))) { (void)b219(E[0]); }
return UNDEF;
}
static V w202(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b202(E)); }
/* a function, avatar-body.js:70 */
static V b205(V *E, V p_1246) {
V best_1247 = val(0); (void)best_1247;
float d_1248 = 1000000000.f; (void)d_1248;
{ V l_1568 = js_arr(Vs({ HIP_1067, CHEST_1068, HEAD_1069, HL_1074, HR_1075, FL_1080, FR_1081 }), 7); if (l_1568.t != T_OBJ || l_1568.o->kind != K_ARR) js_bad("for of"); else for (int i_1569 = 0; i_1569 < l_1568.o->n; i_1569++) { V i_1249 = l_1568.o->v[i_1569]; (void)i_1249; { V v_1250 = idx(get(E[0], W[811], &C[872]), i_1249); (void)v_1250;
float l_1251 = hyp((num(idx(v_1250, 0)) - num(idx(p_1246, 0))), (num(idx(v_1250, 1)) - num(idx(p_1246, 1)))); (void)l_1251;
if (((l_1251 < d_1248))) { d_1248 = l_1251;
best_1247 = i_1249; } } } }
set(E[0], W[816], js_objlit(KT[269], Vs({ best_1247, js_arr(Vs({ idx(p_1246, 0), N(mx(0.2f, num(idx(p_1246, 1)))), idx(idx(get(E[0], W[811], &C[873]), best_1247), 2) }), 3) }), 2), &C[874]);
set(E[0], W[723], val(1), &C[875]);
set(E[0], W[728], val(0), &C[876]);
return UNDEF;
}
static V w205(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b205(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:71 */
static V b206(V *E, V p_1252) {
if (tru(get(E[0], W[816], &C[878]))) { setidx(get(get(E[0], W[816], &C[879]), W[703], &C[880]), 0, idx(p_1252, 0));
setidx(get(get(E[0], W[816], &C[881]), W[703], &C[882]), 1, val(mx(0.2f, num(idx(p_1252, 1))))); }
return UNDEF;
}
static V w206(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b206(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:72 */
static V b207(V *E) {
if (tru(get(E[0], W[816], &C[884]))) { set(E[0], W[816], NUL_(), &C[885]);
set(E[0], W[823], val(0), &C[886]); }
return UNDEF;
}
static V w207(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b207(E)); }
/* a function, avatar-body.js:85 */
static V b212(V *E, V v_1278, V i_1279) {
return js_arr(Vs({ N(b178(num(idx(idx(get(E[0], W[345], &C[951]), i_1279), 0)), num(idx(v_1278, 0)), num(E[1]))), N(b178(num(idx(idx(get(E[0], W[345], &C[952]), i_1279), 1)), num(idx(v_1278, 1)), num(E[1]))), N(b178(num(idx(idx(get(E[0], W[345], &C[953]), i_1279), 2)), num(idx(v_1278, 2)), num(E[1]))) }), 3);
}
static V w212(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b212(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b213(V v_1280) {
return ({ V t_1586 = js_arr(nullptr, 0); js_push_all(t_1586, v_1280); t_1586; });
}
static V w213(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b213((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b214() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w214(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b214()); }
/* a function, avatar-body.js:87 */
static V b215(V a_1281) {
return ({ V t_1588 = js_arr(nullptr, 0); js_push_all(t_1588, a_1281); t_1588; });
}
static V w215(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b215((n > 0 ? A[0] : UNDEF))); }
/* pull, avatar-body.js:77 */
static V b210(V a_1254, V b_1255, float l_1256, V both_1257) {
float x_1258 = (num(idx(b_1255, 0)) - num(idx(a_1254, 0))); (void)x_1258;
float y_1259 = (num(idx(b_1255, 1)) - num(idx(a_1254, 1))); (void)y_1259;
float z_1260 = (num(idx(b_1255, 2)) - num(idx(a_1254, 2))); (void)z_1260;
float e_1261 = ({ auto t_1616 = hyp(x_1258, y_1259, z_1260); tru(t_1616) ? t_1616 : 0.00001f; }); (void)e_1261;
if ((!tru(both_1257) && ((e_1261 >= l_1256)))) { return UNDEF; }
float f_1262 = (((e_1261 - l_1256) / e_1261) / (float)(2)); (void)f_1262;
({ V t_1617 = a_1254; auto t_1618 = 0; auto t_1619 = js_add(idx(t_1617, t_1618), (x_1258 * f_1262)); setidx(t_1617, t_1618, t_1619); (void)0; });
({ V t_1620 = a_1254; auto t_1621 = 1; auto t_1622 = js_add(idx(t_1620, t_1621), (y_1259 * f_1262)); setidx(t_1620, t_1621, t_1622); (void)0; });
({ V t_1623 = a_1254; auto t_1624 = 2; auto t_1625 = js_add(idx(t_1623, t_1624), (z_1260 * f_1262)); setidx(t_1623, t_1624, t_1625); (void)0; });
({ V t_1626 = b_1255; auto t_1627 = 0; auto t_1628 = (num(idx(t_1626, t_1627)) - (x_1258 * f_1262)); setidx(t_1626, t_1627, val(t_1628)); (void)0; });
({ V t_1629 = b_1255; auto t_1630 = 1; auto t_1631 = (num(idx(t_1629, t_1630)) - (y_1259 * f_1262)); setidx(t_1629, t_1630, val(t_1631)); (void)0; });
({ V t_1632 = b_1255; auto t_1633 = 2; auto t_1634 = (num(idx(t_1632, t_1633)) - (z_1260 * f_1262)); setidx(t_1632, t_1633, val(t_1634)); (void)0; });
return UNDEF;
}
static V w210(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b210((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* tick, avatar-body.js:80 */
static V b211(V B_1263) {
V D_1264 = get(B_1263, W[815], &C[892]); (void)D_1264;
V M_1265 = get(B_1263, W[45], &C[893]); (void)M_1265;
({ V t_1574 = B_1263;  auto t_1576 = js_add(get(t_1574, W[253], &C[894]), (DT_1056 * num(get(B_1263, W[145], &C[895])))); set(t_1574, W[253], t_1576, &C[894]); (void)0; });
V t_1266 = get(B_1263, W[253], &C[896]); (void)t_1266;
V end_1267 = get(idx(get(M_1265, W[700], &C[897]), (js_len(get(M_1265, W[700], &C[898])) - (float)(1))), W[253], &C[899]); (void)end_1267;
if ((tru(get(M_1265, W[714], &C[900])) && ((num(t_1266) > num(end_1267))))) { t_1266 = js_add(idx(get(M_1265, W[714], &C[901]), 0), fmodf((num(t_1266) - num(idx(get(M_1265, W[714], &C[902]), 0))), (num(idx(get(M_1265, W[714], &C[903]), 1)) - num(idx(get(M_1265, W[714], &C[904]), 0))))); } else { if (tru(get(M_1265, W[701], &C[905]))) { if (((num(t_1266) > num(end_1267)))) { set(B_1263, W[253], val(({ auto t_1577 = fmodf(num(t_1266), num(end_1267)); t_1266 = val(t_1577); t_1577; })), &C[906]);
set(B_1263, W[842], val(1), &C[907]); } } else { if (((num(t_1266) > num(end_1267)))) { if ((tru(get(M_1265, W[723], &C[908])) && !tru(get(B_1263, W[723], &C[909])))) { set(B_1263, W[723], val(1), &C[910]);
set(B_1263, W[823], val(0), &C[911]);
set(B_1263, W[728], val(0), &C[912]); } else { if (!tru(get(B_1263, W[723], &C[913]))) { V N_1275 = get(B_1263, W[821], &C[914]); (void)N_1275;
if (tru(N_1275)) { V n_1276 = ((eq(S(js_typeof(N_1275)), S(W[843]))) ? js_call(N_1275, 0, nullptr) : N_1275); (void)n_1276;
set(B_1263, W[345], NUL_(), &C[915]);
set(B_1263, W[45], ({ auto t_1578 = get(n_1276, W[45], &C[916]); tru(t_1578) ? t_1578 : n_1276; }), &C[917]);
set(B_1263, W[821], (tru(get(n_1276, W[45], &C[918])) ? get(n_1276, W[844], &C[919]) : NUL_()), &C[920]);
set(B_1263, W[253], val(({ auto t_1579 = 0; t_1266 = val(t_1579); t_1579; })), &C[921]);
set(B_1263, W[817], val(1), &C[922]);
set(B_1263, W[846], get(B_1263, W[845], &C[923]), &C[924]);
set(B_1263, W[817], val(0), &C[925]);
set(B_1263, W[345], get(B_1263, W[845], &C[926]), &C[927]); } else { t_1266 = end_1267; } } } } } }
V A_1268 = b195(get(B_1263, W[45], &C[928]), num(t_1266), D_1264, N((float)((tru(get(B_1263, W[847], &C[929])) ? 2 : (tru(get(get(get(B_1263, W[814], &C[930]), W[390], &C[931]), W[356], &C[932])) ? 1 : 0))))); (void)A_1268;
V q_1269 = get(A_1268, W[811], &C[933]); (void)q_1269;
({ V t_1580 = get(B_1263, W[246], &C[939]);  auto t_1582 = js_add(get(t_1580, W[254], &C[934]), ((num(get(get(A_1268, W[812], &C[935]), W[254], &C[936])) - num(get(get(B_1263, W[246], &C[937]), W[254], &C[938]))) * 0.12f)); set(t_1580, W[254], t_1582, &C[934]); (void)0; });
({ V t_1583 = get(B_1263, W[246], &C[945]);  auto t_1585 = js_add(get(t_1583, W[117], &C[940]), ((num(get(get(A_1268, W[812], &C[941]), W[117], &C[942])) - num(get(get(B_1263, W[246], &C[943]), W[117], &C[944]))) * 0.16f)); set(t_1583, W[117], t_1585, &C[940]); (void)0; });
if ((((num(get(B_1263, W[817], &C[946])) < (float)(1))) && tru(get(B_1263, W[345], &C[947])))) { set(B_1263, W[817], val(mn((float)(1), num(js_add(get(B_1263, W[817], &C[948]), (DT_1056 / 0.28f))))), &C[949]);
float k_1277 = b179(num(get(B_1263, W[817], &C[950]))); (void)k_1277;
q_1269 = js_mcall(q_1269, W[297], M_map, 1, Vs({ js_fn(w212, Vs({ B_1263, val(k_1277) }), 2) })); }
if (!tru(get(B_1263, W[811], &C[954]))) { set(B_1263, W[811], js_mcall(q_1269, W[297], M_map, 1, Vs({ js_fn(w213, nullptr, 0) })), &C[955]);
set(B_1263, W[344], js_mcall(q_1269, W[297], M_map, 1, Vs({ js_fn(w214, nullptr, 0) })), &C[956]);
(void)b219(B_1263); }
V goal_1270 = ({ auto t_1587 = get(B_1263, W[845], &C[957]); tru(t_1587) ? t_1587 : q_1269; }); (void)goal_1270;
V p_1271 = get(B_1263, W[811], &C[958]); (void)p_1271;
V v_1272 = get(B_1263, W[344], &C[959]); (void)v_1272;
V old_1273 = js_mcall(p_1271, W[297], M_map, 1, Vs({ js_fn(w215, nullptr, 0) })); (void)old_1273;
float m_1274 = (float)(1); (void)m_1274;
if (tru(get(B_1263, W[723], &C[960]))) { m_1274 = (float)(0);
if (!tru(get(B_1263, W[816], &C[961]))) { ({ V t_1589 = B_1263;  auto t_1591 = js_add(get(t_1589, W[823], &C[962]), DT_1056); set(t_1589, W[823], t_1591, &C[962]); (void)0; });
if ((((num(get(B_1263, W[823], &C[963])) > 1.7f)) && !tru(get(B_1263, W[728], &C[964])))) { set(B_1263, W[728], val(0.001f), &C[965]); } }
if (tru(get(B_1263, W[728], &C[966]))) { if (tru(get(get(B_1263, W[45], &C[967]), W[723], &C[968]))) { set(B_1263, W[45], js_mcall(get(js_global("window"), W[801], &C[969]), W[798], M_none, 1, Vs({ S(W[704]) })), &C[970]);
set(B_1263, W[253], val(0), &C[971]); }
({ V t_1592 = B_1263;  auto t_1594 = js_add(get(t_1592, W[728], &C[972]), (DT_1056 / 1.1f)); set(t_1592, W[728], t_1594, &C[972]); (void)0; });
m_1274 = b179(b177(num(get(B_1263, W[728], &C[973])), (float)(0), (float)(1)));
m_1274 *= m_1274;
if (((num(get(B_1263, W[728], &C[974])) >= (float)(1)))) { set(B_1263, W[723], val(0), &C[975]);
set(B_1263, W[728], val(0), &C[976]);
m_1274 = (float)(1); }
({ V t_1595 = get(B_1263, W[246], &C[978]);  auto t_1597 = (num(get(t_1595, W[254], &C[977])) * 0.97f); set(t_1595, W[254], val(t_1597), &C[977]); (void)0; }); } else { ({ V t_1598 = get(B_1263, W[246], &C[983]);  auto t_1600 = js_add(get(t_1598, W[254], &C[979]), (((float)((tru(get(B_1263, W[816], &C[980])) ? 0 : 1)) - num(get(get(B_1263, W[246], &C[981]), W[254], &C[982]))) * 0.05f)); set(t_1598, W[254], t_1600, &C[979]); (void)0; }); }
if (tru(get(B_1263, W[816], &C[984]))) { ({ V t_1601 = get(B_1263, W[246], &C[988]);  auto t_1603 = js_add(get(t_1601, W[117], &C[985]), ((0.7f - num(get(get(B_1263, W[246], &C[986]), W[117], &C[987]))) * 0.1f)); set(t_1601, W[117], t_1603, &C[985]); (void)0; }); } }
{ int i_1282 = 0; (void)i_1282; for (; ((i_1282 < 16)); i_1282++) { float k_1283 = (num(idx(FIRM_1093, i_1282)) * m_1274); (void)k_1283;
float c_1284 = ((((float)(2) * 0.62f) * sqrtf(k_1283)) + (((float)(1) - m_1274) * 0.6f)); (void)c_1284;
{ int j_1285 = 0; (void)j_1285; for (; ((j_1285 < 3)); j_1285++) { float gv_1286 = (tru(get(B_1263, W[845], &C[989])) ? b177(((num(idx(idx(q_1269, i_1282), j_1285)) - num(idx(idx(goal_1270, i_1282), j_1285))) / DT_1056), (float)((-60)), (float)(60)) : (float)(0)); (void)gv_1286;
({ V t_1604 = idx(v_1272, i_1282); auto t_1605 = j_1285; auto t_1606 = js_add(idx(t_1604, t_1605), (((((num(idx(idx(q_1269, i_1282), j_1285)) - num(idx(idx(p_1271, i_1282), j_1285))) * k_1283) + ((((gv_1286 * 0.85f) * m_1274) - num(idx(idx(v_1272, i_1282), j_1285))) * c_1284)) - ((((float)(j_1285) == (float)(1))) ? ((float)(G_1055) * ((float)(1) - m_1274)) : (float)(0))) * DT_1056)); setidx(t_1604, t_1605, t_1606); (void)0; });
({ V t_1607 = idx(p_1271, i_1282); auto t_1608 = j_1285; auto t_1609 = js_add(idx(t_1607, t_1608), (num(idx(idx(v_1272, i_1282), j_1285)) * DT_1056)); setidx(t_1607, t_1608, t_1609); (void)0; }); } } } }
if (tru(get(B_1263, W[816], &C[990]))) { V h_1287 = get(B_1263, W[816], &C[991]); (void)h_1287;
V a_1288 = idx(p_1271, get(h_1287, W[838], &C[992])); (void)a_1288;
{ int j_1289 = 0; (void)j_1289; for (; ((j_1289 < 3)); j_1289++) { ({ V t_1610 = a_1288; auto t_1611 = j_1289; auto t_1612 = js_add(idx(t_1610, t_1611), ((num(idx(get(h_1287, W[703], &C[993]), j_1289)) - num(idx(a_1288, j_1289))) * 0.35f)); setidx(t_1610, t_1611, t_1612); (void)0; }); } } }
{ int n_1290 = (tru(get(B_1263, W[723], &C[994])) ? 8 : 3); (void)n_1290; for (; tru(n_1290--); ) { { V l_1613 = get(B_1263, W[825], &C[995]); if (l_1613.t != T_OBJ || l_1613.o->kind != K_ARR) js_bad("for of"); else for (int i_1614 = 0; i_1614 < l_1613.o->n; i_1614++) { V t_1615 = l_1613.o->v[i_1614]; V a_1291 = idx(t_1615, 0); (void)a_1291; V b_1292 = idx(t_1615, 1); (void)b_1292; V l_1293 = idx(t_1615, 2); (void)l_1293; { (void)b210(idx(p_1271, a_1291), idx(p_1271, b_1292), num(l_1293), N((float)(1))); } } }
if (tru(get(B_1263, W[723], &C[996]))) { { V l_1635 = get(B_1263, W[30], &C[997]); if (l_1635.t != T_OBJ || l_1635.o->kind != K_ARR) js_bad("for of"); else for (int i_1636 = 0; i_1636 < l_1635.o->n; i_1636++) { V t_1637 = l_1635.o->v[i_1636]; V a_1294 = idx(t_1637, 0); (void)a_1294; V b_1295 = idx(t_1637, 1); (void)b_1295; V l_1296 = idx(t_1637, 2); (void)l_1296; { (void)b210(idx(p_1271, a_1294), idx(p_1271, b_1295), num(l_1296), N((float)(0))); } } } }
{ int i_1297 = 0; (void)i_1297; for (; ((i_1297 < 15)); i_1297++) { float r_1298 = (num(b191(N((float)(i_1297)), D_1264)) * (tru(get(B_1263, W[723], &C[998])) ? (float)(1) : 0.96f)); (void)r_1298;
if (((num(idx(idx(p_1271, i_1297), 1)) < r_1298))) { setidx(idx(p_1271, i_1297), 1, val(r_1298)); } } }
if (tru(get(B_1263, W[723], &C[999]))) { { int i_1299 = 0; (void)i_1299; for (; ((i_1299 < 16)); i_1299++) { setidx(idx(p_1271, i_1299), 0, val(b177(num(idx(idx(p_1271, i_1299), 0)), (-3.4f), 3.4f)));
setidx(idx(p_1271, i_1299), 2, val(b177(num(idx(idx(p_1271, i_1299), 2)), (-1.6f), 1.6f))); } } } } }
{ int i_1300 = 0; (void)i_1300; for (; ((i_1300 < 16)); i_1300++) { bool down_1301 = (num(idx(idx(p_1271, i_1300), 1)) <= (num(b191(N((float)(i_1300)), D_1264)) * 1.01f)); (void)down_1301;
{ int j_1302 = 0; (void)j_1302; for (; ((j_1302 < 3)); j_1302++) { setidx(idx(v_1272, i_1300), j_1302, val((((num(idx(idx(p_1271, i_1300), j_1302)) - num(idx(idx(old_1273, i_1300), j_1302))) / DT_1056) * (((tru(get(B_1263, W[723], &C[1000])) && (down_1301)) && (((float)(j_1302) != (float)(1)))) ? 0.9f : (float)(1))))); } } } }
set(B_1263, W[845], q_1269, &C[1001]);
(void)b227(B_1263, UNDEF);
return UNDEF;
}
static V w211(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b211((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:73 */
static V b208(V *E, V dt_1253) {
set(E[0], W[213], val(mn(0.05f, num(js_add(get(E[0], W[213], &C[888]), dt_1253)))), &C[889]);
while (((num(get(E[0], W[213], &C[890])) >= DT_1056))) { ({ V t_1571 = E[0];  auto t_1573 = (num(get(t_1571, W[213], &C[891])) - DT_1056); set(t_1571, W[213], val(t_1573), &C[891]); (void)0; });
(void)b211(E[0]); }
return UNDEF;
}
static V w208(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b208(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:74 */
static V b209(V *E) {
return b216(get(E[0], W[811], &C[1003]), get(E[0], W[815], &C[1004]));
}
static V w209(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b209(E)); }
/* make, avatar-body.js:64 */
static V b198(V av_1231) {
V B_1232 = js_objlit(KT[264], Vs({ av_1231, b187(av_1231), NUL_(), NUL_(), NUL_(), N((float)(0)), N((float)(1)), N((float)(0)), NUL_(), NUL_(), N((float)(1)), js_objlit(KT[263], Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(nullptr, 0), NUL_(), N((float)(0)), NUL_(), NUL_(), N((float)(0)), N((float)(0)), N((float)(0)), NUL_() }), 21); (void)B_1232;
set(B_1232, W[827], js_fn(w199, Vs({ B_1232 }), 1), &C[721]);
set(B_1232, W[828], js_fn(w200, Vs({ B_1232 }), 1), &C[734]);
set(B_1232, W[826], js_fn(w202, Vs({ B_1232 }), 1), &C[867]);
set(B_1232, W[825], b196(get(B_1232, W[815], &C[868])), &C[869]);
set(B_1232, W[30], b197(get(B_1232, W[815], &C[870])), &C[871]);
set(B_1232, W[839], js_fn(w205, Vs({ B_1232 }), 1), &C[877]);
set(B_1232, W[840], js_fn(w206, Vs({ B_1232 }), 1), &C[883]);
set(B_1232, W[841], js_fn(w207, Vs({ B_1232 }), 1), &C[887]);
set(B_1232, W[176], js_fn(w208, Vs({ B_1232 }), 1), &C[1002]);
set(B_1232, W[848], js_fn(w209, Vs({ B_1232 }), 1), &C[1005]);
(void)js_mcall(B_1232, W[826], M_none, 0, nullptr);
return B_1232;
return UNDEF;
}
static V w198(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b198((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:166 */
static V b229(V *E) {
V F_1452 = b216(get(E[0], W[811], &C[1014]), get(E[0], W[815], &C[1015])); (void)F_1452;
(void)b227(E[1], F_1452);
(void)b227(E[1], F_1452);
return UNDEF;
}
static V w229(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b229(E)); }
/* a function, avatar-body.js:166 */
static V b230(V *E) {
return b216(get(E[0], W[811], &C[1017]), get(E[0], W[815], &C[1018]));
}
static V w230(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b230(E)); }
/* twin, avatar-body.js:166 */
static V b228(V B_1446, V av_1447) {
V T_1448 = ({ V t_1638 = js_objlit(nullptr, nullptr, 0); js_assign(t_1638, B_1446); js_put(t_1638, W[814], av_1447); js_put(t_1638, W[815], ({ V t_1639 = js_objlit(nullptr, nullptr, 0); js_assign(t_1639, get(B_1446, W[815], &C[1006])); t_1639; })); js_put(t_1638, W[818], js_arr(nullptr, 0)); js_put(t_1638, W[819], NUL_()); t_1638; }); (void)T_1448;
V H_1449 = js_mcall(get(js_global("window"), W[672], &C[1007]), W[829], M_none, 2, Vs({ av_1447, b187(av_1447) })); (void)H_1449;
set(T_1448, W[818], get(H_1449, W[818], &C[1008]), &C[1009]);
set(T_1448, W[819], get(H_1449, W[819], &C[1010]), &C[1011]);
V F0_1450 = b216(get(B_1446, W[811], &C[1012]), get(B_1446, W[815], &C[1013])); (void)F0_1450;
{ int i_1451 = 0; (void)i_1451; for (; ((i_1451 < 50)); i_1451++) { (void)b227(T_1448, F0_1450); } }
set(T_1448, W[176], js_fn(w229, Vs({ B_1446, T_1448 }), 2), &C[1016]);
set(T_1448, W[848], js_fn(w230, Vs({ B_1446 }), 1), &C[1019]);
return T_1448;
return UNDEF;
}
static V w228(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b228((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:167 */
static V b232() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w232(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b232()); }
/* still, avatar-body.js:167 */
static V b231(V av_1453, V move_1454, float t_1455, V show_1456) {
if (move_1454.t == T_UNDEF) move_1454 = S(W[704]); if (show_1456.t == T_UNDEF) show_1456 = B(false); V B_1457 = b198(av_1453); (void)B_1457;
set(B_1457, W[45], js_mcall(get(js_global("window"), W[801], &C[1020]), W[798], M_none, 1, Vs({ move_1454 })), &C[1021]);
set(B_1457, W[811], get(b195(get(B_1457, W[45], &C[1022]), t_1455, get(B_1457, W[815], &C[1023]), N((float)((tru(show_1456) ? 2 : (tru(get(get(av_1453, W[390], &C[1024]), W[356], &C[1025])) ? 1 : 0))))), W[811], &C[1026]), &C[1027]);
set(B_1457, W[344], js_mcall(get(B_1457, W[811], &C[1028]), W[297], M_map, 1, Vs({ js_fn(w232, nullptr, 0) })), &C[1029]);
V F_1458 = b216(get(B_1457, W[811], &C[1030]), get(B_1457, W[815], &C[1031])); (void)F_1458;
{ int i_1459 = 0; (void)i_1459; for (; ((i_1459 < 90)); i_1459++) { (void)b227(B_1457, F_1458); } }
return B_1457;
return UNDEF;
}
static V w231(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b231((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(0)), (n > 3 ? A[3] : UNDEF))); }
/* mid, avatar-body.js:8 */
static V b186(V a_1134, V b_1135) {
return js_arr(Vs({ N((num(js_add(idx(a_1134, 0), idx(b_1135, 0))) / (float)(2))), N((num(js_add(idx(a_1134, 1), idx(b_1135, 1))) / (float)(2))), N((num(js_add(idx(a_1134, 2), idx(b_1135, 2))) / (float)(2))) }), 3);
}
static V w186(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b186((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* total, avatar-body.js:18 */
static V b188(V D_1144) {
return js_add(js_add(js_add(js_add(get(D_1144, W[808], &C[1032]), get(D_1144, W[803], &C[1033])), get(D_1144, W[804], &C[1034])), get(D_1144, W[199], &C[1035])), ((float)(2) * num(get(D_1144, W[510], &C[1036]))));
}
static V w188(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b188((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-body.js */
static void s233(void) {
sizes_1083 = js_fn(w187, nullptr, 0); bend_1085 = js_fn(w189, nullptr, 0); place_1086 = js_fn(w190, nullptr, 0); between_1089 = js_fn(w193, nullptr, 0); at_1090 = js_fn(w195, nullptr, 0); make_1094 = js_fn(w198, nullptr, 0); pull_1095 = js_fn(w210, nullptr, 0); tick_1096 = js_fn(w211, nullptr, 0); frames_1097 = js_fn(w216, nullptr, 0); speeds_1107 = js_fn(w222, nullptr, 0); balloon_1108 = js_fn(w223, nullptr, 0); string_1109 = js_fn(w224, nullptr, 0); skirt_1110 = js_fn(w226, nullptr, 0); hangs_1111 = js_fn(w227, nullptr, 0); twin_1112 = js_fn(w228, nullptr, 0); still_1113 = js_fn(w231, nullptr, 0); 
PI_1053 = 3.14159265f;
TAU_1054 = ((float)(2) * PI_1053);
G_1055 = 36;
DT_1056 = ((float)(1) / (float)(120));
cl_1057 = js_fn(w177, nullptr, 0);
mix_1058 = js_fn(w178, nullptr, 0);
soft_1059 = js_fn(w179, nullptr, 0);
add_1060 = js_fn(w180, nullptr, 0);
sub_1061 = js_fn(w181, nullptr, 0);
dot_1062 = js_fn(w182, nullptr, 0);
len_1063 = js_fn(w183, nullptr, 0);
unit_1064 = js_fn(w184, nullptr, 0);
cross_1065 = js_fn(w185, nullptr, 0);
mid_1066 = js_fn(w186, nullptr, 0);
V t_1640 = js_mcall(js_newarr(N((float)(16))), W[700], M_keys, 0, nullptr); HIP_1067 = idx(t_1640, 0); CHEST_1068 = idx(t_1640, 1); HEAD_1069 = idx(t_1640, 2); SL_1070 = idx(t_1640, 3); SR_1071 = idx(t_1640, 4); EL_1072 = idx(t_1640, 5); ER_1073 = idx(t_1640, 6); HL_1074 = idx(t_1640, 7); HR_1075 = idx(t_1640, 8); PL_1076 = idx(t_1640, 9); PR_1077 = idx(t_1640, 10); KL_1078 = idx(t_1640, 11); KR_1079 = idx(t_1640, 12); FL_1080 = idx(t_1640, 13); FR_1081 = idx(t_1640, 14); NOSE_1082 = idx(t_1640, 15);

total_1084 = js_fn(w188, nullptr, 0);


rest_1087 = js_fn(w191, nullptr, 0);
heart_1088 = js_fn(w192, nullptr, 0);


BONES_1091 = js_fn(w196, nullptr, 0);
APART_1092 = js_fn(w197, nullptr, 0);
FIRM_1093 = js_arr(Vs({ N((float)(1100)), N((float)(1100)), N((float)(1000)), N((float)(1000)), N((float)(1000)), N((float)(760)), N((float)(760)), N((float)(620)), N((float)(620)), N((float)(1200)), N((float)(1200)), N((float)(1100)), N((float)(1100)), N((float)(1500)), N((float)(1500)), N((float)(1000)) }), 16);




out_1098 = js_fn(w218, nullptr, 0);
settle_1099 = js_fn(w219, nullptr, 0);
put_1100 = js_fn(w220, nullptr, 0);
copy_1101 = js_fn(w221, nullptr, 0);
ROOT_1102 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAY_1103 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
IDEAL_1104 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAS_1105 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
SPOT_1106 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);







set(js_global("window"), W[878], js_objlit(KT[271], Vs({ make_1094, twin_1112, still_1113, place_1086, at_1090, sizes_1083, total_1084, frames_1097, out_1098, add_1060, sub_1061, dot_1062, unit_1064, len_1063, mid_1066, mix_1058, cl_1057, soft_1059, cross_1065, js_objlit(KT[270], Vs({ HIP_1067, CHEST_1068, HEAD_1069, SL_1070, SR_1071, EL_1072, ER_1073, HL_1074, HR_1075, PL_1076, PR_1077, KL_1078, KR_1079, FL_1080, FR_1081, NOSE_1082 }), 16) }), 20), &C[1037]);

}
/* line, avatar-draw.js:12 */
static V b245(V p_1756, V w_1757, V c_1758, V close_1759) {
if (((js_len(p_1756) < (float)(1)))) { return UNDEF; }
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ idx(idx(p_1756, 0), 0), idx(idx(p_1756, 0), 1) }));
if (((js_len(p_1756) == (float)(1)))) { (void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ js_add(idx(idx(p_1756, 0), 0), 0.01f), idx(idx(p_1756, 0), 1) })); }
{ int i_1760 = 1; (void)i_1760; for (; (((float)(i_1760) < js_len(p_1756))); i_1760++) { (void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ idx(idx(p_1756, i_1760), 0), idx(idx(p_1756, i_1760), 1) })); } }
if (tru(close_1759)) { (void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr); }
set(g_1665, W[263], w_1757, &C[1038]);
set(g_1665, W[265], c_1758, &C[1039]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr);
return UNDEF;
}
static V w245(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b245((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* area, avatar-draw.js:13 */
static V b246(V p_1761, V c_1762, V round_1763) {
if (round_1763.t == T_UNDEF) round_1763 = N((float)(0)); if (((js_len(p_1761) < (float)(3)))) { return UNDEF; }
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ idx(idx(p_1761, 0), 0), idx(idx(p_1761, 0), 1) }));
{ int i_1764 = 1; (void)i_1764; for (; (((float)(i_1764) < js_len(p_1761))); i_1764++) { (void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ idx(idx(p_1761, i_1764), 0), idx(idx(p_1761, i_1764), 1) })); } }
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], c_1762, &C[1040]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
if (tru(round_1763)) { set(g_1665, W[263], round_1763, &C[1041]);
set(g_1665, W[265], c_1762, &C[1042]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w246(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b246((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ball, avatar-draw.js:14 */
static V b247(V x_1765, V y_1766, V r_1767, V c_1768) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[258], M_arc, 5, Vs({ x_1765, y_1766, N(mx((float)(0), num(r_1767))), N((float)(0)), N(TAU_1653) }));
set(g_1665, W[264], c_1768, &C[1043]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w247(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b247((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* oval, avatar-draw.js:15 */
static V b248(V x_1769, V y_1770, V a_1771, V b_1772, V turn_1773, V c_1774) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[879], M_ellipse, 7, Vs({ x_1769, y_1770, N(mx((float)(0), num(a_1771))), N(mx((float)(0), num(b_1772))), turn_1773, N((float)(0)), N(TAU_1653) }));
set(g_1665, W[264], c_1774, &C[1044]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w248(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b248((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* turn, avatar-draw.js:22 */
static V b256(V *E, V v_1835) {
return js_arr(Vs({ N(((num(idx(v_1835, 0)) * num(E[0])) - (num(idx(v_1835, 1)) * num(E[1])))), N(((num(idx(v_1835, 0)) * num(E[1])) + (num(idx(v_1835, 1)) * num(E[0])))), idx(v_1835, 2) }), 3);
}
static V w256(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b256(E, (n > 0 ? A[0] : UNDEF))); }
/* at, avatar-draw.js:11 */
static V b244(V p_1755) {
return js_arr(Vs({ js_add(ox_1667, (num(idx(p_1755, 0)) * num(S_1666))), N((num(oy_1668) - ((num(idx(p_1755, 1)) - (num(idx(p_1755, 2)) * 0.16f)) * num(S_1666)))) }), 2);
}
static V w244(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b244((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-draw.js:24 */
static V b257(V *E, float x_1836, float y_1837) {
x_1836 *= (num(E[0]) * (((y_1837 < (float)(0))) ? ((float)(1) - (((num(E[1]) * y_1837) * y_1837) * (((num(E[1]) < (float)(0))) ? (mx((float)(0), (1.15f + y_1837)) * (float)(2)) : (float)(1)))) : (float)(1)));
y_1837 *= num(E[2]);
return js_arr(Vs({ js_add(idx(E[3], 0), (((x_1836 * num(E[4])) + (y_1837 * num(E[5]))) * num(E[6]))), N((num(idx(E[3], 1)) - ((((-x_1836) * num(E[5])) + (y_1837 * num(E[4]))) * num(E[6])))) }), 2);
return UNDEF;
}
static V w257(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b257(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* see, avatar-draw.js:25 */
static V b258(V *E, float x_1838, float y_1839, float z_1840) {
return js_arr(Vs({ N((((num(idx(E[0], 0)) * x_1838) + (num(idx(E[1], 0)) * y_1839)) + (num(idx(E[2], 0)) * z_1840))), N((((num(idx(E[0], 1)) * x_1838) + (num(idx(E[1], 1)) * y_1839)) + (num(idx(E[2], 1)) * z_1840))), N((((num(idx(E[0], 2)) * x_1838) + (num(idx(E[1], 2)) * y_1839)) + (num(idx(E[2], 2)) * z_1840))) }), 3);
}
static V w258(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b258(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* pt, avatar-draw.js:25 */
static V b259(V *E, V x_1841, V y_1842, V z_1843) {
V q_1844 = js_call(E[0], 3, Vs({ x_1841, y_1842, z_1843 })); (void)q_1844;
V o_1845 = js_call(E[1], 2, Vs({ idx(q_1844, 0), idx(q_1844, 1) })); (void)o_1845;
(void)js_mcall(o_1845, W[270], M_push, 1, Vs({ idx(q_1844, 2) }));
return o_1845;
return UNDEF;
}
static V w259(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b259(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* headOf, avatar-draw.js:21 */
static V b255(V B_1814) {
V F_1815 = get(js_mcall(B_1814, W[848], M_none, 0, nullptr), W[510], &C[1045]); (void)F_1815;
float up_1816 = hyp(num(idx(get(F_1815, W[830], &C[1046]), 0)), num(idx(get(F_1815, W[830], &C[1047]), 1))); (void)up_1816;
int s_1817 = ((((num(idx(get(F_1815, W[832], &C[1048]), 2)) < (float)(0))) && ((up_1816 < 0.35f))) ? (-1) : 1); (void)s_1817;
float a_1818 = (((up_1816 > 0.35f)) ? atan2f(num(idx(get(F_1815, W[830], &C[1049]), 0)), num(idx(get(F_1815, W[830], &C[1050]), 1))) : atan2f(((-num(idx(get(F_1815, W[87], &C[1051]), 1))) * (float)(s_1817)), (num(idx(get(F_1815, W[87], &C[1052]), 0)) * (float)(s_1817)))); (void)a_1818;
float ca_1819 = cosf(a_1818); (void)ca_1819;
float sa_1820 = sinf(a_1818); (void)sa_1820;
V turn_1821 = js_fn(w256, Vs({ val(ca_1819), val(sa_1820) }), 2); (void)turn_1821;
V r_1822 = js_call(turn_1821, 1, Vs({ get(F_1815, W[87], &C[1053]) })); (void)r_1822;
V u_1823 = js_call(turn_1821, 1, Vs({ get(F_1815, W[830], &C[1054]) })); (void)u_1823;
V f_1824 = js_call(turn_1821, 1, Vs({ get(F_1815, W[832], &C[1055]) })); (void)f_1824;
V c_1825 = b244(get(F_1815, W[357], &C[1056])); (void)c_1825;
float K_1826 = (num(S_1666) * num(get(get(B_1814, W[815], &C[1057]), W[510], &C[1058]))); (void)K_1826;
V t_2927 = idx(TALL_1664, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_1814, W[814], &C[1059]), S(W[246]) }))); V W_1827 = idx(t_2927, 0); (void)W_1827; V T_1828 = idx(t_2927, 1); (void)T_1828; V J_1829 = idx(t_2927, 2); (void)J_1829;
V wide_1830 = js_call(mix_1650, 3, Vs({ N((float)(1)), W_1827, N(fabsf(num(idx(r_1822, 0)))) })); (void)wide_1830;
V tall_1831 = js_call(mix_1650, 3, Vs({ N((float)(1)), T_1828, N(mx((float)(0), num(idx(u_1823, 1)))) })); (void)tall_1831;
V put_1832 = js_fn(w257, Vs({ wide_1830, J_1829, tall_1831, c_1825, val(ca_1819), val(sa_1820), val(K_1826) }), 7); (void)put_1832;
V see_1833 = js_fn(w258, Vs({ r_1822, u_1823, f_1824 }), 3); (void)see_1833;
V pt_1834 = js_fn(w259, Vs({ see_1833, put_1832 }), 2); (void)pt_1834;
return js_objlit(KT[272], Vs({ N(a_1818), r_1822, u_1823, f_1824, c_1825, N(K_1826), put_1832, see_1833, pt_1834, wide_1830, get(B_1814, W[815], &C[1060]), B((num(idx(f_1824, 2)) < (-0.12f))) }), 12);
return UNDEF;
}
static V w255(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b255((n > 0 ? A[0] : UNDEF))); }
/* on, avatar-draw.js:29 */
static V b260(V H_1846, V x_1847, V y_1848, float size_1849, V fn_1850, V z_1851) {
V w_1852 = ((eq(z_1851, UNDEF)) ? N(sqrtf((((float)(1) - ((0.36f * num(x_1847)) * num(x_1847))) - ((0.36f * num(y_1848)) * num(y_1848))))) : z_1851); (void)w_1852;
V n_1853 = idx(js_mcall(H_1846, W[883], M_none, 3, Vs({ N((num(x_1847) * 0.85f)), N((num(y_1848) * 0.5f)), N(0.75f) })), 2); (void)n_1853;
if (((num(n_1853) < 0.1f))) { return UNDEF; }
V c_1854 = js_mcall(H_1846, W[884], M_none, 3, Vs({ x_1847, y_1848, w_1852 })); (void)c_1854;
V sx_1855 = js_call(cl_1651, 3, Vs({ N((num(idx(get(H_1846, W[87], &C[1061]), 0)) - ((0.45f * num(x_1847)) * num(idx(get(H_1846, W[832], &C[1062]), 0))))), N(0.12f), N(1.05f) })); (void)sx_1855;
V sy_1856 = js_call(cl_1651, 3, Vs({ idx(get(H_1846, W[830], &C[1063]), 1), N(0.25f), N((float)(1)) })); (void)sy_1856;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(c_1854, 0), idx(c_1854, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ get(H_1846, W[880], &C[1064]) }));
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ N(((num(sx_1855) * size_1849) * num(get(H_1846, W[881], &C[1065])))), N(((num(sy_1856) * size_1849) * num(get(H_1846, W[881], &C[1066])))) }));
(void)js_call(fn_1850, 0, nullptr);
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w260(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b260((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-draw.js:36 */
static V b262(V *E, V q_1881) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ N((num(idx(q_1881, 0)) * 1.01f)), N((num(idx(q_1881, 1)) * 1.01f)) }));
}
static V w262(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b262(E, (n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:38 */
static V b263(V q_1883) {
float l_1884 = ({ auto t_2928 = hyp(num(idx(q_1883, 0)), num(idx(q_1883, 1))); tru(t_2928) ? t_2928 : (float)(1); }); (void)l_1884;
return js_arr(Vs({ N((num(idx(q_1883, 0)) / l_1884)), N((num(idx(q_1883, 1)) / l_1884)) }), 2);
return UNDEF;
}
static V w263(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b263((n > 0 ? A[0] : UNDEF))); }
/* norm, avatar-draw.js:39 */
static float b264(V *E, float a_1885) {
a_1885 -= num(E[0]);
while (((a_1885 > PI_1652))) { a_1885 -= TAU_1653; }
while (((a_1885 <= (-PI_1652)))) { a_1885 += TAU_1653; }
return a_1885;
return 0;
}
static V w264(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b264(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:39 */
static V b265(V *E, V q_1886) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ N((num(idx(q_1886, 0)) * 1.01f)), N((num(idx(q_1886, 1)) * 1.01f)) }));
}
static V w265(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b265(E, (n > 0 ? A[0] : UNDEF))); }
/* cap, avatar-draw.js:34 */
static V b261(V H_1857, V height_1858, float fat_1859, V c_1860, V under_1861) {
int N_1862 = 48; (void)N_1862;
V p_1863 = js_arr(nullptr, 0); (void)p_1863;
int hid_1864 = 0; (void)hid_1864;
{ int i_1876 = 0; (void)i_1876; for (; ((i_1876 < N_1862)); i_1876++) { float a_1877 = (((float)(i_1876) / (float)(N_1862)) * TAU_1653); (void)a_1877;
V y_1878 = js_call(height_1858, 1, Vs({ N((((a_1877 > PI_1652)) ? (a_1877 - TAU_1653) : a_1877)) })); (void)y_1878;
float k_1879 = sqrtf(mx((float)(0), ((float)(1) - (num(y_1878) * num(y_1878))))); (void)k_1879;
V q_1880 = js_mcall(H_1857, W[883], M_none, 3, Vs({ N((sinf(a_1877) * k_1879)), y_1878, N((cosf(a_1877) * k_1879)) })); (void)q_1880;
if (((fabsf(num(y_1878)) > 0.985f))) { setidx(q_1880, 2, val((-1))); }
(void)js_mcall(p_1863, W[270], M_push, 1, Vs({ q_1880 }));
if (((fabsf(num(idx(q_1880, 2))) < 1e-9f))) { setidx(q_1880, 2, val(0)); }
if (((num(idx(q_1880, 2)) < (float)(0)))) { (void)hid_1864++; } } }
if ((((float)(hid_1864) == (float)(N_1862)))) { return UNDEF; }
if (!tru(hid_1864)) { return b246(js_mcall(p_1863, W[297], M_map, 1, Vs({ js_fn(w262, Vs({ H_1857 }), 1) })), c_1860, UNDEF); }
int i0_1865 = 0; (void)i0_1865;
while (!(((num(idx(idx(p_1863, (((i0_1865 + N_1862) - 1) % N_1862)), 2)) < (float)(0))) && ((num(idx(idx(p_1863, i0_1865), 2)) >= (float)(0))))) { (void)i0_1865++; }
V seen_1866 = js_arr(nullptr, 0); (void)seen_1866;
{ int i_1882 = 0; (void)i_1882; for (; (((i_1882 < N_1862)) && ((num(idx(idx(p_1863, ((i0_1865 + i_1882) % N_1862)), 2)) >= (float)(0)))); i_1882++) { (void)js_mcall(seen_1866, W[270], M_push, 1, Vs({ idx(p_1863, ((i0_1865 + i_1882) % N_1862)) })); } }
V rim_1867 = js_fn(w263, nullptr, 0); (void)rim_1867;
V A_1868 = js_call(rim_1867, 1, Vs({ idx(seen_1866, 0) })); (void)A_1868;
V Z_1869 = js_call(rim_1867, 1, Vs({ idx(seen_1866, (js_len(seen_1866) - (float)(1))) })); (void)Z_1869;
float way_1870 = (tru(under_1861) ? ((-PI_1652) / (float)(2)) : (PI_1652 / (float)(2))); (void)way_1870;
V a0_1871 = val(atan2f(num(idx(Z_1869, 1)), num(idx(Z_1869, 0)))); (void)a0_1871;
V a1_1872 = val(atan2f(num(idx(A_1868, 1)), num(idx(A_1868, 0)))); (void)a1_1872;
V norm_1873 = js_fn(w264, Vs({ val(way_1870) }), 1); (void)norm_1873;
a0_1871 = js_call(norm_1873, 1, Vs({ a0_1871 }));
a1_1872 = js_call(norm_1873, 1, Vs({ a1_1872 }));
V o_1874 = js_mcall(seen_1866, W[297], M_map, 1, Vs({ js_fn(w265, Vs({ H_1857 }), 1) })); (void)o_1874;
int n_1875 = 26; (void)n_1875;
{ int i_1887 = 0; (void)i_1887; for (; ((i_1887 <= n_1875)); i_1887++) { float t_1888 = ((float)(i_1887) / (float)(n_1875)); (void)t_1888;
V a_1889 = js_add(js_call(mix_1650, 3, Vs({ a0_1871, a1_1872, N(t_1888) })), way_1870); (void)a_1889;
float k_1890 = (1.01f + ((fat_1859 - (float)(1)) * mn(mn((float)(1), ((float)(5) * t_1888)), ((float)(5) * ((float)(1) - t_1888))))); (void)k_1890;
(void)js_mcall(o_1874, W[270], M_push, 1, Vs({ js_mcall(H_1857, W[882], M_none, 2, Vs({ N((cosf(num(a_1889)) * k_1890)), N((sinf(num(a_1889)) * k_1890)) })) })); } }
(void)b246(o_1874, c_1860, UNDEF);
return UNDEF;
}
static V w261(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b261((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b267(V *E, V p_2929) {
V y_1897 = idx(p_2929, 0); (void)y_1897; V r_1898 = idx(p_2929, 1); (void)r_1898; return js_objlit(KT[273], Vs({ N((float)(0)), N((num(idx(get(E[0], W[830], &C[1067]), 1)) * num(y_1897))), r_1898, N((num(r_1898) * fabsf(num(idx(get(E[0], W[830], &C[1068]), 2))))) }), 4);
}
static V w267(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b267(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b268(V __1899, V i_1900) {
return i_1900;
}
static V w268(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b268((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* el, avatar-draw.js:45 */
static V b269(V *E, V e_1901) {
V o_1902 = js_arr(nullptr, 0); (void)o_1902;
{ int i_1903 = 0; (void)i_1903; for (; ((i_1903 < 24)); i_1903++) { float a_1904 = (((float)(i_1903) / (float)(24)) * TAU_1653); (void)a_1904;
(void)js_mcall(o_1902, W[270], M_push, 1, Vs({ js_mcall(E[0], W[882], M_none, 2, Vs({ js_add(get(e_1901, W[219], &C[1070]), (cosf(a_1904) * num(get(e_1901, W[880], &C[1071])))), N((mx((-0.4f), num(get(e_1901, W[89], &C[1072]))) + (sinf(a_1904) * num(get(e_1901, W[689], &C[1073]))))) })) })); } }
return o_1902;
return UNDEF;
}
static V w269(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b269(E, (n > 0 ? A[0] : UNDEF))); }
/* rings, avatar-draw.js:43 */
static V b266(V H_1891, V list_1892, V c_1893) {
V E_1894 = js_mcall(list_1892, W[297], M_map, 1, Vs({ js_fn(w267, Vs({ H_1891 }), 1) })); (void)E_1894;
V order_1895 = js_mcall(E_1894, W[297], M_map, 1, Vs({ js_fn(w268, nullptr, 0) })); (void)order_1895;
if (((num(idx(get(H_1891, W[830], &C[1069]), 2)) < (float)(0)))) { (void)js_mcall(order_1895, W[299], M_reverse, 0, nullptr); }
V el_1896 = js_fn(w269, Vs({ H_1891 }), 1); (void)el_1896;
{ int j_1905 = 0; (void)j_1905; for (; (((float)(j_1905) < js_len(order_1895))); j_1905++) { V e_1906 = idx(E_1894, idx(order_1895, j_1905)); (void)e_1906;
(void)b246(js_call(el_1896, 1, Vs({ e_1906 })), c_1893, N((float)(1)));
if (tru(j_1905)) { V d_1907 = idx(E_1894, idx(order_1895, (j_1905 - 1))); (void)d_1907;
(void)b246(js_arr(Vs({ js_mcall(H_1891, W[882], M_none, 2, Vs({ N((-num(get(d_1907, W[880], &C[1074])))), get(d_1907, W[89], &C[1075]) })), js_mcall(H_1891, W[882], M_none, 2, Vs({ get(d_1907, W[880], &C[1076]), get(d_1907, W[89], &C[1077]) })), js_mcall(H_1891, W[882], M_none, 2, Vs({ get(e_1906, W[880], &C[1078]), get(e_1906, W[89], &C[1079]) })), js_mcall(H_1891, W[882], M_none, 2, Vs({ N((-num(get(e_1906, W[880], &C[1080])))), get(e_1906, W[89], &C[1081]) })) }), 4), c_1893, N((float)(1))); } } }
return UNDEF;
}
static V w266(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b266((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* long, avatar-draw.js:65 */
static V b279(float v_1937) {
return (((v_1937 < 0.5f)) ? js_call(mix_1650, 3, Vs({ N(0.45f), N((float)(1)), N((v_1937 * (float)(2))) })) : js_call(mix_1650, 3, Vs({ N((float)(1)), N((float)(2)), N(((v_1937 * (float)(2)) - (float)(1))) })));
}
static V w279(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b279((n > 0 ? num(A[0]) : NAN))); }
/* big, avatar-draw.js:65 */
static V b280(float v_1938) {
return (((v_1938 < 0.5f)) ? js_call(mix_1650, 3, Vs({ N(0.6f), N((float)(1)), N((v_1938 * (float)(2))) })) : js_call(mix_1650, 3, Vs({ N((float)(1)), N(1.6f), N(((v_1938 * (float)(2)) - (float)(1))) })));
}
static V w280(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b280((n > 0 ? num(A[0]) : NAN))); }
/* lock, avatar-draw.js:69 */
static V b282(V *E, V at_1952, V n_1953, float step_1954, float w_1955, V more_1956) {
return js_mcall(E[0], W[270], M_push, 1, Vs({ ({ V t_2930 = js_objlit(nullptr, nullptr, 0); js_put(t_2930, W[300], S(W[510])); js_put(t_2930, W[106], at_1952); js_put(t_2930, W[343], n_1953); js_put(t_2930, W[176], N((step_1954 * num(E[1])))); js_put(t_2930, W[834], N(2.4f)); js_put(t_2930, W[101], N((w_1955 * num(E[1])))); js_put(t_2930, W[184], S(W[174])); js_assign(t_2930, more_1956); t_2930; }) }));
}
static V w282(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b282(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* around, avatar-draw.js:70 */
static V b283(V a_1957, V y_1958, float r_1959) {
if (y_1958.t == T_UNDEF) y_1958 = N(0.05f); return js_arr(Vs({ N((sinf(num(a_1957)) * r_1959)), y_1958, N((cosf(num(a_1957)) * r_1959)) }), 3);
}
static V w283(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b283((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : 1.02f))); }
/* hangs, avatar-draw.js:68 */
static V b281(V av_1939, V D_1940) {
V strings_1941 = js_arr(nullptr, 0); (void)strings_1941;
V h_1942 = idx(HAIR_1687, js_mcall(P_1641, W[25], M_none, 2, Vs({ av_1939, S(W[174]) }))); (void)h_1942;
V L_1943 = b279(num(get(get(av_1939, W[174], &C[1082]), W[29], &C[1083]))); (void)L_1943;
V W_1944 = b280(num(get(get(av_1939, W[174], &C[1084]), W[26], &C[1085]))); (void)W_1944;
V T_1945 = get(D_1940, W[510], &C[1086]); (void)T_1945;
V lock_1946 = js_fn(w282, Vs({ strings_1941, T_1945 }), 2); (void)lock_1946;
V around_1947 = js_fn(w283, nullptr, 0); (void)around_1947;
if ((eq(get(h_1942, W[886], &C[1087]), S(W[887])))) { { int i_1960 = 0; (void)i_1960; for (; ((i_1960 < 9)); i_1960++) { V a_1961 = js_call(mix_1650, 3, Vs({ N(1.25f), N((TAU_1653 - 1.25f)), N(((float)(i_1960) / (float)(8))) })); (void)a_1961;
(void)js_call(lock_1946, 5, Vs({ js_call(around_1947, 2, Vs({ a_1961, N(0.12f) })), N((float)(2)), N((0.46f * num(L_1943))), N((0.52f * num(W_1944))), js_objlit(KT[274], Vs({ N(0.1f), js_arr(Vs({ N((sinf(num(a_1961)) * 0.25f)), N((float)((-1))), N((cosf(num(a_1961)) * 0.25f)) }), 3), S(W[888]) }), 3) })); } } }
if ((eq(get(h_1942, W[886], &C[1088]), S(W[889])))) { { int i_1962 = 0; (void)i_1962; for (; ((i_1962 < 9)); i_1962++) { V a_1963 = js_call(mix_1650, 3, Vs({ N(1.3f), N((TAU_1653 - 1.3f)), N(((float)(i_1962) / (float)(8))) })); (void)a_1963;
(void)js_call(lock_1946, 5, Vs({ js_call(around_1947, 2, Vs({ a_1963, N(0.15f) })), N((float)(3)), N((0.32f * num(L_1943))), N((0.46f * num(W_1944))), js_objlit(KT[275], Vs({ S(W[121]) }), 1) })); } } }
if ((eq(get(h_1942, W[886], &C[1089]), S(W[890])))) { { int i_1964 = 0; (void)i_1964; for (; ((i_1964 < 6)); i_1964++) { V a_1965 = js_call(mix_1650, 3, Vs({ N(2.1f), N((TAU_1653 - 2.1f)), N(((float)(i_1964) / (float)(5))) })); (void)a_1965;
(void)js_call(lock_1946, 5, Vs({ js_call(around_1947, 2, Vs({ a_1965, N((-0.15f)) })), N((float)(3)), N((0.36f * num(L_1943))), N((0.46f * num(W_1944))), js_objlit(KT[275], Vs({ S(W[888]) }), 1) })); } } }
if ((eq(get(h_1942, W[886], &C[1090]), S(W[71])))) { (void)js_call(lock_1946, 5, Vs({ js_arr(Vs({ N(0.88f), N((-0.05f)), N(0.1f) }), 3), N((float)(5)), N((0.4f * num(L_1943))), N((0.46f * num(W_1944))), js_objlit(KT[276], Vs({ S(W[891]), js_arr(Vs({ N((float)(1)), N(0.1f), N(0.1f) }), 3), N((float)(1)) }), 3) })); }
if (((eq(get(h_1942, W[886], &C[1091]), S(W[40]))) || (eq(get(h_1942, W[886], &C[1092]), S(W[892]))))) { bool wave_1966 = eq(get(h_1942, W[886], &C[1093]), S(W[892])); (void)wave_1966;
{ int i_1967 = 0; (void)i_1967; for (; ((i_1967 < 7)); i_1967++) { V a_1968 = js_call(mix_1650, 3, Vs({ N(1.75f), N((TAU_1653 - 1.75f)), N(((float)(i_1967) / (float)(6))) })); (void)a_1968;
(void)js_call(lock_1946, 5, Vs({ js_call(around_1947, 2, Vs({ a_1968, N(0.1f) })), N((float)(5)), N((0.5f * num(L_1943))), N((0.56f * num(W_1944))), js_objlit(KT[275], Vs({ ((wave_1966) ? S(W[121]) : S(W[888])) }), 1) })); } }
{ V l_2931 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2931.t != T_OBJ || l_2931.o->kind != K_ARR) js_bad("for of"); else for (int i_2932 = 0; i_2932 < l_2931.o->n; i_2932++) { V m_1969 = l_2931.o->v[i_2932]; (void)m_1969; { (void)js_call(lock_1946, 5, Vs({ js_call(around_1947, 3, Vs({ N((num(m_1969) * 1.36f)), N(0.2f), N(0.98f) })), N((float)(4)), N((0.5f * num(L_1943))), N((0.36f * num(W_1944))), js_objlit(KT[277], Vs({ ((wave_1966) ? S(W[121]) : S(W[888])), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1942, W[886], &C[1094]), S(W[891])))) { (void)js_call(lock_1946, 5, Vs({ js_arr(Vs({ N((float)(0)), N(0.62f), N((-0.86f)) }), 3), N((float)(6)), N((0.38f * num(L_1943))), N((0.52f * num(W_1944))), js_objlit(KT[278], Vs({ S(W[891]), js_arr(Vs({ N((float)(0)), N(0.45f), N((float)((-1))) }), 3) }), 2) })); }
if ((eq(get(h_1942, W[886], &C[1095]), S(W[893])))) { { V l_2934 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2934.t != T_OBJ || l_2934.o->kind != K_ARR) js_bad("for of"); else for (int i_2935 = 0; i_2935 < l_2934.o->n; i_2935++) { V m_1970 = l_2934.o->v[i_2935]; (void)m_1970; { (void)js_call(lock_1946, 5, Vs({ js_arr(Vs({ N((num(m_1970) * 0.93f)), N(0.3f), N((-0.3f)) }), 3), N((float)(4)), N((0.38f * num(L_1943))), N((0.46f * num(W_1944))), js_objlit(KT[278], Vs({ S(W[891]), js_arr(Vs({ m_1970, N(0.15f), N((-0.3f)) }), 3) }), 2) })); } } } }
if ((eq(get(h_1942, W[886], &C[1096]), S(W[894])))) { { V l_2937 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2937.t != T_OBJ || l_2937.o->kind != K_ARR) js_bad("for of"); else for (int i_2938 = 0; i_2938 < l_2937.o->n; i_2938++) { V m_1971 = l_2937.o->v[i_2938]; (void)m_1971; { (void)js_call(lock_1946, 5, Vs({ js_arr(Vs({ N((num(m_1971) * 0.9f)), N((-0.2f)), N((-0.3f)) }), 3), N((float)(5)), N((0.4f * num(L_1943))), N((0.34f * num(W_1944))), js_objlit(KT[277], Vs({ S(W[894]), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1942, W[886], &C[1097]), S(W[895])))) { { int i_1972 = 0; (void)i_1972; for (; ((i_1972 < 13)); i_1972++) { V a_1973 = js_call(mix_1650, 3, Vs({ N(1.62f), N((TAU_1653 - 1.62f)), N(((float)(i_1972) / (float)(12))) })); (void)a_1973;
(void)js_call(lock_1946, 5, Vs({ js_call(around_1947, 2, Vs({ a_1973, N((0.02f - (0.25f * (float)((i_1972 % 2))))) })), N((float)(4)), N((0.42f * num(L_1943))), N((0.2f * num(W_1944))), js_objlit(KT[275], Vs({ S(W[895]) }), 1) })); } }
{ V l_2940 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2940.t != T_OBJ || l_2940.o->kind != K_ARR) js_bad("for of"); else for (int i_2941 = 0; i_2941 < l_2940.o->n; i_2941++) { V m_1974 = l_2940.o->v[i_2941]; (void)m_1974; { { V l_2943 = js_arr(Vs({ js_arr(Vs({ N(1.1f), N(0.34f) }), 2), js_arr(Vs({ N(1.36f), N(0.4f) }), 2) }), 2); if (l_2943.t != T_OBJ || l_2943.o->kind != K_ARR) js_bad("for of"); else for (int i_2944 = 0; i_2944 < l_2943.o->n; i_2944++) { V t_2945 = l_2943.o->v[i_2944]; V a_1975 = idx(t_2945, 0); (void)a_1975; V l_1976 = idx(t_2945, 1); (void)l_1976; { (void)js_call(lock_1946, 5, Vs({ js_call(around_1947, 3, Vs({ N((num(m_1974) * num(a_1975))), N(0.3f), N((float)(1)) })), N((float)(4)), N((num(l_1976) * num(L_1943))), N((0.19f * num(W_1944))), js_objlit(KT[277], Vs({ S(W[895]), N((float)(1)) }), 2) })); } } } } } } }
if ((eq(js_mcall(P_1641, W[25], M_none, 2, Vs({ av_1939, S(W[199]) })), S(W[623])))) { { V l_2946 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2946.t != T_OBJ || l_2946.o->kind != K_ARR) js_bad("for of"); else for (int i_2947 = 0; i_2947 < l_2946.o->n; i_2947++) { V m_1977 = l_2946.o->v[i_2947]; (void)m_1977; { (void)js_mcall(strings_1941, W[270], M_push, 1, Vs({ js_objlit(KT[279], Vs({ S(W[606]), js_arr(Vs({ N((0.3f + (num(m_1977) * 0.1f))), N((-0.05f)), N((0.5f * num(get(D_1940, W[809], &C[1098])))) }), 3), N((float)(4)), N((0.36f * num(b280(num(get(get(av_1939, W[199], &C[1099]), W[26], &C[1100])))))), N(2.2f), N((0.36f * num(b280(num(get(get(av_1939, W[199], &C[1101]), W[26], &C[1102])))))), S(W[199]), S(W[896]), N((float)(1)) }), 9) })); } } } }
if ((eq(js_mcall(P_1641, W[25], M_none, 2, Vs({ av_1939, S(W[199]) })), S(W[627])))) { { int i_1978 = 0; (void)i_1978; for (; ((i_1978 < 6)); i_1978++) { V x_1979 = js_call(mix_1650, 3, Vs({ N((float)((-1))), N((float)(1)), N(((float)(i_1978) / (float)(5))) })); (void)x_1979;
(void)js_mcall(strings_1941, W[270], M_push, 1, Vs({ js_objlit(KT[280], Vs({ S(W[606]), js_arr(Vs({ N(((num(x_1979) * num(get(D_1940, W[806], &C[1103]))) * 0.95f)), N((-0.02f)), N(((-0.42f) * num(get(D_1940, W[809], &C[1104])))) }), 3), N((float)(6)), N(((0.16f * num(js_add(get(D_1940, W[804], &C[1105]), get(D_1940, W[803], &C[1106])))) * num(js_call(mix_1650, 3, Vs({ N(0.7f), N(1.15f), get(get(av_1939, W[199], &C[1107]), W[26], &C[1108]) }))))), N(3.2f), N(0.2f), S(W[199]), S(W[897]), N(0.05f), js_arr(Vs({ N((num(x_1979) * 0.5f)), N((float)((-1))), N((-0.35f)) }), 3) }), 10) })); } } }
if ((eq(js_mcall(P_1641, W[25], M_none, 2, Vs({ av_1939, S(W[390]) })), S(W[662])))) { (void)js_mcall(strings_1941, W[270], M_push, 1, Vs({ js_objlit(KT[281], Vs({ S(W[249]), js_arr(Vs({ N((float)(0)), N(0.1f), N(0.1f) }), 3), N((float)(6)), N(0.62f), N((float)(5)), N(0.9f), N(0.05f), S(W[390]), S(W[898]) }), 9) })); }
if ((eq(js_mcall(P_1641, W[25], M_none, 2, Vs({ av_1939, S(W[375]) })), S(W[578])))) { { V l_2949 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2949.t != T_OBJ || l_2949.o->kind != K_ARR) js_bad("for of"); else for (int i_2950 = 0; i_2950 < l_2949.o->n; i_2950++) { V m_1980 = l_2949.o->v[i_2950]; (void)m_1980; { (void)js_mcall(strings_1941, W[270], M_push, 1, Vs({ js_objlit(KT[279], Vs({ S(W[510]), js_arr(Vs({ N((num(m_1980) * 1.02f)), N((-0.12f)), N(0.1f) }), 3), N((float)(5)), N(0.42f), N((float)(2)), N(0.07f), S(W[375]), S(W[898]), N((float)(1)) }), 9) })); } } } }
V pants_1948 = js_mcall(P_1641, W[25], M_none, 2, Vs({ av_1939, S(W[383]) })); (void)pants_1948;
bool dress_1949 = eq(js_mcall(P_1641, W[25], M_none, 2, Vs({ av_1939, S(W[379]) })), S(W[434])); (void)dress_1949;
bool skirt_1950 = js_retest("kirt|Kilt|Tutu", pants_1948); (void)skirt_1950;
V hem_1951 = NUL_(); (void)hem_1951;
if (((dress_1949) || (skirt_1950))) { V s_1981 = ((dress_1949) ? get(av_1939, W[379], &C[1109]) : get(av_1939, W[383], &C[1110])); (void)s_1981;
V l_1982 = ((dress_1949) ? js_call(mix_1650, 3, Vs({ N(0.3f), N(0.62f), get(s_1981, W[26], &C[1111]) })) : ((eq(pants_1948, S(W[642]))) ? js_call(mix_1650, 3, Vs({ N(0.6f), N(0.95f), get(s_1981, W[29], &C[1112]) })) : ((eq(pants_1948, S(W[647]))) ? js_call(mix_1650, 3, Vs({ N(0.12f), N(0.3f), get(s_1981, W[29], &C[1113]) })) : ((eq(pants_1948, S(W[646]))) ? js_call(mix_1650, 3, Vs({ N(0.3f), N(0.6f), get(s_1981, W[29], &C[1114]) })) : js_call(mix_1650, 3, Vs({ N(0.22f), N(0.55f), get(s_1981, W[29], &C[1115]) })))))); (void)l_1982;
hem_1951 = js_objlit(KT[282], Vs({ N(((num(idx(get(D_1940, W[193], &C[1116]), 0)) * num(get(D_1940, W[809], &C[1117]))) * 0.9f)), N((((num(idx(get(D_1940, W[193], &C[1118]), 0)) * num(get(D_1940, W[809], &C[1119]))) * ((dress_1949) ? 1.5f : (((eq(pants_1948, S(W[647]))) ? 1.9f : ((eq(pants_1948, S(W[646]))) ? 1.05f : 1.2f)) + (0.8f * num(get(s_1981, W[26], &C[1120])))))) + 0.15f)), N(((dress_1949) ? 0.55f : 0.4f)), N((num(l_1982) * num(get(D_1940, W[803], &C[1121])))), ((dress_1949) ? S(W[379]) : S(W[383])) }), 5); }
return js_objlit(KT[265], Vs({ strings_1941, hem_1951 }), 2);
return UNDEF;
}
static V w281(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b281((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:89 */
static float b285(V *E, V j_1998) {
return (0.5f * (((((float)(2) * num(idx(E[0], j_1998))) + ((num(idx(E[1], j_1998)) - num(idx(E[2], j_1998))) * num(E[3]))) + ((((((float)(2) * num(idx(E[2], j_1998))) - ((float)(5) * num(idx(E[0], j_1998)))) + ((float)(4) * num(idx(E[1], j_1998)))) - num(idx(E[4], j_1998))) * num(E[5]))) + (num(js_add(((((float)(3) * num(idx(E[0], j_1998))) - num(idx(E[2], j_1998))) - ((float)(3) * num(idx(E[1], j_1998)))), idx(E[4], j_1998))) * num(E[6]))));
}
static V w285(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b285(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b237(V *E, V i_1737) {
return N(js_parseint(js_mcall(E[0], W[302], M_slice, 2, Vs({ i_1737, js_add(i_1737, (float)(2)) })), (float)(16)));
}
static V w237(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b237(E, (n > 0 ? A[0] : UNDEF))); }
/* rgb, avatar-draw.js:6 */
static V b236(V h_1736) {
return js_mcall(js_arr(Vs({ N((float)(1)), N((float)(3)), N((float)(5)) }), 3), W[297], M_map, 1, Vs({ js_fn(w237, Vs({ h_1736 }), 1) }));
}
static V w236(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b236((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b239(V *E, V v_1743, V i_1744) {
return js_mcall(js_mcall(N(rnd(num(js_call(mix_1650, 3, Vs({ v_1743, idx(E[0], i_1744), E[1] }))))), W[900], M_toString, 1, Vs({ N((float)(16)) })), W[901], M_padStart, 2, Vs({ N((float)(2)), S(W[902]) }));
}
static V w239(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b239(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* tint, avatar-draw.js:6 */
static V b238(V a_1738, V b_1739, V k_1740) {
return js_tint(val(a_1738), val(b_1739), val(k_1740));
}
static V w238(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b238((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* lum, avatar-draw.js:7 */
static float b240(V h_1745) {
return num(js_lum(val(h_1745)));
}
static V w240(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b240((n > 0 ? A[0] : UNDEF))); }
/* down, avatar-draw.js:7 */
static V b241(V h_1749, V k_1750) {
if (k_1750.t == T_UNDEF) k_1750 = N(0.14f); return b238(h_1749, (((b240(h_1749) < 0.16f)) ? S(W[903]) : S(W[904])), k_1750);
}
static V w241(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b241((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* strand, avatar-draw.js:88 */
static V b284(V s_1983, V c_1984) {
V p_1985 = js_mcall(get(s_1983, W[703], &C[1122]), W[297], M_map, 1, Vs({ at_1669 })); (void)p_1985;
float n_1986 = js_len(p_1985); (void)n_1986;
float w_1987 = (num(get(s_1983, W[101], &C[1123])) * num(S_1666)); (void)w_1987;
if (((n_1986 < (float)(2)))) { return UNDEF; }
V q_1988 = js_arr(nullptr, 0); (void)q_1988;
{ int i_1989 = 0; (void)i_1989; for (; (((float)(i_1989) < (n_1986 - (float)(1)))); i_1989++) { V a_1990 = idx(p_1985, mx((float)(0), (float)((i_1989 - 1)))); (void)a_1990;
V b_1991 = idx(p_1985, i_1989); (void)b_1991;
V d_1992 = idx(p_1985, (i_1989 + 1)); (void)d_1992;
V e_1993 = idx(p_1985, mn((n_1986 - (float)(1)), (float)((i_1989 + 2)))); (void)e_1993;
{ int k_1994 = 0; (void)k_1994; for (; ((k_1994 < 4)); k_1994++) { float t_1995 = ((float)(k_1994) / (float)(4)); (void)t_1995;
float u_1996 = (t_1995 * t_1995); (void)u_1996;
float v_1997 = (u_1996 * t_1995); (void)v_1997;
(void)js_mcall(q_1988, W[270], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[297], M_map, 1, Vs({ js_fn(w285, Vs({ b_1991, d_1992, a_1990, val(t_1995), e_1993, val(u_1996), val(v_1997) }), 7) })) })); } } } }
(void)js_mcall(q_1988, W[270], M_push, 1, Vs({ idx(p_1985, (n_1986 - (float)(1))) }));
if ((eq(get(s_1983, W[118], &C[1124]), S(W[121])))) { { int i_1999 = 1; (void)i_1999; for (; (((float)(i_1999) < js_len(q_1988))); i_1999++) { V d_2000 = js_arr(Vs({ N((num(idx(idx(q_1988, i_1999), 0)) - num(idx(idx(q_1988, (i_1999 - 1)), 0)))), N((num(idx(idx(q_1988, i_1999), 1)) - num(idx(idx(q_1988, (i_1999 - 1)), 1)))) }), 2); (void)d_2000;
float l_2001 = ({ auto t_2952 = ({ V t_2953 = ({ V t_2954 = js_arr(nullptr, 0); js_push_all(t_2954, d_2000); t_2954; }); js_hypot(t_2953.o->n, t_2953.o->v); }); tru(t_2952) ? t_2952 : (float)(1); }); (void)l_2001;
float k_2002 = ((sinf(((float)(i_1999) * 1.05f)) * w_1987) * 0.3f); (void)k_2002;
setidx(q_1988, i_1999, js_arr(Vs({ N((num(idx(idx(q_1988, i_1999), 0)) - ((num(idx(d_2000, 1)) / l_2001) * k_2002))), js_add(idx(idx(q_1988, i_1999), 1), ((num(idx(d_2000, 0)) / l_2001) * k_2002)) }), 2)); } } }
if ((eq(get(s_1983, W[118], &C[1125]), S(W[891])))) { { int i_2003 = 1; (void)i_2003; for (; (((float)(i_2003) < js_len(q_1988))); i_2003++) { (void)b245(js_arr(Vs({ idx(q_1988, (i_2003 - 1)), idx(q_1988, i_2003) }), 2), N(((w_1987 * (0.55f + (0.9f * sinf((PI_1652 * mn((float)(1), ((((float)(i_2003) / js_len(q_1988)) * 0.78f) + 0.12f))))))) * ((((float)(i_2003) > (js_len(q_1988) - (float)(5)))) ? 0.72f : (float)(1)))), c_1984, UNDEF); } }
return UNDEF; }
if ((eq(get(s_1983, W[118], &C[1126]), S(W[894])))) { { int i_2004 = 0; (void)i_2004; for (; (((float)(i_2004) < js_len(q_1988))); ({ auto t_2955 = (i_2004 + 2); i_2004 = t_2955; t_2955; })) { (void)b247(idx(idx(q_1988, i_2004), 0), idx(idx(q_1988, i_2004), 1), N((w_1987 * 0.56f)), (tru((i_2004 % 4)) ? c_1984 : b241(c_1984, N(0.12f)))); } }
(void)b247(idx(idx(p_1985, (n_1986 - (float)(1))), 0), idx(idx(p_1985, (n_1986 - (float)(1))), 1), N((w_1987 * 0.36f)), b241(c_1984, N(0.3f)));
return UNDEF; }
(void)b245(q_1988, N(w_1987), c_1984, UNDEF);
return UNDEF;
}
static V w284(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b284((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b287(V *E, V j_2018) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_2018))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_2018)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_2018))));
}
static V w287(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b287(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b288(V *E, V j_2022) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_2022))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_2022)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_2022))));
}
static V w288(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b288(E, (n > 0 ? A[0] : UNDEF))); }
/* tufts, avatar-draw.js:96 */
static V b286(V tips_2005, V base_2006, float bend_2007) {
V o_2008 = js_arr(nullptr, 0); (void)o_2008;
{ int i_2009 = 0; (void)i_2009; for (; (((float)(i_2009) < js_len(tips_2005))); i_2009++) { V t_2010 = idx(tips_2005, i_2009); (void)t_2010;
V a_2011 = idx(base_2006, i_2009); (void)a_2011;
V b_2012 = idx(base_2006, (i_2009 + 1)); (void)b_2012;
V m_2013 = js_arr(Vs({ N(((num(js_add(idx(a_2011, 0), idx(t_2010, 0))) / (float)(2)) + ((bend_2007 * (num(idx(t_2010, 1)) - num(idx(a_2011, 1)))) * 0.25f))), N(((num(js_add(idx(a_2011, 1), idx(t_2010, 1))) / (float)(2)) - ((bend_2007 * (num(idx(t_2010, 0)) - num(idx(a_2011, 0)))) * 0.25f))) }), 2); (void)m_2013;
V n_2014 = js_arr(Vs({ N(((num(js_add(idx(b_2012, 0), idx(t_2010, 0))) / (float)(2)) + ((bend_2007 * (num(idx(t_2010, 1)) - num(idx(b_2012, 1)))) * 0.3f))), N(((num(js_add(idx(b_2012, 1), idx(t_2010, 1))) / (float)(2)) - ((bend_2007 * (num(idx(t_2010, 0)) - num(idx(b_2012, 0)))) * 0.3f))) }), 2); (void)n_2014;
{ int k_2015 = 0; (void)k_2015; for (; ((k_2015 <= 6)); k_2015++) { float s_2016 = ((float)(k_2015) / (float)(6)); (void)s_2016;
float u_2017 = ((float)(1) - s_2016); (void)u_2017;
(void)js_mcall(o_2008, W[270], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[297], M_map, 1, Vs({ js_fn(w287, Vs({ val(u_2017), a_2011, val(s_2016), m_2013, t_2010 }), 5) })) })); } }
{ int k_2019 = 1; (void)k_2019; for (; ((k_2019 <= 6)); k_2019++) { float s_2020 = ((float)(k_2019) / (float)(6)); (void)s_2020;
float u_2021 = ((float)(1) - s_2020); (void)u_2021;
(void)js_mcall(o_2008, W[270], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[297], M_map, 1, Vs({ js_fn(w288, Vs({ val(u_2021), t_2010, val(s_2020), n_2014, b_2012 }), 5) })) })); } } } }
return o_2008;
return UNDEF;
}
static V w286(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b286((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN))); }
/* F, avatar-draw.js:100 */
static V b290(V *E, V v_2035) {
return ((tru(E[0])) ? N(mn(num(v_2035), 0.5f)) : v_2035);
}
static V w290(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b290(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b291(V *E, V t_2090) {
return js_arr(Vs({ N((num(idx(t_2090, 0)) * ((float)(1) + (0.08f * (num(E[0]) - (float)(1)))))), N((num(idx(t_2090, 1)) * ((float)(1) + (0.25f * (num(E[0]) - (float)(1)))))) }), 2);
}
static V w291(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b291(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b292(V *E, V t_2091) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ N(((num(idx(t_2091, 0)) * num(E[1])) / 1.1f)), idx(t_2091, 1) }));
}
static V w292(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b292(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b293(V *E, V t_2094, V i_2095) {
V b_2096 = js_arr(Vs({ N((num(js_add(idx(idx(BASE_1694, i_2095), 0), idx(idx(BASE_1694, js_add(i_2095, (float)(1))), 0))) / (float)(2))), N((num(js_add(idx(idx(BASE_1694, i_2095), 1), idx(idx(BASE_1694, js_add(i_2095, (float)(1))), 1))) / (float)(2))) }), 2); (void)b_2096;
return js_arr(Vs({ js_add(idx(b_2096, 0), ((num(idx(t_2094, 0)) - num(idx(b_2096, 0))) * num(E[0]))), js_add(idx(b_2096, 1), ((num(idx(t_2094, 1)) - num(idx(b_2096, 1))) * num(E[0]))) }), 2);
return UNDEF;
}
static V w293(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b293(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b294(V *E, V t_2097) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ N((((num(idx(t_2097, 0)) * (float)(num(E[1]))) * num(E[2])) / 1.02f)), N(((num(idx(t_2097, 1)) * num(E[2])) / 1.02f)) }));
}
static V w294(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b294(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b295(V *E, V t_2098, V i_2099) {
return js_arr(Vs({ idx(t_2098, 0), js_call(mix_1650, 3, Vs({ idx(idx(FRONT_1696, i_2099), 1), idx(t_2098, 1), js_call(cl_1651, 3, Vs({ N((0.4f + (0.6f * num(E[0])))), N((float)(0)), N(1.5f) })) })) }), 2);
}
static V w295(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b295(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b296(V *E, V t_2100) {
V q_2101 = js_mcall(E[0], W[883], M_none, 3, Vs({ idx(t_2100, 0), idx(t_2100, 1), N(sqrtf(mx((float)(0), (((float)(1) - (num(idx(t_2100, 0)) * num(idx(t_2100, 0)))) - (num(idx(t_2100, 1)) * num(idx(t_2100, 1))))))) })); (void)q_2101;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2101, 0), idx(q_2101, 1) }));
return UNDEF;
}
static V w296(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b296(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:115 */
static V b297(V *E, V t_2104) {
V q_2105 = js_mcall(E[0], W[883], M_none, 3, Vs({ idx(t_2104, 0), idx(t_2104, 1), idx(t_2104, 2) })); (void)q_2105;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2105, 0), idx(q_2105, 1) }));
return UNDEF;
}
static V w297(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b297(E, (n > 0 ? A[0] : UNDEF))); }
/* mid2, avatar-draw.js:48 */
static V b271(V a_1921, V b_1922) {
return js_arr(Vs({ N((num(js_add(idx(a_1921, 0), idx(b_1922, 0))) / (float)(2))), N((num(js_add(idx(a_1921, 1), idx(b_1922, 1))) / (float)(2))) }), 2);
}
static V w271(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b271((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* smooth, avatar-draw.js:48 */
static V b270(V p_1908, float n_1909) {
V o_1910 = js_arr(nullptr, 0); (void)o_1910;
float N_1911 = js_len(p_1908); (void)N_1911;
{ int i_1912 = 0; (void)i_1912; for (; (((float)(i_1912) < N_1911)); i_1912++) { V a_1913 = idx(p_1908, fmodf((((float)(i_1912) + N_1911) - (float)(1)), N_1911)); (void)a_1913;
V b_1914 = idx(p_1908, i_1912); (void)b_1914;
V c_1915 = idx(p_1908, fmodf((float)((i_1912 + 1)), N_1911)); (void)c_1915;
V m_1916 = b271(a_1913, b_1914); (void)m_1916;
V e_1917 = b271(b_1914, c_1915); (void)e_1917;
{ int k_1918 = 0; (void)k_1918; for (; (((float)(k_1918) < n_1909)); k_1918++) { float t_1919 = ((float)(k_1918) / n_1909); (void)t_1919;
float u_1920 = ((float)(1) - t_1919); (void)u_1920;
(void)js_mcall(o_1910, W[270], M_push, 1, Vs({ js_arr(Vs({ N(((((u_1920 * u_1920) * num(idx(m_1916, 0))) + ((((float)(2) * u_1920) * t_1919) * num(idx(b_1914, 0)))) + ((t_1919 * t_1919) * num(idx(e_1917, 0))))), N(((((u_1920 * u_1920) * num(idx(m_1916, 1))) + ((((float)(2) * u_1920) * t_1919) * num(idx(b_1914, 1)))) + ((t_1919 * t_1919) * num(idx(e_1917, 1))))) }), 2) })); } } } }
return o_1910;
return UNDEF;
}
static V w270(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b270((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(4)))); }
/* hairTop, avatar-draw.js:99 */
static V b289(V B_2023, V H_2024, V back_2025) {
V h_2026 = idx(HAIR_1687, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2023, W[814], &C[1127]), S(W[174]) }))); (void)h_2026;
V c_2027 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2023, W[814], &C[1128]), S(W[174]) })); (void)c_2027;
V hat_2028 = idx(HATS_1688, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2023, W[814], &C[1129]), S(W[173]) }))); (void)hat_2028;
V L_2029 = b279(num(get(get(get(B_2023, W[814], &C[1130]), W[174], &C[1131]), W[29], &C[1132]))); (void)L_2029;
V W_2030 = b280(num(get(get(get(B_2023, W[814], &C[1133]), W[174], &C[1134]), W[26], &C[1135]))); (void)W_2030;
bool low_2031 = eq(hat_2028, N((float)(1))); (void)low_2031;
float fat_2032 = ((float)(1) + ((num(({ auto t_2957 = get(h_2026, W[905], &C[1136]); tru(t_2957) ? t_2957 : N((float)(1)); })) - (float)(1)) * num(W_2030))); (void)fat_2032;
V F_2033 = js_fn(w290, Vs({ val(low_2031) }), 1); (void)F_2033;
bool front_2034 = (num(idx(get(H_2024, W[832], &C[1137]), 2)) >= (float)(0)); (void)front_2034;
if (tru(get(h_2026, W[906], &C[1138]))) { float R_2036 = ((1.18f + (0.42f * num(L_2029))) * ((low_2031) ? 0.92f : (float)(1))); (void)R_2036;
V q_2037 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N((float)(0)), N(((low_2031) ? 0.1f : 0.3f)), N((-0.18f)) })); (void)q_2037;
V o_2038 = js_mcall(H_2024, W[882], M_none, 2, Vs({ idx(q_2037, 0), idx(q_2037, 1) })); (void)o_2038;
if ((eq(back_2025, B(front_2034)))) { (void)b247(idx(o_2038, 0), idx(o_2038, 1), N(((R_2036 * (0.8f + (0.2f * num(W_2030)))) * num(get(H_2024, W[881], &C[1139])))), c_2027); } }
{ V l_2958 = ({ auto t_2961 = get(h_2026, W[907], &C[1140]); tru(t_2961) ? t_2961 : js_arr(nullptr, 0); }); if (l_2958.t != T_OBJ || l_2958.o->kind != K_ARR) js_bad("for of"); else for (int i_2959 = 0; i_2959 < l_2958.o->n; i_2959++) { V t_2960 = l_2958.o->v[i_2959]; V x_2039 = idx(t_2960, 0); (void)x_2039; V y_2040 = idx(t_2960, 1); (void)y_2040; V z_2041 = idx(t_2960, 2); (void)z_2041; V r_2042 = idx(t_2960, 3); (void)r_2042; { if (((low_2031) && ((num(y_2040) > 0.5f)))) { continue; }
float k_2043 = (num(r_2042) * num(W_2030)); (void)k_2043;
V q_2044 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N((num(x_2039) * ((float)(1) + (0.25f * (num(W_2030) - (float)(1)))))), js_add(y_2040, ((num(W_2030) - (float)(1)) * 0.3f)), z_2041 })); (void)q_2044;
V o_2045 = js_mcall(H_2024, W[882], M_none, 2, Vs({ idx(q_2044, 0), idx(q_2044, 1) })); (void)o_2045;
if ((eq(B((num(idx(q_2044, 2)) < (float)(0))), back_2025))) { (void)b247(idx(o_2045, 0), idx(o_2045, 1), N((k_2043 * num(get(H_2024, W[881], &C[1141])))), b241(c_2027, N(0.06f))); } } } }
if (tru(get(h_2026, W[908], &C[1142]))) { float R_2046 = (0.27f * num(W_2030)); (void)R_2046;
float far_2047 = ((float)(1) + (0.1f * num(L_2029))); (void)far_2047;
{ int k_2048 = 0; (void)k_2048; for (; ((k_2048 < 3)); k_2048++) { V y_2049 = idx(js_arr(Vs({ N(0.5f), N(0.86f), N(1.f) }), 3), k_2048); (void)y_2049;
V n_2050 = idx(js_arr(Vs({ N((float)(13)), N((float)(8)), N((float)(1)) }), 3), k_2048); (void)n_2050;
if (((low_2031) && tru(k_2048))) { break; }
{ int i_2051 = 0; (void)i_2051; for (; (((float)(i_2051) < num(n_2050))); i_2051++) { float a_2052 = ((((float)(i_2051) / num(n_2050)) * TAU_1653) + ((float)(k_2048) * 0.3f)); (void)a_2052;
float r_2053 = ((sqrtf(mx((float)(0), ((float)(1) - (num(y_2049) * num(y_2049))))) * far_2047) + ((((float)(k_2048) == (float)(1))) ? 0.1f : (float)(0))); (void)r_2053;
float lower_2054 = ((((fabsf((((a_2052 > PI_1652)) ? (a_2052 - TAU_1653) : a_2052)) > 1.2f)) && (((float)(k_2048) == (float)(0)))) ? 0.32f : (float)(0)); (void)lower_2054;
V q_2055 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N((sinf(a_2052) * (r_2053 + (lower_2054 * 0.4f)))), N(((num(y_2049) - lower_2054) + ((((float)(k_2048) == (float)(2))) ? (0.12f * num(L_2029)) : (float)(0)))), N((cosf(a_2052) * (r_2053 + (lower_2054 * 0.4f)))) })); (void)q_2055;
if ((eq(B((num(idx(q_2055, 2)) < (float)(0))), back_2025))) { V o_2056 = js_mcall(H_2024, W[882], M_none, 2, Vs({ idx(q_2055, 0), idx(q_2055, 1) })); (void)o_2056;
(void)b247(idx(o_2056, 0), idx(o_2056, 1), N((((R_2046 * ((((float)(k_2048) == (float)(2))) ? 1.3f : (float)(1))) * num(js_call(mix_1650, 3, Vs({ N(0.8f), N(1.25f), get(get(get(B_2023, W[814], &C[1143]), W[174], &C[1144]), W[29], &C[1145]) })))) * num(get(H_2024, W[881], &C[1146])))), c_2027); } } } } } }
if ((tru(get(h_2026, W[909], &C[1147])) && !(low_2031))) { float d_2057 = ((num(L_2029) * 0.5f) * (0.7f + (0.3f * num(W_2030)))); (void)d_2057;
{ V l_2962 = js_arr(Vs({ js_arr(Vs({ N(0.45f), N((float)(12)) }), 2), js_arr(Vs({ N(0.78f), N((float)(8)) }), 2), js_arr(Vs({ N(0.98f), N((float)(1)) }), 2) }), 3); if (l_2962.t != T_OBJ || l_2962.o->kind != K_ARR) js_bad("for of"); else for (int i_2963 = 0; i_2963 < l_2962.o->n; i_2963++) { V t_2964 = l_2962.o->v[i_2963]; V y_2058 = idx(t_2964, 0); (void)y_2058; V n_2059 = idx(t_2964, 1); (void)n_2059; { { int i_2060 = 0; (void)i_2060; for (; (((float)(i_2060) < num(n_2059))); i_2060++) { V a_2061 = js_add((((float)(i_2060) / num(n_2059)) * TAU_1653), y_2058); (void)a_2061;
float k_2062 = sqrtf(((float)(1) - (num(y_2058) * num(y_2058)))); (void)k_2062;
float ff_2063 = (cosf(num(a_2061)) * k_2062); (void)ff_2063;
V q_2064 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N((sinf(num(a_2061)) * k_2062)), y_2058, N(ff_2063) })); (void)q_2064;
if (((!eq(B((num(idx(q_2064, 2)) < (float)(0))), back_2025)) || (((num(y_2058) < 0.5f)) && ((ff_2063 > 0.3f))))) { continue; }
float t_2065 = ((float)(1) + d_2057); (void)t_2065;
V tip_2066 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N(((sinf(num(a_2061)) * k_2062) * t_2065)), N(((num(y_2058) * t_2065) + (0.1f * d_2057))), N((ff_2063 * t_2065)) })); (void)tip_2066;
V p_2067 = js_mcall(H_2024, W[882], M_none, 2, Vs({ idx(tip_2066, 0), idx(tip_2066, 1) })); (void)p_2067;
V m_2068 = js_mcall(H_2024, W[882], M_none, 2, Vs({ N((num(idx(q_2064, 0)) * 0.96f)), N((num(idx(q_2064, 1)) * 0.96f)) })); (void)m_2068;
V v_2069 = js_arr(Vs({ N((num(idx(p_2067, 0)) - num(idx(m_2068, 0)))), N((num(idx(p_2067, 1)) - num(idx(m_2068, 1)))) }), 2); (void)v_2069;
float l_2070 = ({ auto t_2965 = ({ V t_2966 = ({ V t_2967 = js_arr(nullptr, 0); js_push_all(t_2967, v_2069); t_2967; }); js_hypot(t_2966.o->n, t_2966.o->v); }); tru(t_2965) ? t_2965 : (float)(1); }); (void)l_2070;
float w_2071 = ((0.24f * num(W_2030)) * num(get(H_2024, W[881], &C[1148]))); (void)w_2071;
V e_2072 = js_arr(Vs({ N((((-num(idx(v_2069, 1))) / l_2070) * w_2071)), N(((num(idx(v_2069, 0)) / l_2070) * w_2071)) }), 2); (void)e_2072;
(void)b246(js_arr(Vs({ js_arr(Vs({ js_add(idx(m_2068, 0), idx(e_2072, 0)), js_add(idx(m_2068, 1), idx(e_2072, 1)) }), 2), p_2067, js_arr(Vs({ N((num(idx(m_2068, 0)) - num(idx(e_2072, 0)))), N((num(idx(m_2068, 1)) - num(idx(e_2072, 1)))) }), 2) }), 3), c_2027, N((0.06f * num(get(H_2024, W[881], &C[1149]))))); } } } } } }
if ((tru(get(h_2026, W[910], &C[1150])) && !(low_2031))) { V o_2073 = js_arr(nullptr, 0); (void)o_2073;
{ int i_2074 = 0; (void)i_2074; for (; ((i_2074 <= 10)); i_2074++) { V a_2075 = js_call(mix_1650, 3, Vs({ N((-0.95f)), N(1.9f), N(((float)(i_2074) / (float)(10))) })); (void)a_2075;
float y_2076 = cosf(num(a_2075)); (void)y_2076;
float z_2077 = (-sinf(num(a_2075))); (void)z_2077;
float t_2078 = ((float)(1) + ((0.55f * num(L_2029)) * (0.75f + (0.25f * (float)((i_2074 % 2)))))); (void)t_2078;
V q_2079 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N((float)(0)), N((y_2076 * 0.97f)), N((z_2077 * 0.97f)) })); (void)q_2079;
V s_2080 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N((float)(0)), N((y_2076 * t_2078)), N((z_2077 * t_2078)) })); (void)s_2080;
(void)js_mcall(o_2073, W[270], M_push, 1, Vs({ js_arr(Vs({ js_mcall(H_2024, W[882], M_none, 2, Vs({ idx(q_2079, 0), idx(q_2079, 1) })), js_mcall(H_2024, W[882], M_none, 2, Vs({ idx(s_2080, 0), idx(s_2080, 1) })), idx(q_2079, 2) }), 3) })); } }
{ int i_2081 = 0; (void)i_2081; for (; (((float)(i_2081) < js_len(o_2073))); i_2081++) { if ((eq(B((num(idx(idx(o_2073, i_2081), 2)) < (float)(0))), back_2025))) { (void)b245(js_arr(Vs({ idx(idx(o_2073, i_2081), 0), idx(idx(o_2073, i_2081), 1) }), 2), N(((0.27f * num(W_2030)) * num(get(H_2024, W[881], &C[1151])))), c_2027, UNDEF); } } }
if (!tru(back_2025)) { { int i_2082 = 1; (void)i_2082; for (; (((float)(i_2082) < js_len(o_2073))); i_2082++) { if ((((num(idx(idx(o_2073, i_2082), 2)) >= (-0.1f))) && ((num(idx(idx(o_2073, (i_2082 - 1)), 2)) >= (-0.1f))))) { (void)b245(js_arr(Vs({ idx(idx(o_2073, (i_2082 - 1)), 0), idx(idx(o_2073, i_2082), 0) }), 2), N(((0.3f * num(W_2030)) * num(get(H_2024, W[881], &C[1152])))), c_2027, UNDEF); } } } } }
if (tru(back_2025)) { return UNDEF; }
if ((tru(get(h_2026, W[109], &C[1153])) && (!eq(get(h_2026, W[109], &C[1154]), S(W[911]))))) { (void)b261(H_2024, idx(LINE_1686, get(h_2026, W[109], &C[1155])), fat_2032, (tru(get(h_2026, W[912], &C[1156])) ? b238(({ auto t_2968 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2023, W[814], &C[1157]), S(W[358]) })); tru(t_2968) ? c_2027 : t_2968; }), idx(get(get(P_1641, W[675], &C[1158]), W[496], &C[1159]), get(get(get(B_2023, W[814], &C[1160]), W[358], &C[1161]), W[357], &C[1162])), N(0.35f)) : c_2027), UNDEF); }
if (tru(get(h_2026, W[913], &C[1163]))) { (void)b261(H_2024, get(LINE_1686, W[914], &C[1164]), 1.015f, b238(c_2027, idx(get(get(P_1641, W[675], &C[1165]), W[496], &C[1166]), get(get(get(B_2023, W[814], &C[1167]), W[358], &C[1168]), W[357], &C[1169])), N(0.55f)), UNDEF);
(void)b261(H_2024, get(LINE_1686, W[315], &C[1170]), fat_2032, c_2027, UNDEF); }
if (tru(get(h_2026, W[210], &C[1171]))) { { int k_2083 = (-4); (void)k_2083; for (; ((k_2083 <= 4)); k_2083++) { V o_2084 = js_arr(nullptr, 0); (void)o_2084;
{ int i_2085 = 0; (void)i_2085; for (; ((i_2085 <= 10)); i_2085++) { V a_2086 = js_call(mix_1650, 3, Vs({ N(0.62f), N((-0.9f)), N(((float)(i_2085) / (float)(10))) })); (void)a_2086;
float x_2087 = ((float)(k_2083) * 0.2f); (void)x_2087;
float e_2088 = sqrtf(mx((float)(0), ((float)(1) - (x_2087 * x_2087)))); (void)e_2088;
V q_2089 = js_mcall(H_2024, W[883], M_none, 3, Vs({ N((x_2087 * 1.02f)), N(((cosf(num(a_2086)) * e_2088) * 1.03f)), N(((sinf(num(a_2086)) * e_2088) * 1.03f)) })); (void)q_2089;
if (((num(idx(q_2089, 2)) > (float)(0)))) { (void)js_mcall(o_2084, W[270], M_push, 1, Vs({ js_mcall(H_2024, W[882], M_none, 2, Vs({ idx(q_2089, 0), idx(q_2089, 1) })) })); } } }
(void)b245(o_2084, N(((0.05f * num(W_2030)) * num(get(H_2024, W[881], &C[1172])))), b238(c_2027, idx(get(get(P_1641, W[675], &C[1173]), W[496], &C[1174]), get(get(get(B_2023, W[814], &C[1175]), W[358], &C[1176]), W[357], &C[1177])), N(0.5f)), UNDEF); } } }
if ((tru(get(h_2026, W[915], &C[1178])) && !(low_2031))) { (void)b246(js_mcall(b286(js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.86f)), N(0.98f) }), 2), js_arr(Vs({ N((-0.5f)), N(1.22f) }), 2), js_arr(Vs({ N((-0.05f)), N(1.3f) }), 2), js_arr(Vs({ N(0.4f), N(1.24f) }), 2), js_arr(Vs({ N(0.8f), N(1.f) }), 2) }), 5), W[297], M_map, 1, Vs({ js_fn(w291, Vs({ L_2029 }), 1) })), js_arr(Vs({ js_arr(Vs({ N((-0.98f)), N(0.5f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.36f)), N(1.02f) }), 2), js_arr(Vs({ N(0.1f), N(1.08f) }), 2), js_arr(Vs({ N(0.55f), N(0.97f) }), 2), js_arr(Vs({ N(0.94f), N(0.55f) }), 2) }), 6), (float)((-1))), W[297], M_map, 1, Vs({ js_fn(w292, Vs({ H_2024, val(fat_2032) }), 2) })), c_2027, UNDEF); }
if (tru(get(h_2026, W[916], &C[1179]))) { int m_2092 = (tru(get(H_2024, W[885], &C[1180])) ? (-1) : 1); (void)m_2092;
if (!(low_2031)) { V T_2093 = js_mcall(TIPS_1695, W[297], M_map, 1, Vs({ js_fn(w293, Vs({ L_2029 }), 1) })); (void)T_2093;
(void)b246(js_mcall(js_mcall(b286(T_2093, BASE_1694, (float)((-1))), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), N(0.62f) }), 2), js_arr(Vs({ N((-0.8f)), N(0.62f) }), 2) }), 2) })), W[297], M_map, 1, Vs({ js_fn(w294, Vs({ H_2024, val(m_2092), val(fat_2032) }), 3) })), c_2027, UNDEF); }
if (((num(idx(get(H_2024, W[832], &C[1181]), 2)) > 0.1f))) { (void)b246(js_mcall(js_mcall(b286(js_mcall(DROP_1697, W[297], M_map, 1, Vs({ js_fn(w295, Vs({ L_2029 }), 1) })), FRONT_1696, (-0.6f)), W[298], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N(0.8f) }), 2), js_arr(Vs({ N(0.6f), N(0.8f) }), 2) }), 2) })), W[297], M_map, 1, Vs({ js_fn(w296, Vs({ H_2024 }), 1) })), c_2027, UNDEF); } }
if (((tru(get(h_2026, W[917], &C[1182])) && !(low_2031)) && ((num(idx(get(H_2024, W[832], &C[1183]), 2)) > (-0.4f))))) { float k_2102 = (num(L_2029) * 0.9f); (void)k_2102;
V o_2103 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.62f), N(0.4f) }), 3), js_arr(Vs({ N((-0.86f)), N(0.95f), N(0.5f) }), 3), js_arr(Vs({ N((-0.55f)), N((1.f + (0.38f * k_2102))), N(0.55f) }), 3), js_arr(Vs({ N(0.1f), N((1.02f + (0.62f * k_2102))), N(0.6f) }), 3), js_arr(Vs({ N(0.78f), N((0.98f + (0.48f * k_2102))), N(0.6f) }), 3), js_arr(Vs({ N(0.98f), N(0.98f), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N(0.74f), N(0.45f) }), 3), js_arr(Vs({ N(0.2f), N(0.66f), N(0.72f) }), 3), js_arr(Vs({ N((-0.3f)), N(0.6f), N(0.75f) }), 3) }), 9), W[297], M_map, 1, Vs({ js_fn(w297, Vs({ H_2024 }), 1) })); (void)o_2103;
(void)b246(b270(o_2103, (float)(4)), c_2027, UNDEF); }
return UNDEF;
}
static V w289(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b289((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* seg, avatar-draw.js:120 */
static V b300(V c_2111, V w_2112, V p_2969) {
V p_2113 = p_2969; (void)p_2113; (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ idx(p_2113, 0), idx(p_2113, 1) }));
if (((js_len(p_2113) == (float)(6)))) { (void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ idx(p_2113, 2), idx(p_2113, 3), idx(p_2113, 4), idx(p_2113, 5) })); } else { if (((js_len(p_2113) == (float)(8)))) { (void)({ V t_2970 = g_1665; V t_2971 = ({ V t_2972 = js_arr(nullptr, 0); js_push_all(t_2972, js_mcall(p_2113, W[302], M_slice, 1, Vs({ N((float)(2)) }))); t_2972; }); js_mcall(t_2970, W[325], M_bezierCurveTo, t_2971.o->n, t_2971.o->v); }); } else { { int i_2114 = 2; (void)i_2114; for (; (((float)(i_2114) < js_len(p_2113))); ({ auto t_2973 = (i_2114 + 2); i_2114 = t_2973; t_2973; })) { (void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ idx(p_2113, i_2114), idx(p_2113, (i_2114 + 1)) })); } } } }
set(g_1665, W[263], w_2112, &C[1184]);
set(g_1665, W[265], c_2111, &C[1185]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr);
return UNDEF;
}
static V w300(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b300((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), js_arr(n > 2 ? A + 2 : nullptr, n > 2 ? n - 2 : 0))); }
/* heart, avatar-draw.js:122 */
static V b302(float r_2120) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((float)(0)), N((r_2120 * 0.9f)) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N(((-r_2120) * 1.5f)), N(((-r_2120) * 0.1f)), N(((-r_2120) * 0.8f)), N(((-r_2120) * 1.15f)), N((float)(0)), N(((-r_2120) * 0.42f)) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N((r_2120 * 0.8f)), N(((-r_2120) * 1.15f)), N((r_2120 * 1.5f)), N(((-r_2120) * 0.1f)), N((float)(0)), N((r_2120 * 0.9f)) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
return UNDEF;
}
static V w302(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b302((n > 0 ? num(A[0]) : NAN))); }
/* other, avatar-draw.js:7 */
static V b242(V h_1751) {
return (((b240(h_1751) < 0.45f)) ? PALE_1657 : DARK_1655);
}
static V w242(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b242((n > 0 ? A[0] : UNDEF))); }
/* star, avatar-draw.js:121 */
static V b301(float r_2115, float k_2116) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
{ int i_2117 = 0; (void)i_2117; for (; ((i_2117 < 10)); i_2117++) { float a_2118 = ((((float)(i_2117) / (float)(10)) * TAU_1653) - (PI_1652 / (float)(2))); (void)a_2118;
float q_2119 = (tru((i_2117 % 2)) ? (r_2115 * k_2116) : r_2115); (void)q_2119;
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((cosf(a_2118) * q_2119)), N((sinf(a_2118) * q_2119)) })); } }
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
return UNDEF;
}
static V w301(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b301((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 0.45f))); }
/* eye, avatar-draw.js:123 */
static V b303(V kind_2121, V m_2122, V c_2123, V skin_2124, float shut_2125, V look_2126) {
V lid_2127 = b241(skin_2124, N(0.5f)); (void)lid_2127;
V ink_2128 = (((b240(skin_2124) < 0.3f)) ? PALE_1657 : DARK_1655); (void)ink_2128;
if ((eq(kind_2121, S(W[520])))) { if (((num(m_2122) > (float)(0)))) { shut_2125 = (float)(1); }
kind_2121 = S(W[365]); }
if ((eq(kind_2121, S(W[518])))) { (void)b300(ink_2128, N(0.3f), js_arr(Vs({ N((-0.9f)), N(0.35f), N((float)(0)), N((-1.15f)), N(0.9f), N(0.35f) }), 6));
return UNDEF; }
if (((shut_2125 > 0.75f))) { (void)b300(ink_2128, N(0.24f), js_arr(Vs({ N((-0.9f)), N((float)(0)), N((float)(0)), N(0.75f), N(0.9f), N((float)(0)) }), 6));
return UNDEF; }
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ N((float)(1)), N(((float)(1) - (shut_2125 * 0.9f))) }));
V x_2129 = val((num(idx(look_2126, 0)) * 0.28f)); (void)x_2129; V y_2130 = val((num(idx(look_2126, 1)) * 0.28f)); (void)y_2130;
if ((eq(kind_2121, S(W[367])))) { if (((fabsf((b240(c_2123) - b240(skin_2124))) < 0.22f))) { (void)b247(N((float)(0)), N((float)(0)), N(1.16f), (((b240(c_2123) < 0.5f)) ? PALE_1657 : DARK_1655)); }
(void)b247(N((float)(0)), N((float)(0)), N((float)(1)), c_2123);
(void)b247(x_2129, y_2130, N(0.44f), (((b240(c_2123) < 0.6f)) ? PALE_1657 : DARK_1655)); } else { if ((eq(kind_2121, S(W[517])))) { if (((fabsf((b240(c_2123) - b240(skin_2124))) < 0.15f))) { (void)b247(N((float)(0)), N((float)(0)), N(0.72f), PALE_1657); }
(void)b247(x_2129, y_2130, N(0.55f), c_2123); } else { if ((eq(kind_2121, S(W[521])))) { (void)b302(1.25f);
set(g_1665, W[264], c_2123, &C[1186]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); } else { if ((eq(kind_2121, S(W[522])))) { (void)b247(N((float)(0)), N((float)(0)), N((float)(1)), PALE_1657);
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
{ int i_2131 = 0; (void)i_2131; for (; ((i_2131 <= 40)); i_2131++) { float a_2132 = ((((float)(i_2131) / (float)(40)) * 4.6f) * PI_1652); (void)a_2132;
float q_2133 = ((0.85f * (float)(i_2131)) / (float)(40)); (void)q_2133;
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((cosf(a_2132) * q_2133)), N((sinf(a_2132) * q_2133)) })); } }
set(g_1665, W[263], val(0.17f), &C[1187]);
set(g_1665, W[265], c_2123, &C[1188]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); } else { if ((eq(kind_2121, S(W[523])))) { (void)b247(N((float)(0)), N((float)(0)), N((float)(1)), c_2123);
{ V l_2974 = js_arr(Vs({ js_arr(Vs({ N((-0.28f)), N((-0.28f)) }), 2), js_arr(Vs({ N(0.28f), N((-0.28f)) }), 2), js_arr(Vs({ N((-0.28f)), N(0.28f) }), 2), js_arr(Vs({ N(0.28f), N(0.28f) }), 2) }), 4); if (l_2974.t != T_OBJ || l_2974.o->kind != K_ARR) js_bad("for of"); else for (int i_2975 = 0; i_2975 < l_2974.o->n; i_2975++) { V t_2976 = l_2974.o->v[i_2975]; V a_2134 = idx(t_2976, 0); (void)a_2134; V b_2135 = idx(t_2976, 1); (void)b_2135; { (void)b247(a_2134, b_2135, N(0.16f), b242(c_2123)); } } } } else { if ((eq(kind_2121, S(W[519])))) { (void)b301(1.3f, 0.45f);
set(g_1665, W[263], val(0.2f), &C[1189]);
set(g_1665, W[264], ({ auto t_2977 = c_2123; set(g_1665, W[265], t_2977, &C[1190]); t_2977; }), &C[1191]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); } else { bool almond_2136 = ((eq(kind_2121, S(W[426]))) || (eq(kind_2121, S(W[428])))); (void)almond_2136;
float R_2137 = ((eq(kind_2121, S(W[427]))) ? 1.28f : (float)(1)); (void)R_2137;
if ((almond_2136)) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-1.15f)), N((num(m_2122) * 0.22f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((-0.1f)), N((-1.25f)), N(1.15f), N(((-num(m_2122)) * 0.22f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(0.1f), N(1.1f), N((-1.15f)), N((num(m_2122) * 0.22f)) }));
set(g_1665, W[264], PALE_1657, &C[1192]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[278], M_clip, 0, nullptr); } else { (void)b247(N((float)(0)), N((float)(0)), N(R_2137), PALE_1657); }
if ((eq(kind_2121, S(W[428])))) { (void)b247(x_2129, y_2130, N(0.8f), c_2123);
(void)b248(x_2129, y_2130, N(0.2f), N(0.66f), N((float)(0)), DARK_1655); } else { (void)b247(x_2129, y_2130, N(((eq(kind_2121, S(W[427]))) ? 0.92f : 0.62f)), c_2123);
(void)b247(x_2129, y_2130, N(((eq(kind_2121, S(W[427]))) ? 0.5f : 0.32f)), (((b240(c_2123) < 0.2f)) ? S(W[918]) : DARK_1655));
(void)b247(N((num(x_2129) - (0.22f * R_2137))), N((num(y_2130) - (0.26f * R_2137))), N((0.17f * R_2137)), PALE_1657); } } } } } } }
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
if ((eq(kind_2121, S(W[395])))) { { V l_2978 = js_arr(Vs({ js_arr(Vs({ N((-0.45f)), N(0.42f) }), 2), js_arr(Vs({ N((-0.85f)), N(0.46f) }), 2), js_arr(Vs({ N((-1.25f)), N(0.4f) }), 2) }), 3); if (l_2978.t != T_OBJ || l_2978.o->kind != K_ARR) js_bad("for of"); else for (int i_2979 = 0; i_2979 < l_2978.o->n; i_2979++) { V t_2980 = l_2978.o->v[i_2979]; V a_2138 = idx(t_2980, 0); (void)a_2138; V l_2139 = idx(t_2980, 1); (void)l_2139; { V q_2140 = (((num(m_2122) > (float)(0))) ? a_2138 : N((PI_1652 - num(a_2138)))); (void)q_2140;
(void)b300(ink_2128, N(0.17f), js_arr(Vs({ N((cosf(num(q_2140)) * 1.02f)), N((sinf(num(q_2140)) * 1.02f)), N((cosf(num(q_2140)) * num(js_add(1.02f, l_2139)))), N(((sinf(num(q_2140)) * num(js_add(1.02f, l_2139))) - 0.06f)) }), 4)); } } } }
if (((eq(kind_2121, S(W[426]))) || (eq(kind_2121, S(W[395]))))) { (void)b300(ink_2128, N(0.16f), js_arr(Vs({ N((-1.12f)), N(((eq(kind_2121, S(W[426]))) ? (num(m_2122) * 0.2f) : (-0.05f))), N((-0.05f)), N(((eq(kind_2121, S(W[426]))) ? (-1.22f) : (-1.95f))), N(1.12f), N(((eq(kind_2121, S(W[426]))) ? ((-num(m_2122)) * 0.2f) : (-0.05f))) }), 6)); }
if ((eq(kind_2121, S(W[524])))) { (void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ m_2122, N((float)(1)) }));
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-1.15f)), N((-0.2f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((-1.15f)), N((-1.2f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(1.15f), N((-1.2f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(1.15f), N((-0.75f)) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], skin_2124, &C[1193]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)b300(ink_2128, N(0.17f), js_arr(Vs({ N((-1.1f)), N((-0.15f)), N(1.1f), N((-0.72f)) }), 4));
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr); }
if ((eq(kind_2121, S(W[516])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[258], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(1.06f), N(PI_1652), N(TAU_1653) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], b241(skin_2124, N(0.16f)), &C[1194]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)b300(lid_2127, N(0.15f), js_arr(Vs({ N((-1.05f)), N((float)(0)), N(1.05f), N((float)(0)) }), 4)); }
return UNDEF;
}
static V w303(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b303((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* brow, avatar-draw.js:142 */
static V b304(V kind_2141, V m_2142, V c_2143) {
V b_2144 = idx(js_objlit(KT[283], Vs({ js_arr(Vs({ N(0.2f), N((-0.55f)), N(0.1f), N((float)(0)), N((-0.42f)), N(0.98f), N(0.16f) }), 7), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(1)), N((float)(0)) }), 7), js_arr(Vs({ N(0.17f), N((-0.2f)), N((-0.1f)), N(0.3f), N((-0.85f)), N(1.05f), N(0.2f) }), 7), js_arr(Vs({ N(0.4f), N((-0.15f)), N((float)(0)), N(0.1f), N((-0.4f)), N((float)(1)), N(0.14f) }), 7), js_arr(Vs({ N(0.1f), N((-0.2f)), N((float)(0)), N(0.2f), N((-0.6f)), N(1.05f), N(0.1f) }), 7), js_arr(Vs({ N(0.24f), N((-0.05f)), N(0.34f), N(0.4f), N((float)(0)), N((float)(1)), N((-0.28f)) }), 7), js_arr(Vs({ N(0.2f), N((-0.05f)), N((-0.34f)), N(0.4f), N((-0.2f)), N((float)(1)), N(0.28f) }), 7), js_arr(Vs({ N(0.3f), N((-1.6f)), N(0.02f), N((float)(0)), N((-0.3f)), N((float)(1)), N(0.1f) }), 7) }), 8), kind_2141); (void)b_2144;
if (!tru(b_2144)) { return UNDEF; }
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ m_2142, N((float)(1)) }));
if ((eq(kind_2141, S(W[369])))) { (void)b300(c_2143, idx(b_2144, 0), js_arr(Vs({ N((-0.95f)), N(0.1f), N((-0.1f)), N((-0.62f)), N(0.95f), N(0.14f) }), 6)); } else { (void)b300(c_2143, idx(b_2144, 0), js_arr(Vs({ N(((eq(kind_2141, S(W[530]))) ? (-1.35f) : (-0.95f))), js_add(idx(b_2144, 2), ((eq(kind_2141, S(W[530]))) ? 0.06f : (float)(0))), idx(b_2144, 3), idx(b_2144, 4), idx(b_2144, 5), idx(b_2144, 6) }), 6)); }
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w304(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b304((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* nose, avatar-draw.js:143 */
static V b305(V kind_2145, V c_2146, V dark_2147) {
if ((eq(kind_2145, S(W[370])))) { (void)b247(N((float)(0)), N((float)(0)), N(0.09f), c_2146); }
if ((eq(kind_2145, S(W[432])))) { (void)b300(c_2146, N(0.07f), js_arr(Vs({ N(0.02f), N((-0.2f)), N(0.2f), N(0.1f), N((-0.05f)), N(0.1f) }), 6)); }
if ((eq(kind_2145, S(W[433])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((float)(0)), N((-0.12f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.13f), N(0.1f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((-0.13f)), N(0.1f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], ({ auto t_2981 = c_2146; set(g_1665, W[265], t_2981, &C[1195]); t_2981; }), &C[1196]);
set(g_1665, W[263], val(0.06f), &C[1197]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); }
if ((eq(kind_2145, S(W[399])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.06f)), N((-0.26f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.06f), N((-0.26f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(0.2f), N(0.2f), N((float)(0)), N(0.2f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((-0.2f)), N(0.2f), N((-0.06f)), N((-0.26f)) }));
set(g_1665, W[264], c_2146, &C[1198]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); }
if ((eq(kind_2145, S(W[512])))) { (void)b248(N((float)(0)), N(0.03f), N(0.22f), N(0.11f), N((float)(0)), c_2146);
(void)b247(N((-0.1f)), N(0.06f), N(0.035f), dark_2147);
(void)b247(N(0.1f), N(0.06f), N(0.035f), dark_2147); }
if ((eq(kind_2145, S(W[535])))) { (void)b247(N((float)(0)), N((float)(0)), N(0.2f), S(W[378]));
(void)b247(N((-0.06f)), N((-0.07f)), N(0.05f), S(W[483])); }
if ((eq(kind_2145, S(W[428])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.11f)), N((-0.06f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.11f), N((-0.06f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((float)(0)), N(0.07f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], ({ auto t_2982 = S(W[919]); set(g_1665, W[265], t_2982, &C[1199]); t_2982; }), &C[1200]);
set(g_1665, W[263], val(0.05f), &C[1201]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr);
(void)b300(dark_2147, N(0.035f), js_arr(Vs({ N((float)(0)), N(0.08f), N((float)(0)), N(0.18f) }), 4)); }
if ((eq(kind_2145, S(W[532])))) { (void)b247(N((float)(0)), N(0.02f), N(0.21f), c_2146); }
if ((eq(kind_2145, S(W[533])))) { (void)b300(c_2146, N(0.08f), js_arr(Vs({ N((-0.04f)), N((-0.26f)), N(0.3f), N((float)(0)), N(0.16f), N(0.22f), N((-0.04f)), N(0.12f) }), 8)); }
if ((eq(kind_2145, S(W[534])))) { (void)b300(c_2146, N(0.07f), js_arr(Vs({ N((-0.12f)), N(0.04f), N((float)(0)), N((-0.14f)), N(0.12f), N(0.04f) }), 6));
(void)b247(N((-0.06f)), N(0.06f), N(0.03f), dark_2147);
(void)b247(N(0.06f), N(0.06f), N(0.03f), dark_2147); }
if ((eq(kind_2145, S(W[517])))) { (void)b247(N((-0.07f)), N(0.04f), N(0.038f), c_2146);
(void)b247(N(0.07f), N(0.04f), N(0.038f), c_2146); }
return UNDEF;
}
static V w305(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b305((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hole, avatar-draw.js:150 */
static V b307(V *E, V w_2155, float h_2156, V y_2157, V teeth_2158) {
if (y_2157.t == T_UNDEF) y_2157 = N((float)(0)); (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-num(w_2155))), y_2157 }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((num(y_2157) - (h_2156 * 0.25f))), w_2155, y_2157 }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ w_2155, js_add(y_2157, (h_2156 * 1.25f)), N((-num(w_2155))), js_add(y_2157, (h_2156 * 1.25f)), N((-num(w_2155))), y_2157 }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], E[0], &C[1202]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[278], M_clip, 0, nullptr);
(void)b248(N((float)(0)), js_add(y_2157, (h_2156 * 1.02f)), N((num(w_2155) * 0.6f)), N((h_2156 * 0.4f)), N((float)(0)), E[1]);
if (tru(teeth_2158)) { set(g_1665, W[264], PALE_1657, &C[1203]);
(void)js_mcall(g_1665, W[280], M_fillRect, 4, Vs({ N((-num(w_2155))), N((num(y_2157) - (h_2156 * 0.3f))), N(((float)(2) * num(w_2155))), N((h_2156 * 0.46f)) })); }
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
if ((!eq(E[2], E[3]))) { set(g_1665, W[263], val(0.14f), &C[1204]);
set(g_1665, W[265], E[2], &C[1205]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w307(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b307(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* mouth, avatar-draw.js:149 */
static V b306(V kind_2148, V c_2149, V ink_2150, float open_2151) {
V IN_2152 = S(W[920]); (void)IN_2152;
V TONGUE_2153 = S(W[921]); (void)TONGUE_2153;
V hole_2154 = js_fn(w307, Vs({ IN_2152, TONGUE_2153, c_2149, ink_2150 }), 4); (void)hole_2154;
if ((((open_2151 > 0.15f)) && !tru(js_mcall(js_arr(Vs({ S(W[430]), S(W[540]), S(W[429]), S(W[539]) }), 4), W[296], M_includes, 1, Vs({ kind_2148 }))))) { (void)js_call(hole_2154, 3, Vs({ N((0.55f + (0.25f * open_2151))), N((0.5f + open_2151)), N((-0.1f)) }));
return UNDEF; }
if ((eq(kind_2148, S(W[371])))) { (void)b300(c_2149, N(0.17f), js_arr(Vs({ N((-0.85f)), N((-0.12f)), N((float)(0)), N(0.85f), N(0.85f), N((-0.12f)) }), 6)); }
if ((eq(kind_2148, S(W[431])))) { (void)b300(c_2149, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.18f), N(0.25f), N(0.5f), N(0.8f), N((-0.22f)) }), 6)); }
if ((eq(kind_2148, S(W[424])))) { (void)b300(c_2149, N(0.17f), js_arr(Vs({ N((-0.6f)), N(0.08f), N(0.6f), N(0.08f) }), 4)); }
if ((eq(kind_2148, S(W[541])))) { (void)b300(c_2149, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.32f), N((float)(0)), N((-0.35f)), N(0.7f), N(0.32f) }), 6)); }
if ((eq(kind_2148, S(W[538])))) { (void)b300(c_2149, N(0.17f), js_arr(Vs({ N((-0.26f)), N(0.04f), N((float)(0)), N(0.3f), N(0.26f), N(0.04f) }), 6)); }
if ((eq(kind_2148, S(W[543])))) { (void)b247(N((float)(0)), N(0.05f), N(0.26f), c_2149);
(void)b247(N((float)(0)), N(0.05f), N(0.11f), IN_2152); }
if ((eq(kind_2148, S(W[544])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.75f)), N(0.1f) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N((-0.5f)), N((-0.25f)), N((-0.3f)), N((-0.25f)), N((-0.1f)), N(0.08f) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N(0.1f), N(0.4f), N(0.3f), N(0.35f), N(0.75f), N((-0.05f)) }));
set(g_1665, W[263], val(0.17f), &C[1206]);
set(g_1665, W[265], c_2149, &C[1207]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); }
if (((eq(kind_2148, S(W[545]))) || (eq(kind_2148, S(W[546]))))) { set(g_1665, W[264], PALE_1657, &C[1208]);
if ((eq(kind_2148, S(W[545])))) { (void)js_mcall(g_1665, W[280], M_fillRect, 4, Vs({ N((-0.24f)), N((float)(0)), N(0.23f), N(0.42f) }));
(void)js_mcall(g_1665, W[280], M_fillRect, 4, Vs({ N(0.01f), N((float)(0)), N(0.23f), N(0.42f) })); } else { { V l_2983 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2983.t != T_OBJ || l_2983.o->kind != K_ARR) js_bad("for of"); else for (int i_2984 = 0; i_2984 < l_2983.o->n; i_2984++) { V m_2159 = l_2983.o->v[i_2984]; (void)m_2159; { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((num(m_2159) * 0.52f)), N(0.1f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((num(m_2159) * 0.26f)), N(0.22f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((num(m_2159) * 0.36f)), N(0.62f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); } } } }
(void)b300(c_2149, N(0.16f), js_arr(Vs({ N((-0.8f)), N((-0.1f)), N((float)(0)), N(((eq(kind_2148, S(W[546]))) ? 0.5f : 0.22f)), N(0.8f), N((-0.1f)) }), 6)); }
if ((eq(kind_2148, S(W[430])))) { (void)js_call(hole_2154, 4, Vs({ N(0.9f), N((0.95f + (0.4f * open_2151))), N((-0.15f)), N((float)(1)) })); }
if ((eq(kind_2148, S(W[540])))) { (void)b248(N((float)(0)), N(0.15f), N(0.32f), N((0.42f + (0.15f * open_2151))), N((float)(0)), IN_2152);
(void)b248(N((float)(0)), N(0.38f), N(0.2f), N(0.14f), N((float)(0)), TONGUE_2153); }
if (((eq(kind_2148, S(W[429]))) || (eq(kind_2148, S(W[542]))))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.05f), N(0.95f), N((-0.2f)) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N(0.8f), N(0.85f), N((-0.8f)), N(0.85f), N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], PALE_1657, &C[1209]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
if ((eq(kind_2148, S(W[542])))) { (void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[278], M_clip, 0, nullptr);
set(g_1665, W[264], IN_2152, &C[1210]);
(void)js_mcall(g_1665, W[280], M_fillRect, 4, Vs({ N((-0.09f)), N((-0.3f)), N(0.2f), N(0.7f) }));
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr); }
set(g_1665, W[263], val(0.13f), &C[1211]);
set(g_1665, W[265], c_2149, &C[1212]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); }
if ((eq(kind_2148, S(W[537])))) { V q_2160 = ((eq(c_2149, ink_2150)) ? b238(c_2149, S(W[482]), N(0.45f)) : c_2149); (void)q_2160;
set(g_1665, W[264], q_2160, &C[1213]);
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((-0.3f)), N((-0.42f)), N((float)(0)), N((-0.18f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(0.3f), N((-0.42f)), N(0.72f), N(0.06f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.78f), N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)b300(b241(q_2160, N(0.4f)), N(0.08f), js_arr(Vs({ N((-0.6f)), N(0.07f), N((float)(0)), N(0.2f), N(0.6f), N(0.07f) }), 6)); }
if ((eq(kind_2148, S(W[539])))) { (void)b300(c_2149, N(0.17f), js_arr(Vs({ N((-0.8f)), N((-0.05f)), N((float)(0)), N(0.7f), N(0.8f), N((-0.05f)) }), 6));
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.05f)), N(0.3f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.5f), N(0.2f) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N(0.6f), N(0.95f), N(0.05f), N(1.05f), N((-0.05f)), N(0.3f) }));
set(g_1665, W[264], TONGUE_2153, &C[1214]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); }
return UNDEF;
}
static V w306(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b306((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN))); }
/* step, avatar-draw.js:51 */
static V b272(float a_1923, V l_1924) {
a_1923 = fabsf(a_1923);
{ int i_1925 = 1; (void)i_1925; for (; (((float)(i_1925) < js_len(l_1924))); i_1925++) { if (((a_1923 <= num(idx(idx(l_1924, i_1925), 0))))) { V t_2986 = idx(l_1924, (i_1925 - 1)); V x0_1926 = idx(t_2986, 0); (void)x0_1926; V y0_1927 = idx(t_2986, 1); (void)y0_1927;
V t_2987 = idx(l_1924, i_1925); V x1_1928 = idx(t_2987, 0); (void)x1_1928; V y1_1929 = idx(t_2987, 1); (void)y1_1929;
float k_1930 = ((a_1923 - num(x0_1926)) / (num(x1_1928) - num(x0_1926))); (void)k_1930;
return js_call(mix_1650, 3, Vs({ y0_1927, y1_1929, N(((k_1930 * k_1930) * ((float)(3) - ((float)(2) * k_1930)))) })); } } }
return idx(idx(l_1924, (js_len(l_1924) - (float)(1))), 1);
return UNDEF;
}
static V w272(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b272((n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:161 */
static V b310(V *E, V a_2170) {
return b272(num(a_2170), js_arr(Vs({ js_arr(Vs({ N((float)(0)), E[0] }), 2), js_arr(Vs({ N(0.42f), js_add(E[0], 0.06f) }), 2), js_arr(Vs({ N(0.75f), E[1] }), 2), js_arr(Vs({ N(1.3f), N(0.05f) }), 2), js_arr(Vs({ N(1.6f), N(0.1f) }), 2), js_arr(Vs({ N(1.62f), N((float)((-1))) }), 2), js_arr(Vs({ N(3.2f), N((float)((-1))) }), 2) }), 7));
}
static V w310(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b310(E, (n > 0 ? A[0] : UNDEF))); }
/* chin, avatar-draw.js:161 */
static V b309(V top_2168, V side_2169) {
return js_fn(w310, Vs({ top_2168, side_2169 }), 2);
}
static V w309(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b309((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:163 */
static V b311(V *E) {
return b248(N((float)(0)), N((float)(0)), N((0.07f * num(E[0]))), N((0.1f * num(E[0]))), N((float)(0)), E[1]);
}
static V w311(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b311(E)); }
/* a function, avatar-draw.js:164 */
static V b312(V *E, V t_2174) {
V q_2175 = ({ V t_2993 = E[0]; V t_2994 = ({ V t_2995 = js_arr(nullptr, 0); js_push_all(t_2995, t_2174); t_2995; }); js_mcall(t_2993, W[883], M_none, t_2994.o->n, t_2994.o->v); }); (void)q_2175;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2175, 0), idx(q_2175, 1) }));
return UNDEF;
}
static V w312(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b312(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:165 */
static V b313(V *E) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.2f)), N((-0.1f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((-0.18f)), N(0.2f), N((-0.1f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(0.16f), N((0.32f * num(E[0]))), N((float)(0)), N((0.42f * num(E[0]))) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((-0.16f)), N((0.32f * num(E[0]))), N((-0.2f)), N((-0.1f)) }));
set(g_1665, W[264], E[1], &C[1226]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w313(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b313(E)); }
/* a function, avatar-draw.js:166 */
static V b314(V *E) {
{ V l_2996 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2996.t != T_OBJ || l_2996.o->kind != K_ARR) js_bad("for of"); else for (int i_2997 = 0; i_2997 < l_2996.o->n; i_2997++) { V m_2176 = l_2996.o->v[i_2997]; (void)m_2176; { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((float)(0)), N((-0.09f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((num(m_2176) * 0.24f)), N((-0.16f)), N(((num(m_2176) * 0.4f) * sqrtf(num(E[0])))), N(0.09f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((num(m_2176) * 0.16f)), N(0.1f), N((float)(0)), N(0.05f) }));
set(g_1665, W[264], E[1], &C[1227]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); } } }
return UNDEF;
}
static V w314(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b314(E)); }
/* a function, avatar-draw.js:167 */
static V b315(V *E) {
{ V l_2999 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2999.t != T_OBJ || l_2999.o->kind != K_ARR) js_bad("for of"); else for (int i_3000 = 0; i_3000 < l_2999.o->n; i_3000++) { V m_2177 = l_2999.o->v[i_3000]; (void)m_2177; { (void)b300(E[0], N(0.1f), js_arr(Vs({ N((float)(0)), N((float)(0)), N((num(m_2177) * 0.2f)), N(0.1f), N(((num(m_2177) * 0.42f) * num(E[1]))), N(0.12f), N(((num(m_2177) * 0.44f) * num(E[1]))), N((-0.12f)) }), 8)); } } }
return UNDEF;
}
static V w315(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b315(E)); }
/* a function, avatar-draw.js:168 */
static V b316(V *E, V p_3005) {
V x_2180 = idx(p_3005, 0); (void)x_2180; V y_2181 = idx(p_3005, 1); (void)y_2181; V q_2182 = js_mcall(E[0], W[883], M_none, 3, Vs({ N(((num(E[1]) * num(x_2180)) * sqrtf(((float)(1) - ((num(y_2181) * num(y_2181)) * 0.8f))))), y_2181, N((((num(x_2180) > 0.9f)) ? 0.05f : 0.5f)) })); (void)q_2182;
return q_2182;
return UNDEF;
}
static V w316(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b316(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:168 */
static V b317(V *E, V q_2183) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2183, 0), idx(q_2183, 1) }));
}
static V w317(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b317(E, (n > 0 ? A[0] : UNDEF))); }
/* beard, avatar-draw.js:160 */
static V b308(V B_2161, V H_2162, V L_2163) {
V kind_2164 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2161, W[814], &C[1215]), S(W[372]) })); (void)kind_2164;
V c_2165 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2161, W[814], &C[1216]), S(W[372]) })); (void)c_2165;
V l_2166 = b279(num(get(get(get(B_2161, W[814], &C[1217]), W[372], &C[1218]), W[29], &C[1219]))); (void)l_2166;
if ((eq(kind_2164, S(W[373])))) { return UNDEF; }
V chin_2167 = js_fn(w309, nullptr, 0); (void)chin_2167;
if ((eq(kind_2164, S(W[548])))) { (void)({ auto a_2988 = H_2162; auto a_2989 = js_call(chin_2167, 2, Vs({ N((-0.42f)), N((-0.3f)) })); auto a_2990 = 1.005f; auto a_2991 = b238(c_2165, idx(get(get(P_1641, W[675], &C[1220]), W[496], &C[1221]), get(get(get(B_2161, W[814], &C[1222]), W[358], &C[1223]), W[357], &C[1224])), N(0.68f)); auto a_2992 = N((float)(1)); b261(a_2988, a_2989, a_2990, a_2991, a_2992); }); }
if ((eq(kind_2164, S(W[555])))) { (void)b261(H_2162, js_call(chin_2167, 2, Vs({ N((-0.84f)), N((-0.62f)) })), (1.02f + (0.05f * num(l_2166))), c_2165, N((float)(1))); }
if ((eq(kind_2164, S(W[556])))) { (void)b260(H_2162, N((float)(0)), N((-0.79f)), (float)(1), js_fn(w311, Vs({ l_2166, c_2165 }), 2), UNDEF); }
if (((eq(kind_2164, S(W[552]))) || (eq(kind_2164, S(W[553]))))) { (void)b261(H_2162, js_call(chin_2167, 2, Vs({ N((-0.36f)), N((-0.22f)) })), ((float)(1) + (0.1f * num(l_2166))), c_2165, N((float)(1)));
if (((eq(kind_2164, S(W[553]))) && ((num(idx(get(H_2162, W[832], &C[1225]), 2)) > (-0.2f))))) { float w_2171 = 0.62f; (void)w_2171;
float d_2172 = ((0.75f * num(l_2166)) + 0.1f); (void)d_2172;
V o_2173 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-w_2171)), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N(w_2171), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N((w_2171 * 0.8f)), N(((float)((-1)) - (d_2172 * 0.5f))), N(0.85f) }), 3), js_arr(Vs({ N((float)(0)), N(((-1.05f) - d_2172)), N(0.95f) }), 3), js_arr(Vs({ N(((-w_2171) * 0.8f)), N(((float)((-1)) - (d_2172 * 0.5f))), N(0.85f) }), 3) }), 5), W[297], M_map, 1, Vs({ js_fn(w312, Vs({ H_2162 }), 1) })); (void)o_2173;
(void)b246(b270(o_2173, (float)(4)), c_2165, UNDEF); } }
if ((eq(kind_2164, S(W[551])))) { (void)b260(H_2162, N((float)(0)), N((-0.9f)), (float)(1), js_fn(w313, Vs({ l_2166, c_2165 }), 2), UNDEF); }
if ((((eq(kind_2164, S(W[549]))) || (eq(kind_2164, S(W[552])))) || (eq(kind_2164, S(W[553]))))) { (void)b260(H_2162, N((float)(0)), N((-0.37f)), (float)(1), js_fn(w314, Vs({ l_2166, c_2165 }), 2), UNDEF); }
if ((eq(kind_2164, S(W[550])))) { (void)b260(H_2162, N((float)(0)), N((-0.36f)), (float)(1), js_fn(w315, Vs({ c_2165, l_2166 }), 2), UNDEF); }
if ((eq(kind_2164, S(W[554])))) { { V l_3002 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3002.t != T_OBJ || l_3002.o->kind != K_ARR) js_bad("for of"); else for (int i_3003 = 0; i_3003 < l_3002.o->n; i_3003++) { V m_2178 = l_3002.o->v[i_3003]; (void)m_2178; { V o_2179 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.99f), N(0.15f) }), 2), js_arr(Vs({ N(0.99f), N(((-0.1f) - (0.3f * num(l_2166)))) }), 2), js_arr(Vs({ N(0.86f), N(((-0.12f) - (0.3f * num(l_2166)))) }), 2), js_arr(Vs({ N(0.83f), N(0.1f) }), 2) }), 4), W[297], M_map, 1, Vs({ js_fn(w316, Vs({ H_2162, m_2178 }), 2) })); (void)o_2179;
if (((num(idx(idx(o_2179, 0), 2)) > (-0.25f)))) { (void)b246(js_mcall(o_2179, W[297], M_map, 1, Vs({ js_fn(w317, Vs({ H_2162 }), 1) })), c_2165, N((0.05f * num(get(H_2162, W[881], &C[1228]))))); } } } } }
return UNDEF;
}
static V w308(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b308((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ear, avatar-draw.js:170 */
static V b318(V B_2184, V H_2185, float m_2186, V near_2187) {
V q_2188 = js_mcall(H_2185, W[883], M_none, 3, Vs({ N((m_2186 * 1.03f)), N((-0.03f)), N((-0.04f)) })); (void)q_2188;
V kind_2189 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2184, W[814], &C[1229]), S(W[175]) })); (void)kind_2189;
if ((!eq(B((num(idx(q_2188, 2)) >= 0.15f)), near_2187))) { return UNDEF; }
float s_2190 = (num(b280(num(get(get(get(B_2184, W[814], &C[1230]), W[175], &C[1231]), W[26], &C[1232])))) * 0.22f); (void)s_2190;
V c_2191 = b241(idx(get(get(P_1641, W[675], &C[1233]), W[496], &C[1234]), get(get(get(B_2184, W[814], &C[1235]), W[358], &C[1236]), W[357], &C[1237])), N((tru(near_2187) ? 0.1f : 0.05f))); (void)c_2191;
V o_2192 = js_mcall(H_2185, W[882], M_none, 2, Vs({ idx(q_2188, 0), idx(q_2188, 1) })); (void)o_2192;
V w_2193 = js_call(mix_1650, 3, Vs({ N(0.72f), N((float)(1)), N(fabsf(num(idx(get(H_2185, W[832], &C[1238]), 0)))) })); (void)w_2193;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(o_2192, 0), idx(o_2192, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ get(H_2185, W[880], &C[1239]) }));
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ N((s_2190 * num(get(H_2185, W[881], &C[1240])))), N((s_2190 * num(get(H_2185, W[881], &C[1241])))) }));
if ((eq(kind_2189, S(W[425])))) { int d_2194 = (((num(idx(q_2188, 0)) >= (float)(0))) ? 1 : (-1)); (void)d_2194;
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N(((float)((-d_2194)) * 0.5f)), N(0.8f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2194) * 1.2f)), N(0.6f), N(((float)(d_2194) * 1.7f)), N((-1.7f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2194) * 0.1f)), N((-1.1f)), N(((float)((-d_2194)) * 0.6f)), N((-0.6f)) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], c_2191, &C[1242]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); } else { (void)b248(N((float)(0)), N((float)(0)), w_2193, N(1.12f), N((float)(0)), c_2191); }
if (tru(near_2187)) { (void)b248(N((float)(0)), N((float)(0)), N((num(w_2193) * 0.5f)), N(0.6f), N((float)(0)), b241(c_2191, N(0.18f))); }
if ((eq(kind_2189, S(W[566])))) { (void)b247(N((float)(0)), N(1.25f), N(0.34f), S(W[922])); }
if ((eq(kind_2189, S(W[567])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[258], M_arc, 5, Vs({ N((float)(0)), N(1.9f), N(0.8f), N((float)(0)), N(TAU_1653) }));
set(g_1665, W[263], val(0.24f), &C[1243]);
set(g_1665, W[265], S(W[922]), &C[1244]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); }
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w318(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b318((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:174 */
static V b320(V *E) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.55f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.95f), N((-0.55f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(0.95f), N(0.95f), N((float)(0)), N(0.95f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((-0.95f)), N(0.95f), N((-0.95f)), N((-0.55f)) }));
set(g_1665, W[264], E[0], &C[1253]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w320(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b320(E)); }
/* a function, avatar-draw.js:175 */
static V b321(V *E, V p_3006) {
V a_2211 = idx(p_3006, 0); (void)a_2211; V y_2212 = idx(p_3006, 1); (void)y_2212; return js_mcall(E[0], W[883], M_none, 3, Vs({ N((sinf(num(a_2211)) * 1.04f)), y_2212, N((cosf(num(a_2211)) * 1.04f)) }));
}
static V w321(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b321(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static bool b322(V q_2213) {
return ((num(idx(q_2213, 2)) > (-0.05f)));
}
static V w322(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b322((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static V b323(V *E, V q_2214) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2214, 0), idx(q_2214, 1) }));
}
static V w323(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b323(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:176 */
static V b324(V *E) {
bool dark_2216 = (((eq(E[0], S(W[569]))) || (eq(E[0], S(W[519])))) || (eq(E[0], S(W[521])))); (void)dark_2216;
if ((eq(E[0], S(W[511])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[288], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.8f)), N(1.9f), N(1.6f), N(0.3f) })); } else { if ((eq(E[0], S(W[570])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N(((-num(E[1])) * 0.9f)), N((-0.35f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 0.2f)), N((-0.85f)), N((num(E[1]) * 1.35f)), N((-1.05f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 1.1f)), N(0.75f), N((float)(0)), N(0.8f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(((-num(E[1])) * 0.95f)), N(0.75f), N(((-num(E[1])) * 0.9f)), N((-0.35f)) })); } else { if ((eq(E[0], S(W[571])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[258], M_arc, 5, Vs({ N((float)(0)), N(0.05f), N(0.92f), N((float)(0)), N(PI_1652) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr); } else { if ((eq(E[0], S(W[569])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((float)((-1))), N((-0.6f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((float)(1)), N((-0.6f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(1.1f), N(0.85f), N((float)(0)), N(0.85f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((-1.1f)), N(0.85f), N((float)((-1))), N((-0.6f)) })); } else { if ((eq(E[0], S(W[519])))) { (void)b301(1.35f, 0.55f); } else { if ((eq(E[0], S(W[521])))) { (void)b302(1.25f); } else { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[258], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(0.95f), N((float)(0)), N(TAU_1653) })); } } } } } }
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], ((dark_2216) ? E[2] : E[3]), &C[1258]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
set(g_1665, W[263], val(0.17f), &C[1259]);
set(g_1665, W[265], E[2], &C[1260]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr);
if ((dark_2216)) { (void)b300(S(W[924]), N(0.12f), js_arr(Vs({ N((-0.5f)), N(0.1f), N((-0.1f)), N((-0.35f)) }), 4)); }
return UNDEF;
}
static V w324(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b324(E)); }
/* glasses, avatar-draw.js:173 */
static V b319(V B_2195, V H_2196) {
V kind_2197 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2195, W[814], &C[1245]), S(W[374]) })); (void)kind_2197;
if ((eq(kind_2197, S(W[373])))) { return UNDEF; }
V c_2198 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2195, W[814], &C[1246]), S(W[374]) })); (void)c_2198;
V s_2199 = js_call(mix_1650, 3, Vs({ N(0.78f), N(1.25f), get(get(get(B_2195, W[814], &C[1247]), W[374], &C[1248]), W[26], &C[1249]) })); (void)s_2199;
float X_2200 = (0.4f * num(js_call(mix_1650, 3, Vs({ N(0.86f), N(1.16f), get(get(get(B_2195, W[814], &C[1250]), W[275], &C[1251]), W[30], &C[1252]) })))); (void)X_2200;
V glass_2201 = S(W[923]); (void)glass_2201;
if ((eq(kind_2197, S(W[575])))) { (void)b260(H_2196, N((-X_2200)), N(0.06f), (0.4f * num(s_2199)), js_fn(w320, Vs({ c_2198 }), 1), UNDEF);
V o_2202 = js_arr(nullptr, 0); (void)o_2202;
{ int i_2203 = 0; (void)i_2203; for (; ((i_2203 <= 14)); i_2203++) { V a_2204 = js_call(mix_1650, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2203) / (float)(14))) })); (void)a_2204;
V q_2205 = js_mcall(H_2196, W[883], M_none, 3, Vs({ N((sinf(num(a_2204)) * 1.02f)), N((0.22f + ((0.22f * num(a_2204)) / 1.5f))), N((cosf(num(a_2204)) * 1.f)) })); (void)q_2205;
if (((num(idx(q_2205, 2)) > (float)(0)))) { (void)js_mcall(o_2202, W[270], M_push, 1, Vs({ js_mcall(H_2196, W[882], M_none, 2, Vs({ idx(q_2205, 0), idx(q_2205, 1) })) })); } } }
(void)b245(o_2202, N((0.06f * num(get(H_2196, W[881], &C[1254])))), c_2198, UNDEF);
return UNDEF; }
if (((eq(kind_2197, S(W[573]))) || (eq(kind_2197, S(W[574]))))) { V o_2206 = js_arr(nullptr, 0); (void)o_2206;
{ int i_2208 = 0; (void)i_2208; for (; ((i_2208 <= 10)); i_2208++) { V a_2209 = js_call(mix_1650, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2208) / (float)(10))) })); (void)a_2209;
(void)js_mcall(o_2206, W[270], M_push, 1, Vs({ js_arr(Vs({ a_2209, N(((0.3f * num(s_2199)) + 0.06f)) }), 2) })); } }
{ int i_2210 = 10; (void)i_2210; for (; ((i_2210 >= 0)); i_2210--) { (void)js_mcall(o_2206, W[270], M_push, 1, Vs({ js_arr(Vs({ js_call(mix_1650, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2210) / (float)(10))) })), N(((((-0.24f) * num(s_2199)) + 0.06f) + (0.1f * expf(((-powr((float)((i_2210 - 5)), (float)(2))) / (float)(2)))))) }), 2) })); } }
V p_2207 = js_mcall(js_mcall(js_mcall(o_2206, W[297], M_map, 1, Vs({ js_fn(w321, Vs({ H_2196 }), 1) })), W[301], M_filter, 1, Vs({ js_fn(w322, nullptr, 0) })), W[297], M_map, 1, Vs({ js_fn(w323, Vs({ H_2196 }), 1) })); (void)p_2207;
if ((eq(kind_2197, S(W[574])))) { (void)b246(p_2207, c_2198, N((0.16f * num(get(H_2196, W[881], &C[1255])))));
(void)b246(p_2207, b238(c_2198, S(W[453]), N(0.75f)), N((0.01f * num(get(H_2196, W[881], &C[1256]))))); } else { (void)b246(p_2207, c_2198, N((0.04f * num(get(H_2196, W[881], &C[1257]))))); }
return UNDEF; }
{ V l_3007 = ((eq(kind_2197, S(W[572]))) ? js_arr(Vs({ N((float)(1)) }), 1) : js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2)); if (l_3007.t != T_OBJ || l_3007.o->kind != K_ARR) js_bad("for of"); else for (int i_3008 = 0; i_3008 < l_3007.o->n; i_3008++) { V m_2215 = l_3007.o->v[i_3008]; (void)m_2215; { (void)b260(H_2196, N((num(m_2215) * X_2200)), N(0.06f), (0.4f * num(s_2199)), js_fn(w324, Vs({ kind_2197, m_2215, c_2198, glass_2201 }), 4), UNDEF); } } }
if ((eq(kind_2197, S(W[572])))) { V p_2217 = js_arr(Vs({ js_mcall(H_2196, W[884], M_none, 3, Vs({ N((X_2200 + (0.36f * num(s_2199)))), N((-0.05f)), N(0.85f) })), js_mcall(H_2196, W[884], M_none, 3, Vs({ N((X_2200 + 0.5f)), N((-0.5f)), N(0.7f) })), js_mcall(H_2196, W[884], M_none, 3, Vs({ N((X_2200 + 0.45f)), N((-1.05f)), N(0.5f) })) }), 3); (void)p_2217;
if (((num(idx(get(H_2196, W[832], &C[1261]), 2)) > 0.1f))) { (void)b245(p_2217, N((0.035f * num(get(H_2196, W[881], &C[1262])))), c_2198, UNDEF); }
return UNDEF; }
if (((num(idx(get(H_2196, W[832], &C[1263]), 2)) > 0.1f))) { (void)b245(js_arr(Vs({ js_mcall(H_2196, W[884], M_none, 3, Vs({ N(((-X_2200) + (0.37f * num(s_2199)))), N(0.1f), N(0.96f) })), js_mcall(H_2196, W[884], M_none, 3, Vs({ N((float)(0)), N(0.15f), N(1.02f) })), js_mcall(H_2196, W[884], M_none, 3, Vs({ N((X_2200 - (0.37f * num(s_2199)))), N(0.1f), N(0.96f) })) }), 3), N((0.075f * num(get(H_2196, W[881], &C[1264])))), c_2198, UNDEF); }
{ V l_3010 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3010.t != T_OBJ || l_3010.o->kind != K_ARR) js_bad("for of"); else for (int i_3011 = 0; i_3011 < l_3010.o->n; i_3011++) { V m_2218 = l_3010.o->v[i_3011]; (void)m_2218; { V a_2219 = js_mcall(H_2196, W[883], M_none, 3, Vs({ N((num(m_2218) * (X_2200 + (0.37f * num(s_2199))))), N(0.12f), N(0.8f) })); (void)a_2219;
V b_2220 = js_mcall(H_2196, W[883], M_none, 3, Vs({ N((num(m_2218) * 1.02f)), N(0.06f), N((float)(0)) })); (void)b_2220;
if ((((num(idx(a_2219, 2)) > 0.1f)) || ((num(idx(b_2220, 2)) > 0.2f)))) { V p_2221 = js_mcall(H_2196, W[882], M_none, 2, Vs({ idx(a_2219, 0), idx(a_2219, 1) })); (void)p_2221;
V q_2222 = js_mcall(H_2196, W[882], M_none, 2, Vs({ idx(b_2220, 0), idx(b_2220, 1) })); (void)q_2222;
if (((num(idx(a_2219, 2)) > (-0.2f)))) { (void)b245(js_arr(Vs({ p_2221, q_2222 }), 2), N((0.07f * num(get(H_2196, W[881], &C[1265])))), c_2198, UNDEF); } } } } }
return UNDEF;
}
static V w319(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b319((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:185 */
static V b326(V *E) {
if ((eq(E[0], S(W[558])))) { (void)b248(N((float)(0)), N((float)(0)), N(0.95f), N(0.62f), N((float)(0)), b238(E[1], E[2], N(0.5f))); }
if ((eq(E[0], S(W[559])))) { { V l_3016 = js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.2f)) }), 2), js_arr(Vs({ N((-0.1f)), N((-0.35f)) }), 2), js_arr(Vs({ N(0.4f), N((-0.1f)) }), 2), js_arr(Vs({ N((-0.3f)), N(0.25f) }), 2), js_arr(Vs({ N(0.2f), N(0.35f) }), 2) }), 5); if (l_3016.t != T_OBJ || l_3016.o->kind != K_ARR) js_bad("for of"); else for (int i_3017 = 0; i_3017 < l_3016.o->n; i_3017++) { V t_3018 = l_3016.o->v[i_3017]; V x_2231 = idx(t_3018, 0); (void)x_2231; V y_2232 = idx(t_3018, 1); (void)y_2232; { (void)b247(N((num(E[3]) * num(x_2231))), y_2232, N(0.12f), E[4]); } } } }
if ((eq(E[0], S(W[561])))) { (void)b300(E[2], N(0.34f), js_arr(Vs({ N((-0.9f)), N((-0.2f)), N(0.9f), N((-0.2f)) }), 4));
(void)b300(E[2], N(0.34f), js_arr(Vs({ N((-0.8f)), N(0.4f), N(0.8f), N(0.4f) }), 4)); }
if ((eq(E[0], S(W[519])))) { (void)b301((float)(1), 0.45f);
set(g_1665, W[264], E[2], &C[1271]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); }
if ((eq(E[0], S(W[563])))) { { V l_3019 = js_arr(Vs({ N((-0.4f)), N(0.1f), N(0.6f) }), 3); if (l_3019.t != T_OBJ || l_3019.o->kind != K_ARR) js_bad("for of"); else for (int i_3020 = 0; i_3020 < l_3019.o->n; i_3020++) { V y_2233 = l_3019.o->v[i_3020]; (void)y_2233; { (void)b300(E[4], N(0.13f), js_arr(Vs({ N(((-num(E[3])) * 0.3f)), N((0.1f + (num(y_2233) * 0.3f))), N((num(E[3]) * 1.4f)), y_2233 }), 4)); } } } }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[560]))))) { (void)b247(N((-0.5f)), N(0.75f), N(0.2f), E[4]); }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[562]))))) { (void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ N((-0.5f)) }));
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[288], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.34f)), N(1.9f), N(0.68f), N(0.34f) }));
set(g_1665, W[264], S(W[927]), &C[1272]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
set(g_1665, W[264], E[2], &C[1273]);
(void)js_mcall(g_1665, W[280], M_fillRect, 4, Vs({ N((-0.32f)), N((-0.34f)), N(0.64f), N(0.68f) }));
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr); }
if ((((num(E[3]) < (float)(0))) && (eq(E[0], S(W[564]))))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N(0.3f), N((-0.6f)) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N((float)(1)), N(0.4f), N(0.7f), N(0.8f), N(0.3f), N(0.8f) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N((-0.1f)), N(0.8f), N((-0.4f)), N(0.4f), N(0.3f), N((-0.6f)) }));
set(g_1665, W[264], S(W[488]), &C[1274]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); }
return UNDEF;
}
static V w326(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b326(E)); }
/* marks, avatar-draw.js:183 */
static V b325(V B_2223, V H_2224, V skin_2225) {
V kind_2226 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2223, W[814], &C[1266]), S(W[388]) })); (void)kind_2226;
if ((eq(kind_2226, S(W[373])))) { return UNDEF; }
V c_2227 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2223, W[814], &C[1267]), S(W[388]) })); (void)c_2227;
V s_2228 = b280(num(get(get(get(B_2223, W[814], &C[1268]), W[388], &C[1269]), W[26], &C[1270]))); (void)s_2228;
V ink_2229 = (((b240(skin_2225) < 0.3f)) ? b238(skin_2225, S(W[925]), N(0.6f)) : b238(skin_2225, S(W[926]), N(0.55f))); (void)ink_2229;
{ V l_3013 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3013.t != T_OBJ || l_3013.o->kind != K_ARR) js_bad("for of"); else for (int i_3014 = 0; i_3014 < l_3013.o->n; i_3014++) { V m_2230 = l_3013.o->v[i_3014]; (void)m_2230; { (void)b260(H_2224, N((num(m_2230) * 0.58f)), N((-0.24f)), (0.2f * num(s_2228)), js_fn(w326, Vs({ kind_2226, skin_2225, c_2227, m_2230, ink_2229 }), 5), UNDEF); } } }
return UNDEF;
}
static V w325(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b325((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b328(V *E, V b_2240) {
return b325(b_2240, E[0], E[1]);
}
static V w328(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b328(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b329(V *E, V b_2241) {
return b308(b_2241, E[0], UNDEF);
}
static V w329(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b329(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:193 */
static V b331(V *E) {
return b306(js_mcall(P_1641, W[25], M_none, 2, Vs({ get(E[0], W[814], &C[1286]), S(W[94]) })), E[1], E[2], num(get(get(E[3], W[246], &C[1287]), W[117], &C[1288])));
}
static V w331(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b331(E)); }
/* a function, avatar-draw.js:193 */
static V b330(V *E, V b_2242) {
V c_2243 = ({ auto t_3022 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2242, W[814], &C[1282]), S(W[94]) })); tru(t_3022) ? t_3022 : E[0]; }); (void)c_2243;
(void)b260(E[1], N((float)(0)), N((-0.56f)), (0.36f * num(js_call(mix_1650, 3, Vs({ N(0.66f), N(1.4f), get(get(get(b_2242, W[814], &C[1283]), W[94], &C[1284]), W[26], &C[1285]) })))), js_fn(w331, Vs({ b_2242, c_2243, E[0], E[2] }), 4), UNDEF);
return UNDEF;
}
static V w330(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b330(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:194 */
static V b333(V *E) {
return ({ auto a_3028 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(E[0], W[814], &C[1295]), S(W[275]) })); auto a_3029 = E[1]; auto a_3030 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(E[0], W[814], &C[1296]), S(W[275]) })); auto a_3031 = E[2]; auto a_3032 = mx(num(get(get(E[3], W[246], &C[1297]), W[254], &C[1298])), num(({ auto t_3026 = get(E[3], W[928], &C[1299]); tru(t_3026) ? t_3026 : N((float)(0)); }))); auto a_3033 = ({ auto t_3027 = get(E[3], W[118], &C[1300]); tru(t_3027) ? t_3027 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); b303(a_3028, a_3029, a_3030, a_3031, a_3032, a_3033); });
}
static V w333(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b333(E)); }
/* a function, avatar-draw.js:194 */
static V b332(V *E, V b_2244) {
float X_2245 = (0.4f * num(js_call(mix_1650, 3, Vs({ N(0.78f), N(1.24f), get(get(get(b_2244, W[814], &C[1289]), W[275], &C[1290]), W[30], &C[1291]) })))); (void)X_2245;
float s_2246 = (0.285f * num(js_call(mix_1650, 3, Vs({ N(0.68f), N(1.36f), get(get(get(b_2244, W[814], &C[1292]), W[275], &C[1293]), W[26], &C[1294]) })))); (void)s_2246;
{ V l_3023 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3023.t != T_OBJ || l_3023.o->kind != K_ARR) js_bad("for of"); else for (int i_3024 = 0; i_3024 < l_3023.o->n; i_3024++) { V m_2247 = l_3023.o->v[i_3024]; (void)m_2247; { (void)b260(E[0], N((num(m_2247) * X_2245)), N(0.06f), s_2246, js_fn(w333, Vs({ b_2244, m_2247, E[1], E[2] }), 4), UNDEF); } } }
return UNDEF;
}
static V w332(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b332(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:195 */
static V b335(V *E) {
return b304(E[0], E[1], E[2].o->v[0]);
}
static V w335(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b335(E)); }
/* a function, avatar-draw.js:195 */
static V b334(V *E, V b_2248) {
V kind_2249 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2248, W[814], &C[1301]), S(W[368]) })); (void)kind_2249;
Obj *c_2250 = box(js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2248, W[814], &C[1302]), S(W[368]) })));
if (((fabsf((b240(c_2250->v[0]) - b240(E[0]))) < 0.1f))) { bset(c_2250, b238(c_2250->v[0], ((tru(E[1])) ? PALE_1657 : DARK_1655), N(0.4f))); }
float up_2251 = ((0.44f + (0.1f * (num(get(get(get(b_2248, W[814], &C[1303]), W[275], &C[1304]), W[26], &C[1305])) - 0.5f))) + (0.1f * num(get(get(E[2], W[246], &C[1306]), W[117], &C[1307])))); (void)up_2251;
float X_2252 = (0.42f * num(js_call(mix_1650, 3, Vs({ N(0.86f), N(1.16f), get(get(get(b_2248, W[814], &C[1308]), W[275], &C[1309]), W[30], &C[1310]) })))); (void)X_2252;
{ V l_3034 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3034.t != T_OBJ || l_3034.o->kind != K_ARR) js_bad("for of"); else for (int i_3035 = 0; i_3035 < l_3034.o->n; i_3035++) { V m_2253 = l_3034.o->v[i_3035]; (void)m_2253; { (void)b260(E[3], N((num(m_2253) * X_2252)), N(up_2251), (0.27f * num(js_call(mix_1650, 3, Vs({ N(0.7f), N(1.35f), get(get(get(b_2248, W[814], &C[1311]), W[368], &C[1312]), W[26], &C[1313]) })))), js_fn(w335, Vs({ kind_2249, m_2253, O(c_2250) }), 3), UNDEF); } } }
return UNDEF;
}
static V w334(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b334(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:196 */
static V b337(V *E) {
return ({ auto a_3037 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(E[0], W[814], &C[1317]), S(W[95]) })); auto a_3038 = E[1]; auto a_3039 = b241(E[1], N(0.45f)); b305(a_3037, a_3038, a_3039); });
}
static V w337(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b337(E)); }
/* a function, avatar-draw.js:196 */
static V b336(V *E, V b_2254) {
V c_2255 = ((tru(E[0])) ? b238(E[1], S(W[925]), N(0.4f)) : b241(E[1], N(0.3f))); (void)c_2255;
(void)b260(E[2], N((float)(0)), N((-0.22f)), num(b280(num(get(get(get(b_2254, W[814], &C[1314]), W[95], &C[1315]), W[26], &C[1316])))), js_fn(w337, Vs({ b_2254, c_2255 }), 2), N(1.06f));
return UNDEF;
}
static V w336(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b336(E, (n > 0 ? A[0] : UNDEF))); }
/* face, avatar-draw.js:190 */
static V b327(V B_2234, V L_2235) {
V H_2236 = get(B_2234, W[510], &C[1275]); (void)H_2236;
V skin_2237 = idx(get(get(P_1641, W[675], &C[1276]), W[496], &C[1277]), get(get(get(B_2234, W[814], &C[1278]), W[358], &C[1279]), W[357], &C[1280])); (void)skin_2237;
bool dark_2238 = (b240(skin_2237) < 0.3f); (void)dark_2238;
V ink_2239 = ((dark_2238) ? b238(skin_2237, S(W[925]), N(0.62f)) : b238(skin_2237, S(W[926]), N(0.62f))); (void)ink_2239;
if (((num(idx(get(H_2236, W[832], &C[1281]), 2)) < (-0.45f)))) { return UNDEF; }
(void)js_call(L_2235, 2, Vs({ S(W[388]), js_fn(w328, Vs({ H_2236, skin_2237 }), 2) }));
(void)js_call(L_2235, 2, Vs({ S(W[372]), js_fn(w329, Vs({ H_2236 }), 1) }));
(void)js_call(L_2235, 2, Vs({ S(W[94]), js_fn(w330, Vs({ ink_2239, H_2236, B_2234 }), 3) }));
(void)js_call(L_2235, 2, Vs({ S(W[275]), js_fn(w332, Vs({ H_2236, skin_2237, B_2234 }), 3) }));
(void)js_call(L_2235, 2, Vs({ S(W[368]), js_fn(w334, Vs({ skin_2237, val(dark_2238), B_2234, H_2236 }), 4) }));
(void)js_call(L_2235, 2, Vs({ S(W[95]), js_fn(w336, Vs({ val(dark_2238), skin_2237, H_2236 }), 3) }));
return UNDEF;
}
static V w327(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b327((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cup, avatar-draw.js:202 */
static V b339(V *E, float m_2267, float x_2268, float w_2269, float h_2270, float d_2271, V col_2272, float round_2273) {
V q_2274 = js_mcall(E[0], W[883], M_none, 3, Vs({ N((m_2267 * x_2268)), N((-0.04f)), N((float)(0)) })); (void)q_2274;
V o_2275 = js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2274, 0), idx(q_2274, 1) })); (void)o_2275;
float W_2276 = (((w_2269 * fabsf(num(idx(get(E[0], W[87], &C[1326]), 0)))) + (d_2271 * fabsf(num(idx(get(E[0], W[832], &C[1327]), 0))))) * num(get(E[0], W[881], &C[1328]))); (void)W_2276;
float T_2277 = (h_2270 * num(get(E[0], W[881], &C[1329]))); (void)T_2277;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(o_2275, 0), idx(o_2275, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ get(E[0], W[880], &C[1330]) }));
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[288], M_roundRect, 5, Vs({ N(((-W_2276) / (float)(2))), N(((-T_2277) / (float)(2))), N(W_2276), N(T_2277), N(((mn(W_2276, T_2277) / (float)(2)) * round_2273)) }));
set(g_1665, W[264], col_2272, &C[1331]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w339(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b339(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* a function, avatar-draw.js:205 */
static V b340(V *E, V p_3046) {
V x_2293 = idx(p_3046, 0); (void)x_2293; V y_2294 = idx(p_3046, 1); (void)y_2294; V q_2295 = js_mcall(E[0], W[883], M_none, 3, Vs({ N((num(E[1]) * num(x_2293))), y_2294, N((float)(0)) })); (void)q_2295;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2295, 0), idx(q_2295, 1) }));
return UNDEF;
}
static V w340(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b340(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:205 */
static V b341(V *E, V p_3047) {
V x_2296 = idx(p_3047, 0); (void)x_2296; V y_2297 = idx(p_3047, 1); (void)y_2297; V q_2298 = js_mcall(E[0], W[883], M_none, 3, Vs({ N((num(E[1]) * num(x_2296))), y_2297, N(0.05f) })); (void)q_2298;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2298, 0), idx(q_2298, 1) }));
return UNDEF;
}
static V w341(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b341(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b342(V *E, V t_2304) {
return ({ V t_3051 = E[0]; V t_3052 = ({ V t_3053 = js_arr(nullptr, 0); js_push_all(t_3053, t_2304); t_3053; }); js_mcall(t_3051, W[883], M_none, t_3052.o->n, t_3052.o->v); });
}
static V w342(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b342(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b343(V *E, V t_2306) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(t_2306, 0), idx(t_2306, 1) }));
}
static V w343(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b343(E, (n > 0 ? A[0] : UNDEF))); }
/* phones, avatar-draw.js:200 */
static V b338(V B_2256, V H_2257, V back_2258) {
V kind_2259 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2256, W[814], &C[1318]), S(W[375]) })); (void)kind_2259;
if ((eq(kind_2259, S(W[373])))) { return UNDEF; }
V c_2260 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2256, W[814], &C[1319]), S(W[375]) })); (void)c_2260;
V s_2261 = b280(num(get(get(get(B_2256, W[814], &C[1320]), W[375], &C[1321]), W[26], &C[1322]))); (void)s_2261;
V hat_2262 = idx(HATS_1688, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2256, W[814], &C[1323]), S(W[173]) }))); (void)hat_2262;
V hair_2263 = idx(HAIR_1687, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2256, W[814], &C[1324]), S(W[174]) }))); (void)hair_2263;
float R_2264 = (tru(get(hair_2263, W[906], &C[1325])) ? 1.3f : 1.17f); (void)R_2264;
V soft_2265 = b241(c_2260, N(0.3f)); (void)soft_2265;
V cup_2266 = js_fn(w339, Vs({ H_2257 }), 1); (void)cup_2266;
if (((eq(kind_2259, S(W[577]))) || (eq(kind_2259, S(W[578]))))) { { V l_3040 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3040.t != T_OBJ || l_3040.o->kind != K_ARR) js_bad("for of"); else for (int i_3041 = 0; i_3041 < l_3040.o->n; i_3041++) { V m_2278 = l_3040.o->v[i_3041]; (void)m_2278; { V q_2279 = js_mcall(H_2257, W[883], M_none, 3, Vs({ N((num(m_2278) * 1.02f)), N((-0.06f)), N(0.06f) })); (void)q_2279;
if ((!eq(B((num(idx(q_2279, 2)) < (-0.12f))), back_2258))) { continue; }
V o_2280 = js_mcall(H_2257, W[882], M_none, 2, Vs({ idx(q_2279, 0), idx(q_2279, 1) })); (void)o_2280;
V e_2281 = js_mcall(H_2257, W[882], M_none, 2, Vs({ idx(q_2279, 0), N((num(idx(q_2279, 1)) - (0.3f * num(s_2261)))) })); (void)e_2281;
if ((eq(kind_2259, S(W[577])))) { (void)b245(js_arr(Vs({ o_2280, e_2281 }), 2), N(((0.11f * num(s_2261)) * num(get(H_2257, W[881], &C[1332])))), c_2260, UNDEF); }
(void)b247(idx(o_2280, 0), idx(o_2280, 1), N(((0.12f * num(s_2261)) * num(get(H_2257, W[881], &C[1333])))), c_2260); } } }
return UNDEF; }
if ((!tru(back_2258) && (!eq(kind_2259, S(W[911]))))) { V o_2282 = js_arr(nullptr, 0); (void)o_2282;
float sq_2283 = ((eq(kind_2259, S(W[511]))) ? 0.55f : (float)(1)); (void)sq_2283;
float w_2284 = ((((eq(kind_2259, S(W[538]))) ? 0.07f : ((eq(kind_2259, S(W[511]))) ? 0.1f : 0.13f)) * sqrtf(num(s_2261))) * num(get(H_2257, W[881], &C[1334]))); (void)w_2284;
{ int i_2285 = 0; (void)i_2285; for (; ((i_2285 <= 28)); i_2285++) { float a_2286 = (((float)(i_2285) / (float)(28)) * PI_1652); (void)a_2286;
float ca_2287 = cosf(a_2286); (void)ca_2287;
float sa_2288 = sinf(a_2286); (void)sa_2288;
V q_2289 = js_mcall(H_2257, W[883], M_none, 3, Vs({ N(((sgn(ca_2287) * powr(fabsf(ca_2287), sq_2283)) * R_2264)), N((powr(sa_2288, sq_2283) * (R_2264 + 0.02f))), N((float)(0)) })); (void)q_2289;
if (((eq(hat_2262, N((float)(1)))) && ((sa_2288 > 0.5f)))) { if (tru(js_len(o_2282))) { (void)b245(o_2282, N(w_2284), c_2260, UNDEF); }
js_set(o_2282, W[929], val(0), &C[1335]);
continue; }
(void)js_mcall(o_2282, W[270], M_push, 1, Vs({ js_mcall(H_2257, W[882], M_none, 2, Vs({ idx(q_2289, 0), idx(q_2289, 1) })) })); } }
(void)b245(o_2282, N(w_2284), c_2260, UNDEF);
if (((eq(kind_2259, S(W[580]))) && (!eq(hat_2262, N((float)(1)))))) { { V l_3043 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3043.t != T_OBJ || l_3043.o->kind != K_ARR) js_bad("for of"); else for (int i_3044 = 0; i_3044 < l_3043.o->n; i_3044++) { V m_2290 = l_3043.o->v[i_3044]; (void)m_2290; { V a_2291 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.28f), N(1.1f) }), 2), js_arr(Vs({ N(0.88f), N(0.78f) }), 2), js_arr(Vs({ N(0.86f), N(1.55f) }), 2) }), 3), W[297], M_map, 1, Vs({ js_fn(w340, Vs({ H_2257, m_2290 }), 2) })); (void)a_2291;
(void)b246(a_2291, c_2260, N((0.1f * num(get(H_2257, W[881], &C[1336])))));
V z_2292 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.45f), N(1.12f) }), 2), js_arr(Vs({ N(0.76f), N(0.96f) }), 2), js_arr(Vs({ N(0.76f), N(1.34f) }), 2) }), 3), W[297], M_map, 1, Vs({ js_fn(w341, Vs({ H_2257, m_2290 }), 2) })); (void)z_2292;
if (((num(idx(get(H_2257, W[832], &C[1337]), 2)) > (float)(0)))) { (void)b246(z_2292, b238(c_2260, S(W[493]), N(0.7f)), N((0.03f * num(get(H_2257, W[881], &C[1338]))))); } } } } } }
{ V l_3048 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3048.t != T_OBJ || l_3048.o->kind != K_ARR) js_bad("for of"); else for (int i_3049 = 0; i_3049 < l_3048.o->n; i_3049++) { V m_2299 = l_3048.o->v[i_3049]; (void)m_2299; { V z_2300 = idx(js_mcall(H_2257, W[883], M_none, 3, Vs({ N((num(m_2299) * 1.2f)), N((float)(0)), N((float)(0)) })), 2); (void)z_2300;
if ((!eq(B((num(z_2300) < (-0.25f))), back_2258))) { continue; }
if ((eq(kind_2259, S(W[538])))) { (void)js_call(cup_2266, 7, Vs({ m_2299, N(1.12f), N((0.2f * num(s_2261))), N((0.56f * num(s_2261))), N((0.56f * num(s_2261))), c_2260, N((float)(1)) }));
continue; }
float h_2301 = (0.92f * num(s_2261)); (void)h_2301;
bool sq_2302 = eq(kind_2259, S(W[511])); (void)sq_2302;
(void)js_call(cup_2266, 7, Vs({ m_2299, N(1.03f), N((0.13f * num(s_2261))), N((h_2301 * 0.84f)), N((0.66f * num(s_2261))), soft_2265, N((float)(1)) }));
(void)js_call(cup_2266, 7, Vs({ m_2299, N((1.24f + (0.05f * (num(s_2261) - (float)(1))))), N((0.3f * num(s_2261))), N(h_2301), N((0.78f * num(s_2261))), c_2260, N(((sq_2302) ? 0.5f : 0.95f)) }));
if (((num(z_2300) > 0.3f))) { (void)js_call(cup_2266, 7, Vs({ m_2299, N(1.24f), N(0.1f), N((h_2301 * 0.46f)), N((0.4f * num(s_2261))), soft_2265, N((float)(1)) })); } } } }
if (((eq(kind_2259, S(W[579]))) && !tru(back_2258))) { V p_2303 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.2f), N((-0.25f)), N(0.1f) }), 3), js_arr(Vs({ N(1.12f), N((-0.62f)), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N((-0.7f)), N(0.92f) }), 3) }), 3), W[297], M_map, 1, Vs({ js_fn(w342, Vs({ H_2257 }), 1) })); (void)p_2303;
if (((num(idx(idx(p_2303, 1), 2)) > (float)(0)))) { V q_2305 = js_mcall(p_2303, W[297], M_map, 1, Vs({ js_fn(w343, Vs({ H_2257 }), 1) })); (void)q_2305;
(void)b245(q_2305, N((0.07f * num(get(H_2257, W[881], &C[1339])))), c_2260, UNDEF);
(void)b247(idx(idx(q_2305, 2), 0), idx(idx(q_2305, 2), 1), N((0.12f * num(get(H_2257, W[881], &C[1340])))), c_2260); } }
return UNDEF;
}
static V w338(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b338((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* trim, avatar-draw.js:7 */
static V b243(V av_1752, V id_1753, V c_1754) {
return ({ auto t_3054 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ av_1752, id_1753 })); tru(t_3054) ? t_3054 : b242(c_1754); });
}
static V w243(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b243((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* Rr, avatar-draw.js:213 */
static V b345(V *E, float k_2324, V y_2325) {
return js_arr(Vs({ y_2325, N((k_2324 * num(E[0]))) }), 2);
}
static V w345(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b345(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b347(V *E) {
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ N((float)(1)), js_call(cl_1651, 3, Vs({ N(((float)(1) - (1.1f * num(idx(get(E[0], W[832], &C[1351]), 1))))), N(0.4f), N((float)(1)) })) }));
(void)b247(N((float)(0)), N((float)(0)), N((float)(1)), E[1]);
if (tru(E[2])) { (void)b247(N((float)(0)), N((float)(0)), N(0.9f), E[2]);
(void)b247(N((float)(0)), N((float)(0)), N(0.79f), E[1]);
(void)b246(HOME_1713, E[2], UNDEF); }
return UNDEF;
}
static V w347(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b347(E)); }
/* badge, avatar-draw.js:214 */
static V b346(V *E, V y_2326, V r_2327, V z0_2328, V col_2329, V hole_2330) {
return b260(E[0], N((float)(0)), y_2326, num(r_2327), js_fn(w347, Vs({ E[0], col_2329, hole_2330 }), 3), z0_2328);
}
static V w346(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b346(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b349(V *E, V p_3056) {
V a_2341 = idx(p_3056, 0); (void)a_2341; V r_2342 = idx(p_3056, 1); (void)r_2342; V y_2343 = idx(p_3056, 2); (void)y_2343; V q_2344 = js_mcall(E[0], W[883], M_none, 3, Vs({ N((sinf(num(a_2341)) * num(r_2342))), y_2343, N(((num(E[1]) * cosf(num(a_2341))) * num(r_2342))) })); (void)q_2344;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2344, 0), idx(q_2344, 1) }));
return UNDEF;
}
static V w349(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b349(E, (n > 0 ? A[0] : UNDEF))); }
/* peak, avatar-draw.js:214 */
static V b348(V *E, float m_2331, V col_2332) {
V o_2333 = js_arr(nullptr, 0); (void)o_2333;
int N_2334 = 14; (void)N_2334;
float a0_2335 = 1.12f; (void)a0_2335;
{ int i_2337 = 0; (void)i_2337; for (; ((i_2337 <= N_2334)); i_2337++) { V a_2338 = js_call(mix_1650, 3, Vs({ N((-a0_2335)), N(a0_2335), N(((float)(i_2337) / (float)(N_2334))) })); (void)a_2338;
(void)js_mcall(o_2333, W[270], M_push, 1, Vs({ js_arr(Vs({ a_2338, N((1.08f * num(E[0]))), N(((num(E[1]) + 0.06f) - (0.2f * powr((num(a_2338) / a0_2335), (float)(2))))) }), 3) })); } }
{ int i_2339 = N_2334; (void)i_2339; for (; ((i_2339 >= 0)); i_2339--) { V a_2340 = js_call(mix_1650, 3, Vs({ N((-a0_2335)), N(a0_2335), N(((float)(i_2339) / (float)(N_2334))) })); (void)a_2340;
(void)js_mcall(o_2333, W[270], M_push, 1, Vs({ js_arr(Vs({ a_2340, N(((1.1f + (0.8f * powr(cosf((((num(a_2340) / a0_2335) * PI_1652) / (float)(2))), 0.8f))) * num(E[0]))), N((((num(E[1]) + 0.02f) - (0.2f * powr((num(a_2340) / a0_2335), (float)(2)))) - (0.2f * cosf((((num(a_2340) / a0_2335) * PI_1652) / (float)(2)))))) }), 3) })); } }
V p_2336 = js_mcall(o_2333, W[297], M_map, 1, Vs({ js_fn(w349, Vs({ E[2], val(m_2331) }), 2) })); (void)p_2336;
(void)b246(p_2336, col_2332, N((0.07f * num(get(E[2], W[881], &C[1352])))));
return UNDEF;
}
static V w348(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b348(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* brim, avatar-draw.js:215 */
static V b350(V *E, V r_2345, V y_2346, V col_2347, float w_2348) {
V o_2349 = js_arr(nullptr, 0); (void)o_2349;
{ int i_2350 = 0; (void)i_2350; for (; ((i_2350 < 40)); i_2350++) { float a_2351 = (((float)(i_2350) / (float)(40)) * TAU_1653); (void)a_2351;
V q_2352 = js_mcall(E[0], W[883], M_none, 3, Vs({ N((sinf(a_2351) * num(js_call(r_2345, 1, Vs({ N(a_2351) }))))), js_call(y_2346, 1, Vs({ N(a_2351) })), N((cosf(a_2351) * num(js_call(r_2345, 1, Vs({ N(a_2351) }))))) })); (void)q_2352;
(void)js_mcall(o_2349, W[270], M_push, 1, Vs({ js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2352, 0), idx(q_2352, 1) })) })); } }
(void)b246(o_2349, col_2347, N((w_2348 * num(get(E[0], W[881], &C[1353])))));
return UNDEF;
}
static V w350(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b350(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : 0.1f))); }
/* dome, avatar-draw.js:216 */
static V b351(V *E, float h_2353, float r_2354) {
V o_2355 = js_arr(nullptr, 0); (void)o_2355;
{ int i_2356 = 0; (void)i_2356; for (; ((i_2356 <= 8)); i_2356++) { float a_2357 = ((((float)(i_2356) / (float)(8)) * PI_1652) / (float)(2)); (void)a_2357;
(void)js_mcall(o_2355, W[270], M_push, 1, Vs({ js_arr(Vs({ N((num(E[0]) + (sinf(a_2357) * h_2353))), N(((r_2354 * num(E[1])) * mx(0.04f, powr(cosf(a_2357), 0.75f)))) }), 2) })); } }
(void)b266(E[2], o_2355, E[3]);
return UNDEF;
}
static V w351(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b351(E, (n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 1.1f))); }
/* a function, avatar-draw.js:217 */
static V b352(V *E, V x_2362, V i_2363) {
V t_2364 = js_mcall(E[0], W[883], M_none, 3, Vs({ x_2362, js_add((num(E[1]) + 0.02f), idx(js_arr(Vs({ N((float)(0)), N(0.24f), N(0.32f), N(0.24f), N((float)(0)) }), 5), i_2363)), N((1.05f * num(E[2]))) })); (void)t_2364;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(t_2364, 0), idx(t_2364, 1) }));
return UNDEF;
}
static V w352(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b352(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:221 */
static float b353(V *E) {
return (1.62f * num(E[0]));
}
static V w353(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b353(E)); }
/* a function, avatar-draw.js:221 */
static float b354(V *E, float a_2367) {
return ((num(E[0]) + 0.02f) + (0.07f * cosf(((float)(2) * a_2367))));
}
static V w354(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b354(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b355(V *E, float a_2368) {
return ((1.72f + (0.1f * cosf(((float)(2) * a_2368)))) * num(E[0]));
}
static V w355(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b355(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b356(V *E, V a_2369) {
return ((num(E[0]) - 0.06f) + (0.42f * powr(sinf(num(a_2369)), (float)(2))));
}
static V w356(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b356(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:225 */
static V b357(V *E, V t_2373) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ N(((num(idx(t_2373, 0)) * num(E[1])) * (float)((tru(get(E[0], W[885], &C[1363])) ? (-1) : 1)))), N(((num(idx(t_2373, 1)) * num(E[1])) + 0.02f)) }));
}
static V w357(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b357(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b358(V *E, V t_2387) {
return ({ V t_3060 = E[0]; V t_3061 = ({ V t_3062 = js_arr(nullptr, 0); js_push_all(t_3062, t_2387); t_3062; }); js_mcall(t_3060, W[883], M_none, t_3061.o->n, t_3061.o->v); });
}
static V w358(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b358(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b359(V q_2388, V t_2389) {
return js_add(q_2388, idx(t_2389, 2));
}
static V w359(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b359((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static float b360(V a_2390, V b_2391) {
return (num(idx(a_2390, 0)) - num(idx(b_2391, 0)));
}
static V w360(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b360((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b362(V *E, V q_2394) {
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(q_2394, 0), idx(q_2394, 1) }));
}
static V w362(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b362(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b361(V *E, V p_3063) {
V front_2392 = idx(p_3063, 0); (void)front_2392; V f_2393 = idx(p_3063, 1); (void)f_2393; return b246(js_mcall(f_2393, W[297], M_map, 1, Vs({ js_fn(w362, Vs({ E[0] }), 1) })), (tru(front_2392) ? E[1] : E[2]), N((0.05f * num(get(E[0], W[881], &C[1365])))));
}
static V w361(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b361(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:227 */
static V b363(V *E) {
if ((tru(E[0]))) { (void)b301(1.3f, 0.45f);
set(g_1665, W[264], E[1], &C[1367]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); } else { (void)b247(N((float)(0)), N((float)(0)), N(0.9f), E[1]); }
return UNDEF;
}
static V w363(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b363(E)); }
/* a function, avatar-draw.js:231 */
static V b364(V *E, V t_2409) {
V p_2410 = js_mcall(E[0], W[883], M_none, 3, Vs({ N((num(E[1]) * num(idx(t_2409, 0)))), idx(t_2409, 1), idx(t_2409, 2) })); (void)p_2410;
return js_mcall(E[0], W[882], M_none, 2, Vs({ idx(p_2410, 0), idx(p_2410, 1) }));
return UNDEF;
}
static V w364(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b364(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:235 */
static V b365(V *E, V t_2429) {
return ({ V t_3086 = E[0]; V t_3087 = ({ V t_3088 = js_arr(nullptr, 0); js_push_all(t_3088, t_2429); t_3088; }); js_mcall(t_3086, W[882], M_none, t_3087.o->n, t_3087.o->v); });
}
static V w365(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b365(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:236 */
static V b366(V *E, V t_2433) {
return js_mcall(E[0], W[884], M_none, 3, Vs({ N(((num(E[1]) * num(idx(t_2433, 0))) * num(E[2]))), idx(t_2433, 1), idx(t_2433, 2) }));
}
static V w366(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b366(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static V b251(V *E, V j_1795) {
return js_add(idx(E[0], j_1795), ((num(idx(E[0], j_1795)) - (num(js_add(idx(E[1], j_1795), idx(E[2], j_1795))) / (float)(2))) * num(E[3])));
}
static V w251(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b251(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, avatar-draw.js:17 */
static V b250(V a_1788, V e_1789, V b_1790, float n_1791, float k_1792) {
V c_1793 = js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[297], M_map, 1, Vs({ js_fn(w251, Vs({ e_1789, a_1788, b_1790, val(k_1792) }), 4) })); (void)c_1793;
V o_1794 = js_arr(nullptr, 0); (void)o_1794;
{ int i_1796 = 0; (void)i_1796; for (; (((float)(i_1796) <= n_1791)); i_1796++) { float t_1797 = ((float)(i_1796) / n_1791); (void)t_1797;
float u_1798 = ((float)(1) - t_1797); (void)u_1798;
float k0_1799 = (u_1798 * u_1798); (void)k0_1799;
float k1_1800 = (((float)(2) * u_1798) * t_1797); (void)k1_1800;
float k2_1801 = (t_1797 * t_1797); (void)k2_1801;
(void)js_mcall(o_1794, W[270], M_push, 1, Vs({ js_arr(Vs({ N((((k0_1799 * num(idx(a_1788, 0))) + (k1_1800 * num(idx(c_1793, 0)))) + (k2_1801 * num(idx(b_1790, 0))))), N((((k0_1799 * num(idx(a_1788, 1))) + (k1_1800 * num(idx(c_1793, 1)))) + (k2_1801 * num(idx(b_1790, 1))))), N((((k0_1799 * num(idx(a_1788, 2))) + (k1_1800 * num(idx(c_1793, 2)))) + (k2_1801 * num(idx(b_1790, 2))))) }), 3) })); } }
return o_1794;
return UNDEF;
}
static V w250(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b250((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : (float)(10)), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : 0.8f))); }
/* a function, avatar-draw.js:237 */
static V b367(V a_2435) {
return b272(num(a_2435), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.42f) }), 2), js_arr(Vs({ N(0.75f), N(0.4f) }), 2), js_arr(Vs({ N(1.f), N((-0.35f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.6f)) }), 2) }), 4));
}
static V w367(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b367((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:238 */
static V b368(V *E, V p_3103) {
V x_2442 = idx(p_3103, 0); (void)x_2442; V y_2443 = idx(p_3103, 1); (void)y_2443; V w_2444 = idx(p_3103, 2); (void)w_2444; return js_mcall(E[0], W[883], M_none, 3, Vs({ N((num(x_2442) * num(E[1]))), N(((num(y_2443) * (0.6f + (0.4f * num(E[2])))) + 0.12f)), N((num(w_2444) * num(E[1]))) }));
}
static V w368(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b368(E, (n > 0 ? A[0] : UNDEF))); }
/* hat, avatar-draw.js:212 */
static V b344(V B_2307, V H_2308, V back_2309) {
V kind_2310 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2307, W[814], &C[1341]), S(W[173]) })); (void)kind_2310;
if ((eq(kind_2310, S(W[373])))) { return UNDEF; }
V c_2311 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2307, W[814], &C[1342]), S(W[173]) })); (void)c_2311;
V z_2312 = b243(get(B_2307, W[814], &C[1343]), S(W[173]), c_2311); (void)z_2312;
V s_2313 = js_call(mix_1650, 3, Vs({ N(0.9f), N(1.22f), get(get(get(B_2307, W[814], &C[1344]), W[173], &C[1345]), W[26], &C[1346]) })); (void)s_2313;
V tall_2314 = js_call(mix_1650, 3, Vs({ N(0.7f), N(1.45f), get(get(get(B_2307, W[814], &C[1347]), W[173], &C[1348]), W[26], &C[1349]) })); (void)tall_2314;
V band_2315 = ({ auto t_3055 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ get(B_2307, W[814], &C[1350]), S(W[173]) })); tru(t_3055) ? t_3055 : b241(c_2311, N(0.3f)); }); (void)band_2315;
float y0_2316 = 0.44f; (void)y0_2316;
V Rr_2317 = js_fn(w345, Vs({ s_2313 }), 1); (void)Rr_2317;
V badge_2318 = js_fn(w346, Vs({ H_2308 }), 1); (void)badge_2318;
V peak_2319 = js_fn(w348, Vs({ s_2313, val(y0_2316), H_2308 }), 3); (void)peak_2319;
V brim_2320 = js_fn(w350, Vs({ H_2308 }), 1); (void)brim_2320;
V dome_2321 = js_fn(w351, Vs({ val(y0_2316), s_2313, H_2308, c_2311 }), 4); (void)dome_2321;
int m_2322 = ((eq(kind_2310, S(W[583]))) ? (-1) : 1); (void)m_2322;
bool peakBack_2323 = (((float)(m_2322) * num(idx(get(H_2308, W[832], &C[1354]), 2))) < (-0.05f)); (void)peakBack_2323;
if (((js_retest("ap", kind_2310)) && (js_retest("Baseball|backwards", kind_2310)))) { V p_2358 = b238(c_2311, z_2312, N(0.28f)); (void)p_2358;
if (tru(back_2309)) { if ((peakBack_2323)) { (void)js_call(peak_2319, 2, Vs({ N((float)(m_2322)), p_2358 })); }
return UNDEF; }
(void)js_call(dome_2321, 1, Vs({ N(0.82f) }));
V top_2359 = js_mcall(H_2308, W[883], M_none, 3, Vs({ N((float)(0)), N((y0_2316 + 0.84f)), N((float)(0)) })); (void)top_2359;
V o_2360 = js_mcall(H_2308, W[882], M_none, 2, Vs({ idx(top_2359, 0), idx(top_2359, 1) })); (void)o_2360;
(void)b247(idx(o_2360, 0), idx(o_2360, 1), N((0.07f * num(get(H_2308, W[881], &C[1355])))), p_2358);
if (((m_2322 > 0))) { (void)js_call(badge_2318, 5, Vs({ N((y0_2316 + 0.445f)), N((0.23f * num(s_2313))), N(0.8f), z_2312, c_2311 })); } else { if (((num(idx(get(H_2308, W[832], &C[1356]), 2)) > (float)(0)))) { V q_2361 = js_mcall(js_arr(Vs({ N((-0.32f)), N((-0.2f)), N((float)(0)), N(0.2f), N(0.32f) }), 5), W[297], M_map, 1, Vs({ js_fn(w352, Vs({ H_2308, val(y0_2316), s_2313 }), 3) })); (void)q_2361;
(void)b246(q_2361, idx(get(get(P_1641, W[675], &C[1357]), W[496], &C[1358]), get(get(get(B_2307, W[814], &C[1359]), W[358], &C[1360]), W[357], &C[1361])), UNDEF); } }
if (!(peakBack_2323)) { (void)js_call(peak_2319, 2, Vs({ N((float)(m_2322)), p_2358 })); }
return UNDEF; }
if (tru(back_2309)) { if (((eq(kind_2310, S(W[593]))) || (eq(kind_2310, S(W[592]))))) { return UNDEF; }
return UNDEF; }
if ((eq(kind_2310, S(W[584])))) { (void)js_call(dome_2321, 2, Vs({ N((0.88f * num(tall_2314))), N(1.13f) }));
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.1f)), N((1.16f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.22f)), N((1.17f * num(s_2313))) }), 2) }), 2), band_2315);
V q_2365 = js_mcall(H_2308, W[883], M_none, 3, Vs({ N((float)(0)), N((y0_2316 + (0.98f * num(tall_2314)))), N((float)(0)) })); (void)q_2365;
V o_2366 = js_mcall(H_2308, W[882], M_none, 2, Vs({ idx(q_2365, 0), idx(q_2365, 1) })); (void)o_2366;
(void)b247(idx(o_2366, 0), idx(o_2366, 1), N(((0.22f * num(s_2313)) * num(get(H_2308, W[881], &C[1362])))), z_2312); }
if ((eq(kind_2310, S(W[585])))) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.02f)), N((1.62f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.05f)), N((1.62f * num(s_2313))) }), 2) }), 2), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(y0_2316), N((1.04f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + (1.15f * num(tall_2314)))), N((1.12f * num(s_2313))) }), 2) }), 2), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 + 0.06f)), N((1.05f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.3f)), N((1.06f * num(s_2313))) }), 2) }), 2), z_2312); }
if ((eq(kind_2310, S(W[586])))) { (void)js_call(brim_2320, 3, Vs({ js_fn(w353, Vs({ s_2313 }), 1), js_fn(w354, Vs({ val(y0_2316) }), 1), c_2311 }));
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(y0_2316), N((1.08f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + (0.6f * num(tall_2314)))), N((0.92f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + (0.76f * num(tall_2314)))), N((0.7f * num(s_2313))) }), 2) }), 3), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 + 0.05f)), N((1.08f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.26f)), N((1.03f * num(s_2313))) }), 2) }), 2), band_2315); }
if ((eq(kind_2310, S(W[587])))) { (void)js_call(brim_2320, 3, Vs({ js_fn(w355, Vs({ s_2313 }), 1), js_fn(w356, Vs({ val(y0_2316) }), 1), c_2311 }));
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(y0_2316), N((1.06f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + (0.62f * num(tall_2314)))), N((0.9f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + (0.8f * num(tall_2314)))), N((0.6f * num(s_2313))) }), 2) }), 3), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 + 0.04f)), N((1.07f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.2f)), N((1.03f * num(s_2313))) }), 2) }), 2), band_2315); }
if ((eq(kind_2310, S(W[588])))) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(y0_2316), N((1.72f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.06f)), N((1.72f * num(s_2313))) }), 2) }), 2), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(y0_2316), N((1.04f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + (0.55f * num(tall_2314)))), N((1.02f * num(s_2313))) }), 2) }), 2), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 + 0.07f)), N((1.05f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.28f)), N((1.05f * num(s_2313))) }), 2) }), 2), z_2312); }
if ((eq(kind_2310, S(W[589])))) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 + 0.1f)), N((1.1f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + (0.72f * num(tall_2314)))), N((0.94f * num(s_2313))) }), 2) }), 2), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.2f)), N((1.42f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.16f)), N((1.1f * num(s_2313))) }), 2) }), 2), b238(c_2311, z_2312, N(0.14f))); }
if ((eq(kind_2310, S(W[590])))) { V q_2370 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-1.02f)), N(y0_2316) }), 2), js_arr(Vs({ N((-1.35f)), N((y0_2316 + 0.3f)) }), 2), js_arr(Vs({ N((-1.f)), N((y0_2316 + 0.72f)) }), 2), js_arr(Vs({ N((float)(0)), N((y0_2316 + 0.84f)) }), 2), js_arr(Vs({ N(1.1f), N((y0_2316 + 0.74f)) }), 2), js_arr(Vs({ N(1.62f), N((y0_2316 + 0.34f)) }), 2), js_arr(Vs({ N(1.45f), N((y0_2316 + 0.05f)) }), 2), js_arr(Vs({ N(0.9f), N((y0_2316 + 0.02f)) }), 2) }), 8), W[297], M_map, 1, Vs({ js_fn(w357, Vs({ H_2308, s_2313 }), 2) })); (void)q_2370;
(void)b246(b270(q_2370, (float)(4)), c_2311, UNDEF);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.06f)), N((1.07f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.08f)), N((1.07f * num(s_2313))) }), 2) }), 2), band_2315);
V a_2371 = js_mcall(H_2308, W[882], M_none, 2, Vs({ N(0.08f), N((y0_2316 + (0.84f * num(s_2313)))) })); (void)a_2371;
V b_2372 = js_mcall(H_2308, W[882], M_none, 2, Vs({ N(0.14f), N((y0_2316 + (1.f * num(s_2313)))) })); (void)b_2372;
(void)b245(js_arr(Vs({ a_2371, b_2372 }), 2), N((0.09f * num(get(H_2308, W[881], &C[1364])))), c_2311, UNDEF); }
if ((eq(kind_2310, S(W[591])))) { float r_2374 = (0.86f * num(s_2313)); (void)r_2374;
int N_2375 = 10; (void)N_2375;
float lo_2376 = (y0_2316 + 0.22f); (void)lo_2376;
V o_2377 = js_arr(nullptr, 0); (void)o_2377;
{ V l_3057 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3057.t != T_OBJ || l_3057.o->kind != K_ARR) js_bad("for of"); else for (int i_3058 = 0; i_3058 < l_3057.o->n; i_3058++) { V w_2378 = l_3057.o->v[i_3058]; (void)w_2378; { V p_2379 = js_arr(nullptr, 0); (void)p_2379;
{ int i_2382 = 0; (void)i_2382; for (; ((i_2382 <= N_2375)); i_2382++) { float a_2383 = ((((float)(i_2382) / (float)(N_2375)) * PI_1652) + (tru(w_2378) ? (float)(0) : PI_1652)); (void)a_2383;
float aa_2384 = (a_2383 - (PI_1652 / (float)(2))); (void)aa_2384;
(void)js_mcall(p_2379, W[270], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2384) * r_2374)), N(((lo_2376 + (0.32f * num(tall_2314))) + (tru((i_2382 % 2)) ? (0.34f * num(tall_2314)) : (float)(0)))), N((cosf(aa_2384) * r_2374)) }), 3) })); } }
{ int i_2385 = N_2375; (void)i_2385; for (; ((i_2385 >= 0)); i_2385--) { float aa_2386 = (((((float)(i_2385) / (float)(N_2375)) * PI_1652) + (tru(w_2378) ? (float)(0) : PI_1652)) - (PI_1652 / (float)(2))); (void)aa_2386;
(void)js_mcall(p_2379, W[270], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2386) * r_2374)), N(lo_2376), N((cosf(aa_2386) * r_2374)) }), 3) })); } }
V f_2380 = js_mcall(p_2379, W[297], M_map, 1, Vs({ js_fn(w358, Vs({ H_2308 }), 1) })); (void)f_2380;
bool front_2381 = (num(js_mcall(f_2380, W[930], M_reduce, 2, Vs({ js_fn(w359, nullptr, 0), N((float)(0)) }))) > (float)(0)); (void)front_2381;
(void)js_mcall(o_2377, W[270], M_push, 1, Vs({ js_arr(Vs({ B(front_2381), f_2380 }), 2) })); } } }
(void)js_mcall(js_mcall(o_2377, W[931], M_sort, 1, Vs({ js_fn(w360, nullptr, 0) })), W[255], M_forEach, 1, Vs({ js_fn(w361, Vs({ H_2308, c_2311, band_2315 }), 3) }));
{ V l_3064 = js_arr(Vs({ N((-0.95f)), N((float)(0)), N(0.95f) }), 3); if (l_3064.t != T_OBJ || l_3064.o->kind != K_ARR) js_bad("for of"); else for (int i_3065 = 0; i_3065 < l_3064.o->n; i_3065++) { V a_2395 = l_3064.o->v[i_3065]; (void)a_2395; { V q_2396 = js_mcall(H_2308, W[883], M_none, 3, Vs({ N((sinf(num(a_2395)) * r_2374)), N((lo_2376 + 0.16f)), N(((cosf(num(a_2395)) * r_2374) * 1.02f)) })); (void)q_2396;
if (((num(idx(q_2396, 2)) > 0.1f))) { V p_2397 = js_mcall(H_2308, W[882], M_none, 2, Vs({ idx(q_2396, 0), idx(q_2396, 1) })); (void)p_2397;
(void)b247(idx(p_2397, 0), idx(p_2397, 1), N((0.075f * num(get(H_2308, W[881], &C[1366])))), (tru(a_2395) ? S(W[378]) : S(W[488]))); } } } } }
if (((eq(kind_2310, S(W[592]))) || (eq(kind_2310, S(W[593]))))) { bool wz_2398 = eq(kind_2310, S(W[593])); (void)wz_2398;
float h_2399 = (((wz_2398) ? 1.75f : 1.15f) * num(tall_2314)); (void)h_2399;
float r_2400 = ((wz_2398) ? 1.06f : 0.66f); (void)r_2400;
float lo_2401 = ((wz_2398) ? y0_2316 : 0.78f); (void)lo_2401;
if ((wz_2398)) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.04f)), N((1.7f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.03f)), N((1.7f * num(s_2313))) }), 2) }), 2), c_2311); }
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(lo_2401), N((r_2400 * num(s_2313))) }), 2), js_arr(Vs({ N((lo_2401 + (h_2399 * 0.5f))), N(((r_2400 * num(s_2313)) * 0.5f)) }), 2), js_arr(Vs({ N((lo_2401 + h_2399)), N(0.03f) }), 2) }), 3), c_2311);
if ((wz_2398)) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((lo_2401 + 0.04f)), N((1.06f * num(s_2313))) }), 2), js_arr(Vs({ N((lo_2401 + 0.24f)), N((0.95f * num(s_2313))) }), 2) }), 2), z_2312); }
{ V l_3067 = ((wz_2398) ? js_arr(Vs({ js_arr(Vs({ N((-0.3f)), N(0.75f) }), 2), js_arr(Vs({ N(0.25f), N(0.95f) }), 2), js_arr(Vs({ N(0.02f), N(0.5f) }), 2) }), 3) : js_arr(Vs({ js_arr(Vs({ N((-0.22f)), N(0.3f) }), 2), js_arr(Vs({ N(0.2f), N(0.38f) }), 2), js_arr(Vs({ N((float)(0)), N(0.66f) }), 2) }), 3)); if (l_3067.t != T_OBJ || l_3067.o->kind != K_ARR) js_bad("for of"); else for (int i_3068 = 0; i_3068 < l_3067.o->n; i_3068++) { V t_3069 = l_3067.o->v[i_3068]; V x_2402 = idx(t_3069, 0); (void)x_2402; V y_2403 = idx(t_3069, 1); (void)y_2403; { (void)b260(H_2308, N((num(x_2402) * r_2400)), N((lo_2401 + ((num(y_2403) * h_2399) * 0.75f))), 0.1f, js_fn(w363, Vs({ val(wz_2398), z_2312 }), 2), N(0.55f)); } } }
if (!(wz_2398)) { V q_2404 = js_mcall(H_2308, W[883], M_none, 3, Vs({ N((float)(0)), N((lo_2401 + h_2399)), N((float)(0)) })); (void)q_2404;
V o_2405 = js_mcall(H_2308, W[882], M_none, 2, Vs({ idx(q_2404, 0), idx(q_2404, 1) })); (void)o_2405;
(void)b247(idx(o_2405, 0), idx(o_2405, 1), N((0.16f * num(get(H_2308, W[881], &C[1368])))), z_2312); } }
if ((eq(kind_2310, S(W[594])))) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(0.5f), N((1.f * powr(num(s_2313), 0.3f))) }), 2), js_arr(Vs({ N((0.5f + (0.24f * num(s_2313)))), N((0.97f * powr(num(s_2313), 0.3f))) }), 2) }), 2), c_2311); }
if ((eq(kind_2310, S(W[595])))) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.02f)), N((1.34f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.06f)), N((1.3f * num(s_2313))) }), 2) }), 2), c_2311);
(void)js_call(dome_2321, 2, Vs({ N(0.86f), N(1.14f) }));
{ V l_3070 = js_arr(Vs({ N((-0.32f)), N((float)(0)), N(0.32f) }), 3); if (l_3070.t != T_OBJ || l_3070.o->kind != K_ARR) js_bad("for of"); else for (int i_3071 = 0; i_3071 < l_3070.o->n; i_3071++) { V x_2406 = l_3070.o->v[i_3071]; (void)x_2406; { if (((num(idx(get(H_2308, W[832], &C[1369]), 2)) > 0.1f))) { (void)({ auto a_3073 = js_arr(Vs({ js_mcall(H_2308, W[884], M_none, 3, Vs({ x_2406, N((y0_2316 + 0.2f)), N(1.05f) })), js_mcall(H_2308, W[884], M_none, 3, Vs({ N((num(x_2406) * 0.9f)), N(((y0_2316 + 0.86f) - (fabsf(num(x_2406)) * 0.3f))), N(0.45f) })) }), 2); auto a_3074 = N((0.12f * num(get(H_2308, W[881], &C[1370])))); auto a_3075 = b238(c_2311, z_2312, N(0.25f)); auto a_3076 = UNDEF; b245(a_3073, a_3074, a_3075, a_3076); }); } } } } }
if ((eq(kind_2310, S(W[597])))) { (void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 + 0.28f)), N((1.06f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.52f)), N(((1.38f * num(s_2313)) * (0.8f + (0.2f * num(tall_2314))))) }), 2), js_arr(Vs({ N((y0_2316 + 0.7f)), N((1.2f * num(s_2313))) }), 2) }), 3), c_2311);
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(y0_2316), N((1.08f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.3f)), N((1.08f * num(s_2313))) }), 2) }), 2), band_2315);
(void)js_call(badge_2318, 4, Vs({ N((y0_2316 + 0.5f)), N((0.17f * num(s_2313))), N(1.1f), z_2312 }));
if (!(peakBack_2323)) { (void)js_call(peak_2319, 2, Vs({ N((float)(1)), DARK_1655 })); } }
if ((eq(kind_2310, S(W[598])))) { { V l_3077 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3077.t != T_OBJ || l_3077.o->kind != K_ARR) js_bad("for of"); else for (int i_3078 = 0; i_3078 < l_3077.o->n; i_3078++) { V m_2407 = l_3077.o->v[i_3078]; (void)m_2407; { V q_2408 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.34f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(1.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.56f), N((1.35f + (0.75f * num(tall_2314)))), N((-0.1f)) }), 3) }), 3), W[297], M_map, 1, Vs({ js_fn(w364, Vs({ H_2308, m_2407 }), 2) })); (void)q_2408;
(void)b245(q_2408, N(((0.36f * num(s_2313)) * num(get(H_2308, W[881], &C[1371])))), c_2311, UNDEF);
if (((num(idx(get(H_2308, W[832], &C[1372]), 2)) > (float)(0)))) { (void)b245(js_arr(Vs({ idx(q_2408, 1), idx(q_2408, 2) }), 2), N(((0.15f * num(s_2313)) * num(get(H_2308, W[881], &C[1373])))), (((eq(z_2312, DARK_1655)) || (eq(z_2312, PALE_1657))) ? S(W[493]) : z_2312), UNDEF); } } } } }
if ((eq(kind_2310, S(W[599])))) { { int i_2411 = 0; (void)i_2411; for (; ((i_2411 < 12)); i_2411++) { float a_2412 = (((float)(i_2411) / (float)(12)) * TAU_1653); (void)a_2412;
V q_2413 = js_mcall(H_2308, W[883], M_none, 3, Vs({ N((sinf(a_2412) * 0.92f)), N(0.55f), N((cosf(a_2412) * 0.92f)) })); (void)q_2413;
if (((num(idx(q_2413, 2)) < (-0.1f)))) { continue; }
V o_2414 = js_mcall(H_2308, W[882], M_none, 2, Vs({ idx(q_2413, 0), idx(q_2413, 1) })); (void)o_2414;
float k_2415 = (((tru((i_2411 % 2)) ? 0.2f : 0.15f) * num(s_2313)) * num(get(H_2308, W[881], &C[1374]))); (void)k_2415;
V col_2416 = (tru((i_2411 % 2)) ? c_2311 : b238(c_2311, PALE_1657, N(0.55f))); (void)col_2416;
{ int j_2417 = 0; (void)j_2417; for (; ((j_2417 < 5)); j_2417++) { (void)b247(js_add(idx(o_2414, 0), ((cosf(((float)(j_2417) * 1.257f)) * k_2415) * 0.7f)), js_add(idx(o_2414, 1), ((sinf(((float)(j_2417) * 1.257f)) * k_2415) * 0.7f)), N((k_2415 * 0.55f)), col_2416); } }
(void)b247(idx(o_2414, 0), idx(o_2414, 1), N((k_2415 * 0.45f)), ((eq(z_2312, DARK_1655)) ? S(W[491]) : z_2312)); } } }
if ((eq(kind_2310, S(W[600])))) { (void)js_call(dome_2321, 1, Vs({ N(0.8f) }));
(void)js_call(peak_2319, 2, Vs({ N((float)(1)), z_2312 }));
float a_2418 = ((num(({ auto t_3080 = get(B_2307, W[253], &C[1375]); tru(t_3080) ? t_3080 : N((float)(0)); })) * (float)(9)) + (num(({ auto t_3081 = idx(idx(get(B_2307, W[811], &C[1376]), get(I_1643, W[851], &C[1377])), 1); tru(t_3081) ? t_3081 : N((float)(0)); })) * (float)(3))); (void)a_2418;
V t_2419 = js_arr(Vs({ N(((cosf(a_2418) * 0.62f) * num(s_2313))), N((y0_2316 + 1.02f)), N(((sinf(a_2418) * 0.62f) * num(s_2313))) }), 3); (void)t_2419;
V n_2420 = js_mcall(H_2308, W[884], M_none, 3, Vs({ N((float)(0)), N((y0_2316 + 0.8f)), N((float)(0)) })); (void)n_2420;
V k_2421 = js_mcall(H_2308, W[884], M_none, 3, Vs({ N((float)(0)), N((y0_2316 + 1.02f)), N((float)(0)) })); (void)k_2421;
(void)b245(js_arr(Vs({ n_2420, k_2421 }), 2), N((0.07f * num(get(H_2308, W[881], &C[1378])))), DARK_1655, UNDEF);
(void)b245(js_arr(Vs({ js_mcall(H_2308, W[884], M_none, 3, Vs({ N((-num(idx(t_2419, 0)))), idx(t_2419, 1), N((-num(idx(t_2419, 2)))) })), ({ V t_3082 = H_2308; V t_3083 = ({ V t_3084 = js_arr(nullptr, 0); js_push_all(t_3084, t_2419); t_3084; }); js_mcall(t_3082, W[884], M_none, t_3083.o->n, t_3083.o->v); }) }), 2), N((0.15f * num(get(H_2308, W[881], &C[1379])))), z_2312, UNDEF); }
if ((eq(kind_2310, S(W[601])))) { V o_2422 = js_arr(nullptr, 0); (void)o_2422;
{ int i_2423 = 0; (void)i_2423; for (; ((i_2423 < 28)); i_2423++) { float a_2424 = (((float)(i_2423) / (float)(28)) * TAU_1653); (void)a_2424;
(void)js_mcall(o_2422, W[270], M_push, 1, Vs({ js_mcall(H_2308, W[884], M_none, 3, Vs({ N(((sinf(a_2424) * 0.8f) * num(s_2313))), N(((1.45f + (0.06f * sinf((num(({ auto t_3085 = get(B_2307, W[253], &C[1380]); tru(t_3085) ? t_3085 : N((float)(0)); })) * (float)(3))))) + (cosf(a_2424) * 0.16f))), N(((cosf(a_2424) * 0.8f) * num(s_2313))) })) })); } }
(void)b245(o_2422, N((0.13f * num(get(H_2308, W[881], &C[1381])))), c_2311, N((float)(1))); }
if ((eq(kind_2310, S(W[602])))) { float h_2425 = (1.05f * num(tall_2314)); (void)h_2425;
float sw_2426 = (mx((-0.7f), mn(0.7f, (tru(get(B_2307, W[344], &C[1382])) ? ((-num(idx(idx(get(B_2307, W[344], &C[1383]), get(I_1643, W[851], &C[1384])), 0))) * 0.06f) : (float)(0)))) + 0.5f); (void)sw_2426;
V o_2427 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(((-1.08f) * num(s_2313))), N((y0_2316 + 0.1f)) }), 2), js_arr(Vs({ N(((-0.7f) * num(s_2313))), N((y0_2316 + (0.62f * h_2425))) }), 2), js_arr(Vs({ N((sw_2426 * 0.5f)), N((y0_2316 + (h_2425 * 1.1f))) }), 2), js_arr(Vs({ N((sw_2426 * 1.6f)), N((y0_2316 + (h_2425 * 0.72f))) }), 2), js_arr(Vs({ N((0.95f * num(s_2313))), N((y0_2316 + (0.5f * h_2425))) }), 2), js_arr(Vs({ N((1.08f * num(s_2313))), N((y0_2316 + 0.1f)) }), 2) }), 6), W[297], M_map, 1, Vs({ js_fn(w365, Vs({ H_2308 }), 1) })); (void)o_2427;
(void)b246(b270(o_2427, (float)(4)), c_2311, N((0.06f * num(get(H_2308, W[881], &C[1385])))));
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.08f)), N((1.14f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.2f)), N((1.14f * num(s_2313))) }), 2) }), 2), ((eq(z_2312, DARK_1655)) ? PALE_1657 : z_2312));
V p_2428 = js_mcall(H_2308, W[882], M_none, 2, Vs({ N((sw_2426 * 1.7f)), N((y0_2316 + (h_2425 * 0.62f))) })); (void)p_2428;
(void)b247(idx(p_2428, 0), idx(p_2428, 1), N(((0.2f * num(s_2313)) * num(get(H_2308, W[881], &C[1386])))), ((eq(z_2312, DARK_1655)) ? PALE_1657 : z_2312)); }
if ((eq(kind_2310, S(W[603])))) { { V l_3089 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3089.t != T_OBJ || l_3089.o->kind != K_ARR) js_bad("for of"); else for (int i_3090 = 0; i_3090 < l_3089.o->n; i_3090++) { V m_2430 = l_3089.o->v[i_3090]; (void)m_2430; { V q_2431 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.02f), N((y0_2316 + 0.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.5f), N((y0_2316 + 0.35f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.72f), N(((y0_2316 + 0.6f) + (0.45f * num(tall_2314)))), N((float)(0)) }), 3) }), 3), W[297], M_map, 1, Vs({ js_fn(w366, Vs({ H_2308, m_2430, s_2313 }), 3) })); (void)q_2431;
V e_2432 = ({ auto a_3095 = ({ V t_3092 = js_arr(nullptr, 0); js_push_all(t_3092, js_mcall(idx(q_2431, 0), W[302], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3092, N((float)(0))); t_3092; }); auto a_3096 = ({ V t_3093 = js_arr(nullptr, 0); js_push_all(t_3093, js_mcall(idx(q_2431, 1), W[302], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3093, N((float)(0))); t_3093; }); auto a_3097 = ({ V t_3094 = js_arr(nullptr, 0); js_push_all(t_3094, js_mcall(idx(q_2431, 2), W[302], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3094, N((float)(0))); t_3094; }); auto a_3098 = (float)(8); auto a_3099 = 0.6f; b250(a_3095, a_3096, a_3097, a_3098, a_3099); }); (void)e_2432;
{ int i_2434 = 1; (void)i_2434; for (; (((float)(i_2434) < js_len(e_2432))); i_2434++) { (void)b245(js_arr(Vs({ idx(e_2432, (i_2434 - 1)), idx(e_2432, i_2434) }), 2), N(((0.34f * num(get(H_2308, W[881], &C[1387]))) * ((float)(1) - (((float)(i_2434) / js_len(e_2432)) * 0.75f)))), ((eq(z_2312, DARK_1655)) ? PALE_1657 : z_2312), UNDEF); } } } } }
(void)js_call(dome_2321, 2, Vs({ N(0.86f), N(1.12f) }));
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N((y0_2316 - 0.03f)), N((1.13f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.16f)), N((1.13f * num(s_2313))) }), 2) }), 2), b241(c_2311, N(0.3f))); }
if ((eq(kind_2310, S(W[604])))) { (void)js_call(dome_2321, 2, Vs({ N(0.86f), N(1.2f) }));
(void)b261(H_2308, js_fn(w367, nullptr, 0), (1.17f * powr(num(s_2313), 0.5f)), c_2311, UNDEF);
{ V l_3100 = js_arr(Vs({ N((-0.13f)), N(0.13f) }), 2); if (l_3100.t != T_OBJ || l_3100.o->kind != K_ARR) js_bad("for of"); else for (int i_3101 = 0; i_3101 < l_3100.o->n; i_3101++) { V x_2436 = l_3100.o->v[i_3101]; (void)x_2436; { V o_2437 = js_arr(nullptr, 0); (void)o_2437;
{ int i_2438 = 0; (void)i_2438; for (; ((i_2438 <= 10)); i_2438++) { V a_2439 = js_call(mix_1650, 3, Vs({ N(1.05f), N((-0.9f)), N(((float)(i_2438) / (float)(10))) })); (void)a_2439;
V q_2440 = js_mcall(H_2308, W[883], M_none, 3, Vs({ x_2436, N((cosf(num(a_2439)) * 1.22f)), N((sinf(num(a_2439)) * 1.22f)) })); (void)q_2440;
if (((num(idx(q_2440, 2)) > (float)(0)))) { (void)js_mcall(o_2437, W[270], M_push, 1, Vs({ js_mcall(H_2308, W[882], M_none, 2, Vs({ idx(q_2440, 0), idx(q_2440, 1) })) })); } } }
(void)b245(o_2437, N((0.1f * num(get(H_2308, W[881], &C[1388])))), z_2312, UNDEF); } } } }
if ((eq(kind_2310, S(W[596])))) { V q_2441 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.55f)), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N((-0.5f)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N(0.5f) }), 3), js_arr(Vs({ N((float)(0)), N(1.35f), N((float)(0)) }), 3) }), 5), W[297], M_map, 1, Vs({ js_fn(w368, Vs({ H_2308, s_2313, tall_2314 }), 3) })); (void)q_2441;
{ V l_3104 = q_2441; if (l_3104.t != T_OBJ || l_3104.o->kind != K_ARR) js_bad("for of"); else for (int i_3105 = 0; i_3105 < l_3104.o->n; i_3105++) { V t_2445 = l_3104.o->v[i_3105]; (void)t_2445; { V o_2446 = js_mcall(H_2308, W[882], M_none, 2, Vs({ idx(t_2445, 0), idx(t_2445, 1) })); (void)o_2446;
(void)b247(idx(o_2446, 0), idx(o_2446, 1), N(((0.56f * num(s_2313)) * num(get(H_2308, W[881], &C[1389])))), c_2311); } } }
(void)b266(H_2308, js_arr(Vs({ js_arr(Vs({ N(y0_2316), N((1.02f * num(s_2313))) }), 2), js_arr(Vs({ N((y0_2316 + 0.55f)), N((1.05f * num(s_2313))) }), 2) }), 2), b238(c_2311, z_2312, N(0.1f))); }
return UNDEF;
}
static V w344(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b344((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:243 */
static float b370(V *E, float v_2462) {
return (v_2462 * num(get(E[0], W[809], &C[1399])));
}
static V w370(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b370(E, (n > 0 ? num(A[0]) : NAN))); }
/* C, avatar-draw.js:244 */
static V b371(V *E, V v_2463) {
return js_call(add_1644, 3, Vs({ idx(E[0], get(I_1643, W[849], &C[1400])), js_call(sub_1645, 2, Vs({ idx(E[0], get(I_1643, W[850], &C[1401])), idx(E[0], get(I_1643, W[849], &C[1402])) })), v_2463 }));
}
static V w371(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b371(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-draw.js:244 */
static V b372(V *E, V v_2464) {
V k_2465 = js_arr(Vs({ N((float)(0)), N(0.38f), N(0.74f), N((float)(1)) }), 4); (void)k_2465;
V x_2466 = js_call(cl_1651, 3, Vs({ v_2464, N((float)(0)), N((float)(1)) })); (void)x_2466;
int i_2467 = 0; (void)i_2467;
while ((((i_2467 < 2)) && ((num(idx(k_2465, (i_2467 + 1))) < num(x_2466))))) { (void)i_2467++; }
float t_2468 = ((num(x_2466) - num(idx(k_2465, i_2467))) / (num(idx(k_2465, (i_2467 + 1))) - num(idx(k_2465, i_2467)))); (void)t_2468;
return js_call(mix_1650, 3, Vs({ idx(E[0], i_2467), idx(E[0], (i_2467 + 1)), N(((t_2468 * t_2468) * ((float)(3) - ((float)(2) * t_2468)))) }));
return UNDEF;
}
static V w372(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b372(E, (n > 0 ? A[0] : UNDEF))); }
/* turn, avatar-draw.js:245 */
static V b373(V *E, float v_2469) {
return js_call(unit_1647, 2, Vs({ js_call(add_1644, 3, Vs({ js_arr(Vs({ N((num(idx(E[0], 0)) * v_2469)), N((num(idx(E[0], 1)) * v_2469)), N((num(idx(E[0], 2)) * v_2469)) }), 3), E[1], N(((float)(1) - v_2469)) })), E[0] }));
}
static V w373(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b373(E, (n > 0 ? num(A[0]) : NAN))); }
/* skin, avatar-draw.js:246 */
static V b374(V *E, V v_2470, V a_2471, V more_2472) {
if (more_2472.t == T_UNDEF) more_2472 = N((float)(0)); V R_2473 = js_call(E[0], 1, Vs({ js_call(cl_1651, 1, Vs({ v_2470 })) })); (void)R_2473;
V w_2474 = js_add(js_call(E[1], 1, Vs({ v_2470 })), more_2472); (void)w_2474;
float x_2475 = (sinf(num(a_2471)) * num(w_2474)); (void)x_2475;
float z_2476 = ((cosf(num(a_2471)) * num(w_2474)) * num(E[2])); (void)z_2476;
V c_2477 = js_call(E[3], 1, Vs({ v_2470 })); (void)c_2477;
return js_arr(Vs({ js_add(js_add(idx(c_2477, 0), (num(idx(R_2473, 0)) * x_2475)), (((num(idx(R_2473, 1)) * num(idx(E[4], 2))) - (num(idx(R_2473, 2)) * num(idx(E[4], 1)))) * z_2476)), js_add(js_add(idx(c_2477, 1), (num(idx(R_2473, 1)) * x_2475)), (((num(idx(R_2473, 2)) * num(idx(E[4], 0))) - (num(idx(R_2473, 0)) * num(idx(E[4], 2)))) * z_2476)), js_add(js_add(idx(c_2477, 2), (num(idx(R_2473, 2)) * x_2475)), (((num(idx(R_2473, 0)) * num(idx(E[4], 1))) - (num(idx(R_2473, 1)) * num(idx(E[4], 0)))) * z_2476)) }), 3);
return UNDEF;
}
static V w374(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b374(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ring, avatar-draw.js:247 */
static V b375(V *E, V v_2478, float n_2479, V more_2480) {
V R_2481 = js_call(E[0], 1, Vs({ js_call(cl_1651, 1, Vs({ v_2478 })) })); (void)R_2481;
V w_2482 = js_add(js_call(E[1], 1, Vs({ v_2478 })), more_2480); (void)w_2482;
V c_2483 = js_call(E[2], 1, Vs({ v_2478 })); (void)c_2483;
float Zx_2484 = ((num(idx(R_2481, 1)) * num(idx(E[3], 2))) - (num(idx(R_2481, 2)) * num(idx(E[3], 1)))); (void)Zx_2484;
float Zy_2485 = ((num(idx(R_2481, 2)) * num(idx(E[3], 0))) - (num(idx(R_2481, 0)) * num(idx(E[3], 2)))); (void)Zy_2485;
float Zz_2486 = ((num(idx(R_2481, 0)) * num(idx(E[3], 1))) - (num(idx(R_2481, 1)) * num(idx(E[3], 0)))); (void)Zz_2486;
V l_2487 = js_arr(nullptr, 0); (void)l_2487;
{ int k_2488 = 0; (void)k_2488; for (; (((float)(k_2488) < n_2479)); k_2488++) { float a_2489 = (((float)(k_2488) / n_2479) * TAU_1653); (void)a_2489;
float x_2490 = (sinf(a_2489) * num(w_2482)); (void)x_2490;
float z_2491 = ((cosf(a_2489) * num(w_2482)) * num(E[4])); (void)z_2491;
(void)js_mcall(l_2487, W[270], M_push, 1, Vs({ js_arr(Vs({ js_add(ox_1667, (num(js_add(js_add(idx(c_2483, 0), (num(idx(R_2481, 0)) * x_2490)), (Zx_2484 * z_2491))) * num(S_1666))), N((num(oy_1668) - ((num(js_add(js_add(idx(c_2483, 1), (num(idx(R_2481, 1)) * x_2490)), (Zy_2485 * z_2491))) - (num(js_add(js_add(idx(c_2483, 2), (num(idx(R_2481, 2)) * x_2490)), (Zz_2486 * z_2491))) * 0.16f)) * num(S_1666)))) }), 2) })); } }
return l_2487;
return UNDEF;
}
static V w375(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b375(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* torsoOf, avatar-draw.js:242 */
static V b369(V B_2447) {
V F_2448 = js_mcall(B_2447, W[848], M_none, 0, nullptr); (void)F_2448;
V D_2449 = get(B_2447, W[815], &C[1390]); (void)D_2449;
V q_2450 = get(B_2447, W[811], &C[1391]); (void)q_2450;
V r_2451 = get(get(F_2448, W[606], &C[1392]), W[87], &C[1393]); (void)r_2451;
V f_2452 = get(get(F_2448, W[606], &C[1394]), W[832], &C[1395]); (void)f_2452;
V u_2453 = get(get(F_2448, W[606], &C[1396]), W[830], &C[1397]); (void)u_2453;
V H_2454 = js_mcall(get(D_2449, W[193], &C[1398]), W[297], M_map, 1, Vs({ js_fn(w370, Vs({ D_2449 }), 1) })); (void)H_2454;
float deep_2455 = 0.62f; (void)deep_2455;
V C_2456 = js_fn(w371, Vs({ q_2450 }), 1); (void)C_2456;
V half_2457 = js_fn(w372, Vs({ H_2454 }), 1); (void)half_2457;
V hr_2458 = get(get(F_2448, W[807], &C[1403]), W[87], &C[1404]); (void)hr_2458;
V turn_2459 = js_fn(w373, Vs({ r_2451, hr_2458 }), 2); (void)turn_2459;
V skin_2460 = js_fn(w374, Vs({ turn_2459, half_2457, val(deep_2455), C_2456, u_2453 }), 5); (void)skin_2460;
V ring_2461 = js_fn(w375, Vs({ turn_2459, half_2457, C_2456, u_2453, val(deep_2455) }), 5); (void)ring_2461;
return js_objlit(KT[284], Vs({ F_2448, D_2449, C_2456, half_2457, skin_2460, ring_2461, f_2452, B((num(idx(f_2452, 2)) > 0.06f)), N(fabsf(num(idx(f_2452, 0)))) }), 9);
return UNDEF;
}
static V w369(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b369((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:251 */
static float b378(V a_2496, V b_2497) {
return ({ auto t_3107 = (num(idx(a_2496, 0)) - num(idx(b_2497, 0))); tru(t_3107) ? t_3107 : (num(idx(a_2496, 1)) - num(idx(b_2497, 1))); });
}
static V w378(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b378((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* c, avatar-draw.js:251 */
static float b379(V o_2498, V a_2499, V b_2500) {
return (((num(idx(a_2499, 0)) - num(idx(o_2498, 0))) * (num(idx(b_2500, 1)) - num(idx(o_2498, 1)))) - ((num(idx(a_2499, 1)) - num(idx(o_2498, 1))) * (num(idx(b_2500, 0)) - num(idx(o_2498, 0)))));
}
static V w379(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b379((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hull, avatar-draw.js:251 */
static V b377(V p_2493) {
p_2493 = js_mcall(js_mcall(p_2493, W[302], M_slice, 0, nullptr), W[931], M_sort, 1, Vs({ js_fn(w378, nullptr, 0) }));
V c_2494 = js_fn(w379, nullptr, 0); (void)c_2494;
V h_2495 = js_arr(nullptr, 0); (void)h_2495;
{ V l_3108 = js_arr(Vs({ p_2493, js_mcall(js_mcall(p_2493, W[302], M_slice, 0, nullptr), W[299], M_reverse, 0, nullptr) }), 2); if (l_3108.t != T_OBJ || l_3108.o->kind != K_ARR) js_bad("for of"); else for (int i_3109 = 0; i_3109 < l_3108.o->n; i_3109++) { V l_2501 = l_3108.o->v[i_3109]; (void)l_2501; { float s_2502 = js_len(h_2495); (void)s_2502;
{ V l_3111 = l_2501; if (l_3111.t != T_OBJ || l_3111.o->kind != K_ARR) js_bad("for of"); else for (int i_3112 = 0; i_3112 < l_3111.o->n; i_3112++) { V q_2503 = l_3111.o->v[i_3112]; (void)q_2503; { while ((((js_len(h_2495) > (s_2502 + (float)(1)))) && ((num(js_call(c_2494, 3, Vs({ idx(h_2495, (js_len(h_2495) - (float)(2))), idx(h_2495, (js_len(h_2495) - (float)(1))), q_2503 }))) <= (float)(0))))) { (void)js_mcall(h_2495, W[934], M_pop, 0, nullptr); }
(void)js_mcall(h_2495, W[270], M_push, 1, Vs({ q_2503 })); } } }
(void)js_mcall(h_2495, W[934], M_pop, 0, nullptr); } } }
return h_2495;
return UNDEF;
}
static V w377(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b377((n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:253 */
static V b381(V *E, V v_2515) {
return js_mcall(E[0], W[143], M_none, 3, Vs({ v_2515, N((float)(12)), N((num(E[1]) - (num(E[2]) / (float)(2)))) }));
}
static V w381(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b381(E, (n > 0 ? A[0] : UNDEF))); }
/* trunk, avatar-draw.js:252 */
static V b380(V T_2504, V v0_2505, V v1_2506, float more_2507, V c_2508, float round_2509) {
V a_2510 = b244(js_mcall(T_2504, W[933], M_none, 1, Vs({ v0_2505 }))); (void)a_2510;
V b_2511 = b244(js_mcall(T_2504, W[933], M_none, 1, Vs({ v1_2506 }))); (void)b_2511;
float d_2512 = hyp((num(idx(b_2511, 0)) - num(idx(a_2510, 0))), (num(idx(b_2511, 1)) - num(idx(a_2510, 1)))); (void)d_2512;
V rim_2513 = js_fn(w381, Vs({ T_2504, val(more_2507), val(round_2509) }), 3); (void)rim_2513;
if (((d_2512 > (((0.55f * fabsf((num(v1_2506) - num(v0_2505)))) * num(get(get(T_2504, W[815], &C[1405]), W[804], &C[1406]))) * num(S_1666))))) { V n_2516 = js_arr(Vs({ N(((-(num(idx(b_2511, 1)) - num(idx(a_2510, 1)))) / d_2512)), N(((num(idx(b_2511, 0)) - num(idx(a_2510, 0))) / d_2512)) }), 2); (void)n_2516;
V l_2517 = js_arr(nullptr, 0); (void)l_2517;
V r_2518 = js_arr(nullptr, 0); (void)r_2518;
float M_2519 = mx((float)(2), rnd(((num(v1_2506) - num(v0_2505)) * (float)(12)))); (void)M_2519;
{ int i_2520 = 0; (void)i_2520; for (; (((float)(i_2520) <= M_2519)); i_2520++) { V p_2521 = js_call(rim_2513, 1, Vs({ js_call(mix_1650, 3, Vs({ v0_2505, v1_2506, N(((float)(i_2520) / M_2519)) })) })); (void)p_2521;
V lo_2522 = idx(p_2521, 0); (void)lo_2522;
V hi_2523 = idx(p_2521, 0); (void)hi_2523;
float least_2524 = 1000000000.f; (void)least_2524;
float most_2525 = (-1000000000.f); (void)most_2525;
{ V l_3114 = p_2521; if (l_3114.t != T_OBJ || l_3114.o->kind != K_ARR) js_bad("for of"); else for (int i_3115 = 0; i_3115 < l_3114.o->n; i_3115++) { V q_2526 = l_3114.o->v[i_3115]; (void)q_2526; { float k_2527 = ((num(idx(q_2526, 0)) * num(idx(n_2516, 0))) + (num(idx(q_2526, 1)) * num(idx(n_2516, 1)))); (void)k_2527;
if (((k_2527 < least_2524))) { least_2524 = k_2527;
lo_2522 = q_2526; }
if (((k_2527 > most_2525))) { most_2525 = k_2527;
hi_2523 = q_2526; } } } }
(void)js_mcall(l_2517, W[270], M_push, 1, Vs({ lo_2522 }));
(void)js_mcall(r_2518, W[270], M_push, 1, Vs({ hi_2523 })); } }
(void)b246(js_mcall(l_2517, W[298], M_concat, 1, Vs({ js_mcall(r_2518, W[299], M_reverse, 0, nullptr) })), c_2508, N((round_2509 * num(S_1666))));
(void)b246(b377(js_call(rim_2513, 1, Vs({ v0_2505 }))), c_2508, N((round_2509 * num(S_1666))));
(void)b246(b377(js_call(rim_2513, 1, Vs({ v1_2506 }))), c_2508, N((round_2509 * num(S_1666))));
return UNDEF; }
V p_2514 = js_arr(nullptr, 0); (void)p_2514;
{ int i_2528 = 0; (void)i_2528; for (; ((i_2528 <= 6)); i_2528++) { (void)js_mcall(p_2514, W[270], M_push, 1, Vs({ js_mcall(T_2504, W[143], M_none, 3, Vs({ js_call(mix_1650, 3, Vs({ v0_2505, v1_2506, N(((float)(i_2528) / (float)(6))) })), N((float)(8)), N((more_2507 - (round_2509 / (float)(2)))) })) })); } }
{ int i_2529 = 0; (void)i_2529; for (; ((i_2529 < 6)); i_2529++) { (void)b246(b377(js_mcall(idx(p_2514, i_2529), W[298], M_concat, 1, Vs({ idx(p_2514, (i_2529 + 1)) }))), c_2508, N((round_2509 * num(S_1666)))); } }
return UNDEF;
}
static V w380(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b380((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : 0.16f))); }
/* dim, avatar-draw.js:267 */
static V b383(V *E, V c_2540) {
return (tru(E[0]) ? b241(c_2540, N(0.12f)) : c_2540);
}
static V w383(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b383(E, (n > 0 ? A[0] : UNDEF))); }
/* dim, avatar-draw.js:277 */
static V b388(V *E, V c_2587) {
return (tru(E[0]) ? b241(c_2587, N(0.12f)) : c_2587);
}
static V w388(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b388(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:18 */
static V b254(V *E, V v_1811, V j_1812) {
return js_call(mix_1650, 3, Vs({ v_1811, idx(idx(E[0], (num(E[1]) + (float)(1))), j_1812), N(num(E[2])) }));
}
static V w254(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b254(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-draw.js:18 */
static V b253(V *E, float t_1808) {
float i_1809 = mn((num(E[0]) - (float)(1)), floorf((t_1808 * num(E[0])))); (void)i_1809;
float k_1810 = ((t_1808 * num(E[0])) - i_1809); (void)k_1810;
(void)js_mcall(E[1], W[270], M_push, 1, Vs({ js_mcall(idx(E[2], i_1809), W[297], M_map, 1, Vs({ js_fn(w254, Vs({ E[2], val(i_1809), val(k_1810) }), 3) })) }));
return UNDEF;
}
static V w253(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b253(E, (n > 0 ? num(A[0]) : NAN))); }
/* some, avatar-draw.js:18 */
static V b252(V p_1802, V a_1803, V b_1804) {
float n_1805 = (js_len(p_1802) - (float)(1)); (void)n_1805;
V o_1806 = js_arr(nullptr, 0); (void)o_1806;
V put_1807 = js_fn(w253, Vs({ val(n_1805), o_1806, p_1802 }), 3); (void)put_1807;
(void)js_call(put_1807, 1, Vs({ a_1803 }));
{ int i_1813 = 0; (void)i_1813; for (; (((float)(i_1813) <= n_1805)); i_1813++) { if ((((((float)(i_1813) / n_1805) > num(a_1803))) && ((((float)(i_1813) / n_1805) < num(b_1804))))) { (void)js_mcall(o_1806, W[270], M_push, 1, Vs({ idx(p_1802, i_1813) })); } } }
(void)js_call(put_1807, 1, Vs({ b_1804 }));
return o_1806;
return UNDEF;
}
static V w252(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b252((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sh, avatar-draw.js:280 */
static V b389(V p_2592) {
return b244(js_call(add_1644, 3, Vs({ p_2592, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3), N(0.1f) })));
}
static V w389(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b389((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:277 */
static V b387(V *E, V b_2575) {
V k_2576 = idx(SHOE_1721, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2575, W[814], &C[1433]), S(W[386]) }))); (void)k_2576;
V s_2577 = js_call(mix_1650, 3, Vs({ N(0.8f), N(1.45f), get(get(get(b_2575, W[814], &C[1434]), W[386], &C[1435]), W[26], &C[1436]) })); (void)s_2577;
V dim_2578 = js_fn(w388, Vs({ E[0] }), 1); (void)dim_2578;
V c_2579 = js_call(dim_2578, 1, Vs({ js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2575, W[814], &C[1437]), S(W[386]) })) })); (void)c_2579;
V low_2580 = js_call(add_1644, 3, Vs({ E[1], E[2], N(0.02f) })); (void)low_2580;
float len_2581 = (((tru(get(k_2576, W[40], &C[1438])) ? 1.35f : 0.62f) * num(s_2577)) * (tru(get(k_2576, W[38], &C[1439])) ? 1.08f : (float)(1))); (void)len_2581;
float w_2582 = (((tru(get(k_2576, W[935], &C[1440])) ? 0.4f : (tru(get(k_2576, W[38], &C[1441])) ? 0.38f : (tru(get(k_2576, W[905], &C[1442])) ? 0.58f : 0.5f))) * num(js_call(mix_1650, 3, Vs({ N(0.9f), N(1.25f), get(get(get(b_2575, W[814], &C[1443]), W[386], &C[1444]), W[26], &C[1445]) })))) * num(S_1666)); (void)w_2582;
float lift_2583 = (tru(get(k_2576, W[936], &C[1446])) ? 0.16f : (float)(0)); (void)lift_2583;
V heel_2584 = js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N((-0.1f)) })), E[2], N((-lift_2583)) })); (void)heel_2584;
V toe_2585 = js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N(len_2581) })); (void)toe_2585;
if (tru(E[4])) { if (((num(get(k_2576, W[937], &C[1447])) > 0.5f))) { V p_2588 = js_mcall(b252(b250(idx(E[5], js_add(get(I_1643, W[858], &C[1448]), E[6])), idx(E[5], js_add(get(I_1643, W[860], &C[1449]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2576, W[937], &C[1450])) * 0.5f))), N((float)(1))), W[297], M_map, 1, Vs({ at_1669 })); (void)p_2588;
set(g_1665, W[262], S(W[281]), &C[1451]);
(void)b245(p_2588, N(((0.6f * num(get(E[7], W[810], &C[1452]))) * num(S_1666))), c_2579, UNDEF);
set(g_1665, W[262], S(W[260]), &C[1453]);
(void)({ auto a_3121 = js_mcall(p_2588, W[302], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3122 = N((0.2f * num(S_1666))); auto a_3123 = js_call(dim_2578, 1, Vs({ b241(js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2575, W[814], &C[1454]), S(W[386]) })), N(0.22f)) })); auto a_3124 = UNDEF; b245(a_3121, a_3122, a_3123, a_3124); }); }
return UNDEF; }
if (tru(get(k_2576, W[938], &C[1455]))) { { V l_3125 = js_arr(Vs({ N((-0.12f)), N((len_2581 - 0.02f)) }), 2); if (l_3125.t != T_OBJ || l_3125.o->kind != K_ARR) js_bad("for of"); else for (int i_3126 = 0; i_3126 < l_3125.o->n; i_3126++) { V t_2589 = l_3125.o->v[i_3126]; (void)t_2589; { V p_2590 = b244(js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], t_2589 })), E[2], N(0.3f) }))); (void)p_2590;
(void)b247(idx(p_2590, 0), idx(p_2590, 1), N((0.13f * num(S_1666))), js_call(dim_2578, 1, Vs({ DARK_1655 }))); } } } }
if (tru(get(k_2576, W[936], &C[1456]))) { (void)b245(js_arr(Vs({ b244(js_call(add_1644, 3, Vs({ heel_2584, E[3].o->v[0], N((-0.02f)) }))), b244(js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ heel_2584, E[3].o->v[0], N((-0.04f)) })), E[2], N(0.34f) }))) }), 2), N((0.1f * num(S_1666))), c_2579, UNDEF); }
if (tru(get(k_2576, W[939], &C[1457]))) { V sh_2591 = js_fn(w389, nullptr, 0); (void)sh_2591;
(void)({ auto a_3128 = js_arr(Vs({ js_call(sh_2591, 1, Vs({ heel_2584 })), js_call(sh_2591, 1, Vs({ toe_2585 })) }), 2); auto a_3129 = N(w_2582); auto a_3130 = js_call(dim_2578, 1, Vs({ (tru(get(k_2576, W[940], &C[1458])) ? S(W[486]) : PALE_1657) })); auto a_3131 = UNDEF; b245(a_3128, a_3129, a_3130, a_3131); }); }
if ((tru(get(k_2576, W[937], &C[1459])) && ((num(get(k_2576, W[937], &C[1460])) < 0.5f)))) { (void)b245(js_mcall(b252(b250(idx(E[5], js_add(get(I_1643, W[858], &C[1461]), E[6])), idx(E[5], js_add(get(I_1643, W[860], &C[1462]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2576, W[937], &C[1463])) * 0.5f))), N((float)(1))), W[297], M_map, 1, Vs({ at_1669 })), N(((0.56f * num(get(E[7], W[810], &C[1464]))) * num(S_1666))), c_2579, UNDEF); }
V body_2586 = (tru(get(k_2576, W[935], &C[1465])) ? js_call(dim_2578, 1, Vs({ E[8] })) : c_2579); (void)body_2586;
(void)b245(js_arr(Vs({ b244(heel_2584), b244(js_call(add_1644, 3, Vs({ heel_2584, E[3].o->v[0], N((len_2581 * 0.5f)) }))), b244(toe_2585) }), 3), N(w_2582), body_2586, UNDEF);
if ((tru(get(k_2576, W[38], &C[1466])) && !tru(get(k_2576, W[935], &C[1467])))) { (void)b245(js_arr(Vs({ b244(js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N((len_2581 * 0.7f)) }))), b244(js_call(add_1644, 3, Vs({ toe_2585, E[3].o->v[0], N(0.1f) }))) }), 2), N((w_2582 * 0.62f)), body_2586, UNDEF); }
if (tru(get(k_2576, W[941], &C[1468]))) { V p_2593 = js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N((len_2581 * 0.55f)) })); (void)p_2593;
(void)b245(js_arr(Vs({ b244(js_call(add_1644, 3, Vs({ p_2593, E[2], N((-0.2f)) }))), b244(js_call(add_1644, 3, Vs({ p_2593, E[2], N(0.1f) }))) }), 2), N((0.13f * num(S_1666))), c_2579, UNDEF);
(void)b245(js_arr(Vs({ b244(js_call(add_1644, 3, Vs({ heel_2584, E[2], N((-0.2f)) }))), b244(js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N(0.12f) }))) }), 2), N((0.12f * num(S_1666))), c_2579, UNDEF); }
if (tru(get(k_2576, W[942], &C[1469]))) { { V l_3132 = js_arr(Vs({ N(0.3f), N(0.55f) }), 2); if (l_3132.t != T_OBJ || l_3132.o->kind != K_ARR) js_bad("for of"); else for (int i_3133 = 0; i_3133 < l_3132.o->n; i_3133++) { V t_2594 = l_3132.o->v[i_3133]; (void)t_2594; { V p_2595 = js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N((len_2581 * num(t_2594))) })), E[2], N((((-w_2582) / num(S_1666)) * 0.3f)) })); (void)p_2595;
V e_2596 = js_call(add_1644, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(E[9], W[87], &C[1470]), N(0.1f) })); (void)e_2596;
(void)({ auto a_3135 = js_arr(Vs({ b244(js_call(sub_1645, 2, Vs({ p_2595, e_2596 }))), b244(js_call(add_1644, 2, Vs({ p_2595, e_2596 }))) }), 2); auto a_3136 = N((0.06f * num(S_1666))); auto a_3137 = js_call(dim_2578, 1, Vs({ b243(get(b_2575, W[814], &C[1471]), S(W[386]), js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2575, W[814], &C[1472]), S(W[386]) }))) })); auto a_3138 = UNDEF; b245(a_3135, a_3136, a_3137, a_3138); }); } } } }
if (tru(get(k_2576, W[40], &C[1473]))) { V p_2597 = b244(toe_2585); (void)p_2597;
(void)b247(idx(p_2597, 0), idx(p_2597, 1), N((w_2582 * 0.85f)), c_2579); }
if (tru(get(k_2576, W[943], &C[1474]))) { { V l_3139 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3139.t != T_OBJ || l_3139.o->kind != K_ARR) js_bad("for of"); else for (int i_3140 = 0; i_3140 < l_3139.o->n; i_3140++) { V t_2599 = l_3139.o->v[i_3140]; (void)t_2599; { V p_2600 = js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N((len_2581 * 0.55f)) })), get(E[9], W[87], &C[1475]), N((num(t_2599) * 0.1f)) })); (void)p_2600;
(void)b245(js_arr(Vs({ b244(p_2600), b244(js_call(add_1644, 3, Vs({ js_call(add_1644, 2, Vs({ p_2600, js_arr(Vs({ N((float)(0)), N(0.38f), N((float)(0)) }), 3) })), get(E[9], W[87], &C[1476]), N((num(t_2599) * 0.06f)) }))) }), 2), N((0.13f * num(S_1666))), c_2579, UNDEF); } } }
V n_2598 = b244(js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N((len_2581 * 1.25f)) }))); (void)n_2598;
(void)b247(idx(n_2598, 0), idx(n_2598, 1), N((0.06f * num(S_1666))), js_call(dim_2578, 1, Vs({ b243(get(b_2575, W[814], &C[1477]), S(W[386]), js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2575, W[814], &C[1478]), S(W[386]) }))) }))); }
if (tru(get(k_2576, W[944], &C[1479]))) { V p_2601 = b244(js_call(add_1644, 3, Vs({ low_2580, E[3].o->v[0], N(0.06f) }))); (void)p_2601;
(void)b247(idx(p_2601, 0), N((num(idx(p_2601, 1)) - (0.06f * num(S_1666)))), N((0.27f * num(S_1666))), js_call(dim_2578, 1, Vs({ PALE_1657 }))); }
return UNDEF;
}
static V w387(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b387(E, (n > 0 ? A[0] : UNDEF))); }
/* shoe, avatar-draw.js:275 */
static V b386(V B_2560, V m_2561, V L_2562, V far_2563, V over_2564) {
V q_2565 = get(B_2560, W[811], &C[1418]); (void)q_2565;
V D_2566 = get(B_2560, W[815], &C[1419]); (void)D_2566;
V F_2567 = get(js_mcall(B_2560, W[848], M_none, 0, nullptr), W[807], &C[1420]); (void)F_2567;
V a_2568 = idx(q_2565, js_add(get(I_1643, W[862], &C[1421]), m_2561)); (void)a_2568;
V sh_2569 = js_call(unit_1647, 1, Vs({ js_call(sub_1645, 2, Vs({ a_2568, idx(q_2565, js_add(get(I_1643, W[860], &C[1422]), m_2561)) })) })); (void)sh_2569;
int o_2570 = (tru(m_2561) ? 1 : (-1)); (void)o_2570;
Obj *v_2571 = box(js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2567, W[832], &C[1423]), N((float)(1)) })), get(F_2567, W[87], &C[1424]), N(((float)(o_2570) * 0.62f)) })));
bset(v_2571, js_call(add_1644, 3, Vs({ v_2571->v[0], get(F_2567, W[830], &C[1425]), N(0.38f) })));
bset(v_2571, js_call(add_1644, 3, Vs({ v_2571->v[0], sh_2569, N((-num(js_call(dot_1646, 2, Vs({ v_2571->v[0], sh_2569 }))))) })));
float flat_2572 = (num(js_call(cl_1651, 1, Vs({ N(((float)(1) - ((num(idx(a_2568, 1)) - num(get(D_2566, W[808], &C[1426]))) / 0.5f))) }))) * num(js_call(cl_1651, 1, Vs({ N(((num(idx(get(F_2567, W[830], &C[1427]), 1)) - 0.3f) * (float)(2))) })))); (void)flat_2572;
bset(v_2571, js_call(unit_1647, 2, Vs({ v_2571->v[0], js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
bset(v_2571, js_call(unit_1647, 2, Vs({ js_arr(Vs({ idx(v_2571->v[0], 0), N((num(idx(v_2571->v[0], 1)) * ((float)(1) - flat_2572))), idx(v_2571->v[0], 2) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
V dn_2573 = js_call(unit_1647, 2, Vs({ js_call(add_1644, 3, Vs({ sh_2569, v_2571->v[0], N((-num(js_call(dot_1646, 2, Vs({ sh_2569, v_2571->v[0] }))))) })), js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3) })); (void)dn_2573;
V skin_2574 = idx(get(get(P_1641, W[675], &C[1428]), W[496], &C[1429]), get(get(get(B_2560, W[814], &C[1430]), W[358], &C[1431]), W[357], &C[1432])); (void)skin_2574;
(void)js_call(L_2562, 2, Vs({ S(W[386]), js_fn(w387, Vs({ far_2563, a_2568, dn_2573, O(v_2571), over_2564, q_2565, m_2561, D_2566, skin_2574, F_2567 }), 10) }));
return UNDEF;
}
static V w386(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b386((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:271 */
static V b385(V *E, V v_2556) {
return js_arr(Vs({ js_add(idx(v_2556, 0), num(E[0])), idx(v_2556, 1) }), 2);
}
static V w385(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b385(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:269 */
static V b384(V *E, V b_2541) {
V kind_2542 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2541, W[814], &C[1480]), S(W[383]) })); (void)kind_2542;
V t_3142 = idx(PANTS_1722, kind_2542); V l_2543 = idx(t_3142, 0); (void)l_2543; V fat_2544 = idx(t_3142, 1); (void)fat_2544; V more_2545 = idx(t_3142, 2); (void)more_2545;
V c_2546 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2541, W[814], &C[1481]), S(W[383]) })); (void)c_2546;
V A_2547 = get(get(b_2541, W[814], &C[1482]), W[383], &C[1483]); (void)A_2547;
if (!tru(l_2543)) { return UNDEF; }
V e_2548 = js_call(cl_1651, 3, Vs({ N((num(l_2543) * num(((eq(kind_2542, S(W[436]))) ? js_call(mix_1650, 3, Vs({ N(0.5f), N(1.7f), get(A_2547, W[29], &C[1484]) })) : js_call(mix_1650, 3, Vs({ N(0.7f), N((float)(1)), N(mn((float)(1), (num(get(A_2547, W[29], &C[1485])) * (float)(2)))) })))))), N(0.1f), N((float)(1)) })); (void)e_2548;
float W_2549 = (num(E[0]) + (((num(fat_2544) * num(js_call(mix_1650, 3, Vs({ N(0.3f), N(1.9f), get(A_2547, W[26], &C[1486]) })))) + 0.05f) * num(S_1666))); (void)W_2549;
V t_2550 = js_mcall(b252(E[1], N((float)(0)), e_2548), W[297], M_map, 1, Vs({ at_1669 })); (void)t_2550;
set(g_1665, W[262], S(W[281]), &C[1487]);
(void)b245(t_2550, N(W_2549), js_call(E[2], 1, Vs({ c_2546 })), UNDEF);
set(g_1665, W[262], S(W[260]), &C[1488]);
(void)b247(idx(idx(t_2550, 0), 0), idx(idx(t_2550, 0), 1), N((W_2549 / (float)(2))), js_call(E[2], 1, Vs({ c_2546 })));
if ((eq(more_2545, S(W[945])))) { V k_2551 = js_mcall(b252(E[1], N((num(e_2548) * 0.55f)), e_2548), W[297], M_map, 1, Vs({ at_1669 })); (void)k_2551;
{ int i_2552 = 1; (void)i_2552; for (; (((float)(i_2552) < js_len(k_2551))); i_2552++) { set(g_1665, W[262], ((((float)(i_2552) == (js_len(k_2551) - (float)(1)))) ? S(W[281]) : S(W[260])), &C[1489]);
(void)b245(js_arr(Vs({ idx(k_2551, (i_2552 - 1)), idx(k_2551, i_2552) }), 2), N((W_2549 * ((float)(1) + (0.75f * powr(((float)(i_2552) / (js_len(k_2551) - (float)(1))), 1.5f))))), js_call(E[2], 1, Vs({ c_2546 })), UNDEF); } }
set(g_1665, W[262], S(W[260]), &C[1490]); }
if ((eq(more_2545, S(W[946])))) { set(g_1665, W[262], S(W[281]), &C[1491]);
(void)({ auto a_3143 = js_mcall(b252(E[1], N((num(e_2548) - 0.06f)), e_2548), W[297], M_map, 1, Vs({ at_1669 })); auto a_3144 = N((W_2549 * 0.9f)); auto a_3145 = js_call(E[2], 1, Vs({ b241(c_2546, N(0.28f)) })); auto a_3146 = UNDEF; b245(a_3143, a_3144, a_3145, a_3146); });
set(g_1665, W[262], S(W[260]), &C[1492]); }
if ((eq(more_2545, S(W[947])))) { V s_2553 = get(js_mcall(E[3], W[848], M_none, 0, nullptr), W[807], &C[1493]); (void)s_2553;
int o_2554 = (tru(E[4]) ? 1 : (-1)); (void)o_2554;
float k_2555 = (((fabsf(num(idx(get(s_2553, W[87], &C[1494]), 2))) < 0.75f)) ? (((float)((o_2554 * (((num(idx(get(s_2553, W[87], &C[1495]), 0)) > (float)(0))) ? 1 : (-1)))) * W_2549) * 0.33f) : (float)(0)); (void)k_2555;
(void)({ auto a_3147 = js_mcall(js_mcall(b252(E[1], N(0.06f), e_2548), W[297], M_map, 1, Vs({ at_1669 })), W[297], M_map, 1, Vs({ js_fn(w385, Vs({ val(k_2555) }), 1) })); auto a_3148 = N((0.09f * num(S_1666))); auto a_3149 = js_call(E[2], 1, Vs({ b243(get(b_2541, W[814], &C[1496]), S(W[383]), c_2546) })); auto a_3150 = UNDEF; b245(a_3147, a_3148, a_3149, a_3150); }); }
if ((eq(more_2545, S(W[948])))) { V k_2557 = js_mcall(b252(E[1], N(0.34f), N(0.5f)), W[297], M_map, 1, Vs({ at_1669 })); (void)k_2557;
set(g_1665, W[262], S(W[281]), &C[1497]);
(void)b245(k_2557, N((W_2549 * 1.16f)), js_call(E[2], 1, Vs({ b241(c_2546, N(0.16f)) })), UNDEF);
(void)({ auto a_3152 = js_mcall(k_2557, W[302], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3153 = N((W_2549 * 1.18f)); auto a_3154 = js_call(E[2], 1, Vs({ ({ auto t_3151 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ get(b_2541, W[814], &C[1498]), S(W[383]) })); tru(t_3151) ? t_3151 : b241(c_2546, N(0.32f)); }) })); auto a_3155 = UNDEF; b245(a_3152, a_3153, a_3154, a_3155); });
set(g_1665, W[262], S(W[260]), &C[1499]); }
if ((eq(more_2545, S(W[949])))) { set(g_1665, W[262], S(W[281]), &C[1500]);
{ V l_3156 = js_arr(Vs({ N(0.47f), N(0.53f), N(0.3f) }), 3); if (l_3156.t != T_OBJ || l_3156.o->kind != K_ARR) js_bad("for of"); else for (int i_3157 = 0; i_3157 < l_3156.o->n; i_3157++) { V v_2558 = l_3156.o->v[i_3157]; (void)v_2558; { (void)({ auto a_3159 = js_mcall(b252(E[1], v_2558, js_add(v_2558, 0.03f)), W[297], M_map, 1, Vs({ at_1669 })); auto a_3160 = N((W_2549 * 0.72f)); auto a_3161 = js_call(E[2], 1, Vs({ E[5] })); auto a_3162 = UNDEF; b245(a_3159, a_3160, a_3161, a_3162); }); } } }
set(g_1665, W[262], S(W[260]), &C[1501]); }
if ((eq(more_2545, S(W[950])))) { set(g_1665, W[262], S(W[281]), &C[1502]);
{ float v_2559 = 0.1f; (void)v_2559; for (; ((v_2559 < num(e_2548))); ({ auto t_3163 = (v_2559 + 0.14f); v_2559 = t_3163; t_3163; })) { (void)({ auto a_3165 = js_mcall(b252(E[1], N(v_2559), N((v_2559 + 0.03f))), W[297], M_map, 1, Vs({ at_1669 })); auto a_3166 = N(W_2549); auto a_3167 = js_call(E[2], 1, Vs({ ({ auto t_3164 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ get(b_2541, W[814], &C[1503]), S(W[383]) })); tru(t_3164) ? t_3164 : b241(c_2546, N(0.3f)); }) })); auto a_3168 = UNDEF; b245(a_3165, a_3166, a_3167, a_3168); }); } }
set(g_1665, W[262], S(W[260]), &C[1504]);
(void)({ auto a_3170 = js_mcall(b252(E[1], N(0.03f), N((num(e_2548) - 0.01f))), W[297], M_map, 1, Vs({ at_1669 })); auto a_3171 = N((0.07f * num(S_1666))); auto a_3172 = js_call(E[2], 1, Vs({ ({ auto t_3169 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ get(b_2541, W[814], &C[1505]), S(W[383]) })); tru(t_3169) ? t_3169 : b241(c_2546, N(0.3f)); }) })); auto a_3173 = UNDEF; b245(a_3170, a_3171, a_3172, a_3173); }); }
return UNDEF;
}
static V w384(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b384(E, (n > 0 ? A[0] : UNDEF))); }
/* leg, avatar-draw.js:266 */
static V b382(V B_2530, V m_2531, V L_2532, V far_2533) {
V q_2534 = get(B_2530, W[811], &C[1407]); (void)q_2534;
V D_2535 = get(B_2530, W[815], &C[1408]); (void)D_2535;
V skin_2536 = idx(get(get(P_1641, W[675], &C[1409]), W[496], &C[1410]), get(get(get(B_2530, W[814], &C[1411]), W[358], &C[1412]), W[357], &C[1413])); (void)skin_2536;
V p_2537 = b250(idx(q_2534, js_add(get(I_1643, W[858], &C[1414]), m_2531)), idx(q_2534, js_add(get(I_1643, W[860], &C[1415]), m_2531)), idx(q_2534, js_add(get(I_1643, W[862], &C[1416]), m_2531)), (float)(12), 0.55f); (void)p_2537;
float w_2538 = ((0.44f * num(get(D_2535, W[810], &C[1417]))) * num(S_1666)); (void)w_2538;
V dim_2539 = js_fn(w383, Vs({ far_2533 }), 1); (void)dim_2539;
(void)({ auto a_3117 = js_mcall(p_2537, W[297], M_map, 1, Vs({ at_1669 })); auto a_3118 = N(w_2538); auto a_3119 = js_call(dim_2539, 1, Vs({ skin_2536 })); auto a_3120 = UNDEF; b245(a_3117, a_3118, a_3119, a_3120); });
(void)b386(B_2530, m_2531, L_2532, far_2533, N((float)(0)));
(void)js_call(L_2532, 2, Vs({ S(W[383]), js_fn(w384, Vs({ val(w_2538), p_2537, dim_2539, B_2530, m_2531, skin_2536 }), 6) }));
(void)b386(B_2530, m_2531, L_2532, far_2533, N((float)(1)));
return UNDEF;
}
static V w382(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b382((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* f, avatar-draw.js:292 */
static V b391(V *E, V x0_2627, V y0_2628, V x1_2629, V y1_2630, V w_2631, V col_2632) {
if (w_2631.t == T_UNDEF) w_2631 = N(0.52f); if (col_2632.t == T_UNDEF) col_2632 = E[0]; return b300(col_2632, w_2631, js_arr(Vs({ x0_2627, y0_2628, x1_2629, y1_2630 }), 4));
}
static V w391(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b391(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* cuff, avatar-draw.js:292 */
static V b392(V *E, V x_2633, V w_2634, V col_2635) {
return js_call(E[0], 6, Vs({ x_2633, N((-num(w_2634))), x_2633, w_2634, N(0.5f), col_2635 }));
}
static V w392(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b392(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hands, avatar-draw.js:286 */
static V b390(V B_2602, V m_2603, V far_2604) {
V q_2605 = get(B_2602, W[811], &C[1506]); (void)q_2605;
V F_2606 = get(js_mcall(B_2602, W[848], M_none, 0, nullptr), W[606], &C[1507]); (void)F_2606;
V h_2607 = idx(q_2605, js_add(get(I_1643, W[856], &C[1508]), m_2603)); (void)h_2607;
V e_2608 = js_call(unit_1647, 1, Vs({ js_call(sub_1645, 2, Vs({ h_2607, idx(q_2605, js_add(get(I_1643, W[854], &C[1509]), m_2603)) })) })); (void)e_2608;
V a_2609 = b244(h_2607); (void)a_2609;
V b_2610 = b244(js_call(add_1644, 3, Vs({ h_2607, e_2608, N(0.5f) }))); (void)b_2610;
V th_2611 = js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2606, W[832], &C[1510]), N(0.5f) })), get(F_2606, W[87], &C[1511]), N((tru(m_2603) ? (-0.5f) : 0.5f)) })); (void)th_2611;
V t_2612 = js_call(unit_1647, 1, Vs({ js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ th_2611, e_2608, N((-num(js_call(dot_1646, 2, Vs({ th_2611, e_2608 }))))) })), get(F_2606, W[830], &C[1512]), N(1.1f) })) })); (void)t_2612;
V n_2613 = b244(js_call(add_1644, 3, Vs({ h_2607, t_2612, N(0.5f) }))); (void)n_2613;
V kind_2614 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2602, W[814], &C[1513]), S(W[243]) })); (void)kind_2614;
if (((tru(m_2603) && tru(get(get(get(B_2602, W[814], &C[1514]), W[390], &C[1515]), W[356], &C[1516]))) && tru(idx(GRIP_1725, kind_2614)))) { kind_2614 = S(W[631]); }
V own_2615 = js_mcall(P_1641, W[249], M_none, 1, Vs({ get(B_2602, W[814], &C[1517]) })); (void)own_2615;
V c_2616 = b241(own_2615, N((tru(far_2604) ? 0.16f : 0.06f))); (void)c_2616;
V ink_2617 = b241(c_2616, N(0.34f)); (void)ink_2617;
float k_2618 = ((((0.27f * num(get(get(B_2602, W[815], &C[1518]), W[810], &C[1519]))) * num(b280(num(get(get(get(B_2602, W[814], &C[1520]), W[243], &C[1521]), W[26], &C[1522]))))) * ((float)(1) + (num(idx(h_2607, 2)) * 0.05f))) * num(S_1666)); (void)k_2618;
if ((eq(kind_2614, S(W[391])))) { (void)b247(idx(a_2609, 0), idx(a_2609, 1), N(k_2618), c_2616);
V p_2626 = js_call(unit_1647, 1, Vs({ js_call(add_1644, 3, Vs({ t_2612, e_2608, N(0.55f) })) })); (void)p_2626;
(void)b245(js_arr(Vs({ a_2609, b244(js_call(add_1644, 3, Vs({ h_2607, p_2626, N(((0.3f * num(get(get(B_2602, W[815], &C[1523]), W[810], &C[1524]))) * num(b280(num(get(get(get(B_2602, W[814], &C[1525]), W[243], &C[1526]), W[26], &C[1527])))))) }))) }), 2), N(((0.15f / 0.27f) * k_2618)), c_2616, UNDEF);
return UNDEF; }
float X_2619 = (num(idx(b_2610, 0)) - num(idx(a_2609, 0))); (void)X_2619;
float Y1_2620 = (num(idx(b_2610, 1)) - num(idx(a_2609, 1))); (void)Y1_2620;
float long_2621 = (hyp(X_2619, Y1_2620) / (0.5f * num(S_1666))); (void)long_2621;
float side_2622 = (((X_2619 * (num(idx(n_2613, 1)) - num(idx(a_2609, 1)))) - (Y1_2620 * (num(idx(n_2613, 0)) - num(idx(a_2609, 0))))) / (num(S_1666) * num(S_1666))); (void)side_2622;
V keep_2623 = ({ auto t_3174 = ({ auto t_3175 = get(B_2602, W[951], &C[1528]); tru(t_3175) ? t_3175 : js_arr(Vs({ N((float)(1)), N((float)((-1))) }), 2); }); set(B_2602, W[951], t_3174, &C[1529]); t_3174; }); (void)keep_2623;
if (((fabsf(side_2622) > 0.02f))) { setidx(keep_2623, m_2603, val((((side_2622 < (float)(0))) ? 1 : (-1)))); }
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(a_2609, 0), idx(a_2609, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ N(atan2f(Y1_2620, X_2619)) }));
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ N(((k_2618 * 1.32f) * num(js_call(mix_1650, 3, Vs({ N(0.72f), N((float)(1)), js_call(cl_1651, 1, Vs({ N(long_2621) })) }))))), N(((k_2618 * 1.32f) * num(idx(keep_2623, m_2603)))) }));
V f_2624 = js_fn(w391, Vs({ c_2616 }), 1); (void)f_2624;
V cuff_2625 = js_fn(w392, Vs({ f_2624 }), 1); (void)cuff_2625;
if ((eq(kind_2614, S(W[439])))) { (void)b247(N((float)(0)), N(0.12f), N(1.08f), c_2616);
(void)js_call(f_2624, 5, Vs({ N(0.2f), N((-0.42f)), N(2.25f), N((-0.36f)), N(0.6f) }));
(void)js_call(f_2624, 5, Vs({ N((-0.45f)), N((-0.55f)), N(0.55f), N((-1.02f)), N(0.6f) }));
(void)b300(ink_2617, N(0.16f), js_arr(Vs({ N(0.72f), N((-0.72f)), N(0.12f), N((-0.12f)) }), 4));
(void)b300(ink_2617, N(0.16f), js_arr(Vs({ N(0.22f), N(0.3f), N(0.6f), N(0.38f) }), 4));
(void)b300(ink_2617, N(0.16f), js_arr(Vs({ N(0.22f), N(0.72f), N(0.56f), N(0.72f) }), 4)); }
if ((eq(kind_2614, S(W[631])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[288], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.95f)), N(1.95f), N(1.95f), N(0.75f) }));
set(g_1665, W[264], c_2616, &C[1530]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_call(f_2624, 5, Vs({ N((-0.3f)), N((-0.72f)), N(0.6f), N((-0.62f)), N(0.56f) }));
{ V l_3176 = js_arr(Vs({ N((-0.12f)), N(0.3f), N(0.7f) }), 3); if (l_3176.t != T_OBJ || l_3176.o->kind != K_ARR) js_bad("for of"); else for (int i_3177 = 0; i_3177 < l_3176.o->n; i_3177++) { V y_2636 = l_3176.o->v[i_3177]; (void)y_2636; { (void)b300(ink_2617, N(0.13f), js_arr(Vs({ N(0.62f), y_2636, N(1.02f), y_2636 }), 4)); } } }
(void)b300(ink_2617, N(0.13f), js_arr(Vs({ N((-0.25f)), N((-0.38f)), N(0.72f), N((-0.3f)) }), 4)); }
if ((eq(kind_2614, S(W[630])))) { (void)b247(N((float)(0)), N((float)(0)), N(0.95f), c_2616);
{ V l_3179 = js_arr(Vs({ js_arr(Vs({ N(1.62f), N((-0.92f)) }), 2), js_arr(Vs({ N(2.f), N((-0.3f)) }), 2), js_arr(Vs({ N(1.95f), N(0.35f) }), 2), js_arr(Vs({ N(1.55f), N(0.92f) }), 2) }), 4); if (l_3179.t != T_OBJ || l_3179.o->kind != K_ARR) js_bad("for of"); else for (int i_3180 = 0; i_3180 < l_3179.o->n; i_3180++) { V t_3181 = l_3179.o->v[i_3180]; V x_2637 = idx(t_3181, 0); (void)x_2637; V y_2638 = idx(t_3181, 1); (void)y_2638; { (void)js_call(f_2624, 5, Vs({ N(0.3f), N((num(y_2638) * 0.55f)), x_2637, y_2638, N(0.5f) })); } } }
(void)js_call(f_2624, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.4f)), N(0.54f) })); }
if ((eq(kind_2614, S(W[369])))) { (void)b247(N((float)(0)), N((float)(0)), N(0.9f), c_2616);
{ V l_3182 = js_arr(Vs({ js_arr(Vs({ N(2.f), N((-0.22f)) }), 2), js_arr(Vs({ N(1.9f), N(0.2f) }), 2), js_arr(Vs({ N(1.55f), N(0.55f) }), 2) }), 3); if (l_3182.t != T_OBJ || l_3182.o->kind != K_ARR) js_bad("for of"); else for (int i_3183 = 0; i_3183 < l_3182.o->n; i_3183++) { V t_3184 = l_3182.o->v[i_3183]; V x_2639 = idx(t_3184, 0); (void)x_2639; V y_2640 = idx(t_3184, 1); (void)y_2640; { (void)js_call(f_2624, 5, Vs({ N(0.1f), N((num(y_2640) * 0.8f)), x_2639, y_2640, N(0.62f) })); } } }
(void)js_call(f_2624, 5, Vs({ N((-0.1f)), N((-0.3f)), N(1.f), N((-0.92f)), N(0.5f) }));
(void)b300(ink_2617, N(0.12f), js_arr(Vs({ N(0.95f), N(0.02f), N(1.7f), N(0.02f) }), 4));
(void)b300(ink_2617, N(0.12f), js_arr(Vs({ N(0.85f), N(0.42f), N(1.45f), N(0.4f) }), 4)); }
if ((eq(kind_2614, S(W[632])))) { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[288], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.75f)), N(1.9f), N(1.75f), N(0.7f) }));
set(g_1665, W[264], c_2616, &C[1531]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_call(f_2624, 5, Vs({ N((-0.05f)), N((-0.4f)), N(0.02f), N((-1.75f)), N(0.66f) }));
{ V l_3185 = js_arr(Vs({ N((-0.2f)), N(0.2f), N(0.6f) }), 3); if (l_3185.t != T_OBJ || l_3185.o->kind != K_ARR) js_bad("for of"); else for (int i_3186 = 0; i_3186 < l_3185.o->n; i_3186++) { V y_2641 = l_3185.o->v[i_3186]; (void)y_2641; { (void)b300(ink_2617, N(0.13f), js_arr(Vs({ N(0.45f), y_2641, N(0.95f), y_2641 }), 4)); } } } }
if (((eq(kind_2614, S(W[633]))) || (eq(kind_2614, S(W[603]))))) { (void)b247(N((float)(0)), N(0.05f), N((float)(1)), c_2616);
bool p_2642 = eq(kind_2614, S(W[633])); (void)p_2642;
(void)js_call(f_2624, 5, Vs({ N(0.2f), N((-0.5f)), N(((p_2642) ? 2.1f : 2.f)), N(((p_2642) ? (-0.95f) : (-0.72f))), N(0.5f) }));
(void)js_call(f_2624, 5, Vs({ N(0.2f), N(((p_2642) ? 0.05f : 0.55f)), N(((p_2642) ? 2.2f : 1.8f)), N(((p_2642) ? 0.15f : 0.75f)), N(((p_2642) ? 0.5f : 0.46f)) }));
(void)js_call(f_2624, 6, Vs({ N((-0.2f)), N((-0.5f)), N(((p_2642) ? 0.85f : 0.55f)), N(((p_2642) ? 0.5f : (-0.02f))), N(0.48f), b241(c_2616, N(0.08f)) }));
if ((p_2642)) { (void)b300(ink_2617, N(0.13f), js_arr(Vs({ N(0.5f), N(0.78f), N(0.8f), N(0.7f) }), 4)); } else { { V l_3188 = js_arr(Vs({ N((float)(0)), N(0.32f) }), 2); if (l_3188.t != T_OBJ || l_3188.o->kind != K_ARR) js_bad("for of"); else for (int i_3189 = 0; i_3189 < l_3188.o->n; i_3189++) { V y_2643 = l_3188.o->v[i_3189]; (void)y_2643; { (void)b300(ink_2617, N(0.13f), js_arr(Vs({ N(0.7f), y_2643, N((float)(1)), y_2643 }), 4)); } } } } }
if ((eq(kind_2614, S(W[498])))) { (void)b248(N(0.35f), N(0.05f), N(1.35f), N(0.98f), N((float)(0)), c_2616);
(void)js_call(f_2624, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.75f), N((-1.15f)), N(0.7f) }));
(void)js_call(cuff_2625, 3, Vs({ N((-0.95f)), N(0.72f), b241(c_2616, N(0.28f)) })); }
if ((eq(kind_2614, S(W[499])))) { (void)b247(N(0.05f), N((float)(0)), N(1.f), c_2616);
{ V l_3191 = js_arr(Vs({ N((-0.55f)), N((float)(0)), N(0.55f) }), 3); if (l_3191.t != T_OBJ || l_3191.o->kind != K_ARR) js_bad("for of"); else for (int i_3192 = 0; i_3192 < l_3191.o->n; i_3192++) { V y_2644 = l_3191.o->v[i_3192]; (void)y_2644; { (void)js_call(f_2624, 5, Vs({ N(0.3f), y_2644, N((1.6f - (fabsf(num(y_2644)) * 0.4f))), N((num(y_2644) * 1.25f)), N(0.62f) })); } } }
(void)js_call(f_2624, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.25f)), N(0.6f) }));
{ V l_3194 = js_arr(Vs({ N((-0.3f)), N((float)(0)), N(0.3f) }), 3); if (l_3194.t != T_OBJ || l_3194.o->kind != K_ARR) js_bad("for of"); else for (int i_3195 = 0; i_3195 < l_3194.o->n; i_3195++) { V y_2645 = l_3194.o->v[i_3195]; (void)y_2645; { (void)b300(ink_2617, N(0.11f), js_arr(Vs({ N((-0.35f)), y_2645, N(0.25f), y_2645 }), 4)); } } }
(void)js_call(cuff_2625, 3, Vs({ N((-1.f)), N(0.7f), b241(c_2616, N(0.14f)) })); }
if ((eq(kind_2614, S(W[500])))) { (void)b248(N(0.45f), N(0.1f), N(1.5f), N(1.28f), N((float)(0)), c_2616);
(void)js_call(f_2624, 6, Vs({ N((-0.1f)), N((-0.65f)), N(0.85f), N((-1.f)), N(0.85f), b241(c_2616, N(0.1f)) }));
(void)b248(N(0.75f), N((-0.35f)), N(0.3f), N(0.18f), N((float)(0)), b238(c_2616, PALE_1657, N(0.35f)));
(void)js_call(f_2624, 6, Vs({ N((-1.1f)), N((-0.7f)), N((-1.1f)), N(0.7f), N(0.7f), PALE_1657 })); }
if ((eq(kind_2614, S(W[634])))) { (void)b248(N(0.2f), N((float)(0)), N(1.25f), N(1.08f), N((float)(0)), c_2616);
{ V l_3197 = js_arr(Vs({ N((-0.72f)), N((float)(0)), N(0.72f) }), 3); if (l_3197.t != T_OBJ || l_3197.o->kind != K_ARR) js_bad("for of"); else for (int i_3198 = 0; i_3198 < l_3197.o->n; i_3198++) { V y_2647 = l_3197.o->v[i_3198]; (void)y_2647; { (void)b247(N((1.2f - (fabsf(num(y_2647)) * 0.25f))), y_2647, N(0.44f), c_2616); } } }
V pad_2646 = (((b240(own_2615) < 0.3f)) ? S(W[483]) : S(W[952])); (void)pad_2646;
(void)b248(N(0.1f), N((float)(0)), N(0.42f), N(0.5f), N((float)(0)), pad_2646);
{ V l_3200 = js_arr(Vs({ N((-0.66f)), N((float)(0)), N(0.66f) }), 3); if (l_3200.t != T_OBJ || l_3200.o->kind != K_ARR) js_bad("for of"); else for (int i_3201 = 0; i_3201 < l_3200.o->n; i_3201++) { V y_2648 = l_3200.o->v[i_3201]; (void)y_2648; { (void)b247(N((1.05f - (fabsf(num(y_2648)) * 0.22f))), y_2648, N(0.19f), pad_2646); } } } }
if ((eq(kind_2614, S(W[635])))) { (void)b247(N((float)(0)), N((float)(0)), N((float)(1)), c_2616);
{ V l_3203 = js_arr(Vs({ N((-0.85f)), N((-0.28f)), N(0.28f), N(0.85f) }), 4); if (l_3203.t != T_OBJ || l_3203.o->kind != K_ARR) js_bad("for of"); else for (int i_3204 = 0; i_3204 < l_3203.o->n; i_3204++) { V y_2649 = l_3203.o->v[i_3204]; (void)y_2649; { float x_2650 = (1.35f - (fabsf(num(y_2649)) * 0.4f)); (void)x_2650;
(void)js_call(f_2624, 5, Vs({ N(0.2f), N((num(y_2649) * 0.7f)), N(x_2650), y_2649, N(0.44f) }));
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N(x_2650), N((num(y_2649) - 0.24f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((x_2650 + 0.75f)), N((num(y_2649) - 0.12f)), N((x_2650 + 0.95f)), js_add(y_2649, 0.28f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((x_2650 + 0.4f)), js_add(y_2649, 0.22f), N(x_2650), js_add(y_2649, 0.24f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], PALE_1657, &C[1532]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); } } } }
if ((eq(kind_2614, S(W[501])))) { (void)js_call(f_2624, 5, Vs({ N((-0.5f)), N((float)(0)), N(0.1f), N((float)(0)), N(0.8f) }));
(void)b247(N(0.25f), N((float)(0)), N(0.62f), b241(c_2616, N(0.2f)));
{ V l_3206 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3206.t != T_OBJ || l_3206.o->kind != K_ARR) js_bad("for of"); else for (int i_3207 = 0; i_3207 < l_3206.o->n; i_3207++) { V s_2651 = l_3206.o->v[i_3207]; (void)s_2651; { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N(0.3f), N((num(s_2651) * 0.3f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(0.75f), N((num(s_2651) * 1.35f)), N(1.7f), N((num(s_2651) * 0.5f)) }));
set(g_1665, W[263], val(0.42f), &C[1533]);
set(g_1665, W[265], c_2616, &C[1534]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); } } }
(void)b247(N(0.25f), N((float)(0)), N(0.22f), b242(own_2615)); }
if ((eq(kind_2614, S(W[502])))) { (void)js_call(f_2624, 6, Vs({ N((-0.45f)), N((-0.45f)), N((-0.45f)), N(0.45f), N(0.9f), S(W[486]) }));
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N(0.1f), N((float)(0)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.65f), N((float)(0)) }));
(void)js_mcall(g_1665, W[258], M_arc, 5, Vs({ N(1.05f), N(0.55f), N(0.7f), N(((-PI_1652) * 0.62f)), N((PI_1652 * 0.72f)) }));
set(g_1665, W[263], val(0.32f), &C[1535]);
set(g_1665, W[265], c_2616, &C[1536]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); }
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w390(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b390((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* dim, avatar-draw.js:309 */
static V b394(V *E, V c_2663) {
return b241(c_2663, N((tru(E[0]) ? 0.16f : 0.06f)));
}
static V w394(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b394(E, (n > 0 ? A[0] : UNDEF))); }
/* plain, avatar-draw.js:310 */
static V b395(V *E, V b_2664) {
return ({ auto t_3213 = B(eq(js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2664, W[814], &C[1548]), S(W[243]) })), S(W[391]))); tru(t_3213) ? t_3213 : ({ auto t_3214 = E[0]; tru(t_3214) ? get(get(get(b_2664, W[814], &C[1549]), W[390], &C[1550]), W[356], &C[1551]) : t_3214; }); });
}
static V w395(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b395(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:310 */
static V b396(V *E, V b_2665) {
if (tru(js_call(E[0], 1, Vs({ b_2665 })))) { (void)b390(b_2665, E[1], E[2]); }
return UNDEF;
}
static V w396(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b396(E, (n > 0 ? A[0] : UNDEF))); }
/* under, avatar-draw.js:250 */
static V b376(V c_2492) {
return (((b240(c_2492) > 0.8f)) ? S(W[453]) : PALE_1657);
}
static V w376(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b376((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:311 */
static V b397(V *E, V b_2666) {
V s_2667 = idx(SHIRT_1720, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2666, W[814], &C[1552]), S(W[379]) }))); (void)s_2667;
V A_2668 = get(get(b_2666, W[814], &C[1553]), W[379], &C[1554]); (void)A_2668;
if (!tru(get(s_2667, W[31], &C[1555]))) { return UNDEF; }
V l_2669 = js_call(cl_1651, 3, Vs({ N((num(get(s_2667, W[31], &C[1556])) * num((((num(get(s_2667, W[31], &C[1557])) > 0.7f)) ? js_call(mix_1650, 3, Vs({ N(0.45f), N(1.02f), N(mn((float)(1), (num(get(A_2668, W[31], &C[1558])) * (float)(2)))) })) : js_call(mix_1650, 3, Vs({ N(0.4f), N(1.9f), get(A_2668, W[31], &C[1559]) })))))), N(0.1f), N(0.97f) })); (void)l_2669;
V c0_2670 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2666, W[814], &C[1560]), S(W[379]) })); (void)c0_2670;
V z1_2671 = b243(get(b_2666, W[814], &C[1561]), S(W[379]), c0_2670); (void)z1_2671;
V c_2672 = (tru(get(s_2667, W[953], &C[1562])) ? b376(c0_2670) : (tru(get(s_2667, W[954], &C[1563])) ? ((eq(z1_2671, DARK_1655)) ? PALE_1657 : z1_2671) : c0_2670)); (void)c_2672;
float W_2673 = (num(E[0]) + (num(js_add(js_add(({ auto t_3215 = get(s_2667, W[905], &C[1564]); tru(t_3215) ? t_3215 : N((float)(0)); }), 0.06f), (0.16f * num(get(A_2668, W[26], &C[1565]))))) * num(S_1666))); (void)W_2673;
V o_2674 = js_mcall(b252(E[1], N((float)(0)), l_2669), W[297], M_map, 1, Vs({ at_1669 })); (void)o_2674;
(void)b245(o_2674, N(W_2673), js_call(E[2], 1, Vs({ c_2672 })), UNDEF);
if (tru(get(s_2667, W[955], &C[1566]))) { set(g_1665, W[262], S(W[281]), &C[1567]);
(void)({ auto a_3216 = js_mcall(b252(E[1], N((num(l_2669) * 0.55f)), l_2669), W[297], M_map, 1, Vs({ at_1669 })); auto a_3217 = N((W_2673 * 1.35f)); auto a_3218 = js_call(E[2], 1, Vs({ c_2672 })); auto a_3219 = UNDEF; b245(a_3216, a_3217, a_3218, a_3219); });
set(g_1665, W[262], S(W[260]), &C[1568]); }
if (tru(get(s_2667, W[956], &C[1569]))) { V q_2675 = RAINBOW_1719; (void)q_2675;
set(g_1665, W[262], S(W[281]), &C[1570]);
{ int i_2676 = 0; (void)i_2676; for (; ((i_2676 < 5)); i_2676++) { (void)({ auto a_3220 = js_mcall(b252(E[1], N(((num(l_2669) * (float)(i_2676)) / (float)(5))), N(((num(l_2669) * (float)((i_2676 + 1))) / (float)(5)))), W[297], M_map, 1, Vs({ at_1669 })); auto a_3221 = N(W_2673); auto a_3222 = js_call(E[2], 1, Vs({ idx(q_2675, i_2676) })); auto a_3223 = UNDEF; b245(a_3220, a_3221, a_3222, a_3223); }); } }
set(g_1665, W[262], S(W[260]), &C[1571]); }
if (tru(get(s_2667, W[957], &C[1572]))) { set(g_1665, W[262], S(W[281]), &C[1573]);
{ float v_2677 = 0.12f; (void)v_2677; for (; ((v_2677 < num(l_2669))); ({ auto t_3224 = (v_2677 + 0.16f); v_2677 = t_3224; t_3224; })) { (void)({ auto a_3226 = js_mcall(b252(E[1], N(v_2677), N((v_2677 + 0.035f))), W[297], M_map, 1, Vs({ at_1669 })); auto a_3227 = N(W_2673); auto a_3228 = js_call(E[2], 1, Vs({ ({ auto t_3225 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ get(b_2666, W[814], &C[1574]), S(W[379]) })); tru(t_3225) ? t_3225 : b241(c_2672, N(0.3f)); }) })); auto a_3229 = UNDEF; b245(a_3226, a_3227, a_3228, a_3229); }); } }
set(g_1665, W[262], S(W[260]), &C[1575]); }
if (tru(get(s_2667, W[958], &C[1576]))) { { V l_3230 = js_arr(Vs({ N(0.3f), N(0.72f) }), 2); if (l_3230.t != T_OBJ || l_3230.o->kind != K_ARR) js_bad("for of"); else for (int i_3231 = 0; i_3231 < l_3230.o->n; i_3231++) { V v_2678 = l_3230.o->v[i_3231]; (void)v_2678; { V k_2679 = b244(idx(b252(E[1], N((num(l_2669) * num(v_2678))), N(((num(l_2669) * num(v_2678)) + 0.01f))), 0)); (void)k_2679;
(void)b247(idx(k_2679, 0), idx(k_2679, 1), N((0.09f * num(S_1666))), js_call(E[2], 1, Vs({ z1_2671 }))); } } } }
if (tru(get(s_2667, W[959], &C[1577]))) { { int i_2680 = 1; (void)i_2680; for (; ((i_2680 < 4)); i_2680++) { V z_2681 = js_mcall(b252(E[1], N(((num(l_2669) * (float)(i_2680)) / (float)(4))), N((((num(l_2669) * (float)(i_2680)) / (float)(4)) + 0.05f))), W[297], M_map, 1, Vs({ at_1669 })); (void)z_2681;
set(g_1665, W[262], S(W[281]), &C[1578]);
(void)b245(z_2681, N(W_2673), js_call(E[2], 1, Vs({ z1_2671 })), UNDEF);
set(g_1665, W[262], S(W[260]), &C[1579]); } } }
if (tru(get(s_2667, W[960], &C[1580]))) { (void)({ auto a_3233 = js_mcall(b252(E[1], N((num(l_2669) - 0.05f)), l_2669), W[297], M_map, 1, Vs({ at_1669 })); auto a_3234 = N((W_2673 * 0.95f)); auto a_3235 = js_call(E[2], 1, Vs({ b241(c_2672, N(0.22f)) })); auto a_3236 = UNDEF; b245(a_3233, a_3234, a_3235, a_3236); }); }
if ((tru(get(s_2667, W[961], &C[1581])) && !tru(get(s_2667, W[954], &C[1582])))) { (void)({ auto a_3237 = js_mcall(b252(E[1], l_2669, N(mn((float)(1), num(js_add(l_2669, 0.03f))))), W[297], M_map, 1, Vs({ at_1669 })); auto a_3238 = N((W_2673 * 0.86f)); auto a_3239 = js_call(E[2], 1, Vs({ PALE_1657 })); auto a_3240 = UNDEF; b245(a_3237, a_3238, a_3239, a_3240); }); }
if (tru(get(s_2667, W[962], &C[1583]))) { (void)({ auto a_3241 = js_mcall(b252(E[1], N((num(l_2669) - 0.03f)), l_2669), W[297], M_map, 1, Vs({ at_1669 })); auto a_3242 = N((W_2673 * 0.98f)); auto a_3243 = js_call(E[2], 1, Vs({ z1_2671 })); auto a_3244 = UNDEF; b245(a_3241, a_3242, a_3243, a_3244); }); }
return UNDEF;
}
static V w397(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b397(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:314 */
static V b398(V *E, V b_2682) {
if (!tru(js_call(E[0], 1, Vs({ b_2682 })))) { (void)b390(b_2682, E[1], E[2]); }
return UNDEF;
}
static V w398(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b398(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, avatar-draw.js:308 */
static V b393(V B_2652, V m_2653, V L_2654, V far_2655) {
V q_2656 = get(B_2652, W[811], &C[1537]); (void)q_2656;
V D_2657 = get(B_2652, W[815], &C[1538]); (void)D_2657;
V skin_2658 = idx(get(get(P_1641, W[675], &C[1539]), W[496], &C[1540]), get(get(get(B_2652, W[814], &C[1541]), W[358], &C[1542]), W[357], &C[1543])); (void)skin_2658;
V p_2659 = b250(idx(q_2656, js_add(get(I_1643, W[852], &C[1544]), m_2653)), idx(q_2656, js_add(get(I_1643, W[854], &C[1545]), m_2653)), idx(q_2656, js_add(get(I_1643, W[856], &C[1546]), m_2653)), (float)(12), 0.7f); (void)p_2659;
float w_2660 = ((0.36f * num(get(D_2657, W[810], &C[1547]))) * num(S_1666)); (void)w_2660;
V dim_2661 = js_fn(w394, Vs({ far_2655 }), 1); (void)dim_2661;
(void)({ auto a_3209 = js_mcall(p_2659, W[297], M_map, 1, Vs({ at_1669 })); auto a_3210 = N(w_2660); auto a_3211 = js_call(dim_2661, 1, Vs({ skin_2658 })); auto a_3212 = UNDEF; b245(a_3209, a_3210, a_3211, a_3212); });
V plain_2662 = js_fn(w395, Vs({ m_2653 }), 1); (void)plain_2662;
(void)js_call(L_2654, 2, Vs({ S(W[243]), js_fn(w396, Vs({ plain_2662, m_2653, far_2655 }), 3) }));
(void)js_call(L_2654, 2, Vs({ S(W[379]), js_fn(w397, Vs({ val(w_2660), p_2659, dim_2661 }), 3) }));
(void)js_call(L_2654, 2, Vs({ S(W[243]), js_fn(w398, Vs({ plain_2662, m_2653, far_2655 }), 3) }));
return UNDEF;
}
static V w393(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b393((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:319 */
static V b400(V *E, V b_2689) {
if ((tru(get(b_2689, W[819], &C[1598])) && (eq(get(get(b_2689, W[819], &C[1599]), W[184], &C[1600]), S(W[379]))))) { return UNDEF; }
V c_2690 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2689, W[814], &C[1601]), S(W[383]) })); (void)c_2690;
(void)b380(E[0], N((-0.12f)), N(0.16f), (0.03f + (0.06f * num(get(get(get(b_2689, W[814], &C[1602]), W[383], &C[1603]), W[26], &C[1604])))), c_2690, 0.3f);
return UNDEF;
}
static V w400(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b400(E, (n > 0 ? A[0] : UNDEF))); }
/* on1, avatar-draw.js:322 */
static V b402(V *E, V v_2703, V a_2704, V k_2705) {
if (k_2705.t == T_UNDEF) k_2705 = N((float)(0)); return b244(js_mcall(E[0], W[496], M_none, 3, Vs({ v_2703, a_2704, js_add(E[1], k_2705) })));
}
static V w402(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b402(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* around, avatar-draw.js:326 */
static V b403(V *E, V v_2707, float w_2708, V col_2709) {
V p_2710 = js_arr(nullptr, 0); (void)p_2710;
{ int k_2711 = (-5); (void)k_2711; for (; ((k_2711 <= 5)); k_2711++) { float a_2712 = ((((float)(k_2711) / (float)(5)) * PI_1652) / (float)(2)); (void)a_2712;
V F_2713 = get(get(E[0], W[932], &C[1628]), W[606], &C[1629]); (void)F_2713;
(void)js_mcall(p_2710, W[270], M_push, 1, Vs({ js_call(E[1], 2, Vs({ v_2707, N((a_2712 - atan2f(num(idx(get(F_2713, W[832], &C[1630]), 0)), num(idx(get(F_2713, W[832], &C[1631]), 2))))) })) })); } }
(void)b245(p_2710, N((w_2708 * num(S_1666))), col_2709, UNDEF);
return UNDEF;
}
static V w403(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b403(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* seen, avatar-draw.js:326 */
static V b404(V *E, V v_2714, V a_2715) {
V p_2716 = js_mcall(E[0], W[496], M_none, 3, Vs({ v_2714, a_2715, E[1] })); (void)p_2716;
return (((num(idx(js_call(sub_1645, 2, Vs({ p_2716, js_mcall(E[0], W[933], M_none, 1, Vs({ v_2714 })) })), 2)) > 0.06f)) ? b244(p_2716) : NUL_());
return UNDEF;
}
static V w404(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b404(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:327 */
static V b405(V *E, V v_2723) {
return js_call(E[0], 2, Vs({ v_2723, N(num(E[1])) }));
}
static V w405(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b405(E, (n > 0 ? A[0] : UNDEF))); }
/* neck, avatar-draw.js:331 */
static V b406(V *E, float d_2733, V w_2734, V col_2735) {
return b246(js_arr(Vs({ js_call(E[0], 2, Vs({ N(1.02f), N((-num(w_2734))) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2733 * 0.7f))), N(((-num(w_2734)) * 0.6f)) })), js_call(E[0], 2, Vs({ N((1.02f - d_2733)), N((float)(0)) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2733 * 0.7f))), N((num(w_2734) * 0.6f)) })), js_call(E[0], 2, Vs({ N(1.02f), w_2734 })) }), 5), col_2735, N((0.05f * num(S_1666))));
}
static V w406(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b406(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:321 */
static V b401(V *E, V b_2691) {
V s_2692 = idx(SHIRT_1720, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2691, W[814], &C[1607]), S(W[379]) }))); (void)s_2692;
V A_2693 = get(get(b_2691, W[814], &C[1608]), W[379], &C[1609]); (void)A_2693;
V c_2694 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2691, W[814], &C[1610]), S(W[379]) })); (void)c_2694;
V z_2695 = b243(get(b_2691, W[814], &C[1611]), S(W[379]), c_2694); (void)z_2695;
V more_2696 = js_add(js_add(({ auto t_3249 = get(s_2692, W[905], &C[1612]); tru(t_3249) ? t_3249 : N((float)(0)); }), 0.02f), (0.2f * (num(get(A_2693, W[26], &C[1613])) - 0.3f))); (void)more_2696;
V base_2697 = (tru(get(s_2692, W[953], &C[1614])) ? b376(c_2694) : c_2694); (void)base_2697;
V front_2698 = get(E[0], W[245], &C[1615]); (void)front_2698;
V on1_2699 = js_fn(w402, Vs({ E[0], more_2696 }), 2); (void)on1_2699;
V sh_2700 = js_mcall(js_arr(Vs({ idx(E[1], get(I_1643, W[852], &C[1616])), idx(E[1], get(I_1643, W[853], &C[1617])) }), 2), W[297], M_map, 1, Vs({ at_1669 })); (void)sh_2700;
if (tru(get(s_2692, W[964], &C[1618]))) { (void)b380(E[0], N((float)(0)), N(0.1f), 0.02f, E[2], 0.16f);
(void)b380(E[0], N(0.5f), N(0.98f), (-0.02f), E[2], 0.16f);
(void)b245(sh_2700, N(((0.42f * num(get(E[3], W[810], &C[1619]))) * num(S_1666))), E[2], UNDEF); }
if (tru(get(s_2692, W[965], &C[1620]))) { V p_2706 = b244(js_call(add_1644, 3, Vs({ js_mcall(E[0], W[933], M_none, 1, Vs({ N(0.98f) })), get(E[0], W[832], &C[1621]), N((-0.35f)) }))); (void)p_2706;
(void)b247(idx(p_2706, 0), idx(p_2706, 1), N((0.62f * num(S_1666))), b241(c_2694, N(0.14f))); }
(void)b380(E[0], N((num(get(s_2692, W[90], &C[1622])) - (0.1f * (num(get(A_2693, W[26], &C[1623])) - 0.5f)))), N((tru(get(s_2692, W[964], &C[1624])) ? 0.78f : 0.96f)), num(more_2696), base_2697, 0.22f);
if (!tru(get(s_2692, W[964], &C[1625]))) { (void)b245(js_arr(Vs({ idx(sh_2700, 0), b244(js_mcall(E[0], W[933], M_none, 1, Vs({ N(0.98f) }))), idx(sh_2700, 1) }), 3), N((num(js_add((0.46f * num(get(E[3], W[810], &C[1626]))), more_2696)) * num(S_1666))), (tru(get(s_2692, W[956], &C[1627])) ? idx(RAINBOW_1719, 0) : base_2697), UNDEF); }
V around_2701 = js_fn(w403, Vs({ E[0], on1_2699 }), 2); (void)around_2701;
V seen_2702 = js_fn(w404, Vs({ E[0], more_2696 }), 2); (void)seen_2702;
if (tru(get(s_2692, W[956], &C[1632]))) { { int i_2717 = 4; (void)i_2717; for (; ((i_2717 >= 0)); i_2717--) { (void)b380(E[0], js_add(get(s_2692, W[90], &C[1633]), 0.02f), js_call(mix_1650, 3, Vs({ get(s_2692, W[90], &C[1634]), N(0.9f), N(((float)((5 - i_2717)) / (float)(5))) })), num(js_add(more_2696, (0.004f * (float)((4 - i_2717))))), idx(RAINBOW_1719, i_2717), 0.06f); } } }
if (tru(get(s_2692, W[957], &C[1635]))) { V col_2718 = ({ auto t_3250 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ get(b_2691, W[814], &C[1636]), S(W[379]) })); tru(t_3250) ? t_3250 : b241(c_2694, N(0.3f)); }); (void)col_2718;
{ int i_2719 = 0; (void)i_2719; for (; ((i_2719 < 5)); i_2719++) { (void)js_call(around_2701, 3, Vs({ N((0.02f + ((float)(i_2719) * 0.2f))), N(0.07f), col_2718 })); } }
{ int k_2720 = 0; (void)k_2720; for (; ((k_2720 < 10)); k_2720++) { float a_2721 = (((float)(k_2720) / (float)(10)) * TAU_1653); (void)a_2721;
V p_2722 = js_mcall(js_mcall(js_arr(Vs({ N((float)(0)), N(0.3f), N(0.6f), N(0.9f) }), 4), W[297], M_map, 1, Vs({ js_fn(w405, Vs({ seen_2702, val(a_2721) }), 2) })), W[301], M_filter, 1, Vs({ js_global("Boolean") })); (void)p_2722;
if (((js_len(p_2722) > (float)(1)))) { (void)b245(p_2722, N((0.07f * num(S_1666))), col_2718, UNDEF); } } } }
if (tru(get(s_2692, W[958], &C[1637]))) { { int i_2724 = 0; (void)i_2724; for (; ((i_2724 < 4)); i_2724++) { { int k_2725 = 0; (void)k_2725; for (; ((k_2725 < 9)); k_2725++) { V p_2726 = js_call(seen_2702, 2, Vs({ N((0.05f + ((float)(i_2724) * 0.25f))), N(((((float)(k_2725) + ((float)((i_2724 % 2)) / (float)(2))) / (float)(9)) * TAU_1653)) })); (void)p_2726;
if (tru(p_2726)) { (void)b247(idx(p_2726, 0), idx(p_2726, 1), N((0.085f * num(S_1666))), z_2695); } } } } } }
if (tru(get(s_2692, W[964], &C[1638]))) { { V l_3251 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3251.t != T_OBJ || l_3251.o->kind != K_ARR) js_bad("for of"); else for (int i_3252 = 0; i_3252 < l_3251.o->n; i_3252++) { V m_2727 = l_3251.o->v[i_3252]; (void)m_2727; { { V l_3254 = js_arr(Vs({ N((float)(0)), N(PI_1652) }), 2); if (l_3254.t != T_OBJ || l_3254.o->kind != K_ARR) js_bad("for of"); else for (int i_3255 = 0; i_3255 < l_3254.o->n; i_3255++) { V z0_2728 = l_3254.o->v[i_3255]; (void)z0_2728; { V a_2729 = js_add(z0_2728, (num(m_2727) * (tru(z0_2728) ? (-0.6f) : 0.6f))); (void)a_2729;
V F_2730 = js_mcall(E[0], W[496], M_none, 3, Vs({ N(0.74f), a_2729, more_2696 })); (void)F_2730;
V G2_2731 = js_mcall(E[0], W[496], M_none, 3, Vs({ N(1.02f), a_2729, N((-0.12f)) })); (void)G2_2731;
if (((num(idx(js_call(sub_1645, 2, Vs({ F_2730, js_mcall(E[0], W[933], M_none, 1, Vs({ N(0.74f) })) })), 2)) > (-0.05f)))) { (void)b245(js_arr(Vs({ b244(F_2730), b244(G2_2731) }), 2), N((0.24f * num(S_1666))), base_2697, UNDEF); } } } } } } } }
if (tru(front_2698)) { V neck_2732 = js_fn(w406, Vs({ on1_2699 }), 1); (void)neck_2732;
if (((((!tru(get(s_2692, W[966], &C[1639])) && !tru(get(s_2692, W[961], &C[1640]))) && !tru(get(s_2692, W[965], &C[1641]))) && !tru(get(s_2692, W[967], &C[1642]))) && !tru(get(s_2692, W[964], &C[1643])))) { (void)js_call(neck_2732, 3, Vs({ N(0.13f), N(0.5f), b241(E[2], N(0.06f)) })); }
if (tru(get(s_2692, W[964], &C[1644]))) { (void)js_call(neck_2732, 3, Vs({ N(0.28f), N(0.6f), E[2] })); }
if (tru(get(s_2692, W[967], &C[1645]))) { (void)({ auto a_3257 = js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(0.96f), N((float)(0)) })), js_call(on1_2699, 2, Vs({ N((-0.06f)), N((float)(0)) })) }), 2); auto a_3258 = N((0.05f * num(S_1666))); auto a_3259 = b241(c_2694, N(0.2f)); auto a_3260 = UNDEF; b245(a_3257, a_3258, a_3259, a_3260); });
{ V l_3261 = js_arr(Vs({ N(0.74f), N(0.5f), N(0.26f), N(0.04f) }), 4); if (l_3261.t != T_OBJ || l_3261.o->kind != K_ARR) js_bad("for of"); else for (int i_3262 = 0; i_3262 < l_3261.o->n; i_3262++) { V v_2736 = l_3261.o->v[i_3262]; (void)v_2736; { V p_2737 = js_call(on1_2699, 2, Vs({ v_2736, N((float)(0)) })); (void)p_2737;
(void)b247(idx(p_2737, 0), idx(p_2737, 1), N((0.055f * num(S_1666))), z_2695); } } } }
if (tru(get(s_2692, W[968], &C[1646]))) { (void)js_call(neck_2732, 3, Vs({ N(0.16f), N(0.4f), E[2] }));
{ V l_3264 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3264.t != T_OBJ || l_3264.o->kind != K_ARR) js_bad("for of"); else for (int i_3265 = 0; i_3265 < l_3264.o->n; i_3265++) { V m_2738 = l_3264.o->v[i_3265]; (void)m_2738; { (void)({ auto a_3267 = js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(1.04f), N((num(m_2738) * 0.62f)) })), js_call(on1_2699, 2, Vs({ N(0.8f), N((num(m_2738) * 0.34f)) })), js_call(on1_2699, 2, Vs({ N(0.92f), N((num(m_2738) * 0.04f)) })) }), 3); auto a_3268 = b241(c_2694, N(0.1f)); auto a_3269 = N((0.05f * num(S_1666))); b246(a_3267, a_3268, a_3269); }); } } } }
if (tru(get(s_2692, W[961], &C[1647]))) { (void)b246(js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(1.03f), N((-0.55f)) })), js_call(on1_2699, 2, Vs({ N(0.45f), N((float)(0)) })), js_call(on1_2699, 2, Vs({ N(1.03f), N(0.55f) })) }), 3), ((tru(get(s_2692, W[954], &C[1648])) && (!eq(z_2695, DARK_1655))) ? z_2695 : PALE_1657), N((0.05f * num(S_1666))));
{ V l_3270 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3270.t != T_OBJ || l_3270.o->kind != K_ARR) js_bad("for of"); else for (int i_3271 = 0; i_3271 < l_3270.o->n; i_3271++) { V m_2739 = l_3270.o->v[i_3271]; (void)m_2739; { (void)({ auto a_3273 = js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(1.03f), N((num(m_2739) * 0.5f)) })), js_call(on1_2699, 2, Vs({ N(0.42f), N((num(m_2739) * 0.02f)) })), js_call(on1_2699, 2, Vs({ N(0.7f), N((num(m_2739) * 0.75f)) })), js_call(on1_2699, 2, Vs({ N(0.95f), N((num(m_2739) * 0.85f)) })) }), 4); auto a_3274 = b241(c_2694, N(0.22f)); auto a_3275 = N((0.05f * num(S_1666))); b246(a_3273, a_3274, a_3275); }); } } }
{ V l_3276 = js_arr(Vs({ N(0.3f), N(0.1f) }), 2); if (l_3276.t != T_OBJ || l_3276.o->kind != K_ARR) js_bad("for of"); else for (int i_3277 = 0; i_3277 < l_3276.o->n; i_3277++) { V v_2740 = l_3276.o->v[i_3277]; (void)v_2740; { V p_2741 = js_call(on1_2699, 2, Vs({ v_2740, N(0.06f) })); (void)p_2741;
(void)b247(idx(p_2741, 0), idx(p_2741, 1), N((0.06f * num(S_1666))), z_2695); } } }
(void)({ auto a_3279 = js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(0.42f), N(0.02f) })), js_call(on1_2699, 2, Vs({ N((-0.18f)), N((float)(0)) })) }), 2); auto a_3280 = N((0.045f * num(S_1666))); auto a_3281 = b241(c_2694, N(0.3f)); auto a_3282 = UNDEF; b245(a_3279, a_3280, a_3281, a_3282); }); }
if (tru(get(s_2692, W[966], &C[1649]))) { (void)js_call(neck_2732, 3, Vs({ N(0.34f), N(0.42f), E[2] }));
(void)({ auto a_3283 = js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(1.02f), N(0.55f) })), js_call(on1_2699, 2, Vs({ N(0.62f), N(0.02f) })), js_call(on1_2699, 2, Vs({ N(0.2f), N((-0.7f)) })) }), 3); auto a_3284 = N((0.17f * num(S_1666))); auto a_3285 = b241(c_2694, N(0.16f)); auto a_3286 = UNDEF; b245(a_3283, a_3284, a_3285, a_3286); });
(void)({ auto a_3287 = js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(1.02f), N((-0.55f)) })), js_call(on1_2699, 2, Vs({ N(0.66f), N((-0.05f)) })) }), 2); auto a_3288 = N((0.17f * num(S_1666))); auto a_3289 = b241(c_2694, N(0.16f)); auto a_3290 = UNDEF; b245(a_3287, a_3288, a_3289, a_3290); }); }
if (tru(get(s_2692, W[965], &C[1650]))) { (void)js_call(neck_2732, 3, Vs({ N(0.12f), N(0.5f), b241(E[2], N(0.06f)) }));
{ V l_3291 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3291.t != T_OBJ || l_3291.o->kind != K_ARR) js_bad("for of"); else for (int i_3292 = 0; i_3292 < l_3291.o->n; i_3292++) { V m_2742 = l_3291.o->v[i_3292]; (void)m_2742; { (void)b245(js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(0.9f), N((num(m_2742) * 0.3f)) })), js_call(on1_2699, 2, Vs({ N(0.66f), N((num(m_2742) * 0.3f)) })) }), 2), N((0.06f * num(S_1666))), z_2695, UNDEF); } } }
(void)({ auto a_3294 = js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(0.3f), N((-0.5f)) })), js_call(on1_2699, 2, Vs({ N(0.3f), N(0.5f) })), js_call(on1_2699, 2, Vs({ N(0.06f), N(0.85f) })), js_call(on1_2699, 2, Vs({ N(0.06f), N((-0.85f)) })) }), 4); auto a_3295 = b241(c_2694, N(0.12f)); auto a_3296 = N((0.08f * num(S_1666))); b246(a_3294, a_3295, a_3296); }); }
if (tru(get(s_2692, W[220], &C[1651]))) { V p_2743 = js_call(on1_2699, 2, Vs({ N(0.55f), N((float)(0)) })); (void)p_2743;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(p_2743, 0), idx(p_2743, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ N(atan2f(num(idx(get(get(get(E[0], W[932], &C[1652]), W[606], &C[1653]), W[830], &C[1654]), 0)), num(idx(get(get(get(E[0], W[932], &C[1655]), W[606], &C[1656]), W[830], &C[1657]), 1)))) }));
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ js_call(cl_1651, 3, Vs({ idx(get(get(get(E[0], W[932], &C[1658]), W[606], &C[1659]), W[87], &C[1660]), 0), N(0.12f), N((float)(1)) })), N((float)(1)) }));
if ((eq(get(s_2692, W[220], &C[1661]), S(W[969])))) { (void)b302((0.3f * num(S_1666))); } else { (void)b301((0.36f * num(S_1666)), 0.45f); }
set(g_1665, W[264], z_2695, &C[1662]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr); }
if (tru(get(s_2692, W[962], &C[1663]))) { V p_2744 = js_call(on1_2699, 2, Vs({ N(0.56f), N((float)(0)) })); (void)p_2744;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
set(g_1665, W[263], val((0.1f * num(S_1666))), &C[1664]);
set(g_1665, W[265], z_2695, &C[1665]);
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[879], M_ellipse, 7, Vs({ idx(p_2744, 0), idx(p_2744, 1), N(((0.27f * num(S_1666)) * mx(0.1f, num(idx(get(get(get(E[0], W[932], &C[1666]), W[606], &C[1667]), W[87], &C[1668]), 0))))), N((0.27f * num(S_1666))), N((float)(0)), N((float)(0)), N(TAU_1653) }));
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr);
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr); } }
if (tru(get(s_2692, W[959], &C[1669]))) { { int i_2745 = 0; (void)i_2745; for (; ((i_2745 < 5)); i_2745++) { float v_2746 = (0.02f + ((float)(i_2745) * 0.19f)); (void)v_2746;
V p_2747 = js_arr(nullptr, 0); (void)p_2747;
{ int k_2748 = (-5); (void)k_2748; for (; ((k_2748 <= 5)); k_2748++) { float a_2749 = ((((float)(k_2748) / (float)(5)) * PI_1652) / (float)(2)); (void)a_2749;
V F_2750 = get(get(E[0], W[932], &C[1670]), W[606], &C[1671]); (void)F_2750;
float y_2751 = atan2f(num(idx(get(F_2750, W[832], &C[1672]), 0)), num(idx(get(F_2750, W[832], &C[1673]), 2))); (void)y_2751;
(void)js_mcall(p_2747, W[270], M_push, 1, Vs({ js_call(on1_2699, 2, Vs({ N(v_2746), N((a_2749 - y_2751)) })) })); } }
(void)b245(p_2747, N((0.13f * num(S_1666))), z_2695, UNDEF); } } }
if (tru(get(s_2692, W[960], &C[1674]))) { (void)b380(E[0], N((num(get(s_2692, W[90], &C[1675])) - 0.02f)), js_add(get(s_2692, W[90], &C[1676]), 0.06f), num(more_2696), b241(c_2694, N(0.22f)), 0.2f); }
if (tru(get(s_2692, W[966], &C[1677]))) { (void)b380(E[0], N(0.13f), N(0.2f), num(js_add(more_2696, 0.02f)), DARK_1655, 0.1f);
if (tru(front_2698)) { { V l_3297 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3297.t != T_OBJ || l_3297.o->kind != K_ARR) js_bad("for of"); else for (int i_3298 = 0; i_3298 < l_3297.o->n; i_3298++) { V m_2752 = l_3297.o->v[i_3298]; (void)m_2752; { (void)b245(js_arr(Vs({ js_call(on1_2699, 3, Vs({ N(0.16f), N((num(m_2752) * 0.06f)), N(0.04f) })), js_call(on1_2699, 3, Vs({ N((-0.12f)), N((num(m_2752) * 0.22f)), N(0.06f) })) }), 2), N((0.12f * num(S_1666))), DARK_1655, UNDEF); } } } } }
if (tru(get(s_2692, W[308], &C[1678]))) { (void)b380(E[0], N(0.3f), N(0.35f), num(more_2696), b241(c_2694, N(0.22f)), 0.1f); }
if (tru(get(s_2692, W[953], &C[1679]))) { (void)b380(E[0], N((-0.06f)), N(0.3f), num(js_add(more_2696, 0.03f)), c_2694, 0.2f);
{ V l_3300 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3300.t != T_OBJ || l_3300.o->kind != K_ARR) js_bad("for of"); else for (int i_3301 = 0; i_3301 < l_3300.o->n; i_3301++) { V m_2753 = l_3300.o->v[i_3301]; (void)m_2753; { { V l_3303 = js_arr(Vs({ N((float)(0)), N(PI_1652) }), 2); if (l_3303.t != T_OBJ || l_3303.o->kind != K_ARR) js_bad("for of"); else for (int i_3304 = 0; i_3304 < l_3303.o->n; i_3304++) { V z0_2754 = l_3303.o->v[i_3304]; (void)z0_2754; { V a_2755 = js_add(z0_2754, (num((tru(z0_2754) ? N((-num(m_2753))) : m_2753)) * 0.55f)); (void)a_2755;
V p_2756 = js_mcall(E[0], W[496], M_none, 3, Vs({ N(0.72f), a_2755, js_add(more_2696, 0.02f) })); (void)p_2756;
if (((num(idx(js_call(sub_1645, 2, Vs({ p_2756, js_mcall(E[0], W[933], M_none, 1, Vs({ N(0.72f) })) })), 2)) > (-0.02f)))) { (void)b245(js_arr(Vs({ b244(p_2756), b244(js_mcall(E[0], W[496], M_none, 3, Vs({ N(1.02f), a_2755, N(0.04f) }))) }), 2), N((0.16f * num(S_1666))), c_2694, UNDEF); } } } } } } }
if (((num(idx(get(get(get(E[0], W[932], &C[1680]), W[606], &C[1681]), W[832], &C[1682]), 2)) > 0.06f))) { (void)b246(js_arr(Vs({ js_call(on1_2699, 2, Vs({ N(0.3f), N((-0.75f)) })), js_call(on1_2699, 2, Vs({ N(0.74f), N((-0.6f)) })), js_call(on1_2699, 2, Vs({ N(0.74f), N(0.6f) })), js_call(on1_2699, 2, Vs({ N(0.3f), N(0.75f) })) }), 4), c_2694, N((0.08f * num(S_1666))));
{ V l_3306 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3306.t != T_OBJ || l_3306.o->kind != K_ARR) js_bad("for of"); else for (int i_3307 = 0; i_3307 < l_3306.o->n; i_3307++) { V m_2757 = l_3306.o->v[i_3307]; (void)m_2757; { V p_2758 = js_call(on1_2699, 2, Vs({ N(0.72f), N((num(m_2757) * 0.55f)) })); (void)p_2758;
(void)b247(idx(p_2758, 0), idx(p_2758, 1), N((0.065f * num(S_1666))), z_2695); } } } } }
return UNDEF;
}
static V w401(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b401(E, (n > 0 ? A[0] : UNDEF))); }
/* body, avatar-draw.js:316 */
static V b399(V B_2683, V L_2684, V T_2685) {
V D_2686 = get(B_2683, W[815], &C[1584]); (void)D_2686;
V skin_2687 = idx(get(get(P_1641, W[675], &C[1585]), W[496], &C[1586]), get(get(get(B_2683, W[814], &C[1587]), W[358], &C[1588]), W[357], &C[1589])); (void)skin_2687;
V q_2688 = get(B_2683, W[811], &C[1590]); (void)q_2688;
if ((((eq(get(B_2683, W[963], &C[1591]), S(W[379]))) || (eq(get(B_2683, W[963], &C[1592]), S(W[383])))) || (tru(get(B_2683, W[824], &C[1593])) && (tru(get(get(B_2683, W[824], &C[1594]), W[379], &C[1595])) || tru(get(get(B_2683, W[824], &C[1596]), W[383], &C[1597])))))) { (void)b380(T_2685, N((float)(0)), N(0.95f), (-0.03f), S(W[903]), 0.16f); }
(void)js_call(L_2684, 2, Vs({ S(W[383]), js_fn(w400, Vs({ T_2685 }), 1) }));
(void)({ auto a_3245 = js_arr(Vs({ b244(js_mcall(T_2685, W[933], M_none, 1, Vs({ N(0.98f) }))), b244(idx(q_2688, get(I_1643, W[851], &C[1605]))) }), 2); auto a_3246 = N(((0.5f * num(get(D_2686, W[810], &C[1606]))) * num(S_1666))); auto a_3247 = b241(skin_2687, N(0.12f)); auto a_3248 = UNDEF; b245(a_3245, a_3246, a_3247, a_3248); });
(void)js_call(L_2684, 2, Vs({ S(W[379]), js_fn(w401, Vs({ T_2685, q_2688, skin_2687, D_2686 }), 4) }));
return UNDEF;
}
static V w399(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b399((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b408(V s_2767, V p_2768) {
return js_add(s_2767, idx(p_2768, 1));
}
static V w408(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b408((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b409(V s_2769, V p_2770) {
return js_add(s_2769, idx(p_2770, 1));
}
static V w409(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b409((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hem, avatar-draw.js:345 */
static V b407(V B_2759) {
V h_2760 = get(B_2759, W[819], &C[1683]); (void)h_2760;
if (((!tru(h_2760) || !tru(get(h_2760, W[703], &C[1684]))) || !tru(get(h_2760, W[315], &C[1685])))) { return UNDEF; }
V c_2761 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2759, W[814], &C[1686]), get(h_2760, W[184], &C[1687]) })); (void)c_2761;
V top_2762 = js_mcall(get(h_2760, W[315], &C[1688]), W[297], M_map, 1, Vs({ at_1669 })); (void)top_2762;
V bot_2763 = js_mcall(get(h_2760, W[703], &C[1689]), W[297], M_map, 1, Vs({ at_1669 })); (void)bot_2763;
(void)b246(b377(js_mcall(top_2762, W[298], M_concat, 1, Vs({ bot_2763 }))), c_2761, N((0.14f * num(S_1666))));
float inside_2764 = ((num(js_mcall(get(h_2760, W[703], &C[1690]), W[930], M_reduce, 2, Vs({ js_fn(w408, nullptr, 0), N((float)(0)) }))) / (float)(8)) - (num(js_mcall(get(h_2760, W[315], &C[1691]), W[930], M_reduce, 2, Vs({ js_fn(w409, nullptr, 0), N((float)(0)) }))) / (float)(8))); (void)inside_2764;
V low_2765 = b377(bot_2763); (void)low_2765;
(void)b246(low_2765, b241(c_2761, N((((inside_2764 < (float)(0))) ? 0.1f : 0.25f))), N((0.06f * num(S_1666))));
V kind_2766 = ((eq(get(h_2760, W[184], &C[1692]), S(W[383]))) ? js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2759, W[814], &C[1693]), S(W[383]) })) : S(W[440])); (void)kind_2766;
if (((eq(kind_2766, S(W[646]))) || (eq(kind_2766, S(W[647]))))) { V col_2771 = ({ auto t_3309 = js_mcall(P_1641, W[33], M_trim, 2, Vs({ get(B_2759, W[814], &C[1694]), S(W[383]) })); tru(t_3309) ? t_3309 : b241(c_2761, N(0.24f)); }); (void)col_2771;
{ int i_2772 = 0; (void)i_2772; for (; ((i_2772 < 8)); i_2772++) { if ((((num(idx(idx(get(h_2760, W[703], &C[1695]), i_2772), 2)) - num(idx(idx(get(B_2759, W[811], &C[1696]), get(I_1643, W[849], &C[1697])), 2))) > (-0.1f)))) { (void)b245(js_arr(Vs({ idx(top_2762, i_2772), idx(bot_2763, i_2772) }), 2), N((((eq(kind_2766, S(W[646]))) ? 0.08f : 0.05f) * num(S_1666))), col_2771, UNDEF); } } } }
return UNDEF;
}
static V w407(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b407((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:347 */
static bool b412(V s_2779) {
return (eq(get(s_2779, W[118], &C[1699]), S(W[897])));
}
static V w412(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b412((n > 0 ? A[0] : UNDEF))); }
/* cape, avatar-draw.js:347 */
static V b411(V B_2775) {
V l_2776 = js_mcall(get(B_2775, W[818], &C[1698]), W[301], M_filter, 1, Vs({ js_fn(w412, nullptr, 0) })); (void)l_2776;
if (!tru(js_len(l_2776))) { return UNDEF; }
V c_2777 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2775, W[814], &C[1700]), S(W[199]) })); (void)c_2777;
V n_2778 = get(idx(l_2776, 0), W[343], &C[1701]); (void)n_2778;
{ int i_2780 = 0; (void)i_2780; for (; (((float)(i_2780) < (js_len(l_2776) - (float)(1)))); i_2780++) { V a_2781 = js_mcall(get(idx(l_2776, i_2780), W[703], &C[1702]), W[297], M_map, 1, Vs({ at_1669 })); (void)a_2781;
V b_2782 = js_mcall(get(idx(l_2776, (i_2780 + 1)), W[703], &C[1703]), W[297], M_map, 1, Vs({ at_1669 })); (void)b_2782;
{ int k_2783 = 0; (void)k_2783; for (; (((float)(k_2783) < num(n_2778))); k_2783++) { (void)b246(js_arr(Vs({ idx(a_2781, k_2783), idx(b_2782, k_2783), idx(b_2782, (k_2783 + 1)), idx(a_2781, (k_2783 + 1)) }), 4), (tru((i_2780 % 2)) ? b241(c_2777, N(0.07f)) : c_2777), N((0.06f * num(S_1666)))); } } } }
return UNDEF;
}
static V w411(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b411((n > 0 ? A[0] : UNDEF))); }
/* q0, avatar-draw.js:346 */
static V b410(V b_2773, V i_2774) {
return idx(get(b_2773, W[811], &C[1707]), i_2774);
}
static V w410(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b410((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* p, avatar-draw.js:351 */
static V b415(V *E, V v_2798) {
return js_mcall(E[0], W[496], M_none, 3, Vs({ v_2798, N((float)(0)), E[1] }));
}
static V w415(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b415(E, (n > 0 ? A[0] : UNDEF))); }
/* flat, avatar-draw.js:351 */
static V b416(V *E, V v_2799, V fn_2800) {
if (((num(idx(get(E[0], W[832], &C[1719]), 2)) < 0.05f))) { return UNDEF; }
V o_2801 = b244(js_call(E[1], 1, Vs({ v_2799 }))); (void)o_2801;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(o_2801, 0), idx(o_2801, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ N(atan2f(num(idx(get(E[0], W[830], &C[1720]), 0)), num(idx(get(E[0], W[830], &C[1721]), 1)))) }));
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ N(((num(S_1666) * num(E[2])) * num(js_call(cl_1651, 3, Vs({ idx(get(E[0], W[87], &C[1722]), 0), N(0.15f), N((float)(1)) }))))), N((num(S_1666) * num(E[2]))) }));
(void)js_call(fn_2800, 0, nullptr);
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w416(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b416(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:352 */
static V b417(V *E) {
{ V l_3313 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3313.t != T_OBJ || l_3313.o->kind != K_ARR) js_bad("for of"); else for (int i_3314 = 0; i_3314 < l_3313.o->n; i_3314++) { V m_2802 = l_3313.o->v[i_3314]; (void)m_2802; { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((num(m_2802) * 0.06f)), N((-0.09f)) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N((num(m_2802) * 0.3f)), N((-0.28f)), N((num(m_2802) * 0.56f)), N((-0.36f)), N((num(m_2802) * 0.54f)), N((-0.08f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((num(m_2802) * 0.5f)), N(0.02f), N((num(m_2802) * 0.54f)), N(0.12f) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N((num(m_2802) * 0.56f)), N(0.38f), N((num(m_2802) * 0.3f)), N(0.28f), N((num(m_2802) * 0.06f)), N(0.09f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], E[0], &C[1723]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); } } }
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[288], M_roundRect, 5, Vs({ N((-0.12f)), N((-0.12f)), N(0.24f), N(0.24f), N(0.08f) }));
set(g_1665, W[264], b241(E[0], N(0.3f)), &C[1724]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w417(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b417(E)); }
/* a function, avatar-draw.js:353 */
static V b418(V *E) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.06f)), N(0.05f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.06f), N(0.05f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.17f), N(0.95f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((float)(0)), N(1.15f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((-0.17f)), N(0.95f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], E[0], &C[1725]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.14f)), N((-0.12f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.14f), N((-0.12f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.07f), N(0.1f) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((-0.07f)), N(0.1f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], b241(E[0], N(0.25f)), &C[1726]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w418(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b418(E)); }
/* loop, avatar-draw.js:354 */
static V b419(V *E, V v0_2803, V v1_2804, float n_2805, float w_2806, V col_2807) {
V o_2808 = js_arr(nullptr, 0); (void)o_2808;
{ int i_2809 = 0; (void)i_2809; for (; (((float)(i_2809) <= n_2805)); i_2809++) { V a_2810 = js_call(mix_1650, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2809) / n_2805)) })); (void)a_2810;
V v_2811 = js_call(mix_1650, 3, Vs({ v0_2803, v1_2804, N(cosf(((num(a_2810) * PI_1652) / (float)(3)))) })); (void)v_2811;
V q_2812 = js_mcall(E[0], W[496], M_none, 3, Vs({ v_2811, N((num(a_2810) * 0.8f)), E[1] })); (void)q_2812;
if (((num(idx(js_call(sub_1645, 2, Vs({ q_2812, js_mcall(E[0], W[933], M_none, 1, Vs({ v_2811 })) })), 2)) > (-0.08f)))) { (void)js_mcall(o_2808, W[270], M_push, 1, Vs({ b244(q_2812) })); } } }
(void)b245(o_2808, N((w_2806 * num(S_1666))), col_2807, UNDEF);
return UNDEF;
}
static V w419(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b419(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:355 */
static V b420(V *E) {
(void)b247(N((float)(0)), N((float)(0)), N(((eq(E[0], S(W[625]))) ? 0.24f : 0.11f)), ((eq(E[0], S(W[625]))) ? S(W[922]) : E[1]));
if ((eq(E[0], S(W[625])))) { (void)b301(0.14f, 0.45f);
set(g_1665, W[264], S(W[970]), &C[1727]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr); }
return UNDEF;
}
static V w420(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b420(E)); }
/* a function, avatar-draw.js:357 */
static V b421(V *E, V q_2820, float i_2821) {
if (((eq(get(q_2820, W[184], &C[1729]), S(W[199]))) && ((num(idx(get(get(get(E[0], W[932], &C[1730]), W[606], &C[1731]), W[832], &C[1732]), 2)) > (-0.2f))))) { (void)b284(q_2820, b241(E[1], N((tru(fmodf(i_2821, (float)(2))) ? 0.12f : (float)(0))))); }
return UNDEF;
}
static V w421(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b421(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, avatar-draw.js:358 */
static V b422(V *E) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.5f)), N((-0.16f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.02f), N(0.5f), N((-0.16f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.06f), N(0.5f) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.58f), N((-0.06f)), N(0.5f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], E[0], &C[1735]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
{ V l_3316 = js_arr(Vs({ js_arr(Vs({ N((-0.2f)), N(0.05f) }), 2), js_arr(Vs({ N(0.2f), N(0.05f) }), 2), js_arr(Vs({ N((float)(0)), N(0.28f) }), 2) }), 3); if (l_3316.t != T_OBJ || l_3316.o->kind != K_ARR) js_bad("for of"); else for (int i_3317 = 0; i_3317 < l_3316.o->n; i_3317++) { V t_3318 = l_3316.o->v[i_3317]; V x_2822 = idx(t_3318, 0); (void)x_2822; V y_2823 = idx(t_3318, 1); (void)y_2823; { (void)b247(x_2822, y_2823, N(0.05f), b242(E[0])); } } }
return UNDEF;
}
static V w422(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b422(E)); }
/* a function, avatar-draw.js:349 */
static V b414(V *E, V b_2787) {
if ((eq(js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2787, W[814], &C[1704]), S(W[199]) })), S(W[627])))) { if (tru(get(E[0], W[245], &C[1705]))) { V c_2796 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2787, W[814], &C[1706]), S(W[199]) })); (void)c_2796;
V l_2797 = js_mcall(js_arr(Vs({ b410(b_2787, get(I_1643, W[852], &C[1708])), js_mcall(E[0], W[933], M_none, 1, Vs({ N(0.94f) })), b410(b_2787, get(I_1643, W[853], &C[1709])) }), 3), W[297], M_map, 1, Vs({ at_1669 })); (void)l_2797;
(void)b245(b250(({ V t_3310 = js_arr(nullptr, 0); js_push_all(t_3310, idx(l_2797, 0)); js_push(t_3310, N((float)(0))); t_3310; }), js_arr(Vs({ idx(idx(l_2797, 1), 0), js_add(idx(idx(l_2797, 1), 1), (0.12f * num(S_1666))), N((float)(0)) }), 3), ({ V t_3311 = js_arr(nullptr, 0); js_push_all(t_3311, idx(l_2797, 2)); js_push(t_3311, N((float)(0))); t_3311; }), (float)(8), 0.4f), N((0.16f * num(S_1666))), c_2796, UNDEF);
(void)b247(idx(idx(l_2797, 1), 0), js_add(idx(idx(l_2797, 1), 1), (0.06f * num(S_1666))), N((0.12f * num(S_1666))), S(W[922])); }
return UNDEF; }
V kind_2788 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2787, W[814], &C[1710]), S(W[199]) })); (void)kind_2788;
V c_2789 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(b_2787, W[814], &C[1711]), S(W[199]) })); (void)c_2789;
V s_2790 = b280(num(get(get(get(b_2787, W[814], &C[1712]), W[199], &C[1713]), W[26], &C[1714]))); (void)s_2790;
V F_2791 = get(get(E[0], W[932], &C[1715]), W[606], &C[1716]); (void)F_2791;
if ((eq(kind_2788, S(W[373])))) { return UNDEF; }
V fat_2792 = js_add(({ auto t_3312 = get(idx(SHIRT_1720, js_mcall(P_1641, W[25], M_none, 2, Vs({ get(b_2787, W[814], &C[1717]), S(W[379]) }))), W[905], &C[1718]); tru(t_3312) ? t_3312 : N((float)(0)); }), 0.06f); (void)fat_2792;
V p_2793 = js_fn(w415, Vs({ E[0], fat_2792 }), 2); (void)p_2793;
V flat_2794 = js_fn(w416, Vs({ F_2791, p_2793, s_2790 }), 3); (void)flat_2794;
if ((eq(kind_2788, S(W[382])))) { (void)js_call(flat_2794, 2, Vs({ N(0.93f), js_fn(w417, Vs({ c_2789 }), 1) })); }
if ((eq(kind_2788, S(W[622])))) { (void)js_call(flat_2794, 2, Vs({ N(0.93f), js_fn(w418, Vs({ c_2789 }), 1) })); }
V loop_2795 = js_fn(w419, Vs({ E[0], fat_2792 }), 2); (void)loop_2795;
if (((eq(kind_2788, S(W[624]))) || (eq(kind_2788, S(W[625]))))) { (void)js_call(loop_2795, 5, Vs({ N(1.04f), N(((eq(kind_2788, S(W[625]))) ? 0.52f : 0.78f)), N((float)(12)), N(((eq(kind_2788, S(W[625]))) ? 0.1f : 0.06f)), ((eq(kind_2788, S(W[625]))) ? c_2789 : S(W[922])) }));
(void)js_call(flat_2794, 2, Vs({ N(((eq(kind_2788, S(W[625]))) ? 0.48f : 0.74f)), js_fn(w420, Vs({ kind_2788, c_2789 }), 2) })); }
if (((eq(kind_2788, S(W[599]))) || (eq(kind_2788, S(W[628]))))) { { int i_2813 = 0; (void)i_2813; for (; ((i_2813 < 13)); i_2813++) { V a_2814 = js_call(mix_1650, 3, Vs({ N((-1.7f)), N(1.7f), N(((float)(i_2813) / (float)(12))) })); (void)a_2814;
V q_2815 = js_mcall(E[0], W[496], M_none, 3, Vs({ js_call(mix_1650, 3, Vs({ N(1.04f), N(0.56f), N(powr(cosf((((num(a_2814) / 1.7f) * PI_1652) / (float)(2))), 0.8f)) })), N((num(a_2814) * 0.75f)), fat_2792 })); (void)q_2815;
V o_2816 = b244(q_2815); (void)o_2816;
if (((num(idx(js_call(sub_1645, 2, Vs({ q_2815, js_mcall(E[0], W[933], M_none, 1, Vs({ N(0.8f) })) })), 2)) < (-0.1f)))) { continue; }
if ((eq(kind_2788, S(W[628])))) { (void)b247(idx(o_2816, 0), idx(o_2816, 1), N(((0.085f * num(s_2790)) * num(S_1666))), c_2789); } else { float k_2817 = ((0.13f * num(s_2790)) * num(S_1666)); (void)k_2817;
{ int j_2818 = 0; (void)j_2818; for (; ((j_2818 < 5)); j_2818++) { (void)b247(js_add(idx(o_2816, 0), ((cosf(((float)(j_2818) * 1.257f)) * k_2817) * 0.75f)), js_add(idx(o_2816, 1), ((sinf(((float)(j_2818) * 1.257f)) * k_2817) * 0.75f)), N((k_2817 * 0.6f)), (tru((i_2813 % 2)) ? c_2789 : b238(c_2789, PALE_1657, N(0.5f)))); } }
(void)b247(idx(o_2816, 0), idx(o_2816, 1), N((k_2817 * 0.5f)), S(W[491])); } } } }
if ((eq(kind_2788, S(W[623])))) { (void)js_mcall(get(b_2787, W[818], &C[1728]), W[255], M_forEach, 1, Vs({ js_fn(w421, Vs({ E[0], c_2789 }), 2) }));
V y_2819 = b244(js_mcall(E[0], W[933], M_none, 1, Vs({ N(1.f) }))); (void)y_2819;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(y_2819, 0), idx(y_2819, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ N(atan2f(num(idx(get(F_2791, W[830], &C[1733]), 0)), num(idx(get(F_2791, W[830], &C[1734]), 1)))) }));
(void)b248(N((float)(0)), N(((-0.06f) * num(S_1666))), N(((0.6f * powr(num(s_2790), 0.5f)) * num(S_1666))), N(((0.27f * powr(num(s_2790), 0.5f)) * num(S_1666))), N((float)(0)), c_2789);
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr); }
if ((eq(kind_2788, S(W[626])))) { (void)js_call(flat_2794, 2, Vs({ N(0.94f), js_fn(w422, Vs({ c_2789 }), 1) })); }
return UNDEF;
}
static V w414(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b414(E, (n > 0 ? A[0] : UNDEF))); }
/* tie, avatar-draw.js:348 */
static V b413(V B_2784, V L_2785, V T_2786) {
(void)js_call(L_2785, 2, Vs({ S(W[199]), js_fn(w414, Vs({ T_2786 }), 1) }));
return UNDEF;
}
static V w413(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b413((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* P1, avatar-draw.js:363 */
static V b424(V *E, float k_2838) {
return b244(js_call(add_1644, 3, Vs({ E[0], E[1], N((k_2838 * num(E[2]))) })));
}
static V w424(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b424(E, (n > 0 ? num(A[0]) : NAN))); }
/* turned, avatar-draw.js:363 */
static V b425(V *E, V k_2839, V fn_2840) {
V o_2841 = js_call(E[0], 1, Vs({ k_2839 })); (void)o_2841;
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(o_2841, 0), idx(o_2841, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ N(num(E[1])) }));
(void)js_mcall(g_1665, W[330], M_scale, 2, Vs({ N(num(E[2])), N(num(E[2])) }));
(void)js_call(fn_2840, 0, nullptr);
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w425(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b425(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:364 */
static bool b426(V v_2846) {
return (eq(get(v_2846, W[184], &C[1747]), S(W[390])));
}
static V w426(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b426((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:365 */
static V b427(V *E) {
(void)b301(0.34f, 0.45f);
set(g_1665, W[264], E[0], &C[1751]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w427(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b427(E)); }
/* a function, avatar-draw.js:366 */
static V b428(V *E) {
{ int i_2849 = 0; (void)i_2849; for (; ((i_2849 < 6)); i_2849++) { (void)b247(N((cosf(((float)(i_2849) * 1.047f)) * 0.22f)), N((sinf(((float)(i_2849) * 1.047f)) * 0.22f)), N(0.16f), E[0]); } }
(void)b247(N((float)(0)), N((float)(0)), N(0.15f), S(W[491]));
return UNDEF;
}
static V w428(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b428(E)); }
/* a function, avatar-draw.js:366 */
static V b429(V *E) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((-0.22f)), N((-0.3f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(0.22f), N((-0.3f)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((float)(0)), N(0.35f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], S(W[971]), &C[1752]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)b247(N((float)(0)), N((-0.42f)), N(0.28f), E[0]);
(void)b247(N((float)(0)), N((-0.72f)), N(0.2f), b238(E[0], PALE_1657, N(0.55f)));
return UNDEF;
}
static V w429(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b429(E)); }
/* a function, avatar-draw.js:367 */
static V b430(V *E) {
float w_2850 = (sinf((num(({ auto t_3319 = get(E[0], W[253], &C[1753]); tru(t_3319) ? t_3319 : N((float)(0)); })) * (float)(7))) * 0.08f); (void)w_2850;
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((float)(0)), N((float)(0)) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N(0.4f), N(((-0.16f) + w_2850)), N(0.7f), N((0.16f - w_2850)), N(1.1f), N(w_2850) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(1.1f), N((0.68f + w_2850)) }));
(void)js_mcall(g_1665, W[325], M_bezierCurveTo, 6, Vs({ N(0.7f), N((0.84f - w_2850)), N(0.4f), N((0.52f + w_2850)), N((float)(0)), N(0.68f) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], E[1], &C[1754]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
return UNDEF;
}
static V w430(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b430(E)); }
/* a function, avatar-draw.js:368 */
static V b431(V *E) {
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[258], M_arc, 5, Vs({ N((float)(0)), N(0.55f), N(1.25f), N(PI_1652), N(TAU_1653) }));
{ int i_2851 = 0; (void)i_2851; for (; ((i_2851 < 4)); i_2851++) { (void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N(((1.25f - 0.3125f) - ((float)(i_2851) * 0.625f))), N(0.32f), N((0.625f - ((float)(i_2851) * 0.625f))), N(0.55f) })); } }
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], E[0], &C[1755]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
{ V l_3320 = js_arr(Vs({ N((-0.31f)), N(0.31f) }), 2); if (l_3320.t != T_OBJ || l_3320.o->kind != K_ARR) js_bad("for of"); else for (int i_3321 = 0; i_3321 < l_3320.o->n; i_3321++) { V x_2852 = l_3320.o->v[i_3321]; (void)x_2852; { (void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((float)(0)), N((-0.7f)) }));
(void)js_mcall(g_1665, W[283], M_quadraticCurveTo, 4, Vs({ N((num(x_2852) * 1.9f)), N((-0.3f)), N((num(x_2852) * (float)(2))), N(0.52f) }));
set(g_1665, W[263], val(0.04f), &C[1756]);
set(g_1665, W[265], b241(E[0], N(0.25f)), &C[1757]);
(void)js_mcall(g_1665, W[267], M_stroke, 0, nullptr); } } }
return UNDEF;
}
static V w431(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b431(E)); }
/* hold, avatar-draw.js:362 */
static V b423(V B_2824) {
V kind_2825 = js_mcall(P_1641, W[25], M_none, 2, Vs({ get(B_2824, W[814], &C[1736]), S(W[390]) })); (void)kind_2825;
if ((eq(kind_2825, S(W[373])))) { return UNDEF; }
V c_2826 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2824, W[814], &C[1737]), S(W[390]) })); (void)c_2826;
float s_2827 = (1.25f * num(b280(num(get(get(get(B_2824, W[814], &C[1738]), W[390], &C[1739]), W[26], &C[1740]))))); (void)s_2827;
V q_2828 = get(B_2824, W[811], &C[1741]); (void)q_2828;
V F_2829 = get(js_mcall(B_2824, W[848], M_none, 0, nullptr), W[606], &C[1742]); (void)F_2829;
V h_2830 = idx(q_2828, get(I_1643, W[857], &C[1743])); (void)h_2830;
V e_2831 = js_call(unit_1647, 1, Vs({ js_call(sub_1645, 2, Vs({ h_2830, idx(q_2828, get(I_1643, W[855], &C[1744])) })) })); (void)e_2831;
V up_2832 = js_call(unit_1647, 1, Vs({ js_call(add_1644, 3, Vs({ js_call(add_1644, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2829, W[830], &C[1745]), N(0.9f) })), e_2831, N(0.35f) })) })); (void)up_2832;
V P1_2833 = js_fn(w424, Vs({ h_2830, up_2832, val(s_2827) }), 3); (void)P1_2833;
V a_2834 = js_call(P1_2833, 1, Vs({ N((float)(0)) })); (void)a_2834;
float z_2835 = atan2f((num(idx(js_call(P1_2833, 1, Vs({ N((float)(1)) })), 0)) - num(idx(a_2834, 0))), (num(idx(a_2834, 1)) - num(idx(js_call(P1_2833, 1, Vs({ N((float)(1)) })), 1)))); (void)z_2835;
float K_2836 = (num(S_1666) * s_2827); (void)K_2836;
V turned_2837 = js_fn(w425, Vs({ P1_2833, val(z_2835), val(K_2836) }), 3); (void)turned_2837;
if ((eq(kind_2825, S(W[662])))) { V t_2842 = js_mcall(get(B_2824, W[818], &C[1746]), W[359], M_find, 1, Vs({ js_fn(w426, nullptr, 0) })); (void)t_2842;
if ((!tru(t_2842) || !tru(get(t_2842, W[703], &C[1748])))) { return UNDEF; }
V p_2843 = js_mcall(get(t_2842, W[703], &C[1749]), W[297], M_map, 1, Vs({ at_1669 })); (void)p_2843;
V o_2844 = idx(p_2843, (js_len(p_2843) - (float)(1))); (void)o_2844;
V d_2845 = idx(p_2843, (js_len(p_2843) - (float)(2))); (void)d_2845;
(void)b245(p_2843, N((0.045f * num(S_1666))), DARK_1655, UNDEF);
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ idx(o_2844, 0), idx(o_2844, 1) }));
(void)js_mcall(g_1665, W[329], M_rotate, 1, Vs({ N(atan2f((num(idx(o_2844, 0)) - num(idx(d_2845, 0))), (num(idx(d_2845, 1)) - num(idx(o_2844, 1))))) }));
(void)b248(N((float)(0)), N(((-0.75f) * K_2836)), N((0.68f * K_2836)), N((0.82f * K_2836)), N((float)(0)), c_2826);
(void)js_mcall(g_1665, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_1665, W[257], M_moveTo, 2, Vs({ N((float)(0)), N(((-0.02f) * K_2836)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N(((-0.12f) * K_2836)), N((0.12f * K_2836)) }));
(void)js_mcall(g_1665, W[272], M_lineTo, 2, Vs({ N((0.12f * K_2836)), N((0.12f * K_2836)) }));
(void)js_mcall(g_1665, W[266], M_closePath, 0, nullptr);
set(g_1665, W[264], c_2826, &C[1750]);
(void)js_mcall(g_1665, W[180], M_fill, 0, nullptr);
(void)b248(N(((-0.26f) * K_2836)), N(((-1.02f) * K_2836)), N((0.11f * K_2836)), N((0.2f * K_2836)), N(0.5f), b238(c_2826, PALE_1657, N(0.6f)));
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF; }
if ((eq(kind_2825, S(W[663])))) { (void)b245(js_arr(Vs({ js_call(P1_2833, 1, Vs({ N((-0.15f)) })), js_call(P1_2833, 1, Vs({ N(0.6f) })) }), 2), N((0.17f * K_2836)), DARK_1655, UNDEF);
V o_2847 = js_call(P1_2833, 1, Vs({ N(0.8f) })); (void)o_2847;
(void)b247(idx(o_2847, 0), idx(o_2847, 1), N((0.23f * K_2836)), c_2826); }
if ((eq(kind_2825, S(W[666])))) { (void)b245(js_arr(Vs({ js_call(P1_2833, 1, Vs({ N((-0.2f)) })), js_call(P1_2833, 1, Vs({ N(0.95f) })) }), 2), N((0.1f * K_2836)), DARK_1655, UNDEF);
(void)js_call(turned_2837, 2, Vs({ N(1.15f), js_fn(w427, Vs({ c_2826 }), 1) })); }
if ((eq(kind_2825, S(W[665])))) { V o_2848 = js_call(P1_2833, 1, Vs({ N(0.5f) })); (void)o_2848;
(void)b247(idx(o_2848, 0), idx(o_2848, 1), N((0.38f * K_2836)), c_2826);
(void)b247(N((num(idx(o_2848, 0)) - (0.12f * K_2836))), N((num(idx(o_2848, 1)) - (0.13f * K_2836))), N((0.09f * K_2836)), b238(c_2826, PALE_1657, N(0.6f))); }
if ((eq(kind_2825, S(W[664])))) { (void)b245(js_arr(Vs({ js_call(P1_2833, 1, Vs({ N((-0.35f)) })), js_call(P1_2833, 1, Vs({ N(0.75f) })) }), 2), N((0.08f * K_2836)), S(W[489]), UNDEF);
(void)js_call(turned_2837, 2, Vs({ N(0.9f), js_fn(w428, Vs({ c_2826 }), 1) })); }
if ((eq(kind_2825, S(W[669])))) { (void)js_call(turned_2837, 2, Vs({ N(0.42f), js_fn(w429, Vs({ c_2826 }), 1) })); }
if ((eq(kind_2825, S(W[667])))) { (void)b245(js_arr(Vs({ js_call(P1_2833, 1, Vs({ N((-0.3f)) })), js_call(P1_2833, 1, Vs({ N(1.7f) })) }), 2), N((0.08f * K_2836)), DARK_1655, UNDEF);
(void)js_call(turned_2837, 2, Vs({ N(1.68f), js_fn(w430, Vs({ B_2824, c_2826 }), 2) })); }
if ((eq(kind_2825, S(W[668])))) { (void)b245(js_arr(Vs({ js_call(P1_2833, 1, Vs({ N((-0.25f)) })), js_call(P1_2833, 1, Vs({ N(1.75f) })) }), 2), N((0.08f * K_2836)), DARK_1655, UNDEF);
(void)js_call(turned_2837, 2, Vs({ N(1.75f), js_fn(w431, Vs({ c_2826 }), 1) })); }
return UNDEF;
}
static V w423(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b423((n > 0 ? A[0] : UNDEF))); }
/* L, avatar-draw.js:375 */
static V b433(V *E, V part_2876, V fn_2877) {
if ((tru(get(E[0], W[824], &C[1774])) && tru(idx(get(E[0], W[824], &C[1775]), part_2876)))) { return UNDEF; }
if ((!tru(E[1]) || (!eq(get(E[2], W[184], &C[1776]), part_2876)))) { return js_call(fn_2877, 1, Vs({ E[0] })); }
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ N((float)(0)), get(E[2], W[974], &C[1777]) }));
(void)js_call(fn_2877, 1, Vs({ E[0] }));
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
(void)js_mcall(g_1665, W[328], M_translate, 2, Vs({ N((float)(0)), N((num(get(E[2], W[974], &C[1778])) - (sgn(num(({ auto t_3325 = get(E[2], W[974], &C[1779]); tru(t_3325) ? t_3325 : N((float)(1)); }))) * num(get(E[2], W[215], &C[1780]))))) }));
(void)js_call(fn_2877, 1, Vs({ get(E[2], W[973], &C[1781]) }));
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w433(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b433(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* front, avatar-draw.js:376 */
static bool b434(V *E, V m_2878) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1643, W[856], &C[1788]), m_2878)), 2), idx(idx(E[0], js_add(get(I_1643, W[854], &C[1789]), m_2878)), 2))) / (float)(2)) > (num(js_call(mix_1650, 3, Vs({ E[1], E[2], N(0.4f) }))) - 0.12f)));
}
static V w434(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b434(E, (n > 0 ? A[0] : UNDEF))); }
/* high, avatar-draw.js:376 */
static bool b435(V *E, V m_2879) {
return ((num(idx(idx(E[0], js_add(get(I_1643, W[856], &C[1790]), m_2879)), 2)) > num(js_add(idx(idx(E[0], get(I_1643, W[851], &C[1791])), 2), (0.35f * num(get(get(E[1], W[815], &C[1792]), W[510], &C[1793])))))));
}
static V w435(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b435(E, (n > 0 ? A[0] : UNDEF))); }
/* fore, avatar-draw.js:376 */
static bool b436(V *E, V m_2880) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1643, W[860], &C[1794]), m_2880)), 2), idx(idx(E[0], js_add(get(I_1643, W[862], &C[1795]), m_2880)), 2))) / (float)(2)) > num(js_add(E[1], 0.75f))));
}
static V w436(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b436(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:117 */
static V b299(V *E, V s_2109, float i_2110) {
if (((eq(get(s_2109, W[184], &C[1807]), S(W[174]))) && (eq(B((!!tru(get(s_2109, W[245], &C[1808])))), E[0])))) { (void)b284(s_2109, (((eq(get(s_2109, W[118], &C[1809]), S(W[895]))) && tru(fmodf(i_2110, (float)(2)))) ? b241(E[1], N(0.1f)) : E[1])); }
return UNDEF;
}
static V w299(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b299(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* locks, avatar-draw.js:117 */
static V b298(V B_2106, V front_2107) {
V c_2108 = js_mcall(P_1641, W[32], M_none, 2, Vs({ get(B_2106, W[814], &C[1805]), S(W[174]) })); (void)c_2108;
(void)js_mcall(get(B_2106, W[818], &C[1806]), W[255], M_forEach, 1, Vs({ js_fn(w299, Vs({ front_2107, c_2108 }), 2) }));
return UNDEF;
}
static V w298(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b298((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b438(V b_2883) {
(void)b298(b_2883, B(false));
return UNDEF;
}
static V w438(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b438((n > 0 ? A[0] : UNDEF))); }
/* hangBack, avatar-draw.js:378 */
static V b437(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[174]), js_fn(w438, nullptr, 0) }));
return UNDEF;
}
static V w437(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b437(E)); }
/* a function, avatar-draw.js:378 */
static V b441(V *E, V s_2885) {
if ((eq(get(s_2885, W[184], &C[1811]), S(W[375])))) { (void)b284(s_2885, js_mcall(P_1641, W[32], M_none, 2, Vs({ get(E[0], W[814], &C[1812]), S(W[375]) }))); }
return UNDEF;
}
static V w441(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b441(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b440(V b_2884) {
return js_mcall(get(b_2884, W[818], &C[1810]), W[255], M_forEach, 1, Vs({ js_fn(w441, Vs({ b_2884 }), 1) }));
}
static V w440(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b440((n > 0 ? A[0] : UNDEF))); }
/* wires, avatar-draw.js:378 */
static V b439(V *E) {
return js_call(E[0], 2, Vs({ S(W[375]), js_fn(w440, nullptr, 0) }));
}
static V w439(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b439(E)); }
/* a function, avatar-draw.js:380 */
static V b443(V *E, V b_2887) {
return b344(b_2887, E[0], B(true));
}
static V w443(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b443(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b444(V *E, V b_2888) {
return b289(b_2888, E[0], B(true));
}
static V w444(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b444(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b445(V *E, V b_2889) {
return b338(b_2889, E[0], B(true));
}
static V w445(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b445(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b446(V *E, V b_2891) {
return b318(b_2891, E[0], num(E[1]), B(false));
}
static V w446(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b446(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b447(V *E, V b_2894) {
return b289(b_2894, E[0], B(false));
}
static V w447(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b447(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b448(V *E, V b_2896) {
return b318(b_2896, E[0], num(E[1]), B(true));
}
static V w448(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b448(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b449(V *E, V b_2897) {
return b319(b_2897, E[0]);
}
static V w449(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b449(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b450(V b_2898) {
return b298(b_2898, B(true));
}
static V w450(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b450((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b451(V b_2899) {

return UNDEF;
}
static V w451(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b451((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b452(V *E, V b_2900) {
return b338(b_2900, E[0], B(false));
}
static V w452(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b452(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b453(V *E, V b_2901) {
return b344(b_2901, E[0], B(false));
}
static V w453(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b453(E, (n > 0 ? A[0] : UNDEF))); }
/* head, avatar-draw.js:379 */
static V b442(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[173]), js_fn(w443, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[174]), js_fn(w444, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[375]), js_fn(w445, Vs({ E[1] }), 1) }));
{ V l_3326 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3326.t != T_OBJ || l_3326.o->kind != K_ARR) js_bad("for of"); else for (int i_3327 = 0; i_3327 < l_3326.o->n; i_3327++) { V m_2890 = l_3326.o->v[i_3327]; (void)m_2890; { (void)js_call(E[0], 2, Vs({ S(W[175]), js_fn(w446, Vs({ E[1], m_2890 }), 2) })); } } }
V o_2886 = js_arr(nullptr, 0); (void)o_2886;
{ int i_2892 = 0; (void)i_2892; for (; ((i_2892 < 40)); i_2892++) { float a_2893 = (((float)(i_2892) / (float)(40)) * TAU_1653); (void)a_2893;
(void)js_mcall(o_2886, W[270], M_push, 1, Vs({ js_mcall(E[1], W[882], M_none, 2, Vs({ N(cosf(a_2893)), N(sinf(a_2893)) })) })); } }
(void)b246(o_2886, idx(get(get(P_1641, W[675], &C[1813]), W[496], &C[1814]), get(get(get(E[2], W[814], &C[1815]), W[358], &C[1816]), W[357], &C[1817])), UNDEF);
if (((tru(E[3])) || ((num(idx(get(E[1], W[832], &C[1818]), 2)) > (-0.45f))))) { (void)b327(E[2], E[0]); }
(void)js_call(E[0], 2, Vs({ S(W[174]), js_fn(w447, Vs({ E[1] }), 1) }));
{ V l_3329 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3329.t != T_OBJ || l_3329.o->kind != K_ARR) js_bad("for of"); else for (int i_3330 = 0; i_3330 < l_3329.o->n; i_3330++) { V m_2895 = l_3329.o->v[i_3330]; (void)m_2895; { (void)js_call(E[0], 2, Vs({ S(W[175]), js_fn(w448, Vs({ E[1], m_2895 }), 2) })); } } }
(void)js_call(E[0], 2, Vs({ S(W[374]), js_fn(w449, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[174]), js_fn(w450, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[173]), js_fn(w451, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[375]), js_fn(w452, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[173]), js_fn(w453, Vs({ E[1] }), 1) }));
return UNDEF;
}
static V w442(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b442(E)); }
/* a function, avatar-draw.js:386 */
static V b454(V b_2904) {
if ((tru(get(b_2904, W[819], &C[1829])) && (eq(get(get(b_2904, W[819], &C[1830]), W[184], &C[1831]), S(W[379]))))) { (void)b407(b_2904); }
return UNDEF;
}
static V w454(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b454((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:386 */
static V b455(V b_2905) {
if ((tru(get(b_2905, W[819], &C[1832])) && (eq(get(get(b_2905, W[819], &C[1833]), W[184], &C[1834]), S(W[383]))))) { (void)b407(b_2905); }
return UNDEF;
}
static V w455(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b455((n > 0 ? A[0] : UNDEF))); }
/* draw, avatar-draw.js:373 */
static V b432(V ctx_2853, V B_2854, V cam_2855, V slide_2856) {
g_1665 = ctx_2853;
S_1666 = get(cam_2855, W[972], &C[1758]);
ox_1667 = get(cam_2855, W[219], &C[1759]);
oy_1668 = get(cam_2855, W[89], &C[1760]);
(void)js_mcall(g_1665, W[259], M_save, 0, nullptr);
set(g_1665, W[262], ({ auto t_3323 = S(W[260]); set(g_1665, W[261], t_3323, &C[1761]); t_3323; }), &C[1762]);
V q_2857 = get(B_2854, W[811], &C[1763]); (void)q_2857;
V two_2858 = ({ auto t_3324 = slide_2856; tru(t_3324) ? get(slide_2856, W[973], &C[1764]) : t_3324; }); (void)two_2858;
set(B_2854, W[510], b255(B_2854), &C[1765]);
if (tru(two_2858)) { set(get(slide_2856, W[973], &C[1767]), W[811], get(B_2854, W[811], &C[1766]), &C[1768]);
set(get(slide_2856, W[973], &C[1770]), W[510], get(B_2854, W[510], &C[1769]), &C[1771]); }
set(B_2854, W[963], (tru(two_2858) ? get(slide_2856, W[184], &C[1772]) : NUL_()), &C[1773]);
V L_2859 = js_fn(w433, Vs({ B_2854, two_2858, slide_2856 }), 3); (void)L_2859;
V H_2860 = get(B_2854, W[510], &C[1782]); (void)H_2860;
V T_2861 = b369(B_2854); (void)T_2861;
V F_2862 = get(T_2861, W[932], &C[1783]); (void)F_2862;
bool facing_2863 = (num(idx(get(get(F_2862, W[510], &C[1784]), W[832], &C[1785]), 2)) >= (-0.08f)); (void)facing_2863;
V chestZ_2864 = idx(idx(q_2857, get(I_1643, W[850], &C[1786])), 2); (void)chestZ_2864;
V hipZ_2865 = idx(idx(q_2857, get(I_1643, W[849], &C[1787])), 2); (void)hipZ_2865;
V front_2866 = js_fn(w434, Vs({ q_2857, chestZ_2864, hipZ_2865 }), 3); (void)front_2866;
V high_2867 = js_fn(w435, Vs({ q_2857, B_2854 }), 2); (void)high_2867;
V fore_2868 = js_fn(w436, Vs({ q_2857, hipZ_2865 }), 2); (void)fore_2868;
if ((!eq(get(cam_2855, W[66], &C[1796]), N((float)(0))))) { V x_2881 = js_add(ox_1667, ((num(js_add(idx(idx(q_2857, get(I_1643, W[849], &C[1797])), 0), (num(js_add(idx(idx(q_2857, get(I_1643, W[862], &C[1798])), 0), idx(idx(q_2857, get(I_1643, W[863], &C[1799])), 0))) / (float)(2)))) / (float)(2)) * num(S_1666))); (void)x_2881;
V h_2882 = js_call(cl_1651, 3, Vs({ N(((float)(1) - (mn(mn(num(idx(idx(q_2857, get(I_1643, W[862], &C[1800])), 1)), num(idx(idx(q_2857, get(I_1643, W[863], &C[1801])), 1))), num(idx(idx(q_2857, get(I_1643, W[849], &C[1802])), 1))) / (float)(5)))), N(0.25f), N((float)(1)) })); (void)h_2882;
set(g_1665, W[279], val(0.16f), &C[1803]);
(void)b248(x_2881, js_add(oy_1668, (0.06f * num(S_1666))), N(((1.7f * num(h_2882)) * num(S_1666))), N(((0.34f * num(h_2882)) * num(S_1666))), N((float)(0)), DARK_1655);
set(g_1665, W[279], val(1), &C[1804]); }
V hangBack_2869 = js_fn(w437, Vs({ L_2859 }), 1); (void)hangBack_2869;
V wires_2870 = js_fn(w439, Vs({ L_2859 }), 1); (void)wires_2870;
V head_2871 = js_fn(w442, Vs({ L_2859, H_2860, B_2854, val(facing_2863) }), 4); (void)head_2871;
bool body0_2872 = (num(idx(get(get(F_2862, W[606], &C[1819]), W[832], &C[1820]), 2)) >= (float)(0)); (void)body0_2872;
if ((body0_2872)) { (void)js_call(L_2859, 2, Vs({ S(W[199]), cape_1731 })); }
if ((facing_2863)) { (void)js_call(hangBack_2869, 0, nullptr); }
bool low_2873 = (num(idx(idx(q_2857, get(I_1643, W[851], &C[1821])), 2)) < (num(chestZ_2864) - 0.5f)); (void)low_2873;
V order_2874 = (((num(js_add(idx(idx(q_2857, get(I_1643, W[860], &C[1822])), 2), idx(idx(q_2857, get(I_1643, W[862], &C[1823])), 2))) < num(js_add(idx(idx(q_2857, get(I_1643, W[861], &C[1824])), 2), idx(idx(q_2857, get(I_1643, W[863], &C[1825])), 2))))) ? js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2) : js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2)); (void)order_2874;
if ((low_2873)) { (void)js_call(head_2871, 0, nullptr); }
{ V l_3332 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3332.t != T_OBJ || l_3332.o->kind != K_ARR) js_bad("for of"); else for (int i_3333 = 0; i_3333 < l_3332.o->n; i_3333++) { V m_2902 = l_3332.o->v[i_3333]; (void)m_2902; { if (!tru(js_call(front_2866, 1, Vs({ m_2902 })))) { if (tru(m_2902)) { (void)js_call(L_2859, 2, Vs({ S(W[390]), hold_1733 })); }
(void)b393(B_2854, m_2902, L_2859, B(true)); } } } }
V farLeg_2875 = (((fabsf(num(idx(get(get(F_2862, W[807], &C[1826]), W[87], &C[1827]), 0))) < 0.8f)) ? idx(order_2874, 0) : N((float)((-1)))); (void)farLeg_2875;
{ V l_3335 = order_2874; if (l_3335.t != T_OBJ || l_3335.o->kind != K_ARR) js_bad("for of"); else for (int i_3336 = 0; i_3336 < l_3335.o->n; i_3336++) { V m_2903 = l_3335.o->v[i_3336]; (void)m_2903; { if (!tru(js_call(fore_2868, 1, Vs({ m_2903 })))) { (void)b382(B_2854, m_2903, L_2859, B(eq(m_2903, farLeg_2875))); } } } }
if ((!eq(idx(idx(q_2857, get(I_1643, W[849], &C[1828])), 1), UNDEF))) { (void)js_call(L_2859, 2, Vs({ S(W[379]), js_fn(w454, nullptr, 0) })); }
(void)js_call(L_2859, 2, Vs({ S(W[383]), js_fn(w455, nullptr, 0) }));
(void)b399(B_2854, L_2859, T_2861);
{ V l_3338 = order_2874; if (l_3338.t != T_OBJ || l_3338.o->kind != K_ARR) js_bad("for of"); else for (int i_3339 = 0; i_3339 < l_3338.o->n; i_3339++) { V m_2906 = l_3338.o->v[i_3339]; (void)m_2906; { if (tru(js_call(fore_2868, 1, Vs({ m_2906 })))) { (void)b382(B_2854, m_2906, L_2859, B(eq(m_2906, farLeg_2875))); } } } }
(void)b413(B_2854, L_2859, T_2861);
(void)js_call(wires_2870, 0, nullptr);
if (!(body0_2872)) { (void)js_call(L_2859, 2, Vs({ S(W[199]), cape_1731 })); }
{ V l_3341 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3341.t != T_OBJ || l_3341.o->kind != K_ARR) js_bad("for of"); else for (int i_3342 = 0; i_3342 < l_3341.o->n; i_3342++) { V m_2907 = l_3341.o->v[i_3342]; (void)m_2907; { if ((tru(js_call(front_2866, 1, Vs({ m_2907 }))) && !tru(js_call(high_2867, 1, Vs({ m_2907 }))))) { if (tru(m_2907)) { (void)js_call(L_2859, 2, Vs({ S(W[390]), hold_1733 })); }
(void)b393(B_2854, m_2907, L_2859, B(false)); } } } }
if (!(low_2873)) { (void)js_call(head_2871, 0, nullptr); }
if (!(facing_2863)) { (void)js_call(hangBack_2869, 0, nullptr); }
{ V l_3344 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3344.t != T_OBJ || l_3344.o->kind != K_ARR) js_bad("for of"); else for (int i_3345 = 0; i_3345 < l_3344.o->n; i_3345++) { V m_2908 = l_3344.o->v[i_3345]; (void)m_2908; { if ((tru(js_call(front_2866, 1, Vs({ m_2908 }))) && tru(js_call(high_2867, 1, Vs({ m_2908 }))))) { if (tru(m_2908)) { (void)js_call(L_2859, 2, Vs({ S(W[390]), hold_1733 })); }
(void)b393(B_2854, m_2908, L_2859, B(false)); } } } }
(void)js_mcall(g_1665, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w432(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b432((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* camera, avatar-draw.js:390 */
static V b456(V B_2909, V view_2910, float R_2911, float cx_2912, V cy_2913, float follow_2914) {
V D_2915 = get(B_2909, W[815], &C[1835]); (void)D_2915;
V q_2916 = get(B_2909, W[811], &C[1836]); (void)q_2916;
V all_2917 = js_mcall(Y_1642, W[869], M_none, 1, Vs({ D_2915 })); (void)all_2917;
V t_3347 = view_2910; V what_2918 = idx(t_3347, 0); (void)what_2918; V r_2919 = idx(t_3347, 1); (void)r_2919;
V k_2920 = get(D_2915, W[510], &C[1837]); (void)k_2920;
V y_2921 = UNDEF; (void)y_2921;
V x_2922 = val(0); (void)x_2922;
V S0_2923 = UNDEF; (void)S0_2923;
V hd_2924 = (tru(q_2916) ? idx(q_2916, get(I_1643, W[851], &C[1838])) : js_arr(Vs({ N((float)(0)), N((num(all_2917) - num(k_2920))), N((float)(0)) }), 3)); (void)hd_2924;
if ((eq(what_2918, S(W[504])))) { float h_2925 = (mx(6.4f, num(js_call(mix_1650, 3, Vs({ N(7.4f), all_2917, N(0.62f) })))) + 0.5f); (void)h_2925;
S0_2923 = val(((((float)(2) * R_2911) * 0.8f) / h_2925));
return js_objlit(KT[285], Vs({ S0_2923, N((cx_2912 - (((num(idx(idx(q_2916, get(I_1643, W[849], &C[1839])), 0)) * 0.35f) * follow_2914) * num(S0_2923)))), js_add(cy_2913, (R_2911 * 0.8f)) }), 3); }
if ((((eq(what_2918, S(W[510]))) || (eq(what_2918, S(W[174])))) || (eq(what_2918, S(W[173]))))) { S0_2923 = val(((R_2911 * 0.72f) / (num(r_2919) * num(k_2920))));
y_2921 = js_add(idx(hd_2924, 1), (((eq(what_2918, S(W[173]))) ? 0.55f : ((eq(what_2918, S(W[174]))) ? 0.18f : (float)(0))) * num(k_2920)));
x_2922 = idx(hd_2924, 0);
V z_2926 = idx(hd_2924, 2); (void)z_2926;
return js_objlit(KT[285], Vs({ S0_2923, N((cx_2912 - (num(x_2922) * num(S0_2923)))), js_add(cy_2913, ((num(y_2921) - (num(z_2926) * 0.16f)) * num(S0_2923))) }), 3); }
if ((eq(what_2918, S(W[243])))) { S0_2923 = val(((R_2911 * 0.7f) / num(r_2919)));
y_2921 = val((num(js_add(idx(idx(q_2916, get(I_1643, W[856], &C[1840])), 1), idx(idx(q_2916, get(I_1643, W[857], &C[1841])), 1))) / (float)(2)));
x_2922 = val((num(js_add(idx(idx(q_2916, get(I_1643, W[856], &C[1842])), 0), idx(idx(q_2916, get(I_1643, W[857], &C[1843])), 0))) / (float)(2)));
return js_objlit(KT[285], Vs({ S0_2923, N((cx_2912 - (num(x_2922) * num(S0_2923)))), js_add(cy_2913, ((num(y_2921) - (num(js_add(idx(idx(q_2916, get(I_1643, W[856], &C[1844])), 2), idx(idx(q_2916, get(I_1643, W[857], &C[1845])), 2))) * 0.08f)) * num(S0_2923))) }), 3); }
if ((eq(what_2918, S(W[606])))) { S0_2923 = val(((R_2911 * 0.64f) / num(r_2919)));
y_2921 = val((num(idx(idx(q_2916, get(I_1643, W[850], &C[1846])), 1)) - 0.55f));
x_2922 = idx(idx(q_2916, get(I_1643, W[850], &C[1847])), 0); }
if ((eq(what_2918, S(W[637])))) { S0_2923 = val(((R_2911 * 0.6f) / ((num(get(D_2915, W[803], &C[1848])) * 0.5f) + 0.55f)));
y_2921 = val(((num(idx(idx(q_2916, get(I_1643, W[849], &C[1849])), 1)) * 0.5f) + 0.2f));
x_2922 = idx(idx(q_2916, get(I_1643, W[849], &C[1850])), 0); }
if ((eq(what_2918, S(W[649])))) { S0_2923 = val(((R_2911 * 0.6f) / num(r_2919)));
y_2921 = val((mn(num(idx(idx(q_2916, get(I_1643, W[862], &C[1851])), 1)), num(idx(idx(q_2916, get(I_1643, W[863], &C[1852])), 1))) + 0.4f));
x_2922 = val((num(js_add(idx(idx(q_2916, get(I_1643, W[862], &C[1853])), 0), idx(idx(q_2916, get(I_1643, W[863], &C[1854])), 0))) / (float)(2))); }
return js_objlit(KT[285], Vs({ S0_2923, N((cx_2912 - (num(x_2922) * num(S0_2923)))), js_add(cy_2913, (num(y_2921) * num(S0_2923))) }), 3);
return UNDEF;
}
static V w456(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b456((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : (float)(0)))); }
/* bez, avatar-draw.js:16 */
static V b249(V a_1775, V b_1776, V c_1777, V d_1778, float n_1779) {
V o_1780 = js_arr(nullptr, 0); (void)o_1780;
{ int i_1781 = 0; (void)i_1781; for (; (((float)(i_1781) <= n_1779)); i_1781++) { float t_1782 = ((float)(i_1781) / n_1779); (void)t_1782;
float u_1783 = ((float)(1) - t_1782); (void)u_1783;
float k0_1784 = ((u_1783 * u_1783) * u_1783); (void)k0_1784;
float k1_1785 = ((((float)(3) * u_1783) * u_1783) * t_1782); (void)k1_1785;
float k2_1786 = ((((float)(3) * u_1783) * t_1782) * t_1782); (void)k2_1786;
float k3_1787 = ((t_1782 * t_1782) * t_1782); (void)k3_1787;
(void)js_mcall(o_1780, W[270], M_push, 1, Vs({ js_arr(Vs({ N(((((k0_1784 * num(idx(a_1775, 0))) + (k1_1785 * num(idx(b_1776, 0)))) + (k2_1786 * num(idx(c_1777, 0)))) + (k3_1787 * num(idx(d_1778, 0))))), N(((((k0_1784 * num(idx(a_1775, 1))) + (k1_1785 * num(idx(b_1776, 1)))) + (k2_1786 * num(idx(c_1777, 1)))) + (k3_1787 * num(idx(d_1778, 1))))) }), 2) })); } }
return o_1780;
return UNDEF;
}
static V w249(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b249((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : (float)(10)))); }
/* a function, avatar-draw.js:52 */
static V b274(V *E, V a_1932) {
return b272(num(a_1932), ({ V t_3362 = js_arr(nullptr, 0); js_push_all(t_3362, E[0]); js_push_all(t_3362, SIDE_1684); t_3362; }));
}
static V w274(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b274(E, (n > 0 ? A[0] : UNDEF))); }
/* edge, avatar-draw.js:52 */
static V b273(V p_3361) {
V front_1931 = p_3361; (void)front_1931; return js_fn(w274, Vs({ front_1931 }), 1);
}
static V w273(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b273(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* a function, avatar-draw.js:55 */
static V b275(V a_1933) {
return ((((num(a_1933) > (-0.45f))) && ((num(a_1933) < 1.1f))) ? b272((1.1f - num(a_1933)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.1f) }), 2), js_arr(Vs({ N(0.55f), N(0.34f) }), 2), js_arr(Vs({ N(1.2f), N(0.5f) }), 2), js_arr(Vs({ N(1.55f), N(0.74f) }), 2) }), 4)) : js_call(b273(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.74f) }), 2), js_arr(Vs({ N(0.45f), N(0.74f) }), 2), js_arr(Vs({ N(0.8f), N(0.4f) }), 2) }), 3)), 1, Vs({ a_1933 })));
}
static V w275(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b275((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b276(V a_1934) {
return b272(num(a_1934), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.36f) }), 2), js_arr(Vs({ N(0.9f), N(0.34f) }), 2), js_arr(Vs({ N(1.3f), N(0.16f) }), 2), js_arr(Vs({ N(3.2f), N(0.02f) }), 2) }), 4));
}
static V w276(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b276((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b277(V a_1935) {
return b272(num(a_1935), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.58f) }), 2), js_arr(Vs({ N(0.45f), N(0.6f) }), 2), js_arr(Vs({ N(0.95f), N(0.8f) }), 2), js_arr(Vs({ N(3.2f), N(0.74f) }), 2) }), 4));
}
static V w277(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b277((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b278(V a_1936) {
return b272(num(a_1936), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2), js_arr(Vs({ N(1.2f), N((-0.1f)) }), 2), js_arr(Vs({ N(1.6f), N((-0.5f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.7f)) }), 2) }), 5));
}
static V w278(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b278((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part107(void) { return js_objlit(KT[304], Vs({ js_objlit(KT[288], Vs({ S(W[914]), N(1.06f), N((float)(1)) }), 3), js_objlit(KT[289], Vs({ S(W[914]), N(1.1f), N((float)(1)) }), 3), js_objlit(KT[290], Vs({ S(W[914]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[291], Vs({ S(W[71]), N(1.16f) }), 2), js_objlit(KT[292], Vs({ S(W[177]), N(1.07f), N((float)(1)) }), 3), js_objlit(KT[293], Vs({ S(W[914]), N(1.05f), N((float)(1)) }), 3), js_objlit(KT[294], Vs({ S(W[914]), N(1.12f), N((float)(1)) }), 3), js_objlit(KT[295], Vs({ S(W[90]), N(1.2f), N((float)(1)) }), 3), js_objlit(KT[296], Vs({ S(W[911]), N((float)(1)) }), 2), js_objlit(KT[291], Vs({ S(W[976]), N(1.13f) }), 2), js_objlit(KT[297], Vs({ S(W[90]), N(1.12f), S(W[887]) }), 3), js_objlit(KT[297], Vs({ S(W[975]), N(1.08f), S(W[40]) }), 3), js_objlit(KT[297], Vs({ S(W[71]), N(1.13f), S(W[892]) }), 3), js_objlit(KT[297], Vs({ S(W[177]), N(1.05f), S(W[891]) }), 3), js_objlit(KT[298], Vs({ S(W[177]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.18f), N((-0.25f)), N(0.5f) }), 4) }), 1) }), 3), js_objlit(KT[297], Vs({ S(W[975]), N(1.05f), S(W[893]) }), 3), js_objlit(KT[297], Vs({ S(W[975]), N(1.05f), S(W[894]) }), 3), js_objlit(KT[297], Vs({ S(W[914]), N(1.12f), S(W[895]) }), 3), js_objlit(KT[298], Vs({ S(W[975]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.92f), N((-0.1f)), N(0.42f) }), 4), js_arr(Vs({ N(0.72f), N(0.92f), N((-0.1f)), N(0.42f) }), 4) }), 2) }), 3), js_objlit(nullptr, nullptr, 0), js_objlit(KT[299], Vs({ S(W[177]), N(1.03f), N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.12f), N((-0.05f)), N(0.36f) }), 4) }), 1) }), 4), js_objlit(KT[300], Vs({ S(W[914]), N(1.09f), N((float)(1)), S(W[890]) }), 4), js_objlit(KT[297], Vs({ S(W[71]), N(1.07f), S(W[71]) }), 3), js_objlit(KT[301], Vs({ S(W[177]), N(1.06f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.14f), N((-0.2f)), N(0.34f) }), 4) }), 1), S(W[40]) }), 4), js_objlit(KT[302], Vs({ S(W[315]), N(1.1f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[303], Vs({ S(W[914]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[297], Vs({ S(W[90]), N(1.1f), S(W[40]) }), 3), js_objlit(KT[297], Vs({ S(W[71]), N(1.12f), S(W[889]) }), 3) }), 28); }
static __attribute__((noinline)) V part108(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.561f)), N(0.55f) }), 2), js_arr(Vs({ N((-0.465f)), N(0.473f) }), 2), js_arr(Vs({ N((-0.358f)), N(0.412f) }), 2), js_arr(Vs({ N((-0.243f)), N(0.367f) }), 2), js_arr(Vs({ N((-0.123f)), N(0.339f) }), 2), js_arr(Vs({ N(0.f), N(0.33f) }), 2), js_arr(Vs({ N(0.123f), N(0.339f) }), 2), js_arr(Vs({ N(0.243f), N(0.367f) }), 2), js_arr(Vs({ N(0.358f), N(0.412f) }), 2), js_arr(Vs({ N(0.465f), N(0.473f) }), 2), js_arr(Vs({ N(0.561f), N(0.55f) }), 2), js_arr(Vs({ N(0.495f), N(0.61f) }), 2), js_arr(Vs({ N(0.423f), N(0.663f) }), 2), js_arr(Vs({ N(0.345f), N(0.706f) }), 2), js_arr(Vs({ N(0.263f), N(0.741f) }), 2), js_arr(Vs({ N(0.177f), N(0.766f) }), 2), js_arr(Vs({ N(0.089f), N(0.781f) }), 2), js_arr(Vs({ N((-0.f)), N(0.786f) }), 2), js_arr(Vs({ N((-0.089f)), N(0.781f) }), 2), js_arr(Vs({ N((-0.177f)), N(0.766f) }), 2), js_arr(Vs({ N((-0.263f)), N(0.741f) }), 2), js_arr(Vs({ N((-0.345f)), N(0.706f) }), 2), js_arr(Vs({ N((-0.423f)), N(0.663f) }), 2), js_arr(Vs({ N((-0.495f)), N(0.61f) }), 2) }), 24); }
static __attribute__((noinline)) V part109(void) { return js_objlit(KT[322], Vs({ js_objlit(KT[306], Vs({ N(0.38f), N((-0.1f)) }), 2), js_objlit(KT[306], Vs({ N(0.93f), N((-0.1f)) }), 2), js_objlit(KT[307], Vs({ N(0.93f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[308], Vs({ N(0.93f), N((-0.2f)), N((float)(1)), N(0.06f) }), 4), js_objlit(KT[309], Vs({ N(0.93f), N((-0.1f)), N((float)(1)), N(0.1f) }), 4), js_objlit(KT[310], Vs({ N((float)(0)), N((-0.08f)), N((float)(1)) }), 3), js_objlit(KT[311], Vs({ N(0.5f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[312], Vs({ N(0.24f), N((-0.16f)), N((float)(1)) }), 3), js_objlit(KT[313], Vs({ N(0.8f), N((-0.24f)), N((float)(1)), N(0.1f), N((float)(1)) }), 5), js_objlit(KT[314], Vs({ N(0.95f), N((-0.1f)), N((float)(1)), N(0.09f) }), 4), js_objlit(KT[315], Vs({ N(0.42f), N((-0.12f)), N((float)(1)), N(0.04f) }), 4), js_objlit(KT[316], Vs({ N(0.38f), N((float)(0)), N((float)(1)) }), 3), js_objlit(KT[317], Vs({ N(0.4f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[318], Vs({ N(0.4f), N((-0.1f)), S(W[969]) }), 3), js_objlit(KT[318], Vs({ N(0.93f), N((-0.1f)), S(W[726]) }), 3), js_objlit(KT[319], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[320], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)), N((float)(1)) }), 5), js_objlit(KT[321], Vs({ N(0.9f), N((-0.1f)), N((float)(1)) }), 3) }), 18); }
static __attribute__((noinline)) V part110(void) { return js_objlit(KT[336], Vs({ js_objlit(KT[323], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[324], Vs({ N((float)(1)), N((float)(1)), N(0.2f) }), 3), js_objlit(KT[325], Vs({ N((float)(1)), N((float)(1)), N(0.32f) }), 3), js_objlit(KT[325], Vs({ N((float)(1)), N((float)(1)), N(0.85f) }), 3), js_objlit(KT[326], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3), js_objlit(KT[327], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[328], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[329], Vs({ N(0.28f), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[330], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[331], Vs({ N((float)(1)) }), 1), js_objlit(KT[332], Vs({ N((float)(1)), N(0.55f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[333], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[334], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[335], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 14); }
static __attribute__((noinline)) V part111(void) { return js_objlit(KT[337], Vs({ js_arr(Vs({ N(0.97f), N(0.1f) }), 2), js_arr(Vs({ N(0.9f), N(0.16f), S(W[946]) }), 3), js_arr(Vs({ N(0.98f), N(0.26f) }), 2), js_arr(Vs({ N(0.98f), N(0.06f), S(W[945]) }), 3), js_arr(Vs({ N(0.46f), N(0.18f) }), 2), js_arr(Vs({ N((float)(1)), N(0.01f) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.96f), N(0.12f), S(W[947]) }), 3), js_arr(Vs({ N(0.97f), N(0.2f), S(W[948]) }), 3), js_arr(Vs({ N(0.97f), N(0.1f), S(W[949]) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.97f), N(0.12f), S(W[950]) }), 3) }), 14); }
/* the script avatar-draw.js */
static void s457(void) {
line_1670 = js_fn(w245, nullptr, 0); area_1671 = js_fn(w246, nullptr, 0); ball_1672 = js_fn(w247, nullptr, 0); oval_1673 = js_fn(w248, nullptr, 0); headOf_1677 = js_fn(w255, nullptr, 0); on_1678 = js_fn(w260, nullptr, 0); cap_1679 = js_fn(w261, nullptr, 0); rings_1680 = js_fn(w266, nullptr, 0); hangs_1691 = js_fn(w281, nullptr, 0); strand_1692 = js_fn(w284, nullptr, 0); tufts_1693 = js_fn(w286, nullptr, 0); hairTop_1698 = js_fn(w289, nullptr, 0); eye_1703 = js_fn(w303, nullptr, 0); brow_1704 = js_fn(w304, nullptr, 0); nose_1705 = js_fn(w305, nullptr, 0); mouth_1706 = js_fn(w306, nullptr, 0); beard_1707 = js_fn(w308, nullptr, 0); ear_1708 = js_fn(w318, nullptr, 0); glasses_1709 = js_fn(w319, nullptr, 0); marks_1710 = js_fn(w325, nullptr, 0); face_1711 = js_fn(w327, nullptr, 0); phones_1712 = js_fn(w338, nullptr, 0); hat_1714 = js_fn(w344, nullptr, 0); torsoOf_1715 = js_fn(w369, nullptr, 0); hull_1717 = js_fn(w377, nullptr, 0); trunk_1718 = js_fn(w380, nullptr, 0); leg_1723 = js_fn(w382, nullptr, 0); shoe_1724 = js_fn(w386, nullptr, 0); hands_1726 = js_fn(w390, nullptr, 0); arm_1727 = js_fn(w393, nullptr, 0); body_1728 = js_fn(w399, nullptr, 0); hem_1729 = js_fn(w407, nullptr, 0); cape_1731 = js_fn(w411, nullptr, 0); tie_1732 = js_fn(w413, nullptr, 0); hold_1733 = js_fn(w423, nullptr, 0); draw_1734 = js_fn(w432, nullptr, 0); camera_1735 = js_fn(w456, nullptr, 0); 
P_1641 = get(js_global("window"), W[688], &C[1855]);
Y_1642 = get(js_global("window"), W[878], &C[1856]);
V t_3348 = Y_1642; I_1643 = get(t_3348, W[877], &C[1857]); add_1644 = get(t_3348, W[870], &C[1858]); sub_1645 = get(t_3348, W[871], &C[1859]); dot_1646 = get(t_3348, W[72], &C[1860]); unit_1647 = get(t_3348, W[872], &C[1861]); len_1648 = get(t_3348, W[29], &C[1862]); mid_1649 = get(t_3348, W[873], &C[1863]); mix_1650 = get(t_3348, W[874], &C[1864]); cl_1651 = get(t_3348, W[875], &C[1865]);
PI_1652 = 3.14159265f;
TAU_1653 = ((float)(2) * PI_1652);
HOUSE_1654 = ({ auto t_3358 = get(js_global("window"), W[6], &C[1866]); tru(t_3358) ? t_3358 : js_objlit(nullptr, nullptr, 0); });
DARK_1655 = ({ auto t_3359 = get(HOUSE_1654, W[3], &C[1867]); tru(t_3359) ? t_3359 : S(W[0]); });
LIGHT_1656 = ({ auto t_3360 = get(HOUSE_1654, W[4], &C[1868]); tru(t_3360) ? t_3360 : S(W[1]); });
PALE_1657 = S(W[381]);
rgb_1658 = js_fn(w236, nullptr, 0);
tint_1659 = js_fn(w238, nullptr, 0);
lum_1660 = js_fn(w240, nullptr, 0);
down_1661 = js_fn(w241, nullptr, 0);
other_1662 = js_fn(w242, nullptr, 0);
trim_1663 = js_fn(w243, nullptr, 0);
TALL_1664 = js_objlit(KT[286], Vs({ js_arr(Vs({ N((float)(1)), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(0.93f), N(1.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.86f), N(1.2f), N(0.06f) }), 3), js_arr(Vs({ N(0.95f), N(1.05f), N((-0.55f)) }), 3), js_arr(Vs({ N(1.12f), N(0.96f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.98f), N(1.1f), N(0.42f) }), 3), js_arr(Vs({ N(1.06f), N(1.04f), N((-0.34f)) }), 3) }), 7);

S_1666 = val(40);
ox_1667 = val(0);
oy_1668 = val(0);
at_1669 = js_fn(w244, nullptr, 0);




bez_1674 = js_fn(w249, nullptr, 0);
curve_1675 = js_fn(w250, nullptr, 0);
some_1676 = js_fn(w252, nullptr, 0);




smooth_1681 = js_fn(w270, nullptr, 0);
mid2_1682 = js_fn(w271, nullptr, 0);
step_1683 = js_fn(w272, nullptr, 0);
SIDE_1684 = js_arr(Vs({ js_arr(Vs({ N(1.12f), N(0.05f) }), 2), js_arr(Vs({ N(1.35f), N((-0.12f)) }), 2), js_arr(Vs({ N(1.55f), N(0.1f) }), 2), js_arr(Vs({ N(1.95f), N(0.1f) }), 2), js_arr(Vs({ N(2.2f), N((-0.45f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.55f)) }), 2) }), 6);
edge_1685 = js_fn(w273, nullptr, 0);
LINE_1686 = js_objlit(KT[287], Vs({ b273(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.56f) }), 2), js_arr(Vs({ N(0.7f), N(0.52f) }), 2) }), 2)), b273(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2) }), 2)), b273(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.68f) }), 2), js_arr(Vs({ N(0.7f), N(0.6f) }), 2) }), 2)), b273(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.72f) }), 2), js_arr(Vs({ N(0.5f), N(0.46f) }), 2), js_arr(Vs({ N(0.9f), N(0.2f) }), 2) }), 3)), js_fn(w275, nullptr, 0), js_fn(w276, nullptr, 0), js_fn(w277, nullptr, 0), js_fn(w278, nullptr, 0) }), 8);
HAIR_1687 = part107();
HATS_1688 = js_objlit(KT[305], Vs({ N((float)(0)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(2)), N((float)(2)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(3)), N((float)(3)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)) }), 24);
long_1689 = js_fn(w279, nullptr, 0);
big_1690 = js_fn(w280, nullptr, 0);



BASE_1694 = js_arr(Vs({ js_arr(Vs({ N((-0.99f)), N(0.1f) }), 2), js_arr(Vs({ N((-0.98f)), N(0.4f) }), 2), js_arr(Vs({ N((-0.88f)), N(0.65f) }), 2), js_arr(Vs({ N((-0.68f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.42f)), N(0.97f) }), 2), js_arr(Vs({ N((-0.12f)), N(1.04f) }), 2), js_arr(Vs({ N(0.18f), N(1.03f) }), 2), js_arr(Vs({ N(0.47f), N(0.94f) }), 2), js_arr(Vs({ N(0.72f), N(0.76f) }), 2), js_arr(Vs({ N(0.9f), N(0.5f) }), 2), js_arr(Vs({ N(0.98f), N(0.16f) }), 2) }), 11);
TIPS_1695 = js_arr(Vs({ js_arr(Vs({ N((-1.2f)), N(0.33f) }), 2), js_arr(Vs({ N((-1.22f)), N(0.72f) }), 2), js_arr(Vs({ N((-1.05f)), N(1.08f) }), 2), js_arr(Vs({ N((-0.72f)), N(1.36f) }), 2), js_arr(Vs({ N((-0.28f)), N(1.54f) }), 2), js_arr(Vs({ N(0.24f), N(1.58f) }), 2), js_arr(Vs({ N(0.7f), N(1.45f) }), 2), js_arr(Vs({ N(1.02f), N(1.12f) }), 2), js_arr(Vs({ N(1.18f), N(0.74f) }), 2), js_arr(Vs({ N(1.16f), N(0.34f) }), 2) }), 10);
FRONT_1696 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.3f) }), 2), js_arr(Vs({ N(0.8f), N(0.52f) }), 2), js_arr(Vs({ N(0.6f), N(0.62f) }), 2), js_arr(Vs({ N(0.38f), N(0.66f) }), 2), js_arr(Vs({ N(0.14f), N(0.63f) }), 2), js_arr(Vs({ N((-0.08f)), N(0.68f) }), 2), js_arr(Vs({ N((-0.3f)), N(0.66f) }), 2), js_arr(Vs({ N((-0.52f)), N(0.63f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.52f) }), 2), js_arr(Vs({ N((-0.93f)), N(0.28f) }), 2) }), 10);
DROP_1697 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.1f) }), 2), js_arr(Vs({ N(0.76f), N(0.37f) }), 2), js_arr(Vs({ N(0.56f), N(0.45f) }), 2), js_arr(Vs({ N(0.28f), N(0.42f) }), 2), js_arr(Vs({ N(0.06f), N(0.47f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.43f) }), 2), js_arr(Vs({ N((-0.4f)), N(0.47f) }), 2), js_arr(Vs({ N((-0.6f)), N(0.41f) }), 2), js_arr(Vs({ N((-0.86f)), N(0.06f) }), 2) }), 9);

locks_1699 = js_fn(w298, nullptr, 0);
seg_1700 = js_fn(w300, nullptr, 0);
star_1701 = js_fn(w301, nullptr, 0);
heart_1702 = js_fn(w302, nullptr, 0);










HOME_1713 = part108();


under_1716 = js_fn(w376, nullptr, 0);


RAINBOW_1719 = js_arr(Vs({ S(W[378]), S(W[492]), S(W[491]), S(W[489]), S(W[385]) }), 5);
SHIRT_1720 = part109();
SHOE_1721 = part110();
PANTS_1722 = part111();


GRIP_1725 = js_objlit(KT[338], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 6);




q0_1730 = js_fn(w410, nullptr, 0);





set(js_global("window"), W[672], js_objlit(KT[339], Vs({ draw_1734, hangs_1691, camera_1735, tint_1659, lum_1660, down_1661, other_1662, DARK_1655, LIGHT_1656, PALE_1657 }), 10), &C[1869]);

}
/* a function, avatar-stage.js:11 */
static V b466(V *E, V B_3397, V dt_3398, V at_3399) {
bset(E[0].o, js_add(E[0].o->v[0], dt_3398));
bset(E[1].o, val((num(E[1].o->v[0]) - num(dt_3398))));
if (((num(E[1].o->v[0]) < (-0.13f)))) { bset(E[1].o, val((1.6f + (js_random() * (float)(3))))); }
set(B_3397, W[928], val((((num(E[1].o->v[0]) < (float)(0))) ? 1 : 0)), &C[1870]);
V to_3400 = ({ auto t_3532 = at_3399; tru(t_3532) ? t_3532 : js_arr(Vs({ N((sinf((num(E[0].o->v[0]) / 1.9f)) * 0.7f)), N((sinf((num(E[0].o->v[0]) / 2.7f)) * 0.3f)) }), 2); }); (void)to_3400;
V was_3401 = ({ auto t_3533 = get(B_3397, W[118], &C[1871]); tru(t_3533) ? t_3533 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3401;
set(B_3397, W[118], js_arr(Vs({ js_call(mix_3368, 3, Vs({ idx(was_3401, 0), idx(to_3400, 0), N(0.12f) })), js_call(mix_3368, 3, Vs({ idx(was_3401, 1), idx(to_3400, 1), N(0.12f) })) }), 2), &C[1872]);
return UNDEF;
}
static V w466(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b466(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* alive, avatar-stage.js:10 */
static V b465() {
Obj *blink_3395 = box(val(2));
Obj *clock_3396 = box(val(0));
return js_objlit(KT[340], Vs({ js_fn(w466, Vs({ O(clock_3396), O(blink_3395) }), 2) }), 1);
return UNDEF;
}
static V w465(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b465()); }
/* less, avatar-stage.js:17 */
static V b467(V av_3402, V on_3403) {
V a_3404 = js_mcall(P_3363, W[683], M_none, 1, Vs({ av_3402 })); (void)a_3404;
V hide_3405 = js_objlit(nullptr, nullptr, 0); (void)hide_3405;
V left_3406 = on_3403; (void)left_3406;
{ V l_3534 = BOXES_3375; if (l_3534.t != T_OBJ || l_3534.o->kind != K_ARR) js_bad("for of"); else for (int i_3535 = 0; i_3535 < l_3534.o->n; i_3535++) { V id_3407 = l_3534.o->v[i_3535]; (void)id_3407; { float yes_3408 = fmodf(num(left_3406), (float)(2)); (void)yes_3408;
left_3406 = val(floorf((num(left_3406) / (float)(2))));
if (tru(yes_3408)) { continue; }
V s_3409 = js_mcall(P_3363, W[13], M_none, 2, Vs({ id_3407, ({ auto t_3537 = idx(NOTHING_3376, id_3407); tru(t_3537) ? t_3537 : S(W[373]); }) })); (void)s_3409;
if (((num(s_3409) >= (float)(0)))) { set(idx(a_3404, id_3407), W[356], s_3409, &C[1873]); } else { setidx(hide_3405, id_3407, val(1)); } } } }
return js_objlit(KT[341], Vs({ a_3404, hide_3405 }), 2);
return UNDEF;
}
static V w467(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b467((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* eyes, avatar-stage.js:28 */
static V b470(V *E, V g_3421, V x_3422, V y_3423, V r_3424, V lx_3425, V ly_3426) {
return js_mcall(E[0], W[303], M_none, 9, Vs({ g_3421, x_3422, y_3423, r_3424, ({ V t_3538 = js_objlit(nullptr, nullptr, 0); js_assign(t_3538, get(E[0], W[321], &C[1877])); js_put(t_3538, W[122], lx_3425); js_put(t_3538, W[123], ly_3426); js_put(t_3538, W[276], get(E[1], W[928], &C[1878])); js_put(t_3538, W[277], get(E[1], W[928], &C[1879])); t_3538; }), js_objlit(nullptr, nullptr, 0), idx(LINES_3380, 0), idx(LINES_3380, 1), PAGE_3379 }));
}
static V w470(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b470(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* him, avatar-stage.js:29 */
static V b471(V *E, V g_3427, V x_3428, V y_3429, float k_3430, V p_3431) {
float e_3432 = ((float)(E_3378) * k_3430); (void)e_3432;
V on_3433 = js_mcall(E[0], W[307], M_none, 0, nullptr); (void)on_3433;
V has_3434 = js_mcall(E[0], W[319], M_none, 0, nullptr); (void)has_3434;
V q_3435 = ({ V t_3539 = js_objlit(nullptr, nullptr, 0); js_assign(t_3539, get(E[0], W[321], &C[1880])); js_assign(t_3539, p_3431); js_put(t_3539, W[276], get(E[1], W[928], &C[1881])); js_put(t_3539, W[277], get(E[1], W[928], &C[1882])); t_3539; }); (void)q_3435;
(void)js_mcall(g_3427, W[259], M_save, 0, nullptr);
(void)js_mcall(g_3427, W[328], M_translate, 2, Vs({ x_3428, js_add(y_3429, ({ auto t_3540 = get(p_3431, W[350], &C[1883]); tru(t_3540) ? t_3540 : N((float)(0)); })) }));
if (tru(get(p_3431, W[349], &C[1884]))) { (void)js_mcall(g_3427, W[329], M_rotate, 1, Vs({ get(p_3431, W[349], &C[1885]) })); }
if (tru(js_len(on_3433))) { (void)js_mcall(E[0], W[309], M_none, 10, Vs({ g_3427, N((float)(0)), N((float)(0)), N(e_3432), on_3433, idx(LINES_3380, 0), idx(LINES_3380, 1), PAGE_3379, has_3434, q_3435 })); }
(void)js_mcall(E[0], W[303], M_none, 9, Vs({ g_3427, N((float)(0)), N((float)(0)), N(e_3432), q_3435, has_3434, idx(LINES_3380, 0), idx(LINES_3380, 1), PAGE_3379 }));
(void)js_mcall(g_3427, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w471(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b471(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:34 */
static V b472(V *E, V dt_3436) {
bset(E[0].o, js_add(E[0].o->v[0], dt_3436));
(void)js_mcall(E[1], W[176], M_none, 3, Vs({ E[2], dt_3436, NUL_() }));
return UNDEF;
}
static V w472(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b472(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:34 */
static V b473(V *E, V g_3437, V r_3438, V eye_3439, V lx_3440, V ly_3441) {
(void)js_call(E[0], 6, Vs({ g_3437, N((float)(0)), N((float)(0)), eye_3439, lx_3440, ly_3441 }));
return UNDEF;
}
static V w473(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b473(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:35 */
static V b474(V *E, V g_3442) {
V on_3443 = js_mcall(E[0], W[307], M_none, 0, nullptr); (void)on_3443;
V has_3444 = js_mcall(E[0], W[319], M_none, 0, nullptr); (void)has_3444;
V a_3445 = js_mcall(E[0], W[216], M_none, 2, Vs({ has_3444, on_3443 })); (void)a_3445;
V b_3446 = js_mcall(E[0], W[310], M_none, 2, Vs({ has_3444, on_3443 })); (void)b_3446;
V hands_3447 = js_mcall(E[0], W[243], M_none, 0, nullptr); (void)hands_3447;
V far_3448 = js_add(js_mcall(E[0], W[200], M_none, 1, Vs({ on_3443 })), get(E[1], W[60], &C[1886])); (void)far_3448;
float k_3449 = mn(mn(mn((float)(1), (((0.8f * (float)(R_3367)) / mx(num(a_3445), num(b_3446))) / (float)(E_3378))), (((1.5f * (float)(R_3367)) / num(js_add(a_3445, b_3446))) / (float)(E_3378))), (tru(hands_3447) ? (((num(get(E[1], W[139], &C[1887])) * (float)(R_3367)) / num(far_3448)) / (float)(E_3378)) : (float)(1))); (void)k_3449;
float e_3450 = ((float)(E_3378) * k_3449); (void)e_3450;
float y_3451 = (((num(a_3445) - num(b_3446)) / (float)(2)) * e_3450); (void)y_3451;
(void)js_call(E[2], 5, Vs({ g_3442, N((float)(0)), N(y_3451), N(k_3449), js_objlit(KT[343], Vs({ idx(get(E[3], W[118], &C[1888]), 0), idx(get(E[3], W[118], &C[1889]), 1) }), 2) }));
if (tru(hands_3447)) { { V l_3541 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3541.t != T_OBJ || l_3541.o->kind != K_ARR) js_bad("for of"); else for (int i_3542 = 0; i_3542 < l_3541.o->n; i_3542++) { V side_3452 = l_3541.o->v[i_3542]; (void)side_3452; { (void)js_mcall(get(js_global("window"), W[327], &C[1890]), W[303], M_none, 4, Vs({ g_3442, js_objlit(KT[61], Vs({ N(((num(side_3452) * num(far_3448)) * e_3450)), N((y_3451 + (num(js_add(get(E[1], W[90], &C[1891]), (0.12f * sinf(num(js_add((num(E[4].o->v[0]) * 1.7f), side_3452)))))) * e_3450))), N(((num(side_3452) * 0.1f) * sinf((num(E[4].o->v[0]) * 1.3f)))), side_3452, N((num(get(get(js_global("window"), W[327], &C[1892]), W[26], &C[1893])) * e_3450)), N((float)(0)), N((float)(0)) }), 7), idx(LINES_3380, 0), idx(LINES_3380, 1) })); } } } }
return UNDEF;
}
static V w474(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b474(E, (n > 0 ? A[0] : UNDEF))); }
/* jonemo, avatar-stage.js:27 */
static V b469(V FACE_3414) {
V H_3415 = get(get(get(js_global("window"), W[252], &C[1874]), W[251], &C[1875]), W[243], &C[1876]); (void)H_3415;
V life_3416 = b465(); (void)life_3416;
V B_3417 = js_objlit(KT[342], Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), N((float)(0)) }), 2); (void)B_3417;
Obj *t_3418 = box(val(0));
V eyes_3419 = js_fn(w470, Vs({ FACE_3414, B_3417 }), 2); (void)eyes_3419;
V him_3420 = js_fn(w471, Vs({ FACE_3414, B_3417 }), 2); (void)him_3420;
return js_objlit(KT[344], Vs({ js_fn(w472, Vs({ O(t_3418), life_3416, B_3417 }), 3), js_fn(w473, Vs({ eyes_3419 }), 1), js_fn(w474, Vs({ FACE_3414, H_3415, him_3420, B_3417, O(t_3418) }), 5), him_3420 }), 4);
return UNDEF;
}
static V w469(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b469((n > 0 ? A[0] : UNDEF))); }
/* head, avatar-stage.js:43 */
static V b476(V *E, V g_3457, V x_3458, V y_3459, V r_3460) {
(void)js_mcall(g_3457, W[259], M_save, 0, nullptr);
(void)js_mcall(g_3457, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_3457, W[258], M_arc, 5, Vs({ x_3458, y_3459, r_3460, N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3457, W[278], M_clip, 0, nullptr);
(void)js_mcall(V_3365, W[303], M_none, 4, Vs({ g_3457, E[0], js_mcall(V_3365, W[978], M_none, 5, Vs({ E[0], js_arr(Vs({ S(W[510]), N(1.22f) }), 2), r_3460, x_3458, y_3459 })), NUL_() }));
(void)js_mcall(g_3457, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w476(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b476(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-stage.js:44 */
static V b477(V *E, V dt_3461) {
(void)js_mcall(E[0], W[176], M_none, 1, Vs({ dt_3461 }));
(void)js_mcall(E[1], W[176], M_none, 3, Vs({ E[0], dt_3461, E[2].o->v[0] }));
return UNDEF;
}
static V w477(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b477(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:44 */
static V b478(V *E, V g_3462, V r_3463, V eye_3464, V lx_3465, V ly_3466) {
bset(E[0].o, js_arr(Vs({ lx_3465, ly_3466 }), 2));
(void)js_call(E[1], 4, Vs({ g_3462, N((float)(0)), N((float)(0)), r_3463 }));
return UNDEF;
}
static V w478(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b478(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:44 */
static V b479(V *E, V g_3467, V x_3468, V y_3469, float k_3470, V p_3471) {
bset(E[0].o, js_arr(Vs({ get(p_3471, W[122], &C[1894]), get(p_3471, W[123], &C[1895]) }), 2));
(void)js_call(E[1], 4, Vs({ g_3467, x_3468, js_add(y_3469, ({ auto t_3544 = get(p_3471, W[350], &C[1896]); tru(t_3544) ? t_3544 : N((float)(0)); })), N((k_3470 * (float)(150))) }));
return UNDEF;
}
static V w479(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b479(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* other, avatar-stage.js:42 */
static V b475(V B_3453) {
V life_3454 = b465(); (void)life_3454;
Obj *at_3455 = box(NUL_());
V head_3456 = js_fn(w476, Vs({ B_3453 }), 1); (void)head_3456;
return js_objlit(KT[345], Vs({ js_fn(w477, Vs({ B_3453, life_3454, O(at_3455) }), 3), js_fn(w478, Vs({ O(at_3455), head_3456 }), 2), js_fn(w479, Vs({ O(at_3455), head_3456 }), 2) }), 3);
return UNDEF;
}
static V w475(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b475((n > 0 ? A[0] : UNDEF))); }
/* any, avatar-stage.js:6 */
static float b460(float n_3391) {
return floorf((js_random() * n_3391));
}
static V w460(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b460((n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-stage.js:8 */
static V b463(V *E) {
return js_objlit(KT[346], Vs({ E[0], b461(E[0]) }), 2);
}
static V w463(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b463(E)); }
/* a function, avatar-stage.js:8 */
static V b462(V *E) {
return js_objlit(KT[346], Vs({ rest_3371, js_fn(w463, Vs({ E[0] }), 1) }), 2);
}
static V w462(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b462(E)); }
/* again, avatar-stage.js:8 */
static V b461(V m_3392) {
return js_fn(w462, Vs({ m_3392 }), 1);
}
static V w461(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b461((n > 0 ? A[0] : UNDEF))); }
/* start, avatar-stage.js:9 */
static V b464(V B_3393, V m_3394) {
(void)js_mcall(B_3393, W[828], M_none, 2, Vs({ m_3394, ((tru(get(m_3394, W[701], &C[1904])) || tru(get(m_3394, W[714], &C[1905]))) ? NUL_() : b461(m_3394)) }));
return UNDEF;
}
static V w464(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b464((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-stage.js:23 */
static float b468(V av_3410) {
int n_3411 = 0; (void)n_3411;
int bit_3412 = 1; (void)bit_3412;
{ V l_3549 = BOXES_3375; if (l_3549.t != T_OBJ || l_3549.o->kind != K_ARR) js_bad("for of"); else for (int i_3550 = 0; i_3550 < l_3549.o->n; i_3550++) { V id_3413 = l_3549.o->v[i_3550]; (void)id_3413; { if ((!eq(get(idx(av_3410, id_3413), W[356], &C[1907]), js_mcall(P_3363, W[13], M_none, 2, Vs({ id_3413, ({ auto t_3552 = idx(NOTHING_3376, id_3413); tru(t_3552) ? t_3552 : S(W[373]); }) }))))) { n_3411 += bit_3412; }
bit_3412 *= 2; } } }
return ((float)(n_3411) + ((float)(bit_3412) * num(get(get(av_3410, W[199], &C[1908]), W[356], &C[1909]))));
return 0;
}
static V w468(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b468((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:51 */
static bool b480(V minute_3472, float second_3473) {
return (((eq(minute_3472, N((float)(59)))) && ((second_3473 >= (float)(46)))) || ((eq(minute_3472, N((float)(0)))) && ((second_3473 < (float)(7)))));
}
static V w480(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b480((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* soft, avatar-stage.js:54 */
static float b481(float t_3474) {
t_3474 = mx((float)(0), mn((float)(1), t_3474));
return ((t_3474 * t_3474) * ((float)(3) - ((float)(2) * t_3474)));
return 0;
}
static V w481(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b481((n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-stage.js:57 */
static V b485(V *E, V av_3506) {
bset(E[0].o, av_3506);
V l_3507 = b467(av_3506, get(E[1], W[194], &C[1915])); (void)l_3507;
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[827], M_none, 1, Vs({ get(l_3507, W[814], &C[1916]) })); } else { bset(E[2].o, js_mcall(Y_3364, W[865], M_none, 1, Vs({ get(l_3507, W[814], &C[1917]) }))); }
set(E[2].o->v[0], W[824], get(l_3507, W[824], &C[1918]), &C[1919]);
return UNDEF;
}
static V w485(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b485(E, (n > 0 ? A[0] : UNDEF))); }
/* next, avatar-stage.js:59 */
static V b487(V *E) {
float k_3509 = fmodf(num(E[0].o->v[0]), (float)(4)); (void)k_3509;
V l_3510 = (tru(k_3509) ? E[1].o->v[0] : E[2].o->v[0]); (void)l_3510;
(void)({ float t_3554 = num(E[0].o->v[0]); bset(E[0].o, val((t_3554 + 1))); t_3554; });
if (((k_3509 == (float)(3)))) { bset(E[3].o, val(1));
bset(E[4].o, val(0));
(void)js_mcall(E[5].o->v[0], W[828], M_none, 1, Vs({ idle_3370 }));
return UNDEF; }
bset(E[6].o, val((((k_3509 == (float)(1))) ? 6 : 8)));
(void)b464(E[5].o->v[0], (((k_3509 == (float)(1))) ? js_mcall(M_3366, W[798], M_none, 1, Vs({ S(W[750]) })) : idx(l_3510, b460(js_len(l_3510)))));
return UNDEF;
}
static V w487(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b487(E)); }
/* tell, avatar-stage.js:62 */
static V b488(V *E) {
(void)({ float t_3555 = num(E[0].o->v[0]); bset(E[0].o, val((t_3555 + 1))); t_3555; });
V near_3511 = js_call(HOUR_NEAR_3385, 2, Vs({ js_mcall(E[1], W[352], M_none, 0, nullptr), js_mcall(E[1], W[353], M_none, 0, nullptr) })); (void)near_3511;
float face_3512 = ((tru(near_3511) && tru(E[2].o->v[0])) ? (float)(4) : mn((((num(get(E[1], W[990], &C[1920])) > (float)(5))) ? fmodf(num(E[0].o->v[0]), (float)(5)) : (num(get(E[1], W[990], &C[1921])) - (float)(1))), (float)((tru(E[2].o->v[0]) ? 4 : 3)))); (void)face_3512;
bset(E[3].o, val((face_3512 == (float)(4))));
bset(E[4].o, val((((num(get(E[1], W[42], &C[1922])) > (float)(0))) && !tru(E[3].o->v[0]))));
if ((!tru(E[4].o->v[0]) && tru(E[5].o->v[0]))) { (void)js_mcall(get(E[1], W[991], &C[1923]), W[992], M_none, 0, nullptr);
bset(E[5].o, val(0)); }
bset(E[6].o, js_mcall(js_global("window"), W[355], M_none, 1, Vs({ js_objlit(KT[349], Vs({ N(face_3512), get(E[1], W[335], &C[1924]), get(E[1], W[336], &C[1925]), get(E[1], W[193], &C[1926]), get(E[1], W[351], &C[1927]), get(E[1], W[352], &C[1928]), get(E[1], W[353], &C[1929]), (tru(E[4].o->v[0]) ? NUL_() : E[2].o->v[0]) }), 8) })));
bset(E[7].o, val(0));
return UNDEF;
}
static V w488(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b488(E)); }
/* before, avatar-stage.js:67 */
static V b489(V *E, V dt_3513) {
float s_3514 = mn((float)(1), (num(dt_3513) * (float)(12))); (void)s_3514;
V at_3515 = ({ auto t_3556 = get(E[0].o->v[0], W[118], &C[1930]); tru(t_3556) ? t_3556 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)at_3515;
if ((eq(E[1].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[2], W[991], &C[1931]), W[176], M_none, 1, Vs({ dt_3513 })); }
if (((eq(E[1].o->v[0], N((float)(2)))) && !tru(js_mcall(get(E[2], W[991], &C[1932]), W[300], M_none, 0, nullptr)))) { bset(E[1].o, val(0));
bset(E[3].o, get(FRONT_3389, W[224], &C[1933])); }
if ((eq(E[1].o->v[0], N((float)(2))))) { set(E[0].o->v[0], W[118], js_arr(Vs({ js_call(mix_3368, 3, Vs({ idx(at_3515, 0), js_mcall(get(E[2], W[991], &C[1934]), W[830], M_none, 0, nullptr), N(s_3514) })), js_call(mix_3368, 3, Vs({ idx(at_3515, 1), js_mcall(get(E[2], W[991], &C[1935]), W[344], M_none, 0, nullptr), N(s_3514) })) }), 2), &C[1936]);
set(E[0].o->v[0], W[928], val((((num(js_mcall(get(E[2], W[991], &C[1937]), W[993], M_none, 0, nullptr)) < 0.24f)) ? 1 : 0)), &C[1938]);
return UNDEF; }
(void)js_mcall(E[0].o->v[0], W[176], M_none, 1, Vs({ dt_3513 }));
(void)js_mcall(E[4].o->v[0], W[176], M_none, 3, Vs({ E[0].o->v[0], dt_3513, NUL_() }));
bset(E[3].o, val((num(E[3].o->v[0]) - num(dt_3513))));
if ((((num(E[3].o->v[0]) < (float)(0))) && (eq(E[5].o->v[0], N((float)(2)))))) { bset(E[1].o, val(2));
set(E[0].o->v[0], W[928], val(0), &C[1939]);
(void)js_mcall(get(E[2], W[991], &C[1940]), W[227], M_none, 2, Vs({ E[6].o->v[0], get(FRONT_3389, W[26], &C[1941]) })); }
return UNDEF;
}
static V w489(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b489(E, (n > 0 ? A[0] : UNDEF))); }
/* change, avatar-stage.js:72 */
static V b490(V *E) {
bset(E[0].o, E[1].o->v[0]);
(void)js_call(E[2].o->v[0], 0, nullptr);
bset(E[3].o, val(0));
return UNDEF;
}
static V w490(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b490(E)); }
/* a function, avatar-stage.js:56 */
static bool b483(V m_3504) {
return ((eq(get(m_3504, W[699], &C[1943]), S(W[698]))) && (!eq(get(m_3504, W[360], &C[1944]), S(W[750]))));
}
static V w483(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b483((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:56 */
static bool b484(V m_3505) {
return (eq(get(m_3505, W[699], &C[1946]), S(W[725])));
}
static V w484(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b484((n > 0 ? A[0] : UNDEF))); }
/* him, avatar-stage.js:58 */
static V b486(V *E, V g_3508) {
(void)js_mcall(g_3508, W[259], M_save, 0, nullptr);
(void)js_mcall(g_3508, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_3508, W[258], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(HEAD_3386), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3508, W[278], M_clip, 0, nullptr);
(void)js_mcall(V_3365, W[303], M_none, 4, Vs({ g_3508, E[0].o->v[0], js_mcall(V_3365, W[978], M_none, 5, Vs({ E[0].o->v[0], VIEW_3387, N(HEAD_3386), N((float)(0)), N((float)(0)) })), NUL_() }));
(void)js_mcall(g_3508, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w486(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b486(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:77 */
static V b491(V *E, V dt_3516) {
dt_3516 = val(mn(0.05f, num(dt_3516)));
if ((tru(E[0]))) { if ((tru(E[1].o->v[0]) && !tru(E[2].o->v[0]))) { (void)js_mcall(get(E[3], W[991], &C[1959]), W[883], M_none, 2, Vs({ E[4].o->v[0], get(FRONT_3389, W[26], &C[1960]) }));
bset(E[2].o, val(1));
return UNDEF; }
if ((eq(E[2].o->v[0], N((float)(1))))) { if (tru(js_mcall(get(E[3], W[991], &C[1961]), W[995], M_none, 0, nullptr))) { bset(E[2].o, val(2)); } else { return UNDEF; } }
bset(E[5].o, js_add(E[5].o->v[0], dt_3516));
bset(E[6].o, val(mn((float)(1), num(js_add(E[6].o->v[0], (num(dt_3516) / OPENS_S_3384))))));
if (((num(E[6].o->v[0]) >= (float)(1)))) { bset(E[7].o, NUL_()); }
if (tru(E[1].o->v[0])) { (void)js_call(E[8].o->v[0], 1, Vs({ dt_3516 })); } else { if (tru(E[9].o->v[0])) { (void)js_mcall(E[9].o->v[0], W[176], M_none, 1, Vs({ dt_3516 })); } }
if (!tru(E[10].o->v[0])) { return UNDEF; }
V hour_3519 = js_call(HOUR_NEAR_3385, 2, Vs({ js_mcall(E[3], W[352], M_none, 0, nullptr), js_mcall(E[3], W[353], M_none, 0, nullptr) })); (void)hour_3519;
if ((!tru(E[7].o->v[0]) && tru((tru(hour_3519) ? ({ auto t_3557 = E[9].o->v[0]; tru(t_3557) ? B((!tru(E[11].o->v[0]))) : t_3557; }) : ({ auto t_3558 = B((num(E[5].o->v[0]) > (float)(FACE_S_3383))); tru(t_3558) ? ({ auto t_3559 = B((num(get(E[3], W[990], &C[1962])) > (float)(5))); tru(t_3559) ? t_3559 : ({ auto t_3560 = E[11].o->v[0]; tru(t_3560) ? B(!eq(get(E[3], W[990], &C[1963]), N((float)(5)))) : t_3560; }); }) : t_3558; }))))) { (void)js_call(E[12].o->v[0], 0, nullptr); }
(void)js_mcall(E[10].o->v[0], W[176], M_none, 1, Vs({ dt_3516 }));
if (tru(E[7].o->v[0])) { (void)js_mcall(E[7].o->v[0], W[176], M_none, 1, Vs({ dt_3516 })); }
return UNDEF; }
if ((eq(E[13].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[3], W[991], &C[1964]), W[176], M_none, 1, Vs({ dt_3516 }));
float n_3520 = mn((float)(1), (num(dt_3516) * (float)(12))); (void)n_3520;
V was_3521 = ({ auto t_3561 = get(E[14].o->v[0], W[118], &C[1965]); tru(t_3561) ? t_3561 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3521;
set(E[14].o->v[0], W[118], js_arr(Vs({ js_call(mix_3368, 3, Vs({ idx(was_3521, 0), js_mcall(get(E[3], W[991], &C[1966]), W[830], M_none, 0, nullptr), N(n_3520) })), js_call(mix_3368, 3, Vs({ idx(was_3521, 1), js_mcall(get(E[3], W[991], &C[1967]), W[344], M_none, 0, nullptr), N(n_3520) })) }), 2), &C[1968]);
set(E[14].o->v[0], W[928], val((((num(js_mcall(get(E[3], W[991], &C[1969]), W[993], M_none, 0, nullptr)) < 0.24f)) ? 1 : 0)), &C[1970]);
if (!tru(js_mcall(get(E[3], W[991], &C[1971]), W[300], M_none, 0, nullptr))) { bset(E[13].o, val(3));
bset(E[15].o, val(0)); }
return UNDEF; }
if (tru(E[13].o->v[0])) { bset(E[15].o, js_add(E[15].o->v[0], dt_3516));
float p_3522 = b481((num(E[15].o->v[0]) / TRIP_S_3388)); (void)p_3522;
bset(E[16].o, val(((eq(E[13].o->v[0], N((float)(1)))) ? p_3522 : ((float)(1) - p_3522))));
if (((num(E[15].o->v[0]) > (TRIP_S_3388 + 0.3f)))) { if ((eq(E[13].o->v[0], N((float)(1))))) { bset(E[13].o, val(2));
set(E[14].o->v[0], W[928], val(0), &C[1972]);
(void)js_mcall(get(E[3], W[991], &C[1973]), W[227], M_none, 2, Vs({ E[4].o->v[0], N((float)(1)) }));
return UNDEF; }
bset(E[13].o, val(0));
bset(E[17].o, val(0.5f)); } } else { bset(E[17].o, val((num(E[17].o->v[0]) - num(dt_3516))));
if (((num(E[17].o->v[0]) < (float)(0)))) { (void)js_call(E[18].o->v[0], 0, nullptr); } }
(void)js_mcall(E[14].o->v[0], W[176], M_none, 1, Vs({ dt_3516 }));
(void)js_mcall(E[19].o->v[0], W[176], M_none, 3, Vs({ E[14].o->v[0], dt_3516, NUL_() }));
V to_3517 = ((eq(E[13].o->v[0], N((float)(1)))) ? js_mcall(V_3365, W[978], M_none, 5, Vs({ E[14].o->v[0], VIEW_3387, N(HEAD_3386), N((float)(R_3367)), N((float)(R_3367)) })) : js_mcall(V_3365, W[978], M_none, 6, Vs({ E[14].o->v[0], js_arr(Vs({ S(W[504]) }), 1), N((0.86f * (float)(R_3367))), N((float)(R_3367)), N((0.95f * (float)(R_3367))), N((float)(1)) }))); (void)to_3517;
float k_3518 = mn((float)(1), (num(dt_3516) * (float)(5))); (void)k_3518;
if (!tru(E[20].o->v[0])) { bset(E[20].o, ({ V t_3562 = js_objlit(nullptr, nullptr, 0); js_assign(t_3562, to_3517); t_3562; })); } else { set(E[20].o->v[0], W[972], js_call(mix_3368, 3, Vs({ get(E[20].o->v[0], W[972], &C[1974]), get(to_3517, W[972], &C[1975]), N(k_3518) })), &C[1976]);
set(E[20].o->v[0], W[219], js_call(mix_3368, 3, Vs({ get(E[20].o->v[0], W[219], &C[1977]), get(to_3517, W[219], &C[1978]), N(k_3518) })), &C[1979]);
set(E[20].o->v[0], W[89], js_call(mix_3368, 3, Vs({ get(E[20].o->v[0], W[89], &C[1980]), get(to_3517, W[89], &C[1981]), N(k_3518) })), &C[1982]); }
return UNDEF;
}
static V w491(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b491(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:89 */
static V b492(V *E, V parts_3523) {
if ((eq(get(E[0], W[194], &C[1983]), parts_3523))) { return UNDEF; }
set(E[0], W[194], parts_3523, &C[1984]);
if (tru(E[1].o->v[0])) { (void)js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] })); }
return UNDEF;
}
static V w492(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b492(E, (n > 0 ? A[0] : UNDEF))); }
/* page, avatar-stage.js:91 */
static V b494(V *E) {
if (tru(get(E[0], W[935], &C[1985]))) { (void)js_mcall(E[1], W[996], M_clearRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3367))), N((float)((2 * R_3367))) }));
return UNDEF; }
set(E[1], W[264], ((tru(E[2])) ? PAGE_3379 : get(V_3365, W[982], &C[1986])), &C[1987]);
(void)js_mcall(E[1], W[280], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3367))), N((float)((2 * R_3367))) }));
return UNDEF;
}
static V w494(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b494(E)); }
/* it, avatar-stage.js:91 */
static V b495(V *E, V f_3531) {
(void)js_mcall(E[0], W[259], M_save, 0, nullptr);
(void)js_mcall(E[0], W[328], M_translate, 2, Vs({ js_add((float)(R_3367), E[1]), js_add((float)(R_3367), E[2]) }));
(void)js_mcall(E[0], W[330], M_scale, 2, Vs({ E[3], E[3] }));
(void)js_call(f_3531, 0, nullptr);
(void)js_mcall(E[0], W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w495(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b495(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:92 */
static V b496(V *E) {
if ((eq(E[0].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[1], W[991], &C[1988]), W[354], M_none, 2, Vs({ E[2], E[3].o->v[0] })); } else { if (((num(E[4].o->v[0]) > (float)(0)))) { (void)js_mcall(E[2], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2], W[258], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), js_call(mix_3368, 3, Vs({ N((1.5f * (float)(R_3367))), N(HEAD_3386), E[4].o->v[0] })), N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2], W[278], M_clip, 0, nullptr); }
(void)js_mcall(E[2], W[328], M_translate, 2, Vs({ N((float)((-R_3367))), N((float)((-R_3367))) }));
(void)js_mcall(V_3365, W[303], M_none, 4, Vs({ E[2], E[5].o->v[0], E[6].o->v[0], NUL_() })); }
return UNDEF;
}
static V w496(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b496(E)); }
/* a function, avatar-stage.js:93 */
static V b498(V *E) {
if ((eq(E[0].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[1], W[991], &C[1989]), W[354], M_none, 2, Vs({ E[2], E[3].o->v[0] })); } else { (void)js_mcall(E[2], W[330], M_scale, 2, Vs({ get(FRONT_3389, W[26], &C[1990]), get(FRONT_3389, W[26], &C[1991]) }));
(void)js_call(E[3].o->v[0], 1, Vs({ E[2] })); }
return UNDEF;
}
static V w498(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b498(E)); }
/* head, avatar-stage.js:93 */
static V b497(V *E) {
return js_call(E[0], 1, Vs({ js_fn(w498, Vs({ O(E[1].o), E[2], E[3], O(E[4].o) }), 4) }));
}
static V w497(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b497(E)); }
/* a function, avatar-stage.js:94 */
static V b499(V *E) {
return js_mcall(E[0].o->v[0], W[354], M_none, 1, Vs({ E[1] }));
}
static V w499(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b499(E)); }
/* a function, avatar-stage.js:94 */
static V b500(V *E) {
return js_mcall(E[0].o->v[0], W[354], M_none, 1, Vs({ E[1] }));
}
static V w500(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b500(E)); }
/* a function, avatar-stage.js:94 */
static V b501(V *E) {
return js_mcall(E[0].o->v[0], W[984], M_none, 1, Vs({ E[1] }));
}
static V w501(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b501(E)); }
/* a function, avatar-stage.js:90 */
static V b493(V *E, V g_3524, V x_3525, V y_3526, V k_3527) {
(void)js_mcall(g_3524, W[259], M_save, 0, nullptr);
(void)js_mcall(g_3524, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_3524, W[258], M_arc, 5, Vs({ N((float)(R_3367)), N((float)(R_3367)), N((float)(R_3367)), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3524, W[278], M_clip, 0, nullptr);
V page_3528 = js_fn(w494, Vs({ E[0], g_3524, val(tru(E[1])) }), 3); (void)page_3528;
(void)js_call(page_3528, 0, nullptr);
V it_3529 = js_fn(w495, Vs({ g_3524, x_3525, y_3526, k_3527 }), 4); (void)it_3529;
if (!(tru(E[1]))) { if (tru(E[2].o->v[0])) { (void)js_call(it_3529, 1, Vs({ js_fn(w496, Vs({ O(E[3].o), E[0], g_3524, O(E[4].o), O(E[5].o), O(E[6].o), O(E[2].o) }), 7) })); }
(void)js_mcall(g_3524, W[268], M_restore, 0, nullptr);
return UNDEF; }
V head_3530 = js_fn(w497, Vs({ it_3529, O(E[3].o), E[0], g_3524, O(E[4].o) }), 5); (void)head_3530;
if ((eq(E[7].o->v[0], N((float)(1))))) { (void)js_call(head_3530, 0, nullptr);
(void)js_mcall(g_3524, W[268], M_restore, 0, nullptr);
return UNDEF; }
(void)js_mcall(g_3524, W[259], M_save, 0, nullptr);
if (((num(E[8].o->v[0]) < (float)(1)))) { if (tru(E[9].o->v[0])) { (void)js_call(it_3529, 1, Vs({ js_fn(w499, Vs({ O(E[9].o), g_3524 }), 2) })); }
(void)js_mcall(g_3524, W[256], M_beginPath, 0, nullptr);
(void)js_mcall(g_3524, W[258], M_arc, 5, Vs({ N((float)(R_3367)), N((float)(R_3367)), N(mx((float)(1), ((((float)(R_3367) * num(E[8].o->v[0])) * num(E[8].o->v[0])) * ((float)(3) - ((float)(2) * num(E[8].o->v[0])))))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3524, W[278], M_clip, 0, nullptr);
(void)js_call(page_3528, 0, nullptr); }
if (tru(E[10].o->v[0])) { (void)js_call(it_3529, 1, Vs({ js_fn(w500, Vs({ O(E[10].o), g_3524 }), 2) })); } else { if (tru(E[11].o->v[0])) { (void)js_call(it_3529, 1, Vs({ js_fn(w501, Vs({ O(E[11].o), g_3524 }), 2) })); } }
(void)js_mcall(g_3524, W[268], M_restore, 0, nullptr);
if (tru(E[12].o->v[0])) { (void)js_call(head_3530, 0, nullptr); }
if ((tru(get(E[0], W[997], &C[1992])) && !tru(get(E[0], W[935], &C[1993])))) { (void)js_mcall(E[0], W[997], M_none, 1, Vs({ g_3524 })); }
(void)js_mcall(g_3524, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w493(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b493(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-stage.js:96 */
static bool b502(V *E) {
return (tru(E[0]));
}
static V w502(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b502(E)); }
/* a function, avatar-stage.js:96 */
static V b503(V *E) {
(void)js_mcall(get(E[0], W[991], &C[1994]), W[992], M_none, 0, nullptr);
return UNDEF;
}
static V w503(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b503(E)); }
/* a function, avatar-stage.js:55 */
static V b482(V opt_3475) {
Obj *B_3476 = box(UNDEF); Obj *turn_3478 = box(UNDEF); Obj *left_3479 = box(UNDEF); Obj *clock_3480 = box(UNDEF); Obj *stands_3481 = box(UNDEF); Obj *held_3482 = box(UNDEF); Obj *was_3483 = box(UNDEF); Obj *over_3484 = box(UNDEF); Obj *juggled_3485 = box(UNDEF); Obj *no_3486 = box(UNDEF); Obj *trip_3487 = box(UNDEF); Obj *tt_3488 = box(UNDEF); Obj *front_3490 = box(UNDEF); Obj *seen_3492 = box(UNDEF); Obj *life_3493 = box(UNDEF); Obj *DANCES_3494 = box(UNDEF); Obj *JUMPS_3495 = box(UNDEF); Obj *whole_3496 = box(UNDEF); Obj *put_3497 = box(UNDEF); Obj *him_3498 = box(UNDEF); Obj *next_3499 = box(UNDEF); Obj *tell_3500 = box(UNDEF); Obj *before_3501 = box(UNDEF); Obj *change_3502 = box(UNDEF); bset(put_3497, js_fn(w485, Vs({ O(whole_3496), opt_3475, O(B_3476) }), 3)); bset(next_3499, js_fn(w487, Vs({ O(turn_3478), O(JUMPS_3495), O(DANCES_3494), O(trip_3487), O(tt_3488), O(B_3476), O(left_3479) }), 7)); bset(tell_3500, js_fn(w488, Vs({ O(no_3486), opt_3475, O(stands_3481), O(juggled_3485), O(front_3490), O(trip_3487), O(clock_3480), O(held_3482) }), 8)); bset(before_3501, js_fn(w489, Vs({ O(B_3476), O(trip_3487), opt_3475, O(left_3479), O(life_3493), O(seen_3492), O(him_3498) }), 7)); bset(change_3502, js_fn(w490, Vs({ O(was_3483), O(clock_3480), O(tell_3500), O(over_3484) }), 4)); bset(B_3476, NUL_());
Obj *cam_3477 = box(NUL_());
bset(turn_3478, val(0));
bset(left_3479, val(1.2f));
bset(clock_3480, NUL_());
bset(stands_3481, NUL_());
bset(held_3482, val(0));
bset(was_3483, NUL_());
bset(over_3484, val(1));
bset(juggled_3485, val(false));
bset(no_3486, val(b460((float)(5))));
bset(trip_3487, val(0));
bset(tt_3488, val(0));
Obj *close_3489 = box(val(0));
bset(front_3490, val(false));
bool known_3491 = false; (void)known_3491;
bset(seen_3492, val(0));
bset(life_3493, b465());
bset(DANCES_3494, js_mcall(get(M_3366, W[797], &C[1942]), W[301], M_filter, 1, Vs({ js_fn(w483, nullptr, 0) })));
bset(JUMPS_3495, js_mcall(get(M_3366, W[797], &C[1945]), W[301], M_filter, 1, Vs({ js_fn(w484, nullptr, 0) })));
bset(whole_3496, NUL_());

bset(him_3498, js_fn(w486, Vs({ O(B_3476) }), 1));




if (((num(get(opt_3475, W[42], &C[1947])) > (float)(0)))) { (void)js_call(put_3497->v[0], 1, Vs({ ((eq(get(opt_3475, W[42], &C[1948]), N((float)(2)))) ? js_mcall(P_3363, W[46], M_none, 1, Vs({ N(((float)(1) + b460((float)(999999)))) })) : get(opt_3475, W[54], &C[1949])) }));
(void)js_mcall(B_3476->v[0], W[828], M_none, 1, Vs({ idle_3370 }));
(void)js_mcall(B_3476->v[0], W[176], M_none, 1, Vs({ N(0.05f) })); }
if ((((num(get(opt_3475, W[42], &C[1950])) >= (float)(0))) && (tru(get(opt_3475, W[990], &C[1951])) || !tru(get(opt_3475, W[42], &C[1952]))))) { bset(stands_3481, (tru(get(opt_3475, W[42], &C[1953])) ? b475(B_3476->v[0]) : b469(get(opt_3475, W[994], &C[1954])))); }
if (tru(get(opt_3475, W[990], &C[1955]))) { (void)js_call(tell_3500->v[0], 0, nullptr); }
if (tru(front_3490->v[0])) { bset(over_3484, val(0));
bset(left_3479, val((num(get(FRONT_3389, W[224], &C[1956])) / (float)(2)))); }
bool dark_3503 = (((num(get(opt_3475, W[42], &C[1957])) <= (float)(0))) || !!tru(get(opt_3475, W[990], &C[1958]))); (void)dark_3503;
return js_objlit(KT[350], Vs({ js_fn(w491, Vs({ val(dark_3503), O(front_3490), O(seen_3492), opt_3475, O(him_3498), O(held_3482), O(over_3484), O(was_3483), O(before_3501), O(stands_3481), O(clock_3480), O(juggled_3485), O(change_3502), O(trip_3487), O(B_3476), O(tt_3488), O(close_3489), O(left_3479), O(next_3499), O(life_3493), O(cam_3477) }), 21), js_fn(w492, Vs({ opt_3475, O(B_3476), O(put_3497), O(whole_3496) }), 4), js_fn(w493, Vs({ opt_3475, val(dark_3503), O(cam_3477), O(trip_3487), O(him_3498), O(close_3489), O(B_3476), O(seen_3492), O(over_3484), O(was_3483), O(clock_3480), O(stands_3481), O(front_3490) }), 13), js_fn(w502, Vs({ val(dark_3503) }), 1), js_fn(w503, Vs({ opt_3475 }), 1) }), 5);
return UNDEF;
}
static V w482(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b482((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-stage.js */
static void s504(void) {
alive_3374 = js_fn(w465, nullptr, 0); less_3377 = js_fn(w467, nullptr, 0); jonemo_3381 = js_fn(w469, nullptr, 0); other_3382 = js_fn(w475, nullptr, 0); 
P_3363 = get(js_global("window"), W[688], &C[1897]);
Y_3364 = get(js_global("window"), W[878], &C[1898]);
V_3365 = get(js_global("window"), W[672], &C[1899]);
M_3366 = get(js_global("window"), W[801], &C[1900]);
R_3367 = 180;
V t_3545 = Y_3364; mix_3368 = get(t_3545, W[874], &C[1901]);
any_3369 = js_fn(w460, nullptr, 0);
idle_3370 = js_mcall(M_3366, W[798], M_none, 1, Vs({ S(W[704]) }));
rest_3371 = ({ V t_3547 = js_objlit(nullptr, nullptr, 0); js_assign(t_3547, idle_3370); js_put(t_3547, W[701], N((float)(0))); js_put(t_3547, W[700], js_arr(Vs({ idx(get(idle_3370, W[700], &C[1902]), 0), ({ V t_3548 = js_objlit(nullptr, nullptr, 0); js_assign(t_3548, idx(get(idle_3370, W[700], &C[1903]), 1)); js_put(t_3548, W[253], N(0.5f)); t_3548; }) }), 2)); t_3547; });
again_3372 = js_fn(w461, nullptr, 0);
start_3373 = js_fn(w464, nullptr, 0);

set(js_global("window"), W[987], js_objlit(KT[347], Vs({ start_3373, alive_3374 }), 2), &C[1906]);
BOXES_3375 = js_arr(Vs({ S(W[174]), S(W[368]), S(W[95]), S(W[94]), S(W[372]), S(W[388]), S(W[175]), S(W[374]), S(W[375]), S(W[173]), S(W[379]), S(W[199]), S(W[243]), S(W[383]), S(W[386]), S(W[390]) }), 16);
NOTHING_3376 = js_objlit(KT[348], Vs({ S(W[420]), S(W[656]) }), 2);

set(js_global("window"), W[988], js_fn(w468, nullptr, 0), &C[1910]);
E_3378 = 30;
PAGE_3379 = S(W[331]);
LINES_3380 = js_arr(Vs({ S(W[332]), PAGE_3379 }), 2);


FACE_S_3383 = 60;
OPENS_S_3384 = 0.7f;
HOUR_NEAR_3385 = ({ auto t_3553 = js_fn(w480, nullptr, 0); set(js_global("window"), W[989], t_3553, &C[1911]); t_3553; });
HEAD_3386 = (0.8f * (float)(R_3367));
VIEW_3387 = js_arr(Vs({ S(W[510]), N(1.25f) }), 2);
TRIP_S_3388 = 1.4f;
FRONT_3389 = get(get(get(js_global("window"), W[252], &C[1912]), W[251], &C[1913]), W[245], &C[1914]);
soft_3390 = js_fn(w481, nullptr, 0);
set(js_global("window"), W[998], js_fn(w482, nullptr, 0), &C[1995]);

}
/* beside, avatar-round.js:17 */
static V b516(V *E, V way_3655) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[1996]), S(W[42])))) { if (!tru(E[1].o->v[0])) { setidx(E[2].o->v[0], 0, get(E[3].o->v[0], W[814], &C[1997])); }
return (((num(js_add(E[1].o->v[0], way_3655)) < (float)(0))) ? NUL_() : js_call(E[4].o->v[0], 1, Vs({ js_add(E[1].o->v[0], way_3655) }))); }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[1998]), S(W[45])))) { return get(E[3].o->v[0], W[814], &C[1999]); }
float n_3656 = js_len(get(js_call(E[5].o->v[0], 0, nullptr), W[361], &C[2000])); (void)n_3656;
return js_mcall(E[6].o->v[0], W[684], M_none, 4, Vs({ get(E[3].o->v[0], W[814], &C[2001]), get(js_call(E[5].o->v[0], 0, nullptr), W[360], &C[2002]), S(W[25]), N(fmodf(num(js_add(js_add(get(idx(get(E[3].o->v[0], W[814], &C[2003]), get(js_call(E[5].o->v[0], 0, nullptr), W[360], &C[2004])), W[356], &C[2005]), way_3655), n_3656)), n_3656)) }));
return UNDEF;
}
static V w516(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b516(E, (n > 0 ? A[0] : UNDEF))); }
/* wear, avatar-round.js:21 */
static V b517(V *E, V av_3657) {
(void)js_mcall(E[0].o->v[0], W[827], M_none, 1, Vs({ av_3657 }));
return UNDEF;
}
static V w517(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b517(E, (n > 0 ? A[0] : UNDEF))); }
/* take, avatar-round.js:22 */
static V b518(V *E, V way_3658) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2006]), S(W[45])))) { (void)js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], way_3658) }));
return UNDEF; }
V av_3659 = js_call(E[3].o->v[0], 1, Vs({ way_3658 })); (void)av_3659;
if (!tru(av_3659)) { return UNDEF; }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2007]), S(W[42])))) { bset(E[4].o, js_add(E[4].o->v[0], way_3658)); }
(void)js_call(E[5].o->v[0], 1, Vs({ av_3659 }));
bset(E[6].o, val(0));
(void)js_call(E[7].o->v[0], 0, nullptr);
return UNDEF;
}
static V w518(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b518(E, (n > 0 ? A[0] : UNDEF))); }
/* play, avatar-round.js:25 */
static V b519(V *E, V i_3660) {
bset(E[0].o, js_call(E[1].o->v[0], 1, Vs({ i_3660 })));
V m_3661 = js_call(E[2].o->v[0], 1, Vs({ E[0].o->v[0] })); (void)m_3661;
(void)js_call(E[3].o->v[0], 1, Vs({ m_3661 }));
bset(E[4].o, val(0));
(void)js_call(E[5].o->v[0], 0, nullptr);
return UNDEF;
}
static V w519(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b519(E, (n > 0 ? A[0] : UNDEF))); }
/* go, avatar-round.js:27 */
static V b521(V *E, V i_3663, V a_3664) {
V was_3665 = get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2008]); (void)was_3665;
bset(E[1].o, js_call(E[2].o->v[0], 3, Vs({ i_3663, N((float)(0)), N((js_len(E[3].o->v[0]) - (float)(1))) })));
bset(E[4].o, ((tru(a_3664) && tru(js_mcall(get(js_call(E[0].o->v[0], 0, nullptr), W[49], &C[2009]), W[296], M_includes, 1, Vs({ a_3664 })))) ? a_3664 : S(W[25])));
bset(E[5].o, val(0));
bset(E[6].o, val(0));
bset(E[7].o, NUL_());
bset(E[8].o, NUL_());
bset(E[9].o, val(0));
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2010]), S(W[45])))) { if ((!eq(was_3665, S(W[45])))) { (void)js_call(E[10].o->v[0], 1, Vs({ js_call(E[11].o->v[0], 1, Vs({ E[12].o->v[0] })) })); } } else { if ((eq(was_3665, S(W[45])))) { (void)js_mcall(E[13].o->v[0], W[828], M_none, 1, Vs({ E[14].o->v[0] })); } }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2011]), S(W[42])))) { bset(E[15].o, js_arr(Vs({ get(E[13].o->v[0], W[814], &C[2012]) }), 1));
bset(E[16].o, val(0)); }
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w521(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b521(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:32 */
static bool b523(V p_3667) {
return (eq(get(p_3667, W[360], &C[2014]), S(W[246])));
}
static V w523(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b523((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:32 */
static V b524(V *E) {
return js_objlit(KT[351], Vs({ E[0].o->v[0] }), 1);
}
static V w524(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b524(E)); }
/* anyone, avatar-round.js:31 */
static V b522(V *E) {
(void)js_call(E[0].o->v[0], 0, nullptr);
V av_3666 = js_mcall(E[1].o->v[0], W[46], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })); (void)av_3666;
bset(E[2].o, js_add((float)(1), js_mcall(get(E[1].o->v[0], W[674], &C[2013]), W[999], M_findIndex, 1, Vs({ js_fn(w523, nullptr, 0) }))));
bset(E[3].o, S(W[25]));
bset(E[4].o, E[2].o->v[0]);
bset(E[5].o, val(0));
bset(E[6].o, NUL_());
bset(E[7].o, val(0));
bset(E[8].o, js_arr(Vs({ av_3666 }), 1));
bset(E[9].o, val(0));
(void)js_call(E[10].o->v[0], 1, Vs({ av_3666 }));
bset(E[11].o, get(E[12].o->v[0], W[85], &C[2015]));
bset(E[13].o, val(1));
(void)js_mcall(E[14].o->v[0], W[828], M_none, 2, Vs({ js_mcall(E[15].o->v[0], W[798], M_none, 1, Vs({ S(W[121]) })), js_fn(w524, Vs({ O(E[16].o) }), 1) }));
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w522(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b522(E)); }
/* to, avatar-round.js:37 */
static V b525(V *E, V i_3668) {
bset(E[0].o, js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(i_3668))), N((float)(0)), E[2].o->v[0] })));
return UNDEF;
}
static V w525(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b525(E, (n > 0 ? A[0] : UNDEF))); }
/* roll, avatar-round.js:38 */
static V b526(V *E, V p_3669) {
bset(E[0].o, p_3669);
V i_3670 = js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(p_3669))), N((float)(0)), E[2].o->v[0] })); (void)i_3670;
if ((!eq(i_3670, E[3].o->v[0]))) { (void)js_call(E[4].o->v[0], 1, Vs({ i_3670 })); }
return UNDEF;
}
static V w526(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b526(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:39 */
static float b528(V *E, V s_3672) {
return (num(get(js_mcall(E[0].o->v[0], W[286], M_measureText, 1, Vs({ get(s_3672, W[506], &C[2018]) })), W[287], &C[2019])) / num(E[1]));
}
static V w528(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b528(E, (n > 0 ? A[0] : UNDEF))); }
/* widths, avatar-round.js:39 */
static V b527(V *E) {
float px_3671 = (num(get(E[0].o->v[0], W[58], &C[2016])) * num(E[1].o->v[0])); (void)px_3671;
set(E[2].o->v[0], W[285], js_add(js_add(js_add(S(W[1000]), px_3671), S(W[1001])), E[3].o->v[0]), &C[2017]);
bset(E[4].o, js_mcall(E[5].o->v[0], W[297], M_map, 1, Vs({ js_fn(w528, Vs({ O(E[2].o), val(px_3671) }), 2) })));
return UNDEF;
}
static V w527(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b527(E)); }
/* settle, avatar-round.js:46 */
static V b536(V *E) {
if (tru(E[0].o->v[0])) { V w_3675 = get(E[0].o->v[0], W[833], &C[2020]); (void)w_3675;
bset(E[0].o, NUL_());
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
if (tru(w_3675)) { (void)js_call(E[3].o->v[0], 1, Vs({ w_3675 })); } }
return UNDEF;
}
static V w536(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b536(E)); }
/* press, avatar-round.js:47 */
static V b537(V *E, V p_3676) {
V from_3677 = ((eq(E[0].o->v[0], NUL_())) ? E[1].o->v[0] : E[0].o->v[0]); (void)from_3677;
(void)js_call(E[2].o->v[0], 0, nullptr);
bset(E[3].o, val(0));
bset(E[0].o, NUL_());
bset(E[4].o, js_objlit(KT[352], Vs({ p_3676, p_3676, E[5].o->v[0], E[6].o->v[0], from_3677, NUL_(), js_arr(Vs({ ({ V t_3830 = js_arr(nullptr, 0); js_push(t_3830, E[5].o->v[0]); js_push_all(t_3830, p_3676); t_3830; }) }), 1), (((tru(js_call(E[7].o->v[0], 0, nullptr)) && (!eq(E[8].o->v[0], S(W[25])))) && !tru(js_call(E[9].o->v[0], 0, nullptr))) ? idx(idx(get(E[10].o->v[0], W[814], &C[2021]), get(js_call(E[11].o->v[0], 0, nullptr), W[360], &C[2022])), E[8].o->v[0]) : N((float)(0))), ((tru(js_call(E[7].o->v[0], 0, nullptr)) && tru(js_call(E[9].o->v[0], 0, nullptr))) ? idx(idx(get(E[10].o->v[0], W[814], &C[2023]), get(js_call(E[11].o->v[0], 0, nullptr), W[360], &C[2024])), js_call(E[12].o->v[0], 0, nullptr)) : N((float)(0))), B(false) }), 10));
(void)js_call(E[13].o->v[0], 1, Vs({ p_3676 }));
return UNDEF;
}
static V w537(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b537(E, (n > 0 ? A[0] : UNDEF))); }
/* drag, avatar-round.js:48 */
static V b538(V *E, V p_3678) {
(void)js_call(E[0].o->v[0], 1, Vs({ p_3678 }));
if (!tru(E[1].o->v[0])) { return UNDEF; }
V d_3679 = E[1].o->v[0]; (void)d_3679;
float dx_3680 = (num(idx(p_3678, 0)) - num(idx(get(d_3679, W[703], &C[2025]), 0))); (void)dx_3680;
float dy_3681 = (num(idx(p_3678, 1)) - num(idx(get(d_3679, W[703], &C[2026]), 1))); (void)dy_3681;
set(d_3679, W[1002], p_3678, &C[2027]);
(void)js_mcall(get(d_3679, W[1005], &C[2028]), W[270], M_push, 1, Vs({ ({ V t_3831 = js_arr(nullptr, 0); js_push(t_3831, E[2].o->v[0]); js_push_all(t_3831, p_3678); t_3831; }) }));
if (((js_len(get(d_3679, W[1005], &C[2029])) > (float)(6)))) { (void)js_mcall(get(d_3679, W[1005], &C[2030]), W[1008], M_shift, 0, nullptr); }
if (tru(get(d_3679, W[816], &C[2031]))) { (void)js_mcall(E[3].o->v[0], W[840], M_none, 1, Vs({ js_call(E[4].o->v[0], 1, Vs({ p_3678 })) }));
return UNDEF; }
if (!tru(get(d_3679, W[1004], &C[2032]))) { if (((hyp(dx_3680, dy_3681) < (float)(9)))) { return UNDEF; }
set(d_3679, W[1004], (((fabsf(dx_3680) > fabsf(dy_3681))) ? S(W[219]) : S(W[89])), &C[2033]);
if (((eq(get(d_3679, W[1004], &C[2034]), S(W[89]))) && (!eq(E[5].o->v[0], get(d_3679, W[5], &C[2035]))))) { (void)js_call(E[6].o->v[0], 1, Vs({ get(d_3679, W[5], &C[2036]) })); } }
if ((eq(get(d_3679, W[1004], &C[2037]), S(W[219])))) { V u_3682 = js_call(E[7].o->v[0], 3, Vs({ N((dx_3680 / (((float)(2) * num(E[8].o->v[0])) * num(E[9].o->v[0])))), N((float)((-1))), N((float)(1)) })); (void)u_3682;
float n_3683 = ((num(get(d_3679, W[5], &C[2038])) - num(u_3682)) + ((num(get(d_3679, W[1003], &C[2039])) - num(get(d_3679, W[5], &C[2040]))) * ((float)(1) - fabsf(num(u_3682))))); (void)n_3683;
(void)js_call(E[6].o->v[0], 1, Vs({ (((n_3683 < (float)(0))) ? N((n_3683 * 0.3f)) : (((n_3683 > num(E[10].o->v[0]))) ? js_add(E[10].o->v[0], ((n_3683 - num(E[10].o->v[0])) * 0.3f)) : N(n_3683))) }));
return UNDEF; }
{ if ((eq(E[11].o->v[0], S(W[25])))) { int w_3684 = (((dy_3681 < (float)(0))) ? 1 : (-1)); (void)w_3684;
V ok_3685 = js_call(E[12].o->v[0], 1, Vs({ N((float)(w_3684)) })); (void)ok_3685;
bset(E[13].o, val((tru(ok_3685) ? dy_3681 : (dy_3681 * 0.25f))));
if (((((!eq(get(js_call(E[14].o->v[0], 0, nullptr), W[360], &C[2041]), S(W[45]))) && tru(ok_3685)) && !tru(js_call(E[15].o->v[0], 0, nullptr))) && (!tru(E[16].o->v[0]) || (!eq(get(E[16].o->v[0], W[101], &C[2042]), N((float)(w_3684))))))) { bset(E[16].o, js_objlit(KT[353], Vs({ N((float)(w_3684)), js_mcall(E[17].o->v[0], W[866], M_none, 2, Vs({ E[3].o->v[0], ok_3685 })) }), 2)); }
if (((tru(js_call(E[15].o->v[0], 0, nullptr)) && tru(ok_3685)) && (!tru(E[16].o->v[0]) || (!eq(get(E[16].o->v[0], W[101], &C[2043]), N((float)(w_3684))))))) { bset(E[16].o, js_objlit(KT[353], Vs({ N((float)(w_3684)), js_mcall(E[17].o->v[0], W[866], M_none, 2, Vs({ E[3].o->v[0], ok_3685 })) }), 2)); }
if (!tru(ok_3685)) { bset(E[16].o, NUL_()); } } else { if (tru(js_call(E[18].o->v[0], 0, nullptr))) { float n_3686 = js_len(js_call(E[19].o->v[0], 0, nullptr)); (void)n_3686;
V f_3687 = js_call(E[7].o->v[0], 3, Vs({ N((num(get(d_3679, W[1007], &C[2044])) - (dy_3681 / num(E[20].o->v[0])))), N((float)(0)), N((n_3686 - (float)(1))) })); (void)f_3687;
float i_3688 = rnd(num(f_3687)); (void)i_3688;
bset(E[21].o, val((num(f_3687) - i_3688)));
if ((!eq(N(i_3688), idx(idx(get(E[3].o->v[0], W[814], &C[2045]), get(js_call(E[22].o->v[0], 0, nullptr), W[360], &C[2046])), js_call(E[23].o->v[0], 0, nullptr))))) { (void)js_call(E[24].o->v[0], 1, Vs({ js_mcall(E[25].o->v[0], W[684], M_none, 4, Vs({ get(E[3].o->v[0], W[814], &C[2047]), get(js_call(E[22].o->v[0], 0, nullptr), W[360], &C[2048]), E[11].o->v[0], N(i_3688) })) }));
(void)js_call(E[26].o->v[0], 0, nullptr); } } else { V v_3689 = js_call(E[7].o->v[0], 1, Vs({ N((num(get(d_3679, W[1006], &C[2049])) - (dy_3681 / num(E[27].o->v[0])))) })); (void)v_3689;
(void)js_call(E[24].o->v[0], 1, Vs({ js_mcall(E[25].o->v[0], W[684], M_none, 4, Vs({ get(E[3].o->v[0], W[814], &C[2050]), get(js_call(E[22].o->v[0], 0, nullptr), W[360], &C[2051]), E[11].o->v[0], N((rnd((num(v_3689) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[26].o->v[0], 0, nullptr); } } }
return UNDEF;
}
static V w538(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b538(E, (n > 0 ? A[0] : UNDEF))); }
/* end, avatar-round.js:56 */
static V b539(V *E) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
if ((eq(get(js_call(E[1].o->v[0], 0, nullptr), W[360], &C[2052]), S(W[45])))) { bset(E[2].o, val(0)); }
V d_3690 = E[0].o->v[0]; (void)d_3690;
V p_3691 = get(d_3690, W[1002], &C[2053]); (void)p_3691;
V a_3692 = idx(get(d_3690, W[1005], &C[2054]), 0); (void)a_3692;
V z_3693 = idx(get(d_3690, W[1005], &C[2055]), (js_len(get(d_3690, W[1005], &C[2056])) - (float)(1))); (void)z_3693;
float dt_3694 = mx((float)(16), (num(idx(z_3693, 0)) - num(idx(a_3692, 0)))); (void)dt_3694;
float vx_3695 = ((num(idx(z_3693, 1)) - num(idx(a_3692, 1))) / dt_3694); (void)vx_3695;
float vy_3696 = ((num(idx(z_3693, 2)) - num(idx(a_3692, 2))) / dt_3694); (void)vy_3696;
float dx_3697 = (num(idx(p_3691, 0)) - num(idx(get(d_3690, W[703], &C[2057]), 0))); (void)dx_3697;
float dy_3698 = (num(idx(p_3691, 1)) - num(idx(get(d_3690, W[703], &C[2058]), 1))); (void)dy_3698;
bset(E[0].o, NUL_());
if (tru(get(d_3690, W[816], &C[2059]))) { { V l_3832 = get(E[3].o->v[0], W[344], &C[2060]); if (l_3832.t != T_OBJ || l_3832.o->kind != K_ARR) js_bad("for of"); else for (int i_3833 = 0; i_3833 < l_3832.o->n; i_3833++) { V v_3701 = l_3832.o->v[i_3833]; (void)v_3701; { ({ V t_3835 = v_3701; auto t_3836 = 0; auto t_3837 = js_add(idx(t_3835, t_3836), (num(js_call(E[4].o->v[0], 3, Vs({ N(((vx_3695 * (float)(1000)) / num(get(E[5].o->v[0], W[972], &C[2061])))), N((float)((-22))), N((float)(22)) }))) * 0.8f)); setidx(t_3835, t_3836, t_3837); (void)0; });
({ V t_3838 = v_3701; auto t_3839 = 1; auto t_3840 = js_add(idx(t_3838, t_3839), (num(js_call(E[4].o->v[0], 3, Vs({ N((((-vy_3696) * (float)(1000)) / num(get(E[5].o->v[0], W[972], &C[2062])))), N((float)((-22))), N((float)(26)) }))) * 0.8f)); setidx(t_3838, t_3839, t_3840); (void)0; }); } } }
(void)js_mcall(E[3].o->v[0], W[841], M_none, 0, nullptr);
return UNDEF; }
if (!tru(get(d_3690, W[1004], &C[2063]))) { if ((!eq(E[6].o->v[0], get(d_3690, W[5], &C[2064])))) { bset(E[7].o, get(d_3690, W[5], &C[2065])); }
return js_call(E[8].o->v[0], 1, Vs({ p_3691 })); }
if ((eq(get(d_3690, W[1004], &C[2066]), S(W[219])))) { bool yes_3702 = ((((fabsf(dx_3697) > (num(E[9].o->v[0]) * num(E[10].o->v[0])))) || ((fabsf(vx_3695) > num(E[11].o->v[0])))) && ((sgn(({ auto t_3841 = vx_3695; tru(t_3841) ? t_3841 : dx_3697; })) == sgn(dx_3697)))); (void)yes_3702;
(void)js_call(E[12].o->v[0], 1, Vs({ N((num(get(d_3690, W[5], &C[2067])) - ((yes_3702) ? sgn(dx_3697) : (float)(0)))) }));
return UNDEF; }
if ((!eq(E[13].o->v[0], S(W[25])))) { bset(E[14].o, val(0));
return UNDEF; }
int w_3699 = (((num(E[15].o->v[0]) < (float)(0))) ? 1 : (-1)); (void)w_3699;
V yes_3700 = ({ auto t_3842 = B(((((fabsf(dy_3698) > (num(E[9].o->v[0]) * num(E[10].o->v[0])))) || ((fabsf(vy_3696) > num(E[11].o->v[0])))) && ((sgn(({ auto t_3843 = vy_3696; tru(t_3843) ? t_3843 : dy_3698; })) == sgn(dy_3698))))); tru(t_3842) ? js_call(E[16].o->v[0], 1, Vs({ N((float)(w_3699)) })) : t_3842; }); (void)yes_3700;
bset(E[17].o, js_objlit(KT[354], Vs({ N((float)((tru(yes_3700) ? w_3699 : 0))), N((tru(yes_3700) ? ((float)((-w_3699)) * num(js_call(E[18].o->v[0], 0, nullptr))) : (float)(0))) }), 2));
return UNDEF;
}
static V w539(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b539(E)); }
/* a function, avatar-round.js:73 */
static V b543(V *E) {
return js_objlit(KT[351], Vs({ E[0].o->v[0] }), 1);
}
static V w543(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b543(E)); }
/* tap, avatar-round.js:64 */
static V b542(V *E, V p_3705) {
if ((((fabsf((num(idx(p_3705, 0)) - (num(idx(get(E[0].o->v[0], W[46], &C[2068]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[77], &C[2069])) * num(E[1].o->v[0])))) && ((fabsf((num(idx(p_3705, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[46], &C[2070]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[77], &C[2071])) * num(E[1].o->v[0])))))) { return js_call(E[2].o->v[0], 0, nullptr); }
if ((tru(get(E[3].o->v[0], W[47], &C[2072])) && ((hyp((num(idx(p_3705, 0)) - (num(js_call(E[4].o->v[0], 0, nullptr)) * num(E[1].o->v[0]))), (num(idx(p_3705, 1)) - (num(get(E[0].o->v[0], W[162], &C[2073])) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[1010], &C[2074])) * num(E[1].o->v[0])))))) { if (!tru(js_mcall(E[3].o->v[0], W[48], M_none, 0, nullptr))) { (void)js_mcall(E[3].o->v[0], W[47], M_none, 0, nullptr); }
bset(E[5].o, get(E[0].o->v[0], W[82], &C[2075]));
return UNDEF; }
{ V l_3844 = E[6].o->v[0]; if (l_3844.t != T_OBJ || l_3844.o->kind != K_ARR) js_bad("for of"); else for (int i_3845 = 0; i_3845 < l_3844.o->n; i_3845++) { V w_3707 = l_3844.o->v[i_3845]; (void)w_3707; { if ((((fabsf((num(idx(p_3705, 0)) - num(get(w_3707, W[219], &C[2076])))) < ((num(get(w_3707, W[101], &C[2077])) / (float)(2)) + (float)(6)))) && ((fabsf((num(idx(p_3705, 1)) - num(get(w_3707, W[89], &C[2078])))) < (float)(22))))) { bset(E[7].o, get(w_3707, W[880], &C[2079]));
bset(E[8].o, val(0));
(void)js_call(E[9].o->v[0], 0, nullptr);
return UNDEF; } } } }
if (((hyp(num(idx(p_3705, 0)), (num(idx(p_3705, 1)) - (num(get(E[0].o->v[0], W[65], &C[2080])) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[64], &C[2081])) * num(E[1].o->v[0]))))) { if (tru(E[10].o->v[0])) { V x_3708 = idx(p_3705, 0); (void)x_3708;
V i_3709 = E[11].o->v[0]; (void)i_3709;
while ((((num(x_3708) > ((((num(idx(E[10].o->v[0], i_3709)) / (float)(2)) * num(get(E[0].o->v[0], W[58], &C[2082]))) + (num(get(E[0].o->v[0], W[61], &C[2083])) / (float)(2))) * num(E[1].o->v[0])))) && ((num(i_3709) < num(E[12].o->v[0]))))) { x_3708 = val((num(x_3708) - num(js_call(E[13].o->v[0], 1, Vs({ i_3709 })))));
(void)({ float t_3847 = num(i_3709); i_3709 = val((t_3847 + 1)); t_3847; }); }
while ((((num(x_3708) < ((-(((num(idx(E[10].o->v[0], i_3709)) / (float)(2)) * num(get(E[0].o->v[0], W[58], &C[2084]))) + (num(get(E[0].o->v[0], W[61], &C[2085])) / (float)(2)))) * num(E[1].o->v[0])))) && ((num(i_3709) > (float)(0))))) { (void)({ float t_3848 = num(i_3709); i_3709 = val((t_3848 + -1)); t_3848; });
x_3708 = js_add(x_3708, js_call(E[13].o->v[0], 1, Vs({ i_3709 }))); }
(void)js_call(E[14].o->v[0], 1, Vs({ i_3709 })); }
return UNDEF; }
if (((((tru(js_call(E[15].o->v[0], 0, nullptr)) && (!eq(E[7].o->v[0], S(W[25])))) && ((fabsf((num(idx(p_3705, 0)) - (num(get(E[0].o->v[0], W[70], &C[2086])) * num(E[1].o->v[0])))) < (0.16f * num(E[1].o->v[0]))))) && ((num(idx(p_3705, 1)) > ((num(idx(get(E[0].o->v[0], W[71], &C[2087]), 0)) - 0.12f) * num(E[1].o->v[0]))))) && ((num(idx(p_3705, 1)) < (num(js_add(idx(get(E[0].o->v[0], W[71], &C[2088]), 1), 0.12f)) * num(E[1].o->v[0])))))) { if (!tru(js_call(E[16].o->v[0], 0, nullptr))) { (void)js_call(E[17].o->v[0], 1, Vs({ js_mcall(E[18].o->v[0], W[684], M_none, 4, Vs({ get(E[19].o->v[0], W[814], &C[2089]), get(js_call(E[20].o->v[0], 0, nullptr), W[360], &C[2090]), E[7].o->v[0], N((rnd((num(js_call(E[21].o->v[0], 1, Vs({ N((((num(idx(get(E[0].o->v[0], W[71], &C[2091]), 1)) * num(E[1].o->v[0])) - num(idx(p_3705, 1))) / num(E[22].o->v[0]))) }))) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[9].o->v[0], 0, nullptr);
return UNDEF; }
V i_3710 = js_add(idx(idx(get(E[19].o->v[0], W[814], &C[2092]), get(js_call(E[20].o->v[0], 0, nullptr), W[360], &C[2093])), js_call(E[23].o->v[0], 0, nullptr)), rnd(((num(idx(p_3705, 1)) - ((num(js_add(idx(get(E[0].o->v[0], W[71], &C[2094]), 0), idx(get(E[0].o->v[0], W[71], &C[2095]), 1))) / (float)(2)) * num(E[1].o->v[0]))) / num(E[24].o->v[0])))); (void)i_3710;
if ((((num(i_3710) >= (float)(0))) && ((num(i_3710) < js_len(js_call(E[25].o->v[0], 0, nullptr)))))) { (void)js_call(E[17].o->v[0], 1, Vs({ js_mcall(E[18].o->v[0], W[684], M_none, 4, Vs({ get(E[19].o->v[0], W[814], &C[2096]), get(js_call(E[20].o->v[0], 0, nullptr), W[360], &C[2097]), E[7].o->v[0], i_3710 })) }));
(void)js_call(E[9].o->v[0], 0, nullptr); }
return UNDEF; }
if ((eq(get(js_call(E[26].o->v[0], 0, nullptr), W[360], &C[2098]), S(W[45])))) { (void)js_call(E[27].o->v[0], 1, Vs({ js_call(E[28].o->v[0], 1, Vs({ E[29].o->v[0] })) }));
return UNDEF; }
V m_3706 = idx(js_arr(Vs({ S(W[724]), S(W[121]), S(W[736]) }), 3), floorf((js_random() * (float)(3)))); (void)m_3706;
(void)js_mcall(E[19].o->v[0], W[828], M_none, 2, Vs({ js_mcall(E[30].o->v[0], W[798], M_none, 1, Vs({ m_3706 })), js_fn(w543, Vs({ O(E[31].o) }), 1) }));
return UNDEF;
}
static V w542(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b542(E, (n > 0 ? A[0] : UNDEF))); }
/* key, avatar-round.js:75 */
static V b544(V *E, V k_3711) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if (((eq(k_3711, S(W[1011]))) || (eq(k_3711, S(W[1012]))))) { return js_call(E[1].o->v[0], 1, Vs({ js_add(((eq(E[2].o->v[0], NUL_())) ? E[3].o->v[0] : E[2].o->v[0]), (float)(((eq(k_3711, S(W[1012]))) ? 1 : (-1)))) })); }
int w_3712 = ((eq(k_3711, S(W[1013]))) ? 1 : (-1)); (void)w_3712;
if ((eq(E[4].o->v[0], S(W[25])))) { V ok_3713 = js_call(E[5].o->v[0], 1, Vs({ N((float)(w_3712)) })); (void)ok_3713;
if (!tru(ok_3713)) { return UNDEF; }
if ((eq(get(js_call(E[6].o->v[0], 0, nullptr), W[360], &C[2099]), S(W[45])))) { return js_call(E[7].o->v[0], 1, Vs({ N((float)(w_3712)) })); }
bset(E[8].o, js_objlit(KT[353], Vs({ N((float)(w_3712)), js_mcall(E[9].o->v[0], W[866], M_none, 2, Vs({ E[10].o->v[0], ok_3713 })) }), 2));
bset(E[11].o, val((-w_3712)));
bset(E[12].o, js_objlit(KT[354], Vs({ N((float)(w_3712)), N(((float)((-w_3712)) * num(js_call(E[13].o->v[0], 0, nullptr)))) }), 2)); } else { if (tru(js_call(E[14].o->v[0], 0, nullptr))) { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[684], M_none, 4, Vs({ get(E[10].o->v[0], W[814], &C[2100]), get(js_call(E[17].o->v[0], 0, nullptr), W[360], &C[2101]), E[4].o->v[0], js_call(E[18].o->v[0], 3, Vs({ js_add(idx(idx(get(E[10].o->v[0], W[814], &C[2102]), get(js_call(E[17].o->v[0], 0, nullptr), W[360], &C[2103])), js_call(E[19].o->v[0], 0, nullptr)), (float)(w_3712)), N((float)(0)), N((js_len(js_call(E[20].o->v[0], 0, nullptr)) - (float)(1))) })) })) })); } else { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[684], M_none, 4, Vs({ get(E[10].o->v[0], W[814], &C[2104]), get(js_call(E[17].o->v[0], 0, nullptr), W[360], &C[2105]), E[4].o->v[0], js_call(E[18].o->v[0], 1, Vs({ N((num(idx(idx(get(E[10].o->v[0], W[814], &C[2106]), get(js_call(E[17].o->v[0], 0, nullptr), W[360], &C[2107])), E[4].o->v[0])) - ((float)(w_3712) * 0.06f))) })) })) })); } }
(void)js_call(E[21].o->v[0], 0, nullptr);
return UNDEF;
}
static V w544(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b544(E, (n > 0 ? A[0] : UNDEF))); }
/* text, avatar-round.js:78 */
static V b545(V *E, V t_3714, V x_3715, V y_3716, V px_3717, V weight_3718, V c_3719, V a_3720) {
if (a_3720.t == T_UNDEF) a_3720 = N((float)(1)); set(E[0].o->v[0], W[279], a_3720, &C[2108]);
set(E[0].o->v[0], W[285], js_add(js_add(js_add(js_add(weight_3718, S(W[1014])), px_3717), S(W[1001])), E[1].o->v[0]), &C[2109]);
set(E[0].o->v[0], W[289], S(W[295]), &C[2110]);
set(E[0].o->v[0], W[291], S(W[290]), &C[2111]);
set(E[0].o->v[0], W[264], c_3719, &C[2112]);
(void)js_mcall(E[0].o->v[0], W[292], M_fillText, 3, Vs({ t_3714, x_3715, y_3716 }));
set(E[0].o->v[0], W[279], val(1), &C[2113]);
return UNDEF;
}
static V w545(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b545(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* where, avatar-round.js:80 */
static V b548(V *E) {
V held_3724 = ({ auto t_3849 = ({ auto t_3850 = E[0].o->v[0]; tru(t_3850) ? get(E[0].o->v[0], W[816], &C[2114]) : t_3850; }); tru(t_3849) ? t_3849 : get(E[1].o->v[0], W[723], &C[2115]); }); (void)held_3724;
V all_3725 = ({ auto t_3851 = ({ auto t_3852 = held_3724; tru(t_3852) ? t_3852 : B((num(E[2].o->v[0]) > (float)(0))); }); tru(t_3851) ? t_3851 : B(eq(idx(get(js_call(E[3].o->v[0], 0, nullptr), W[507], &C[2116]), 0), S(W[504]))); }); (void)all_3725;
if (tru(all_3725)) { V tools_3728 = ({ auto t_3853 = ({ auto t_3854 = js_call(E[4].o->v[0], 0, nullptr); tru(t_3854) ? B((!tru(held_3724))) : t_3854; }); tru(t_3853) ? B((!((num(E[2].o->v[0]) > (float)(0))))) : t_3853; }); (void)tools_3728;
bool who_3729 = ((eq(get(js_call(E[3].o->v[0], 0, nullptr), W[360], &C[2117]), S(W[42]))) && !tru(held_3724)); (void)who_3729;
float r_3730 = ((tru(tools_3728) ? 0.64f : ((who_3729) ? 0.74f : 0.86f)) * num(E[5].o->v[0])); (void)r_3730;
return js_mcall(E[6].o->v[0], W[978], M_none, 6, Vs({ E[1].o->v[0], js_arr(Vs({ S(W[504]) }), 1), N(r_3730), E[5].o->v[0], js_add(E[5].o->v[0], ((tru(tools_3728) ? (-0.03f) : ((who_3729) ? 0.04f : (-0.05f))) * num(E[5].o->v[0]))), N((float)((tru(held_3724) ? 0 : 1))) })); }
V k_3726 = (tru(get(E[7].o->v[0], W[47], &C[2118])) ? get(E[8].o->v[0], W[79], &C[2119]) : N((float)(1))); (void)k_3726;
V c_3727 = js_mcall(E[6].o->v[0], W[978], M_none, 5, Vs({ E[1].o->v[0], get(js_call(E[3].o->v[0], 0, nullptr), W[507], &C[2120]), N((num(k_3726) * num(E[5].o->v[0]))), N((num(E[5].o->v[0]) - ((((float)(1) - num(k_3726)) / (float)(2)) * num(E[5].o->v[0])))), N((num(E[5].o->v[0]) - (0.04f * num(E[5].o->v[0])))) })); (void)c_3727;
if ((!eq(E[9].o->v[0], S(W[25])))) { ({ V t_3855 = c_3727;  auto t_3857 = (num(get(t_3855, W[89], &C[2121])) - (0.1f * num(E[5].o->v[0]))); set(t_3855, W[89], val(t_3857), &C[2121]); (void)0; }); }
return c_3727;
return UNDEF;
}
static V w548(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b548(E)); }
/* step, avatar-round.js:84 */
static V b549(V *E, V dt_3731) {
set(E[0].o->v[0], W[847], val(eq(get(js_call(E[1].o->v[0], 0, nullptr), W[360], &C[2122]), S(W[243]))), &C[2123]);
dt_3731 = val(mn(0.05f, num(dt_3731)));
bset(E[2].o, js_add(E[2].o->v[0], (num(dt_3731) * (float)(1000))));
bset(E[3].o, js_add(E[3].o->v[0], dt_3731));
bset(E[4].o, val(mx((float)(0), (num(E[4].o->v[0]) - num(dt_3731)))));
bset(E[5].o, val(mx((float)(0), (num(E[5].o->v[0]) - num(dt_3731)))));
bset(E[6].o, val(mx((float)(0), (num(E[6].o->v[0]) - (num(dt_3731) * 1.6f)))));
if (((((tru(E[7].o->v[0]) && !tru(get(E[7].o->v[0], W[1004], &C[2124]))) && !tru(get(E[7].o->v[0], W[816], &C[2125]))) && (((num(E[2].o->v[0]) - num(get(E[7].o->v[0], W[253], &C[2126]))) > num(get(E[8].o->v[0], W[73], &C[2127]))))) && ((num(idx(get(E[7].o->v[0], W[703], &C[2128]), 1)) < (num(get(E[8].o->v[0], W[74], &C[2129])) * num(E[9].o->v[0])))))) { set(E[7].o->v[0], W[816], val(true), &C[2130]);
if ((!eq(E[10].o->v[0], get(E[7].o->v[0], W[5], &C[2131])))) { bset(E[11].o, get(E[7].o->v[0], W[5], &C[2132])); }
(void)js_mcall(E[0].o->v[0], W[839], M_none, 1, Vs({ js_call(E[12].o->v[0], 1, Vs({ get(E[7].o->v[0], W[1002], &C[2133]) })) }));
(void)js_mcall(E[0].o->v[0], W[840], M_none, 1, Vs({ js_call(E[12].o->v[0], 1, Vs({ get(E[7].o->v[0], W[1002], &C[2134]) })) }));
if (tru(get(js_global("navigator"), W[1015], &C[2135]))) { { (void)js_mcall(js_global("navigator"), W[1015], M_none, 1, Vs({ N((float)(8)) })); } } }
if ((!eq(E[11].o->v[0], NUL_()))) { V n_3735 = js_add(js_add(E[10].o->v[0], ((num(E[11].o->v[0]) - num(E[10].o->v[0])) * mn((float)(1), (num(dt_3731) * (float)(11))))), (sgn((num(E[11].o->v[0]) - num(E[10].o->v[0]))) * mn(fabsf((num(E[11].o->v[0]) - num(E[10].o->v[0]))), (num(dt_3731) * 0.6f)))); (void)n_3735;
if (((fabsf((num(E[11].o->v[0]) - num(n_3735))) < 0.01f))) { V i_3736 = E[11].o->v[0]; (void)i_3736;
bset(E[11].o, NUL_());
(void)js_call(E[13].o->v[0], 1, Vs({ i_3736 })); } else { (void)js_call(E[13].o->v[0], 1, Vs({ n_3735 })); } }
if (tru(E[14].o->v[0])) { bset(E[15].o, js_add(E[15].o->v[0], (((num(get(E[14].o->v[0], W[1009], &C[2136])) - num(E[15].o->v[0])) * mn((float)(1), (num(dt_3731) * (float)(15)))) + (sgn((num(get(E[14].o->v[0], W[1009], &C[2137])) - num(E[15].o->v[0]))) * mn(fabsf((num(get(E[14].o->v[0], W[1009], &C[2138])) - num(E[15].o->v[0]))), (num(dt_3731) * (float)(260)))))));
if (((fabsf((num(get(E[14].o->v[0], W[1009], &C[2139])) - num(E[15].o->v[0]))) < (float)(3)))) { (void)js_call(E[16].o->v[0], 0, nullptr); } }
bool still_3732 = ((!!tru(E[14].o->v[0]) || (!eq(E[11].o->v[0], NUL_()))) || !!(((tru(E[7].o->v[0]) && !tru(get(E[7].o->v[0], W[816], &C[2140]))) && tru(get(E[7].o->v[0], W[1004], &C[2141]))) && ((eq(get(E[7].o->v[0], W[1004], &C[2142]), S(W[219]))) || (eq(E[17].o->v[0], S(W[25])))))); (void)still_3732;
if (!(still_3732)) { (void)js_mcall(E[0].o->v[0], W[176], M_none, 1, Vs({ dt_3731 })); }
if ((tru(E[18].o->v[0]) && (!(still_3732) || !tru(get(E[18].o->v[0], W[1016], &C[2143]))))) { (void)js_mcall(get(E[18].o->v[0], W[973], &C[2144]), W[176], M_none, 0, nullptr);
set(E[18].o->v[0], W[1016], val(true), &C[2145]); }
(void)js_mcall(E[19].o->v[0], W[176], M_none, 3, Vs({ E[0].o->v[0], dt_3731, (tru(E[7].o->v[0]) ? E[20].o->v[0] : NUL_()) }));
if (tru(E[18].o->v[0])) { set(get(E[18].o->v[0], W[973], &C[2147]), W[928], get(E[0].o->v[0], W[928], &C[2146]), &C[2148]);
set(get(E[18].o->v[0], W[973], &C[2150]), W[118], get(E[0].o->v[0], W[118], &C[2149]), &C[2151]);
set(get(E[18].o->v[0], W[973], &C[2153]), W[246], get(E[0].o->v[0], W[246], &C[2152]), &C[2154]); }
if (((still_3732) && tru(E[21].o->v[0]))) { return UNDEF; }
V to_3733 = js_call(E[22].o->v[0], 0, nullptr); (void)to_3733;
float k_3734 = mn((float)(1), (num(dt_3731) * (float)((((((num(E[4].o->v[0]) > (float)(0))) || ((num(E[3].o->v[0]) > num(js_add(get(E[8].o->v[0], W[85], &C[2155]), 1.5f))))) || (!eq(idx(E[23].o->v[0], 0), get(E[0].o->v[0], W[814], &C[2156])))) ? 9 : 4)))); (void)k_3734;
if (!tru(E[21].o->v[0])) { bset(E[21].o, ({ V t_3858 = js_objlit(nullptr, nullptr, 0); js_assign(t_3858, to_3733); t_3858; })); } else { set(E[21].o->v[0], W[972], val(expf(num(js_call(E[24].o->v[0], 3, Vs({ N(logf(num(get(E[21].o->v[0], W[972], &C[2157])))), N(logf(num(get(to_3733, W[972], &C[2158])))), N(k_3734) }))))), &C[2159]);
set(E[21].o->v[0], W[219], js_call(E[24].o->v[0], 3, Vs({ get(E[21].o->v[0], W[219], &C[2160]), get(to_3733, W[219], &C[2161]), N(k_3734) })), &C[2162]);
set(E[21].o->v[0], W[89], js_call(E[24].o->v[0], 3, Vs({ get(E[21].o->v[0], W[89], &C[2163]), get(to_3733, W[89], &C[2164]), N(k_3734) })), &C[2165]); }
return UNDEF;
}
static V w549(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b549(E, (n > 0 ? A[0] : UNDEF))); }
/* ring, avatar-round.js:100 */
static V b551(V *E, V r_3758, V w_3759, V c_3760) {
(void)js_mcall(E[0].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[0].o->v[0], W[258], M_arc, 5, Vs({ E[1].o->v[0], E[2], r_3758, N(0.3f), N((3.14159265f - 0.3f)) }));
set(E[0].o->v[0], W[263], w_3759, &C[2176]);
set(E[0].o->v[0], W[265], c_3760, &C[2177]);
(void)js_mcall(E[0].o->v[0], W[267], M_stroke, 0, nullptr);
return UNDEF;
}
static V w551(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b551(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sq, avatar-round.js:100 */
static float b552(float v_3761) {
return (v_3761 * v_3761);
}
static V w552(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b552((n > 0 ? num(A[0]) : NAN))); }
/* half, avatar-round.js:104 */
static float b553(V *E, V i_3764, V big_3765) {
return (((num(idx(E[0].o->v[0], i_3764)) * num(js_call(E[1].o->v[0], 3, Vs({ get(E[2].o->v[0], W[59], &C[2185]), get(E[2].o->v[0], W[58], &C[2186]), big_3765 })))) / (float)(2)) * num(E[3].o->v[0]));
}
static V w553(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b553(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, avatar-round.js:104 */
static V b554(V *E, float i_3766) {
return js_call(E[0].o->v[0], 1, Vs({ N(((float)(1) - fabsf((i_3766 - num(E[1].o->v[0]))))) }));
}
static V w554(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b554(E, (n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-round.js:104 */
static V b555(V *E, V i_3767, V x_3768) {
return js_call(E[0].o->v[0], 7, Vs({ get(idx(E[1].o->v[0], i_3767), W[506], &C[2187]), js_add(E[2].o->v[0], x_3768), js_add(js_add(E[2].o->v[0], (num(get(E[3].o->v[0], W[57], &C[2188])) * num(E[2].o->v[0]))), num(E[4])), N((num(js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[59], &C[2189]), get(E[3].o->v[0], W[58], &C[2190]), js_call(E[6], 1, Vs({ i_3767 })) }))) * num(E[2].o->v[0]))), N((float)(600)), E[7].o->v[0], js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[60], &C[2191]), N((float)(1)), js_call(E[6], 1, Vs({ i_3767 })) })) }));
}
static V w555(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b555(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:112 */
static V b556(V *E, V n_3800) {
return js_objlit(KT[356], Vs({ n_3800, ({ auto t_3864 = ({ auto t_3865 = B(eq(n_3800, S(W[32]))); tru(t_3865) ? get(js_call(E[0].o->v[0], 0, nullptr), W[508], &C[2228]) : t_3865; }); tru(t_3864) ? t_3864 : idx(get(E[1].o->v[0], W[676], &C[2229]), n_3800); }) }), 2);
}
static V w556(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b556(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:112 */
static V b557(V *E, V l_3801) {
return js_add(get(js_mcall(E[0].o->v[0], W[286], M_measureText, 1, Vs({ get(l_3801, W[253], &C[2232]) })), W[287], &C[2233]), (0.12f * num(E[1].o->v[0])));
}
static V w557(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b557(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:112 */
static V b558(V s_3802, V v_3803) {
return js_add(s_3802, v_3803);
}
static V w558(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b558((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:112 */
static V b559(V *E, float v_3804, V i_3805) {
setidx(E[0], i_3805, val((v_3804 * num(E[1]))));
return UNDEF;
}
static V w559(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b559(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:113 */
static V b560(V *E, V l_3806, V i_3807) {
V mid_3808 = js_add(E[0].o->v[0], (num(idx(E[1], i_3807)) / (float)(2))); (void)mid_3808;
bool on_3809 = eq(get(l_3806, W[880], &C[2235]), E[2].o->v[0]); (void)on_3809;
if ((on_3809)) { (void)js_mcall(E[3].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[288], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[68], &C[2236])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3807), N((num(get(E[6].o->v[0], W[68], &C[2237])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[68], &C[2238])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[264], S(W[1021]), &C[2239]);
(void)js_mcall(E[3].o->v[0], W[180], M_fill, 0, nullptr); } else { (void)js_mcall(E[3].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[288], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[68], &C[2240])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3807), N((num(get(E[6].o->v[0], W[68], &C[2241])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[68], &C[2242])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[264], S(W[1020]), &C[2243]);
(void)js_mcall(E[3].o->v[0], W[180], M_fill, 0, nullptr); }
(void)js_call(E[7].o->v[0], 6, Vs({ get(l_3806, W[253], &C[2244]), js_add(E[4].o->v[0], mid_3808), js_add(js_add(E[4].o->v[0], num(E[5])), (0.003f * num(E[4].o->v[0]))), N((num(E[8]) * num(E[9]))), N((float)(600)), ((on_3809) ? E[10].o->v[0] : E[11].o->v[0]) }));
(void)js_mcall(E[12].o->v[0], W[270], M_push, 1, Vs({ js_objlit(KT[357], Vs({ get(l_3806, W[880], &C[2245]), mid_3808, N(num(E[5])), idx(E[1], i_3807) }), 4) }));
bset(E[0].o, js_add(E[0].o->v[0], js_add(idx(E[1], i_3807), ((0.015f * num(E[4].o->v[0])) * num(E[9])))));
return UNDEF;
}
static V w560(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b560(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* paint, avatar-round.js:94 */
static V b550(V *E, V ctx_3737) {
if (!tru(E[0].o->v[0])) { (void)js_call(E[1].o->v[0], 1, Vs({ N((float)(0)) })); }
bset(E[2].o, ctx_3737);
(void)js_mcall(E[2].o->v[0], W[259], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ E[3].o->v[0], E[3].o->v[0], E[3].o->v[0], N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[278], M_clip, 0, nullptr);
set(E[2].o->v[0], W[264], E[4].o->v[0], &C[2166]);
(void)js_mcall(E[2].o->v[0], W[280], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N(((float)(2) * num(E[3].o->v[0]))), N(((float)(2) * num(E[3].o->v[0]))) }));
if (!tru(E[5].o->v[0])) { (void)js_call(E[6].o->v[0], 0, nullptr); }
V c_3738 = E[0].o->v[0]; (void)c_3738;
bool moves_3739 = eq(get(js_call(E[7].o->v[0], 0, nullptr), W[360], &C[2167]), S(W[45])); (void)moves_3739;
if (((tru(E[8].o->v[0]) && tru(js_call(E[9].o->v[0], 0, nullptr))) && tru(E[10].o->v[0]))) { (void)js_mcall(E[11].o->v[0], W[303], M_none, 3, Vs({ E[2].o->v[0], E[12].o->v[0], ({ V t_3859 = js_objlit(nullptr, nullptr, 0); js_assign(t_3859, c_3738); js_put(t_3859, W[89], js_add(get(c_3738, W[89], &C[2168]), E[8].o->v[0])); t_3859; }) }));
(void)js_mcall(E[11].o->v[0], W[303], M_none, 3, Vs({ E[2].o->v[0], get(E[10].o->v[0], W[973], &C[2169]), ({ V t_3860 = js_objlit(nullptr, nullptr, 0); js_assign(t_3860, c_3738); js_put(t_3860, W[89], N((num(js_add(get(c_3738, W[89], &C[2170]), E[8].o->v[0])) - (sgn(num(E[8].o->v[0])) * num(js_call(E[13].o->v[0], 0, nullptr)))))); t_3860; }) })); } else { (void)js_mcall(E[11].o->v[0], W[303], M_none, 4, Vs({ E[2].o->v[0], E[12].o->v[0], c_3738, (((tru(E[8].o->v[0]) && tru(E[10].o->v[0])) && !(moves_3739)) ? js_objlit(KT[355], Vs({ get(js_call(E[14].o->v[0], 0, nullptr), W[360], &C[2171]), get(E[10].o->v[0], W[973], &C[2172]), E[8].o->v[0], js_call(E[13].o->v[0], 0, nullptr) }), 4) : NUL_()) })); }
V a_3740 = (((num(E[15].o->v[0]) > (float)(0))) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(get(E[17].o->v[0], W[85], &C[2173])) - num(E[15].o->v[0])) * (float)(5)))) })) : (((num(E[18].o->v[0]) > (float)(0))) ? N((float)(1)) : (((moves_3739) && !tru(E[19].o->v[0])) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(E[20].o->v[0]) - num(get(E[17].o->v[0], W[86], &C[2174]))) * 2.5f))) })) : N((float)(1))))); (void)a_3740;
float fade_3741 = (num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf(num(E[8].o->v[0])) / (0.7f * num(E[3].o->v[0]))))) }))) * num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf((num(E[21].o->v[0]) - num(E[22].o->v[0]))) * 2.4f))) })))); (void)fade_3741;
float up_3742 = (((-((float)(1) - num(a_3740))) * 0.36f) * num(E[3].o->v[0])); (void)up_3742;
if (((num(a_3740) > (float)(0)))) { V ay_3743 = js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[65], &C[2175])) * num(E[3].o->v[0]))), up_3742); (void)ay_3743;
V ring_3744 = js_fn(w551, Vs({ O(E[2].o), O(E[3].o), ay_3743 }), 3); (void)ring_3744;
V t_3861 = get(E[17].o->v[0], W[66], &C[2178]); V n_3745 = idx(t_3861, 0); (void)n_3745; V w_3746 = idx(t_3861, 1); (void)w_3746; V inner_3747 = idx(t_3861, 2); (void)inner_3747; V outer_3748 = idx(t_3861, 3); (void)outer_3748;
V sq_3749 = js_fn(w552, nullptr, 0); (void)sq_3749;
set(E[2].o->v[0], W[262], S(W[281]), &C[2179]);
{ int i_3762 = 0; (void)i_3762; for (; (((float)(i_3762) < num(n_3745))); i_3762++) { (void)js_call(ring_3744, 3, Vs({ N(((num(get(E[17].o->v[0], W[64], &C[2180])) * num(E[3].o->v[0])) + (((num(w_3746) * num(E[3].o->v[0])) * ((float)(i_3762) + 0.5f)) / num(n_3745)))), N(((num(w_3746) * num(E[3].o->v[0])) / num(n_3745))), js_add(js_add(S(W[1017]), (num(outer_3748) * num(js_call(sq_3749, 1, Vs({ N(((float)(1) - ((float)(i_3762) / num(n_3745)))) }))))), S(W[1018])) })); } }
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ E[3].o->v[0], ay_3743, N((num(get(E[17].o->v[0], W[64], &C[2181])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[264], E[23].o->v[0], &C[2182]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
{ int i_3763 = 0; (void)i_3763; for (; (((float)(i_3763) < num(n_3745))); i_3763++) { (void)js_call(ring_3744, 3, Vs({ N(((num(get(E[17].o->v[0], W[64], &C[2183])) * num(E[3].o->v[0])) - (((num(w_3746) * num(E[3].o->v[0])) * ((float)(i_3763) + 0.5f)) / num(n_3745)))), N(((num(w_3746) * num(E[3].o->v[0])) / num(n_3745))), js_add(js_add(S(W[1019]), (num(inner_3747) * num(js_call(sq_3749, 1, Vs({ N(((float)(1) - ((float)(i_3763) / num(n_3745)))) }))))), S(W[1018])) })); } }
(void)js_mcall(E[2].o->v[0], W[259], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ E[3].o->v[0], ay_3743, N((num(get(E[17].o->v[0], W[64], &C[2184])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[278], M_clip, 0, nullptr);
V b_3750 = js_call(E[16].o->v[0], 3, Vs({ N(floorf(num(E[21].o->v[0]))), N((float)(0)), N((num(E[24].o->v[0]) - (float)(1))) })); (void)b_3750;
float f_3751 = (num(E[21].o->v[0]) - num(b_3750)); (void)f_3751;
V half_3752 = js_fn(w553, Vs({ O(E[5].o), O(E[25].o), O(E[17].o), O(E[3].o) }), 4); (void)half_3752;
V big_3753 = js_fn(w554, Vs({ O(E[16].o), O(E[21].o) }), 2); (void)big_3753;
V put_3754 = js_fn(w555, Vs({ O(E[26].o), O(E[27].o), O(E[3].o), O(E[17].o), val(up_3742), O(E[25].o), big_3753, O(E[4].o) }), 8); (void)put_3754;
float gap_3755 = (num(get(E[17].o->v[0], W[61], &C[2192])) * num(E[3].o->v[0])); (void)gap_3755;
V d_3756 = js_add(js_add(js_call(half_3752, 2, Vs({ b_3750, js_call(big_3753, 1, Vs({ b_3750 })) })), js_call(half_3752, 2, Vs({ js_add(b_3750, (float)(1)), js_call(big_3753, 1, Vs({ js_add(b_3750, (float)(1)) })) }))), gap_3755); (void)d_3756;
V x_3757 = val(((-f_3751) * num(d_3756))); (void)x_3757;
(void)js_call(put_3754, 2, Vs({ b_3750, x_3757 }));
{ float i_3769 = (num(b_3750) - (float)(1)); (void)i_3769; for (; (((i_3769 >= (float)(0))) && ((num(x_3757) > (-num(E[3].o->v[0]))))); ({ float u_ = i_3769; i_3769 += -1; u_; })) { x_3757 = val((num(x_3757) - num(js_add(js_add(js_call(half_3752, 2, Vs({ N((i_3769 + (float)(1))), js_call(big_3753, 1, Vs({ N((i_3769 + (float)(1))) })) })), js_call(half_3752, 2, Vs({ N(i_3769), js_call(big_3753, 1, Vs({ N(i_3769) })) }))), gap_3755))));
(void)js_call(put_3754, 2, Vs({ N(i_3769), x_3757 })); } }
x_3757 = val((((float)(1) - f_3751) * num(d_3756)));
(void)js_call(put_3754, 2, Vs({ js_add(b_3750, (float)(1)), x_3757 }));
{ V i_3770 = js_add(b_3750, (float)(2)); (void)i_3770; for (; (((num(i_3770) <= num(E[24].o->v[0]))) && ((num(x_3757) < num(E[3].o->v[0])))); ({ float t_3862 = num(i_3770); i_3770 = val((t_3862 + 1)); t_3862; })) { x_3757 = js_add(x_3757, js_add(js_add(js_call(half_3752, 2, Vs({ N((num(i_3770) - (float)(1))), js_call(big_3753, 1, Vs({ N((num(i_3770) - (float)(1))) })) })), js_call(half_3752, 2, Vs({ i_3770, js_call(big_3753, 1, Vs({ i_3770 })) }))), gap_3755));
(void)js_call(put_3754, 2, Vs({ i_3770, x_3757 })); } }
(void)js_mcall(E[2].o->v[0], W[268], M_restore, 0, nullptr);
if (((num(E[18].o->v[0]) > (float)(0)))) { float px_3771 = (num(get(E[17].o->v[0], W[83], &C[2193])) * num(E[3].o->v[0])); (void)px_3771;
set(E[2].o->v[0], W[285], js_add(js_add(js_add(S(W[1000]), px_3771), S(W[1001])), E[28].o->v[0]), &C[2194]);
(void)js_call(E[26].o->v[0], 7, Vs({ get(E[29].o->v[0], W[48], &C[2195]), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[62], &C[2196])) * num(E[3].o->v[0]))), up_3742), N((px_3771 * mn((float)(1), ((num(get(E[17].o->v[0], W[84], &C[2197])) * num(E[3].o->v[0])) / num(get(js_mcall(E[2].o->v[0], W[286], M_measureText, 1, Vs({ get(E[29].o->v[0], W[48], &C[2198]) })), W[287], &C[2199])))))), N((float)(600)), E[4].o->v[0], N((num(js_call(E[16].o->v[0], 1, Vs({ N((num(E[18].o->v[0]) * (float)(4))) }))) * fade_3741)) })); } else { (void)js_call(E[26].o->v[0], 7, Vs({ js_call(E[30].o->v[0], 0, nullptr), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[62], &C[2200])) * num(E[3].o->v[0]))), up_3742), N((num(get(E[17].o->v[0], W[63], &C[2201])) * num(E[3].o->v[0]))), N((float)(450)), E[4].o->v[0], N(fade_3741) })); } }
if (tru(get(E[31].o->v[0], W[47], &C[2202]))) { V X_3772 = js_add(E[3].o->v[0], (num(js_call(E[32].o->v[0], 0, nullptr)) * num(E[3].o->v[0]))); (void)X_3772;
V Y_3773 = js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[162], &C[2203])) * num(E[3].o->v[0]))); (void)Y_3773;
float q_3774 = (num(get(E[17].o->v[0], W[1010], &C[2204])) * num(E[3].o->v[0])); (void)q_3774;
V a_3775 = (tru(js_mcall(E[31].o->v[0], W[48], M_none, 0, nullptr)) ? get(E[17].o->v[0], W[80], &C[2205]) : N((float)(1))); (void)a_3775;
V t_3863 = get(E[17].o->v[0], W[66], &C[2206]); V n_3776 = idx(t_3863, 0); (void)n_3776; V w_3777 = idx(t_3863, 1); (void)w_3777;  V outer_3778 = idx(t_3863, 3); (void)outer_3778;
set(E[2].o->v[0], W[262], S(W[281]), &C[2207]);
{ int i_3779 = 0; (void)i_3779; for (; (((float)(i_3779) < num(n_3776))); i_3779++) { (void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ X_3772, Y_3773, N((q_3774 + (((num(w_3777) * num(E[3].o->v[0])) * ((float)(i_3779) + 0.5f)) / num(n_3776)))), N(1.2f), N(5.1f) }));
set(E[2].o->v[0], W[263], val(((num(w_3777) * num(E[3].o->v[0])) / num(n_3776))), &C[2208]);
set(E[2].o->v[0], W[265], js_add(js_add(S(W[1017]), (num(outer_3778) * powr(((float)(1) - ((float)(i_3779) / num(n_3776))), (float)(2)))), S(W[1018])), &C[2209]);
(void)js_mcall(E[2].o->v[0], W[267], M_stroke, 0, nullptr); } }
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ X_3772, Y_3773, N(q_3774), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[264], E[23].o->v[0], &C[2210]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
set(E[2].o->v[0], W[285], js_add(js_add(js_add(S(W[1000]), (num(get(E[17].o->v[0], W[81], &C[2211])) * num(E[3].o->v[0]))), S(W[1001])), E[28].o->v[0]), &C[2212]);
(void)js_call(E[26].o->v[0], 7, Vs({ get(E[29].o->v[0], W[47], &C[2213]), js_add(js_add(js_add(E[3].o->v[0], (((float)(1) - num(get(E[17].o->v[0], W[78], &C[2214]))) * num(E[3].o->v[0]))), (0.07f * num(E[3].o->v[0]))), (num(get(js_mcall(E[2].o->v[0], W[286], M_measureText, 1, Vs({ get(E[29].o->v[0], W[47], &C[2215]) })), W[287], &C[2216])) / (float)(2))), Y_3773, N((num(get(E[17].o->v[0], W[81], &C[2217])) * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0], a_3775 })); }
{ V X_3780 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[46], &C[2218]), 0)) * num(E[3].o->v[0]))); (void)X_3780;
V Y_3781 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[46], &C[2219]), 1)) * num(E[3].o->v[0]))); (void)Y_3781;
float q_3782 = (num(get(E[17].o->v[0], W[75], &C[2220])) * num(E[3].o->v[0])); (void)q_3782;
float a0_3783 = ((-0.9f) + (6.283f * num(js_call(E[33].o->v[0], 1, Vs({ E[34].o->v[0] }))))); (void)a0_3783;
float a1_3784 = (a0_3783 + 5.1f); (void)a1_3784;
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[288], M_roundRect, 5, Vs({ N((num(X_3780) - (0.16f * num(E[3].o->v[0])))), N((num(Y_3781) - (0.115f * num(E[3].o->v[0])))), N((0.32f * num(E[3].o->v[0]))), N((0.33f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[264], S(W[1020]), &C[2221]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
set(E[2].o->v[0], W[265], E[23].o->v[0], &C[2222]);
set(E[2].o->v[0], W[263], val((0.022f * num(E[3].o->v[0]))), &C[2223]);
set(E[2].o->v[0], W[262], S(W[260]), &C[2224]);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ X_3780, Y_3781, N(q_3782), N(a0_3783), N(a1_3784) }));
(void)js_mcall(E[2].o->v[0], W[267], M_stroke, 0, nullptr);
V ex_3785 = js_add(X_3780, (q_3782 * cosf(a1_3784))); (void)ex_3785;
V ey_3786 = js_add(Y_3781, (q_3782 * sinf(a1_3784))); (void)ey_3786;
float z_3787 = (0.62f * q_3782); (void)z_3787;
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[257], M_moveTo, 2, Vs({ js_add(ex_3785, (z_3787 * cosf((a1_3784 - 2.5f)))), js_add(ey_3786, (z_3787 * sinf((a1_3784 - 2.5f)))) }));
(void)js_mcall(E[2].o->v[0], W[272], M_lineTo, 2, Vs({ ex_3785, ey_3786 }));
(void)js_mcall(E[2].o->v[0], W[272], M_lineTo, 2, Vs({ js_add(ex_3785, (z_3787 * cosf((a1_3784 - 0.75f)))), js_add(ey_3786, (z_3787 * sinf((a1_3784 - 0.75f)))) }));
(void)js_mcall(E[2].o->v[0], W[267], M_stroke, 0, nullptr);
(void)js_call(E[26].o->v[0], 6, Vs({ get(E[29].o->v[0], W[46], &C[2225]), X_3780, js_add(Y_3781, (0.155f * num(E[3].o->v[0]))), N((num(get(E[17].o->v[0], W[76], &C[2226])) * num(E[3].o->v[0]))), N((float)(550)), E[23].o->v[0] })); }
bset(E[35].o, js_arr(nullptr, 0));
if ((tru(js_call(E[36].o->v[0], 0, nullptr)) && !((num(E[15].o->v[0]) > (float)(0))))) { V list_3788 = js_mcall(get(js_call(E[7].o->v[0], 0, nullptr), W[49], &C[2227]), W[297], M_map, 1, Vs({ js_fn(w556, Vs({ O(E[14].o), O(E[37].o) }), 2) })); (void)list_3788;
float px_3789 = (num(get(E[17].o->v[0], W[69], &C[2230])) * num(E[3].o->v[0])); (void)px_3789;
set(E[2].o->v[0], W[285], js_add(js_add(js_add(S(W[1000]), px_3789), S(W[1001])), E[28].o->v[0]), &C[2231]);
V w_3790 = js_mcall(list_3788, W[297], M_map, 1, Vs({ js_fn(w557, Vs({ O(E[2].o), O(E[3].o) }), 2) })); (void)w_3790;
V sum0_3791 = js_add(js_mcall(w_3790, W[930], M_reduce, 2, Vs({ js_fn(w558, nullptr, 0), N((float)(0)) })), ((0.015f * num(E[3].o->v[0])) * (js_len(list_3788) - (float)(1)))); (void)sum0_3791;
float fit_3792 = mn((float)(1), ((1.5f * num(E[3].o->v[0])) / num(sum0_3791))); (void)fit_3792;
float sum_3793 = (num(sum0_3791) * fit_3792); (void)sum_3793;
(void)js_mcall(w_3790, W[255], M_forEach, 1, Vs({ js_fn(w559, Vs({ w_3790, val(fit_3792) }), 2) }));
Obj *x_3794 = box(val(((-sum_3793) / (float)(2))));
float y_3795 = (num(get(E[17].o->v[0], W[67], &C[2234])) * num(E[3].o->v[0])); (void)y_3795;
(void)js_mcall(list_3788, W[255], M_forEach, 1, Vs({ js_fn(w560, Vs({ O(x_3794), w_3790, O(E[38].o), O(E[2].o), O(E[3].o), val(y_3795), O(E[17].o), O(E[26].o), val(px_3789), val(fit_3792), O(E[4].o), O(E[23].o), O(E[35].o) }), 13) }));
V X_3796 = js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[70], &C[2246])) * num(E[3].o->v[0]))); (void)X_3796;
V y0_3797 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[71], &C[2247]), 0)) * num(E[3].o->v[0]))); (void)y0_3797;
V y1_3798 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[71], &C[2248]), 1)) * num(E[3].o->v[0]))); (void)y1_3798;
float px1_3799 = (0.066f * num(E[3].o->v[0])); (void)px1_3799;
if (tru(js_call(E[39].o->v[0], 0, nullptr))) { V C_3810 = js_call(E[40].o->v[0], 0, nullptr); (void)C_3810;
V n_3811 = js_add(idx(idx(get(E[12].o->v[0], W[814], &C[2249]), get(js_call(E[14].o->v[0], 0, nullptr), W[360], &C[2250])), js_call(E[41].o->v[0], 0, nullptr)), E[42].o->v[0]); (void)n_3811;
float y_3812 = (num(js_add(y0_3797, y1_3798)) / (float)(2)); (void)y_3812;
{ int i_3813 = 0; (void)i_3813; for (; (((float)(i_3813) < js_len(C_3810))); i_3813++) { float d_3814 = (((float)(i_3813) - num(n_3811)) * num(E[43].o->v[0])); (void)d_3814;
float most_3815 = (num(js_add(((num(idx(get(E[17].o->v[0], W[71], &C[2251]), 1)) - num(idx(get(E[17].o->v[0], W[71], &C[2252]), 0))) / (float)(2)), get(E[17].o->v[0], W[50], &C[2253]))) / num(get(E[17].o->v[0], W[72], &C[2254]))); (void)most_3815;
if (((fabsf(((float)(i_3813) - num(n_3811))) > most_3815))) { continue; }
float k_3816 = expf(((-powr(((float)(i_3813) - num(n_3811)), (float)(2))) * 1.2f)); (void)k_3816;
float r_3817 = ((0.066f + (0.04f * k_3816)) * num(E[3].o->v[0])); (void)r_3817;
set(E[2].o->v[0], W[279], js_call(E[16].o->v[0], 1, Vs({ N((most_3815 - fabsf(((float)(i_3813) - num(n_3811))))) })), &C[2255]);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ X_3796, N((y_3812 + d_3814)), N((r_3817 + (0.014f * num(E[3].o->v[0])))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[264], E[4].o->v[0], &C[2256]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ X_3796, N((y_3812 + d_3814)), N(r_3817), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[264], ({ auto t_3866 = idx(C_3810, i_3813); tru(t_3866) ? t_3866 : js_mcall(E[37].o->v[0], W[680], M_none, 3, Vs({ get(E[12].o->v[0], W[814], &C[2257]), get(js_call(E[14].o->v[0], 0, nullptr), W[360], &C[2258]), E[38].o->v[0] })); }), &C[2259]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
set(E[2].o->v[0], W[279], val(1), &C[2260]); } } } else { if ((!eq(E[38].o->v[0], S(W[25])))) { V v_3818 = idx(idx(get(E[12].o->v[0], W[814], &C[2261]), get(js_call(E[14].o->v[0], 0, nullptr), W[360], &C[2262])), E[38].o->v[0]); (void)v_3818;
V t_3867 = idx(get(E[37].o->v[0], W[677], &C[2263]), E[38].o->v[0]); V e0_3819 = idx(t_3867, 0); (void)e0_3819; V e1_3820 = idx(t_3867, 1); (void)e1_3820;
float y_3821 = (num(y1_3798) - ((num(y1_3798) - num(y0_3797)) * num(v_3818))); (void)y_3821;
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[288], M_roundRect, 5, Vs({ N((num(X_3796) - (0.13f * num(E[3].o->v[0])))), N((num(y0_3797) - (num(get(E[17].o->v[0], W[50], &C[2264])) * num(E[3].o->v[0])))), N((0.26f * num(E[3].o->v[0]))), N(((num(y1_3798) - num(y0_3797)) + (((float)(2) * num(get(E[17].o->v[0], W[50], &C[2265]))) * num(E[3].o->v[0])))), N((0.12f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[264], S(W[1022]), &C[2266]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
set(E[2].o->v[0], W[262], S(W[260]), &C[2267]);
set(E[2].o->v[0], W[263], val((0.028f * num(E[3].o->v[0]))), &C[2268]);
set(E[2].o->v[0], W[265], S(W[1023]), &C[2269]);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[257], M_moveTo, 2, Vs({ X_3796, y0_3797 }));
(void)js_mcall(E[2].o->v[0], W[272], M_lineTo, 2, Vs({ X_3796, y1_3798 }));
(void)js_mcall(E[2].o->v[0], W[267], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[265], E[23].o->v[0], &C[2270]);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[257], M_moveTo, 2, Vs({ X_3796, y1_3798 }));
(void)js_mcall(E[2].o->v[0], W[272], M_lineTo, 2, Vs({ X_3796, N(y_3821) }));
(void)js_mcall(E[2].o->v[0], W[267], M_stroke, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ X_3796, N(y_3821), N((0.066f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[264], E[23].o->v[0], &C[2271]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
(void)js_call(E[26].o->v[0], 6, Vs({ e1_3820, X_3796, N((num(y0_3797) - (0.125f * num(E[3].o->v[0])))), N(px1_3799), N((float)(500)), E[23].o->v[0] }));
(void)js_call(E[26].o->v[0], 6, Vs({ e0_3819, X_3796, js_add(y1_3798, (0.125f * num(E[3].o->v[0]))), N(px1_3799), N((float)(500)), E[23].o->v[0] })); } } }
if ((!eq(get(E[31].o->v[0], W[316], &C[2272]), B(false)))) { (void)js_mcall(E[2].o->v[0], W[256], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_arc, 5, Vs({ E[3].o->v[0], js_add(E[3].o->v[0], (2.62f * num(E[3].o->v[0]))), N((1.82f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[264], E[23].o->v[0], &C[2273]);
(void)js_mcall(E[2].o->v[0], W[180], M_fill, 0, nullptr);
(void)js_call(E[26].o->v[0], 6, Vs({ ({ auto t_3868 = get(E[31].o->v[0], W[258], &C[2274]); tru(t_3868) ? t_3868 : S(W[1024]); }), E[3].o->v[0], js_add(E[3].o->v[0], (0.9f * num(E[3].o->v[0]))), N((0.076f * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0] })); }
(void)js_mcall(E[2].o->v[0], W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w550(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b550(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static bool b508(V *E, V m_3651) {
return (eq(get(m_3651, W[699], &C[2290]), E[0]));
}
static V w508(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b508(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static V b507(V *E, V n_3650) {
return js_mcall(get(E[0].o->v[0], W[797], &C[2289]), W[301], M_filter, 1, Vs({ js_fn(w508, Vs({ n_3650 }), 1) }));
}
static V w507(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b507(E, (n > 0 ? A[0] : UNDEF))); }
/* stop, avatar-round.js:11 */
static V b509(V *E) {
return idx(E[0].o->v[0], E[1].o->v[0]);
}
static V w509(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b509(E)); }
/* part, avatar-round.js:11 */
static V b510(V *E) {
return idx(get(E[0].o->v[0], W[674], &C[2295]), (num(E[1].o->v[0]) - (float)(1)));
}
static V w510(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b510(E)); }
/* isPart, avatar-round.js:11 */
static bool b511(V *E) {
return (((num(E[0].o->v[0]) > (float)(0))) && ((num(E[0].o->v[0]) <= js_len(get(E[1].o->v[0], W[674], &C[2296])))));
}
static V w511(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b511(E)); }
/* tell, avatar-round.js:11 */
static V b512(V *E) {
return ({ auto t_3878 = get(E[0].o->v[0], W[684], &C[2297]); tru(t_3878) ? js_mcall(E[0].o->v[0], W[684], M_none, 1, Vs({ E[1].o->v[0] })) : t_3878; });
}
static V w512(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b512(E)); }
/* moveOf, avatar-round.js:15 */
static V b513(V *E, float i_3652) {
return (((i_3652 >= js_len(E[0]))) ? js_mcall(E[1].o->v[0], W[799], M_none, 1, Vs({ N(((i_3652 - js_len(E[0])) + (float)(1))) })) : idx(E[0], fmodf((i_3652 + js_len(E[0])), js_len(E[0]))));
}
static V w513(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b513(E, (n > 0 ? num(A[0]) : NAN))); }
/* fix, avatar-round.js:15 */
static float b514(V *E, float i_3653) {
return (((i_3653 < (float)(0))) ? (i_3653 + js_len(E[0])) : i_3653);
}
static V w514(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b514(E, (n > 0 ? num(A[0]) : NAN))); }
/* person, avatar-round.js:16 */
static V b515(V *E, float i_3654) {
while (((js_len(E[0].o->v[0]) <= i_3654))) { (void)js_mcall(E[0].o->v[0], W[270], M_push, 1, Vs({ js_mcall(E[1].o->v[0], W[46], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })) })); }
return idx(E[0].o->v[0], i_3654);
return UNDEF;
}
static V w515(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b515(E, (n > 0 ? num(A[0]) : NAN))); }
/* start, avatar-round.js:26 */
static V b520(V *E, V m_3662) {
(void)js_mcall(get(js_global("window"), W[987], &C[2298]), W[985], M_none, 2, Vs({ E[0].o->v[0], m_3662 }));
return UNDEF;
}
static V w520(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b520(E, (n > 0 ? A[0] : UNDEF))); }
/* next_, avatar-round.js:40 */
static float b529(V *E, V i_3673) {
return (num(js_add((((num(js_add(idx(E[0].o->v[0], i_3673), idx(E[0].o->v[0], js_add(i_3673, (float)(1))))) / (float)(2)) * num(js_add(get(E[1].o->v[0], W[58], &C[2299]), get(E[1].o->v[0], W[59], &C[2300])))) / (float)(2)), get(E[1].o->v[0], W[61], &C[2301]))) * num(E[2].o->v[0]));
}
static V w529(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b529(E, (n > 0 ? A[0] : UNDEF))); }
/* toBody, avatar-round.js:44 */
static V b530(V *E, V p_3674) {
return js_arr(Vs({ N(((num(js_add(idx(p_3674, 0), E[0].o->v[0])) - num(get(E[1].o->v[0], W[219], &C[2302]))) / num(get(E[1].o->v[0], W[972], &C[2303])))), N((((num(get(E[1].o->v[0], W[89], &C[2304])) - num(idx(p_3674, 1))) - num(E[0].o->v[0])) / num(get(E[1].o->v[0], W[972], &C[2305])))) }), 2);
}
static V w530(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b530(E, (n > 0 ? A[0] : UNDEF))); }
/* whole, avatar-round.js:45 */
static V b531(V *E) {
return idx(js_objlit(KT[359], Vs({ N((float)(1)), N((float)(1)) }), 2), get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2306]));
}
static V w531(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b531(E)); }
/* WIDE, avatar-round.js:45 */
static float b532(V *E) {
return (1.55f * num(E[0].o->v[0]));
}
static V w532(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b532(E)); }
/* colors, avatar-round.js:45 */
static V b533(V *E) {
return js_mcall(E[0].o->v[0], W[679], M_none, 2, Vs({ js_call(E[1].o->v[0], 0, nullptr), E[2].o->v[0] }));
}
static V w533(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b533(E)); }
/* isColor, avatar-round.js:45 */
static bool b534(V *E) {
return ((eq(E[0].o->v[0], S(W[32]))) || (eq(E[0].o->v[0], S(W[33]))));
}
static V w534(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b534(E)); }
/* cKey, avatar-round.js:45 */
static V b535(V *E) {
return ((eq(E[0].o->v[0], S(W[33]))) ? S(W[253]) : S(W[357]));
}
static V w535(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b535(E)); }
/* sideX, avatar-round.js:62 */
static V b540(V *E) {
return js_add(((float)(1) - num(get(E[0].o->v[0], W[78], &C[2310]))), get(E[0].o->v[0], W[1010], &C[2311]));
}
static V w540(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b540(E)); }
/* aim, avatar-round.js:63 */
static V b541(V *E, V p_3703) {
float n_3704 = ({ auto t_3879 = ({ V t_3880 = ({ V t_3881 = js_arr(nullptr, 0); js_push_all(t_3881, p_3703); t_3881; }); js_hypot(t_3880.o->n, t_3880.o->v); }); tru(t_3879) ? t_3879 : (float)(1); }); (void)n_3704;
bset(E[0].o, js_arr(Vs({ N((num(idx(p_3703, 0)) / mx(n_3704, (num(E[1].o->v[0]) * 0.5f)))), N((num(idx(p_3703, 1)) / mx(n_3704, (num(E[1].o->v[0]) * 0.5f)))) }), 2));
return UNDEF;
}
static V w541(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b541(E, (n > 0 ? A[0] : UNDEF))); }
/* nth, avatar-round.js:79 */
static V b546(V *E, V t_3721, V i_3722, V n_3723) {
return js_add(js_add(js_add(js_add(js_add(js_add(t_3721, S(W[1026])), js_add(i_3722, (float)(1))), S(W[1014])), get(E[0].o->v[0], W[13], &C[2312])), S(W[1014])), n_3723);
}
static V w546(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b546(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* name, avatar-round.js:79 */
static V b547(V *E) {
return ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2313]), S(W[42]))) ? (tru(E[1].o->v[0]) ? get(E[2].o->v[0], W[42], &C[2314]) : get(E[2].o->v[0], W[43], &C[2315])) : ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2316]), S(W[45]))) ? (((num(E[3].o->v[0]) < js_len(E[4]))) ? js_call(E[5], 3, Vs({ get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[506], &C[2317]), E[3].o->v[0], N(js_len(E[4])) })) : get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[506], &C[2318])) : js_call(E[5], 3, Vs({ idx(get(js_call(E[7].o->v[0], 0, nullptr), W[361], &C[2319]), get(idx(get(E[8].o->v[0], W[814], &C[2320]), get(js_call(E[7].o->v[0], 0, nullptr), W[360], &C[2321])), W[356], &C[2322])), get(idx(get(E[8].o->v[0], W[814], &C[2323]), get(js_call(E[7].o->v[0], 0, nullptr), W[360], &C[2324])), W[356], &C[2325]), N(js_len(get(js_call(E[7].o->v[0], 0, nullptr), W[361], &C[2326]))) }))));
}
static V w547(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b547(E)); }
/* a function, avatar-round.js:121 */
static V b561(V *E) {
return get(E[0].o->v[0], W[814], &C[2327]);
return UNDEF;
}
static V w561(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b561(E)); }
/* a function, avatar-round.js:121 */
static V b562(V *E) {
return get(js_call(E[0].o->v[0], 0, nullptr), W[360], &C[2328]);
return UNDEF;
}
static V w562(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b562(E)); }
/* a function, avatar-round.js:121 */
static V b563(V *E) {
return E[0].o->v[0];
return UNDEF;
}
static V w563(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b563(E)); }
/* a function, avatar-round.js:121 */
static V b564(V *E) {
return get(js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })), W[360], &C[2329]);
return UNDEF;
}
static V w564(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b564(E)); }
/* a function, avatar-round.js:122 */
static V b565(V *E, V av_3822) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 1, Vs({ av_3822 }));
if ((!eq(get(js_call(E[2].o->v[0], 0, nullptr), W[360], &C[2330]), S(W[42])))) { bset(E[3].o, js_arr(Vs({ av_3822 }), 1)); }
(void)js_call(E[4].o->v[0], 0, nullptr);
return UNDEF;
}
static V w565(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b565(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:122 */
static bool b567(V *E, V s_3825) {
return (eq(get(s_3825, W[360], &C[2331]), E[0]));
}
static V w567(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b567(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:122 */
static V b566(V *E, V id_3823, V a_3824) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, NUL_());
bset(E[2].o, js_mcall(E[3].o->v[0], W[999], M_findIndex, 1, Vs({ js_fn(w567, Vs({ id_3823 }), 1) })));
(void)js_call(E[4].o->v[0], 2, Vs({ E[2].o->v[0], a_3824 }));
return UNDEF;
}
static V w566(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b566(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:123 */
static bool b569(V *E, V m_3827) {
return (eq(get(m_3827, W[360], &C[2333]), E[0]));
}
static V w569(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b569(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:123 */
static V b568(V *E, V id_3826) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if ((!eq(get(js_call(E[1].o->v[0], 0, nullptr), W[360], &C[2332]), S(W[45])))) { bset(E[2].o, val(({ auto t_3883 = (js_len(E[4].o->v[0]) - (float)(1)); bset(E[3].o, val(t_3883)); t_3883; })));
bset(E[5].o, NUL_());
bset(E[6].o, S(W[25])); }
(void)js_call(E[7].o->v[0], 1, Vs({ ((eq(S(js_typeof(id_3826)), S(W[696]))) ? N((num(js_add(js_len(E[8]), id_3826)) - (float)(1))) : js_mcall(E[8], W[999], M_findIndex, 1, Vs({ js_fn(w569, Vs({ id_3826 }), 1) }))) }));
return UNDEF;
}
static V w568(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b568(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:123 */
static V b570(V *E, V v_3828) {
set(E[0].o->v[0], W[145], v_3828, &C[2334]);
return UNDEF;
}
static V w570(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b570(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:123 */
static V b571(V *E) {
return js_arr(Vs({ get(js_call(E[0].o->v[0], 0, nullptr), W[506], &C[2335]), js_call(E[1].o->v[0], 0, nullptr) }), 2);
return UNDEF;
}
static V w571(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b571(E)); }
/* a function, avatar-round.js:5 */
static V b506(V p_3829) {
Obj *opt_3563 = box(p_3829); Obj *P_3564 = box(UNDEF); Obj *Y_3565 = box(UNDEF); Obj *V_3566 = box(UNDEF); Obj *M_3567 = box(UNDEF); Obj *cl_3568 = box(UNDEF); Obj *mix_3569 = box(UNDEF); Obj *soft_3570 = box(UNDEF); Obj *LIGHT_3571 = box(UNDEF); Obj *DARK_3572 = box(UNDEF); Obj *FACE_3573 = box(UNDEF); Obj *T_3574 = box(UNDEF); Obj *L_3575 = box(UNDEF); Obj *STOPS_3576 = box(UNDEF); Obj *g_3579 = box(UNDEF); Obj *B_3580 = box(UNDEF); Obj *R_3581 = box(UNDEF); Obj *at_3582 = box(UNDEF); Obj *attr_3583 = box(UNDEF); Obj *cam_3584 = box(UNDEF); Obj *down_3585 = box(UNDEF); Obj *slide_3586 = box(UNDEF); Obj *goal_3587 = box(UNDEF); Obj *tw_3588 = box(UNDEF); Obj *shown_3589 = box(UNDEF); Obj *moveNo_3590 = box(UNDEF); Obj *people_3591 = box(UNDEF); Obj *who_3592 = box(UNDEF); Obj *strip_3594 = box(UNDEF); Obj *words_3595 = box(UNDEF); Obj *row_3596 = box(UNDEF); Obj *wide_3597 = box(UNDEF); Obj *run_3598 = box(UNDEF); Obj *look_3599 = box(UNDEF); Obj *clock_3600 = box(UNDEF); Obj *meet_3601 = box(UNDEF); Obj *turn_3602 = box(UNDEF); Obj *said_3603 = box(UNDEF); Obj *life_3604 = box(UNDEF); Obj *idle_3605 = box(UNDEF); Obj *stop_3606 = box(UNDEF); Obj *part_3607 = box(UNDEF); Obj *isPart_3608 = box(UNDEF); Obj *tell_3609 = box(UNDEF); Obj *moveOf_3610 = box(UNDEF); Obj *fix_3611 = box(UNDEF); Obj *person_3612 = box(UNDEF); Obj *beside_3613 = box(UNDEF); Obj *wear_3614 = box(UNDEF); Obj *take_3615 = box(UNDEF); Obj *play_3616 = box(UNDEF); Obj *start_3617 = box(UNDEF); Obj *go_3618 = box(UNDEF); Obj *anyone_3619 = box(UNDEF); Obj *last__3620 = box(UNDEF); Obj *to_3621 = box(UNDEF); Obj *roll_3622 = box(UNDEF); Obj *widths_3623 = box(UNDEF); Obj *next__3624 = box(UNDEF); Obj *GOES_3625 = box(UNDEF); Obj *FLICK_3626 = box(UNDEF); Obj *toBody_3627 = box(UNDEF); Obj *whole_3628 = box(UNDEF); Obj *WIDE_3629 = box(UNDEF); Obj *LONG_3630 = box(UNDEF); Obj *STEP_3631 = box(UNDEF); Obj *colors_3632 = box(UNDEF); Obj *isColor_3633 = box(UNDEF); Obj *cKey_3634 = box(UNDEF); Obj *settle_3635 = box(UNDEF); Obj *sideX_3639 = box(UNDEF); Obj *aim_3640 = box(UNDEF); Obj *tap_3641 = box(UNDEF); Obj *text_3643 = box(UNDEF); Obj *name_3645 = box(UNDEF); Obj *where_3646 = box(UNDEF); Obj *step_3647 = box(UNDEF); Obj *api_3649 = box(UNDEF); bset(beside_3613, js_fn(w516, Vs({ O(stop_3606), O(who_3592), O(people_3591), O(B_3580), O(person_3612), O(part_3607), O(P_3564) }), 7)); bset(wear_3614, js_fn(w517, Vs({ O(B_3580) }), 1)); bset(take_3615, js_fn(w518, Vs({ O(stop_3606), O(play_3616), O(moveNo_3590), O(beside_3613), O(who_3592), O(wear_3614), O(shown_3589), O(tell_3609) }), 8)); bset(play_3616, js_fn(w519, Vs({ O(moveNo_3590), O(fix_3611), O(moveOf_3610), O(start_3617), O(shown_3589), O(tell_3609) }), 6)); bset(go_3618, js_fn(w521, Vs({ O(stop_3606), O(at_3582), O(cl_3568), O(STOPS_3576), O(attr_3583), O(shown_3589), O(slide_3586), O(goal_3587), O(tw_3588), O(said_3603), O(start_3617), O(moveOf_3610), O(moveNo_3590), O(B_3580), O(idle_3605), O(people_3591), O(who_3592), O(tell_3609) }), 18)); bset(anyone_3619, js_fn(w522, Vs({ O(settle_3635), O(P_3564), O(at_3582), O(attr_3583), O(run_3598), O(slide_3586), O(tw_3588), O(shown_3589), O(people_3591), O(who_3592), O(wear_3614), O(meet_3601), O(L_3575), O(turn_3602), O(B_3580), O(M_3567), O(idle_3605), O(tell_3609) }), 18)); bset(to_3621, js_fn(w525, Vs({ O(run_3598), O(cl_3568), O(last__3620) }), 3)); bset(roll_3622, js_fn(w526, Vs({ O(row_3596), O(cl_3568), O(last__3620), O(at_3582), O(go_3618) }), 5)); bset(widths_3623, js_fn(w527, Vs({ O(L_3575), O(R_3581), O(g_3579), O(FACE_3573), O(wide_3597), O(STOPS_3576) }), 6)); bset(settle_3635, js_fn(w536, Vs({ O(goal_3587), O(slide_3586), O(tw_3588), O(take_3615) }), 4)); V press_3636 = js_fn(w537, Vs({ O(run_3598), O(at_3582), O(settle_3635), O(meet_3601), O(down_3585), O(clock_3600), O(row_3596), O(isPart_3608), O(attr_3583), O(isColor_3633), O(B_3580), O(part_3607), O(cKey_3634), O(aim_3640) }), 14); (void)press_3636; V drag_3637 = js_fn(w538, Vs({ O(aim_3640), O(down_3585), O(clock_3600), O(B_3580), O(toBody_3627), O(row_3596), O(roll_3622), O(cl_3568), O(GOES_3625), O(R_3581), O(last__3620), O(attr_3583), O(beside_3613), O(slide_3586), O(stop_3606), O(whole_3628), O(tw_3588), O(Y_3565), O(isColor_3633), O(colors_3632), O(STEP_3631), O(strip_3594), O(part_3607), O(cKey_3634), O(wear_3614), O(P_3564), O(tell_3609), O(LONG_3630) }), 28); (void)drag_3637; V end_3638 = js_fn(w539, Vs({ O(down_3585), O(stop_3606), O(shown_3589), O(B_3580), O(cl_3568), O(cam_3584), O(row_3596), O(run_3598), O(tap_3641), O(GOES_3625), O(R_3581), O(FLICK_3626), O(to_3621), O(attr_3583), O(strip_3594), O(slide_3586), O(beside_3613), O(goal_3587), O(WIDE_3629) }), 19); (void)end_3638; bset(tap_3641, js_fn(w542, Vs({ O(L_3575), O(R_3581), O(anyone_3619), O(opt_3563), O(sideX_3639), O(said_3603), O(words_3595), O(attr_3583), O(shown_3589), O(tell_3609), O(wide_3597), O(at_3582), O(last__3620), O(next__3624), O(to_3621), O(isPart_3608), O(isColor_3633), O(wear_3614), O(P_3564), O(B_3580), O(part_3607), O(cl_3568), O(LONG_3630), O(cKey_3634), O(STEP_3631), O(colors_3632), O(stop_3606), O(start_3617), O(moveOf_3610), O(moveNo_3590), O(M_3567), O(idle_3605) }), 32)); V key_3642 = js_fn(w544, Vs({ O(settle_3635), O(to_3621), O(run_3598), O(at_3582), O(attr_3583), O(beside_3613), O(stop_3606), O(take_3615), O(tw_3588), O(Y_3565), O(B_3580), O(slide_3586), O(goal_3587), O(WIDE_3629), O(isColor_3633), O(wear_3614), O(P_3564), O(part_3607), O(cl_3568), O(cKey_3634), O(colors_3632), O(tell_3609) }), 22); (void)key_3642; bset(text_3643, js_fn(w545, Vs({ O(g_3579), O(FACE_3573) }), 2)); bset(where_3646, js_fn(w548, Vs({ O(down_3585), O(B_3580), O(meet_3601), O(stop_3606), O(isPart_3608), O(R_3581), O(V_3566), O(opt_3563), O(L_3575), O(attr_3583) }), 10)); bset(step_3647, js_fn(w549, Vs({ O(B_3580), O(stop_3606), O(clock_3600), O(shown_3589), O(meet_3601), O(said_3603), O(turn_3602), O(down_3585), O(L_3575), O(R_3581), O(row_3596), O(run_3598), O(toBody_3627), O(roll_3622), O(goal_3587), O(slide_3586), O(settle_3635), O(attr_3583), O(tw_3588), O(life_3604), O(look_3599), O(cam_3584), O(where_3646), O(people_3591), O(mix_3569) }), 25)); V paint_3648 = js_fn(w550, Vs({ O(cam_3584), O(step_3647), O(g_3579), O(R_3581), O(LIGHT_3571), O(wide_3597), O(widths_3623), O(stop_3606), O(slide_3586), O(whole_3628), O(tw_3588), O(V_3566), O(B_3580), O(WIDE_3629), O(part_3607), O(meet_3601), O(cl_3568), O(L_3575), O(said_3603), O(down_3585), O(shown_3589), O(row_3596), O(at_3582), O(DARK_3572), O(last__3620), O(mix_3569), O(text_3643), O(STOPS_3576), O(FACE_3573), O(T_3574), O(name_3645), O(opt_3563), O(sideX_3639), O(soft_3570), O(turn_3602), O(words_3595), O(isPart_3608), O(P_3564), O(attr_3583), O(isColor_3633), O(colors_3632), O(cKey_3634), O(strip_3594), O(STEP_3631) }), 44); (void)paint_3648; 
bset(opt_3563, ({ auto t_3869 = opt_3563->v[0]; tru(t_3869) ? t_3869 : js_objlit(nullptr, nullptr, 0); }));
bset(P_3564, get(js_global("window"), W[688], &C[2275]));
bset(Y_3565, get(js_global("window"), W[878], &C[2276]));
bset(V_3566, get(js_global("window"), W[672], &C[2277]));
bset(M_3567, get(js_global("window"), W[801], &C[2278]));
V t_3870 = Y_3565->v[0]; bset(cl_3568, get(t_3870, W[875], &C[2279])); bset(mix_3569, get(t_3870, W[874], &C[2280])); bset(soft_3570, get(t_3870, W[876], &C[2281]));
bset(LIGHT_3571, get(V_3566->v[0], W[982], &C[2282]));
bset(DARK_3572, get(V_3566->v[0], W[981], &C[2283]));
bset(FACE_3573, S(W[1025]));
bset(T_3574, ({ V t_3874 = js_objlit(nullptr, nullptr, 0); js_put(t_3874, W[42], S(W[8])); js_put(t_3874, W[43], S(W[9])); js_put(t_3874, W[44], S(W[10])); js_put(t_3874, W[45], S(W[11])); js_put(t_3874, W[46], S(W[12])); js_put(t_3874, W[13], S(W[13])); js_put(t_3874, W[47], S(W[14])); js_put(t_3874, W[48], S(W[15])); js_assign(t_3874, get(opt_3563->v[0], W[53], &C[2284])); t_3874; }));
bset(L_3575, ({ V t_3875 = js_objlit(nullptr, nullptr, 0); js_put(t_3875, W[57], N((-0.86f))); js_put(t_3875, W[58], N(0.122f)); js_put(t_3875, W[59], N(0.072f)); js_put(t_3875, W[60], N(0.52f)); js_put(t_3875, W[61], N(0.115f)); js_put(t_3875, W[62], N((-0.725f))); js_put(t_3875, W[63], N(0.076f)); js_put(t_3875, W[64], N(1.82f)); js_put(t_3875, W[65], N((-2.455f))); js_put(t_3875, W[66], js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4)); js_put(t_3875, W[67], N(0.595f)); js_put(t_3875, W[68], N(0.146f)); js_put(t_3875, W[69], N(0.074f)); js_put(t_3875, W[70], N((-0.76f))); js_put(t_3875, W[71], js_arr(Vs({ N((-0.06f)), N(0.33f) }), 2)); js_put(t_3875, W[50], N(0.19f)); js_put(t_3875, W[72], N(0.2f)); js_put(t_3875, W[73], N((float)(360))); js_put(t_3875, W[74], N(0.5f)); js_put(t_3875, W[46], js_arr(Vs({ N((-0.76f)), N((-0.4f)) }), 2)); js_put(t_3875, W[75], N(0.06f)); js_put(t_3875, W[76], N(0.064f)); js_put(t_3875, W[77], N(0.2f)); js_put(t_3875, W[1010], N(0.42f)); js_put(t_3875, W[162], N((-0.02f))); js_put(t_3875, W[78], N(0.45f)); js_put(t_3875, W[79], N(0.82f)); js_put(t_3875, W[80], N(0.55f)); js_put(t_3875, W[81], N(0.092f)); js_put(t_3875, W[82], N(2.6f)); js_put(t_3875, W[83], N(0.07f)); js_put(t_3875, W[84], N(1.06f)); js_put(t_3875, W[85], N(1.8f)); js_put(t_3875, W[86], N((float)(4))); js_assign(t_3875, get(opt_3563->v[0], W[118], &C[2285])); t_3875; }));
bset(STOPS_3576, ({ V t_3876 = js_arr(nullptr, 0); js_push(t_3876, js_objlit(KT[358], Vs({ S(W[42]), get(T_3574->v[0], W[44], &C[2286]), js_arr(Vs({ S(W[504]) }), 1), js_arr(Vs({ S(W[25]) }), 1) }), 4)); js_push_all(t_3876, get(P_3564->v[0], W[674], &C[2287])); js_push(t_3876, js_objlit(KT[358], Vs({ S(W[45]), get(T_3574->v[0], W[45], &C[2288]), js_arr(Vs({ S(W[504]) }), 1), js_arr(Vs({ S(W[25]) }), 1) }), 4)); t_3876; }));
V ORDER_3577 = js_arr(Vs({ S(W[698]), S(W[725]), S(W[743]), S(W[738]), S(W[706]) }), 5); (void)ORDER_3577;
V MOVES_3578 = js_mcall(ORDER_3577, W[441], M_flatMap, 1, Vs({ js_fn(w507, Vs({ O(M_3567) }), 1) })); (void)MOVES_3578;
bset(g_3579, NUL_());
bset(B_3580, js_mcall(Y_3565->v[0], W[865], M_none, 1, Vs({ ({ auto t_3877 = get(opt_3563->v[0], W[54], &C[2291]); tru(t_3877) ? t_3877 : js_mcall(P_3564->v[0], W[681], M_none, 0, nullptr); }) })));
bset(R_3581, val(180));
bset(at_3582, ((eq(get(opt_3563->v[0], W[106], &C[2292]), UNDEF)) ? N((float)(1)) : get(opt_3563->v[0], W[106], &C[2293])));
bset(attr_3583, S(W[25]));
bset(cam_3584, NUL_());
bset(down_3585, NUL_());
bset(slide_3586, val(0));
bset(goal_3587, NUL_());
bset(tw_3588, NUL_());
bset(shown_3589, val(0));
bset(moveNo_3590, val(0));
bset(people_3591, js_arr(Vs({ NUL_() }), 1));
bset(who_3592, val(0));
int last_3593 = 0; (void)last_3593;
bset(strip_3594, val(0));
bset(words_3595, js_arr(nullptr, 0));
bset(row_3596, val(0));
bset(wide_3597, NUL_());
bset(run_3598, NUL_());
bset(look_3599, js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2));
bset(clock_3600, val(0));
bset(meet_3601, val(0));
bset(turn_3602, val(0));
bset(said_3603, val(0));
bset(life_3604, js_mcall(get(js_global("window"), W[987], &C[2294]), W[986], M_none, 0, nullptr));
bset(idle_3605, js_mcall(M_3567->v[0], W[798], M_none, 1, Vs({ S(W[704]) })));
bset(stop_3606, js_fn(w509, Vs({ O(STOPS_3576), O(at_3582) }), 2));
bset(part_3607, js_fn(w510, Vs({ O(P_3564), O(at_3582) }), 2));
bset(isPart_3608, js_fn(w511, Vs({ O(at_3582), O(P_3564) }), 2));
bset(tell_3609, js_fn(w512, Vs({ O(opt_3563), O(api_3649) }), 2));
(void)js_mcall(B_3580->v[0], W[828], M_none, 1, Vs({ idle_3605->v[0] }));
(void)js_mcall(B_3580->v[0], W[176], M_none, 1, Vs({ N(0.05f) }));
bset(row_3596, at_3582->v[0]);
bset(moveOf_3610, js_fn(w513, Vs({ MOVES_3578, O(M_3567) }), 2));
bset(fix_3611, js_fn(w514, Vs({ MOVES_3578 }), 1));
bset(person_3612, js_fn(w515, Vs({ O(people_3591), O(P_3564) }), 2));




bset(start_3617, js_fn(w520, Vs({ O(B_3580) }), 1));


bset(last__3620, val((js_len(STOPS_3576->v[0]) - (float)(1))));



bset(next__3624, js_fn(w529, Vs({ O(wide_3597), O(L_3575), O(R_3581) }), 3));
bset(GOES_3625, val(0.3f));
bset(FLICK_3626, val(0.4f));
bset(toBody_3627, js_fn(w530, Vs({ O(R_3581), O(cam_3584) }), 2));
bset(whole_3628, js_fn(w531, Vs({ O(stop_3606) }), 1));
bset(WIDE_3629, js_fn(w532, Vs({ O(R_3581) }), 1));
bset(LONG_3630, val(((num(idx(get(L_3575->v[0], W[71], &C[2307]), 1)) - num(idx(get(L_3575->v[0], W[71], &C[2308]), 0))) * num(R_3581->v[0]))));
bset(STEP_3631, val((num(get(L_3575->v[0], W[72], &C[2309])) * num(R_3581->v[0]))));
bset(colors_3632, js_fn(w533, Vs({ O(P_3564), O(part_3607), O(attr_3583) }), 3));
bset(isColor_3633, js_fn(w534, Vs({ O(attr_3583) }), 1));
bset(cKey_3634, js_fn(w535, Vs({ O(attr_3583) }), 1));




bset(sideX_3639, js_fn(w540, Vs({ O(L_3575) }), 1));
bset(aim_3640, js_fn(w541, Vs({ O(look_3599), O(R_3581) }), 2));



V nth_3644 = js_fn(w546, Vs({ O(T_3574) }), 1); (void)nth_3644;
bset(name_3645, js_fn(w547, Vs({ O(stop_3606), O(who_3592), O(T_3574), O(moveNo_3590), MOVES_3578, nth_3644, O(moveOf_3610), O(part_3607), O(B_3580) }), 9));



bset(api_3649, ({ V t_3882 = js_objlit(nullptr, nullptr, 0); { V g_ = js_fn(w561, Vs({ O(B_3580) }), 1); g_.t = T_GET; js_put(t_3882, W[54], g_); } { V g_ = js_fn(w562, Vs({ O(stop_3606) }), 1); g_.t = T_GET; js_put(t_3882, W[992], g_); } { V g_ = js_fn(w563, Vs({ O(attr_3583) }), 1); g_.t = T_GET; js_put(t_3882, W[1027], g_); } { V g_ = js_fn(w564, Vs({ O(moveOf_3610), O(moveNo_3590) }), 2); g_.t = T_GET; js_put(t_3882, W[45], g_); } js_put(t_3882, W[1028], MOVES_3578); js_put(t_3882, W[358], B_3580->v[0]); js_put(t_3882, W[827], js_fn(w565, Vs({ O(settle_3635), O(wear_3614), O(stop_3606), O(people_3591), O(tell_3609) }), 5)); js_put(t_3882, W[227], js_fn(w566, Vs({ O(settle_3635), O(run_3598), O(row_3596), O(STOPS_3576), O(go_3618) }), 5)); js_put(t_3882, W[1029], anyone_3619->v[0]); js_put(t_3882, W[828], js_fn(w568, Vs({ O(settle_3635), O(stop_3606), O(at_3582), O(row_3596), O(STOPS_3576), O(run_3598), O(attr_3583), O(play_3616), MOVES_3578 }), 9)); js_put(t_3882, W[145], js_fn(w570, Vs({ O(B_3580) }), 1)); js_put(t_3882, W[1030], press_3636); js_put(t_3882, W[834], drag_3637); js_put(t_3882, W[228], end_3638); js_put(t_3882, W[1031], aim_3640->v[0]); js_put(t_3882, W[1032], key_3642); js_put(t_3882, W[176], step_3647->v[0]); js_put(t_3882, W[354], paint_3648); { V g_ = js_fn(w571, Vs({ O(stop_3606), O(name_3645) }), 2); g_.t = T_GET; js_put(t_3882, W[51], g_); } t_3882; }));
return api_3649->v[0];
return UNDEF;
}
static V w506(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b506((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-round.js */
static void s572(void) {
set(js_global("window"), W[1033], js_fn(w506, nullptr, 0), &C[2336]);

}
/* kept, circle-avatar.js:6 */
static V b575(V *E) {
{ return js_mcall(get(js_global("window"), W[688], &C[2353]), W[687], M_none, 1, Vs({ js_mcall(js_global("localStorage"), W[1035], M_getItem, 1, Vs({ E[0] })) })); }
return UNDEF;
}
static V w575(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b575(E)); }
/* keep, circle-avatar.js:6 */
static V b576(V *E) {
{ (void)js_mcall(js_global("localStorage"), W[1036], M_setItem, 2, Vs({ E[0], js_mcall(get(js_global("window"), W[688], &C[2354]), W[686], M_none, 1, Vs({ get(E[1].o->v[0], W[54], &C[2355]) })) })); }
return UNDEF;
}
static V w576(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b576(E)); }
/* a function, circle-avatar.js:7 */
static V b578(V *E) {
return js_mcall(E[0], W[48], M_none, 0, nullptr);
}
static V w578(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b578(E)); }
/* a function, circle-avatar.js:7 */
static V b579(V *E) {
(void)js_call(E[0], 0, nullptr);
(void)js_mcall(E[1], W[47], M_none, 0, nullptr);
return UNDEF;
}
static V w579(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b579(E)); }
/* open, circle-avatar.js:7 */
static V b577(V *E) {
return ({ auto t_3942 = E[0].o->v[0]; tru(t_3942) ? t_3942 : ({ auto t_3943 = js_mcall(js_global("window"), W[1033], M_none, 1, Vs({ js_objlit(KT[360], Vs({ ({ auto t_3944 = js_call(E[1], 0, nullptr); tru(t_3944) ? t_3944 : js_mcall(get(js_global("window"), W[688], &C[2356]), W[681], M_none, 0, nullptr); }), N((float)(3)), B(false), E[2], E[3], js_fn(w578, Vs({ E[4] }), 1), js_fn(w579, Vs({ E[5], E[4] }), 2) }), 7) })); bset(E[0].o, t_3943); t_3943; }); });
}
static V w577(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b577(E)); }
/* at, circle-avatar.js:7 */
static V b580(V *E, float x_3897, float y_3898) {
V t_3945 = js_mcall(E[0], W[1037], M_none, 0, nullptr); V cx_3899 = get(t_3945, W[1038], &C[2357]); (void)cx_3899; V cy_3900 = get(t_3945, W[1039], &C[2358]); (void)cy_3900; V R_3901 = get(t_3945, W[691], &C[2359]); (void)R_3901;
return js_arr(Vs({ N((((x_3897 - num(cx_3899)) / num(R_3901)) * (float)(180))), N((((y_3898 - num(cy_3900)) / num(R_3901)) * (float)(180))) }), 2);
return UNDEF;
}
static V w580(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b580(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-avatar.js:9 */
static V b582(V *E, V x_3902, float cx_3903, float cy_3904, float R_3905) {
(void)js_mcall(x_3902, W[259], M_save, 0, nullptr);
(void)js_mcall(x_3902, W[328], M_translate, 2, Vs({ N((cx_3903 - R_3905)), N((cy_3904 - R_3905)) }));
(void)js_mcall(x_3902, W[330], M_scale, 2, Vs({ N((R_3905 / (float)(180))), N((R_3905 / (float)(180))) }));
(void)js_mcall(js_call(E[0], 0, nullptr), W[354], M_none, 1, Vs({ x_3902 }));
(void)js_mcall(x_3902, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w582(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b582(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:10 */
static V b584(V *E, V p_3908, V q_3909) {
return js_mcall(E[0].o->v[0], W[834], M_none, 1, Vs({ js_call(E[1], 2, Vs({ p_3908, q_3909 })) }));
}
static V w584(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b584(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:10 */
static V b585(V *E) {
(void)js_mcall(E[0].o->v[0], W[228], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr);
return UNDEF;
}
static V w585(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b585(E)); }
/* a function, circle-avatar.js:10 */
static V b583(V *E, V x_3906, V y_3907) {
(void)({ V t_3949 = js_call(E[0], 0, nullptr); js_mcall(t_3949, W[1030], M_none, 1, Vs({ js_call(E[1], 2, Vs({ x_3906, y_3907 })) })); });
return js_objlit(KT[361], Vs({ js_fn(w584, Vs({ O(E[2].o), E[1] }), 2), js_fn(w585, Vs({ O(E[2].o), E[3] }), 2) }), 2);
return UNDEF;
}
static V w583(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b583(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static bool b586(V *E, V dt_3910) {
(void)js_mcall(js_call(E[0], 0, nullptr), W[176], M_none, 1, Vs({ dt_3910 }));
return (true);
return 0;
}
static V w586(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b586(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static V b587(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[228], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr); }
return UNDEF;
}
static V w587(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b587(E)); }
/* page, circle-avatar.js:8 */
static V b581(V *E) {
return js_objlit(KT[362], Vs({ B(true), S(W[440]), B(true), js_arr(nullptr, 0), js_fn(w582, Vs({ E[0] }), 1), js_fn(w583, Vs({ E[0], E[1], O(E[2].o), E[3] }), 4), js_fn(w586, Vs({ E[0] }), 1), js_fn(w587, Vs({ O(E[2].o), E[3] }), 2) }), 8);
}
static V w581(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b581(E)); }
/* a function, circle-avatar.js:15 */
static V b589(V *E, V him_3912, V base_3913) {
return js_mcall(E[0], W[1045], M_none, 1, Vs({ base_3913 }));
}
static V w589(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b589(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:15 */
static bool b590(V *E) {
return ((num(js_mcall(E[0], W[1046], M_none, 0, nullptr)) > (float)(0)));
}
static V w590(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b590(E)); }
/* a function, circle-avatar.js:15 */
static V b591(V *E, V him_3914, V base_3915) {
return js_mcall(E[0], W[1047], M_none, 1, Vs({ base_3915 }));
}
static V w591(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b591(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:15 */
static bool b592(V *E) {
return ((num(js_mcall(E[0], W[1048], M_none, 0, nullptr)) > (float)(0)));
}
static V w592(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b592(E)); }
/* a function, circle-avatar.js:15 */
static V b593(V *E, V dt_3916) {
return js_mcall(E[0], W[1049], M_none, 1, Vs({ dt_3916 }));
}
static V w593(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b593(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:15 */
static V b594(V *E) {
return js_mcall(E[0], W[1050], M_none, 0, nullptr);
}
static V w594(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b594(E)); }
/* a function, circle-avatar.js:15 */
static V b595(V *E) {
return js_mcall(E[0], W[1051], M_none, 0, nullptr);
}
static V w595(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b595(E)); }
/* a function, circle-avatar.js:15 */
static V b596(V *E) {
return js_mcall(E[0], W[1052], M_none, 0, nullptr);
}
static V w596(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b596(E)); }
/* a function, circle-avatar.js:15 */
static V b597(V *E) {
return js_mcall(E[0], W[1053], M_none, 0, nullptr);
}
static V w597(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b597(E)); }
/* a function, circle-avatar.js:15 */
static V b598(V *E, V g_3917, V him_3918) {
(void)js_mcall(g_3917, W[259], M_save, 0, nullptr);
(void)js_mcall(g_3917, W[328], M_translate, 2, Vs({ js_mcall(E[0], W[1054], M_none, 0, nullptr), js_mcall(E[0], W[1055], M_none, 0, nullptr) }));
(void)js_mcall(g_3917, W[329], M_rotate, 1, Vs({ js_mcall(E[0], W[1056], M_none, 0, nullptr) }));
(void)js_mcall(g_3917, W[330], M_scale, 2, Vs({ js_mcall(E[0], W[1057], M_none, 0, nullptr), js_mcall(E[0], W[1057], M_none, 0, nullptr) }));
(void)js_mcall(g_3917, W[328], M_translate, 2, Vs({ N((float)(0)), N((-num(js_mcall(E[0], W[1058], M_none, 0, nullptr)))) }));
(void)js_call(him_3918, 1, Vs({ g_3917 }));
(void)js_mcall(g_3917, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w598(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b598(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b599() {

return UNDEF;
}
static V w599(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b599()); }
/* a function, circle-avatar.js:16 */
static bool b600() {
return (true);
}
static V w600(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b600()); }
/* a function, circle-avatar.js:16 */
static V b601(V *E, V him_3919, V base_3920) {
V q_3921 = js_mcall(get(js_global("window"), W[1044], &C[2361]), W[1059], M_none, 2, Vs({ him_3919, get(E[0], W[1060], &C[2362]) })); (void)q_3921;
bset(E[1].o, (tru(q_3921) ? js_mcall(js_global("window"), W[1044], M_none, 4, Vs({ get(q_3921, W[164], &C[2363]), get(q_3921, W[873], &C[2364]), UNDEF, base_3920 })) : NUL_()));
return UNDEF;
}
static V w601(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b601(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static bool b602(V *E) {
return !!tru(E[0].o->v[0]);
}
static V w602(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b602(E)); }
/* a function, circle-avatar.js:16 */
static V b603(V *E, V dt_3922) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[176], M_none, 1, Vs({ dt_3922 }));
if (tru(get(E[0].o->v[0], W[1061], &C[2365]))) { bset(E[0].o, NUL_()); } }
return UNDEF;
}
static V w603(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b603(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b604(V *E) {
bset(E[0].o, NUL_());
return UNDEF;
}
static V w604(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b604(E)); }
/* a function, circle-avatar.js:16 */
static V b605(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1062], &C[2366]), 0) : N((float)(0)));
}
static V w605(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b605(E)); }
/* a function, circle-avatar.js:16 */
static V b606(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1062], &C[2367]), 1) : N((float)(0)));
}
static V w606(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b606(E)); }
/* a function, circle-avatar.js:16 */
static V b607(V *E) {
return (tru(E[0].o->v[0]) ? get(E[0].o->v[0], W[1063], &C[2368]) : N((float)(9)));
}
static V w607(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b607(E)); }
/* a function, circle-avatar.js:16 */
static V b608(V *E, V g_3923, V him_3924) {
V m_3925 = js_mcall(g_3923, W[1064], M_none, 0, nullptr); (void)m_3925;
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[354], M_none, 4, Vs({ g_3923, N(hyp(num(get(m_3925, W[880], &C[2369])), num(get(m_3925, W[689], &C[2370])))), him_3924, get(E[1], W[1060], &C[2371]) })); } else { (void)js_call(him_3924, 1, Vs({ g_3923 })); }
return UNDEF;
}
static V w608(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b608(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* across, circle-avatar.js:14 */
static V b588(V *E) {
if (!tru(get(js_global("window"), W[1044], &C[2360]))) { return js_objlit(KT[363], Vs({ js_fn(w589, Vs({ E[0] }), 1), js_fn(w590, Vs({ E[0] }), 1), js_fn(w591, Vs({ E[0] }), 1), js_fn(w592, Vs({ E[0] }), 1), js_fn(w593, Vs({ E[0] }), 1), js_fn(w594, Vs({ E[0] }), 1), js_fn(w595, Vs({ E[0] }), 1), js_fn(w596, Vs({ E[0] }), 1), js_fn(w597, Vs({ E[0] }), 1), js_fn(w598, Vs({ E[0] }), 1) }), 10); }
Obj *b_3911 = box(NUL_());
return js_objlit(KT[363], Vs({ js_fn(w599, nullptr, 0), js_fn(w600, nullptr, 0), js_fn(w601, Vs({ E[0], O(b_3911) }), 2), js_fn(w602, Vs({ O(b_3911) }), 1), js_fn(w603, Vs({ O(b_3911) }), 1), js_fn(w604, Vs({ O(b_3911) }), 1), js_fn(w605, Vs({ O(b_3911) }), 1), js_fn(w606, Vs({ O(b_3911) }), 1), js_fn(w607, Vs({ O(b_3911) }), 1), js_fn(w608, Vs({ O(b_3911), E[0] }), 2) }), 10);
return UNDEF;
}
static V w588(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b588(E)); }
/* a function, circle-avatar.js:19 */
static V b610(V *E, V q_3932) {
return js_mcall(E[0], W[300], M_none, 1, Vs({ q_3932 }));
}
static V w610(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b610(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:19 */
static bool b611() {
return (false);
}
static V w611(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b611()); }
/* a function, circle-avatar.js:20 */
static V b613(V *E) {
return js_mcall(E[0], W[335], M_none, 0, nullptr);
}
static V w613(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b613(E)); }
/* a function, circle-avatar.js:20 */
static V b614(V *E) {
return js_mcall(E[0], W[336], M_none, 0, nullptr);
}
static V w614(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b614(E)); }
/* a function, circle-avatar.js:20 */
static V b615(V *E) {
return js_mcall(E[0], W[351], M_none, 0, nullptr);
}
static V w615(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b615(E)); }
/* a function, circle-avatar.js:20 */
static V b616(V *E) {
return js_mcall(E[0], W[352], M_none, 0, nullptr);
}
static V w616(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b616(E)); }
/* a function, circle-avatar.js:20 */
static V b617(V *E) {
return js_mcall(E[0], W[353], M_none, 0, nullptr);
}
static V w617(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b617(E)); }
/* make, circle-avatar.js:20 */
static V b612(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[228], M_none, 0, nullptr); }
bset(E[1].o, (tru(E[2]) ? N((float)((-1))) : js_mcall(E[3], W[42], M_none, 0, nullptr)));
bset(E[4].o, js_mcall(E[3], W[990], M_none, 0, nullptr));
V own_3933 = ({ auto t_3950 = js_call(E[5], 0, nullptr); tru(t_3950) ? t_3950 : js_mcall(get(js_global("window"), W[688], &C[2372]), W[681], M_none, 0, nullptr); }); (void)own_3933;
(void)js_mcall(E[3], W[319], M_none, 1, Vs({ js_mcall(js_global("window"), W[988], M_none, 1, Vs({ own_3933 })) }));
bset(E[0].o, js_mcall(js_global("window"), W[998], M_none, 1, Vs({ js_objlit(KT[365], Vs({ own_3933, E[1].o->v[0], js_mcall(E[3], W[194], M_none, 0, nullptr), E[4].o->v[0], js_fn(w613, Vs({ E[3] }), 1), js_fn(w614, Vs({ E[3] }), 1), js_mcall(E[3], W[193], M_none, 0, nullptr), js_fn(w615, Vs({ E[3] }), 1), js_fn(w616, Vs({ E[3] }), 1), js_fn(w617, Vs({ E[3] }), 1), E[6], get(E[3], W[997], &C[2373]), E[2], js_call(E[7], 0, nullptr) }), 14) })));
return UNDEF;
}
static V w612(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b612(E)); }
/* a function, circle-avatar.js:22 */
static bool b618(V *E, V dt_3934) {
if (((!tru(E[0]) && (!eq(E[1].o->v[0], js_mcall(E[2], W[42], M_none, 0, nullptr)))) || (!eq(E[3].o->v[0], js_mcall(E[2], W[990], M_none, 0, nullptr))))) { (void)js_call(E[4], 0, nullptr); }
(void)js_mcall(E[5].o->v[0], W[882], M_none, 1, Vs({ js_mcall(E[2], W[194], M_none, 0, nullptr) }));
(void)js_mcall(E[5].o->v[0], W[176], M_none, 1, Vs({ dt_3934 }));
return (true);
return 0;
}
static V w618(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b618(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:22 */
static V b619(V *E, V x_3935, float cx_3936, float cy_3937, float R_3938) {
(void)js_mcall(x_3935, W[259], M_save, 0, nullptr);
(void)js_mcall(x_3935, W[328], M_translate, 2, Vs({ N((cx_3936 - R_3938)), N((cy_3937 - R_3938)) }));
(void)js_mcall(x_3935, W[330], M_scale, 2, Vs({ N((R_3938 / (float)(180))), N((R_3938 / (float)(180))) }));
(void)js_mcall(E[0].o->v[0], W[354], M_none, 4, Vs({ x_3935, js_mcall(E[1], W[1065], M_none, 0, nullptr), js_mcall(E[1], W[1066], M_none, 0, nullptr), js_mcall(E[1], W[1067], M_none, 0, nullptr) }));
(void)js_mcall(x_3935, W[268], M_restore, 0, nullptr);
return UNDEF;
}
static V w619(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b619(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:22 */
static V b620() {

return UNDEF;
}
static V w620(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b620()); }
/* a function, circle-avatar.js:22 */
static V b621(V *E) {
return js_mcall(E[0].o->v[0], W[940], M_none, 0, nullptr);
}
static V w621(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b621(E)); }
/* stage, circle-avatar.js:18 */
static V b609(V *E, V nobody_3926) {
V FACE_3927 = js_mcall(js_global("window"), W[323], M_none, 1, Vs({ js_objlit(KT[364], Vs({ js_fn(w610, Vs({ E[0] }), 1), js_fn(w611, nullptr, 0) }), 2) })); (void)FACE_3927;
Obj *S_3928 = box(NUL_());
Obj *who_3929 = box(val(0));
Obj *clock_3930 = box(val(0));
V make_3931 = js_fn(w612, Vs({ O(S_3928), O(who_3929), nobody_3926, E[0], O(clock_3930), E[1], FACE_3927, E[2] }), 8); (void)make_3931;
(void)js_call(make_3931, 0, nullptr);
return js_objlit(KT[366], Vs({ js_fn(w618, Vs({ nobody_3926, O(who_3929), E[0], O(clock_3930), make_3931, O(S_3928) }), 6), js_fn(w619, Vs({ O(S_3928), E[0] }), 2), js_fn(w620, nullptr, 0), js_fn(w621, Vs({ O(S_3928) }), 1) }), 4);
return UNDEF;
}
static V w609(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b609(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:24 */
static bool b622(V *E) {
return !!tru(js_call(E[0], 0, nullptr));
}
static V w622(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b622(E)); }
/* a function, circle-avatar.js:24 */
static V b623(V *E) {
{ return ({ auto t_3951 = js_mcall(js_global("localStorage"), W[1035], M_getItem, 1, Vs({ E[0] })); tru(t_3951) ? t_3951 : S(W[440]); }); }
return UNDEF;
}
static V w623(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b623(E)); }
/* a function, circle-avatar.js:24 */
static V b624(V *E) {
return js_mcall(js_global("window"), W[988], M_none, 1, Vs({ ({ auto t_3952 = js_call(E[0], 0, nullptr); tru(t_3952) ? t_3952 : js_mcall(get(js_global("window"), W[688], &C[2374]), W[681], M_none, 0, nullptr); }) }));
}
static V w624(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b624(E)); }
/* a function, circle-avatar.js:24 */
static V b625(V *E) {
return E[0].o->v[0];
}
static V w625(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b625(E)); }
/* a function, circle-avatar.js:3 */
static V b574(V api_3884) {

V KEY_3885 = S(W[1034]); (void)KEY_3885;
V T_3886 = get(get(get(get(js_global("window"), W[56], &C[2337]), W[55], &C[2338]), W[54], &C[2339]), W[53], &C[2340]); (void)T_3886;
V S_3887 = get(js_global("window"), W[252], &C[2341]); (void)S_3887;
V L_3888 = ({ V t_3939 = js_objlit(nullptr, nullptr, 0); js_assign(t_3939, get(S_3887, W[54], &C[2342])); js_put(t_3939, W[1010], get(get(S_3887, W[71], &C[2343]), W[87], &C[2344])); js_put(t_3939, W[162], get(get(S_3887, W[71], &C[2345]), W[89], &C[2346])); t_3939; }); (void)L_3888;
Obj *A_3889 = box(NUL_());
(void)({ V t_3940 = get(get(js_global("window"), W[688], &C[2347]), W[676], &C[2348]); js_assign(t_3940, get(T_3886, W[49], &C[2349])); t_3940; });
(void)({ V t_3941 = get(get(js_global("window"), W[688], &C[2350]), W[677], &C[2351]); js_assign(t_3941, get(T_3886, W[50], &C[2352])); t_3941; });
V kept_3890 = js_fn(w575, Vs({ KEY_3885 }), 1); (void)kept_3890;
V keep_3891 = js_fn(w576, Vs({ KEY_3885, O(A_3889) }), 2); (void)keep_3891;
V open_3892 = js_fn(w577, Vs({ O(A_3889), kept_3890, T_3886, L_3888, api_3884, keep_3891 }), 6); (void)open_3892;
V at_3893 = js_fn(w580, Vs({ api_3884 }), 1); (void)at_3893;
V page_3894 = js_fn(w581, Vs({ open_3892, at_3893, O(A_3889), keep_3891 }), 4); (void)page_3894;
V across_3895 = js_fn(w588, Vs({ api_3884 }), 1); (void)across_3895;
V stage_3896 = js_fn(w609, Vs({ api_3884, kept_3890, across_3895 }), 3); (void)stage_3896;
return js_objlit(KT[368], Vs({ js_objlit(KT[367], Vs({ page_3894, stage_3896 }), 2), stage_3896, js_fn(w622, Vs({ kept_3890 }), 1), js_fn(w623, Vs({ KEY_3885 }), 1), js_fn(w624, Vs({ kept_3890 }), 1), js_fn(w625, Vs({ O(A_3889) }), 1) }), 6);
return UNDEF;
}
static V w574(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b574((n > 0 ? A[0] : UNDEF))); }
/* the script circle-avatar.js */
static void s626(void) {
set(js_global("window"), W[1071], js_fn(w574, nullptr, 0), &C[2375]);

}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < 369; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (V &g : G) g = UNDEF; s2(); s60(); s72(); s113(); s155(); s174(); s233(); s457(); s504(); s572(); s626(); }
extern const JsPart js_avatar = { WS, W, 1072, G, 250, start };
