/* made by tools/js2cpp.mjs from shared/, js/circle-face.js, js/his-hand.js, js/clock-faces.js, js/avatar-parts.js, js/avatar-moves.js, js/avatar-body.js, js/avatar-draw.js, js/avatar-stage.js, js/avatar-round.js, js/circle-avatar.js: don't change it here, change the script. (acorn 8.18.0) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {
"#1C2840", "#C8D3EA", "Deep Blue, iPhone 17 Pro", "default_base_blue", "default_base_light_blue", "from", "SHARED_COLORS", "Create avatar", "Somebody new", "Swipe for a new one", "Person", "Moves", "Random", "of", "Style", "Size", "Height", "Build", "Length", "Apart", "Sleeves", "Color", "Trim", "style", "size", "height", "build", "len", "apart", "sleeve", "color", "trim", "small", "big", "short", "tall", "slim", "broad", "long", "close", "who", "hint", "person", "move", "random", "attrs", "ends", "title", "items", "words", "avatar", "screens", "SHARED_MENU", "name_y", "name_px", "beside_px", "beside", "gap", "style_y", "style_px", "arc_r", "arc_y", "shade", "words_y", "words_h", "words_px", "side_x", "side", "dot", "hold_ms", "hold_low", "random_r", "random_px", "random_w", "whole_s", "row_s", "brow", "lash", "eye", "mouth", "nose", "y", "y_lash", "in_x", "out_x", "arch", "out_y", "w", "lift", "tilt_in", "tilt_out", "shut_y", "at", "open", "r", "turn", "line", "y_nose", "bend", "open_up", "bl", "br", "mw", "mc", "mo", "look", "line_min", "pr", "wave", "px", "py", "mx", "tilt", "hear", "work", "good", "care", "calm", "huh", "faces", "every_ms", "for_ms", "ease", "h", "low_h", "eye_px", "room", "face_w", "pad", "word_px", "ring", "ring_rest", "speed", "edge_gap", "eye_y", "top_gap", "edge", "pupil", "tops", "bottoms", "rest", "asleep", "on_light", "moods", "self", "follow", "title_gap", "bar", "open_y", "side_y", "middle_y", "reach", "line_end", "clear_from", "blink_down_ms", "blink_up_ms", "sleep_ms", "wake_ms", "tie", "headphones", "hat", "hair", "ears", "step", "high", "grip", "both", "fill", "pair", "page", "ink", "part", "kind", "form", "tone", "pts", "whole", "one", "beside_hat", "under_hat", "half", "parts", "contact", "band", "tie_high", "tie_free", "neck", "out", "layers", "shut", "point", "folds", "track", "ms", "eyes_y", "eyes_px", "eyes_room", "stand", "wheel", "mark", "switch", "after", "over", "under", "off", "pen", "colon", "title_y", "title_px", "rest_s", "circles", "shades", "page_wheel", "rows", "seconds", "face", "eyelids", "clothes", "hand", "meter", "live", "SHARED_STYLES", "t", "e", "forEach", "beginPath", "moveTo", "arc", "save", "round", "lineJoin", "lineCap", "lineWidth", "fillStyle", "strokeStyle", "closePath", "stroke", "restore", "tm", "push", "unshift", "lineTo", "CLOCK_SMALL", "time", "eyes", "lid", "lidR", "clip", "globalAlpha", "fillRect", "butt", "lk", "quadraticCurveTo", "nk", "font", "measureText", "width", "wide", "roundRect", "left", "textAlign", "middle", "textBaseline", "fillText", "0px", "letterSpacing", "center", "includes", "map", "concat", "reverse", "on", "filter", "slice", "draw", "smile", "seat", "place", "wears", "dress", "dressed", "up", "down", "CL", "barFits", "meterHigh", "mood", "top", "bottom", "MOODS", "BAR", "has", "smallWide", "REST", "sleepy", "CIRCLE_FACE", "x", "U", "bezierCurveTo", "pointing", "HIS_HAND", "translate", "rotate", "scale", "#1C2841", "#7A859D", "CLOCK_DIGITS", "glide", "him", "M", "H", "T", "fly", "Y", "n", "v", "was", "X", "sx", "air", "lean", "nod", "hour", "minute", "second", "paint", "CLOCK_FACE", "s", "c", "body", "find", "id", "styles", "indexOf", "pal", "Man", "Round", "Windblown", "Rings", "brows", "Soft", "Button", "Smile", "beard", "None", "glasses", "phones", "Big round", "wear", "#D9483B", "shirt", "T-shirt", "#F4F6FB", "Bow tie", "pants", "Jeans", "#3D63B8", "shoes", "Sneakers", "marks", "#E86FA0", "hold", "hands", "Plain", "Woman", "Oval", "Ponytail", "Lashes", "Arched", "late", "Bob", "Long", "Long waves", "High bun", "Pigtails", "Braids", "Space buns", "Curls", "Afro", "Side part", "Dreadlocks", "Top knot", "Side tail", "Half up", "Long with bangs", "Short waves", "Short", "Buzz cut", "Quiff", "Spikes", "Mohawk", "Bowl", "Bald", "Mullet", "Shaved sides", "Cornrows", "Straight", "Pointed", "Almond", "Big", "Cat", "Grin", "Laugh", "Smirk", "Side line", "Triangle", "Dress", "Jacket", "Shorts", "Heels", "Boots", "Cartoon", "", "flatMap", "A", "#F9DCC4", "#F3C9A5", "#E8B088", "#D9966B", "#C17F55", "#A06540", "#7E4B2E", "#5C3522", "#3F2419", "#A9BBDD", "#8FB8DE", "#9CCB9A", "#C7A6E0", "#F2A7B8", "#17130F", "#3B2417", "#5E3A21", "#8A5A2F", "#B98242", "#E2B866", "#F3DFA6", "#B5482A", "#D9693B", "#8C8F98", "#DCDFE6", "#7C5CD6", "#2F8FD8", "#2FA58A", "#3E2A1C", "#6B4423", "#A8752E", "#5B7F3A", "#2F9E77", "#3A86D1", "#7FB4E6", "#7A5CC9", "#7C8794", "#C2415B", "#E0A21B", "#E0607E", "#F08FA6", "#8E2F3F", "#B5563C", "#30343D", "#8C939F", "#4FA3E0", "#5E8C4A", "#A9C25D", "#F2C53D", "#EE8A3C", "#F5B5C8", "#C2A6EA", "#D9B98A", "skin", "lips", "Mittens", "White gloves", "Boxing gloves", "Robot", "Hooks", "Body", "all", "Skin", "name", "view", "colorName", "Face", "head", "Square", "Wide", "Full", "Hair", "Eyes", "Sleepy", "Dots", "Smiling", "Stars", "Wink", "Hearts", "Swirls", "Buttons", "Angry", "Eyebrows", "Bushy", "Thin", "Cross", "Worried", "One brow", "Nose", "Big and round", "Hook", "Turned up", "Clown", "Mouth", "Full lips", "Small", "Tongue out", "Surprised", "Sad", "Gap tooth", "Whistle", "Wavy", "Big teeth", "Fangs", "Beard", "Stubble", "Mustache", "Handlebar", "Goatee", "Full beard", "Long beard", "Sideburns", "Chin strap", "Soul patch", "Cheeks", "Blush", "Freckles", "Beauty spot", "War paint", "Plaster", "Whiskers", "Tear", "Ears", "Earrings", "Hoops", "Glasses", "Sunglasses", "Cat eye", "Half moon", "Monocle", "Visor", "Ski goggles", "Eye patch", "Headphones", "Ear buds", "With a wire", "With a mic", "Cat ears", "Hat", "Baseball cap", "Cap backwards", "Knitted", "Top hat", "Fedora", "Cowboy", "Straw hat", "Bucket hat", "Beret", "Crown", "Party hat", "Wizard", "Headband", "Hard hat", "Chef", "Captain", "Bunny ears", "Flowers", "Propeller", "Halo", "Winter hat", "Horns", "Helmet", "Shirt", "chest", "Long sleeves", "Buttoned", "Hoodie", "Tank top", "Stripes", "Karate suit", "Sweater", "Jersey", "Overalls", "Heart", "Star", "Vest", "Checked", "Rainbow", "Neck", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Pearls", "Hands", "Open", "Fists", "Thumbs up", "Peace", "Paws", "Claws", "Pants", "legs", "Joggers", "Flared", "Tights", "Skirt", "Long skirt", "Striped side", "Cargo", "Ripped", "Kilt", "Tutu", "Shoes", "feet", "High tops", "Tall boots", "Dress shoes", "Sandals", "Roller skates", "Slippers", "Barefoot", "Cowboy boots", "Flippers", "Ballet shoes", "Bunny slippers", "Holding", "Balloon", "Microphone", "Flower", "Marble", "Magic wand", "Flag", "Umbrella", "Ice cream", "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789", "join", "AVATAR_DRAW", "other", "PARTS", "COLORS", "ATTR", "ENDS", "sliders", "palette", "auto", "MAN", "WOMAN", "copy", "change", "dice", "code", "read", "AVATAR_PARTS", "b", "L", "R", "l", "k", "o", "lin", "number", "Dance ", "Dance", "group", "keys", "loop", "z", "p", "idle", "Stand", "Easy", "Wave", "bow", "Bow", "clap", "Clap", "sit", "Sit down", "stay", "cross", "Sit cross-legged", "lie", "Lie down", "sleep", "Sleep", "faint", "Fall over", "limp", "jump", "Jump", "star", "Star jumps", "back", "Backflip", "front", "Front flip", "Cartwheel", "Handstand", "tramp", "Trampoline", "Push-ups", "spin", "Spin around", "Turn", "pirouette", "Pirouette", "kungfu", "Kung fu", "Fight", "karate", "Karate", "box", "Shadow boxing", "disco", "Disco", "prance", "Prance", "twist", "The twist", "robot", "moonwalk", "Moonwalk", "cancan", "High kicks", "hips", "Hip swing", "run", "Run", "break", "Breakdance", "kick", "Roundhouse kick", "Flying kick", "blocks", "Blocks and strikes", "sideflip", "Side flip", "rope", "Skip rope", "splits", "Jump into the splits", "tree", "Yoga tree", "kneel", "Kneel", "cheer", "Cheer", "laugh", "slip", "Slip and fall", "Headbanging", "guitar", "Air guitar", "arms", "Arm wave", "salsa", "Salsa", "worm", "The worm", "windmill", "Windmill", "STAND", "list", "get", "dance", "flip", "AVATAR_MOVES", "woman", "leg", "torso", "arm", "shoulder", "hip", "ankle", "thick", "limb", "q", "P", "av", "D", "held", "fade", "strings", "hem", "ghost", "next", "wild", "limpFor", "hide", "bones", "hang", "set", "play", "hangs", "u", "some", "f", "way", "drag", "stiff", "old", "waist", "i", "grab", "pull", "drop", "lap", "function", "then", "goal", "q0", "show", "frames", "HIP", "CHEST", "HEAD", "SL", "SR", "EL", "ER", "HL", "HR", "PL", "PR", "KL", "KR", "FL", "FR", "NOSE", "make", "twin", "still", "sizes", "total", "add", "sub", "unit", "mid", "mix", "cl", "soft", "I", "AVATAR_BODY", "ellipse", "a", "K", "put", "see", "pt", "away", "locks", "bob", "lock", "curl", "mullet", "tail", "waves", "pig", "braid", "dread", "scarf", "cape", "wire", "#", "toString", "padStart", "0", "#8FA0C4", "#141C30", "fat", "afro", "buns", "curls", "spikes", "mohawk", "none", "thin", "sides", "plain", "crop", "tufts", "quiff", "#0B101C", "#D9738A", "#5A1420", "#E4677C", "#E9C25A", "rgba(200,211,234,.28)", "rgba(244,246,251,.5)", "#F2D6C8", "#4A1522", "#E9C9A2", "blink", "length", "reduce", "sort", "F", "C", "pop", "bare", "heel", "shaft", "wheels", "sole", "dark", "strap", "lace", "bunny", "fluff", "flare", "cuff", "stripe", "pocket", "rip", "check", "thumbs", "#C76A7F", "bib", "vest", "loose", "rainbow", "checks", "dots", "stripes", "knit", "jacket", "jersey", "slides", "tank", "hood", "low", "gi", "buttons", "collar", "sign", "heart", "#B98A22", "#D9A15E", "S", "B", "by", "parted", "bowl", "full", "camera", "tint", "lum", "DARK", "LIGHT", "PALE", "alone", "start", "alive", "AVATAR_LIFE", "AVATAR_HAS", "HOUR_NEAR", "clock", "FACE", "ride", "since", "go", "glass", "stop", "end", "AVATAR_STAGE", "findIndex", "600 ", "px ", "now", "row", "axis", "trail", "v0", "c0", "shift", "to", "ArrowLeft", "ArrowRight", "ArrowDown", " ", "vibrate", "ready", "rgba(10,16,30,", ")", "rgba(0,0,0,", "rgba(200,211,234,.72)", "rgba(90,95,106,.86)", "rgba(200,211,234,.82)", "rgba(28,40,64,.3)", "Extras", "Inter, -apple-system, system-ui, sans-serif", " \302\267 ", "attr", "MOVES", "anyone", "press", "aim", "key", "AVATAR_SCREEN", "jonemo.avatar", "getItem", "setItem", "circle", "cx", "cy", "no_eyes", "balls", "tick", "leave", "BOUNCE", "bounce_go", "bounce_on", "bounce_step", "bounce_off", "bounce_u", "bounce_v", "bounce_since", "bounce_x", "bounce_y", "bounce_a", "bounce_k", "bounce_mid", "outline", "fresh", "done", "toward", "bumped", "getTransform", "room_x", "room_y", "room_k", "stage", "made", "probe", "CIRCLE_AVATAR"
};
JS_OUT static const Str *W[1043];
JS_OUT static const Str *KT_[2002]; JS_OUT static const Str **KT[363];
static const uint16_t KI[] = { 3, 3, 4, 5, 9, 23, 24, 25, 26, 27, 28, 29, 30, 31, 6, 24, 25, 26, 27, 28, 29, 8, 40, 41, 42, 43, 44, 13, 45, 46, 3, 47, 48, 49, 1, 50, 1, 51, 24, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70, 44, 71, 72, 73, 74, 75, 3, 76, 77, 78, 3, 79, 80, 78, 11, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 6, 92, 27, 93, 94, 95, 96, 2, 81, 94, 5, 81, 97, 98, 87, 99, 5, 100, 101, 102, 103, 104, 2, 94, 105, 2, 96, 106, 6, 100, 101, 107, 102, 103, 108, 7, 109, 110, 100, 101, 102, 103, 111, 7, 110, 107, 100, 101, 102, 103, 104, 7, 100, 101, 112, 107, 110, 102, 103, 4, 100, 101, 102, 103, 8, 100, 101, 109, 107, 102, 103, 104, 111, 6, 113, 114, 115, 116, 117, 118, 2, 102, 103, 4, 119, 120, 121, 122, 15, 81, 123, 124, 125, 126, 127, 128, 57, 129, 96, 130, 131, 132, 69, 133, 23, 125, 134, 135, 126, 28, 136, 137, 105, 138, 139, 76, 77, 80, 79, 140, 141, 32, 142, 143, 144, 145, 146, 147, 11, 148, 149, 150, 151, 96, 152, 153, 154, 155, 156, 157, 7, 5, 163, 76, 77, 161, 159, 160, 7, 161, 76, 77, 78, 164, 165, 88, 4, 79, 166, 80, 78, 4, 159, 162, 160, 161, 6, 171, 172, 173, 174, 136, 175, 5, 171, 172, 173, 174, 175, 6, 171, 172, 173, 174, 87, 175, 14, 181, 182, 109, 136, 126, 180, 183, 161, 184, 185, 160, 186, 187, 188, 6, 93, 189, 190, 191, 96, 24, 10, 87, 123, 192, 57, 129, 193, 81, 194, 195, 196, 3, 197, 198, 199, 9, 197, 200, 40, 172, 201, 202, 203, 109, 204, 3, 197, 198, 200, 5, 164, 205, 57, 206, 68, 12, 207, 208, 209, 193, 187, 210, 211, 181, 212, 213, 214, 32, 7, 50, 215, 216, 217, 218, 219, 220, 2, 223, 81, 4, 109, 87, 223, 257, 3, 170, 180, 169, 3, 92, 222, 193, 4, 76, 77, 80, 79, 31, 204, 274, 79, 275, 276, 277, 278, 279, 280, 281, 282, 187, 283, 147, 284, 219, 285, 144, 122, 286, 287, 288, 289, 290, 291, 32, 292, 293, 294, 145, 146, 3, 274, 299, 24, 8, 296, 81, 94, 67, 297, 189, 190, 96, 4, 109, 110, 103, 102, 7, 296, 81, 94, 318, 315, 319, 287, 7, 296, 81, 94, 67, 297, 189, 190, 9, 109, 110, 320, 321, 100, 101, 102, 103, 104, 6, 311, 312, 317, 313, 281, 92, 3, 314, 316, 315, 2, 309, 310, 2, 163, 325, 1, 328, 1, 222, 19, 329, 215, 161, 244, 339, 80, 79, 343, 162, 345, 346, 160, 350, 186, 354, 357, 359, 361, 362, 1, 327, 3, 327, 328, 24, 5, 468, 161, 244, 469, 348, 5, 470, 471, 472, 473, 474, 7, 331, 478, 479, 334, 480, 45, 332, 5, 331, 478, 479, 45, 332, 6, 331, 478, 479, 334, 45, 332, 7, 331, 478, 369, 479, 334, 45, 332, 21, 646, 647, 648, 649, 171, 13, 650, 651, 652, 218, 31, 653, 654, 655, 656, 44, 657, 658, 659, 30, 23, 12, 123, 296, 327, 661, 87, 314, 662, 663, 664, 94, 665, 104, 4, 281, 662, 663, 123, 5, 331, 478, 671, 672, 673, 21, 123, 296, 674, 662, 663, 664, 94, 661, 327, 87, 314, 81, 675, 666, 317, 665, 223, 104, 281, 319, 667, 2, 662, 663, 4, 123, 662, 663, 314, 3, 296, 327, 314, 6, 123, 296, 327, 662, 663, 314, 3, 123, 296, 327, 1, 673, 4, 663, 327, 314, 104, 3, 663, 327, 314, 7, 661, 123, 674, 662, 663, 314, 223, 3, 662, 663, 104, 4, 662, 663, 123, 104, 6, 123, 661, 674, 662, 663, 81, 8, 123, 661, 674, 664, 94, 662, 663, 81, 9, 123, 661, 674, 664, 94, 662, 663, 81, 314, 1, 686, 6, 123, 661, 674, 662, 663, 665, 6, 123, 664, 94, 665, 662, 663, 8, 123, 661, 664, 94, 665, 662, 663, 223, 7, 123, 664, 94, 665, 662, 663, 223, 6, 123, 81, 675, 662, 663, 314, 5, 123, 661, 81, 662, 663, 2, 664, 123, 4, 662, 663, 664, 94, 5, 662, 663, 664, 94, 314, 3, 223, 104, 662, 6, 123, 661, 81, 223, 662, 663, 8, 123, 674, 664, 94, 81, 223, 662, 663, 3, 223, 662, 663, 5, 223, 662, 663, 104, 661, 5, 662, 663, 223, 661, 327, 6, 662, 663, 223, 661, 327, 123, 1, 695, 6, 123, 661, 674, 662, 663, 314, 3, 123, 319, 104, 5, 123, 664, 94, 319, 104, 3, 123, 662, 663, 2, 123, 661, 4, 123, 662, 663, 319, 7, 123, 662, 663, 664, 94, 319, 104, 5, 123, 662, 663, 664, 94, 6, 123, 662, 663, 664, 94, 319, 9, 123, 661, 662, 663, 664, 94, 314, 319, 667, 1, 81, 6, 123, 81, 675, 319, 667, 661, 2, 81, 675, 5, 81, 675, 123, 662, 663, 1, 675, 5, 123, 81, 675, 319, 667, 7, 281, 123, 662, 663, 664, 94, 667, 1, 317, 3, 317, 94, 327, 2, 317, 666, 3, 317, 666, 664, 1, 666, 5, 281, 123, 662, 663, 666, 2, 327, 664, 2, 664, 94, 3, 664, 94, 666, 2, 666, 664, 4, 123, 661, 662, 663, 2, 123, 319, 3, 123, 319, 667, 4, 123, 675, 662, 663, 5, 123, 661, 675, 662, 663, 7, 281, 123, 675, 81, 662, 663, 314, 8, 281, 123, 675, 81, 662, 663, 314, 223, 5, 123, 87, 662, 663, 661, 4, 662, 663, 81, 667, 4, 662, 663, 81, 123, 7, 123, 94, 662, 663, 665, 664, 667, 6, 123, 664, 94, 662, 663, 665, 6, 123, 81, 662, 663, 94, 665, 4, 123, 664, 94, 665, 5, 662, 663, 87, 81, 104, 4, 662, 663, 87, 81, 5, 663, 662, 87, 81, 104, 4, 663, 662, 87, 81, 7, 123, 664, 94, 662, 663, 665, 327, 7, 123, 81, 319, 664, 94, 662, 663, 9, 123, 81, 319, 664, 94, 662, 663, 661, 104, 5, 662, 663, 661, 314, 223, 4, 123, 664, 94, 81, 3, 661, 314, 223, 4, 662, 663, 87, 104, 3, 662, 663, 87, 8, 123, 664, 94, 662, 663, 327, 314, 104, 7, 123, 664, 94, 662, 663, 327, 314, 2, 663, 662, 5, 123, 661, 663, 662, 104, 4, 123, 661, 663, 662, 4, 123, 81, 664, 94, 6, 123, 81, 664, 94, 662, 87, 7, 123, 81, 664, 94, 663, 87, 104, 6, 123, 81, 296, 327, 664, 94, 8, 296, 663, 662, 327, 123, 664, 94, 104, 6, 296, 663, 662, 123, 664, 94, 7, 296, 663, 662, 327, 123, 664, 94, 4, 123, 94, 662, 663, 9, 123, 319, 664, 94, 662, 663, 327, 314, 104, 9, 123, 87, 81, 296, 662, 663, 664, 94, 665, 6, 123, 662, 663, 664, 94, 665, 2, 87, 314, 4, 662, 663, 327, 314, 6, 81, 661, 662, 663, 314, 123, 3, 317, 664, 94, 5, 317, 664, 94, 662, 663, 5, 317, 81, 662, 663, 667, 4, 317, 81, 662, 663, 5, 317, 81, 663, 662, 664, 6, 123, 94, 661, 662, 663, 104, 7, 296, 327, 123, 662, 663, 664, 94, 6, 296, 123, 662, 663, 664, 94, 7, 81, 661, 123, 664, 94, 662, 663, 7, 281, 123, 675, 674, 662, 663, 667, 6, 281, 666, 123, 662, 663, 667, 6, 123, 664, 94, 662, 663, 87, 6, 123, 94, 664, 663, 662, 87, 5, 123, 661, 662, 663, 665, 3, 664, 94, 81, 8, 123, 666, 81, 661, 662, 663, 664, 94, 3, 81, 664, 94, 4, 81, 664, 94, 665, 5, 81, 666, 664, 94, 667, 7, 123, 661, 666, 81, 662, 663, 665, 7, 81, 662, 663, 661, 664, 94, 314, 2, 123, 81, 5, 123, 81, 87, 664, 94, 7, 123, 81, 664, 94, 662, 663, 667, 9, 123, 81, 664, 94, 327, 662, 663, 104, 667, 7, 123, 81, 664, 94, 327, 662, 663, 2, 317, 81, 7, 317, 81, 661, 664, 94, 662, 663, 8, 317, 81, 661, 123, 664, 94, 662, 663, 9, 317, 81, 123, 319, 664, 94, 662, 663, 667, 10, 317, 81, 123, 319, 661, 664, 94, 662, 663, 104, 1, 661, 5, 123, 319, 667, 666, 317, 9, 123, 666, 317, 319, 667, 662, 663, 664, 94, 5, 123, 666, 317, 662, 663, 2, 666, 317, 7, 123, 664, 94, 662, 663, 319, 104, 5, 123, 664, 94, 662, 663, 6, 123, 661, 664, 94, 662, 663, 8, 123, 664, 94, 665, 662, 663, 223, 327, 7, 123, 664, 94, 81, 661, 662, 663, 8, 123, 664, 94, 81, 663, 662, 104, 314, 7, 123, 664, 94, 81, 663, 662, 314, 5, 123, 662, 663, 319, 104, 4, 123, 662, 663, 104, 5, 661, 662, 663, 104, 223, 6, 661, 123, 662, 663, 104, 223, 6, 661, 662, 663, 104, 223, 314, 7, 317, 81, 661, 94, 664, 663, 662, 8, 317, 81, 675, 94, 664, 662, 663, 104, 10, 317, 81, 675, 123, 94, 664, 662, 663, 104, 319, 9, 317, 81, 675, 123, 94, 664, 662, 663, 104, 5, 123, 661, 314, 662, 663, 6, 123, 661, 314, 662, 663, 223, 5, 123, 661, 663, 87, 104, 4, 123, 661, 663, 87, 7, 123, 661, 663, 87, 104, 223, 314, 3, 662, 663, 296, 4, 662, 663, 327, 123, 3, 662, 663, 123, 8, 296, 327, 87, 123, 662, 663, 664, 94, 3, 81, 123, 281, 6, 675, 661, 662, 663, 314, 317, 7, 675, 661, 123, 662, 663, 314, 317, 8, 675, 661, 123, 662, 663, 664, 94, 317, 7, 675, 661, 662, 663, 664, 94, 317, 6, 675, 661, 123, 662, 663, 317, 5, 675, 661, 662, 663, 317, 6, 123, 661, 81, 317, 662, 663, 5, 675, 123, 281, 667, 314, 8, 123, 661, 81, 675, 662, 663, 664, 94, 5, 81, 664, 94, 662, 663, 9, 123, 661, 81, 675, 662, 663, 664, 94, 665, 5, 769, 770, 771, 772, 773, 13, 775, 37, 776, 777, 482, 778, 186, 779, 780, 781, 180, 782, 783, 3, 784, 785, 202, 2, 223, 104, 21, 786, 787, 784, 315, 43, 222, 132, 695, 788, 316, 789, 215, 790, 791, 259, 792, 793, 794, 795, 700, 796, 2, 790, 791, 3, 94, 802, 804, 4, 94, 802, 804, 328, 4, 482, 578, 218, 780, 2, 810, 675, 16, 821, 822, 823, 824, 825, 826, 827, 828, 829, 830, 831, 832, 833, 834, 835, 836, 20, 837, 838, 839, 277, 92, 840, 841, 820, 187, 842, 843, 68, 844, 27, 845, 846, 847, 848, 687, 849, 12, 852, 94, 802, 804, 328, 853, 854, 855, 856, 257, 787, 857, 4, 296, 81, 852, 661, 3, 807, 805, 105, 1, 105, 3, 105, 805, 702, 2, 105, 702, 2, 105, 805, 9, 271, 92, 314, 163, 806, 87, 171, 105, 702, 10, 271, 92, 314, 163, 806, 87, 171, 105, 807, 805, 9, 271, 92, 314, 163, 806, 281, 87, 171, 105, 5, 809, 257, 164, 38, 171, 8, 340, 396, 368, 498, 499, 500, 501, 502, 9, 904, 787, 905, 180, 468, 130, 804, 702, 67, 3, 946, 296, 81, 7, 336, 365, 371, 483, 484, 397, 485, 8, 886, 938, 164, 949, 67, 950, 287, 951, 3, 96, 877, 888, 3, 96, 877, 887, 3, 96, 877, 884, 2, 96, 877, 3, 96, 877, 889, 3, 96, 877, 881, 3, 96, 877, 880, 3, 96, 877, 878, 2, 96, 882, 3, 96, 877, 858, 3, 96, 877, 879, 4, 96, 877, 884, 879, 4, 96, 877, 887, 858, 4, 96, 877, 879, 858, 4, 96, 877, 889, 885, 3, 96, 877, 213, 28, 337, 386, 387, 379, 388, 389, 377, 378, 390, 391, 370, 371, 372, 366, 373, 374, 375, 380, 376, 392, 381, 393, 382, 383, 394, 395, 384, 385, 24, 344, 554, 555, 556, 557, 558, 559, 560, 561, 562, 563, 564, 565, 566, 567, 568, 569, 570, 571, 572, 573, 574, 575, 576, 2, 29, 938, 4, 29, 938, 940, 941, 4, 29, 938, 933, 877, 4, 29, 938, 937, 877, 3, 29, 938, 936, 3, 29, 938, 931, 3, 29, 938, 279, 5, 29, 938, 939, 877, 927, 4, 29, 938, 932, 877, 4, 29, 938, 934, 877, 3, 29, 938, 925, 3, 29, 938, 930, 3, 29, 938, 942, 4, 29, 938, 933, 926, 5, 29, 938, 929, 941, 940, 3, 29, 938, 928, 18, 351, 579, 580, 407, 581, 582, 583, 406, 584, 585, 586, 587, 489, 588, 589, 590, 591, 592, 2, 911, 914, 3, 911, 914, 909, 3, 911, 912, 909, 3, 36, 911, 912, 2, 36, 908, 4, 907, 913, 911, 912, 4, 909, 910, 914, 911, 2, 877, 916, 1, 907, 4, 36, 909, 911, 912, 2, 36, 38, 2, 36, 913, 2, 877, 915, 14, 358, 622, 410, 623, 624, 409, 625, 626, 627, 628, 629, 630, 631, 632, 14, 355, 610, 484, 611, 408, 612, 613, 614, 615, 616, 617, 618, 619, 591, 6, 411, 602, 604, 605, 575, 340, 10, 274, 801, 952, 953, 954, 282, 645, 955, 956, 957, 1, 163, 2, 786, 796, 2, 105, 900, 2, 109, 110, 4, 163, 261, 958, 308, 3, 163, 261, 308, 2, 43, 816, 2, 959, 960, 2, 161, 357, 8, 215, 214, 307, 180, 322, 323, 324, 40, 5, 163, 854, 325, 912, 971, 1, 43, 9, 675, 976, 222, 977, 978, 979, 980, 981, 788, 2, 87, 947, 2, 805, 983, 4, 171, 947, 948, 257, 2, 852, 222, 4, 852, 296, 81, 87, 4, 331, 478, 479, 45, 2, 40, 329, 5, 50, 92, 288, 49, 105, 2, 43, 281, 8, 268, 47, 1013, 1014, 325, 811, 1015, 1016, 8, 968, 271, 163, 970, 802, 315, 967, 325, 2, 271, 204, 13, 50, 40, 181, 964, 214, 307, 180, 322, 323, 324, 965, 969, 966, 4, 1015, 325, 1016, 912, 2, 50, 1039, 6, 51, 1039, 1040, 658, 291, 1041 };
JS_OUT static uint8_t C[2297];
JS_OUT static V G[250];
#define PT_402 G[0]
#define cl_403 G[1]
#define smooth_404 G[2]
#define draw_405 G[3]
#define HOUSE_451 G[4]
#define DARK_452 G[5]
#define LIGHT_453 G[6]
#define HALF_454 G[7]
#define PT_455 G[8]
#define cl_457 G[9]
#define mix_458 G[10]
#define ease_459 G[11]
#define px_460 G[12]
#define py_461 G[13]
#define DIGITS_462 G[14]
#define digit_463 G[15]
#define number_464 G[16]
#define disc_465 G[17]
#define bar_466 G[18]
#define ring_467 G[19]
#define part_468 G[20]
#define ball_471 G[21]
#define seconds_472 G[22]
#define COLORS_782 G[23]
#define GLOVES_783 G[24]
#define STYLE_784 G[25]
#define COLOR_785 G[26]
#define TRIM_786 G[27]
#define PARTS_787 G[28]
#define ATTR_788 G[29]
#define ENDS_789 G[30]
#define part_790 G[31]
#define of_791 G[32]
#define sliders_792 G[33]
#define palette_793 G[34]
#define col_794 G[35]
#define set_795 G[36]
#define MAN_796 G[37]
#define WOMAN_797 G[38]
#define copy_798 G[39]
#define change_799 G[40]
#define dice_800 G[41]
#define random_801 G[42]
#define ABC_802 G[43]
#define list_803 G[44]
#define fields_804 G[45]
#define isSlider_805 G[46]
#define code_806 G[47]
#define read_807 G[48]
#define hand_808 G[49]
#define STAND_913 G[50]
#define q_914 G[51]
#define M_915 G[52]
#define flip_916 G[53]
#define move_917 G[54]
#define both_918 G[55]
#define GUARD_919 G[56]
#define UP_920 G[57]
#define FISTS_921 G[58]
#define LIE_922 G[59]
#define DOWN_923 G[60]
#define LAND_924 G[61]
#define TUCK_925 G[62]
#define WHEEL_926 G[63]
#define HAND_927 G[64]
#define TOE_928 G[65]
#define HORSE_929 G[66]
#define FRONT_930 G[67]
#define RB_931 G[68]
#define G1_932 G[69]
#define CRAB_933 G[70]
#define HEADS_934 G[71]
#define W2_935 G[72]
#define GTR_936 G[73]
#define FLAT_937 G[74]
#define BACK_938 G[75]
#define made_939 G[76]
#define dance_940 G[77]
#define UPS_941 G[78]
#define cl_1056 G[79]
#define mix_1057 G[80]
#define soft_1058 G[81]
#define add_1059 G[82]
#define sub_1060 G[83]
#define dot_1061 G[84]
#define len_1062 G[85]
#define unit_1063 G[86]
#define cross_1064 G[87]
#define mid_1065 G[88]
#define HIP_1066 G[89]
#define CHEST_1067 G[90]
#define HEAD_1068 G[91]
#define SL_1069 G[92]
#define SR_1070 G[93]
#define EL_1071 G[94]
#define ER_1072 G[95]
#define HL_1073 G[96]
#define HR_1074 G[97]
#define PL_1075 G[98]
#define PR_1076 G[99]
#define KL_1077 G[100]
#define KR_1078 G[101]
#define FL_1079 G[102]
#define FR_1080 G[103]
#define NOSE_1081 G[104]
#define sizes_1082 G[105]
#define total_1083 G[106]
#define bend_1084 G[107]
#define place_1085 G[108]
#define rest_1086 G[109]
#define heart_1087 G[110]
#define between_1088 G[111]
#define at_1089 G[112]
#define BONES_1090 G[113]
#define APART_1091 G[114]
#define FIRM_1092 G[115]
#define make_1093 G[116]
#define pull_1094 G[117]
#define tick_1095 G[118]
#define frames_1096 G[119]
#define out_1097 G[120]
#define settle_1098 G[121]
#define put_1099 G[122]
#define copy_1100 G[123]
#define ROOT_1101 G[124]
#define WAY_1102 G[125]
#define IDEAL_1103 G[126]
#define WAS_1104 G[127]
#define SPOT_1105 G[128]
#define speeds_1106 G[129]
#define balloon_1107 G[130]
#define string_1108 G[131]
#define skirt_1109 G[132]
#define hangs_1110 G[133]
#define twin_1111 G[134]
#define still_1112 G[135]
#define P_1640 G[136]
#define Y_1641 G[137]
#define I_1642 G[138]
#define add_1643 G[139]
#define sub_1644 G[140]
#define dot_1645 G[141]
#define unit_1646 G[142]
#define len_1647 G[143]
#define mid_1648 G[144]
#define mix_1649 G[145]
#define cl_1650 G[146]
#define HOUSE_1653 G[147]
#define DARK_1654 G[148]
#define LIGHT_1655 G[149]
#define PALE_1656 G[150]
#define rgb_1657 G[151]
#define tint_1658 G[152]
#define lum_1659 G[153]
#define down_1660 G[154]
#define other_1661 G[155]
#define trim_1662 G[156]
#define TALL_1663 G[157]
#define g_1664 G[158]
#define S_1665 G[159]
#define ox_1666 G[160]
#define oy_1667 G[161]
#define at_1668 G[162]
#define line_1669 G[163]
#define area_1670 G[164]
#define ball_1671 G[165]
#define oval_1672 G[166]
#define bez_1673 G[167]
#define curve_1674 G[168]
#define some_1675 G[169]
#define headOf_1676 G[170]
#define on_1677 G[171]
#define cap_1678 G[172]
#define rings_1679 G[173]
#define smooth_1680 G[174]
#define mid2_1681 G[175]
#define step_1682 G[176]
#define SIDE_1683 G[177]
#define edge_1684 G[178]
#define LINE_1685 G[179]
#define HAIR_1686 G[180]
#define HATS_1687 G[181]
#define long_1688 G[182]
#define big_1689 G[183]
#define hangs_1690 G[184]
#define strand_1691 G[185]
#define tufts_1692 G[186]
#define BASE_1693 G[187]
#define TIPS_1694 G[188]
#define FRONT_1695 G[189]
#define DROP_1696 G[190]
#define hairTop_1697 G[191]
#define locks_1698 G[192]
#define seg_1699 G[193]
#define star_1700 G[194]
#define heart_1701 G[195]
#define eye_1702 G[196]
#define brow_1703 G[197]
#define nose_1704 G[198]
#define mouth_1705 G[199]
#define beard_1706 G[200]
#define ear_1707 G[201]
#define glasses_1708 G[202]
#define marks_1709 G[203]
#define face_1710 G[204]
#define phones_1711 G[205]
#define HOME_1712 G[206]
#define hat_1713 G[207]
#define torsoOf_1714 G[208]
#define under_1715 G[209]
#define hull_1716 G[210]
#define trunk_1717 G[211]
#define RAINBOW_1718 G[212]
#define SHIRT_1719 G[213]
#define SHOE_1720 G[214]
#define PANTS_1721 G[215]
#define leg_1722 G[216]
#define shoe_1723 G[217]
#define GRIP_1724 G[218]
#define hands_1725 G[219]
#define arm_1726 G[220]
#define body_1727 G[221]
#define hem_1728 G[222]
#define q0_1729 G[223]
#define cape_1730 G[224]
#define tie_1731 G[225]
#define hold_1732 G[226]
#define draw_1733 G[227]
#define camera_1734 G[228]
#define P_3362 G[229]
#define Y_3363 G[230]
#define V_3364 G[231]
#define M_3365 G[232]
#define mix_3367 G[233]
#define any_3368 G[234]
#define idle_3369 G[235]
#define rest_3370 G[236]
#define again_3371 G[237]
#define start_3372 G[238]
#define alive_3373 G[239]
#define BOXES_3374 G[240]
#define NOTHING_3375 G[241]
#define less_3376 G[242]
#define LINES_3378 G[243]
#define PAGE_3379 G[244]
#define jonemo_3380 G[245]
#define other_3381 G[246]
#define HOUR_NEAR_3384 G[247]
#define VIEW_3386 G[248]
#define soft_3388 G[249]
static float TAU_456;
static float EDGE_469;
static float BALL_470;
static float PI_1052;
static float TAU_1053;
static int G_1054;
static float DT_1055;
static float PI_1651;
static float TAU_1652;
static int R_3366;
static int E_3377;
static int FACE_S_3382;
static float OPENS_S_3383;
static float HEAD_3385;
static float TRIP_S_3387;
static V part1(void);
static V part2(void);
static V part4(void);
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
static V part46(void);
static V part47(void);
static V part48(void);
static V part49(void);
static V part50(void);
static void s2(void);
static V b9(V *E, float dt_56, V can_57);
static V w9(V *E, int n, const V *A);
static V b23(V *E, V h_72, float k_73, V worn_74);
static V w23(V *E, int n, const V *A);
static V b29(V *E, V p_107, float j_108);
static V w29(V *E, int n, const V *A);
static V b28(V *E, float q_99, V i_100);
static V w28(V *E, int n, const V *A);
static V b27(V *E, V x_88, V at_89, float e_90, float u_91, V shut_92, V lidY_93, V grow_94);
static V w27(V *E, int n, const V *A);
static V b31(V *E, float d_121, V back_122);
static V w31(V *E, int n, const V *A);
static V b30(V g_112, V x_113, float y_114, float w_115, V s_116, V o_117, V line_118, V ink_119);
static V w30(V *E, int n, const V *A);
static V b33(V *E, V q_142, V i_143);
static V w33(V *E, int n, const V *A);
static V b34(V *E, V q_144);
static V w34(V *E, int n, const V *A);
static V b32(V *E, V x_125, V cx_126, V cy_127, float e_128, V p_129, V ink_130, V back_131, V w_132);
static V w32(V *E, int n, const V *A);
static V b36(V *E, V ex_161, float u_162, float v_163);
static V w36(V *E, int n, const V *A);
static V b37(V *E, float w_164, V path_165);
static V w37(V *E, int n, const V *A);
static V b38(V *E, float q_173);
static V w38(V *E, int n, const V *A);
static V b39(V *E, float w_176);
static V w39(V *E, int n, const V *A);
static V b40(V *E, V a_183, V b_184);
static V w40(V *E, int n, const V *A);
static V b41(V *E);
static V w41(V *E, int n, const V *A);
static V b35(V *E, V x_145, V cx_146, V cy_147, V e_148, V p_149, V h_150, V ink_151, V dark_152, V back_153);
static V w35(V *E, int n, const V *A);
static V b44(V *E, V x_194, V text_195, float room_196, V font_197, V k_198, V q_199, float h_200);
static V w44(V *E, int n, const V *A);
static V b46(V *E);
static V w46(V *E, int n, const V *A);
static bool b45(V *E, V x_205, float cx_206, V y_207, V h_208, V k_209, V open_210, V from_211, V p_212, V q_213, V text_214, V room_215, V font_216, V ink_217, V dark_218, V back_219);
static V w45(V *E, int n, const V *A);
static V b48(V *E, V l_250);
static V w48(V *E, int n, const V *A);
static V b47(V *E, V x_230, V cx_231, float y_232, float k_233, float a_234, V part_235, V p_236, V q_237, V text_238, V font_239, V ink_240, V dark_241, V back_242);
static V w47(V *E, int n, const V *A);
static V b51(V *E, V p_375, V hair_273);
static V w51(V *E, int n, const V *A);
static V b52(V p_380);
static V w52(V *E, int n, const V *A);
static V b53(V *E, V q_280);
static V w53(V *E, int n, const V *A);
static V b54(V *E, V r_281, V i_282);
static V w54(V *E, int n, const V *A);
static V b50(V *E, V x_252, V cx_253, V y_254, float c_255, V on_256, V ink_257, V dark_258, V back_259, V ey_260, float e_261, V h_262, V raise_263, float grow_264);
static V w50(V *E, int n, const V *A);
static float b57(V *E, V x_295, V cx_296, V cy_297, float h_298, V ink_299, V dark_300);
static V w57(V *E, int n, const V *A);
static float b5(float a_48, float b_49, float t_50);
static V w5(V *E, int n, const V *A);
static float b6(V v_51, float a_52, float b_53);
static V w6(V *E, int n, const V *A);
static V b7(V *E, V n_54);
static V w7(V *E, int n, const V *A);
static V b8(V q_55);
static V w8(V *E, int n, const V *A);
static bool b10(V *E);
static V w10(V *E, int n, const V *A);
static bool b11(V *E);
static V w11(V *E, int n, const V *A);
static V b12(V *E);
static V w12(V *E, int n, const V *A);
static V b14(V *E, V q_60);
static V w14(V *E, int n, const V *A);
static V b13(V *E);
static V w13(V *E, int n, const V *A);
static V b15(V *E, V h_61, V on_62);
static V w15(V *E, int n, const V *A);
static V b16(V *E, V h_63, V on_64);
static V w16(V *E, int n, const V *A);
static V b17(V *E, V h_65);
static V w17(V *E, int n, const V *A);
static V b18(V *E, V h_66, V on_67);
static V w18(V *E, int n, const V *A);
static V b20(V *E, V q_69);
static V w20(V *E, int n, const V *A);
static float b19(V *E, V on_68);
static V w19(V *E, int n, const V *A);
static V b21(V *E, V h_70);
static V w21(V *E, int n, const V *A);
static V b22(V *E, V h_71);
static V w22(V *E, int n, const V *A);
static float b24(V c_79);
static V w24(V *E, int n, const V *A);
static float b26(V *E, V m_87);
static V w26(V *E, int n, const V *A);
static V b25(V p_81, float n_82);
static V w25(V *E, int n, const V *A);
static V b42(V *E, V q_191);
static V w42(V *E, int n, const V *A);
static float b43(V *E, float e_192, float k_193);
static V w43(V *E, int n, const V *A);
static float b49(V *E, float k_251);
static V w49(V *E, int n, const V *A);
static V b55(V *E, V h_283, V p_284);
static V w55(V *E, int n, const V *A);
static V b56(V *E, V x_285, V cx_286, V ey_287, V e_288, V on_289, V ink_290, V dark_291, V back_292, V h_293, V p_294);
static V w56(V *E, int n, const V *A);
static float b58(V *E, float h_302);
static V w58(V *E, int n, const V *A);
static V b4(V api_1);
static V w4(V *E, int n, const V *A);
static void s59(void);
static float b62(V v_406);
static V w62(V *E, int n, const V *A);
static V b66(V *E, V p_438);
static V w66(V *E, int n, const V *A);
static V b64(V *E, V i_410);
static V w64(V *E, int n, const V *A);
static V b63(V x_407, V P_408);
static V w63(V *E, int n, const V *A);
static V b68(V *E, V k_430);
static V w68(V *E, int n, const V *A);
static V b67(V *E, V o_428, V i_429);
static V w67(V *E, int n, const V *A);
static V b69(V *E, V k_433);
static V w69(V *E, int n, const V *A);
static V b65(V x_416, V H_417, V ink_418, V back_419);
static V w65(V *E, int n, const V *A);
static V b70(V x_434, V H_435, V ink_436, V back_437);
static V w70(V *E, int n, const V *A);
static void s71(void);
static V b80(V *E, V q_494, V i_495);
static V w80(V *E, int n, const V *A);
static V b79(V g_483, V n_484, V x_485, V y_486, float h_487, float pen_488, V ink_489, V r_490, V sx_491, V rim_492);
static V w79(V *E, int n, const V *A);
static V b81(V g_496, float v_497, V two_498, float x_499, V y_500, float h_501, V pen_502, V gap_503, V ink_504);
static V w81(V *E, int n, const V *A);
static V b82(V g_507, V x_508, V y_509, V r_510, V c_511);
static V w82(V *E, int n, const V *A);
static float b77(V a_479, float r_480);
static V w77(V *E, int n, const V *A);
static float b78(V a_481, float r_482);
static V w78(V *E, int n, const V *A);
static V b87(V g_548, V a_549, V r_550);
static V w87(V *E, int n, const V *A);
static float b74(V v_473);
static V w74(V *E, int n, const V *A);
static float b76(V v_477);
static V w76(V *E, int n, const V *A);
static float b75(float a_474, float b_475, float k_476);
static V w75(V *E, int n, const V *A);
static V b85(V g_524, float a_525, V f_526);
static V w85(V *E, int n, const V *A);
static V b84(V g_518, V x_519, V y_520, V r_521, V w_522, V c_523);
static V w84(V *E, int n, const V *A);
static V b89(V *E);
static V w89(V *E, int n, const V *A);
static V b83(V g_512, V a_513, V r0_514, V r1_515, V pen_516, V c_517);
static V w83(V *E, int n, const V *A);
static V b88(V g_551, V how_552, V glide_553, float s_554, V from_555);
static V w88(V *E, int n, const V *A);
static V b86(V g_528, V t_529, float x_530, V y_531, float e_532, V ink_533);
static V w86(V *E, int n, const V *A);
static V b97(V *E, V w_604);
static V w97(V *E, int n, const V *A);
static V b96(V *E, V g_593, V a_594, float tip_595, V U_596, V full_597);
static V w96(V *E, int n, const V *A);
static V b98(V *E, V g_607, V s_608);
static V w98(V *E, int n, const V *A);
static V b99(V *E, V g_613, V s_614);
static V w99(V *E, int n, const V *A);
static V b101(V *E);
static V w101(V *E, int n, const V *A);
static V b100(V *E, V g_617, V s_618);
static V w100(V *E, int n, const V *A);
static V b103(V *E, V v_631, V i_632);
static V w103(V *E, int n, const V *A);
static V b102(V *E, V g_625, V s_626);
static V w102(V *E, int n, const V *A);
static V b104(V *E, float i_633, V target_634);
static V w104(V *E, int n, const V *A);
static V b106(V *E, V v_662, V i_663);
static V w106(V *E, int n, const V *A);
static V b108(V *E, V i_676);
static V w108(V *E, int n, const V *A);
static V b109(V *E, V i_677, V j_678, V k_679);
static V w109(V *E, int n, const V *A);
static V b107(V *E, V e_666);
static V w107(V *E, int n, const V *A);
static V b105(V *E, V g_649, V s_650);
static V w105(V *E, int n, const V *A);
static V b91(V g_585, V H_586, V ink_587, V back_588);
static V w91(V *E, int n, const V *A);
static float b92(V *E, float q_589);
static V w92(V *E, int n, const V *A);
static V b93(V *E);
static V w93(V *E, int n, const V *A);
static V b94(V v_591);
static V w94(V *E, int n, const V *A);
static V b95(V *E);
static V w95(V *E, int n, const V *A);
static V b110(V *E, V dt_683);
static V w110(V *E, int n, const V *A);
static V b111(V *E, V g_687);
static V w111(V *E, int n, const V *A);
static V b90(V opt_562);
static V w90(V *E, int n, const V *A);
static V part52(void);
static V part53(void);
static V part54(void);
static V part55(void);
static V part56(void);
static V part57(void);
static void s112(void);
static V b126(V a_824);
static V w126(V *E, int n, const V *A);
static bool b116(V *E, V p_810);
static V w116(V *E, int n, const V *A);
static V b115(V id_809);
static V w115(V *E, int n, const V *A);
static V b117(V id_811, V name_812);
static V w117(V *E, int n, const V *A);
static bool b119(V a_814);
static V w119(V *E, int n, const V *A);
static V b118(V p_813);
static V w118(V *E, int n, const V *A);
static V b123(V a_823);
static V w123(V *E, int n, const V *A);
static V b122(V id_819, V style_820, V c_821, V more_822);
static V w122(V *E, int n, const V *A);
static V b121(V pal_817, V hex_818);
static V w121(V *E, int n, const V *A);
static V b124();
static V w124(V *E, int n, const V *A);
static V b125();
static V w125(V *E, int n, const V *A);
static V b127(V av_825, V id_826, V attr_827, V v_828);
static V w127(V *E, int n, const V *A);
static float b129(V *E);
static V w129(V *E, int n, const V *A);
V js_dice(V);
static V b128(float seed_834);
static V w128(V *E, int n, const V *A);
static float b131(V *E, float n_846);
static V w131(V *E, int n, const V *A);
static float b132(V *E, float w_847);
static V w132(V *E, int n, const V *A);
static V b133(V *E, V l_848);
static V w133(V *E, int n, const V *A);
static V b134(V *E, V id_851, V p_902);
static V w134(V *E, int n, const V *A);
static V b135(V *E, V id_853, float chance_854);
static V w135(V *E, int n, const V *A);
static V b130(V seed_837);
static V w130(V *E, int n, const V *A);
static V b138(V *E, V a_857);
static V w138(V *E, int n, const V *A);
static V b137(V p_856);
static V w137(V *E, int n, const V *A);
static V b136(V l_855);
static V w136(V *E, int n, const V *A);
static bool b148(V p_871);
static V w148(V *E, int n, const V *A);
static bool b144(V k_863);
static V w144(V *E, int n, const V *A);
static V b147(V text_867);
static V w147(V *E, int n, const V *A);
static V b120(V p_815, V attr_816);
static V w120(V *E, int n, const V *A);
static bool b139(V p_858);
static V w139(V *E, int n, const V *A);
static bool b140(V p_859);
static V w140(V *E, int n, const V *A);
static V b141(V p_860);
static V w141(V *E, int n, const V *A);
static V b142(V p_861);
static V w142(V *E, int n, const V *A);
static bool b143(V p_862);
static V w143(V *E, int n, const V *A);
static V b146(V *E, V p_910);
static V w146(V *E, int n, const V *A);
static V b145(V av_864);
static V w145(V *E, int n, const V *A);
static V b149(V av_877);
static V w149(V *E, int n, const V *A);
static V b150(V av_878, V id_879, V attr_880);
static V w150(V *E, int n, const V *A);
static V b151(V av_881, V id_882);
static V w151(V *E, int n, const V *A);
static V b152(V av_883, V id_884);
static V w152(V *E, int n, const V *A);
static V b153(V av_885, V id_886);
static V w153(V *E, int n, const V *A);
static V part58(void);
static void s154(void);
static float b165(V *E, float a_971, float b_972);
static V w165(V *E, int n, const V *A);
static V b166(V *E);
static V w166(V *E, int n, const V *A);
static V b168(V *E, V m_982);
static V w168(V *E, int n, const V *A);
static V b157(V p_994);
static V w157(V *E, int n, const V *A);
static V b167(V *E);
static V w167(V *E, int n, const V *A);
static V b169(V *E, V P_983, V dt_984);
static V w169(V *E, int n, const V *A);
static V b158(V P_943);
static V w158(V *E, int n, const V *A);
static V b170();
static V w170(V *E, int n, const V *A);
static V b164(V seed_960);
static V w164(V *E, int n, const V *A);
static V b160(V p_1021);
static V w160(V *E, int n, const V *A);
static V b159(V id_944, V name_945, V group_946, V keys_947, V more_948);
static V w159(V *E, int n, const V *A);
static V b162(V *E, V p_1026);
static V w162(V *E, int n, const V *A);
static V b161(V len_951, V keys_952, V on_953);
static V w161(V *E, int n, const V *A);
static V b163(V p_1039);
static V w163(V *E, int n, const V *A);
static bool b172(V *E, V m_993);
static V w172(V *E, int n, const V *A);
static V b171(V id_992);
static V w171(V *E, int n, const V *A);
static V part60(void);
static V part61(void);
static V part62(void);
static V part63(void);
static V part64(void);
static V part68(void);
static V part74(void);
static V part75(void);
static V part80(void);
static V part81(void);
static V part82(void);
static V part85(void);
static V part86(void);
static V part87(void);
static V part93(void);
static V part95(void);
static V part96(void);
static V part98(void);
static V part99(void);
static V part102(void);
static V part103(void);
static void s173(void);
static float b177(float a_1116, float b_1117, float k_1118);
static V w177(V *E, int n, const V *A);
static V b186(V av_1135);
static V w186(V *E, int n, const V *A);
static V b180(V a_1123, V b_1124);
static V w180(V *E, int n, const V *A);
static float b182(V a_1127);
static V w182(V *E, int n, const V *A);
static V b183(V a_1128, V or_1129);
static V w183(V *E, int n, const V *A);
static V b179(V a_1120, V b_1121, float k_1122);
static V w179(V *E, int n, const V *A);
static float b181(V a_1125, V b_1126);
static V w181(V *E, int n, const V *A);
static V b184(V a_1131, V b_1132);
static V w184(V *E, int n, const V *A);
static V b188(V a_1144, V t_1145, float l_1146, V pole_1147);
static V w188(V *E, int n, const V *A);
static float b176(float v_1113, float a_1114, float b_1115);
static V w176(V *E, int n, const V *A);
static V b190(V i_1197, V D_1198);
static V w190(V *E, int n, const V *A);
static V b189(V P_1151, V D_1152);
static V w189(V *E, int n, const V *A);
static float b193(V *E, V v_1205, V i_1206);
static V w193(V *E, int n, const V *A);
static V b192(V a_1200, V b_1201, V k_1202);
static V w192(V *E, int n, const V *A);
static float b178(float k_1119);
static V w178(V *E, int n, const V *A);
static float b191(V q_1199);
static V w191(V *E, int n, const V *A);
static V b194(V M_1207, float t_1208, V D_1209, V carry_1210);
static V w194(V *E, int n, const V *A);
static V b195(V D_1228);
static V w195(V *E, int n, const V *A);
static V b196(V D_1229);
static V w196(V *E, int n, const V *A);
static V b198(V *E, V a_1232);
static V w198(V *E, int n, const V *A);
static V b200(V v_1236);
static V w200(V *E, int n, const V *A);
static V b199(V *E, V M_1234, V then_1235);
static V w199(V *E, int n, const V *A);
static V b202(V *E, V s_1240, V i_1241);
static V w202(V *E, int n, const V *A);
static bool b203(V s_1244);
static V w203(V *E, int n, const V *A);
static V b216(V r_1307, V u_1308, V or_1309);
static V w216(V *E, int n, const V *A);
static V b215(V q_1302, V D_1303);
static V w215(V *E, int n, const V *A);
static V b219(V a_1316, V F_1317, float x_1318, float y_1319, float z_1320, float k_1321);
static V w219(V *E, int n, const V *A);
static V b217(V F_1310, V v_1311, float k_1312);
static V w217(V *E, int n, const V *A);
static V b220(V a_1327, V b_1328);
static V w220(V *E, int n, const V *A);
static V b221(V u_1330, V a_1331, V was_1332, V most_1333);
static V w221(V *E, int n, const V *A);
static V b222(V s_1335);
static V w222(V *E, int n, const V *A);
static V b224();
static V w224(V *E, int n, const V *A);
static V b223(V s_1347, V f_1348, V F_1349, V D_1350);
static V w223(V *E, int n, const V *A);
static V b225(V H_1408, V f_1409, V q_1410);
static V w225(V *E, int n, const V *A);
static V b226(V B_1435, V G0_1436);
static V w226(V *E, int n, const V *A);
static V b218(V B_1313);
static V w218(V *E, int n, const V *A);
static V b201(V *E);
static V w201(V *E, int n, const V *A);
static V b204(V *E, V p_1245);
static V w204(V *E, int n, const V *A);
static V b205(V *E, V p_1251);
static V w205(V *E, int n, const V *A);
static V b206(V *E);
static V w206(V *E, int n, const V *A);
static V b211(V *E, V v_1277, V i_1278);
static V w211(V *E, int n, const V *A);
static V b212(V v_1279);
static V w212(V *E, int n, const V *A);
static V b213();
static V w213(V *E, int n, const V *A);
static V b214(V a_1280);
static V w214(V *E, int n, const V *A);
static V b209(V a_1253, V b_1254, float l_1255, V both_1256);
static V w209(V *E, int n, const V *A);
static V b210(V B_1262);
static V w210(V *E, int n, const V *A);
static V b207(V *E, V dt_1252);
static V w207(V *E, int n, const V *A);
static V b208(V *E);
static V w208(V *E, int n, const V *A);
static V b197(V av_1230);
static V w197(V *E, int n, const V *A);
static V b228(V *E);
static V w228(V *E, int n, const V *A);
static V b229(V *E);
static V w229(V *E, int n, const V *A);
static V b227(V B_1445, V av_1446);
static V w227(V *E, int n, const V *A);
static V b231();
static V w231(V *E, int n, const V *A);
static V b230(V av_1452, V move_1453, float t_1454, V show_1455);
static V w230(V *E, int n, const V *A);
static V b185(V a_1133, V b_1134);
static V w185(V *E, int n, const V *A);
static V b187(V D_1143);
static V w187(V *E, int n, const V *A);
static void s232(void);
static V b244(V p_1755, V w_1756, V c_1757, V close_1758);
static V w244(V *E, int n, const V *A);
static V b245(V p_1760, V c_1761, V round_1762);
static V w245(V *E, int n, const V *A);
static V b246(V x_1764, V y_1765, V r_1766, V c_1767);
static V w246(V *E, int n, const V *A);
static V b247(V x_1768, V y_1769, V a_1770, V b_1771, V turn_1772, V c_1773);
static V w247(V *E, int n, const V *A);
static V b255(V *E, V v_1834);
static V w255(V *E, int n, const V *A);
static V b243(V p_1754);
static V w243(V *E, int n, const V *A);
static V b256(V *E, float x_1835, float y_1836);
static V w256(V *E, int n, const V *A);
static V b257(V *E, float x_1837, float y_1838, float z_1839);
static V w257(V *E, int n, const V *A);
static V b258(V *E, V x_1840, V y_1841, V z_1842);
static V w258(V *E, int n, const V *A);
static V b254(V B_1813);
static V w254(V *E, int n, const V *A);
static V b259(V H_1845, V x_1846, V y_1847, float size_1848, V fn_1849, V z_1850);
static V w259(V *E, int n, const V *A);
static V b261(V *E, V q_1880);
static V w261(V *E, int n, const V *A);
static V b262(V q_1882);
static V w262(V *E, int n, const V *A);
static float b263(V *E, float a_1884);
static V w263(V *E, int n, const V *A);
static V b264(V *E, V q_1885);
static V w264(V *E, int n, const V *A);
static V b260(V H_1856, V height_1857, float fat_1858, V c_1859, V under_1860);
static V w260(V *E, int n, const V *A);
static V b266(V *E, V p_2928);
static V w266(V *E, int n, const V *A);
static V b267(V __1898, V i_1899);
static V w267(V *E, int n, const V *A);
static V b268(V *E, V e_1900);
static V w268(V *E, int n, const V *A);
static V b265(V H_1890, V list_1891, V c_1892);
static V w265(V *E, int n, const V *A);
static V b278(float v_1936);
static V w278(V *E, int n, const V *A);
static V b279(float v_1937);
static V w279(V *E, int n, const V *A);
static V b281(V *E, V at_1951, V n_1952, float step_1953, float w_1954, V more_1955);
static V w281(V *E, int n, const V *A);
static V b282(V a_1956, V y_1957, float r_1958);
static V w282(V *E, int n, const V *A);
static V b280(V av_1938, V D_1939);
static V w280(V *E, int n, const V *A);
static float b284(V *E, V j_1997);
static V w284(V *E, int n, const V *A);
static V b236(V *E, V i_1736);
static V w236(V *E, int n, const V *A);
static V b235(V h_1735);
static V w235(V *E, int n, const V *A);
static V b238(V *E, V v_1742, V i_1743);
static V w238(V *E, int n, const V *A);
V js_tint(V, V, V);
static V b237(V a_1737, V b_1738, V k_1739);
static V w237(V *E, int n, const V *A);
V js_lum(V);
static float b239(V h_1744);
static V w239(V *E, int n, const V *A);
static V b240(V h_1748, V k_1749);
static V w240(V *E, int n, const V *A);
static V b283(V s_1982, V c_1983);
static V w283(V *E, int n, const V *A);
static float b286(V *E, V j_2017);
static V w286(V *E, int n, const V *A);
static float b287(V *E, V j_2021);
static V w287(V *E, int n, const V *A);
static V b285(V tips_2004, V base_2005, float bend_2006);
static V w285(V *E, int n, const V *A);
static V b289(V *E, V v_2034);
static V w289(V *E, int n, const V *A);
static V b290(V *E, V t_2089);
static V w290(V *E, int n, const V *A);
static V b291(V *E, V t_2090);
static V w291(V *E, int n, const V *A);
static V b292(V *E, V t_2093, V i_2094);
static V w292(V *E, int n, const V *A);
static V b293(V *E, V t_2096);
static V w293(V *E, int n, const V *A);
static V b294(V *E, V t_2097, V i_2098);
static V w294(V *E, int n, const V *A);
static V b295(V *E, V t_2099);
static V w295(V *E, int n, const V *A);
static V b296(V *E, V t_2103);
static V w296(V *E, int n, const V *A);
static V b270(V a_1920, V b_1921);
static V w270(V *E, int n, const V *A);
static V b269(V p_1907, float n_1908);
static V w269(V *E, int n, const V *A);
static V b288(V B_2022, V H_2023, V back_2024);
static V w288(V *E, int n, const V *A);
static V b299(V c_2110, V w_2111, V p_2968);
static V w299(V *E, int n, const V *A);
static V b301(float r_2119);
static V w301(V *E, int n, const V *A);
static V b241(V h_1750);
static V w241(V *E, int n, const V *A);
static V b300(float r_2114, float k_2115);
static V w300(V *E, int n, const V *A);
static V b302(V kind_2120, V m_2121, V c_2122, V skin_2123, float shut_2124, V look_2125);
static V w302(V *E, int n, const V *A);
static V b303(V kind_2140, V m_2141, V c_2142);
static V w303(V *E, int n, const V *A);
static V b304(V kind_2144, V c_2145, V dark_2146);
static V w304(V *E, int n, const V *A);
static V b306(V *E, V w_2154, float h_2155, V y_2156, V teeth_2157);
static V w306(V *E, int n, const V *A);
static V b305(V kind_2147, V c_2148, V ink_2149, float open_2150);
static V w305(V *E, int n, const V *A);
static V b271(float a_1922, V l_1923);
static V w271(V *E, int n, const V *A);
static V b309(V *E, V a_2169);
static V w309(V *E, int n, const V *A);
static V b308(V top_2167, V side_2168);
static V w308(V *E, int n, const V *A);
static V b310(V *E);
static V w310(V *E, int n, const V *A);
static V b311(V *E, V t_2173);
static V w311(V *E, int n, const V *A);
static V b312(V *E);
static V w312(V *E, int n, const V *A);
static V b313(V *E);
static V w313(V *E, int n, const V *A);
static V b314(V *E);
static V w314(V *E, int n, const V *A);
static V b315(V *E, V p_3004);
static V w315(V *E, int n, const V *A);
static V b316(V *E, V q_2182);
static V w316(V *E, int n, const V *A);
static V b307(V B_2160, V H_2161, V L_2162);
static V w307(V *E, int n, const V *A);
static V b317(V B_2183, V H_2184, float m_2185, V near_2186);
static V w317(V *E, int n, const V *A);
static V b319(V *E);
static V w319(V *E, int n, const V *A);
static V b320(V *E, V p_3005);
static V w320(V *E, int n, const V *A);
static bool b321(V q_2212);
static V w321(V *E, int n, const V *A);
static V b322(V *E, V q_2213);
static V w322(V *E, int n, const V *A);
static V b323(V *E);
static V w323(V *E, int n, const V *A);
static V b318(V B_2194, V H_2195);
static V w318(V *E, int n, const V *A);
static V b325(V *E);
static V w325(V *E, int n, const V *A);
static V b324(V B_2222, V H_2223, V skin_2224);
static V w324(V *E, int n, const V *A);
static V b327(V *E, V b_2239);
static V w327(V *E, int n, const V *A);
static V b328(V *E, V b_2240);
static V w328(V *E, int n, const V *A);
static V b330(V *E);
static V w330(V *E, int n, const V *A);
static V b329(V *E, V b_2241);
static V w329(V *E, int n, const V *A);
static V b332(V *E);
static V w332(V *E, int n, const V *A);
static V b331(V *E, V b_2243);
static V w331(V *E, int n, const V *A);
static V b334(V *E);
static V w334(V *E, int n, const V *A);
static V b333(V *E, V b_2247);
static V w333(V *E, int n, const V *A);
static V b336(V *E);
static V w336(V *E, int n, const V *A);
static V b335(V *E, V b_2253);
static V w335(V *E, int n, const V *A);
static V b326(V B_2233, V L_2234);
static V w326(V *E, int n, const V *A);
static V b338(V *E, float m_2266, float x_2267, float w_2268, float h_2269, float d_2270, V col_2271, float round_2272);
static V w338(V *E, int n, const V *A);
static V b339(V *E, V p_3045);
static V w339(V *E, int n, const V *A);
static V b340(V *E, V p_3046);
static V w340(V *E, int n, const V *A);
static V b341(V *E, V t_2303);
static V w341(V *E, int n, const V *A);
static V b342(V *E, V t_2305);
static V w342(V *E, int n, const V *A);
static V b337(V B_2255, V H_2256, V back_2257);
static V w337(V *E, int n, const V *A);
static V b242(V av_1751, V id_1752, V c_1753);
static V w242(V *E, int n, const V *A);
static V b344(V *E, float k_2323, V y_2324);
static V w344(V *E, int n, const V *A);
static V b346(V *E);
static V w346(V *E, int n, const V *A);
static V b345(V *E, V y_2325, V r_2326, V z0_2327, V col_2328, V hole_2329);
static V w345(V *E, int n, const V *A);
static V b348(V *E, V p_3055);
static V w348(V *E, int n, const V *A);
static V b347(V *E, float m_2330, V col_2331);
static V w347(V *E, int n, const V *A);
static V b349(V *E, V r_2344, V y_2345, V col_2346, float w_2347);
static V w349(V *E, int n, const V *A);
static V b350(V *E, float h_2352, float r_2353);
static V w350(V *E, int n, const V *A);
static V b351(V *E, V x_2361, V i_2362);
static V w351(V *E, int n, const V *A);
static float b352(V *E);
static V w352(V *E, int n, const V *A);
static float b353(V *E, float a_2366);
static V w353(V *E, int n, const V *A);
static float b354(V *E, float a_2367);
static V w354(V *E, int n, const V *A);
static float b355(V *E, V a_2368);
static V w355(V *E, int n, const V *A);
static V b356(V *E, V t_2372);
static V w356(V *E, int n, const V *A);
static V b357(V *E, V t_2386);
static V w357(V *E, int n, const V *A);
static V b358(V q_2387, V t_2388);
static V w358(V *E, int n, const V *A);
static float b359(V a_2389, V b_2390);
static V w359(V *E, int n, const V *A);
static V b361(V *E, V q_2393);
static V w361(V *E, int n, const V *A);
static V b360(V *E, V p_3062);
static V w360(V *E, int n, const V *A);
static V b362(V *E);
static V w362(V *E, int n, const V *A);
static V b363(V *E, V t_2408);
static V w363(V *E, int n, const V *A);
static V b364(V *E, V t_2428);
static V w364(V *E, int n, const V *A);
static V b365(V *E, V t_2432);
static V w365(V *E, int n, const V *A);
static V b250(V *E, V j_1794);
static V w250(V *E, int n, const V *A);
static V b249(V a_1787, V e_1788, V b_1789, float n_1790, float k_1791);
static V w249(V *E, int n, const V *A);
static V b366(V a_2434);
static V w366(V *E, int n, const V *A);
static V b367(V *E, V p_3102);
static V w367(V *E, int n, const V *A);
static V b343(V B_2306, V H_2307, V back_2308);
static V w343(V *E, int n, const V *A);
static float b369(V *E, float v_2461);
static V w369(V *E, int n, const V *A);
static V b370(V *E, V v_2462);
static V w370(V *E, int n, const V *A);
static V b371(V *E, V v_2463);
static V w371(V *E, int n, const V *A);
static V b372(V *E, float v_2468);
static V w372(V *E, int n, const V *A);
static V b373(V *E, V v_2469, V a_2470, V more_2471);
static V w373(V *E, int n, const V *A);
static V b374(V *E, V v_2477, float n_2478, V more_2479);
static V w374(V *E, int n, const V *A);
static V b368(V B_2446);
static V w368(V *E, int n, const V *A);
static float b377(V a_2495, V b_2496);
static V w377(V *E, int n, const V *A);
static float b378(V o_2497, V a_2498, V b_2499);
static V w378(V *E, int n, const V *A);
static V b376(V p_2492);
static V w376(V *E, int n, const V *A);
static V b380(V *E, V v_2514);
static V w380(V *E, int n, const V *A);
static V b379(V T_2503, V v0_2504, V v1_2505, float more_2506, V c_2507, float round_2508);
static V w379(V *E, int n, const V *A);
static V b382(V *E, V c_2539);
static V w382(V *E, int n, const V *A);
static V b387(V *E, V c_2586);
static V w387(V *E, int n, const V *A);
static V b253(V *E, V v_1810, V j_1811);
static V w253(V *E, int n, const V *A);
static V b252(V *E, float t_1807);
static V w252(V *E, int n, const V *A);
static V b251(V p_1801, V a_1802, V b_1803);
static V w251(V *E, int n, const V *A);
static V b388(V p_2591);
static V w388(V *E, int n, const V *A);
static V b386(V *E, V b_2574);
static V w386(V *E, int n, const V *A);
static V b385(V B_2559, V m_2560, V L_2561, V far_2562, V over_2563);
static V w385(V *E, int n, const V *A);
static V b384(V *E, V v_2555);
static V w384(V *E, int n, const V *A);
static V b383(V *E, V b_2540);
static V w383(V *E, int n, const V *A);
static V b381(V B_2529, V m_2530, V L_2531, V far_2532);
static V w381(V *E, int n, const V *A);
static V b390(V *E, V x0_2626, V y0_2627, V x1_2628, V y1_2629, V w_2630, V col_2631);
static V w390(V *E, int n, const V *A);
static V b391(V *E, V x_2632, V w_2633, V col_2634);
static V w391(V *E, int n, const V *A);
static V b389(V B_2601, V m_2602, V far_2603);
static V w389(V *E, int n, const V *A);
static V b393(V *E, V c_2662);
static V w393(V *E, int n, const V *A);
static V b394(V *E, V b_2663);
static V w394(V *E, int n, const V *A);
static V b395(V *E, V b_2664);
static V w395(V *E, int n, const V *A);
static V b375(V c_2491);
static V w375(V *E, int n, const V *A);
static V b396(V *E, V b_2665);
static V w396(V *E, int n, const V *A);
static V b397(V *E, V b_2681);
static V w397(V *E, int n, const V *A);
static V b392(V B_2651, V m_2652, V L_2653, V far_2654);
static V w392(V *E, int n, const V *A);
static V b399(V *E, V b_2688);
static V w399(V *E, int n, const V *A);
static V b401(V *E, V v_2702, V a_2703, V k_2704);
static V w401(V *E, int n, const V *A);
static V b402(V *E, V v_2706, float w_2707, V col_2708);
static V w402(V *E, int n, const V *A);
static V b403(V *E, V v_2713, V a_2714);
static V w403(V *E, int n, const V *A);
static V b404(V *E, V v_2722);
static V w404(V *E, int n, const V *A);
static V b405(V *E, float d_2732, V w_2733, V col_2734);
static V w405(V *E, int n, const V *A);
static V b400(V *E, V b_2690);
static V w400(V *E, int n, const V *A);
static V b398(V B_2682, V L_2683, V T_2684);
static V w398(V *E, int n, const V *A);
static V b407(V s_2766, V p_2767);
static V w407(V *E, int n, const V *A);
static V b408(V s_2768, V p_2769);
static V w408(V *E, int n, const V *A);
static V b406(V B_2758);
static V w406(V *E, int n, const V *A);
static bool b411(V s_2778);
static V w411(V *E, int n, const V *A);
static V b410(V B_2774);
static V w410(V *E, int n, const V *A);
static V b409(V b_2772, V i_2773);
static V w409(V *E, int n, const V *A);
static V b414(V *E, V v_2797);
static V w414(V *E, int n, const V *A);
static V b415(V *E, V v_2798, V fn_2799);
static V w415(V *E, int n, const V *A);
static V b416(V *E);
static V w416(V *E, int n, const V *A);
static V b417(V *E);
static V w417(V *E, int n, const V *A);
static V b418(V *E, V v0_2802, V v1_2803, float n_2804, float w_2805, V col_2806);
static V w418(V *E, int n, const V *A);
static V b419(V *E);
static V w419(V *E, int n, const V *A);
static V b420(V *E, V q_2819, float i_2820);
static V w420(V *E, int n, const V *A);
static V b421(V *E);
static V w421(V *E, int n, const V *A);
static V b413(V *E, V b_2786);
static V w413(V *E, int n, const V *A);
static V b412(V B_2783, V L_2784, V T_2785);
static V w412(V *E, int n, const V *A);
static V b423(V *E, float k_2837);
static V w423(V *E, int n, const V *A);
static V b424(V *E, V k_2838, V fn_2839);
static V w424(V *E, int n, const V *A);
static bool b425(V v_2845);
static V w425(V *E, int n, const V *A);
static V b426(V *E);
static V w426(V *E, int n, const V *A);
static V b427(V *E);
static V w427(V *E, int n, const V *A);
static V b428(V *E);
static V w428(V *E, int n, const V *A);
static V b429(V *E);
static V w429(V *E, int n, const V *A);
static V b430(V *E);
static V w430(V *E, int n, const V *A);
static V b422(V B_2823);
static V w422(V *E, int n, const V *A);
static V b432(V *E, V part_2875, V fn_2876);
static V w432(V *E, int n, const V *A);
static bool b433(V *E, V m_2877);
static V w433(V *E, int n, const V *A);
static bool b434(V *E, V m_2878);
static V w434(V *E, int n, const V *A);
static bool b435(V *E, V m_2879);
static V w435(V *E, int n, const V *A);
static V b298(V *E, V s_2108, float i_2109);
static V w298(V *E, int n, const V *A);
static V b297(V B_2105, V front_2106);
static V w297(V *E, int n, const V *A);
static V b437(V b_2882);
static V w437(V *E, int n, const V *A);
static V b436(V *E);
static V w436(V *E, int n, const V *A);
static V b440(V *E, V s_2884);
static V w440(V *E, int n, const V *A);
static V b439(V b_2883);
static V w439(V *E, int n, const V *A);
static V b438(V *E);
static V w438(V *E, int n, const V *A);
static V b442(V *E, V b_2886);
static V w442(V *E, int n, const V *A);
static V b443(V *E, V b_2887);
static V w443(V *E, int n, const V *A);
static V b444(V *E, V b_2888);
static V w444(V *E, int n, const V *A);
static V b445(V *E, V b_2890);
static V w445(V *E, int n, const V *A);
static V b446(V *E, V b_2893);
static V w446(V *E, int n, const V *A);
static V b447(V *E, V b_2895);
static V w447(V *E, int n, const V *A);
static V b448(V *E, V b_2896);
static V w448(V *E, int n, const V *A);
static V b449(V b_2897);
static V w449(V *E, int n, const V *A);
static V b450(V b_2898);
static V w450(V *E, int n, const V *A);
static V b451(V *E, V b_2899);
static V w451(V *E, int n, const V *A);
static V b452(V *E, V b_2900);
static V w452(V *E, int n, const V *A);
static V b441(V *E);
static V w441(V *E, int n, const V *A);
static V b453(V b_2903);
static V w453(V *E, int n, const V *A);
static V b454(V b_2904);
static V w454(V *E, int n, const V *A);
static V b431(V ctx_2852, V B_2853, V cam_2854, V slide_2855);
static V w431(V *E, int n, const V *A);
static V b455(V B_2908, V view_2909, float R_2910, float cx_2911, V cy_2912, float follow_2913);
static V w455(V *E, int n, const V *A);
static V b248(V a_1774, V b_1775, V c_1776, V d_1777, float n_1778);
static V w248(V *E, int n, const V *A);
static V b273(V *E, V a_1931);
static V w273(V *E, int n, const V *A);
static V b272(V p_3360);
static V w272(V *E, int n, const V *A);
static V b274(V a_1932);
static V w274(V *E, int n, const V *A);
static V b275(V a_1933);
static V w275(V *E, int n, const V *A);
static V b276(V a_1934);
static V w276(V *E, int n, const V *A);
static V b277(V a_1935);
static V w277(V *E, int n, const V *A);
static V part106(void);
static V part107(void);
static V part108(void);
static V part109(void);
static V part110(void);
static void s456(void);
static V b465(V *E, V B_3395, V dt_3396, V at_3397);
static V w465(V *E, int n, const V *A);
static V b464();
static V w464(V *E, int n, const V *A);
static V b466(V av_3400, V on_3401);
static V w466(V *E, int n, const V *A);
static V b469(V *E, V g_3417, V x_3418, V y_3419, V r_3420, V lx_3421, V ly_3422);
static V w469(V *E, int n, const V *A);
static V b470(V *E, V g_3423, V x_3424, V y_3425, float k_3426, V p_3427);
static V w470(V *E, int n, const V *A);
static V b471(V *E, V dt_3432);
static V w471(V *E, int n, const V *A);
static V b472(V *E, V g_3433, V r_3434, V eye_3435, V lx_3436, V ly_3437);
static V w472(V *E, int n, const V *A);
static V b473(V *E, V g_3438);
static V w473(V *E, int n, const V *A);
static V b468(V FACE_3412);
static V w468(V *E, int n, const V *A);
static V b475(V *E, V g_3448, V x_3449, V y_3450, V r_3451);
static V w475(V *E, int n, const V *A);
static V b476(V *E, V dt_3452);
static V w476(V *E, int n, const V *A);
static V b477(V *E, V g_3453, V r_3454, V eye_3455, V lx_3456, V ly_3457);
static V w477(V *E, int n, const V *A);
static V b478(V *E, V g_3458, V x_3459, V y_3460, float k_3461, V p_3462);
static V w478(V *E, int n, const V *A);
static V b474(V B_3444);
static V w474(V *E, int n, const V *A);
static float b459(float n_3389);
static V w459(V *E, int n, const V *A);
static V b462(V *E);
static V w462(V *E, int n, const V *A);
static V b461(V *E);
static V w461(V *E, int n, const V *A);
static V b460(V m_3390);
static V w460(V *E, int n, const V *A);
static V b463(V B_3391, V m_3392);
static V w463(V *E, int n, const V *A);
static int b467(V av_3408);
static V w467(V *E, int n, const V *A);
static bool b479(V minute_3463, float second_3464);
static V w479(V *E, int n, const V *A);
static float b480(float t_3465);
static V w480(V *E, int n, const V *A);
static V b484(V *E, V av_3493);
static V w484(V *E, int n, const V *A);
static V b486(V *E);
static V w486(V *E, int n, const V *A);
static V b487(V *E);
static V w487(V *E, int n, const V *A);
static V b488(V *E);
static V w488(V *E, int n, const V *A);
static bool b482(V m_3491);
static V w482(V *E, int n, const V *A);
static bool b483(V m_3492);
static V w483(V *E, int n, const V *A);
static V b485(V *E, V g_3495);
static V w485(V *E, int n, const V *A);
static V b489(V *E, V dt_3501);
static V w489(V *E, int n, const V *A);
static V b490(V *E, V parts_3508);
static V w490(V *E, int n, const V *A);
static V b492(V *E, V f_3514);
static V w492(V *E, int n, const V *A);
static V b493(V *E);
static V w493(V *E, int n, const V *A);
static V b494(V *E);
static V w494(V *E, int n, const V *A);
static V b495(V *E);
static V w495(V *E, int n, const V *A);
static V b496(V *E);
static V w496(V *E, int n, const V *A);
static V b491(V *E, V g_3509, V x_3510, V y_3511, V k_3512);
static V w491(V *E, int n, const V *A);
static bool b497(V *E);
static V w497(V *E, int n, const V *A);
static V b498(V *E);
static V w498(V *E, int n, const V *A);
static V b481(V opt_3466);
static V w481(V *E, int n, const V *A);
static void s499(void);
static V b511(V *E, V way_3629);
static V w511(V *E, int n, const V *A);
static V b512(V *E, V av_3631);
static V w512(V *E, int n, const V *A);
static V b513(V *E, V way_3632);
static V w513(V *E, int n, const V *A);
static V b514(V *E, V i_3634);
static V w514(V *E, int n, const V *A);
static V b516(V *E, V i_3637, V a_3638);
static V w516(V *E, int n, const V *A);
static bool b518(V p_3641);
static V w518(V *E, int n, const V *A);
static V b519(V *E);
static V w519(V *E, int n, const V *A);
static V b517(V *E);
static V w517(V *E, int n, const V *A);
static V b520(V *E, V i_3642);
static V w520(V *E, int n, const V *A);
static V b521(V *E, V p_3643);
static V w521(V *E, int n, const V *A);
static float b523(V *E, V s_3646);
static V w523(V *E, int n, const V *A);
static V b522(V *E);
static V w522(V *E, int n, const V *A);
static V b531(V *E);
static V w531(V *E, int n, const V *A);
static V b532(V *E, V p_3650);
static V w532(V *E, int n, const V *A);
static V b533(V *E, V p_3651);
static V w533(V *E, int n, const V *A);
static V b534(V *E);
static V w534(V *E, int n, const V *A);
static V b537(V *E);
static V w537(V *E, int n, const V *A);
static V b536(V *E, V p_3677);
static V w536(V *E, int n, const V *A);
static V b538(V *E, V k_3683);
static V w538(V *E, int n, const V *A);
static V b539(V *E, V t_3686, V x_3687, V y_3688, V px_3689, V weight_3690, V c_3691, V a_3692);
static V w539(V *E, int n, const V *A);
static V b542(V *E);
static V w542(V *E, int n, const V *A);
static V b543(V *E, V dt_3702);
static V w543(V *E, int n, const V *A);
static V b545(V *E, V r_3729, V w_3730, V c_3731);
static V w545(V *E, int n, const V *A);
static float b546(float v_3732);
static V w546(V *E, int n, const V *A);
static float b547(V *E, V i_3735, V big_3736);
static V w547(V *E, int n, const V *A);
static V b548(V *E, float i_3737);
static V w548(V *E, int n, const V *A);
static V b549(V *E, V i_3738, V x_3739);
static V w549(V *E, int n, const V *A);
static V b550(V *E, V n_3762);
static V w550(V *E, int n, const V *A);
static V b551(V *E, V l_3763);
static V w551(V *E, int n, const V *A);
static V b552(V s_3764, V v_3765);
static V w552(V *E, int n, const V *A);
static V b553(V *E, float v_3766, V i_3767);
static V w553(V *E, int n, const V *A);
static V b554(V *E, V l_3768, V i_3769);
static V w554(V *E, int n, const V *A);
static V b544(V *E, V ctx_3708);
static V w544(V *E, int n, const V *A);
static bool b503(V *E, V m_3625);
static V w503(V *E, int n, const V *A);
static V b502(V *E, V n_3624);
static V w502(V *E, int n, const V *A);
static V b504(V *E);
static V w504(V *E, int n, const V *A);
static V b505(V *E);
static V w505(V *E, int n, const V *A);
static bool b506(V *E);
static V w506(V *E, int n, const V *A);
static V b507(V *E);
static V w507(V *E, int n, const V *A);
static V b508(V *E, float i_3626);
static V w508(V *E, int n, const V *A);
static float b509(V *E, float i_3627);
static V w509(V *E, int n, const V *A);
static V b510(V *E, float i_3628);
static V w510(V *E, int n, const V *A);
static V b515(V *E, V m_3636);
static V w515(V *E, int n, const V *A);
static float b524(V *E, V i_3647);
static V w524(V *E, int n, const V *A);
static V b525(V *E, V p_3648);
static V w525(V *E, int n, const V *A);
static V b526(V *E);
static V w526(V *E, int n, const V *A);
static float b527(V *E);
static V w527(V *E, int n, const V *A);
static V b528(V *E);
static V w528(V *E, int n, const V *A);
static bool b529(V *E);
static V w529(V *E, int n, const V *A);
static V b530(V *E);
static V w530(V *E, int n, const V *A);
static V b535(V *E, V p_3675);
static V w535(V *E, int n, const V *A);
static V b540(V *E, V t_3693, V i_3694, V n_3695);
static V w540(V *E, int n, const V *A);
static V b541(V *E);
static V w541(V *E, int n, const V *A);
static V b555(V *E);
static V w555(V *E, int n, const V *A);
static V b556(V *E);
static V w556(V *E, int n, const V *A);
static V b557(V *E);
static V w557(V *E, int n, const V *A);
static V b558(V *E);
static V w558(V *E, int n, const V *A);
static V b559(V *E, V av_3783);
static V w559(V *E, int n, const V *A);
static bool b561(V *E, V s_3786);
static V w561(V *E, int n, const V *A);
static V b560(V *E, V id_3784, V a_3785);
static V w560(V *E, int n, const V *A);
static bool b563(V *E, V m_3788);
static V w563(V *E, int n, const V *A);
static V b562(V *E, V id_3787);
static V w562(V *E, int n, const V *A);
static V b564(V *E, V v_3789);
static V w564(V *E, int n, const V *A);
static V b565(V *E);
static V w565(V *E, int n, const V *A);
static V b501(V p_3790);
static V w501(V *E, int n, const V *A);
static void s566(void);
static V b569(V *E);
static V w569(V *E, int n, const V *A);
static V b570(V *E);
static V w570(V *E, int n, const V *A);
static V b571(V *E);
static V w571(V *E, int n, const V *A);
static V b572(V *E, float x_3855, float y_3856);
static V w572(V *E, int n, const V *A);
static V b574(V *E, V x_3860, float cx_3861, float cy_3862, float R_3863);
static V w574(V *E, int n, const V *A);
static V b576(V *E, V p_3866, V q_3867);
static V w576(V *E, int n, const V *A);
static V b577(V *E);
static V w577(V *E, int n, const V *A);
static V b575(V *E, V x_3864, V y_3865);
static V w575(V *E, int n, const V *A);
static bool b578(V *E, V dt_3868);
static V w578(V *E, int n, const V *A);
static V b579(V *E);
static V w579(V *E, int n, const V *A);
static V b573(V *E);
static V w573(V *E, int n, const V *A);
static V b581(V *E);
static V w581(V *E, int n, const V *A);
static bool b582(V *E);
static V w582(V *E, int n, const V *A);
static V b583(V *E, V dt_3870);
static V w583(V *E, int n, const V *A);
static V b584(V *E);
static V w584(V *E, int n, const V *A);
static V b585(V *E);
static V w585(V *E, int n, const V *A);
static V b586(V *E);
static V w586(V *E, int n, const V *A);
static V b587(V *E);
static V w587(V *E, int n, const V *A);
static V b588(V *E, V g_3871, V him_3872);
static V w588(V *E, int n, const V *A);
static V b589(V *E, V him_3873);
static V w589(V *E, int n, const V *A);
static bool b590(V *E);
static V w590(V *E, int n, const V *A);
static V b591(V *E, V dt_3875);
static V w591(V *E, int n, const V *A);
static V b592(V *E);
static V w592(V *E, int n, const V *A);
static V b593(V *E);
static V w593(V *E, int n, const V *A);
static V b594(V *E);
static V w594(V *E, int n, const V *A);
static V b595(V *E);
static V w595(V *E, int n, const V *A);
static V b596(V *E, V g_3876, V him_3877);
static V w596(V *E, int n, const V *A);
static V b580(V *E);
static V w580(V *E, int n, const V *A);
static V b598(V *E, V q_3884);
static V w598(V *E, int n, const V *A);
static bool b599();
static V w599(V *E, int n, const V *A);
static V b601(V *E);
static V w601(V *E, int n, const V *A);
static V b602(V *E);
static V w602(V *E, int n, const V *A);
static V b603(V *E);
static V w603(V *E, int n, const V *A);
static V b604(V *E);
static V w604(V *E, int n, const V *A);
static V b605(V *E);
static V w605(V *E, int n, const V *A);
static V b600(V *E);
static V w600(V *E, int n, const V *A);
static bool b606(V *E, V dt_3886);
static V w606(V *E, int n, const V *A);
static V b607(V *E, V x_3887, float cx_3888, float cy_3889, float R_3890);
static V w607(V *E, int n, const V *A);
static V b608();
static V w608(V *E, int n, const V *A);
static V b609(V *E);
static V w609(V *E, int n, const V *A);
static V b597(V *E);
static V w597(V *E, int n, const V *A);
static bool b610(V *E);
static V w610(V *E, int n, const V *A);
static V b611(V *E);
static V w611(V *E, int n, const V *A);
static V b612(V *E);
static V w612(V *E, int n, const V *A);
static V b613(V *E);
static V w613(V *E, int n, const V *A);
static V b568(V api_3843);
static V w568(V *E, int n, const V *A);
static void s614(void);
static __attribute__((noinline)) V part1(void) { return js_objlit(KT[23], Vs({ js_objlit(KT[17], Vs({ N(0.35f), N(0.35f), N(0.52f), N((float)(1)), N(0.35f), N(0.13f) }), 6), js_objlit(KT[18], Vs({ N(0.75f), N((-0.86f)), N(0.1f), N(0.5f), N(0.5f), N((-0.1f)), N(0.45f) }), 7), js_objlit(KT[19], Vs({ N((-0.54f)), N(0.38f), N(0.3f), N(0.3f), N(1.15f), N((float)(1)), N(0.5f) }), 7), js_objlit(KT[20], Vs({ N(0.2f), N(0.2f), N(0.5f), N(0.36f), N(0.21f), N(0.8f), N((-0.55f)) }), 7), js_objlit(KT[21], Vs({ N(0.1f), N(0.1f), N(0.7f), N((float)(0)) }), 4), js_objlit(KT[22], Vs({ N((-0.25f)), N(0.55f), N((-0.32f)), N(0.4f), N(0.22f), N((float)(0)), N(0.32f), N(0.1f) }), 8) }), 6); }
static __attribute__((noinline)) V part2(void) { return js_objlit(KT[27], Vs({ N((float)(15)), N((float)(45)), N((float)(13)), N((float)(54)), N(1.2f), N(0.0667f), N(0.45f), N(0.42f), js_objlit(KT[8], Vs({ N(2.3f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[9], Vs({ N(2.9f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[10], Vs({ N((-1.5f)), N((-1.6f)), N(0.72f), N(0.82f), N(0.26f), N(0.1f), N(0.27f), N(0.75f), N(0.55f), N(0.35f), N(0.15f) }), 11), js_objlit(KT[11], Vs({ js_arr(Vs({ N(0.1f), N(0.5f), N(0.92f) }), 3), js_arr(Vs({ N(0.2f), N(0.26f), N(0.31f) }), 3), js_arr(Vs({ N(0.16f), N(0.19f), N(0.21f) }), 3), js_arr(Vs({ N(0.06f), N(0.032f) }), 2), js_arr(Vs({ N(0.72f), N((float)(1)) }), 2), N(0.1f) }), 6), js_objlit(KT[12], Vs({ N(1.06f), N(0.225f) }), 2), js_objlit(KT[13], Vs({ N(2.1f), N(2.4f), N(0.62f), N(0.18f), N(0.35f) }), 5), js_objlit(KT[14], Vs({ N((float)(0)), N((float)(0)), N(0.75f), N(0.35f), N((float)(0)) }), 5), js_objlit(KT[14], Vs({ N((-0.2f)), N((-0.2f)), N(0.3f), N(0.1f), N(0.12f) }), 5), js_objlit(KT[15], Vs({ N(0.62f), js_arr(Vs({ N((-0.35f)), N(0.35f) }), 2) }), 2), js_objlit(KT[16], Vs({ N(0.1f), N(1.3f) }), 2), part1(), js_objlit(KT[25], Vs({ js_arr(Vs({ js_arr(Vs({ N(0.6f), js_objlit(KT[24], Vs({ N(0.95f), N((float)(1)) }), 2) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[24], Vs({ N(0.5f), N((float)(0)) }), 2) }), 2) }), 2), js_arr(Vs({ N((float)(5000)), N((float)(12000)) }), 2), js_arr(Vs({ N((float)(1800)), N((float)(3500)) }), 2), N((float)(5)) }), 4), N((float)(11)), N((float)(20)), js_objlit(KT[26], Vs({ N((float)(56)), N((float)(58)), N((float)(44)), N((float)(11)), N((float)(46)), N(5.3f), N((float)(26)), N((float)(7)), N((float)(14)), N(1.5f), N((float)(3)), N(0.35f), N((float)(8)), N((float)(2600)), N((float)(6)) }), 15) }), 23); }
static __attribute__((noinline)) V part4(void) { return js_arr(Vs({ js_arr(Vs({ N(0.06f), N(0.42f) }), 2), js_arr(Vs({ N(0.1058f), N(0.4018f) }), 2), js_arr(Vs({ N(0.1531f), N(0.378f) }), 2), js_arr(Vs({ N(0.2019f), N(0.3495f) }), 2), js_arr(Vs({ N(0.2519f), N(0.3174f) }), 2), js_arr(Vs({ N(0.3029f), N(0.2826f) }), 2), js_arr(Vs({ N(0.355f), N(0.2462f) }), 2), js_arr(Vs({ N(0.4079f), N(0.2092f) }), 2), js_arr(Vs({ N(0.4615f), N(0.1726f) }), 2), js_arr(Vs({ N(0.5156f), N(0.1373f) }), 2), js_arr(Vs({ N(0.5702f), N(0.1045f) }), 2), js_arr(Vs({ N(0.625f), N(0.075f) }), 2), js_arr(Vs({ N(0.68f), N(0.05f) }), 2), js_arr(Vs({ N(0.7235f), N(0.036f) }), 2), js_arr(Vs({ N(0.7639f), N(0.0287f) }), 2), js_arr(Vs({ N(0.8011f), N(0.0277f) }), 2), js_arr(Vs({ N(0.8348f), N(0.0326f) }), 2), js_arr(Vs({ N(0.8649f), N(0.0431f) }), 2), js_arr(Vs({ N(0.8912f), N(0.0587f) }), 2), js_arr(Vs({ N(0.9136f), N(0.0792f) }), 2), js_arr(Vs({ N(0.9319f), N(0.1041f) }), 2), js_arr(Vs({ N(0.9458f), N(0.133f) }), 2), js_arr(Vs({ N(0.9552f), N(0.1655f) }), 2), js_arr(Vs({ N(0.96f), N(0.2013f) }), 2), js_arr(Vs({ N(0.96f), N(0.24f) }), 2), js_arr(Vs({ N(0.9554f), N(0.2796f) }), 2), js_arr(Vs({ N(0.9517f), N(0.3185f) }), 2), js_arr(Vs({ N(0.9489f), N(0.3569f) }), 2), js_arr(Vs({ N(0.947f), N(0.3948f) }), 2), js_arr(Vs({ N(0.9461f), N(0.4325f) }), 2), js_arr(Vs({ N(0.9462f), N(0.47f) }), 2), js_arr(Vs({ N(0.9474f), N(0.5075f) }), 2), js_arr(Vs({ N(0.9496f), N(0.5452f) }), 2), js_arr(Vs({ N(0.953f), N(0.5831f) }), 2), js_arr(Vs({ N(0.9575f), N(0.6215f) }), 2), js_arr(Vs({ N(0.9631f), N(0.6604f) }), 2), js_arr(Vs({ N(0.97f), N(0.7f) }), 2), js_arr(Vs({ N(0.9721f), N(0.7406f) }), 2), js_arr(Vs({ N(0.9687f), N(0.7772f) }), 2), js_arr(Vs({ N(0.96f), N(0.8097f) }), 2), js_arr(Vs({ N(0.9463f), N(0.8378f) }), 2), js_arr(Vs({ N(0.9279f), N(0.8613f) }), 2), js_arr(Vs({ N(0.905f), N(0.88f) }), 2), js_arr(Vs({ N(0.878f), N(0.8937f) }), 2), js_arr(Vs({ N(0.847f), N(0.9022f) }), 2), js_arr(Vs({ N(0.8125f), N(0.9053f) }), 2), js_arr(Vs({ N(0.7746f), N(0.9028f) }), 2), js_arr(Vs({ N(0.7337f), N(0.8944f) }), 2), js_arr(Vs({ N(0.69f), N(0.88f) }), 2), js_arr(Vs({ N(0.6327f), N(0.8534f) }), 2), js_arr(Vs({ N(0.576f), N(0.8243f) }), 2), js_arr(Vs({ N(0.5198f), N(0.7931f) }), 2), js_arr(Vs({ N(0.4644f), N(0.7607f) }), 2), js_arr(Vs({ N(0.4099f), N(0.7278f) }), 2), js_arr(Vs({ N(0.3563f), N(0.695f) }), 2), js_arr(Vs({ N(0.3037f), N(0.663f) }), 2), js_arr(Vs({ N(0.2522f), N(0.6326f) }), 2), js_arr(Vs({ N(0.202f), N(0.6044f) }), 2), js_arr(Vs({ N(0.1532f), N(0.5791f) }), 2), js_arr(Vs({ N(0.1058f), N(0.5574f) }), 2), js_arr(Vs({ N(0.06f), N(0.54f) }), 2) }), 61); }
static __attribute__((noinline)) V part5(void) { return js_objlit(KT[33], Vs({ S(W[158]), S(W[167]), S(W[168]), S(W[169]), S(W[170]), part4() }), 6); }
static __attribute__((noinline)) V part6(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.25f) }), 2), js_arr(Vs({ N(0.0404f), N(0.2515f) }), 2), js_arr(Vs({ N(0.0768f), N(0.2559f) }), 2), js_arr(Vs({ N(0.1092f), N(0.2634f) }), 2), js_arr(Vs({ N(0.1378f), N(0.2741f) }), 2), js_arr(Vs({ N(0.1626f), N(0.2879f) }), 2), js_arr(Vs({ N(0.1837f), N(0.305f) }), 2), js_arr(Vs({ N(0.2014f), N(0.3254f) }), 2), js_arr(Vs({ N(0.2156f), N(0.3493f) }), 2), js_arr(Vs({ N(0.2264f), N(0.3766f) }), 2), js_arr(Vs({ N(0.234f), N(0.4074f) }), 2), js_arr(Vs({ N(0.2385f), N(0.4419f) }), 2), js_arr(Vs({ N(0.24f), N(0.48f) }), 2), js_arr(Vs({ N(0.2385f), N(0.5181f) }), 2), js_arr(Vs({ N(0.234f), N(0.5526f) }), 2), js_arr(Vs({ N(0.2264f), N(0.5834f) }), 2), js_arr(Vs({ N(0.2156f), N(0.6107f) }), 2), js_arr(Vs({ N(0.2014f), N(0.6346f) }), 2), js_arr(Vs({ N(0.1837f), N(0.655f) }), 2), js_arr(Vs({ N(0.1626f), N(0.6721f) }), 2), js_arr(Vs({ N(0.1378f), N(0.6859f) }), 2), js_arr(Vs({ N(0.1092f), N(0.6966f) }), 2), js_arr(Vs({ N(0.0768f), N(0.7041f) }), 2), js_arr(Vs({ N(0.0404f), N(0.7085f) }), 2), js_arr(Vs({ N((float)(0)), N(0.71f) }), 2) }), 25); }
static __attribute__((noinline)) V part7(void) { return js_objlit(KT[33], Vs({ S(W[158]), S(W[167]), S(W[176]), S(W[169]), S(W[170]), part6() }), 6); }
static __attribute__((noinline)) V part8(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.917f)), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.479f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.984f)), N((-1.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.104f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.917f)), N((-0.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.895f)), N((-1.287f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.84f)), N((-1.624f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.752f)), N((-1.926f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.631f)), N((-2.195f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.531f)), N((-2.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.417f)), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.356f)), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.28f)), N((-2.303f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.189f)), N((-2.227f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.042f)), N((-2.435f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.973f)), N((-2.65f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.876f)), N((-2.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.75f)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.703f)), N((-2.759f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.632f)), N((-2.616f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.537f)), N((-2.488f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.417f)), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.348f)), N((-2.617f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.255f)), N((-2.802f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.139f)), N((-2.93f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-1))), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N((-0.967f)), N((-2.79f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.901f)), N((-2.595f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.801f)), N((-2.415f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.667f)), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.609f)), N((-2.544f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.521f)), N((-2.781f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.401f)), N((-2.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-3.083f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.194f)), N((-2.878f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.105f)), N((-2.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.015f), N((-2.524f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.167f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.224f), N((-2.571f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.299f), N((-2.712f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.391f), N((-2.8f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-2.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.541f), N((-2.655f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.61f), N((-2.491f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.708f), N((-2.342f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-2.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.893f), N((-2.492f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-2.719f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.101f), N((-2.888f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.21f), N((-2.977f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.25f), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N(1.355f), N((-2.753f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.472f), N((-2.581f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.62f), N((-2.431f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.75f), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.78f), N((-2.556f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.831f), N((-2.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.905f), N((-2.847f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(2)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.038f), N((-2.728f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.107f), N((-2.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.205f), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.382f), N((-2.389f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.44f), N((-2.477f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.507f), N((-2.514f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.545f), N((-2.108f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.573f), N((-1.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.67f), N((-1.358f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((float)((-1))), N((float)(0)) }), 3), js_arr(Vs({ N(2.821f), N((-1.38f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.848f), N((-1.535f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-1.623f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.109f), N((-1.705f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.271f), N((-1.788f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.401f), N((-1.914f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.5f), N((-2.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.279f), N((-2.229f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.094f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.945f), N((-2.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((-2.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.096f), N((-2.749f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.208f), N((-2.811f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.308f), N((-2.887f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.396f), N((-2.978f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.471f), N((-3.082f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.583f), N((-3.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.255f), N((-3.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.938f), N((-3.344f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.63f), N((-3.404f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-3.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.503f), N((-3.57f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.654f), N((-3.656f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.786f), N((-3.758f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.9f), N((-3.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.995f), N((-4.008f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-4.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.128f), N((-4.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.81f), N((-4.31f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.427f), N((-4.177f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.018f), N((-4.102f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.583f), N((-4.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.76f), N((-4.217f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.909f), N((-4.362f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.033f), N((-4.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.129f), N((-4.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.199f), N((-4.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.243f), N((-5.071f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.26f), N((-5.279f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.25f), N((-5.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.111f), N((-5.314f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.956f), N((-5.143f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.783f), N((-4.986f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.594f), N((-4.844f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.387f), N((-4.715f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.164f), N((-4.602f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.924f), N((-4.502f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.667f), N((-4.417f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.786f), N((-4.593f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.877f), N((-4.773f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.94f), N((-4.956f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.975f), N((-5.142f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-5.331f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.96f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.911f), N((-5.718f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-5.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.775f), N((-5.717f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.695f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.593f), N((-5.337f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.469f), N((-5.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.322f), N((-4.982f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.154f), N((-4.815f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.037f)), N((-4.654f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.89f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.3f)), N((-5.242f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.375f)), N((-5.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.475f)), N((-5.556f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.6f)), N((-5.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.75f)), N((-5.833f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.72f)), N((-5.66f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.714f)), N((-5.482f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.73f)), N((-5.3f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.771f)), N((-5.115f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.835f)), N((-4.925f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.922f)), N((-4.732f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.167f)), N((-4.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.216f)), N((-4.518f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.283f)), N((-4.686f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.37f)), N((-4.837f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.475f)), N((-4.971f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.599f)), N((-5.087f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.742f)), N((-5.186f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.903f)), N((-5.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-5.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((-5.208f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.938f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.76f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.588f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((float)((-4))), N((float)(0)) }), 3), js_arr(Vs({ N((-2.097f)), N((-4.144f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.205f)), N((-4.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.324f)), N((-4.371f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.454f)), N((-4.454f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.595f)), N((-4.517f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.747f)), N((-4.559f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.91f)), N((-4.582f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.083f)), N((-4.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-4.497f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.87f)), N((-4.393f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.79f)), N((-4.273f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.729f)), N((-4.135f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.686f)), N((-3.981f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.661f)), N((-3.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.667f)), N((-3.417f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.877f)), N((-3.561f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.1f)), N((-3.637f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.335f)), N((-3.645f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-3.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.456f)), N((-3.527f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.344f)), N((-3.451f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.247f)), N((-3.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-3.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.102f)), N((-3.105f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.052f)), N((-2.951f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-3))), N((-2.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.174f)), N((-2.586f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.329f)), N((-2.546f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.466f)), N((-2.461f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.464f)), N((-2.323f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.354f)), N((-2.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.255f)), N((-2.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.089f)), N((-2.073f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.021f)), N((-1.958f)), N((float)(0)) }), 3) }), 204); }
static __attribute__((noinline)) V part9(void) { return js_objlit(KT[34], Vs({ S(W[161]), S(W[167]), S(W[177]), S(W[170]), part8() }), 5); }
static __attribute__((noinline)) V part10(void) { return js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33); }
static __attribute__((noinline)) V part11(void) { return js_objlit(KT[35], Vs({ S(W[159]), S(W[96]), S(W[177]), S(W[169]), N(0.7f), part10() }), 6); }
static __attribute__((noinline)) V part12(void) { return js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33); }
static __attribute__((noinline)) V part13(void) { return js_objlit(KT[35], Vs({ S(W[159]), S(W[96]), S(W[177]), S(W[170]), N(0.375f), part12() }), 6); }
static __attribute__((noinline)) V part14(void) { return js_arr(Vs({ js_arr(Vs({ N((-4.8f)), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N(0.302f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N((-4.8f)), N(0.771f), N((float)(2)) }), 3) }), 19); }
static __attribute__((noinline)) V part15(void) { return js_objlit(KT[34], Vs({ S(W[179]), S(W[167]), S(W[177]), S(W[169]), part14() }), 5); }
static __attribute__((noinline)) V part16(void) { return js_arr(Vs({ js_arr(Vs({ N(2.583f), N((-0.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.717f), N((-0.713f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-0.855f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-0.926f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N((-0.929f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.442f), N((-0.867f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.596f), N((-0.741f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.708f), N((-0.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.765f), N((-0.305f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.75f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(3.689f), N(0.253f), N((float)(0)) }), 3), js_arr(Vs({ N(3.599f), N(0.444f), N((float)(0)) }), 3), js_arr(Vs({ N(3.49f), N(0.594f), N((float)(0)) }), 3), js_arr(Vs({ N(3.373f), N(0.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N(0.851f), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(3.066f), N(1.126f), N((float)(0)) }), 3), js_arr(Vs({ N(2.941f), N(1.176f), N((float)(0)) }), 3), js_arr(Vs({ N(2.812f), N(1.156f), N((float)(0)) }), 3), js_arr(Vs({ N(2.698f), N(1.074f), N((float)(0)) }), 3), js_arr(Vs({ N(2.615f), N(0.936f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(0.75f), N((float)(0)) }), 3) }), 22); }
static __attribute__((noinline)) V part17(void) { return js_objlit(KT[35], Vs({ S(W[162]), S(W[96]), S(W[168]), S(W[170]), N(0.21f), part16() }), 6); }
static __attribute__((noinline)) V part18(void) { return js_arr(Vs({ js_arr(Vs({ N(4.667f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N((-0.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.667f), N((-0.833f)), N((float)(0)) }), 3) }), 28); }
static __attribute__((noinline)) V part19(void) { return js_objlit(KT[34], Vs({ S(W[159]), S(W[167]), S(W[168]), S(W[169]), part18() }), 5); }
static __attribute__((noinline)) V part20(void) { return js_arr(Vs({ js_arr(Vs({ N(4.542f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N((-0.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.542f), N((-0.875f)), N((float)(0)) }), 3) }), 28); }
static __attribute__((noinline)) V part21(void) { return js_objlit(KT[34], Vs({ S(W[159]), S(W[167]), S(W[168]), S(W[170]), part20() }), 5); }
static __attribute__((noinline)) V part22(void) { return js_arr(Vs({ js_arr(Vs({ N(2.958f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-1.062f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.958f), N((-1.062f)), N((float)(0)) }), 3) }), 20); }
static __attribute__((noinline)) V part23(void) { return js_objlit(KT[34], Vs({ S(W[159]), S(W[167]), S(W[168]), S(W[170]), part22() }), 5); }
static __attribute__((noinline)) V part24(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27); }
static __attribute__((noinline)) V part25(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[170]), part24() }), 5); }
static __attribute__((noinline)) V part26(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27); }
static __attribute__((noinline)) V part27(void) { return js_objlit(KT[35], Vs({ S(W[160]), S(W[96]), S(W[177]), S(W[170]), N(0.25f), part26() }), 6); }
static __attribute__((noinline)) V part28(void) { return js_arr(Vs({ js_arr(Vs({ N(0.208f), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.208f)), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.549f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.549f)), N((float)(2)) }), 3) }), 14); }
static __attribute__((noinline)) V part29(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[170]), part28() }), 5); }
static __attribute__((noinline)) V part30(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-1.271f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.483f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.228f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.483f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-1.271f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part31(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[169]), part30() }), 5); }
static __attribute__((noinline)) V part32(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.31f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-1.319f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.435f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.18f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.435f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-1.319f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part33(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[170]), part32() }), 5); }
static __attribute__((noinline)) V part34(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-1.371f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.381f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.126f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.381f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-1.371f)), N((float)(2)) }), 3) }), 32); }
static __attribute__((noinline)) V part35(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[169]), part34() }), 5); }
static __attribute__((noinline)) V part36(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.272f)), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.225f)), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.174f)), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.118f)), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.059f)), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.585f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.059f), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.118f), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.174f), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.225f), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.272f), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.24f), N((-1.449f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.205f), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.127f), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.086f), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.043f), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.043f)), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.086f)), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.127f)), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.205f)), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.24f)), N((-1.449f)), N((float)(2)) }), 3) }), 24); }
static __attribute__((noinline)) V part37(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[170]), part36() }), 5); }
static __attribute__((noinline)) V part38(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3) }), 37); }
static __attribute__((noinline)) V part39(void) { return js_objlit(KT[35], Vs({ S(W[160]), S(W[96]), S(W[177]), S(W[169]), N(0.46f), part38() }), 6); }
static __attribute__((noinline)) V part40(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3) }), 36); }
static __attribute__((noinline)) V part41(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[169]), part40() }), 5); }
static __attribute__((noinline)) V part42(void) { return js_arr(Vs({ js_arr(Vs({ N((-2.927f)), N(0.452f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.624f)), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.271f)), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.872f)), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.436f)), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.972f)), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.491f)), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.01f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.491f), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.972f), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N(1.436f), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N(1.872f), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N(2.271f), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N(2.624f), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N(2.948f), N(0.458f), N((float)(2)) }), 3), js_arr(Vs({ N(2.97f), N(0.457f), N((float)(2)) }), 3), js_arr(Vs({ N(3.01f), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N(3.036f), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N(3.041f), N(0.383f), N((float)(2)) }), 3), js_arr(Vs({ N(3.034f), N(0.34f), N((float)(2)) }), 3), js_arr(Vs({ N(2.934f), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N(2.767f), N((-0.1f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.566f), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.327f), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.055f), N((-0.581f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.755f), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.432f), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.095f), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.734f), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.368f), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.002f)), N((-0.958f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.368f)), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.734f)), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.095f)), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.432f)), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.755f)), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.063f)), N((-0.577f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.327f)), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.566f)), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.777f)), N((-0.088f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.934f)), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.041f)), N(0.361f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.036f)), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.01f)), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.97f)), N(0.457f), N((float)(2)) }), 3) }), 45); }
static __attribute__((noinline)) V part43(void) { return js_objlit(KT[34], Vs({ S(W[160]), S(W[167]), S(W[177]), S(W[180]), part42() }), 5); }
static __attribute__((noinline)) V part44(void) { return js_arr(Vs({ part5(), part7(), part9(), js_objlit(KT[34], Vs({ S(W[178]), S(W[167]), S(W[168]), S(W[169]), js_arr(Vs({ js_arr(Vs({ N(2.37f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N(3.4f), N((float)(2)) }), 3), js_arr(Vs({ N(2.37f), N(3.4f), N((float)(2)) }), 3) }), 4) }), 5), part11(), part13(), part15(), part17(), part19(), part21(), part23(), part25(), part27(), part29(), part31(), part33(), part35(), part37(), part39(), part41(), part43() }), 21); }
static __attribute__((noinline)) V part46(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2), js_arr(Vs({ N((-0.524f)), N((-0.281f)) }), 2), js_arr(Vs({ N((-0.598f)), N((-0.575f)) }), 2), js_arr(Vs({ N((-0.478f)), N((-0.708f)) }), 2), js_arr(Vs({ N((-0.308f)), N((-0.653f)) }), 2), js_arr(Vs({ N((-0.225f)), N((-0.362f)) }), 2), js_arr(Vs({ N((-0.148f)), N((-0.136f)) }), 2), js_arr(Vs({ N((-0.13f)), N((-0.453f)) }), 2), js_arr(Vs({ N((-0.119f)), N((-0.807f)) }), 2), js_arr(Vs({ N(0.038f), N((-0.905f)) }), 2), js_arr(Vs({ N(0.192f), N((-0.802f)) }), 2), js_arr(Vs({ N(0.19f), N((-0.447f)) }), 2), js_arr(Vs({ N(0.196f), N((-0.116f)) }), 2), js_arr(Vs({ N(0.36f), N((-0.571f)) }), 2), js_arr(Vs({ N(0.527f), N((-0.619f)) }), 2), js_arr(Vs({ N(0.639f), N((-0.486f)) }), 2), js_arr(Vs({ N(0.561f), N((-0.216f)) }), 2), js_arr(Vs({ N(0.515f), N(0.25f) }), 2), js_arr(Vs({ N(0.37f), N(0.54f) }), 2), js_arr(Vs({ N(0.08f), N(0.655f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.6f) }), 2), js_arr(Vs({ N((-0.38f)), N(0.45f) }), 2), js_arr(Vs({ N((-0.824f)), N(0.117f) }), 2), js_arr(Vs({ N((-0.833f)), N((-0.05f)) }), 2), js_arr(Vs({ N((-0.683f)), N((-0.126f)) }), 2), js_arr(Vs({ N((-0.45f)), N(0.02f) }), 2), js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2) }), 27); }
static __attribute__((noinline)) V part47(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.35f)), N((float)(0)) }), 2), js_arr(Vs({ N((-0.335f)), N((-0.07f)) }), 2), js_arr(Vs({ N((-0.3f)), N((-0.13f)) }), 2), js_arr(Vs({ N((-0.25f)), N((-0.18f)) }), 2), js_arr(Vs({ N((-0.19f)), N((-0.213f)) }), 2), js_arr(Vs({ N((-0.125f)), N((-0.23f)) }), 2), js_arr(Vs({ N((-0.06f)), N((-0.236f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27); }
static __attribute__((noinline)) V part48(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.303f)), N((-0.185f)) }), 2), js_arr(Vs({ N((-0.289f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.274f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.17f)), N((-1.147f)) }), 2), js_arr(Vs({ N((-0.067f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.059f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.052f)), N((-0.215f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27); }
static __attribute__((noinline)) V part49(void) { return js_objlit(KT[37], Vs({ part46(), part47(), part48(), js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N(0.081f), N((-0.007f)) }), 2), js_arr(Vs({ N(0.111f), N(0.141f) }), 2) }), 2), js_arr(Vs({ js_arr(Vs({ N(0.259f), N(0.052f) }), 2), js_arr(Vs({ N(0.259f), N(0.185f) }), 2) }), 2) }), 2), N(0.115f), N(1.36f) }), 6); }
static __attribute__((noinline)) V part50(void) { return js_objlit(KT[43], Vs({ N((-0.76f)), N((float)(23)), N((float)(3)), N((float)(350)), N(1.4f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.785f), N(0.2f) }), 3), js_arr(Vs({ N((-0.37f)), N(0.72f), N(0.15f) }), 3), js_arr(Vs({ N(0.39f), N(0.7f), N(0.18f) }), 3) }), 3), js_arr(Vs({ N(0.24f), N(0.55f), N((float)(1)) }), 3), js_objlit(KT[39], Vs({ js_arr(Vs({ N(0.3f), N(0.06f), N(0.8f) }), 3), js_arr(Vs({ N((-0.42f)), N(0.06f), N(0.84f), N((float)(20)) }), 4), N((float)(22)) }), 3), js_arr(Vs({ N((float)(0)), N(0.12f), N(0.7f), N((float)(24)) }), 4), js_objlit(KT[40], Vs({ js_arr(Vs({ N((float)(0)), N((-0.42f)), N(0.24f) }), 3), js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.07f)) }), 2), js_arr(Vs({ N((-0.54f)), N(0.34f) }), 2) }), 2), js_arr(Vs({ N(0.03f), N((-0.03f)), N(0.56f), N((float)(19)) }), 4), js_arr(Vs({ N(0.03f), N(0.38f), N(0.56f), N((float)(19)) }), 4), js_arr(Vs({ N(0.66f), N(0.12f), N(0.34f), N((float)(21)) }), 4), N((-0.24f)), N(0.23f), N((float)(13)), N(0.32f) }), 9), js_objlit(KT[41], Vs({ js_arr(Vs({ N((-0.27f)), N((-0.1f)), N(0.46f) }), 3), js_arr(Vs({ N(0.57f), N((-0.1f)), N(0.7f), N((float)(19)) }), 4), js_arr(Vs({ N((float)(0)), N(0.56f) }), 2) }), 3), js_objlit(KT[42], Vs({ N(1.5f), N(0.15f), N(0.17f), N(0.34f), N(0.09f) }), 5) }), 12); }
/* the script avatar-shared.js */
static void s2(void) {
set(js_global("window"), W[6], js_objlit(KT[0], Vs({ S(W[0]), S(W[1]), S(W[2]) }), 3), &C[0]);
set(js_global("window"), W[52], js_objlit(KT[6], Vs({ js_objlit(KT[5], Vs({ js_objlit(KT[4], Vs({ S(W[7]), js_arr(nullptr, 0), js_objlit(KT[3], Vs({ S(W[8]), S(W[9]), S(W[10]), S(W[11]), S(W[12]), S(W[13]), js_objlit(KT[1], Vs({ S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]) }), 9), js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[32]), S(W[33]) }), 2), js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2), js_arr(Vs({ S(W[39]), S(W[28]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2) }), 6) }), 8) }), 3) }), 1) }), 1), &C[1]);
set(js_global("window"), W[221], js_objlit(KT[44], Vs({ js_objlit(KT[7], Vs({ N((-0.86f)), N(0.122f), N(0.072f), N(0.52f), N(0.115f), N((-0.725f)), N(0.076f), N(1.82f), N((-2.455f)), js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4), N(0.595f), N(0.146f), N(0.074f), N((-0.76f)), js_arr(Vs({ N((-0.27f)), N(0.33f) }), 2), N(0.2f), N((float)(360)), N(0.5f), js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2), N(0.07f), N(0.068f), N(0.2f), N(1.8f), N((float)(4)) }), 24), part2(), js_objlit(KT[28], Vs({ N((-1.25f)), N(0.12f), N(0.8f), N(1.02f), js_arr(Vs({ N(0.08f), N(0.19f) }), 2), N(0.87f), N(0.8f), N((float)(160)), N((float)(200)), N((float)(1500)), N((float)(280)) }), 11), js_objlit(KT[36], Vs({ js_arr(Vs({ S(W[158]), S(W[159]), S(W[160]), S(W[161]), S(W[162]) }), 5), js_objlit(KT[29], Vs({ N((-2.4f)), N(0.1f), js_arr(Vs({ NUL_(), NUL_(), N(0.17f), N(1.52f), N(1.55f), N(1.6f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.6f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.63f), N(1.57f), N(1.55f), N(1.5f), NUL_(), NUL_(), NUL_() }), 49), js_arr(Vs({ NUL_(), NUL_(), N(0.8f), N(0.72f), N(0.68f), N(0.72f), N(1.07f), N((float)(1)), N(0.93f), N(0.95f), N(1.18f), N(1.13f), N((float)(1)), N((float)(1)), N(0.97f), N(0.95f), N(0.93f), N(0.85f), N(0.8f), N(0.7f), N(0.57f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(0.63f), N(0.72f), N(0.82f), N(0.88f), N(0.93f), N(0.95f), N(0.97f), N((float)(1)), N((float)(1)), N(1.18f), N(0.97f), N(0.95f), N(0.93f), N(1.02f), N(1.1f), N(0.7f), N(0.7f), N(0.75f), N(0.78f), NUL_(), NUL_() }), 49), js_arr(Vs({ N(4.4f), N(4.35f), N(4.25f), N(4.13f), N(5.3f), N(5.25f), N(5.2f), N(5.15f), N(5.08f), N(4.97f), N(4.85f), N(4.7f), N(4.4f), N(4.45f), N(4.63f), N(4.8f), N(5.08f), N(5.78f), N(5.67f), N(5.58f), N(5.42f), N(5.2f), N(4.55f), N(4.63f), N(4.7f), N(4.78f), N(4.88f), N(4.97f), N(5.1f), N(5.22f), N(5.38f), N(5.58f), N(5.85f), N(5.7f), N(4.53f), N(4.58f), N(4.63f), N(4.67f), N(4.72f), N(4.8f), N(4.85f), N(4.92f), N(5.03f), N(5.1f), N(5.2f), N(5.33f), N(5.45f), N(4.15f), N(4.17f) }), 49), js_arr(Vs({ N(3.67f), N(3.75f), N(3.83f), N(3.9f), N(3.95f), N(4.03f), N(4.08f), N(4.13f), N(4.17f), N(4.2f), N(4.25f), N(4.28f), N(4.33f), N(4.35f), N(4.38f), N(4.4f), N(4.42f), N(4.45f), N(4.45f), N(4.47f), N(4.47f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.47f), N(4.47f), N(4.45f), N(4.42f), N(4.4f), N(4.4f), N(4.38f), N(4.35f), N(4.3f), N(4.28f), N(4.25f), N(4.2f), N(4.15f), N(4.1f), N(4.05f), N((float)(4)), N(3.95f), N(3.88f), N(3.83f), N(3.73f), N(3.65f) }), 49), js_arr(Vs({ N(1.55f), N(1.65f), N(1.75f), N(1.85f), N(1.93f), N((float)(2)), N(2.05f), N(2.1f), N(2.15f), N(2.2f), N(2.25f), N(2.28f), N(2.33f), N(2.35f), N(2.38f), N(2.4f), N(2.42f), N(2.45f), N(2.45f), N(2.48f), N(2.48f), N(2.5f), N(2.55f), N(2.65f), N(2.67f), N(2.63f), N(2.5f), N(2.5f), N(2.48f), N(2.48f), N(2.45f), N(2.45f), N(2.42f), N(2.4f), N(2.38f), N(2.35f), N(2.3f), N(2.28f), N(2.22f), N(2.2f), N(2.15f), N(2.1f), N(2.05f), N(1.97f), N(1.9f), N(1.82f), N(1.72f), N(1.62f), N(1.5f) }), 49) }), 7), N((float)(21)), N(0.17f), N((float)(126)), N(0.5f), N(4.52f), N(5.95f), N(0.95f), N(0.24f), js_objlit(KT[30], Vs({ N(3.5f), N(2.8f), N(1.95f), N(1.55f), N(2.7f), N(2.95f), N(0.5f) }), 7), js_objlit(KT[31], Vs({ N(3.05f), N(0.22f), N(2.55f), N(2.4f) }), 4), js_objlit(KT[32], Vs({ N(4.56f), N(3.9f), N(3.1f), N(3.62f) }), 4), part44() }), 14), part49(), js_objlit(KT[38], Vs({ N((float)(150)), N((float)(8)), N(0.18f), N((float)(5)), N((float)(13)), N((float)(200)), N((float)((-130))), N((float)((-153))), N((float)(11)), N((float)(22)) }), 10), part50() }), 7), &C[2]);

}
/* self, circle-face.js:13 */
static V b9(V *E, float dt_56, V can_57) {
if ((!tru(can_57) || !tru(get(js_call(E[0].o->v[0], 0, nullptr), W[79], &C[3])))) { set(E[1].o->v[0], W[92], val((-1)), &C[4]);
set(E[1].o->v[0], W[193], val(0), &C[5]);
return UNDEF; }
({ V t_303 = E[1].o->v[0];  auto t_305 = js_add(get(t_303, W[222], &C[6]), (dt_56 * (float)(1000))); set(t_303, W[222], t_305, &C[6]); (void)0; });
if ((tru(get(E[1].o->v[0], W[193], &C[7])) && ((num(get(E[1].o->v[0], W[222], &C[8])) < num(get(E[1].o->v[0], W[193], &C[9])))))) { return UNDEF; }
if ((tru(get(E[1].o->v[0], W[193], &C[10])) && ((num(get(E[1].o->v[0], W[92], &C[11])) < (float)(0))))) { float r_58 = js_random(); (void)r_58;
set(E[1].o->v[0], W[92], val(0), &C[12]);
while ((((num(get(E[1].o->v[0], W[92], &C[13])) < (js_len(get(E[2].o->v[0], W[119], &C[14])) - (float)(1)))) && ((r_58 >= num(idx(idx(get(E[2].o->v[0], W[119], &C[15]), get(E[1].o->v[0], W[92], &C[16])), 0)))))) { r_58 -= num(idx(idx(get(E[2].o->v[0], W[119], &C[17]), ({ V t_306 = E[1].o->v[0];  float t_308 = num(get(t_306, W[92], &C[18])); set(t_306, W[92], N(t_308 + 1), &C[18]); t_308; })), 0)); } } else { set(E[1].o->v[0], W[92], val((-1)), &C[19]); }
set(E[1].o->v[0], W[222], val(0), &C[20]);
set(E[1].o->v[0], W[193], js_call(E[3].o->v[0], 1, Vs({ (((num(get(E[1].o->v[0], W[92], &C[21])) < (float)(0))) ? get(E[2].o->v[0], W[120], &C[22]) : get(E[2].o->v[0], W[121], &C[23])) })), &C[24]);
return UNDEF;
}
static V w9(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b9(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* place, circle-face.js:29 */
static V b23(V *E, V h_72, float k_73, V worn_74) {
V on_75 = (tru(worn_74) ? js_call(E[0].o->v[0], 0, nullptr) : js_arr(nullptr, 0)); (void)on_75;
V a_76 = js_call(E[1].o->v[0], 2, Vs({ h_72, on_75 })); (void)a_76;
V b_77 = js_call(E[2].o->v[0], 2, Vs({ h_72, on_75 })); (void)b_77;
float e_78 = mn(num(get(E[3].o->v[0], W[125], &C[25])), (num((tru(js_len(on_75)) ? get(E[4].o->v[0], W[126], &C[26]) : get(E[3].o->v[0], W[126], &C[27]))) / num(js_add(a_76, b_77)))); (void)e_78;
return js_objlit(KT[45], Vs({ N((e_78 * k_73)), N((mx(num(get(E[3].o->v[0], W[134], &C[28])), num(js_add(get(E[3].o->v[0], W[135], &C[29]), (num(a_76) * e_78)))) * k_73)) }), 2);
return UNDEF;
}
static V w23(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b23(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* a function, circle-face.js:41 */
static V b29(V *E, V p_107, float j_108) {
V t_309 = js_call(E[0], 2, Vs({ N((num(E[1]) * num(idx(p_107, 0)))), idx(p_107, 1) })); V X_109 = idx(t_309, 0); (void)X_109; V Y_110 = idx(t_309, 1); (void)Y_110;
float r_111 = (num(js_call(E[2].o->v[0], 3, Vs({ idx(get(E[3], W[94], &C[38]), 0), idx(get(E[3], W[94], &C[39]), 1), N((j_108 / (float)(36))) }))) * num(E[4])); (void)r_111;
(void)js_mcall(E[5], W[226], M_moveTo, 2, Vs({ js_add(X_109, r_111), Y_110 }));
(void)js_mcall(E[5], W[227], M_arc, 5, Vs({ X_109, Y_110, N(r_111), N((float)(0)), E[6].o->v[0] }));
return UNDEF;
}
static V w29(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b29(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-face.js:38 */
static V b28(V *E, float q_99, V i_100) {
V X_101 = js_call(E[0].o->v[0], 3, Vs({ N(sinf(q_99)), N((q_99 * 0.95f)), E[1] })); (void)X_101;
V m_102 = js_arr(Vs({ X_101, N(mx((-sqrtf(mx((float)(0), ((float)(1) - (num(X_101) * num(X_101)))))), num(js_call(E[2], 1, Vs({ X_101 }))))) }), 2); (void)m_102;
float l_103 = (num(((tru(E[3])) ? js_add(idx(get(E[4], W[27], &C[35]), i_100), get(E[4], W[96], &C[36])) : idx(get(E[4], W[93], &C[37]), i_100))) * num(E[5])); (void)l_103;
V d_104 = ((tru(E[3])) ? js_arr(Vs({ N(((0.05f + (0.35f * q_99)) * l_103)), N((0.95f * l_103)) }), 2) : js_arr(Vs({ N((sinf(q_99) * l_103)), N(((-cosf(q_99)) * l_103)) }), 2)); (void)d_104;
V a_105 = js_arr(Vs({ js_add(idx(m_102, 0), (num(idx(d_104, 0)) * 0.75f)), js_add(idx(m_102, 1), (num(idx(d_104, 1)) * 0.75f)) }), 2); (void)a_105;
V line_106 = js_call(E[6].o->v[0], 2, Vs({ js_arr(Vs({ m_102, a_105, js_arr(Vs({ js_add(js_add(idx(a_105, 0), (num(idx(d_104, 0)) * 0.05f)), (((tru(E[3])) ? 0.15f : 0.3f) * l_103)), N((num(js_add(idx(a_105, 1), (num(idx(d_104, 1)) * 0.05f))) - (((tru(E[3])) ? (float)(0) : 0.25f) * l_103))) }), 2) }), 3), N((float)(36)) })); (void)line_106;
(void)js_mcall(E[7], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(line_106, W[224], M_forEach, 1, Vs({ js_fn(w29, Vs({ E[8], val(num(E[9])), O(E[0].o), E[4], val(num(E[10])), E[7], O(E[11].o) }), 7) }));
(void)js_mcall(E[7], W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w28(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b28(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lashes, circle-face.js:35 */
static V b27(V *E, V x_88, V at_89, float e_90, float u_91, V shut_92, V lidY_93, V grow_94) {
V LASH_95 = get(E[0].o->v[0], W[77], &C[30]); (void)LASH_95;
float s_96 = mx((float)(0), mn((float)(1), ((num(shut_92) - num(idx(get(LASH_95, W[95], &C[31]), 0))) / (num(idx(get(LASH_95, W[95], &C[32]), 1)) - num(idx(get(LASH_95, W[95], &C[33]), 0)))))); (void)s_96;
bool down_97 = (s_96 > 0.5f); (void)down_97;
float k_98 = (fabsf((((float)(2) * s_96) - (float)(1))) * mx((float)(0), num(grow_94))); (void)k_98;
if (((k_98 < 0.08f))) { return UNDEF; }
(void)js_mcall(get(LASH_95, W[92], &C[34]), W[224], M_forEach, 1, Vs({ js_fn(w28, Vs({ O(E[1].o), shut_92, lidY_93, val(down_97), LASH_95, val(k_98), O(E[2].o), x_88, at_89, val(u_91), val(e_90), O(E[3].o) }), 12) }));
return UNDEF;
}
static V w27(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b27(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* arc, circle-face.js:47 */
static V b31(V *E, float d_121, V back_122) {
float r_123 = (((num(E[0]) * num(E[0])) + (d_121 * d_121)) / ((float)(2) * d_121)); (void)r_123;
float a_124 = atan2f(num(E[0]), (r_123 - d_121)); (void)a_124;
(void)js_mcall(E[1], W[227], M_arc, 6, Vs({ E[2], N((((num(E[3]) - num(E[4])) + d_121) - r_123)), N(r_123), N(((3.14159265f / (float)(2)) + (tru(back_122) ? (-a_124) : a_124))), N(((3.14159265f / (float)(2)) + (tru(back_122) ? a_124 : (-a_124)))), B((!tru(back_122))) }));
return UNDEF;
}
static V w31(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b31(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* smile, circle-face.js:46 */
static V b30(V g_112, V x_113, float y_114, float w_115, V s_116, V o_117, V line_118, V ink_119) {
V arc_120 = js_fn(w31, Vs({ val(w_115), g_112, x_113, val(y_114), s_116 }), 5); (void)arc_120;
(void)js_mcall(g_112, W[228], M_save, 0, nullptr);
set(g_112, W[231], ({ auto t_310 = S(W[229]); set(g_112, W[230], t_310, &C[40]); t_310; }), &C[41]);
set(g_112, W[232], line_118, &C[42]);
set(g_112, W[234], ({ auto t_311 = ink_119; set(g_112, W[233], t_311, &C[43]); t_311; }), &C[44]);
(void)js_mcall(g_112, W[225], M_beginPath, 0, nullptr);
(void)js_call(arc_120, 1, Vs({ s_116 }));
if (((num(o_117) > (0.02f * w_115)))) { (void)js_call(arc_120, 2, Vs({ js_add(s_116, o_117), B(true) }));
(void)js_mcall(g_112, W[235], M_closePath, 0, nullptr);
(void)js_mcall(g_112, W[167], M_fill, 0, nullptr); }
(void)js_mcall(g_112, W[236], M_stroke, 0, nullptr);
(void)js_mcall(g_112, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w30(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b30((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* a function, circle-face.js:53 */
static V b33(V *E, V q_142, V i_143) {
if (tru(i_143)) { (void)({ V t_315 = E[0]; V t_316 = ({ V t_317 = js_arr(nullptr, 0); js_push_all(t_317, q_142); t_317; }); js_mcall(t_315, W[241], M_lineTo, t_316.o->n, t_316.o->v); }); } else { (void)({ V t_318 = E[0]; V t_319 = ({ V t_320 = js_arr(nullptr, 0); js_push_all(t_320, q_142); t_320; }); js_mcall(t_318, W[226], M_moveTo, t_319.o->n, t_319.o->v); }); }
return UNDEF;
}
static V w33(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b33(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:53 */
static V b34(V *E, V q_144) {
return ({ V t_321 = E[0]; V t_322 = ({ V t_323 = js_arr(nullptr, 0); js_push_all(t_323, q_144); t_323; }); js_mcall(t_321, W[241], M_lineTo, t_322.o->n, t_322.o->v); });
}
static V w34(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b34(E, (n > 0 ? A[0] : UNDEF))); }
/* mouth, circle-face.js:50 */
static V b32(V *E, V x_125, V cx_126, V cy_127, float e_128, V p_129, V ink_130, V back_131, V w_132) {
if (w_132.t == T_UNDEF) w_132 = get(get(E[0].o->v[0], W[79], &C[45]), W[87], &C[46]); V T_133 = js_arr(nullptr, 0); (void)T_133;
V B_134 = js_arr(nullptr, 0); (void)B_134;
V wave_135 = ({ auto t_312 = get(p_129, W[108], &C[47]); tru(t_312) ? t_312 : N((float)(0)); }); (void)wave_135;
V tm_136 = ({ auto t_313 = get(p_129, W[238], &C[48]); tru(t_313) ? t_313 : N((float)(0)); }); (void)tm_136;
{ int i_137 = 0; (void)i_137; for (; ((i_137 <= 28)); i_137++) { float t_138 = (((float)(i_137) / (float)(14)) - (float)(1)); (void)t_138;
float b_139 = (((num(get(p_129, W[103], &C[49])) * num(get(get(E[0].o->v[0], W[79], &C[50]), W[98], &C[51]))) * (0.5f - (t_138 * t_138))) + (((num(wave_135) * sinf(((t_138 * (float)(8)) + (num(tm_136) * (float)(9))))) * ((float)(1) - (t_138 * t_138))) * (0.6f + (0.4f * sinf((num(tm_136) * 5.3f)))))); (void)b_139;
float o_140 = (num(get(p_129, W[104], &C[52])) * sqrtf(((float)(1) - (t_138 * t_138)))); (void)o_140;
V X_141 = js_add(cx_126, (num(js_add((t_138 * num(get(p_129, W[102], &C[53]))), get(p_129, W[111], &C[54]))) * e_128)); (void)X_141;
(void)js_mcall(T_133, W[239], M_push, 1, Vs({ js_arr(Vs({ X_141, js_add(cy_127, ((b_139 - (o_140 * num(get(get(E[0].o->v[0], W[79], &C[55]), W[99], &C[56])))) * e_128)) }), 2) }));
(void)js_mcall(B_134, W[240], M_unshift, 1, Vs({ js_arr(Vs({ X_141, js_add(cy_127, ((b_139 + o_140) * e_128)) }), 2) })); } }
(void)js_mcall(x_125, W[228], M_save, 0, nullptr);
set(x_125, W[231], ({ auto t_314 = S(W[229]); set(x_125, W[230], t_314, &C[57]); t_314; }), &C[58]);
(void)js_mcall(x_125, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(T_133, W[224], M_forEach, 1, Vs({ js_fn(w33, Vs({ x_125 }), 1) }));
if (((num(get(p_129, W[104], &C[59])) > 0.02f))) { (void)js_mcall(B_134, W[224], M_forEach, 1, Vs({ js_fn(w34, Vs({ x_125 }), 1) }));
(void)js_mcall(x_125, W[235], M_closePath, 0, nullptr);
set(x_125, W[233], back_131, &C[60]);
(void)js_mcall(x_125, W[167], M_fill, 0, nullptr); }
set(x_125, W[232], val((num(w_132) * e_128)), &C[61]);
set(x_125, W[234], ink_130, &C[62]);
(void)js_mcall(x_125, W[236], M_stroke, 0, nullptr);
(void)js_mcall(x_125, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w32(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b32(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* at, circle-face.js:60 */
static V b36(V *E, V ex_161, float u_162, float v_163) {
return js_arr(Vs({ js_add(ex_161, (u_162 * num(E[0]))), js_add(E[1], (v_163 * num(E[0]))) }), 2);
}
static V w36(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b36(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* line, circle-face.js:60 */
static V b37(V *E, float w_164, V path_165) {
(void)js_mcall(E[0], W[225], M_beginPath, 0, nullptr);
(void)js_call(path_165, 0, nullptr);
set(E[0], W[232], val((w_164 * num(E[1]))), &C[65]);
set(E[0], W[234], E[2], &C[66]);
(void)js_mcall(E[0], W[236], M_stroke, 0, nullptr);
return UNDEF;
}
static V w37(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b37(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lidY, circle-face.js:64 */
static V b38(V *E, float q_173) {
return js_add(E[0], ((num(E[1]) - num(E[0])) * powr((q_173 / num(get(E[2].o->v[0], W[151], &C[79]))), (float)(2))));
}
static V w38(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b38(E, (n > 0 ? num(A[0]) : NAN))); }
/* edge, circle-face.js:70 */
static V b39(V *E, float w_176) {
{ int i_177 = (-20); (void)i_177; for (; ((i_177 <= 20)); i_177++) { float q_178 = (((float)(i_177) / (float)(20)) * w_176); (void)q_178;
V a_179 = js_call(E[0], 3, Vs({ E[1], N(q_178), js_call(E[2], 1, Vs({ N(q_178) })) })); (void)a_179;
if ((((float)(i_177) == (float)((-20))))) { (void)({ V t_337 = E[3]; V t_338 = ({ V t_339 = js_arr(nullptr, 0); js_push_all(t_339, a_179); t_339; }); js_mcall(t_337, W[226], M_moveTo, t_338.o->n, t_338.o->v); }); } else { (void)({ V t_340 = E[3]; V t_341 = ({ V t_342 = js_arr(nullptr, 0); js_push_all(t_342, a_179); t_342; }); js_mcall(t_340, W[241], M_lineTo, t_341.o->n, t_341.o->v); }); } } }
return UNDEF;
}
static V w39(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b39(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:77 */
static V b40(V *E, V a_183, V b_184) {
return js_call(E[0], 3, Vs({ E[1], a_183, b_184 }));
}
static V w40(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b40(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:79 */
static V b41(V *E) {
(void)({ V t_361 = E[0]; V t_362 = ({ V t_363 = js_arr(nullptr, 0); js_push_all(t_363, js_call(E[1], 3, Vs({ E[2], N(((-num(E[3])) * num(get(E[4], W[83], &C[133])))), N((num(E[5]) + num(E[6]))) }))); t_363; }); js_mcall(t_361, W[226], M_moveTo, t_362.o->n, t_362.o->v); });
(void)({ V t_364 = E[0]; V t_365 = ({ V t_366 = js_arr(nullptr, 0); js_push_all(t_366, js_call(E[1], 3, Vs({ E[2], N((float)(0)), N(((num(E[5]) - num(get(E[4], W[85], &C[134]))) + ((num(E[6]) + num(E[7])) / (float)(3)))) }))); js_push_all(t_366, js_call(E[1], 3, Vs({ E[2], N((num(E[3]) * num(get(E[4], W[84], &C[135])))), js_add(js_add(num(E[5]), get(E[4], W[86], &C[136])), num(E[7])) }))); t_366; }); js_mcall(t_364, W[252], M_quadraticCurveTo, t_365.o->n, t_365.o->v); });
return UNDEF;
}
static V w41(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b41(E)); }
/* draw, circle-face.js:57 */
static V b35(V *E, V x_145, V cx_146, V cy_147, V e_148, V p_149, V h_150, V ink_151, V dark_152, V back_153) {
if (tru(js_call(E[0].o->v[0], 0, nullptr))) { return UNDEF; }
if (tru(js_call(E[1].o->v[0], 0, nullptr))) { (void)js_mcall(js_global("window"), W[242], M_none, 6, Vs({ x_145, js_mcall(E[2], W[243], M_none, 0, nullptr), cx_146, cy_147, e_148, ink_151 }));
return UNDEF; }
(void)js_mcall(x_145, W[228], M_save, 0, nullptr);
set(x_145, W[231], ({ auto t_324 = S(W[229]); set(x_145, W[230], t_324, &C[63]); t_324; }), &C[64]);
bool day_154 = (num(js_call(E[3].o->v[0], 1, Vs({ dark_152 }))) > num(js_call(E[3].o->v[0], 1, Vs({ ink_151 })))); (void)day_154;
V eye_155 = ((day_154) ? dark_152 : ink_151); (void)eye_155;
V pupil_156 = ((day_154) ? ink_151 : dark_152); (void)pupil_156;
V at_157 = js_fn(w36, Vs({ e_148, cy_147 }), 2); (void)at_157;
V line_158 = js_fn(w37, Vs({ x_145, e_148, ink_151 }), 3); (void)line_158;
V its_159 = (tru(get(E[2], W[244], &C[67])) ? js_mcall(E[2], W[244], M_none, 0, nullptr) : NUL_()); (void)its_159;
V alone_160 = ({ auto t_325 = ({ auto t_326 = ({ auto t_327 = ({ auto t_328 = ({ auto t_329 = ({ auto t_330 = back_153; tru(t_330) ? B(!eq(get(E[2], W[136], &C[68]), B(false))) : t_330; }); tru(t_329) ? B((!tru(get(h_150, W[76], &C[69])))) : t_329; }); tru(t_328) ? B((!tru(get(h_150, W[77], &C[70])))) : t_328; }); tru(t_327) ? B((!tru(get(h_150, W[80], &C[71])))) : t_327; }); tru(t_326) ? B((!tru(get(h_150, W[79], &C[72])))) : t_326; }); tru(t_325) ? B((!tru(js_len(js_call(E[4].o->v[0], 0, nullptr))))) : t_325; }); (void)alone_160;
{ V l_331 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_331.t != T_OBJ || l_331.o->kind != K_ARR) js_bad("for of"); else for (int i_332 = 0; i_332 < l_331.o->n; i_332++) { V u_166 = l_331.o->v[i_332]; (void)u_166; { V t_167 = (((num(u_166) < (float)(0))) ? get(p_149, W[245], &C[73]) : get(p_149, W[246], &C[74])); (void)t_167;
float shut_168 = ((num(t_167) * num(t_167)) * ((float)(3) - ((float)(2) * num(t_167)))); (void)shut_168;
V side_169 = js_call(E[5].o->v[0], 3, Vs({ get(E[6].o->v[0], W[148], &C[75]), get(E[6].o->v[0], W[149], &C[76]), N(shut_168) })); (void)side_169;
V mid_170 = js_call(E[5].o->v[0], 3, Vs({ get(E[6].o->v[0], W[148], &C[77]), get(E[6].o->v[0], W[150], &C[78]), N(shut_168) })); (void)mid_170;
V lidY_171 = js_fn(w38, Vs({ mid_170, side_169, O(E[6].o) }), 3); (void)lidY_171;
V ex_172 = js_add(cx_146, ((num(u_166) * num(get(E[7].o->v[0], W[28], &C[80]))) * num(e_148))); (void)ex_172;
if (tru(alone_160)) { (void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[227], M_arc, 5, Vs({ ex_172, cy_147, e_148, N((float)(0)), E[8].o->v[0] }));
set(x_145, W[232], val((((float)(2) * num(get(E[7].o->v[0], W[136], &C[81]))) * num(e_148))), &C[82]);
set(x_145, W[234], back_153, &C[83]);
(void)js_mcall(x_145, W[236], M_stroke, 0, nullptr); }
if (tru(its_159)) { (void)js_mcall(E[2], W[78], M_none, 12, Vs({ x_145, its_159, u_166, ex_172, cy_147, e_148, N(shut_168), N(((num(get(p_149, W[109], &C[84])) * num(get(E[7].o->v[0], W[105], &C[85]))) / 0.28f)), N(((num(get(p_149, W[110], &C[86])) * num(get(E[7].o->v[0], W[105], &C[87]))) / 0.28f)), ink_151, dark_152, back_153 }));
continue; }
(void)js_mcall(x_145, W[228], M_save, 0, nullptr);
(void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[227], M_arc, 5, Vs({ ex_172, cy_147, e_148, N((float)(0)), E[8].o->v[0] }));
set(x_145, W[233], eye_155, &C[88]);
if (((shut_168 < 0.97f))) { (void)js_mcall(x_145, W[167], M_fill, 0, nullptr); }
(void)js_mcall(x_145, W[247], M_clip, 0, nullptr);
(void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)({ V t_334 = x_145; V t_335 = ({ V t_336 = js_arr(nullptr, 0); js_push_all(t_336, js_call(at_157, 3, Vs({ ex_172, N((num(get(p_149, W[109], &C[89])) * num(get(E[7].o->v[0], W[105], &C[90])))), N((num(get(p_149, W[110], &C[91])) * num(get(E[7].o->v[0], W[105], &C[92])))) }))); js_push(t_336, N((num(get(p_149, W[107], &C[93])) * num(e_148)))); js_push(t_336, N((float)(0))); js_push(t_336, E[8].o->v[0]); t_336; }); js_mcall(t_334, W[227], M_arc, t_335.o->n, t_335.o->v); });
set(x_145, W[233], pupil_156, &C[94]);
(void)js_mcall(x_145, W[167], M_fill, 0, nullptr);
if (((num(t_167) > (float)(0)))) { V edge_174 = js_fn(w39, Vs({ at_157, ex_172, lidY_171, x_145 }), 4); (void)edge_174;
float all_175 = ((shut_168 - num(get(E[6].o->v[0], W[153], &C[95]))) / ((float)(1) - num(get(E[6].o->v[0], W[153], &C[96])))); (void)all_175;
set(x_145, W[233], ({ auto t_343 = back_153; tru(t_343) ? t_343 : dark_152; }), &C[97]);
if (((all_175 > (float)(0)))) { (void)js_mcall(x_145, W[228], M_save, 0, nullptr);
({ V t_344 = x_145;  auto t_346 = (num(get(t_344, W[248], &C[98])) * all_175); set(t_344, W[248], val(t_346), &C[98]); (void)0; });
(void)js_mcall(x_145, W[249], M_fillRect, 4, Vs({ N((num(ex_172) - num(e_148))), N((num(cy_147) - num(e_148))), N(((float)(2) * num(e_148))), N(((float)(2) * num(e_148))) }));
(void)js_mcall(x_145, W[237], M_restore, 0, nullptr); }
(void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)js_call(edge_174, 1, Vs({ get(E[6].o->v[0], W[151], &C[99]) }));
(void)({ V t_347 = x_145; V t_348 = ({ V t_349 = js_arr(nullptr, 0); js_push_all(t_349, js_call(at_157, 3, Vs({ ex_172, N(1.1f), N((-1.1f)) }))); t_349; }); js_mcall(t_347, W[241], M_lineTo, t_348.o->n, t_348.o->v); });
(void)({ V t_350 = x_145; V t_351 = ({ V t_352 = js_arr(nullptr, 0); js_push_all(t_352, js_call(at_157, 3, Vs({ ex_172, N((-1.1f)), N((-1.1f)) }))); t_352; }); js_mcall(t_350, W[241], M_lineTo, t_351.o->n, t_351.o->v); });
(void)js_mcall(x_145, W[235], M_closePath, 0, nullptr);
(void)js_mcall(x_145, W[167], M_fill, 0, nullptr);
(void)js_mcall(x_145, W[228], M_save, 0, nullptr);
({ V t_353 = x_145;  auto t_355 = (num(get(t_353, W[248], &C[100])) * mn((float)(1), (shut_168 * (float)(4)))); set(t_353, W[248], val(t_355), &C[100]); (void)0; });
(void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)js_call(edge_174, 1, Vs({ get(E[6].o->v[0], W[152], &C[101]) }));
set(x_145, W[232], val((num(js_call(E[5].o->v[0], 3, Vs({ idx(get(E[6].o->v[0], W[96], &C[102]), 0), idx(get(E[6].o->v[0], W[96], &C[103]), 1), N(shut_168) }))) * num(e_148))), &C[104]);
set(x_145, W[234], ink_151, &C[105]);
(void)js_mcall(x_145, W[236], M_stroke, 0, nullptr);
(void)js_mcall(x_145, W[237], M_restore, 0, nullptr); }
(void)js_mcall(x_145, W[237], M_restore, 0, nullptr);
if ((((num(t_167) > 0.02f)) && ((num(side_169) > (float)((-1)))))) { float a_180 = asinf(num(js_call(E[9].o->v[0], 3, Vs({ side_169, N((float)((-1))), N((float)(1)) })))); (void)a_180;
(void)js_mcall(x_145, W[228], M_save, 0, nullptr);
set(x_145, W[234], ({ auto t_356 = back_153; tru(t_356) ? t_356 : dark_152; }), &C[106]);
set(x_145, W[232], val((0.047f * num(e_148))), &C[107]);
set(x_145, W[231], S(W[250]), &C[108]);
(void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[227], M_arc, 5, Vs({ ex_172, cy_147, js_add(e_148, (0.013f * num(e_148))), N((3.14159265f - a_180)), js_add(a_180, E[8].o->v[0]) }));
(void)js_mcall(x_145, W[236], M_stroke, 0, nullptr);
(void)js_mcall(x_145, W[237], M_restore, 0, nullptr); }
if (((day_154) && ((shut_168 < 0.97f)))) { float a_181 = asinf(num(js_call(E[9].o->v[0], 3, Vs({ side_169, N((float)((-1))), N((float)(1)) })))); (void)a_181;
float w_182 = mx(num(get(get(E[7].o->v[0], W[142], &C[109]), W[106], &C[110])), (num(get(get(E[7].o->v[0], W[142], &C[111]), W[96], &C[112])) * num(e_148))); (void)w_182;
(void)js_mcall(x_145, W[228], M_save, 0, nullptr);
set(x_145, W[231], S(W[250]), &C[113]);
(void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)({ V t_357 = x_145; V t_358 = ({ V t_359 = js_arr(nullptr, 0); js_push(t_359, ex_172); js_push(t_359, cy_147); js_push(t_359, N((num(e_148) - (w_182 / (float)(2))))); js_push_all(t_359, (((num(side_169) > (float)((-1)))) ? js_arr(Vs({ N(a_181), N((3.14159265f - a_181)) }), 2) : js_arr(Vs({ N((float)(0)), E[8].o->v[0] }), 2))); t_359; }); js_mcall(t_357, W[227], M_arc, t_358.o->n, t_358.o->v); });
set(x_145, W[232], val(w_182), &C[114]);
set(x_145, W[234], ink_151, &C[115]);
(void)js_mcall(x_145, W[236], M_stroke, 0, nullptr);
(void)js_mcall(x_145, W[237], M_restore, 0, nullptr); }
if (tru(get(h_150, W[77], &C[116]))) { set(x_145, W[233], ink_151, &C[117]);
(void)js_call(E[10].o->v[0], 7, Vs({ x_145, js_fn(w40, Vs({ at_157, ex_172 }), 2), e_148, u_166, N(shut_168), lidY_171, ({ auto t_360 = get(p_149, W[251], &C[118]); t_360.t > T_NULL ? t_360 : N((float)(1)); }) })); }
if (tru(get(h_150, W[76], &C[119]))) { V B_185 = get(E[7].o->v[0], W[76], &C[120]); (void)B_185;
float y_186 = ((num((tru(get(h_150, W[77], &C[121])) ? get(B_185, W[82], &C[122]) : get(B_185, W[81], &C[123]))) - (num((((num(u_166) < (float)(0))) ? get(p_149, W[100], &C[124]) : get(p_149, W[101], &C[125]))) * num(get(B_185, W[88], &C[126])))) + (((num(t_167) > 0.5f)) ? (num(get(B_185, W[91], &C[127])) * mn((float)(1), ((num(t_167) - 0.5f) * (float)(4)))) : (float)(0))); (void)y_186;
float i_187 = ((-num(get(p_149, W[112], &C[128]))) * num(get(B_185, W[89], &C[129]))); (void)i_187;
float o_188 = (num(get(p_149, W[112], &C[130])) * num(get(B_185, W[90], &C[131]))); (void)o_188;
(void)js_call(line_158, 2, Vs({ get(B_185, W[87], &C[132]), js_fn(w41, Vs({ x_145, at_157, ex_172, u_166, B_185, val(y_186), val(i_187), val(o_188) }), 8) })); } } } }
if (tru(get(h_150, W[80], &C[137]))) { V t_367 = js_call(at_157, 3, Vs({ cx_146, N((float)(0)), get(get(E[7].o->v[0], W[80], &C[138]), W[81], &C[139]) })); V X_189 = idx(t_367, 0); (void)X_189; V Y_190 = idx(t_367, 1); (void)Y_190;
set(x_145, W[233], ink_151, &C[140]);
(void)js_mcall(x_145, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(x_145, W[227], M_arc, 5, Vs({ X_189, Y_190, N(mx((float)(0), ((num(get(get(E[7].o->v[0], W[80], &C[141]), W[94], &C[142])) * num(e_148)) * num(({ auto t_368 = get(p_149, W[253], &C[143]); t_368.t > T_NULL ? t_368 : N((float)(1)); }))))), N((float)(0)), E[8].o->v[0] }));
(void)js_mcall(x_145, W[167], M_fill, 0, nullptr); }
if (tru(get(h_150, W[79], &C[144]))) { (void)js_call(E[11].o->v[0], 7, Vs({ x_145, cx_146, js_add(cy_147, (num((tru(get(h_150, W[80], &C[145])) ? get(get(E[7].o->v[0], W[79], &C[146]), W[97], &C[147]) : get(get(E[7].o->v[0], W[79], &C[148]), W[81], &C[149]))) * num(e_148))), e_148, p_149, ink_151, ({ auto t_369 = back_153; tru(t_369) ? t_369 : dark_152; }) })); }
(void)js_mcall(x_145, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w35(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b35(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* barFits, circle-face.js:89 */
static V b44(V *E, V x_194, V text_195, float room_196, V font_197, V k_198, V q_199, float h_200) {
float e_201 = (mn(num(get(E[0].o->v[0], W[125], &C[150])), (((num(get(E[0].o->v[0], W[126], &C[151])) * h_200) / (num(get(E[0].o->v[0], W[123], &C[152])) * num(k_198))) / num(js_call(E[1].o->v[0], 1, Vs({ q_199 }))))) * num(k_198)); (void)e_201;
{ V l_370 = js_arr(Vs({ get(E[0].o->v[0], W[129], &C[153]), N((num(get(E[0].o->v[0], W[129], &C[154])) - (float)(1))), N((num(get(E[0].o->v[0], W[129], &C[155])) - (float)(2))) }), 3); if (l_370.t != T_OBJ || l_370.o->kind != K_ARR) js_bad("for of"); else for (int i_371 = 0; i_371 < l_370.o->n; i_371++) { V px_202 = l_370.o->v[i_371]; (void)px_202; { set(x_194, W[254], js_call(font_197, 1, Vs({ px_202 })), &C[156]);
V w_203 = get(js_mcall(x_194, W[255], M_measureText, 1, Vs({ text_195 })), W[256], &C[157]); (void)w_203;
V fw_204 = js_call(E[2].o->v[0], 2, Vs({ N(e_201), k_198 })); (void)fw_204;
if (((num(js_add(js_add(fw_204, w_203), (num(get(E[0].o->v[0], W[128], &C[158])) * num(k_198)))) <= room_196))) { return js_objlit(KT[46], Vs({ px_202, w_203, N(e_201), js_add(js_add(fw_204, w_203), (num(get(E[0].o->v[0], W[128], &C[159])) * num(k_198))) }), 4); } } } }
return NUL_();
return UNDEF;
}
static V w44(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b44(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* pill, circle-face.js:93 */
static V b46(V *E) {
(void)js_mcall(E[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[258], M_roundRect, 5, Vs({ N(num(E[1])), N((num(E[2]) - (num(E[3]) / (float)(2)))), E[4], E[3], N((num(E[3]) / (float)(2))) }));
return UNDEF;
}
static V w46(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b46(E)); }
/* bar, circle-face.js:90 */
static bool b45(V *E, V x_205, float cx_206, V y_207, V h_208, V k_209, V open_210, V from_211, V p_212, V q_213, V text_214, V room_215, V font_216, V ink_217, V dark_218, V back_219) {
V f_220 = js_call(E[0].o->v[0], 7, Vs({ x_205, text_214, room_215, font_216, k_209, q_213, h_208 })); (void)f_220;
if (!tru(f_220)) { return (false); }
V e_221 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ get(from_211, W[223], &C[160]), get(f_220, W[223], &C[161]), open_210 })) : get(f_220, W[223], &C[162])); (void)e_221;
V fw_222 = js_call(E[2].o->v[0], 2, Vs({ e_221, k_209 })); (void)fw_222;
V w_223 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ js_add(fw_222, ((float)(6) * num(k_209))), get(f_220, W[257], &C[163]), open_210 })) : N((num(get(f_220, W[257], &C[164])) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_210 })))))); (void)w_223;
V hh_224 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ N(mn(num(h_208), ((num(js_call(E[3].o->v[0], 1, Vs({ q_213 }))) * num(e_221)) + ((float)(6) * num(k_209))))), h_208, open_210 })) : N((num(h_208) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_210 })))))); (void)hh_224;
V my_225 = (tru(from_211) ? js_call(E[1].o->v[0], 3, Vs({ get(from_211, W[81], &C[165]), y_207, open_210 })) : y_207); (void)my_225;
float L_226 = (cx_206 - (num(w_223) / (float)(2))); (void)L_226;
V a0_227 = get(x_205, W[248], &C[166]); (void)a0_227;
V pill_228 = js_fn(w46, Vs({ x_205, val(L_226), my_225, hh_224, w_223 }), 5); (void)pill_228;
float a_229 = (num(a0_227) * num(js_call(E[4].o->v[0], 1, Vs({ N((num(open_210) * 1.5f)) })))); (void)a_229;
(void)js_mcall(x_205, W[228], M_save, 0, nullptr);
set(x_205, W[248], val(a_229), &C[167]);
(void)js_call(pill_228, 0, nullptr);
set(x_205, W[233], back_219, &C[168]);
(void)js_mcall(x_205, W[167], M_fill, 0, nullptr);
set(x_205, W[234], ink_217, &C[169]);
set(x_205, W[232], val((num(get(E[5].o->v[0], W[96], &C[170])) * num(k_209))), &C[171]);
(void)js_call(pill_228, 0, nullptr);
(void)js_mcall(x_205, W[236], M_stroke, 0, nullptr);
(void)js_call(pill_228, 0, nullptr);
(void)js_mcall(x_205, W[247], M_clip, 0, nullptr);
set(x_205, W[248], val((num(a0_227) * num(js_call(E[4].o->v[0], 1, Vs({ N(((num(open_210) * (float)(2)) - (float)(1))) }))))), &C[172]);
set(x_205, W[233], ink_217, &C[173]);
set(x_205, W[254], js_call(font_216, 1, Vs({ get(f_220, W[109], &C[174]) })), &C[175]);
set(x_205, W[260], S(W[259]), &C[176]);
set(x_205, W[262], S(W[261]), &C[177]);
(void)js_mcall(x_205, W[263], M_fillText, 3, Vs({ text_214, js_add(js_add(L_226, fw_222), (num(get(E[5].o->v[0], W[57], &C[178])) * num(k_209))), js_add(my_225, 0.5f) }));
(void)js_mcall(x_205, W[237], M_restore, 0, nullptr);
if (!tru(from_211)) { (void)js_mcall(x_205, W[228], M_save, 0, nullptr);
set(x_205, W[248], val(a_229), &C[179]); }
(void)js_call(E[6].o->v[0], 9, Vs({ x_205, N(((L_226 + (num(fw_222) / (float)(2))) + (num(js_call(E[1].o->v[0], 3, Vs({ N((float)(3)), N((float)(4)), open_210 }))) * num(k_209)))), N((num(my_225) - (((num(js_call(E[7].o->v[0], 1, Vs({ q_213 }))) - num(js_call(E[8].o->v[0], 1, Vs({ q_213 })))) / (float)(2)) * num(e_221)))), e_221, p_212, q_213, ink_217, dark_218, back_219 }));
if (!tru(from_211)) { (void)js_mcall(x_205, W[237], M_restore, 0, nullptr); }
return (true);
return 0;
}
static V w45(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b45(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF), (n > 13 ? A[13] : UNDEF), (n > 14 ? A[14] : UNDEF))); }
/* pill, circle-face.js:103 */
static V b48(V *E, V l_250) {
(void)js_mcall(E[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[258], M_roundRect, 5, Vs({ N((num(E[1]) - (num(E[2]) / (float)(2)))), N((num(E[3]) - (num(E[4]) / (float)(2)))), l_250, N(num(E[4])), N((num(E[4]) / (float)(2))) }));
(void)js_mcall(E[0], W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w48(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b48(E, (n > 0 ? A[0] : UNDEF))); }
/* meter, circle-face.js:102 */
static V b47(V *E, V x_230, V cx_231, float y_232, float k_233, float a_234, V part_235, V p_236, V q_237, V text_238, V font_239, V ink_240, V dark_241, V back_242) {
float u_243 = ((k_233 * (float)(390)) / (float)(360)); (void)u_243;
float w_244 = (num(get(E[0].o->v[0], W[87], &C[180])) * u_243); (void)w_244;
float h_245 = (num(get(E[0].o->v[0], W[123], &C[181])) * u_243); (void)h_245;
float e_246 = (mn(num(get(E[0].o->v[0], W[195], &C[182])), (num(get(E[0].o->v[0], W[196], &C[183])) / num(js_call(E[1].o->v[0], 1, Vs({ q_237 }))))) * u_243); (void)e_246;
float by_247 = (y_232 - ((num(js_add(js_add((((num(get(E[0].o->v[0], W[194], &C[184])) - num(get(E[0].o->v[0], W[81], &C[185]))) - num(get(E[0].o->v[0], W[195], &C[186]))) + (num(get(E[0].o->v[0], W[123], &C[187])) / (float)(2))), get(E[0].o->v[0], W[57], &C[188])), get(E[0].o->v[0], W[129], &C[189]))) / (float)(2)) * u_243)); (void)by_247;
V a0_248 = get(x_230, W[248], &C[190]); (void)a0_248;
V pill_249 = js_fn(w48, Vs({ x_230, cx_231, val(w_244), val(by_247), val(h_245) }), 5); (void)pill_249;
(void)js_mcall(x_230, W[228], M_save, 0, nullptr);
set(x_230, W[233], ink_240, &C[191]);
set(x_230, W[248], val(((num(a0_248) * a_234) * num(get(E[0].o->v[0], W[192], &C[192])))), &C[193]);
(void)js_call(pill_249, 1, Vs({ N(w_244) }));
set(x_230, W[248], val((num(a0_248) * a_234)), &C[194]);
if (((num(part_235) > (float)(0)))) { (void)js_call(pill_249, 1, Vs({ N(mx(h_245, (w_244 * num(js_call(E[2].o->v[0], 1, Vs({ part_235 })))))) })); }
set(x_230, W[265], S(W[264]), &C[195]);
set(x_230, W[254], js_call(font_239, 1, Vs({ N(((num(get(E[0].o->v[0], W[129], &C[196])) * (float)(390)) / (float)(360))) })), &C[197]);
set(x_230, W[260], S(W[266]), &C[198]);
set(x_230, W[262], S(W[261]), &C[199]);
(void)js_mcall(x_230, W[263], M_fillText, 3, Vs({ text_238, cx_231, N((by_247 + (num(js_add(js_add((num(get(E[0].o->v[0], W[123], &C[200])) / (float)(2)), get(E[0].o->v[0], W[57], &C[201])), (num(get(E[0].o->v[0], W[129], &C[202])) * 0.6f))) * u_243))) }));
(void)js_call(E[3].o->v[0], 9, Vs({ x_230, cx_231, N(((by_247 + ((num(get(E[0].o->v[0], W[194], &C[203])) - num(get(E[0].o->v[0], W[81], &C[204]))) * u_243)) - (((num(js_call(E[4].o->v[0], 1, Vs({ q_237 }))) - num(js_call(E[5].o->v[0], 1, Vs({ q_237 })))) / (float)(2)) * e_246))), N(e_246), p_236, q_237, ink_240, dark_241, back_242 }));
(void)js_mcall(x_230, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w47(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b47(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF))); }
/* at, circle-face.js:115 */
static V b51(V *E, V p_375, V hair_273) {
V u_270 = idx(p_375, 0); (void)u_270; V v_271 = idx(p_375, 1); (void)v_271; V w_272 = idx(p_375, 2); (void)w_272; return (tru(hair_273) ? js_arr(Vs({ js_add(E[0], ((num(u_270) * (0.5f + (0.5f * num(E[1])))) * num(E[2]))), js_add(E[3], (((num(E[4].o->v[0]) - num(E[5])) + ((num(v_271) - num(E[4].o->v[0])) * num(E[1]))) * num(E[2]))) }), 2) : ((eq(w_272, N((float)(0)))) ? js_arr(Vs({ js_add(E[0], (num(u_270) * num(E[2]))), js_add(E[3], (num(v_271) * num(E[2]))) }), 2) : ((eq(w_272, N((float)(2)))) ? js_arr(Vs({ js_add(E[0], (num(u_270) * num(E[2]))), js_add(E[3], ((num(v_271) - num(E[6])) * num(E[2]))) }), 2) : js_arr(Vs({ js_add(E[0], (num(u_270) * num(E[7]))), js_add(E[8], (num(v_271) * num(E[7]))) }), 2))));
}
static V w51(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b51(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:117 */
static V b52(V p_380) {
V u_276 = idx(p_380, 0); (void)u_276; V v_277 = idx(p_380, 1); (void)v_277; V w_278 = idx(p_380, 2); (void)w_278; return js_arr(Vs({ N((-num(u_276))), v_277, w_278 }), 3);
}
static V w52(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b52((n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:119 */
static V b53(V *E, V q_280) {
return js_call(E[0], 2, Vs({ q_280, B(eq(get(E[1], W[171], &C[223]), S(W[161]))) }));
}
static V w53(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b53(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:119 */
static V b54(V *E, V r_281, V i_282) {
if (tru(i_282)) { (void)({ V t_385 = E[0]; V t_386 = ({ V t_387 = js_arr(nullptr, 0); js_push_all(t_387, r_281); t_387; }); js_mcall(t_385, W[241], M_lineTo, t_386.o->n, t_386.o->v); }); } else { (void)({ V t_388 = E[0]; V t_389 = ({ V t_390 = js_arr(nullptr, 0); js_push_all(t_390, r_281); t_390; }); js_mcall(t_388, W[226], M_moveTo, t_389.o->n, t_389.o->v); }); }
return UNDEF;
}
static V w54(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b54(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dress, circle-face.js:113 */
static V b50(V *E, V x_252, V cx_253, V y_254, float c_255, V on_256, V ink_257, V dark_258, V back_259, V ey_260, float e_261, V h_262, V raise_263, float grow_264) {
if (raise_263.t == T_UNDEF) raise_263 = N((float)(0)); V shown_265 = get(x_252, W[248], &C[205]); (void)shown_265;
V tone_266 = js_objlit(KT[47], Vs({ ink_257, ink_257, ({ auto t_373 = back_259; tru(t_373) ? t_373 : dark_258; }) }), 3); (void)tone_266;
V rest_267 = (tru(js_mcall(on_256, W[267], M_includes, 1, Vs({ S(W[160]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_262, on_256 })), raise_263) : N((float)(0))); (void)rest_267;
V all_268 = ((tru(js_mcall(on_256, W[267], M_includes, 1, Vs({ S(W[160]) }))) && (tru(js_mcall(on_256, W[267], M_includes, 1, Vs({ S(W[161]) }))) || tru(js_mcall(on_256, W[267], M_includes, 1, Vs({ S(W[159]) }))))) ? ({ V t_374 = js_arr(nullptr, 0); js_push_all(t_374, on_256); js_push(t_374, S(W[179])); js_push_all(t_374, (tru(js_mcall(on_256, W[267], M_includes, 1, Vs({ S(W[161]) }))) ? js_arr(Vs({ S(W[178]) }), 1) : js_arr(nullptr, 0))); t_374; }) : on_256); (void)all_268;
V at_269 = js_fn(w51, Vs({ cx_253, val(grow_264), val(e_261), ey_260, O(E[1].o), raise_263, rest_267, val(c_255), y_254 }), 9); (void)at_269;
(void)js_mcall(x_252, W[228], M_save, 0, nullptr);
set(x_252, W[231], ({ auto t_376 = S(W[229]); set(x_252, W[230], t_376, &C[206]); t_376; }), &C[207]);
{ V l_377 = get(E[2].o->v[0], W[188], &C[208]); if (l_377.t != T_OBJ || l_377.o->kind != K_ARR) js_bad("for of"); else for (int i_378 = 0; i_378 < l_377.o->n; i_378++) { V l_274 = l_377.o->v[i_378]; (void)l_274; { if ((!tru(js_mcall(all_268, W[267], M_includes, 1, Vs({ get(l_274, W[171], &C[209]) }))) || ((eq(get(l_274, W[171], &C[210]), S(W[161]))) && ((grow_264 < 0.03f))))) { continue; }
V flip_275 = js_mcall(get(l_274, W[175], &C[211]), W[268], M_map, 1, Vs({ js_fn(w52, nullptr, 0) })); (void)flip_275;
{ V l_381 = ((eq(get(l_274, W[173], &C[212]), S(W[176]))) ? js_arr(Vs({ js_mcall(get(l_274, W[175], &C[213]), W[269], M_concat, 1, Vs({ js_mcall(flip_275, W[270], M_reverse, 0, nullptr) })) }), 1) : ((eq(get(l_274, W[173], &C[214]), S(W[168]))) ? js_arr(Vs({ get(l_274, W[175], &C[215]), flip_275 }), 2) : js_arr(Vs({ get(l_274, W[175], &C[216]) }), 1))); if (l_381.t != T_OBJ || l_381.o->kind != K_ARR) js_bad("for of"); else for (int i_382 = 0; i_382 < l_381.o->n; i_382++) { V pts_279 = l_381.o->v[i_382]; (void)pts_279; { set(x_252, W[248], ((eq(get(l_274, W[174], &C[217]), S(W[180]))) ? N((num(shown_265) * num(get(E[2].o->v[0], W[180], &C[218])))) : shown_265), &C[219]);
set(x_252, W[233], ({ auto t_384 = idx(tone_266, get(l_274, W[174], &C[220])); set(x_252, W[234], t_384, &C[221]); t_384; }), &C[222]);
(void)js_mcall(x_252, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(js_mcall(pts_279, W[268], M_map, 1, Vs({ js_fn(w53, Vs({ at_269, l_274 }), 2) })), W[224], M_forEach, 1, Vs({ js_fn(w54, Vs({ x_252 }), 1) }));
if ((eq(get(l_274, W[172], &C[224]), S(W[96])))) { set(x_252, W[232], val((num(get(l_274, W[87], &C[225])) * e_261)), &C[226]);
(void)js_mcall(x_252, W[236], M_stroke, 0, nullptr);
continue; }
(void)js_mcall(x_252, W[235], M_closePath, 0, nullptr);
(void)js_mcall(x_252, W[167], M_fill, 0, nullptr);
if (tru(get(l_274, W[136], &C[227]))) { set(x_252, W[234], idx(tone_266, get(l_274, W[136], &C[228])), &C[229]);
set(x_252, W[232], val((num(get(E[2].o->v[0], W[136], &C[230])) * e_261)), &C[231]);
(void)js_mcall(x_252, W[236], M_stroke, 0, nullptr); } } } } } } }
(void)js_mcall(x_252, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w50(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b50(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? num(A[9]) : NAN), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 && A[12].t != T_UNDEF ? num(A[12]) : (float)(1)))); }
/* small, circle-face.js:128 */
static float b57(V *E, V x_295, V cx_296, V cy_297, float h_298, V ink_299, V dark_300) {
float r_301 = (h_298 * num(get(get(E[0].o->v[0], W[32], &C[232]), W[94], &C[233]))); (void)r_301;
(void)js_call(E[1].o->v[0], 9, Vs({ x_295, cx_296, cy_297, N(r_301), ({ V t_391 = js_objlit(nullptr, nullptr, 0); js_assign(t_391, E[2].o->v[0]); js_put(t_391, W[109], N((num(idx(get(get(E[0].o->v[0], W[32], &C[234]), W[105], &C[235]), 0)) / num(get(E[0].o->v[0], W[105], &C[236]))))); js_put(t_391, W[110], N((num(idx(get(get(E[0].o->v[0], W[32], &C[237]), W[105], &C[238]), 1)) / num(get(E[0].o->v[0], W[105], &C[239]))))); t_391; }), E[3].o->v[0], ink_299, dark_300, NUL_() }));
return (((float)(2) * num(js_add(get(E[0].o->v[0], W[28], &C[240]), (float)(1)))) * r_301);
return 0;
}
static V w57(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b57(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* mx, circle-face.js:7 */
static float b5(float a_48, float b_49, float t_50) {
return (a_48 + ((b_49 - a_48) * t_50));
}
static V w5(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b5((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* cl, circle-face.js:7 */
static float b6(V v_51, float a_52, float b_53) {
return mx(a_52, mn(b_53, num(v_51)));
}
static V w6(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b6((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* mood, circle-face.js:10 */
static V b7(V *E, V n_54) {
return ({ V t_393 = js_objlit(nullptr, nullptr, 0); js_assign(t_393, E[0].o->v[0]); js_assign(t_393, ((!tru(idx(E[1], n_54)) && ((num(get(E[2].o->v[0], W[92], &C[252])) >= (float)(0)))) ? idx(idx(get(E[3].o->v[0], W[119], &C[253]), get(E[2].o->v[0], W[92], &C[254])), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_393, ({ auto t_394 = idx(E[1], n_54); tru(t_394) ? t_394 : js_objlit(nullptr, nullptr, 0); })); t_393; });
}
static V w7(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b7(E, (n > 0 ? A[0] : UNDEF))); }
/* some, circle-face.js:12 */
static V b8(V q_55) {
return js_add(idx(q_55, 0), (js_random() * (num(idx(q_55, 1)) - num(idx(q_55, 0)))));
}
static V w8(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b8((n > 0 ? A[0] : UNDEF))); }
/* off, circle-face.js:18 */
static bool b10(V *E) {
return !!(tru(get(E[0], W[204], &C[255])) && tru(js_mcall(E[0], W[204], M_none, 0, nullptr)));
}
static V w10(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b10(E)); }
/* clock, circle-face.js:19 */
static bool b11(V *E) {
return !!(tru(get(E[0], W[243], &C[256])) && tru(js_mcall(E[0], W[243], M_none, 0, nullptr)));
}
static V w11(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b11(E)); }
/* has, circle-face.js:20 */
static V b12(V *E) {
bool on_59 = (!tru(js_call(E[0].o->v[0], 0, nullptr)) && !tru(js_call(E[1].o->v[0], 0, nullptr))); (void)on_59;
return js_objlit(KT[49], Vs({ ({ auto t_395 = B(on_59); tru(t_395) ? js_mcall(E[2], W[271], M_none, 1, Vs({ S(W[76]) })) : t_395; }), ({ auto t_396 = B(on_59); tru(t_396) ? js_mcall(E[2], W[271], M_none, 1, Vs({ S(W[77]) })) : t_396; }), ({ auto t_397 = B(on_59); tru(t_397) ? js_mcall(E[2], W[271], M_none, 1, Vs({ S(W[80]) })) : t_397; }), ({ auto t_398 = B(on_59); tru(t_398) ? js_mcall(E[2], W[271], M_none, 1, Vs({ S(W[79]) })) : t_398; }) }), 4);
return UNDEF;
}
static V w12(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b12(E)); }
/* a function, circle-face.js:21 */
static V b14(V *E, V q_60) {
return js_mcall(E[0], W[271], M_none, 1, Vs({ q_60 }));
}
static V w14(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b14(E, (n > 0 ? A[0] : UNDEF))); }
/* wears, circle-face.js:21 */
static V b13(V *E) {
return ((tru(js_call(E[0].o->v[0], 0, nullptr)) || tru(js_call(E[1].o->v[0], 0, nullptr))) ? js_arr(nullptr, 0) : js_mcall(get(E[2].o->v[0], W[181], &C[257]), W[272], M_filter, 1, Vs({ js_fn(w14, Vs({ E[3] }), 1) })));
}
static V w13(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b13(E)); }
/* seat, circle-face.js:23 */
static V b15(V *E, V h_61, V on_62) {
return idx(get(E[0].o->v[0], W[160], &C[258]), (tru(js_mcall(on_62, W[267], M_includes, 1, Vs({ S(W[161]) }))) ? S(W[161]) : (tru(get(h_61, W[76], &C[259])) ? S(W[76]) : (tru(get(h_61, W[77], &C[260])) ? S(W[77]) : S(W[78])))));
}
static V w15(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b15(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* up, circle-face.js:24 */
static V b16(V *E, V h_63, V on_64) {
return (tru(js_mcall(on_64, W[267], M_includes, 1, Vs({ S(W[160]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_63, on_64 })), get(get(E[1].o->v[0], W[160], &C[261]), W[164], &C[262])) : N(mx(mx(num(js_call(E[2].o->v[0], 1, Vs({ h_63 }))), num((tru(js_mcall(on_64, W[267], M_includes, 1, Vs({ S(W[159]) }))) ? get(E[1].o->v[0], W[183], &C[263]) : N((float)(0))))), num((tru(js_mcall(on_64, W[267], M_includes, 1, Vs({ S(W[161]) }))) ? get(E[1].o->v[0], W[161], &C[264]) : N((float)(0)))))));
}
static V w16(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b16(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* neck, circle-face.js:25 */
static V b17(V *E, V h_65) {
return (tru(get(h_65, W[79], &C[265])) ? js_add(get(get(E[0].o->v[0], W[186], &C[266]), W[79], &C[267]), (tru(get(h_65, W[80], &C[268])) ? get(get(E[0].o->v[0], W[186], &C[269]), W[166], &C[270]) : N((float)(0)))) : (tru(get(h_65, W[80], &C[271])) ? get(get(E[0].o->v[0], W[186], &C[272]), W[80], &C[273]) : get(get(E[0].o->v[0], W[186], &C[274]), W[78], &C[275])));
}
static V w17(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b17(E, (n > 0 ? A[0] : UNDEF))); }
/* down, circle-face.js:26 */
static V b18(V *E, V h_66, V on_67) {
return (tru(js_mcall(on_67, W[267], M_includes, 1, Vs({ S(W[158]) }))) ? js_add(js_call(E[0], 1, Vs({ h_66 })), ((num(get(E[1].o->v[0], W[184], &C[276])) * num(get(E[1].o->v[0], W[109], &C[277]))) / (float)(15))) : js_call(E[2].o->v[0], 1, Vs({ h_66 })));
}
static V w18(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b18(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:26 */
static V b20(V *E, V q_69) {
return ({ auto t_401 = idx(get(E[0].o->v[0], W[187], &C[279]), q_69); tru(t_401) ? t_401 : N((float)(0)); });
}
static V w20(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b20(E, (n > 0 ? A[0] : UNDEF))); }
/* out, circle-face.js:26 */
static float b19(V *E, V on_68) {
return ({ V t_399 = ({ V t_400 = js_arr(nullptr, 0); js_push(t_400, js_add(get(E[0].o->v[0], W[28], &C[278]), (float)(1))); js_push_all(t_400, js_mcall(on_68, W[268], M_map, 1, Vs({ js_fn(w20, Vs({ O(E[1].o) }), 1) }))); t_400; }); js_minmax(true, t_399.o->n, t_399.o->v); });
}
static V w19(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b19(E, (n > 0 ? A[0] : UNDEF))); }
/* top, circle-face.js:27 */
static V b21(V *E, V h_70) {
return (tru(get(h_70, W[76], &C[280])) ? get(get(E[0].o->v[0], W[138], &C[281]), W[76], &C[282]) : (tru(get(h_70, W[77], &C[283])) ? get(get(E[0].o->v[0], W[138], &C[284]), W[77], &C[285]) : get(get(E[0].o->v[0], W[138], &C[286]), W[78], &C[287])));
}
static V w21(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b21(E, (n > 0 ? A[0] : UNDEF))); }
/* bottom, circle-face.js:27 */
static V b22(V *E, V h_71) {
return (tru(get(h_71, W[79], &C[288])) ? get(get(E[0].o->v[0], W[139], &C[289]), W[79], &C[290]) : (tru(get(h_71, W[80], &C[291])) ? get(get(E[0].o->v[0], W[139], &C[292]), W[80], &C[293]) : get(get(E[0].o->v[0], W[139], &C[294]), W[78], &C[295])));
}
static V w22(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b22(E, (n > 0 ? A[0] : UNDEF))); }
/* light, circle-face.js:31 */
static float b24(V c_79) {
V v_80 = N(js_parseint(js_mcall(c_79, W[273], M_slice, 1, Vs({ N((float)(1)) })), (float)(16))); (void)v_80;
return ((((float)((int32_t)num(v_80) >> (int32_t)(float)(16)) * 0.3f) + ((float)((int32_t)(float)((int32_t)num(v_80) >> (int32_t)(float)(8)) & (int32_t)(float)(255)) * 0.59f)) + ((float)((int32_t)num(v_80) & (int32_t)(float)(255)) * 0.11f));
return 0;
}
static V w24(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b24((n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:34 */
static float b26(V *E, V m_87) {
return ((((num(idx(idx(E[0], 0), m_87)) * num(E[1])) * num(E[1])) + ((((float)(2) * num(idx(idx(E[0], 1), m_87))) * num(E[1])) * num(E[2]))) + ((num(idx(idx(E[0], 2), m_87)) * num(E[2])) * num(E[2])));
}
static V w26(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b26(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, circle-face.js:34 */
static V b25(V p_81, float n_82) {
V l_83 = js_arr(nullptr, 0); (void)l_83;
{ int i_84 = 0; (void)i_84; for (; (((float)(i_84) <= n_82)); i_84++) { float t_85 = ((float)(i_84) / n_82); (void)t_85;
float v_86 = ((float)(1) - t_85); (void)v_86;
(void)js_mcall(l_83, W[239], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[268], M_map, 1, Vs({ js_fn(w26, Vs({ p_81, val(v_86), val(t_85) }), 3) })) })); } }
return l_83;
return UNDEF;
}
static V w25(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b25((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* span, circle-face.js:87 */
static V b42(V *E, V q_191) {
return js_add(js_call(E[0].o->v[0], 1, Vs({ q_191 })), js_call(E[1].o->v[0], 1, Vs({ q_191 })));
}
static V w42(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b42(E, (n > 0 ? A[0] : UNDEF))); }
/* faceWide, circle-face.js:88 */
static float b43(V *E, float e_192, float k_193) {
return (tru(js_call(E[0].o->v[0], 0, nullptr)) ? (((num(get(E[1].o->v[0], W[128], &C[296])) - ((float)(2) * num(get(E[1].o->v[0], W[57], &C[297])))) / (float)(2)) * k_193) : (num(get(E[1].o->v[0], W[127], &C[298])) * e_192));
}
static V w43(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b43(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* meterHigh, circle-face.js:108 */
static float b49(V *E, float k_251) {
return (((num(js_add((num(js_add(js_add(js_add((num(get(E[0].o->v[0], W[123], &C[301])) / (float)(2)), get(E[0].o->v[0], W[57], &C[302])), get(E[0].o->v[0], W[129], &C[303])), get(E[0].o->v[0], W[81], &C[304]))) - num(get(E[0].o->v[0], W[194], &C[305]))), get(E[0].o->v[0], W[195], &C[306]))) * k_251) * (float)(390)) / (float)(360));
}
static V w49(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b49(E, (n > 0 ? num(A[0]) : NAN))); }
/* lips, circle-face.js:125 */
static V b55(V *E, V h_283, V p_284) {
return ((tru(get(h_283, W[79], &C[307])) && tru(p_284)) ? js_add(js_add(js_add((tru(get(h_283, W[80], &C[308])) ? get(get(E[0].o->v[0], W[79], &C[309]), W[97], &C[310]) : get(get(E[0].o->v[0], W[79], &C[311]), W[81], &C[312])), ((fabsf(num(get(p_284, W[103], &C[313]))) * num(get(get(E[0].o->v[0], W[79], &C[314]), W[98], &C[315]))) / (float)(2))), mx((float)(0), num(get(p_284, W[104], &C[316])))), (num(get(get(E[0].o->v[0], W[79], &C[317]), W[87], &C[318])) / (float)(2))) : N((float)(0)));
}
static V w55(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b55(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dressed, circle-face.js:126 */
static V b56(V *E, V x_285, V cx_286, V ey_287, V e_288, V on_289, V ink_290, V dark_291, V back_292, V h_293, V p_294) {
return js_call(E[0].o->v[0], 12, Vs({ x_285, cx_286, js_add(ey_287, (mx(num(js_call(E[1], 1, Vs({ h_293 }))), num(js_add(js_call(E[2], 2, Vs({ h_293, p_294 })), get(E[3].o->v[0], W[185], &C[319])))) * num(e_288))), N(((num(get(E[3].o->v[0], W[109], &C[320])) * num(e_288)) / (float)(15))), on_289, ink_290, dark_291, back_292, ey_287, e_288, h_293, N(((tru(get(h_293, W[76], &C[321])) && tru(p_294)) ? ((num(js_add(get(p_294, W[100], &C[322]), get(p_294, W[101], &C[323]))) / (float)(2)) * num(get(get(E[4].o->v[0], W[76], &C[324]), W[88], &C[325]))) : (float)(0))) }));
}
static V w56(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b56(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* smallWide, circle-face.js:129 */
static float b58(V *E, float h_302) {
return ((((float)(2) * num(js_add(get(E[0].o->v[0], W[28], &C[326]), (float)(1)))) * h_302) * num(get(get(E[0].o->v[0], W[32], &C[327]), W[94], &C[328])));
}
static V w58(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b58(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:5 */
static V b4(V api_1) {
Obj *F_2 = box(UNDEF); Obj *LID_3 = box(UNDEF); Obj *TAU_4 = box(UNDEF); Obj *mx_5 = box(UNDEF); Obj *cl_6 = box(UNDEF); Obj *REST_7 = box(UNDEF); Obj *BAR_9 = box(UNDEF); Obj *CL_10 = box(UNDEF); Obj *SELF_11 = box(UNDEF); Obj *by_12 = box(UNDEF); Obj *some_14 = box(UNDEF); Obj *off_16 = box(UNDEF); Obj *clock_17 = box(UNDEF); Obj *has_18 = box(UNDEF); Obj *wears_19 = box(UNDEF); Obj *seat_20 = box(UNDEF); Obj *up_21 = box(UNDEF); Obj *down_23 = box(UNDEF); Obj *top_25 = box(UNDEF); Obj *bottom_26 = box(UNDEF); Obj *light_28 = box(UNDEF); Obj *curve_29 = box(UNDEF); Obj *lashes_30 = box(UNDEF); Obj *mouth_32 = box(UNDEF); Obj *draw_33 = box(UNDEF); Obj *span_34 = box(UNDEF); Obj *faceWide_35 = box(UNDEF); Obj *barFits_36 = box(UNDEF); Obj *MT_38 = box(UNDEF); Obj *ROOT_41 = box(UNDEF); Obj *dress_42 = box(UNDEF); Obj *NONE_45 = box(UNDEF); V self_15 = js_fn(w9, Vs({ O(has_18), O(by_12), O(SELF_11), O(some_14) }), 4); (void)self_15; V place_27 = js_fn(w23, Vs({ O(wears_19), O(up_21), O(down_23), O(F_2), O(CL_10) }), 5); (void)place_27; bset(lashes_30, js_fn(w27, Vs({ O(F_2), O(mx_5), O(curve_29), O(TAU_4) }), 4)); V smile_31 = js_fn(w30, nullptr, 0); (void)smile_31; bset(mouth_32, js_fn(w32, Vs({ O(F_2) }), 1)); bset(draw_33, js_fn(w35, Vs({ O(off_16), O(clock_17), api_1, O(light_28), O(wears_19), O(mx_5), O(LID_3), O(F_2), O(TAU_4), O(cl_6), O(lashes_30), O(mouth_32) }), 12)); bset(barFits_36, js_fn(w44, Vs({ O(BAR_9), O(span_34), O(faceWide_35) }), 3)); V bar_37 = js_fn(w45, Vs({ O(barFits_36), O(mx_5), O(faceWide_35), O(span_34), O(cl_6), O(BAR_9), O(draw_33), O(bottom_26), O(top_25) }), 9); (void)bar_37; V meter_39 = js_fn(w47, Vs({ O(MT_38), O(span_34), O(cl_6), O(draw_33), O(bottom_26), O(top_25) }), 6); (void)meter_39; bset(dress_42, js_fn(w50, Vs({ O(seat_20), O(ROOT_41), O(CL_10) }), 3)); V small_46 = js_fn(w57, Vs({ O(F_2), O(draw_33), O(REST_7), O(NONE_45) }), 4); (void)small_46; 
bset(F_2, get(get(js_global("window"), W[221], &C[241]), W[215], &C[242]));
bset(LID_3, get(get(js_global("window"), W[221], &C[243]), W[216], &C[244]));
bset(TAU_4, val((3.14159265f * (float)(2))));
bset(mx_5, js_fn(w5, nullptr, 0));
bset(cl_6, js_fn(w6, nullptr, 0));
bset(REST_7, ({ V t_392 = js_objlit(nullptr, nullptr, 0); js_put(t_392, W[245], N((float)(0))); js_put(t_392, W[246], N((float)(0))); js_put(t_392, W[109], N((float)(0))); js_put(t_392, W[110], N((float)(0))); js_put(t_392, W[107], get(F_2->v[0], W[137], &C[245])); js_put(t_392, W[112], N((float)(0))); js_put(t_392, W[111], N((float)(0))); js_put(t_392, W[108], N((float)(0))); js_put(t_392, W[238], N((float)(0))); js_assign(t_392, get(F_2->v[0], W[140], &C[246])); t_392; }));
V MOODS_8 = get(F_2->v[0], W[143], &C[247]); (void)MOODS_8;
bset(BAR_9, get(F_2->v[0], W[147], &C[248]));
bset(CL_10, get(get(js_global("window"), W[221], &C[249]), W[217], &C[250]));
bset(SELF_11, get(F_2->v[0], W[144], &C[251]));
bset(by_12, js_objlit(KT[48], Vs({ N((float)((-1))), N((float)(0)), N((float)(0)) }), 3));
V mood_13 = js_fn(w7, Vs({ O(REST_7), MOODS_8, O(by_12), O(SELF_11) }), 4); (void)mood_13;
bset(some_14, js_fn(w8, nullptr, 0));

bset(off_16, js_fn(w10, Vs({ api_1 }), 1));
bset(clock_17, js_fn(w11, Vs({ api_1 }), 1));
bset(has_18, js_fn(w12, Vs({ O(off_16), O(clock_17), api_1 }), 3));
bset(wears_19, js_fn(w13, Vs({ O(off_16), O(clock_17), O(CL_10), api_1 }), 4));
bset(seat_20, js_fn(w15, Vs({ O(CL_10) }), 1));
bset(up_21, js_fn(w16, Vs({ O(seat_20), O(CL_10), O(top_25) }), 3));
V neck_22 = js_fn(w17, Vs({ O(CL_10) }), 1); (void)neck_22;
bset(down_23, js_fn(w18, Vs({ neck_22, O(CL_10), O(bottom_26) }), 3));
V out_24 = js_fn(w19, Vs({ O(F_2), O(CL_10) }), 2); (void)out_24;
bset(top_25, js_fn(w21, Vs({ O(F_2) }), 1));
bset(bottom_26, js_fn(w22, Vs({ O(F_2) }), 1));

bset(light_28, js_fn(w24, nullptr, 0));
bset(curve_29, js_fn(w25, nullptr, 0));




bset(span_34, js_fn(w42, Vs({ O(top_25), O(bottom_26) }), 2));
bset(faceWide_35, js_fn(w43, Vs({ O(off_16), O(BAR_9) }), 2));


bset(MT_38, get(get(js_global("window"), W[221], &C[299]), W[219], &C[300]));

V meterHigh_40 = js_fn(w49, Vs({ O(MT_38) }), 1); (void)meterHigh_40;
bset(ROOT_41, val((-2.2f)));

V lips_43 = js_fn(w55, Vs({ O(F_2) }), 1); (void)lips_43;
V dressed_44 = js_fn(w56, Vs({ O(dress_42), neck_22, lips_43, O(CL_10), O(F_2) }), 5); (void)dressed_44;
bset(NONE_45, js_objlit(nullptr, nullptr, 0));

V smallWide_47 = js_fn(w58, Vs({ O(F_2) }), 1); (void)smallWide_47;
return js_objlit(KT[50], Vs({ off_16->v[0], draw_33->v[0], mouth_32->v[0], smile_31, seat_20->v[0], place_27, wears_19->v[0], dress_42->v[0], dressed_44, up_21->v[0], down_23->v[0], out_24, CL_10->v[0], bar_37, barFits_36->v[0], meter_39, meterHigh_40, self_15, get(SELF_11->v[0], W[122], &C[329]), mood_13, top_25->v[0], bottom_26->v[0], MOODS_8, BAR_9->v[0], has_18->v[0], small_46, smallWide_47, REST_7->v[0], get(F_2->v[0], W[141], &C[330]), get(F_2->v[0], W[145], &C[331]), get(F_2->v[0], W[146], &C[332]) }), 31);
return UNDEF;
}
static V w4(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b4((n > 0 ? A[0] : UNDEF))); }
/* the script circle-face.js */
static void s59(void) {
set(js_global("window"), W[295], js_fn(w4, nullptr, 0), &C[333]);

}
/* cl, his-hand.js:4 */
static float b62(V v_406) {
return mx((float)(0), mn((float)(1), num(v_406)));
}
static V w62(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b62((n > 0 ? A[0] : UNDEF))); }
/* at, his-hand.js:8 */
static V b66(V *E, V p_438) {
V u_426 = idx(p_438, 0); (void)u_426; V v_427 = idx(p_438, 1); (void)v_427; return js_arr(Vs({ js_add(get(E[0], W[296], &C[338]), ((((num(u_426) * num(get(E[0], W[67], &C[339]))) * num(E[1])) - (num(v_427) * num(E[2]))) * num(get(E[0], W[297], &C[340])))), js_add(get(E[0], W[81], &C[341]), ((((num(u_426) * num(get(E[0], W[67], &C[342]))) * num(E[2])) + (num(v_427) * num(E[1]))) * num(get(E[0], W[297], &C[343])))) }), 2);
}
static V w66(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b66(E, (n > 0 ? A[0] : UNDEF))); }
/* p, his-hand.js:5 */
static V b64(V *E, V i_410) {
return idx(E[0], mx((float)(0), mn((js_len(E[0]) - (float)(1)), num(i_410))));
}
static V w64(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b64(E, (n > 0 ? A[0] : UNDEF))); }
/* smooth, his-hand.js:5 */
static V b63(V x_407, V P_408) {
V p_409 = js_fn(w64, Vs({ P_408 }), 1); (void)p_409;
(void)js_mcall(x_407, W[225], M_beginPath, 0, nullptr);
(void)({ V t_441 = x_407; V t_442 = ({ V t_443 = js_arr(nullptr, 0); js_push_all(t_443, idx(P_408, 0)); t_443; }); js_mcall(t_441, W[226], M_moveTo, t_442.o->n, t_442.o->v); });
{ int i_411 = 0; (void)i_411; for (; (((float)((i_411 + 1)) < js_len(P_408))); i_411++) { V a_412 = js_call(p_409, 1, Vs({ N((float)((i_411 - 1))) })); (void)a_412; V b_413 = js_call(p_409, 1, Vs({ N((float)(i_411)) })); (void)b_413; V c_414 = js_call(p_409, 1, Vs({ N((float)((i_411 + 1))) })); (void)c_414; V d_415 = js_call(p_409, 1, Vs({ N((float)((i_411 + 2))) })); (void)d_415;
(void)({ V t_444 = x_407; V t_445 = ({ V t_446 = js_arr(nullptr, 0); js_push(t_446, js_add(idx(b_413, 0), ((num(idx(c_414, 0)) - num(idx(a_412, 0))) / (float)(6)))); js_push(t_446, js_add(idx(b_413, 1), ((num(idx(c_414, 1)) - num(idx(a_412, 1))) / (float)(6)))); js_push(t_446, N((num(idx(c_414, 0)) - ((num(idx(d_415, 0)) - num(idx(b_413, 0))) / (float)(6))))); js_push(t_446, N((num(idx(c_414, 1)) - ((num(idx(d_415, 1)) - num(idx(b_413, 1))) / (float)(6))))); js_push_all(t_446, c_414); t_446; }); js_mcall(t_444, W[298], M_bezierCurveTo, t_445.o->n, t_445.o->v); }); } }
return UNDEF;
}
static V w63(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b63((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b68(V *E, V k_430) {
return js_add(idx(E[0], k_430), ((num(js_add(idx(idx(get(PT_402, W[189], &C[353]), E[1]), k_430), ((num(idx(idx(get(PT_402, W[190], &C[354]), E[1]), k_430)) - num(idx(idx(get(PT_402, W[189], &C[355]), E[1]), k_430))) * num(E[2])))) - num(idx(E[0], k_430))) * num(E[3])));
}
static V w68(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b68(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b67(V *E, V o_428, V i_429) {
return js_call(E[0], 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[268], M_map, 1, Vs({ js_fn(w68, Vs({ o_428, i_429, val(num(E[1])), val(num(E[2])) }), 4) })) }));
}
static V w67(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b67(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:11 */
static V b69(V *E, V k_433) {
return js_add(idx(E[0], k_433), ((num(idx(E[1], k_433)) - num(idx(E[0], k_433))) * num(E[2])));
}
static V w69(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b69(E, (n > 0 ? A[0] : UNDEF))); }
/* draw, his-hand.js:7 */
static V b65(V x_416, V H_417, V ink_418, V back_419) {
float co_420 = cosf(num(get(H_417, W[94], &C[334]))); (void)co_420;
float si_421 = sinf(num(get(H_417, W[94], &C[335]))); (void)si_421;
float c_422 = b62(get(H_417, W[189], &C[336])); (void)c_422;
float f_423 = b62(get(H_417, W[190], &C[337])); (void)f_423;
V at_424 = js_fn(w66, Vs({ H_417, val(co_420), val(si_421) }), 3); (void)at_424;
(void)js_mcall(x_416, W[228], M_save, 0, nullptr);
set(x_416, W[231], ({ auto t_439 = S(W[229]); set(x_416, W[230], t_439, &C[344]); t_439; }), &C[345]);
set(x_416, W[234], ink_418, &C[346]);
set(x_416, W[233], back_419, &C[347]);
set(x_416, W[232], val(((num(get(PT_402, W[96], &C[348])) * num(get(H_417, W[297], &C[349]))) * num(({ auto t_440 = get(H_417, W[96], &C[350]); tru(t_440) ? t_440 : N((float)(1)); })))), &C[351]);
(void)b63(x_416, js_mcall(get(PT_402, W[93], &C[352]), W[268], M_map, 1, Vs({ js_fn(w67, Vs({ at_424, val(f_423), val(c_422) }), 3) })));
(void)js_mcall(x_416, W[167], M_fill, 0, nullptr);
(void)js_mcall(x_416, W[236], M_stroke, 0, nullptr);
float fold_425 = b62(N((((float)(2) * c_422) - (float)(1)))); (void)fold_425;
if (((fold_425 > (float)(0)))) { { V l_447 = get(PT_402, W[191], &C[356]); if (l_447.t != T_OBJ || l_447.o->kind != K_ARR) js_bad("for of"); else for (int i_448 = 0; i_448 < l_447.o->n; i_448++) { V t_449 = l_447.o->v[i_448]; V a_431 = idx(t_449, 0); (void)a_431; V b_432 = idx(t_449, 1); (void)b_432; { (void)b63(x_416, js_arr(Vs({ js_call(at_424, 1, Vs({ a_431 })), js_call(at_424, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[268], M_map, 1, Vs({ js_fn(w69, Vs({ a_431, b_432, val(fold_425) }), 3) })) })) }), 2));
(void)js_mcall(x_416, W[236], M_stroke, 0, nullptr); } } } }
(void)js_mcall(x_416, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w65(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b65((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, his-hand.js:13 */
static V b70(V x_434, V H_435, V ink_436, V back_437) {
return b65(x_434, ({ V t_450 = js_objlit(nullptr, nullptr, 0); js_put(t_450, W[189], N((float)(1))); js_put(t_450, W[190], N((float)(1))); js_assign(t_450, H_435); t_450; }), ink_436, back_437);
}
static V w70(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b70((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* the script his-hand.js */
static void s71(void) {
draw_405 = js_fn(w65, nullptr, 0); 
PT_402 = get(get(js_global("window"), W[221], &C[357]), W[218], &C[358]);
cl_403 = js_fn(w62, nullptr, 0);
smooth_404 = js_fn(w63, nullptr, 0);

set(js_global("window"), W[300], js_objlit(KT[51], Vs({ draw_405, js_fn(w70, nullptr, 0), get(PT_402, W[24], &C[359]) }), 3), &C[360]);

}
/* a function, clock-faces.js:28 */
static V b80(V *E, V q_494, V i_495) {
if (!tru(i_495)) { (void)js_mcall(E[0], W[226], M_moveTo, 2, Vs({ idx(q_494, 0), idx(q_494, 1) })); } else { if (((js_len(q_494) == (float)(2)))) { (void)js_mcall(E[0], W[241], M_lineTo, 2, Vs({ idx(q_494, 0), idx(q_494, 1) })); } else { if (((js_len(q_494) == (float)(6)))) { (void)js_mcall(E[0], W[298], M_bezierCurveTo, 6, Vs({ idx(q_494, 0), idx(q_494, 1), idx(q_494, 2), idx(q_494, 3), idx(q_494, 4), idx(q_494, 5) })); } else { (void)js_mcall(E[0], W[235], M_closePath, 0, nullptr); } } }
return UNDEF;
}
static V w80(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b80(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* digit, clock-faces.js:26 */
static V b79(V g_483, V n_484, V x_485, V y_486, float h_487, float pen_488, V ink_489, V r_490, V sx_491, V rim_492) {
float k_493 = (h_487 / (float)(100)); (void)k_493;
(void)js_mcall(g_483, W[228], M_save, 0, nullptr);
(void)js_mcall(g_483, W[301], M_translate, 2, Vs({ x_485, y_486 }));
if (tru(r_490)) { (void)js_mcall(g_483, W[302], M_rotate, 1, Vs({ r_490 })); }
(void)js_mcall(g_483, W[303], M_scale, 2, Vs({ N((k_493 * mx(0.04f, num(sx_491)))), N(k_493) }));
(void)js_mcall(g_483, W[301], M_translate, 2, Vs({ N((float)((-30))), N((float)((-50))) }));
set(g_483, W[231], ({ auto t_690 = S(W[229]); set(g_483, W[230], t_690, &C[361]); t_690; }), &C[362]);
(void)js_mcall(g_483, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(idx(DIGITS_462, n_484), W[224], M_forEach, 1, Vs({ js_fn(w80, Vs({ g_483 }), 1) }));
if (tru(rim_492)) { set(g_483, W[234], DARK_452, &C[363]);
set(g_483, W[232], val(((pen_488 + (float)(9)) / k_493)), &C[364]);
(void)js_mcall(g_483, W[236], M_stroke, 0, nullptr); }
set(g_483, W[234], ink_489, &C[365]);
set(g_483, W[232], val((pen_488 / k_493)), &C[366]);
(void)js_mcall(g_483, W[236], M_stroke, 0, nullptr);
(void)js_mcall(g_483, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w79(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b79((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* number, clock-faces.js:31 */
static V b81(V g_496, float v_497, V two_498, float x_499, V y_500, float h_501, V pen_502, V gap_503, V ink_504) {
V wide_505 = js_add((h_501 * 0.6f), gap_503); (void)wide_505;
V both_506 = ({ auto t_691 = two_498; tru(t_691) ? t_691 : B((v_497 > (float)(9))); }); (void)both_506;
if (tru(both_506)) { (void)b79(g_496, N(floorf((v_497 / (float)(10)))), N((x_499 - (num(wide_505) / (float)(2)))), y_500, h_501, num(pen_502), ink_504, N((float)(0)), N((float)(1)), B(false)); }
(void)b79(g_496, N(fmodf(v_497, (float)(10))), N((tru(both_506) ? (x_499 + (num(wide_505) / (float)(2))) : x_499)), y_500, h_501, num(pen_502), ink_504, N((float)(0)), N((float)(1)), B(false));
return UNDEF;
}
static V w81(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b81((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* disc, clock-faces.js:32 */
static V b82(V g_507, V x_508, V y_509, V r_510, V c_511) {
if (((num(r_510) <= (float)(0)))) { return UNDEF; }
set(g_507, W[233], c_511, &C[367]);
(void)js_mcall(g_507, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_507, W[227], M_arc, 5, Vs({ x_508, y_509, r_510, N((float)(0)), N(TAU_456) }));
(void)js_mcall(g_507, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w82(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b82((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* px, clock-faces.js:9 */
static float b77(V a_479, float r_480) {
return (sinf(num(a_479)) * r_480);
}
static V w77(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b77((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* py, clock-faces.js:9 */
static float b78(V a_481, float r_482) {
return ((-cosf(num(a_481))) * r_482);
}
static V w78(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b78((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* ball, clock-faces.js:45 */
static V b87(V g_548, V a_549, V r_550) {
if (((num(r_550) > (float)(0)))) { (void)({ auto a_692 = g_548; auto a_693 = N(b77(a_549, EDGE_469)); auto a_694 = N(b78(a_549, EDGE_469)); auto a_695 = js_add(r_550, 3.5f); auto a_696 = DARK_452; b82(a_692, a_693, a_694, a_695, a_696); });
(void)({ auto a_697 = g_548; auto a_698 = N(b77(a_549, EDGE_469)); auto a_699 = N(b78(a_549, EDGE_469)); auto a_700 = r_550; auto a_701 = LIGHT_453; b82(a_697, a_698, a_699, a_700, a_701); }); }
return UNDEF;
}
static V w87(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b87((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* cl, clock-faces.js:9 */
static float b74(V v_473) {
return mx((float)(0), mn((float)(1), num(v_473)));
}
static V w74(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b74((n > 0 ? A[0] : UNDEF))); }
/* ease, clock-faces.js:9 */
static float b76(V v_477) {
float k_478 = b74(v_477); (void)k_478;
return ((k_478 * k_478) * ((float)(3) - ((float)(2) * k_478)));
return 0;
}
static V w76(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b76((n > 0 ? A[0] : UNDEF))); }
/* mix, clock-faces.js:9 */
static float b75(float a_474, float b_475, float k_476) {
return (a_474 + ((b_475 - a_474) * k_476));
}
static V w75(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b75((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* part, clock-faces.js:35 */
static V b85(V g_524, float a_525, V f_526) {
V was_527 = get(g_524, W[248], &C[368]); (void)was_527;
set(g_524, W[248], val((num(was_527) * a_525)), &C[369]);
(void)js_call(f_526, 0, nullptr);
set(g_524, W[248], was_527, &C[370]);
return UNDEF;
}
static V w85(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b85((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* ring, clock-faces.js:34 */
static V b84(V g_518, V x_519, V y_520, V r_521, V w_522, V c_523) {
set(g_518, W[234], c_523, &C[371]);
set(g_518, W[232], w_522, &C[372]);
(void)js_mcall(g_518, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_518, W[227], M_arc, 5, Vs({ x_519, y_520, r_521, N((float)(0)), N(TAU_456) }));
(void)js_mcall(g_518, W[236], M_stroke, 0, nullptr);
return UNDEF;
}
static V w84(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b84((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, clock-faces.js:50 */
static V b89(V *E) {
return b84(E[0], N((float)(0)), N((float)(0)), N((float)(174)), N((float)(6)), LIGHT_453);
}
static V w89(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b89(E)); }
/* bar, clock-faces.js:33 */
static V b83(V g_512, V a_513, V r0_514, V r1_515, V pen_516, V c_517) {
set(g_512, W[234], c_517, &C[376]);
set(g_512, W[232], pen_516, &C[377]);
set(g_512, W[231], S(W[229]), &C[378]);
(void)js_mcall(g_512, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_512, W[226], M_moveTo, 2, Vs({ N(b77(a_513, num(r0_514))), N(b78(a_513, num(r0_514))) }));
(void)js_mcall(g_512, W[241], M_lineTo, 2, Vs({ N(b77(a_513, num(r1_515))), N(b78(a_513, num(r1_515))) }));
(void)js_mcall(g_512, W[236], M_stroke, 0, nullptr);
return UNDEF;
}
static V w83(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b83((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* seconds, clock-faces.js:46 */
static V b88(V g_551, V how_552, V glide_553, float s_554, V from_555) {
float n_556 = floorf(s_554); (void)n_556;
float f_557 = (s_554 - n_556); (void)f_557;
float a_558 = ((n_556 / (float)(60)) * TAU_456); (void)a_558;
if (((eq(how_552, N((float)(1)))) && !tru(glide_553))) { if (((f_557 < 0.22f))) { (void)b87(g_551, N((a_558 - (TAU_456 / (float)(60)))), N((BALL_470 * ((float)(1) - b76(N((f_557 / 0.22f))))))); }
(void)b87(g_551, N(a_558), N((BALL_470 * (((f_557 < 0.22f)) ? (b76(N((f_557 / 0.22f))) * 1.15f) : b75(1.15f, (float)(1), b76(N(((f_557 - 0.22f) / 0.15f)))))))); }
if (((eq(how_552, N((float)(1)))) && tru(glide_553))) { (void)b87(g_551, N(((s_554 / (float)(60)) * TAU_456)), N(BALL_470)); }
if ((eq(how_552, N((float)(2))))) { float to_559 = (tru(glide_553) ? s_554 : (tru(n_556) ? ((n_556 - (float)(1)) + b76(N((f_557 / 0.22f)))) : (float)(0))); (void)to_559;
(void)b85(g_551, 0.16f, js_fn(w89, Vs({ g_551 }), 1));
set(g_551, W[232], val(6), &C[373]);
set(g_551, W[231], S(W[229]), &C[374]);
set(g_551, W[234], LIGHT_453, &C[375]);
float top_560 = ((-TAU_456) / (float)(4)); (void)top_560;
if (((s_554 < 0.8f))) { (void)js_mcall(g_551, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_551, W[227], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(((b76(N((s_554 / 0.8f))) * TAU_456) + top_560)), N((TAU_456 + top_560)) }));
(void)js_mcall(g_551, W[236], M_stroke, 0, nullptr); }
(void)js_mcall(g_551, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_551, W[227], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(top_560), N((mx(0.001f, ((to_559 / (float)(60)) * TAU_456)) + top_560)) }));
(void)js_mcall(g_551, W[236], M_stroke, 0, nullptr); }
if (((eq(how_552, N((float)(3)))) && tru(glide_553))) { (void)b83(g_551, N(((s_554 / (float)(60)) * TAU_456)), from_555, N((float)(168)), N(2.6f), LIGHT_453); }
if (((eq(how_552, N((float)(3)))) && !tru(glide_553))) { float k_561 = (((f_557 < 0.14f)) ? (b76(N((f_557 / 0.14f))) * 1.12f) : ((float)(1) + ((0.12f * expf(((-(f_557 - 0.14f)) * (float)(22)))) * cosf(((f_557 - 0.14f) * (float)(40)))))); (void)k_561;
(void)b83(g_551, N(((((n_556 - (float)(1)) + k_561) / (float)(60)) * TAU_456)), from_555, N((float)(168)), N(2.6f), LIGHT_453); }
return UNDEF;
}
static V w88(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b88((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, clock-faces.js:38 */
static V b86(V g_528, V t_529, float x_530, V y_531, float e_532, V ink_533) {
V Z_534 = get(get(get(js_global("window"), W[221], &C[384]), W[220], &C[385]), W[32], &C[386]); (void)Z_534;
float h_535 = (num(get(Z_534, W[164], &C[387])) * e_532); (void)h_535;
float w_536 = (0.6f * h_535); (void)w_536;
V D_537 = ((((num(idx(t_529, 0)) > (float)(9))) || tru(idx(t_529, 2))) ? js_arr(Vs({ N(floorf((num(idx(t_529, 0)) / (float)(10)))), N(fmodf(num(idx(t_529, 0)), (float)(10))) }), 2) : js_arr(Vs({ idx(t_529, 0) }), 1)); (void)D_537;
float gap_538 = (num(get(Z_534, W[57], &C[388])) * h_535); (void)gap_538;
float mid_539 = (num(get(Z_534, W[206], &C[389])) * h_535); (void)mid_539;
float step_540 = (w_536 + gap_538); (void)step_540;
float all_541 = ((((js_len(D_537) + (float)(2)) * w_536) + (js_len(D_537) * gap_538)) + mid_539); (void)all_541;
float at_542 = ((x_530 - (all_541 / (float)(2))) + (w_536 / (float)(2))); (void)at_542;
{ V l_702 = D_537; if (l_702.t != T_OBJ || l_702.o->kind != K_ARR) js_bad("for of"); else for (int i_703 = 0; i_703 < l_702.o->n; i_703++) { V n_544 = l_702.o->v[i_703]; (void)n_544; { (void)b79(g_528, n_544, N(at_542), y_531, h_535, (num(get(Z_534, W[205], &C[390])) * h_535), ink_533, N((float)(0)), N((float)(1)), B(false));
at_542 += step_540; } } }
float edge_543 = ((at_542 - gap_538) - (w_536 / (float)(2))); (void)edge_543;
{ V l_705 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_705.t != T_OBJ || l_705.o->kind != K_ARR) js_bad("for of"); else for (int i_706 = 0; i_706 < l_705.o->n; i_706++) { V s_545 = l_705.o->v[i_706]; (void)s_545; { (void)b82(g_528, N((edge_543 + (mid_539 / (float)(2)))), js_add(y_531, ((num(s_545) * 0.2f) * h_535)), N((num(get(Z_534, W[68], &C[391])) * h_535)), ink_533); } } }
{ V l_708 = js_arr(Vs({ js_arr(Vs({ N(floorf((num(idx(t_529, 1)) / (float)(10)))), N((float)(0)) }), 2), js_arr(Vs({ N(fmodf(num(idx(t_529, 1)), (float)(10))), N((float)(1)) }), 2) }), 2); if (l_708.t != T_OBJ || l_708.o->kind != K_ARR) js_bad("for of"); else for (int i_709 = 0; i_709 < l_708.o->n; i_709++) { V t_710 = l_708.o->v[i_709]; V n_546 = idx(t_710, 0); (void)n_546; V i_547 = idx(t_710, 1); (void)i_547; { (void)b79(g_528, n_546, N((((edge_543 + mid_539) + (w_536 / (float)(2))) + (num(i_547) * step_540))), y_531, h_535, (num(get(Z_534, W[205], &C[392])) * h_535), ink_533, N((float)(0)), N((float)(1)), B(false)); } } }
return UNDEF;
}
static V w86(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b86((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* H, clock-faces.js:62 */
static V b97(V *E, V w_604) {
return js_objlit(KT[52], Vs({ N(num(E[0])), N(num(E[1])), E[2], N((float)(num(E[3]))), E[4], N((float)(1)), N((float)(1)), w_604 }), 8);
}
static V w97(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b97(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, clock-faces.js:61 */
static V b96(V *E, V g_593, V a_594, float tip_595, V U_596, V full_597) {
int side_598 = (((sinf(num(a_594)) >= (-0.000001f))) ? 1 : (-1)); (void)side_598;
float off_599 = ((0.17f * num(U_596)) * (float)(side_598)); (void)off_599;
float line_600 = (tru(full_597) ? 1.9f : 1.1f); (void)line_600;
float x_601 = (b77(a_594, (tip_595 - (1.2f * num(U_596)))) + (off_599 * cosf(num(a_594)))); (void)x_601;
float y_602 = (b78(a_594, (tip_595 - (1.2f * num(U_596)))) + (off_599 * sinf(num(a_594)))); (void)y_602;
V H_603 = js_fn(w97, Vs({ val(x_601), val(y_602), a_594, val(side_598), U_596 }), 5); (void)H_603;
(void)js_call(E[0].o->v[0], 4, Vs({ g_593, js_call(H_603, 1, Vs({ N((line_600 + (69.6f / num(U_596)))) })), DARK_452, DARK_452 }));
(void)js_call(E[0].o->v[0], 4, Vs({ g_593, js_call(H_603, 1, Vs({ N(line_600) })), LIGHT_453, (tru(full_597) ? LIGHT_453 : DARK_452) }));
if (!tru(full_597)) { return UNDEF; }
(void)js_mcall(g_593, W[228], M_save, 0, nullptr);
(void)js_mcall(g_593, W[301], M_translate, 2, Vs({ N(x_601), N(y_602) }));
(void)js_mcall(g_593, W[302], M_rotate, 1, Vs({ a_594 }));
(void)js_mcall(g_593, W[303], M_scale, 2, Vs({ N(((float)(side_598) * num(U_596))), U_596 }));
set(g_593, W[234], DARK_452, &C[394]);
set(g_593, W[232], val(0.1f), &C[395]);
set(g_593, W[231], S(W[229]), &C[396]);
{ V l_711 = get(PT_455, W[191], &C[397]); if (l_711.t != T_OBJ || l_711.o->kind != K_ARR) js_bad("for of"); else for (int i_712 = 0; i_712 < l_711.o->n; i_712++) { V t_713 = l_711.o->v[i_712]; V p_605 = idx(t_713, 0); (void)p_605; V q_606 = idx(t_713, 1); (void)q_606; { (void)js_mcall(g_593, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_593, W[226], M_moveTo, 2, Vs({ idx(p_605, 0), idx(p_605, 1) }));
(void)js_mcall(g_593, W[241], M_lineTo, 2, Vs({ idx(q_606, 0), idx(q_606, 1) }));
(void)js_mcall(g_593, W[236], M_stroke, 0, nullptr); } } }
(void)js_mcall(g_593, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_593, W[226], M_moveTo, 2, Vs({ N((-0.29f)), N(0.06f) }));
(void)js_mcall(g_593, W[241], M_lineTo, 2, Vs({ N((-0.155f)), N(0.19f) }));
(void)js_mcall(g_593, W[236], M_stroke, 0, nullptr);
(void)js_mcall(g_593, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w96(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b96(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* hands, clock-faces.js:66 */
static V b98(V *E, V g_607, V s_608) {
V T_609 = js_call(E[0].o->v[0], 0, nullptr); (void)T_609;
V quiet_610 = js_mcall(E[1], W[214], M_none, 0, nullptr); (void)quiet_610;
V glide_611 = js_mcall(E[1], W[307], M_none, 0, nullptr); (void)glide_611;
if (((num(quiet_610) > (float)(1)))) { (void)b88(g_607, quiet_610, glide_611, num(s_608), N((float)((tru(E[2].o->v[0]) ? 74 : 12)))); }
{ int i_612 = 0; (void)i_612; for (; ((i_612 < 12)); i_612++) { (void)({ auto a_714 = g_607; auto a_715 = N(b77(N((((float)(i_612) * TAU_456) / (float)(12))), 174.5f)); auto a_716 = N(b78(N((((float)(i_612) * TAU_456) / (float)(12))), 174.5f)); auto a_717 = N((tru((i_612 % 3)) ? 2.6f : (tru(quiet_610) ? ((eq(quiet_610, N((float)(2)))) ? 2.9f : (float)(4)) : (float)(5)))); auto a_718 = ((tru((i_612 % 3)) || tru(quiet_610)) ? HALF_454 : LIGHT_453); b82(a_714, a_715, a_716, a_717, a_718); }); } }
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[308], M_none, 5, Vs({ g_607, N((float)(0)), N((float)(5)), N(0.44f), js_objlit(KT[53], Vs({ N(b77(get(T_609, W[309], &C[398]), 0.8f)), N(b78(get(T_609, W[309], &C[399]), 0.8f)), N(0.8f), N(0.9f) }), 4) })); } else { (void)b82(g_607, N((float)(0)), N((float)(0)), N((float)(7)), LIGHT_453); }
(void)js_call(E[3].o->v[0], 5, Vs({ g_607, get(T_609, W[309], &C[400]), N((float)(165)), N(23.5f), B(false) }));
(void)js_call(E[3].o->v[0], 5, Vs({ g_607, get(T_609, W[310], &C[401]), N((float)(125)), N(29.5f), B(true) }));
if ((eq(quiet_610, N((float)(1))))) { (void)b88(g_607, quiet_610, glide_611, num(s_608), N((float)(0))); }
return UNDEF;
}
static V w98(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b98(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bars, clock-faces.js:72 */
static V b99(V *E, V g_613, V s_614) {
V T_615 = js_call(E[0].o->v[0], 0, nullptr); (void)T_615;
{ int i_616 = 0; (void)i_616; for (; ((i_616 < 60)); i_616++) { if (tru((i_616 % 5))) { (void)({ auto a_719 = g_613; auto a_720 = N(b77(N((((float)(i_616) * TAU_456) / (float)(60))), (float)(171))); auto a_721 = N(b78(N((((float)(i_616) * TAU_456) / (float)(60))), (float)(171))); auto a_722 = N(1.4f); auto a_723 = HALF_454; b82(a_719, a_720, a_721, a_722, a_723); }); } else { if (tru((i_616 % 15))) { (void)b83(g_613, N((((float)(i_616) * TAU_456) / (float)(60))), N((float)(147)), N((float)(160)), N((float)(6)), LIGHT_453); } else { (void)({ auto a_725 = g_613; auto a_726 = ({ auto t_724 = ((float)(i_616) / (float)(5)); tru(t_724) ? t_724 : (float)(12); }); auto a_727 = B(false); auto a_728 = b77(N((((float)(i_616) * TAU_456) / (float)(60))), (float)(149)); auto a_729 = N(b78(N((((float)(i_616) * TAU_456) / (float)(60))), (float)(149))); auto a_730 = (float)(27); auto a_731 = N(5.4f); auto a_732 = N((float)(5)); auto a_733 = LIGHT_453; b81(a_725, a_726, a_727, a_728, a_729, a_730, a_731, a_732, a_733); }); } } } }
(void)({ auto a_734 = g_613; auto a_735 = js_mcall(E[1], W[214], M_none, 0, nullptr); auto a_736 = js_mcall(E[1], W[307], M_none, 0, nullptr); auto a_737 = num(s_614); auto a_738 = N((float)(43)); b88(a_734, a_735, a_736, a_737, a_738); });
(void)b83(g_613, get(T_615, W[309], &C[402]), N((float)(43)), N((float)(121)), N((float)(17)), DARK_452);
(void)b83(g_613, get(T_615, W[309], &C[403]), N((float)(43)), N((float)(121)), N((float)(9)), LIGHT_453);
(void)b83(g_613, get(T_615, W[310], &C[404]), N((float)(43)), N((float)(82)), N((float)(27)), DARK_452);
(void)b83(g_613, get(T_615, W[310], &C[405]), N((float)(43)), N((float)(82)), N((float)(19)), LIGHT_453);
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[261], M_none, 5, Vs({ g_613, N((float)(40)), N((float)(15)), N(b77(get(T_615, W[309], &C[406]), (float)(1))), N(b78(get(T_615, W[309], &C[407]), (float)(1))) })); } else { (void)b82(g_613, N((float)(0)), N((float)(0)), N((float)(9)), LIGHT_453); }
return UNDEF;
}
static V w99(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b99(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:78 */
static V b101(V *E) {
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(72)), N((float)(3)), LIGHT_453);
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(138)), N((float)(3)), LIGHT_453);
return UNDEF;
}
static V w101(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b101(E)); }
/* rolling, clock-faces.js:77 */
static V b100(V *E, V g_617, V s_618) {
V T_619 = js_call(E[0].o->v[0], 0, nullptr); (void)T_619;
(void)b85(g_617, 0.2f, js_fn(w101, Vs({ g_617 }), 1));
{ int i_624 = 0; (void)i_624; for (; ((i_624 < 12)); i_624++) { (void)({ auto a_739 = g_617; auto a_740 = N(b77(N((((float)(i_624) * TAU_456) / (float)(12))), (float)(138))); auto a_741 = N(b78(N((((float)(i_624) * TAU_456) / (float)(12))), (float)(138))); auto a_742 = N((tru((i_624 % 3)) ? (float)(3) : 5.5f)); auto a_743 = HALF_454; b82(a_739, a_740, a_741, a_742, a_743); }); } }
(void)({ auto a_744 = g_617; auto a_745 = js_mcall(E[1], W[214], M_none, 0, nullptr); auto a_746 = js_mcall(E[1], W[307], M_none, 0, nullptr); auto a_747 = num(s_618); auto a_748 = N((float)(43)); b88(a_744, a_745, a_746, a_747, a_748); });
float X_620 = b77(get(T_619, W[310], &C[408]), (float)(72)); (void)X_620;
float Y_621 = b78(get(T_619, W[310], &C[409]), (float)(72)); (void)Y_621;
float x_622 = b77(get(T_619, W[309], &C[410]), (float)(138)); (void)x_622;
float y_623 = b78(get(T_619, W[309], &C[411]), (float)(138)); (void)y_623;
(void)b82(g_617, N(X_620), N(Y_621), N((float)(40)), DARK_452);
(void)b82(g_617, N(X_620), N(Y_621), N((float)(36)), LIGHT_453);
(void)b81(g_617, num(js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] }))), B(false), X_620, N(Y_621), (float)(34), N((float)(7)), N((float)(8)), DARK_452);
(void)b82(g_617, N(x_622), N(y_623), N((float)(34)), DARK_452);
(void)b84(g_617, N(x_622), N(y_623), N(28.3f), N(3.5f), LIGHT_453);
(void)b81(g_617, num(E[4].o->v[0]), B(true), x_622, N(y_623), (float)(25), N((float)(5)), N((float)(6)), LIGHT_453);
if (tru(E[5].o->v[0])) { (void)js_mcall(E[5].o->v[0], W[261], M_none, 5, Vs({ g_617, N((float)(32)), N(11.5f), N(b77(get(T_619, W[309], &C[412]), (float)(1))), N(b78(get(T_619, W[309], &C[413]), (float)(1))) })); }
return UNDEF;
}
static V w100(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b100(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:85 */
static V b103(V *E, V v_631, V i_632) {
if ((tru(E[0]) && !tru(i_632))) { return UNDEF; }
(void)b79(E[1], ((tru(E[2])) ? idx(E[3].o->v[0], i_632) : v_631), N((float)(((tru(E[0]) && (eq(i_632, N((float)(1))))) ? 0 : (tru(fmodf(num(i_632), (float)(2))) ? 46 : (-46))))), N((float)((((num(i_632) < (float)(2))) ? (-90) : 90))), (float)(88), (float)((((num(i_632) < (float)(2))) ? 19 : 10)), LIGHT_453, N((float)(0)), N(((eq(idx(E[3].o->v[0], i_632), v_631)) ? (float)(1) : num(E[4]))), B(false));
return UNDEF;
}
static V w103(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b103(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, clock-faces.js:83 */
static V b102(V *E, V g_625, V s_626) {
V now_627 = js_call(E[0].o->v[0], 0, nullptr); (void)now_627;
bool half_628 = (num(E[1].o->v[0]) < 0.5f); (void)half_628;
(void)({ auto a_749 = g_625; auto a_750 = js_mcall(E[2], W[214], M_none, 0, nullptr); auto a_751 = js_mcall(E[2], W[307], M_none, 0, nullptr); auto a_752 = num(s_626); auto a_753 = N((float)(148)); b88(a_749, a_750, a_751, a_752, a_753); });
float wide_629 = (((num(E[1].o->v[0]) < (float)(1))) ? fabsf(cosf((b76(E[1].o->v[0]) * 3.14159265f))) : (float)(1)); (void)wide_629;
V one_630 = ({ auto t_754 = ({ auto t_755 = get(E[2], W[180], &C[414]); tru(t_755) ? B(eq(idx(now_627, 0), N((float)(0)))) : t_755; }); tru(t_754) ? B((!(half_628) || (eq(idx(E[3].o->v[0], 0), N((float)(0)))))) : t_754; }); (void)one_630;
(void)js_mcall(now_627, W[224], M_forEach, 1, Vs({ js_fn(w103, Vs({ one_630, g_625, val(half_628), O(E[3].o), val(wide_629) }), 5) }));
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[261], M_none, 5, Vs({ g_625, N((float)(40)), N(23.5f), N(0.3f), N((-0.2f)) })); } else { (void)b82(g_625, N((float)((-16))), N((float)(0)), N((float)(8)), LIGHT_453);
(void)b82(g_625, N((float)(16)), N((float)(0)), N((float)(8)), LIGHT_453); }
return UNDEF;
}
static V w102(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b102(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* column, clock-faces.js:88 */
static V b104(V *E, float i_633, V target_634) {
V t_756 = E[0].o->v[0]; V T_635 = get(t_756, W[311], &C[415]); (void)T_635; V fly_636 = get(t_756, W[312], &C[416]); (void)fly_636;
V q_637 = idx(E[1].o->v[0], i_633); (void)q_637;
V n_638 = val(floorf(((num(E[2].o->v[0]) / num(T_635)) - num(idx(get(E[0].o->v[0], W[92], &C[417]), i_633))))); (void)n_638;
float u_639 = (((num(E[2].o->v[0]) / num(T_635)) - num(idx(get(E[0].o->v[0], W[92], &C[418]), i_633))) - num(n_638)); (void)u_639;
V y_640 = idx(get(E[0].o->v[0], W[313], &C[419]), i_633); (void)y_640;
float r_641 = (float)(0); (void)r_641;
float sx_642 = (float)(1); (void)sx_642;
if (((eq(n_638, js_add(E[3].o->v[0], (float)(1)))) && (((u_639 + (float)(1)) < num(js_add((float)(1), fly_636)))))) { n_638 = E[3].o->v[0];
u_639 += (float)(1); }
bool up_643 = eq(n_638, E[3].o->v[0]); (void)up_643;
float k_644 = (u_639 / num(((up_643) ? js_add((float)(1), fly_636) : fly_636))); (void)k_644;
bool air_645 = (((k_644 < (float)(1))) && ((num(n_638) >= (float)(0)))); (void)air_645;
if (((num(n_638) > num(get(q_637, W[314], &C[420]))))) { set(q_637, W[314], n_638, &C[421]);
set(q_637, W[316], get(q_637, W[315], &C[422]), &C[423]);
if (!((num(n_638) < num(E[3].o->v[0])))) { set(q_637, W[315], target_634, &C[424]); } }
V v_646 = get(q_637, W[315], &C[425]); (void)v_646;
if ((air_645)) { float p_647 = ((up_643) ? (((k_644 < 0.21f)) ? (k_644 / 0.42f) : (((k_644 > 0.79f)) ? (0.5f + ((k_644 - 0.79f) / 0.42f)) : 0.5f)) : k_644); (void)p_647;
float over_648 = ((up_643) ? b74(N(((((num(E[2].o->v[0]) / num(T_635)) - num(E[3].o->v[0])) - 1.12f) / 0.24f))) : b74(N(((k_644 - 0.36f) / 0.28f)))); (void)over_648;
y_640 = val((num(y_640) - (((num(get(E[0].o->v[0], W[281], &C[426])) * (float)(4)) * p_647) * ((float)(1) - p_647))));
r_641 = ((((float)((tru(fmodf(i_633, (float)(2))) ? 1 : (-1))) * 0.16f) * sinf((k_644 * TAU_456))) * ((up_643) ? 0.5f : (float)(1)));
if (((up_643) && ((p_647 == 0.5f)))) { y_640 = js_add(y_640, ((float)(3) * sinf(((num(E[2].o->v[0]) * (float)(9)) + i_633)))); }
if ((!eq(get(q_637, W[315], &C[427]), get(q_637, W[316], &C[428])))) { sx_642 = fabsf(cosf((over_648 * 3.14159265f)));
if (((over_648 < 0.5f))) { v_646 = get(q_637, W[316], &C[429]); } } } else { if (((num(n_638) >= (float)(0)))) { y_640 = js_add(y_640, ((float)(9) * sinf(((3.14159265f * (u_639 - num(fly_636))) / ((float)(1) - num(fly_636)))))); } }
return js_objlit(KT[54], Vs({ idx(get(E[0].o->v[0], W[317], &C[430]), i_633), y_640, N(r_641), N(sx_642), v_646, B(air_645), N(((air_645) ? ((float)(1) - (fabsf((num(y_640) - (num(idx(get(E[0].o->v[0], W[313], &C[431]), i_633)) - num(get(E[0].o->v[0], W[281], &C[432]))))) / num(get(E[0].o->v[0], W[281], &C[433])))) : (float)(0))) }), 7);
return UNDEF;
}
static V w104(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b104(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:98 */
static V b106(V *E, V v_662, V i_663) {
return js_call(E[0].o->v[0], 2, Vs({ i_663, v_662 }));
}
static V w106(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b106(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* Y, clock-faces.js:100 */
static V b108(V *E, V i_676) {
return (tru(get(idx(E[0], i_676), W[319], &C[440])) ? idx(get(E[1].o->v[0], W[313], &C[441]), i_676) : get(idx(E[0], i_676), W[81], &C[442]));
}
static V w108(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b108(E, (n > 0 ? A[0] : UNDEF))); }
/* way, clock-faces.js:100 */
static V b109(V *E, V i_677, V j_678, V k_679) {
return js_arr(Vs({ N(b75(num(get(idx(E[0], i_677), W[296], &C[443])), num(get(idx(E[0], j_678), W[296], &C[444])), b76(k_679))), N((({ auto a_770 = num(js_call(E[1], 1, Vs({ i_677 }))); auto a_771 = num(js_call(E[1], 1, Vs({ j_678 }))); auto a_772 = b76(k_679); b75(a_770, a_771, a_772); }) + ((float)(10) * sinf((3.14159265f * num(k_679)))))) }), 2);
}
static V w109(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b109(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, clock-faces.js:99 */
static V b107(V *E, V e_666) {
int a_667 = (((num(e_666) < (float)(0))) ? 0 : 3); (void)a_667;
int b_668 = (((num(e_666) < (float)(0))) ? 1 : 2); (void)b_668;
float n_669 = floorf(((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[92], &C[438]), a_667)))); (void)n_669;
float u_670 = (((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[92], &C[439]), a_667))) - n_669); (void)u_670;
V Y_671 = js_fn(w108, Vs({ E[3], O(E[2].o) }), 2); (void)Y_671;
V way_672 = js_fn(w109, Vs({ E[3], Y_671 }), 2); (void)way_672;
V p_673 = (((u_670 < (0.5f - num(E[4])))) ? js_call(way_672, 3, Vs({ N((float)(a_667)), N((float)(b_668)), N((u_670 / (0.5f - num(E[4])))) })) : (((u_670 < 0.5f)) ? js_arr(Vs({ get(idx(E[3], b_668), W[296], &C[445]), js_call(Y_671, 1, Vs({ N((float)(b_668)) })) }), 2) : (((u_670 < num(E[5]))) ? js_call(way_672, 3, Vs({ N((float)(b_668)), N((float)(a_667)), N(((u_670 - 0.5f) / (num(E[5]) - 0.5f))) })) : js_arr(Vs({ get(idx(E[3], a_667), W[296], &C[446]), js_call(Y_671, 1, Vs({ N((float)(a_667)) })) }), 2)))); (void)p_673;
float free_674 = ((num(E[0].o->v[0]) / num(E[1])) - num(js_add(js_add(E[6].o->v[0], idx(get(E[2].o->v[0], W[92], &C[447]), a_667)), 0.5f))); (void)free_674;
float k_675 = (((num(E[6].o->v[0]) >= (float)(0))) ? b76(N(mn(b74(N((free_674 / 0.22f))), b74(N(((num(js_add(E[5], 0.5f)) - free_674) / 0.2f)))))) : (float)(0)); (void)k_675;
if (((num(e_666) < (float)(0)))) { bset(E[7].o, val(k_675)); }
return js_objlit(KT[55], Vs({ N(b75(num(idx(p_673, 0)), (num(e_666) * (float)(132)), k_675)), N(b75(num(js_add(idx(p_673, 1), (float)(51))), (float)(62), k_675)), N(((k_675 * num(e_666)) * (0.3f + (0.16f * sinf((num(E[0].o->v[0]) * (float)(14))))))), e_666, N((float)(27)), N((float)(0)), N((float)(0)) }), 7);
return UNDEF;
}
static V w107(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b107(E, (n > 0 ? A[0] : UNDEF))); }
/* juggles, clock-faces.js:97 */
static V b105(V *E, V g_649, V s_650) {
V t_759 = E[0].o->v[0]; V T_651 = get(t_759, W[311], &C[434]); (void)T_651; V fly_652 = get(t_759, W[312], &C[435]); (void)fly_652;
V now_653 = js_call(E[1].o->v[0], 0, nullptr); (void)now_653;
V D_654 = js_mcall(now_653, W[268], M_map, 1, Vs({ js_fn(w106, Vs({ O(E[2].o) }), 1) })); (void)D_654;
float hold_655 = ((float)(1) - num(fly_652)); (void)hold_655;
(void)({ auto a_762 = g_649; auto a_763 = js_mcall(E[3], W[214], M_none, 0, nullptr); auto a_764 = js_mcall(E[3], W[307], M_none, 0, nullptr); auto a_765 = num(s_650); auto a_766 = N((float)(148)); b88(a_762, a_763, a_764, a_765, a_766); });
float lx_656 = (float)(0); (void)lx_656;
float ly_657 = (float)(0); (void)ly_657;
float sum_658 = (float)(0); (void)sum_658;
Obj *wide_659 = box(val(0));
{ V l_767 = D_654; if (l_767.t != T_OBJ || l_767.o->kind != K_ARR) js_bad("for of"); else for (int i_768 = 0; i_768 < l_767.o->n; i_768++) { V d_664 = l_767.o->v[i_768]; (void)d_664; { float w_665 = powr(mx(0.05f, num(get(d_664, W[287], &C[436]))), (float)(3)); (void)w_665;
lx_656 += (num(get(d_664, W[296], &C[437])) * w_665);
ly_657 += w_665;
sum_658 += w_665; } } }
V H_660 = js_mcall(js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2), W[268], M_map, 1, Vs({ js_fn(w107, Vs({ O(E[4].o), T_651, O(E[0].o), D_654, val(hold_655), fly_652, O(E[5].o), O(wide_659) }), 8) })); (void)H_660;
float tap_661 = fmodf(((num(E[4].o->v[0]) / num(T_651)) * (float)(4)), (float)(1)); (void)tap_661;
(void)js_mcall(E[6].o->v[0], W[308], M_none, 5, Vs({ g_649, N((float)(0)), N((float)(92)), N(0.47f), js_objlit(KT[56], Vs({ N((mx((float)((-1)), mn((float)(1), ((lx_656 / sum_658) / (float)(85)))) * 0.75f)), N(((-0.85f) + (0.1f * num(wide_659->v[0])))), N(((0.045f * sinf((((num(E[4].o->v[0]) / num(T_651)) * TAU_456) * (float)(2)))) * ((float)(1) - num(wide_659->v[0])))), N((((float)(5) * expf(((-tap_661) * (float)(5)))) * ((float)(1) - num(wide_659->v[0])))), N(b75(0.35f, 0.95f, num(wide_659->v[0]))), N(b75(0.35f, 0.95f, num(wide_659->v[0]))), N(b75(0.85f, 0.75f, num(wide_659->v[0]))), N(b75(0.75f, 0.6f, num(wide_659->v[0]))), N((0.5f * num(wide_659->v[0]))) }), 9) }));
{ int i_680 = 0; (void)i_680; for (; ((i_680 < 2)); i_680++) { (void)b82(g_649, N((float)(0)), N(((float)(((-92) + (i_680 * 30))) - ((float)(5) * fabsf(sinf((((num(E[4].o->v[0]) / num(T_651)) + ((float)(i_680) * 0.25f)) * TAU_456)))))), N(6.5f), LIGHT_453); } }
{ V l_773 = H_660; if (l_773.t != T_OBJ || l_773.o->kind != K_ARR) js_bad("for of"); else for (int i_774 = 0; i_774 < l_773.o->n; i_774++) { V q_681 = l_773.o->v[i_774]; (void)q_681; { (void)js_call(E[7].o->v[0], 4, Vs({ g_649, q_681, LIGHT_453, DARK_452 })); } } }
{ V l_776 = D_654; if (l_776.t != T_OBJ || l_776.o->kind != K_ARR) js_bad("for of"); else for (int i_777 = 0; i_777 < l_776.o->n; i_777++) { V d_682 = l_776.o->v[i_777]; (void)d_682; { (void)b79(g_649, get(d_682, W[315], &C[448]), get(d_682, W[296], &C[449]), get(d_682, W[81], &C[450]), (float)(66), (float)(13), LIGHT_453, get(d_682, W[94], &C[451]), get(d_682, W[318], &C[452]), B(true)); } } }
return UNDEF;
}
static V w105(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b105(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hand, clock-faces.js:56 */
static V b91(V g_585, V H_586, V ink_587, V back_588) {
return js_mcall(get(js_global("window"), W[300], &C[454]), W[274], M_none, 4, Vs({ g_585, H_586, ink_587, back_588 }));
}
static V w91(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b91((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* shown, clock-faces.js:57 */
static float b92(V *E, float q_589) {
return (tru(get(E[0], W[180], &C[455])) ? ({ auto t_781 = fmodf(q_589, (float)(12)); tru(t_781) ? t_781 : (float)(12); }) : q_589);
}
static V w92(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b92(E, (n > 0 ? num(A[0]) : NAN))); }
/* four, clock-faces.js:57 */
static V b93(V *E) {
V H_590 = js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })); (void)H_590;
return js_arr(Vs({ N(floorf((num(H_590) / (float)(10)))), N(fmodf(num(H_590), (float)(10))), N(floorf((num(E[2].o->v[0]) / (float)(10)))), N(fmodf(num(E[2].o->v[0]), (float)(10))) }), 4);
return UNDEF;
}
static V w93(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b93(E)); }
/* a function, clock-faces.js:57 */
static V b94(V v_591) {
return js_objlit(KT[58], Vs({ N((float)((-1))), v_591, v_591 }), 3);
}
static V w94(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b94((n > 0 ? A[0] : UNDEF))); }
/* dial, clock-faces.js:58 */
static V b95(V *E) {
float M_592 = ((num(E[0].o->v[0]) - (float)(1)) + b76(E[1].o->v[0])); (void)M_592;
return js_objlit(KT[59], Vs({ N(((M_592 / (float)(60)) * TAU_456)), N((((fmodf(num(E[2].o->v[0]), (float)(12)) + (M_592 / (float)(60))) / (float)(12)) * TAU_456)) }), 2);
return UNDEF;
}
static V w95(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b95(E)); }
/* a function, clock-faces.js:108 */
static V b110(V *E, V dt_683) {
bset(E[0].o, js_add(E[0].o->v[0], dt_683));
bset(E[1].o, val(mn((float)(1), num(js_add(E[1].o->v[0], (num(dt_683) * (float)(2)))))));
V s_684 = js_mcall(E[2], W[324], M_none, 0, nullptr); (void)s_684;
if ((!eq(s_684, E[3].o->v[0]))) { bset(E[3].o, s_684);
bset(E[4].o, val(0)); } else { bset(E[4].o, val(mn(0.999f, num(js_add(E[4].o->v[0], dt_683))))); }
V H_685 = js_mcall(E[2], W[322], M_none, 0, nullptr); (void)H_685;
V M_686 = js_mcall(E[2], W[323], M_none, 0, nullptr); (void)M_686;
if (((!eq(H_685, E[5].o->v[0])) || (!eq(M_686, E[6].o->v[0])))) { bset(E[7].o, js_call(E[8].o->v[0], 0, nullptr));
bset(E[5].o, H_685);
bset(E[6].o, M_686);
bset(E[1].o, val(0));
if ((!tru(M_686) && (eq(get(E[2], W[215], &C[456]), N((float)(4)))))) { bset(E[9].o, val((floorf((num(E[0].o->v[0]) / num(get(E[10].o->v[0], W[311], &C[457])))) + (float)(1)))); } }
return UNDEF;
}
static V w110(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b110(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:112 */
static V b111(V *E, V g_687) {
V s_688 = js_add(E[0].o->v[0], E[1].o->v[0]); (void)s_688;
V f_689 = get(E[2], W[215], &C[458]); (void)f_689;
if ((eq(f_689, N((float)(0))))) { (void)js_call(E[3].o->v[0], 2, Vs({ g_687, s_688 })); } else { if ((eq(f_689, N((float)(1))))) { (void)js_call(E[4].o->v[0], 2, Vs({ g_687, s_688 })); } else { if ((eq(f_689, N((float)(2))))) { (void)js_call(E[5].o->v[0], 2, Vs({ g_687, s_688 })); } else { if (((eq(f_689, N((float)(3)))) || !tru(E[6].o->v[0]))) { (void)js_call(E[7].o->v[0], 2, Vs({ g_687, s_688 })); } else { (void)js_call(E[8].o->v[0], 2, Vs({ g_687, s_688 })); } } } }
return UNDEF;
}
static V w111(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b111(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:55 */
static V b90(V opt_562) {
Obj *who_563 = box(UNDEF); Obj *hand_564 = box(UNDEF); Obj *h_565 = box(UNDEF); Obj *m_566 = box(UNDEF); Obj *turn_569 = box(UNDEF); Obj *old_570 = box(UNDEF); Obj *t_571 = box(UNDEF); Obj *hour_572 = box(UNDEF); Obj *J_573 = box(UNDEF); Obj *shown_574 = box(UNDEF); Obj *four_575 = box(UNDEF); Obj *col_576 = box(UNDEF); Obj *dial_577 = box(UNDEF); Obj *arm_578 = box(UNDEF); Obj *hands_579 = box(UNDEF); Obj *bars_580 = box(UNDEF); Obj *rolling_581 = box(UNDEF); Obj *big_582 = box(UNDEF); Obj *column_583 = box(UNDEF); Obj *juggles_584 = box(UNDEF); bset(arm_578, js_fn(w96, Vs({ O(hand_564) }), 1)); bset(hands_579, js_fn(w98, Vs({ O(dial_577), opt_562, O(who_563), O(arm_578) }), 4)); bset(bars_580, js_fn(w99, Vs({ O(dial_577), opt_562, O(who_563) }), 3)); bset(rolling_581, js_fn(w100, Vs({ O(dial_577), opt_562, O(shown_574), O(h_565), O(m_566), O(who_563) }), 6)); bset(big_582, js_fn(w102, Vs({ O(four_575), O(turn_569), opt_562, O(old_570), O(who_563) }), 5)); bset(column_583, js_fn(w104, Vs({ O(J_573), O(col_576), O(t_571), O(hour_572) }), 4)); bset(juggles_584, js_fn(w105, Vs({ O(J_573), O(four_575), O(column_583), opt_562, O(t_571), O(hour_572), O(who_563), O(hand_564) }), 8)); V t_779 = opt_562; bset(who_563, get(t_779, W[40], &C[453]));
bset(hand_564, js_fn(w91, nullptr, 0));
bset(h_565, js_mcall(opt_562, W[322], M_none, 0, nullptr));
bset(m_566, js_mcall(opt_562, W[323], M_none, 0, nullptr));
Obj *whole_567 = box(js_mcall(opt_562, W[324], M_none, 0, nullptr));
Obj *frac_568 = box(val(0));
bset(turn_569, val(1));
bset(old_570, js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 4));
bset(t_571, val(0));
bset(hour_572, val((-9)));
bset(J_573, js_objlit(KT[57], Vs({ N(1.25f), N(0.74f), js_arr(Vs({ N((float)((-113))), N((float)((-41))), N((float)(41)), N((float)(113)) }), 4), js_arr(Vs({ N((float)(0)), N((float)((-45))), N((float)((-45))), N((float)(0)) }), 4), N((float)(74)), js_arr(Vs({ N((float)(0)), N(0.5f), N(0.75f), N(0.25f) }), 4) }), 6));
bset(shown_574, js_fn(w92, Vs({ opt_562 }), 1));
bset(four_575, js_fn(w93, Vs({ O(shown_574), O(h_565), O(m_566) }), 3));
bset(col_576, js_mcall(js_call(four_575->v[0], 0, nullptr), W[268], M_map, 1, Vs({ js_fn(w94, nullptr, 0) })));
bset(dial_577, js_fn(w95, Vs({ O(m_566), O(turn_569), O(h_565) }), 3));







return js_objlit(KT[60], Vs({ js_fn(w110, Vs({ O(t_571), O(turn_569), opt_562, O(whole_567), O(frac_568), O(h_565), O(m_566), O(old_570), O(four_575), O(hour_572), O(J_573) }), 11), js_fn(w111, Vs({ O(whole_567), O(frac_568), opt_562, O(hands_579), O(bars_580), O(rolling_581), O(who_563), O(big_582), O(juggles_584) }), 9) }), 2);
return UNDEF;
}
static V w90(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b90((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part52(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(4)), N((float)(16)) }), 2), js_arr(Vs({ N((float)(9)), N((float)(5)), N((float)(18)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(38)), N((float)(45)), N((float)(47)), N((float)(26)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(47)), N((float)(59)), N((float)(57)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(89)), N((float)(46)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(81)) }), 6) }), 7); }
static __attribute__((noinline)) V part53(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(54)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(11)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(7)), N((float)(45)) }), 2), js_arr(Vs({ N((float)(14)), N((float)(38)), N((float)(22)), N((float)(35)), N((float)(31)), N((float)(35)) }), 6), js_arr(Vs({ N((float)(48)), N((float)(35)), N((float)(60)), N((float)(48)), N((float)(60)), N((float)(67)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(87)), N((float)(47)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(82)) }), 6) }), 7); }
static __attribute__((noinline)) V part54(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(46)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(17)), N((float)(1)), N((float)(41)), N((float)(1)), N((float)(68)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(87)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(87)), N((float)(59)), N((float)(69)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(51)), N((float)(47)), N((float)(39)), N((float)(31)), N((float)(39)) }), 6), js_arr(Vs({ N((float)(18)), N((float)(39)), N((float)(6)), N((float)(47)), N((float)(2)), N((float)(61)) }), 6) }), 6); }
static __attribute__((noinline)) V part55(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(47)) }), 2), js_arr(Vs({ N((float)(15)), N((float)(47)), N((float)(5)), N((float)(37)), N((float)(5)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(5)), N((float)(10)), N((float)(15)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(37)), N((float)(45)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(47)), N((float)(1)), N((float)(57)), N((float)(1)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(89)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(89)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(57)), N((float)(47)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(nullptr, 0) }), 10); }
static __attribute__((noinline)) V part56(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(14)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(38)), N((float)(83)), N((float)(59)), N((float)(59)), N((float)(59)), N((float)(32)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(13)), N((float)(47)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(0)), N((float)(1)), N((float)(13)), N((float)(1)), N((float)(31)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(49)), N((float)(13)), N((float)(61)), N((float)(29)), N((float)(61)) }), 6), js_arr(Vs({ N((float)(42)), N((float)(61)), N((float)(54)), N((float)(53)), N((float)(58)), N((float)(39)) }), 6) }), 6); }
static __attribute__((noinline)) V part57(void) { return js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(52)), N((float)(0)), N((float)(60)), N((float)(22)), N((float)(60)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(78)), N((float)(52)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(8)), N((float)(100)), N((float)(0)), N((float)(78)), N((float)(0)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(0)), N((float)(22)), N((float)(8)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(nullptr, 0) }), 6), js_arr(Vs({ js_arr(Vs({ N((float)(13)), N((float)(19)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(100)) }), 2) }), 3), js_arr(Vs({ js_arr(Vs({ N((float)(3)), N((float)(26)) }), 2), js_arr(Vs({ N((float)(5)), N((float)(9)), N((float)(16)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(46)), N((float)(0)), N((float)(57)), N((float)(11)), N((float)(57)), N((float)(27)) }), 6), js_arr(Vs({ N((float)(57)), N((float)(41)), N((float)(48)), N((float)(52)), N((float)(34)), N((float)(66)) }), 6), js_arr(Vs({ N((float)(2)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(60)), N((float)(100)) }), 2) }), 6), part52(), js_arr(Vs({ js_arr(Vs({ N((float)(44)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(44)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(70)) }), 2), js_arr(Vs({ N((float)(62)), N((float)(70)) }), 2) }), 4), part53(), part54(), js_arr(Vs({ js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(59)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(100)) }), 2) }), 3), part55(), part56() }), 10); }
/* the script clock-faces.js */
static void s112(void) {
digit_463 = js_fn(w79, nullptr, 0); number_464 = js_fn(w81, nullptr, 0); seconds_472 = js_fn(w88, nullptr, 0); 
HOUSE_451 = get(js_global("window"), W[6], &C[379]);
DARK_452 = S(W[304]);
LIGHT_453 = get(HOUSE_451, W[4], &C[380]);
HALF_454 = S(W[305]);
PT_455 = get(get(js_global("window"), W[221], &C[381]), W[218], &C[382]);
TAU_456 = ((float)(2) * 3.14159265f);
cl_457 = js_fn(w74, nullptr, 0);
mix_458 = js_fn(w75, nullptr, 0);
ease_459 = js_fn(w76, nullptr, 0);
px_460 = js_fn(w77, nullptr, 0);
py_461 = js_fn(w78, nullptr, 0);
DIGITS_462 = part57();
set(js_global("window"), W[306], DIGITS_462, &C[383]);


disc_465 = js_fn(w82, nullptr, 0);
bar_466 = js_fn(w83, nullptr, 0);
ring_467 = js_fn(w84, nullptr, 0);
part_468 = js_fn(w85, nullptr, 0);
set(js_global("window"), W[242], js_fn(w86, nullptr, 0), &C[393]);
EDGE_469 = 172.5f;
BALL_470 = 5.5f;
ball_471 = js_fn(w87, nullptr, 0);

set(js_global("window"), W[326], js_fn(w90, nullptr, 0), &C[459]);

}
/* copy, avatar-parts.js:52 */
static V b126(V a_824) {
return js_copy(a_824);
}
static V w126(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b126((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:42 */
static bool b116(V *E, V p_810) {
return (eq(get(p_810, W[331], &C[464]), E[0]));
}
static V w116(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b116(E, (n > 0 ? A[0] : UNDEF))); }
/* part, avatar-parts.js:42 */
static V b115(V id_809) {
return js_mcall(PARTS_787, W[330], M_find, 1, Vs({ js_fn(w116, Vs({ id_809 }), 1) }));
}
static V w115(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b115((n > 0 ? A[0] : UNDEF))); }
/* of, avatar-parts.js:42 */
static V b117(V id_811, V name_812) {
return js_mcall(get(b115(id_811), W[332], &C[465]), W[333], M_indexOf, 1, Vs({ name_812 }));
}
static V w117(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b117((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:43 */
static bool b119(V a_814) {
return (((!eq(a_814, STYLE_784)) && (!eq(a_814, COLOR_785))) && (!eq(a_814, TRIM_786)));
}
static V w119(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b119((n > 0 ? A[0] : UNDEF))); }
/* sliders, avatar-parts.js:43 */
static V b118(V p_813) {
return js_mcall(get(p_813, W[45], &C[468]), W[272], M_filter, 1, Vs({ js_fn(w119, nullptr, 0) }));
}
static V w118(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b118((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:46 */
static V b123(V a_823) {
return js_arr(Vs({ a_823, N(0.5f) }), 2);
}
static V w123(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b123((n > 0 ? A[0] : UNDEF))); }
/* set, avatar-parts.js:46 */
static V b122(V id_819, V style_820, V c_821, V more_822) {
return ({ V t_888 = js_objlit(nullptr, nullptr, 0); js_put(t_888, W[327], N(mx((float)(0), num(b117(id_819, style_820))))); js_assign(t_888, (tru(get(b115(id_819), W[334], &C[466])) ? js_objlit(KT[61], Vs({ N(mx((float)(0), num(c_821))) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_888, (tru(js_mcall(get(b115(id_819), W[45], &C[467]), W[267], M_includes, 1, Vs({ TRIM_786 }))) ? js_objlit(KT[62], Vs({ N((float)(0)) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_888, js_fromEntries(js_mcall(b118(b115(id_819)), W[268], M_map, 1, Vs({ js_fn(w123, nullptr, 0) })))); js_assign(t_888, more_822); t_888; });
}
static V w122(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b122((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* col, avatar-parts.js:46 */
static V b121(V pal_817, V hex_818) {
return js_mcall(idx(COLORS_782, pal_817), W[333], M_indexOf, 1, Vs({ hex_818 }));
}
static V w121(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b121((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* MAN, avatar-parts.js:47 */
static V b124() {
return js_objlit(KT[63], Vs({ b122(S(W[329]), S(W[335]), N((float)(2)), UNDEF), b122(S(W[215]), S(W[336]), UNDEF, UNDEF), b122(S(W[161]), S(W[337]), N((float)(0)), UNDEF), b122(S(W[244]), S(W[338]), N((float)(0)), UNDEF), b122(S(W[339]), S(W[340]), N((float)(0)), UNDEF), b122(S(W[80]), S(W[341]), UNDEF, UNDEF), b122(S(W[79]), S(W[342]), N((float)(0)), UNDEF), b122(S(W[343]), S(W[344]), N((float)(0)), UNDEF), b122(S(W[162]), S(W[336]), UNDEF, UNDEF), b122(S(W[345]), S(W[344]), N((float)(0)), UNDEF), b122(S(W[346]), S(W[347]), b121(S(W[348]), S(W[349])), UNDEF), b122(S(W[160]), S(W[344]), b121(S(W[348]), S(W[349])), UNDEF), b122(S(W[350]), S(W[351]), b121(S(W[348]), S(W[352])), UNDEF), b122(S(W[186]), S(W[353]), N((float)(0)), UNDEF), b122(S(W[354]), S(W[355]), b121(S(W[348]), S(W[356])), UNDEF), b122(S(W[357]), S(W[358]), b121(S(W[348]), S(W[349])), UNDEF), b122(S(W[359]), S(W[344]), b121(S(W[348]), S(W[360])), UNDEF), b122(S(W[361]), S(W[344]), b121(S(W[348]), S(W[349])), UNDEF), b122(S(W[362]), S(W[363]), N((float)(0)), UNDEF) }), 19);
}
static V w124(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b124()); }
/* WOMAN, avatar-parts.js:51 */
static V b125() {
return ({ V t_887 = js_objlit(nullptr, nullptr, 0); js_assign(t_887, b124()); js_put(t_887, W[329], b122(S(W[329]), S(W[364]), N((float)(2)), UNDEF)); js_put(t_887, W[215], b122(S(W[215]), S(W[365]), UNDEF, UNDEF)); js_put(t_887, W[161], b122(S(W[161]), S(W[366]), N((float)(0)), UNDEF)); js_put(t_887, W[244], b122(S(W[244]), S(W[367]), N((float)(0)), UNDEF)); js_put(t_887, W[339], b122(S(W[339]), S(W[368]), N((float)(0)), UNDEF)); js_put(t_887, W[79], b122(S(W[79]), S(W[342]), N((float)(1)), UNDEF)); t_887; });
}
static V w125(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b125()); }
/* change, avatar-parts.js:53 */
static V b127(V av_825, V id_826, V attr_827, V v_828) {
V a_829 = b126(av_825); (void)a_829;
if ((eq(attr_827, STYLE_784))) { attr_827 = S(W[327]); }
if ((eq(attr_827, COLOR_785))) { attr_827 = S(W[328]); }
if ((eq(attr_827, TRIM_786))) { attr_827 = S(W[222]); }
if ((((eq(id_826, S(W[329]))) && (eq(attr_827, S(W[327])))) && (!eq(v_828, get(get(a_829, W[329], &C[460]), W[327], &C[461]))))) { V was_830 = (tru(get(get(a_829, W[329], &C[462]), W[327], &C[463])) ? b125() : b124()); (void)was_830;
V now_831 = (tru(v_828) ? b125() : b124()); (void)now_831;
{ V l_889 = PARTS_787; if (l_889.t != T_OBJ || l_889.o->kind != K_ARR) js_bad("for of"); else for (int i_890 = 0; i_890 < l_889.o->n; i_890++) { V p_832 = l_889.o->v[i_890]; (void)p_832; { if (((!eq(get(p_832, W[331], &C[469]), S(W[329]))) && (eq(js_json(idx(a_829, get(p_832, W[331], &C[470]))), js_json(idx(was_830, get(p_832, W[331], &C[471]))))))) { setidx(a_829, get(p_832, W[331], &C[473]), idx(now_831, get(p_832, W[331], &C[472]))); } } } } }
if (((eq(id_826, S(W[161]))) && (eq(attr_827, S(W[328]))))) { { V l_892 = js_arr(Vs({ S(W[339]), S(W[343]) }), 2); if (l_892.t != T_OBJ || l_892.o->kind != K_ARR) js_bad("for of"); else for (int i_893 = 0; i_893 < l_892.o->n; i_893++) { V k_833 = l_892.o->v[i_893]; (void)k_833; { if ((eq(get(idx(a_829, k_833), W[328], &C[474]), get(get(a_829, W[161], &C[475]), W[328], &C[476])))) { set(idx(a_829, k_833), W[328], v_828, &C[477]); } } } } }
setidx(idx(a_829, id_826), attr_827, v_828);
return a_829;
return UNDEF;
}
static V w127(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b127((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-parts.js:61 */
static float b129(V *E) {
bset(E[0].o, val((float)((int32_t)num(js_add(E[0].o->v[0], 1831565813.f)) | (int32_t)(float)(0))));
float q_836 = (float)((int32_t)(float)((int32_t)num(E[0].o->v[0]) ^ (int32_t)(float)((uint32_t)(int32_t)num(E[0].o->v[0]) >> (int32_t)(float)(15))) * (int32_t)(float)((int32_t)(float)(1) | (int32_t)num(E[0].o->v[0]))); (void)q_836;
q_836 = (float)((int32_t)(q_836 + (float)((int32_t)(float)((int32_t)q_836 ^ (int32_t)(float)((uint32_t)(int32_t)q_836 >> (int32_t)(float)(7))) * (int32_t)(float)((int32_t)(float)(61) | (int32_t)q_836))) ^ (int32_t)q_836);
return ((float)((uint32_t)(int32_t)(float)((int32_t)q_836 ^ (int32_t)(float)((uint32_t)(int32_t)q_836 >> (int32_t)(float)(14))) >> (int32_t)(float)(0)) / 4294967296.f);
return 0;
}
static V w129(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b129(E)); }
/* dice, avatar-parts.js:61 */
static V b128(float seed_834) {
return js_dice(val(seed_834));
}
static V w128(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b128((n > 0 ? num(A[0]) : NAN))); }
/* any, avatar-parts.js:63 */
static float b131(V *E, float n_846) {
return floorf((num(js_call(E[0], 0, nullptr)) * n_846));
}
static V w131(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b131(E, (n > 0 ? num(A[0]) : NAN))); }
/* near, avatar-parts.js:63 */
static float b132(V *E, float w_847) {
return mx((float)(0), mn((float)(1), (0.5f + ((num(js_add(js_call(E[0], 0, nullptr), js_call(E[0], 0, nullptr))) - (float)(1)) * w_847))));
}
static V w132(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b132(E, (n > 0 && A[0].t != T_UNDEF ? num(A[0]) : 0.3f))); }
/* one, avatar-parts.js:63 */
static V b133(V *E, V l_848) {
return idx(l_848, js_call(E[0], 1, Vs({ N(js_len(l_848)) })));
}
static V w133(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b133(E, (n > 0 ? A[0] : UNDEF))); }
/* pick, avatar-parts.js:65 */
static V b134(V *E, V id_851, V p_902) {
V names_852 = p_902; (void)names_852; set(idx(E[0], id_851), W[327], b117(id_851, js_call(E[1], 1, Vs({ names_852 }))), &C[490]);
return UNDEF;
}
static V w134(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b134(E, (n > 0 ? A[0] : UNDEF), js_arr(n > 1 ? A + 1 : nullptr, n > 1 ? n - 1 : 0))); }
/* none, avatar-parts.js:65 */
static V b135(V *E, V id_853, float chance_854) {
if (((num(js_call(E[0], 0, nullptr)) < chance_854))) { set(idx(E[1], id_853), W[327], b117(id_853, S(W[344])), &C[491]); }
return UNDEF;
}
static V w135(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b135(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* random, avatar-parts.js:62 */
static V b130(V seed_837) {
V d_838 = b128(num(seed_837)); (void)d_838;
V av_839 = js_objlit(nullptr, nullptr, 0); (void)av_839;
V any_840 = js_fn(w131, Vs({ d_838 }), 1); (void)any_840;
V near_841 = js_fn(w132, Vs({ d_838 }), 1); (void)near_841;
V one_842 = js_fn(w133, Vs({ any_840 }), 1); (void)one_842;
bool woman_843 = (num(js_call(d_838, 0, nullptr)) < 0.5f); (void)woman_843;
{ V l_896 = PARTS_787; if (l_896.t != T_OBJ || l_896.o->kind != K_ARR) js_bad("for of"); else for (int i_897 = 0; i_897 < l_896.o->n; i_897++) { V p_849 = l_896.o->v[i_897]; (void)p_849; { if ((eq(get(p_849, W[369], &C[478]), N((float)(2))))) { continue; }
setidx(av_839, get(p_849, W[331], &C[480]), js_objlit(KT[64], Vs({ js_call(any_840, 1, Vs({ N(js_len(get(p_849, W[332], &C[479]))) })) }), 1));
if (tru(get(p_849, W[334], &C[481]))) { set(idx(av_839, get(p_849, W[331], &C[483])), W[328], js_call(any_840, 1, Vs({ N(js_len(idx(COLORS_782, get(p_849, W[334], &C[482])))) })), &C[484]); }
{ V l_899 = b118(p_849); if (l_899.t != T_OBJ || l_899.o->kind != K_ARR) js_bad("for of"); else for (int i_900 = 0; i_900 < l_899.o->n; i_900++) { V a_850 = l_899.o->v[i_900]; (void)a_850; { setidx(idx(av_839, get(p_849, W[331], &C[485])), a_850, js_call(near_841, 1, Vs({ N(0.45f) }))); } } }
if (tru(js_mcall(get(p_849, W[45], &C[486]), W[267], M_includes, 1, Vs({ TRIM_786 })))) { set(idx(av_839, get(p_849, W[331], &C[488])), W[222], (((num(js_call(d_838, 0, nullptr)) < 0.55f)) ? N((float)(0)) : js_add((float)(1), js_call(any_840, 1, Vs({ N(js_len(get(COLORS_782, W[348], &C[487]))) })))), &C[489]); } } } }
V pick_844 = js_fn(w134, Vs({ av_839, one_842 }), 2); (void)pick_844;
V none_845 = js_fn(w135, Vs({ d_838, av_839 }), 2); (void)none_845;
set(get(av_839, W[329], &C[492]), W[327], val(((woman_843) ? 1 : 0)), &C[493]);
set(get(av_839, W[329], &C[494]), W[25], js_call(near_841, 1, Vs({ N(0.5f) })), &C[495]);
set(get(av_839, W[329], &C[496]), W[328], (((num(js_call(d_838, 0, nullptr)) < 0.93f)) ? js_call(any_840, 1, Vs({ N((float)(9)) })) : js_add((float)(9), js_call(any_840, 1, Vs({ N((float)(6)) })))), &C[497]);
if (((num(js_call(d_838, 0, nullptr)) < 0.8f))) { if ((woman_843)) { (void)js_call(pick_844, 18, Vs({ S(W[161]), S(W[370]), S(W[371]), S(W[372]), S(W[366]), S(W[373]), S(W[374]), S(W[375]), S(W[376]), S(W[377]), S(W[378]), S(W[379]), S(W[380]), S(W[381]), S(W[382]), S(W[383]), S(W[384]), S(W[385]) })); } else { (void)js_call(pick_844, 18, Vs({ S(W[161]), S(W[337]), S(W[386]), S(W[387]), S(W[379]), S(W[388]), S(W[389]), S(W[377]), S(W[378]), S(W[390]), S(W[391]), S(W[380]), S(W[392]), S(W[393]), S(W[394]), S(W[395]), S(W[381]), S(W[385]) })); } }
set(get(av_839, W[161], &C[498]), W[328], (((num(js_call(d_838, 0, nullptr)) < 0.8f)) ? js_call(any_840, 1, Vs({ N((float)(12)) })) : js_add((float)(12), js_call(any_840, 1, Vs({ N((float)(5)) })))), &C[499]);
set(get(av_839, W[339], &C[504]), W[328], ({ auto t_903 = get(get(av_839, W[161], &C[500]), W[328], &C[501]); set(get(av_839, W[343], &C[502]), W[328], t_903, &C[503]); t_903; }), &C[505]);
(void)js_call(none_845, 2, Vs({ S(W[339]), N(0.02f) }));
if (((eq(get(get(av_839, W[339], &C[506]), W[327], &C[507]), b117(S(W[339]), S(W[344])))) && ((num(js_call(d_838, 0, nullptr)) < 0.8f)))) { (void)js_call(pick_844, 3, Vs({ S(W[339]), S(W[340]), S(W[396]) })); }
(void)js_call(none_845, 2, Vs({ S(W[343]), N(((woman_843) ? (float)(1) : 0.55f)) }));
if (!(woman_843)) { (void)js_call(pick_844, 4, Vs({ S(W[162]), S(W[336]), S(W[336]), S(W[397]) })); }
if (((eq(get(get(av_839, W[162], &C[508]), W[327], &C[509]), N((float)(1)))) && ((num(js_call(d_838, 0, nullptr)) < 0.7f)))) { set(get(av_839, W[162], &C[510]), W[327], val(0), &C[511]); }
if (((woman_843) && ((num(js_call(d_838, 0, nullptr)) < 0.6f)))) { (void)js_call(pick_844, 5, Vs({ S(W[244]), S(W[367]), S(W[398]), S(W[399]), S(W[400]) })); }
set(get(av_839, W[79], &C[512]), W[328], ((woman_843) ? js_call(any_840, 1, Vs({ N((float)(6)) })) : (((num(js_call(d_838, 0, nullptr)) < 0.85f)) ? N((float)(0)) : js_call(any_840, 1, Vs({ N((float)(4)) })))), &C[513]);
if (((num(js_call(d_838, 0, nullptr)) < 0.6f))) { (void)js_call(pick_844, 5, Vs({ S(W[79]), S(W[342]), S(W[401]), S(W[402]), S(W[403]) })); }
(void)js_call(none_845, 2, Vs({ S(W[80]), N(0.5f) }));
if ((eq(get(get(av_839, W[80], &C[514]), W[327], &C[515]), b117(S(W[80]), S(W[344]))))) { (void)js_call(pick_844, 4, Vs({ S(W[80]), S(W[341]), S(W[404]), S(W[405]) })); }
(void)js_call(none_845, 2, Vs({ S(W[345]), N(0.7f) }));
(void)js_call(none_845, 2, Vs({ S(W[359]), N(0.68f) }));
(void)js_call(none_845, 2, Vs({ S(W[361]), N(0.78f) }));
(void)js_call(none_845, 2, Vs({ S(W[346]), N(0.5f) }));
(void)js_call(none_845, 2, Vs({ S(W[160]), N(0.55f) }));
(void)js_call(none_845, 2, Vs({ S(W[186]), N(0.55f) }));
if (!(woman_843)) { if ((eq(get(get(av_839, W[350], &C[516]), W[327], &C[517]), b117(S(W[350]), S(W[406]))))) { (void)js_call(pick_844, 3, Vs({ S(W[350]), S(W[351]), S(W[407]) })); }
if ((js_retest("kirt|Tutu", idx(get(b115(S(W[354])), W[332], &C[518]), get(get(av_839, W[354], &C[519]), W[327], &C[520]))))) { (void)js_call(pick_844, 3, Vs({ S(W[354]), S(W[355]), S(W[408]) })); }
if ((eq(get(get(av_839, W[357], &C[521]), W[327], &C[522]), b117(S(W[357]), S(W[409]))))) { (void)js_call(pick_844, 3, Vs({ S(W[357]), S(W[358]), S(W[410]) })); } }
set(av_839, W[362], js_objlit(KT[65], Vs({ (((num(js_call(d_838, 0, nullptr)) < 0.5f)) ? b117(S(W[362]), js_call(one_842, 1, Vs({ js_arr(Vs({ S(W[363]), S(W[411]) }), 2) }))) : js_call(any_840, 1, Vs({ N(js_len(get(b115(S(W[362])), W[332], &C[523]))) }))), (((num(js_call(d_838, 0, nullptr)) < 0.8f)) ? N((float)(0)) : js_add((float)(1), js_call(any_840, 1, Vs({ N(js_len(get(COLORS_782, W[348], &C[524]))) })))), js_call(near_841, 1, Vs({ N(0.45f) })) }), 3), &C[525]);
if ((eq(get(get(av_839, W[354], &C[526]), W[328], &C[527]), get(get(av_839, W[350], &C[528]), W[328], &C[529])))) { set(get(av_839, W[354], &C[533]), W[328], val(fmodf(num(js_add(get(get(av_839, W[350], &C[530]), W[328], &C[531]), (float)(3))), js_len(get(COLORS_782, W[348], &C[532])))), &C[534]); }
return av_839;
return UNDEF;
}
static V w130(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b130((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b138(V *E, V a_857) {
return js_arr(Vs({ get(E[0], W[331], &C[538]), a_857 }), 2);
}
static V w138(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b138(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b137(V p_856) {
return ({ V t_905 = js_arr(nullptr, 0); js_push(t_905, js_arr(Vs({ get(p_856, W[331], &C[535]), S(W[327]) }), 2)); js_push_all(t_905, (tru(get(p_856, W[334], &C[536])) ? js_arr(Vs({ js_arr(Vs({ get(p_856, W[331], &C[537]), S(W[328]) }), 2) }), 1) : js_arr(nullptr, 0))); js_push_all(t_905, js_mcall(b118(p_856), W[268], M_map, 1, Vs({ js_fn(w138, Vs({ p_856 }), 1) }))); t_905; });
}
static V w137(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b137((n > 0 ? A[0] : UNDEF))); }
/* list, avatar-parts.js:81 */
static V b136(V l_855) {
return js_mcall(l_855, W[413], M_flatMap, 1, Vs({ js_fn(w137, nullptr, 0) }));
}
static V w136(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b136((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:85 */
static bool b148(V p_871) {
return !tru(get(p_871, W[369], &C[539]));
}
static V w148(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b148((n > 0 ? A[0] : UNDEF))); }
/* isSlider, avatar-parts.js:82 */
static bool b144(V k_863) {
return ((js_len(k_863) > (float)(1)));
}
static V w144(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b144((n > 0 ? A[0] : UNDEF))); }
/* read, avatar-parts.js:84 */
static V b147(V text_867) {
V t_868 = js_mcall(S(js_tostr(({ auto t_904 = text_867; tru(t_904) ? t_904 : S(W[412]); }))), W[31], M_trim, 0, nullptr); (void)t_868;
float least_869 = ((float)(1) + js_len(b136(js_mcall(PARTS_787, W[272], M_filter, 1, Vs({ js_fn(w148, nullptr, 0) }))))); (void)least_869;
if ((((!eq(idx(t_868, 0), S(W[414]))) || ((js_len(t_868) < least_869))) || ((js_len(t_868) > (js_len(fields_804) + (float)(1)))))) { return NUL_(); }
V av_870 = b124(); (void)av_870;
{ int i_872 = 0; (void)i_872; for (; (((float)(i_872) < (js_len(t_868) - (float)(1)))); i_872++) { V t_906 = idx(fields_804, i_872); V id_873 = idx(t_906, 0); (void)id_873; V k_874 = idx(t_906, 1); (void)k_874;
V n_875 = js_mcall(ABC_802, W[333], M_indexOf, 1, Vs({ idx(t_868, (i_872 + 1)) })); (void)n_875;
V p_876 = b115(id_873); (void)p_876;
if (((((((num(n_875) < (float)(0))) || ((eq(k_874, S(W[327]))) && ((num(n_875) >= js_len(get(p_876, W[332], &C[540])))))) || ((eq(k_874, S(W[328]))) && ((num(n_875) >= js_len(idx(COLORS_782, get(p_876, W[334], &C[541]))))))) || ((eq(k_874, S(W[222]))) && ((num(n_875) > js_len(get(COLORS_782, W[348], &C[542])))))) || ((b144(k_874)) && ((num(n_875) > (float)(50)))))) { return NUL_(); }
setidx(idx(av_870, id_873), k_874, ((b144(k_874)) ? N((num(n_875) / (float)(50))) : n_875)); } }
return av_870;
return UNDEF;
}
static V w147(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b147((n > 0 ? A[0] : UNDEF))); }
/* palette, avatar-parts.js:43 */
static V b120(V p_815, V attr_816) {
return ((eq(attr_816, TRIM_786)) ? ({ V t_908 = js_arr(nullptr, 0); js_push(t_908, S(W[412])); js_push_all(t_908, get(COLORS_782, W[348], &C[545])); t_908; }) : idx(COLORS_782, get(p_815, W[334], &C[546])));
}
static V w120(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b120((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b139(V p_858) {
return !tru(get(p_858, W[369], &C[547]));
}
static V w139(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b139((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b140(V p_859) {
return (eq(get(p_859, W[369], &C[548]), N((float)(1))));
}
static V w140(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b140((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b141(V p_860) {
return js_mcall(get(p_860, W[45], &C[549]), W[267], M_includes, 1, Vs({ TRIM_786 }));
}
static V w141(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b141((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b142(V p_861) {
return js_arr(Vs({ get(p_861, W[331], &C[550]), S(W[222]) }), 2);
}
static V w142(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b142((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b143(V p_862) {
return (eq(get(p_862, W[369], &C[551]), N((float)(2))));
}
static V w143(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b143((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:83 */
static V b146(V *E, V p_910) {
V id_865 = idx(p_910, 0); (void)id_865; V k_866 = idx(p_910, 1); (void)k_866; return idx(ABC_802, mx((float)(0), mn((js_len(ABC_802) - (float)(1)), num(((b144(k_866)) ? N(rnd((num(idx(idx(E[0], id_865), k_866)) * (float)(50)))) : idx(idx(E[0], id_865), k_866))))));
}
static V w146(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b146(E, (n > 0 ? A[0] : UNDEF))); }
/* code, avatar-parts.js:83 */
static V b145(V av_864) {
return js_add(S(W[414]), js_mcall(js_mcall(fields_804, W[268], M_map, 1, Vs({ js_fn(w146, Vs({ av_864 }), 1) })), W[643], M_join, 1, Vs({ S(W[412]) })));
}
static V w145(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b145((n > 0 ? A[0] : UNDEF))); }
/* hand, avatar-parts.js:89 */
static V b149(V av_877) {
return ({ auto t_911 = ({ auto t_912 = idx(get(COLORS_782, W[362], &C[552]), get(get(av_877, W[362], &C[553]), W[328], &C[554])); tru(t_912) ? t_912 : idx(GLOVES_783, idx(get(b115(S(W[362])), W[332], &C[555]), get(get(av_877, W[362], &C[556]), W[327], &C[557]))); }); tru(t_911) ? t_911 : idx(get(COLORS_782, W[468], &C[558]), get(get(av_877, W[329], &C[559]), W[328], &C[560])); });
}
static V w149(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b149((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b150(V av_878, V id_879, V attr_880) {
return ((eq(attr_880, TRIM_786)) ? js_mcall(get(js_global("window"), W[644], &C[561]), W[645], M_none, 1, Vs({ idx(idx(COLORS_782, get(b115(id_879), W[334], &C[562])), get(idx(av_878, id_879), W[328], &C[563])) })) : ((eq(id_879, S(W[362]))) ? b149(av_878) : idx(get(COLORS_782, W[468], &C[564]), get(get(av_878, W[329], &C[565]), W[328], &C[566]))));
}
static V w150(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b150((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b151(V av_881, V id_882) {
return (tru(get(idx(av_881, id_882), W[222], &C[567])) ? idx(get(COLORS_782, W[348], &C[568]), (num(get(idx(av_881, id_882), W[222], &C[569])) - (float)(1))) : NUL_());
}
static V w151(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b151((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b152(V av_883, V id_884) {
return idx(idx(COLORS_782, get(b115(id_884), W[334], &C[570])), get(idx(av_883, id_884), W[328], &C[571]));
}
static V w152(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b152((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b153(V av_885, V id_886) {
return idx(get(b115(id_886), W[332], &C[572]), get(idx(av_885, id_886), W[327], &C[573]));
}
static V w153(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b153((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
static __attribute__((noinline)) V part58(void) { return js_objlit(KT[66], Vs({ js_arr(Vs({ S(W[415]), S(W[416]), S(W[417]), S(W[418]), S(W[419]), S(W[420]), S(W[421]), S(W[422]), S(W[423]), S(W[424]), S(W[425]), S(W[426]), S(W[427]), S(W[428]), S(W[0]) }), 15), js_arr(Vs({ S(W[0]), S(W[429]), S(W[430]), S(W[431]), S(W[432]), S(W[433]), S(W[434]), S(W[435]), S(W[436]), S(W[437]), S(W[438]), S(W[439]), S(W[360]), S(W[440]), S(W[441]), S(W[442]), S(W[424]) }), 17), js_arr(Vs({ S(W[0]), S(W[443]), S(W[444]), S(W[445]), S(W[446]), S(W[447]), S(W[448]), S(W[449]), S(W[450]), S(W[451]), S(W[452]), S(W[453]) }), 12), js_arr(Vs({ S(W[412]), S(W[452]), S(W[454]), S(W[455]), S(W[456]), S(W[457]), S(W[440]), S(W[0]) }), 8), js_arr(Vs({ S(W[0]), S(W[424]), S(W[352]), S(W[458]), S(W[459]), S(W[356]), S(W[460]), S(W[442]), S(W[461]), S(W[462]), S(W[463]), S(W[464]), S(W[349]), S(W[456]), S(W[360]), S(W[465]), S(W[440]), S(W[466]), S(W[432]), S(W[467]) }), 20) }), 5); }
/* the script avatar-parts.js */
static void s154(void) {
change_799 = js_fn(w127, nullptr, 0); dice_800 = js_fn(w128, nullptr, 0); random_801 = js_fn(w130, nullptr, 0); read_807 = js_fn(w147, nullptr, 0); 
COLORS_782 = part58();
set(COLORS_782, W[362], ({ V t_907 = js_arr(nullptr, 0); js_push(t_907, S(W[412])); js_push_all(t_907, get(COLORS_782, W[348], &C[543])); t_907; }), &C[544]);
GLOVES_783 = js_objlit(KT[67], Vs({ S(W[349]), S(W[352]), S(W[349]), S(W[459]), S(W[459]) }), 5);
STYLE_784 = S(W[23]);
COLOR_785 = S(W[30]);
TRIM_786 = S(W[31]);
PARTS_787 = js_arr(Vs({ js_objlit(KT[68], Vs({ S(W[329]), S(W[475]), js_arr(Vs({ S(W[476]) }), 1), S(W[468]), S(W[477]), js_arr(Vs({ STYLE_784, S(W[25]), S(W[26]), COLOR_785 }), 4), js_arr(Vs({ S(W[335]), S(W[364]) }), 2) }), 7), js_objlit(KT[69], Vs({ S(W[215]), S(W[481]), js_arr(Vs({ S(W[482]), N(1.75f) }), 2), js_arr(Vs({ STYLE_784, S(W[24]) }), 2), js_arr(Vs({ S(W[336]), S(W[365]), S(W[371]), S(W[483]), S(W[484]), S(W[397]), S(W[485]) }), 7) }), 5), js_objlit(KT[70], Vs({ S(W[161]), S(W[486]), js_arr(Vs({ S(W[161]), N(2.35f) }), 2), S(W[161]), js_arr(Vs({ STYLE_784, S(W[27]), S(W[24]), COLOR_785 }), 4), js_arr(Vs({ S(W[337]), S(W[386]), S(W[387]), S(W[379]), S(W[388]), S(W[389]), S(W[377]), S(W[378]), S(W[390]), S(W[391]), S(W[370]), S(W[371]), S(W[372]), S(W[366]), S(W[373]), S(W[374]), S(W[375]), S(W[380]), S(W[376]), S(W[392]), S(W[381]), S(W[393]), S(W[382]), S(W[383]), S(W[394]), S(W[395]), S(W[384]), S(W[385]) }), 28) }), 6), js_objlit(KT[70], Vs({ S(W[244]), S(W[487]), js_arr(Vs({ S(W[482]), N(1.45f) }), 2), S(W[244]), js_arr(Vs({ STYLE_784, S(W[24]), S(W[28]), COLOR_785 }), 4), js_arr(Vs({ S(W[338]), S(W[336]), S(W[399]), S(W[398]), S(W[367]), S(W[488]), S(W[489]), S(W[490]), S(W[400]), S(W[491]), S(W[492]), S(W[493]), S(W[494]), S(W[495]), S(W[496]) }), 15) }), 6), js_objlit(KT[70], Vs({ S(W[339]), S(W[497]), js_arr(Vs({ S(W[482]), N(1.45f) }), 2), S(W[161]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[340]), S(W[396]), S(W[368]), S(W[498]), S(W[499]), S(W[500]), S(W[501]), S(W[502]), S(W[344]) }), 9) }), 6), js_objlit(KT[69], Vs({ S(W[80]), S(W[503]), js_arr(Vs({ S(W[482]), N(1.45f) }), 2), js_arr(Vs({ STYLE_784, S(W[24]) }), 2), js_arr(Vs({ S(W[341]), S(W[404]), S(W[405]), S(W[371]), S(W[484]), S(W[504]), S(W[505]), S(W[506]), S(W[489]), S(W[344]), S(W[507]), S(W[400]) }), 12) }), 5), js_objlit(KT[70], Vs({ S(W[79]), S(W[508]), js_arr(Vs({ S(W[482]), N(1.45f) }), 2), S(W[469]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[342]), S(W[401]), S(W[402]), S(W[403]), S(W[396]), S(W[509]), S(W[510]), S(W[511]), S(W[512]), S(W[513]), S(W[514]), S(W[515]), S(W[516]), S(W[517]), S(W[518]) }), 15) }), 6), js_objlit(KT[70], Vs({ S(W[343]), S(W[519]), js_arr(Vs({ S(W[482]), N(1.6f) }), 2), S(W[161]), js_arr(Vs({ STYLE_784, S(W[27]), COLOR_785 }), 3), js_arr(Vs({ S(W[344]), S(W[520]), S(W[521]), S(W[522]), S(W[523]), S(W[524]), S(W[525]), S(W[526]), S(W[527]), S(W[528]) }), 10) }), 6), js_objlit(KT[71], Vs({ S(W[359]), S(W[529]), N((float)(1)), js_arr(Vs({ S(W[482]), N(1.45f) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[344]), S(W[530]), S(W[531]), S(W[532]), S(W[533]), S(W[534]), S(W[491]), S(W[535]), S(W[536]) }), 9) }), 7), js_objlit(KT[69], Vs({ S(W[162]), S(W[537]), js_arr(Vs({ S(W[482]), N(1.6f) }), 2), js_arr(Vs({ STYLE_784, S(W[24]) }), 2), js_arr(Vs({ S(W[336]), S(W[397]), S(W[538]), S(W[539]) }), 4) }), 5), js_objlit(KT[70], Vs({ S(W[345]), S(W[540]), js_arr(Vs({ S(W[482]), N(1.5f) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[344]), S(W[336]), S(W[483]), S(W[541]), S(W[542]), S(W[543]), S(W[544]), S(W[491]), S(W[545]), S(W[493]), S(W[546]), S(W[547]) }), 12) }), 6), js_objlit(KT[70], Vs({ S(W[346]), S(W[548]), js_arr(Vs({ S(W[482]), N(1.9f) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[344]), S(W[347]), S(W[483]), S(W[510]), S(W[549]), S(W[550]), S(W[551]), S(W[552]) }), 8) }), 6), js_objlit(KT[70], Vs({ S(W[160]), S(W[553]), js_arr(Vs({ S(W[160]), N(2.45f) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785, TRIM_786 }), 4), js_arr(Vs({ S(W[344]), S(W[554]), S(W[555]), S(W[556]), S(W[557]), S(W[558]), S(W[559]), S(W[560]), S(W[561]), S(W[562]), S(W[563]), S(W[564]), S(W[565]), S(W[566]), S(W[567]), S(W[568]), S(W[569]), S(W[570]), S(W[571]), S(W[572]), S(W[573]), S(W[574]), S(W[575]), S(W[576]) }), 24) }), 6), js_objlit(KT[70], Vs({ S(W[350]), S(W[577]), js_arr(Vs({ S(W[578]), N(2.2f) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), S(W[29]), COLOR_785, TRIM_786 }), 5), js_arr(Vs({ S(W[351]), S(W[579]), S(W[580]), S(W[407]), S(W[581]), S(W[582]), S(W[583]), S(W[406]), S(W[584]), S(W[585]), S(W[586]), S(W[587]), S(W[489]), S(W[588]), S(W[589]), S(W[590]), S(W[591]), S(W[592]) }), 18) }), 6), js_objlit(KT[70], Vs({ S(W[186]), S(W[593]), js_arr(Vs({ S(W[578]), N(1.6f) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[344]), S(W[353]), S(W[594]), S(W[595]), S(W[596]), S(W[597]), S(W[598]), S(W[599]), S(W[571]), S(W[600]) }), 10) }), 6), js_objlit(KT[71], Vs({ S(W[362]), S(W[601]), N((float)(2)), js_arr(Vs({ S(W[362]), N(2.05f) }), 2), S(W[362]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[363]), S(W[411]), S(W[602]), S(W[603]), S(W[604]), S(W[605]), S(W[575]), S(W[340]), S(W[470]), S(W[471]), S(W[472]), S(W[606]), S(W[607]), S(W[473]), S(W[474]) }), 15) }), 7), js_objlit(KT[70], Vs({ S(W[354]), S(W[608]), js_arr(Vs({ S(W[609]), N((float)(2)) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), S(W[27]), COLOR_785, TRIM_786 }), 5), js_arr(Vs({ S(W[355]), S(W[610]), S(W[484]), S(W[611]), S(W[408]), S(W[612]), S(W[613]), S(W[614]), S(W[615]), S(W[616]), S(W[617]), S(W[618]), S(W[619]), S(W[591]) }), 14) }), 6), js_objlit(KT[70], Vs({ S(W[357]), S(W[620]), js_arr(Vs({ S(W[621]), N(1.3f) }), 2), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785, TRIM_786 }), 4), js_arr(Vs({ S(W[358]), S(W[622]), S(W[410]), S(W[623]), S(W[624]), S(W[409]), S(W[625]), S(W[626]), S(W[627]), S(W[628]), S(W[629]), S(W[630]), S(W[631]), S(W[632]) }), 14) }), 6), js_objlit(KT[71], Vs({ S(W[361]), S(W[633]), N((float)(1)), js_arr(Vs({ S(W[476]) }), 1), S(W[348]), js_arr(Vs({ STYLE_784, S(W[24]), COLOR_785 }), 3), js_arr(Vs({ S(W[344]), S(W[634]), S(W[635]), S(W[636]), S(W[637]), S(W[638]), S(W[639]), S(W[640]), S(W[641]) }), 9) }), 7) }), 19);
ATTR_788 = js_objlit(KT[1], Vs({ S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]) }), 9);
ENDS_789 = js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[32]), S(W[33]) }), 2), js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2), js_arr(Vs({ S(W[39]), S(W[28]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2) }), 6);
part_790 = js_fn(w115, nullptr, 0);
of_791 = js_fn(w117, nullptr, 0);
sliders_792 = js_fn(w118, nullptr, 0);
palette_793 = js_fn(w120, nullptr, 0);
col_794 = js_fn(w121, nullptr, 0);
set_795 = js_fn(w122, nullptr, 0);
MAN_796 = js_fn(w124, nullptr, 0);
WOMAN_797 = js_fn(w125, nullptr, 0);
copy_798 = js_fn(w126, nullptr, 0);



ABC_802 = S(W[642]);
list_803 = js_fn(w136, nullptr, 0);
fields_804 = ({ V t_909 = js_arr(nullptr, 0); js_push_all(t_909, b136(js_mcall(PARTS_787, W[272], M_filter, 1, Vs({ js_fn(w139, nullptr, 0) })))); js_push_all(t_909, b136(js_mcall(PARTS_787, W[272], M_filter, 1, Vs({ js_fn(w140, nullptr, 0) })))); js_push_all(t_909, js_mcall(js_mcall(PARTS_787, W[272], M_filter, 1, Vs({ js_fn(w141, nullptr, 0) })), W[268], M_map, 1, Vs({ js_fn(w142, nullptr, 0) }))); js_push_all(t_909, b136(js_mcall(PARTS_787, W[272], M_filter, 1, Vs({ js_fn(w143, nullptr, 0) })))); t_909; });
isSlider_805 = js_fn(w144, nullptr, 0);
code_806 = js_fn(w145, nullptr, 0);

hand_808 = js_fn(w149, nullptr, 0);
set(js_global("window"), W[660], js_objlit(KT[72], Vs({ PARTS_787, COLORS_782, ATTR_788, ENDS_789, part_790, of_791, sliders_792, palette_793, js_fn(w150, nullptr, 0), hand_808, js_fn(w151, nullptr, 0), MAN_796, WOMAN_797, copy_798, change_799, random_801, dice_800, code_806, read_807, js_fn(w152, nullptr, 0), js_fn(w153, nullptr, 0) }), 21), &C[574]);

}
/* from, avatar-moves.js:102 */
static float b165(V *E, float a_971, float b_972) {
return (a_971 + ((b_972 - a_971) * num(js_call(E[0], 0, nullptr))));
}
static V w165(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b165(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* hand, avatar-moves.js:103 */
static V b166(V *E) {
V a_973 = js_call(E[0], 2, Vs({ N((-1.2f)), N(1.65f) })); (void)a_973;
V l_974 = js_call(E[0], 2, Vs({ N(0.62f), N(0.98f) })); (void)l_974;
V f_975 = js_call(E[0], 2, Vs({ N((-0.15f)), N(0.5f) })); (void)f_975;
return js_arr(Vs({ N(((cosf(num(a_973)) * num(l_974)) * ((float)(1) - (fabsf(num(f_975)) * 0.3f)))), N((sinf(num(a_973)) * num(l_974))), f_975 }), 3);
return UNDEF;
}
static V w166(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b166(E)); }
/* foot, avatar-moves.js:104 */
static V b168(V *E, V m_982) {
return ((eq(N((float)(num(E[0]))), m_982)) ? js_arr(Vs({ js_call(E[1], 2, Vs({ N(0.05f), N(0.55f) })), js_call(E[1], 2, Vs({ N(0.1f), N(0.6f) })), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.45f) })) }), 3) : js_arr(Vs({ (tru(num(E[0])) ? js_call(E[1], 2, Vs({ N(0.02f), N(0.1f) })) : E[2]), N((float)(0)), N((float)(0)) }), 3));
}
static V w168(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b168(E, (n > 0 ? A[0] : UNDEF))); }
/* q, avatar-moves.js:10 */
static V b157(V p_994) {
V o_942 = p_994; (void)o_942; return ({ V t_996 = ({ V t_997 = js_arr(nullptr, 0); js_push(t_997, js_objlit(nullptr, nullptr, 0)); js_push(t_997, STAND_913); js_push_all(t_997, o_942); t_997; }); V t_995 = idx(t_996, 0); for (int i_ = 1; i_ < t_996.o->n; i_++) js_assign(t_995, t_996.o->v[i_]); t_995; });
}
static V w157(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b157(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* pose, avatar-moves.js:104 */
static V b167(V *E) {
bool low_976 = (num(js_call(E[0], 0, nullptr)) < 0.3f); (void)low_976;
int up_977 = (((num(js_call(E[0], 0, nullptr)) < 0.45f)) ? 0 : (((num(js_call(E[0], 0, nullptr)) < 0.5f)) ? 1 : 2)); (void)up_977;
V w_978 = js_call(E[1], 2, Vs({ N(0.12f), N(0.34f) })); (void)w_978;
V foot_979 = js_fn(w168, Vs({ val(up_977), E[1], w_978 }), 3); (void)foot_979;
V R_980 = js_call(E[2], 0, nullptr); (void)R_980;
V L_981 = (((num(js_call(E[0], 0, nullptr)) < 0.35f)) ? R_980 : js_call(E[2], 0, nullptr)); (void)L_981;
return b157(js_arr(Vs({ js_objlit(KT[73], Vs({ ((low_976) ? js_call(E[1], 2, Vs({ N(0.62f), N(0.78f) })) : js_call(E[1], 2, Vs({ N(0.86f), N(0.97f) }))), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.1f) })), js_call(E[1], 2, Vs({ N((-0.24f)), N(0.24f) })), js_call(E[1], 2, Vs({ N((-0.12f)), N(0.25f) })), js_call(E[1], 2, Vs({ N((-0.5f)), N(0.5f) })), js_arr(Vs({ js_call(E[1], 2, Vs({ N((-0.15f)), N(0.15f) })), js_call(E[1], 2, Vs({ N((-0.3f)), N(0.3f) })), js_call(E[1], 2, Vs({ N((-0.4f)), N(0.4f) })) }), 3), L_981, R_980, js_call(foot_979, 1, Vs({ N((float)(1)) })), js_call(foot_979, 1, Vs({ N((float)(2)) })), js_call(E[1], 2, Vs({ N((float)(0)), N(1.2f) })), N((((num(js_call(E[0], 0, nullptr)) < 0.3f)) ? 0.4f : (float)(0))) }), 12) }), 1));
return UNDEF;
}
static V w167(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b167(E)); }
/* put, avatar-moves.js:105 */
static V b169(V *E, V P_983, V dt_984) {
P_983 = ({ V t_998 = js_objlit(nullptr, nullptr, 0); js_assign(t_998, P_983); js_put(t_998, W[81], js_add(get(P_983, W[81], &C[576]), E[0].o->v[0])); t_998; });
(void)js_mcall(E[1], W[239], M_push, 1, Vs({ ({ V t_999 = js_objlit(nullptr, nullptr, 0); js_put(t_999, W[222], E[2].o->v[0]); js_assign(t_999, P_983); t_999; }) }));
bset(E[2].o, js_add(E[2].o->v[0], dt_984));
return UNDEF;
}
static V w169(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b169(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* flip, avatar-moves.js:11 */
static V b158(V P_943) {
return ({ V t_1000 = js_objlit(nullptr, nullptr, 0); js_assign(t_1000, P_943); js_put(t_1000, W[662], get(P_943, W[663], &C[577])); js_put(t_1000, W[663], get(P_943, W[662], &C[578])); js_put(t_1000, W[664], get(P_943, W[94], &C[579])); js_put(t_1000, W[94], get(P_943, W[664], &C[580])); js_put(t_1000, W[296], N((-num(get(P_943, W[296], &C[581]))))); js_put(t_1000, W[327], N((-num(get(P_943, W[327], &C[582]))))); js_put(t_1000, W[87], N((-num(get(P_943, W[87], &C[583]))))); js_put(t_1000, W[314], js_arr(Vs({ idx(get(P_943, W[314], &C[584]), 0), N((-num(idx(get(P_943, W[314], &C[585]), 1)))), N((-num(idx(get(P_943, W[314], &C[586]), 2)))) }), 3)); js_put(t_1000, W[81], N((-num(get(P_943, W[81], &C[587]))))); js_put(t_1000, W[666], N((-num(get(P_943, W[666], &C[588]))))); js_put(t_1000, W[317], N((-num(get(P_943, W[317], &C[589]))))); t_1000; });
}
static V w158(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b158((n > 0 ? A[0] : UNDEF))); }
/* UPS, avatar-moves.js:118 */
static V b170() {
return b157(js_arr(Vs({ UP_920, js_objlit(KT[74], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), N(0.97f) }), 4) }), 2));
return UNDEF;
}
static V w170(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b170()); }
/* dance, avatar-moves.js:100 */
static V b164(V seed_960) {
if (tru(idx(made_939, seed_960))) { return idx(made_939, seed_960); }
V d_961 = js_mcall(get(js_global("window"), W[660], &C[575]), W[657], M_none, 1, Vs({ js_add(seed_960, (float)(7)) })); (void)d_961;
V from_962 = js_fn(w165, Vs({ d_961 }), 1); (void)from_962;
V keys_963 = js_arr(nullptr, 0); (void)keys_963;
float B_964 = 0.46f; (void)B_964;
Obj *t_965 = box(val(0));
Obj *turn_966 = box(val(0));
V hand_967 = js_fn(w166, Vs({ from_962 }), 1); (void)hand_967;
V pose_968 = js_fn(w167, Vs({ d_961, from_962, hand_967 }), 3); (void)pose_968;
V put_969 = js_fn(w169, Vs({ O(turn_966), keys_963, O(t_965) }), 3); (void)put_969;
{ int bar_985 = 0; (void)bar_985; for (; ((bar_985 < 8)); bar_985++) { V A_986 = js_call(pose_968, 0, nullptr); (void)A_986;
V C_987 = (((num(js_call(d_961, 0, nullptr)) < 0.6f)) ? b158(A_986) : js_call(pose_968, 0, nullptr)); (void)C_987;
V kind_988 = js_call(d_961, 0, nullptr); (void)kind_988;
if (((num(kind_988) < 0.16f))) { (void)js_call(put_969, 2, Vs({ ({ V t_1001 = js_objlit(nullptr, nullptr, 0); js_assign(t_1001, A_986); js_put(t_1001, W[123], N(0.7f)); js_put(t_1001, W[664], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1001, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1001; }), N((B_964 * 0.5f)) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1002 = js_objlit(nullptr, nullptr, 0); js_assign(t_1002, A_986); js_put(t_1002, W[123], N((float)(1))); js_put(t_1002, W[319], N((float)(1))); t_1002; }), N((B_964 * 0.55f)) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1003 = js_objlit(nullptr, nullptr, 0); js_assign(t_1003, C_987); js_put(t_1003, W[319], N((float)(1))); js_put(t_1003, W[123], N(0.85f)); js_put(t_1003, W[664], js_arr(Vs({ js_call(from_962, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_962, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1003, W[94], js_arr(Vs({ js_call(from_962, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_962, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); t_1003; }), N((B_964 * 0.55f)) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1004 = js_objlit(nullptr, nullptr, 0); js_assign(t_1004, C_987); js_put(t_1004, W[123], N(0.9f)); js_put(t_1004, W[664], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1004, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1004; }), N((B_964 * 0.4f)) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1005 = js_objlit(nullptr, nullptr, 0); js_assign(t_1005, C_987); js_put(t_1005, W[123], N(0.7f)); js_put(t_1005, W[664], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1005, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_1005; }), N(B_964) })); } else { if (((num(kind_988) < 0.32f))) { int m_989 = (((num(js_call(d_961, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_989;
(void)js_call(put_969, 2, Vs({ A_986, N(B_964) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1006 = js_objlit(nullptr, nullptr, 0); js_assign(t_1006, C_987); js_put(t_1006, W[664], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1006, W[94], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); js_put(t_1006, W[667], N((float)(1))); t_1006; }), N((B_964 * 1.5f)) }));
bset(turn_966, js_add(turn_966->v[0], (float)((m_989 * (((num(js_call(d_961, 0, nullptr)) < 0.4f)) ? 2 : 1)))));
(void)js_call(put_969, 2, Vs({ ({ V t_1007 = js_objlit(nullptr, nullptr, 0); js_assign(t_1007, C_987); js_put(t_1007, W[664], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1007, W[94], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); t_1007; }), N((B_964 * 0.5f)) })); } else { if (((num(kind_988) < 0.42f))) { int m_990 = (((num(js_call(d_961, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_990;
(void)js_call(put_969, 2, Vs({ ({ V t_1008 = js_objlit(nullptr, nullptr, 0); js_assign(t_1008, b170()); js_put(t_1008, W[123], N(0.9f)); js_put(t_1008, W[667], N((float)(1))); js_put(t_1008, W[666], N((0.06f * (float)(m_990)))); t_1008; }), N(B_964) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1009 = js_objlit(nullptr, nullptr, 0); js_assign(t_1009, b170()); js_put(t_1009, W[664], js_arr(Vs({ js_call(from_962, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_962, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_962, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_1009, W[94], js_arr(Vs({ js_call(from_962, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_962, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_962, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_1009, W[666], N((0.5f * (float)(m_990)))); t_1009; }), N(B_964) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1010 = js_objlit(nullptr, nullptr, 0); js_assign(t_1010, b170()); js_put(t_1010, W[664], js_arr(Vs({ js_call(from_962, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_962, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1010, W[94], js_arr(Vs({ js_call(from_962, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_962, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_1010, W[666], N((0.5f * (float)(m_990)))); t_1010; }), N(B_964) }));
(void)js_call(put_969, 2, Vs({ ({ V t_1011 = js_objlit(nullptr, nullptr, 0); js_assign(t_1011, b170()); js_put(t_1011, W[666], N((float)((1 * m_990)))); js_put(t_1011, W[664], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1011, W[94], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); t_1011; }), N(B_964) }));
set(idx(keys_963, (js_len(keys_963) - (float)(1))), W[204], val(m_990), &C[590]); } else { (void)js_call(put_969, 2, Vs({ A_986, N(B_964) }));
(void)js_call(put_969, 2, Vs({ C_987, N(B_964) }));
if (((num(js_call(d_961, 0, nullptr)) < 0.5f))) { (void)js_call(put_969, 2, Vs({ A_986, N(B_964) }));
(void)js_call(put_969, 2, Vs({ C_987, N(B_964) })); } } } } } }
V over_970 = val(0); (void)over_970;
{ V l_1012 = keys_963; if (l_1012.t != T_OBJ || l_1012.o->kind != K_ARR) js_bad("for of"); else for (int i_1013 = 0; i_1013 < l_1012.o->n; i_1013++) { V K_991 = l_1012.o->v[i_1013]; (void)K_991; { ({ V t_1015 = K_991;  auto t_1017 = js_add(get(t_1015, W[666], &C[591]), over_970); set(t_1015, W[666], t_1017, &C[591]); (void)0; });
if (tru(get(K_991, W[204], &C[592]))) { over_970 = js_add(over_970, get(K_991, W[204], &C[593])); } } } }
(void)js_mcall(keys_963, W[239], M_push, 1, Vs({ ({ V t_1018 = js_objlit(nullptr, nullptr, 0); js_assign(t_1018, idx(keys_963, 0)); js_put(t_1018, W[222], t_965->v[0]); js_put(t_1018, W[81], js_add(get(idx(keys_963, 0), W[81], &C[594]), turn_966->v[0])); js_put(t_1018, W[666], js_add(get(idx(keys_963, 0), W[666], &C[595]), over_970)); t_1018; }) }));
return ({ auto t_1019 = js_objlit(KT[75], Vs({ js_add(S(W[668]), seed_960), js_add(S(W[669]), seed_960), S(W[670]), keys_963, N((float)(1)) }), 5); setidx(made_939, seed_960, t_1019); t_1019; });
return UNDEF;
}
static V w164(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b164((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:12 */
static V b160(V p_1021) {
V t_949 = idx(p_1021, 0); (void)t_949; V o_950 = js_slice(p_1021, 1); (void)o_950; return ({ V t_1022 = js_objlit(nullptr, nullptr, 0); js_put(t_1022, W[222], t_949); js_assign(t_1022, ({ V t_1023 = ({ V t_1024 = js_arr(nullptr, 0); js_push_all(t_1024, o_950); t_1024; }); w157(nullptr, t_1023.o->n, t_1023.o->v); })); t_1022; });
}
static V w160(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b160((n > 0 ? A[0] : UNDEF))); }
/* move, avatar-moves.js:12 */
static V b159(V id_944, V name_945, V group_946, V keys_947, V more_948) {
return js_mcall(M_915, W[239], M_push, 1, Vs({ ({ V t_1020 = js_objlit(nullptr, nullptr, 0); js_put(t_1020, W[331], id_944); js_put(t_1020, W[478], name_945); js_put(t_1020, W[671], group_946); js_put(t_1020, W[672], js_mcall(keys_947, W[268], M_map, 1, Vs({ js_fn(w160, nullptr, 0) }))); js_put(t_1020, W[673], N((float)(0))); js_assign(t_1020, more_948); t_1020; }) }));
}
static V w159(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b159((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-moves.js:14 */
static V b162(V *E, V p_1026) {
V t_954 = idx(p_1026, 0); (void)t_954; V o_955 = js_slice(p_1026, 1); (void)o_955; V P_956 = b158(({ V t_1027 = ({ V t_1028 = js_arr(nullptr, 0); js_push_all(t_1028, o_955); t_1028; }); w157(nullptr, t_1027.o->n, t_1027.o->v); })); (void)P_956;
{ V l_1029 = js_keys(E[0]); for (int i_1030 = 0; i_1030 < l_1029.o->n; i_1030++) { V n_957 = l_1029.o->v[i_1030]; (void)n_957; { ({ V t_1031 = P_956; auto t_1032 = n_957; auto t_1033 = js_add(idx(t_1031, t_1032), idx(E[0], n_957)); setidx(t_1031, t_1032, t_1033); (void)0; }); } } }
return js_arr(Vs({ js_add(t_954, E[1]), P_956 }), 2);
return UNDEF;
}
static V w162(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b162(E, (n > 0 ? A[0] : UNDEF))); }
/* both, avatar-moves.js:14 */
static V b161(V len_951, V keys_952, V on_953) {
if (on_953.t == T_UNDEF) on_953 = js_objlit(nullptr, nullptr, 0); return ({ V t_1025 = js_arr(nullptr, 0); js_push_all(t_1025, keys_952); js_push_all(t_1025, js_mcall(keys_952, W[268], M_map, 1, Vs({ js_fn(w162, Vs({ on_953, len_951 }), 2) }))); t_1025; });
}
static V w161(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b161((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-moves.js:69 */
static V b163(V p_1039) {
V t_958 = idx(p_1039, 0); (void)t_958; V o_959 = js_slice(p_1039, 1); (void)o_959; return ({ V t_1040 = js_arr(nullptr, 0); js_push(t_1040, t_958); js_push_all(t_1040, o_959); js_push(t_1040, js_objlit(KT[119], Vs({ N(0.2f) }), 1)); t_1040; });
}
static V w163(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b163((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static bool b172(V *E, V m_993) {
return (eq(get(m_993, W[331], &C[596]), E[0]));
}
static V w172(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b172(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static V b171(V id_992) {
return ({ auto t_1051 = js_mcall(M_915, W[330], M_find, 1, Vs({ js_fn(w172, Vs({ id_992 }), 1) })); tru(t_1051) ? t_1051 : idx(M_915, 0); });
}
static V w171(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b171((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part60(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(1.1f), js_objlit(KT[78], Vs({ N(0.955f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.03f), N((float)(0)), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[79], Vs({ N(0.05f), N(0.03f), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 3) }), 2), js_arr(Vs({ N(3.3f), js_objlit(KT[80], Vs({ N(0.955f), N(0.05f), N(0.03f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 6) }), 2), js_arr(Vs({ N(4.4f), js_objlit(KT[79], Vs({ N((-0.05f)), N((-0.03f)), js_arr(Vs({ N((float)(0)), N((-0.06f)), N((-0.15f)) }), 3) }), 3) }), 2), js_arr(Vs({ N(5.5f), js_objlit(KT[81], Vs({ N(0.955f), N((-0.05f)), N((-0.03f)) }), 3) }), 2), js_arr(Vs({ N(6.6f) }), 1) }), 7); }
static __attribute__((noinline)) V part61(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.42f), N(0.72f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.12f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.55f), js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[83], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[84], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[84], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[84], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.8f) }), 1) }), 8); }
static __attribute__((noinline)) V part62(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.55f), js_objlit(KT[85], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[85], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.75f) }), 1) }), 4); }
static __attribute__((noinline)) V part63(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[88], Vs({ N(0.5f), N(0.5f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), N(0.05f) }), 6) }), 2), js_arr(Vs({ N(1.05f), js_objlit(KT[89], Vs({ N(0.05f), N(0.12f), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[89], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[90], Vs({ N(0.05f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f), js_arr(Vs({ N((float)(0)), N(0.14f), N((-0.3f)) }), 3) }), 9) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[89], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2) }), 6); }
static __attribute__((noinline)) V part64(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[92], Vs({ N(0.5f), N(0.4f), N((-0.05f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[93], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[94], Vs({ N(0.06f), N((-0.04f)), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(4.2f), js_objlit(KT[95], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 7) }), 2) }), 5); }
static __attribute__((noinline)) V part68(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.18f), js_objlit(KT[113], Vs({ N(0.82f), N(0.15f) }), 2) }), 2), js_arr(Vs({ N(0.26f), js_objlit(KT[114], Vs({ N(0.98f), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.42f), js_objlit(KT[115], Vs({ N(0.93f), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), N((float)(1)), N(0.5f) }), 7) }), 2), js_arr(Vs({ N(0.56f), js_objlit(KT[116], Vs({ N(0.9f), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[116], Vs({ N(0.8f), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[117], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(1.02f) }), 1) }), 8); }
static __attribute__((noinline)) V part74(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[141], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.45f), js_objlit(KT[142], Vs({ N((float)(1)), N(0.97f), N(0.235f), N(0.22f), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 8) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[141], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 3); }
static __attribute__((noinline)) V part75(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), js_objlit(KT[143], Vs({ N(0.88f), N((-0.6f)), js_arr(Vs({ N(0.8f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N(0.7f) }), 3), N(0.1f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[144], Vs({ js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), N(0.25f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(1.7f), js_objlit(KT[144], Vs({ js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), N(2.75f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[145], Vs({ js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), N((float)(3)), N(0.92f) }), 4) }), 2), js_arr(Vs({ N(2.5f), js_objlit(KT[119], Vs({ N((float)(3)) }), 1) }), 2) }), 6); }
static __attribute__((noinline)) V part80(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[171], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[172], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[173], Vs({ N((-0.06f)), js_arr(Vs({ N((-0.45f)), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N((-0.12f)), N(0.94f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[172], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part81(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[174], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), js_objlit(KT[175], Vs({ N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.14f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.17f), N(0.5f), N(0.36f) }), 3), js_arr(Vs({ N(0.3f), N((-0.15f)), N(0.52f) }), 3), js_arr(Vs({ N(0.36f), N((-0.7f)), N((-0.38f)) }), 3), N(0.05f), js_arr(Vs({ N((-0.06f)), N(0.08f), N((float)(0)) }), 3), N(0.35f) }), 9) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[174], Vs({ N(0.95f), js_arr(Vs({ N(0.16f), N(0.28f), N(0.3f) }), 3), js_arr(Vs({ N(0.28f), N((-0.4f)), N(0.42f) }), 3), js_arr(Vs({ N(0.32f), N((-0.78f)), N((-0.26f)) }), 3) }), 4) }), 2) }), 3); }
static __attribute__((noinline)) V part82(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[176], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2), js_arr(Vs({ N(0.2f), js_objlit(KT[177], Vs({ N(0.74f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part85(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[112], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[174], Vs({ N(0.98f), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[112], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[186], Vs({ N(0.99f), js_arr(Vs({ N(0.12f), N(0.98f), N(0.72f) }), 3), N((-0.16f)), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), N(0.6f) }), 6) }), 2) }), 4); }
static __attribute__((noinline)) V part86(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[187], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[188], Vs({ N((float)(0)), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 2); }
static __attribute__((noinline)) V part87(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[189], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[189], Vs({ N(0.2f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.08f), N(0.02f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.08f), N(0.42f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.1f) }), 3) }), 7) }), 2) }), 2); }
static __attribute__((noinline)) V part93(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[112], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.08f), js_objlit(KT[114], Vs({ N(0.99f), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[117], Vs({ N(0.97f), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[112], Vs({ N(0.95f), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[112], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2) }), 5); }
static __attribute__((noinline)) V part95(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.7f), js_objlit(KT[93], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[95], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(2.8f), js_objlit(KT[220], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N(0.05f) }), 8) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[220], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N((-0.05f)) }), 8) }), 2) }), 5); }
static __attribute__((noinline)) V part96(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.6f), js_objlit(KT[221], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), N(0.1f), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.5f) }), 3), js_arr(Vs({ N(0.2f), N((-0.8f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[222], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.1f), N(0.1f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), N(0.3f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[223], Vs({ N(0.57f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.12f), N(0.14f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.1f), N((float)(0)) }), 3) }), 7) }), 2) }), 4); }
static __attribute__((noinline)) V part98(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[226], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[227], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[226], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[227], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[228], Vs({ N((-0.22f)), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[226], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2) }), 6); }
static __attribute__((noinline)) V part99(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[208], Vs({ N((-0.3f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.35f), js_objlit(KT[229], Vs({ N((-0.1f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[230], Vs({ N((float)(0)), N(0.2f), N((-0.06f)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(0.72f), js_objlit(KT[231], Vs({ N(0.05f), N(0.2f), N((-0.17f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.5f), N(0.8f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.6f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[232], Vs({ N(0.05f), N(0.2f), N((-0.24f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.4f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.3f), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)) }), 9) }), 2) }), 5); }
static __attribute__((noinline)) V part102(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[238], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2), js_arr(Vs({ N(0.22f), js_objlit(KT[239], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.44f), js_objlit(KT[240], Vs({ js_arr(Vs({ N(0.95f), N((-0.15f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(0.66f), js_objlit(KT[239], Vs({ js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.88f), js_objlit(KT[238], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N((-0.25f)), N((float)(0)) }), 3), N(0.05f) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[239], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.32f), js_objlit(KT[240], Vs({ js_arr(Vs({ N(0.95f), N((-0.12f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(1.54f), js_objlit(KT[239], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.76f), js_objlit(KT[238], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2) }), 9); }
static __attribute__((noinline)) V part103(void) { return js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[241], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[241], Vs({ N((-0.08f)), N(0.1f), N((-0.2f)), N(0.9f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N(0.03f), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.6f), js_objlit(KT[241], Vs({ N(0.06f), N((-0.06f)), N(0.1f), N(0.93f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 3); }
/* the script avatar-moves.js */
static void s173(void) {
dance_940 = js_fn(w164, nullptr, 0); UPS_941 = js_fn(w170, nullptr, 0); 
STAND_913 = js_objlit(KT[76], Vs({ N(0.975f), N((float)(0)), N((float)(0)), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 21);
q_914 = js_fn(w157, nullptr, 0);
M_915 = js_arr(nullptr, 0);
flip_916 = js_fn(w158, nullptr, 0);
move_917 = js_fn(w159, nullptr, 0);
both_918 = js_fn(w161, nullptr, 0);
GUARD_919 = js_objlit(KT[77], Vs({ js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.42f) }), 3) }), 2);
UP_920 = js_objlit(KT[77], Vs({ js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3), js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3) }), 2);
FISTS_921 = js_objlit(KT[77], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3) }), 2);
(void)b159(S(W[676]), S(W[677]), S(W[678]), part60(), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[108]), S(W[679]), S(W[678]), part61(), UNDEF);
(void)b159(S(W[680]), S(W[681]), S(W[678]), part62(), UNDEF);
(void)b159(S(W[682]), S(W[683]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[86], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2), js_arr(Vs({ N(0.16f), js_objlit(KT[87], Vs({ js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), N(0.95f), N(0.4f) }), 4) }), 2), js_arr(Vs({ N(0.32f), js_objlit(KT[86], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2) }), 3), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[684]), S(W[685]), S(W[678]), part63(), js_objlit(KT[91], Vs({ js_arr(Vs({ N(2.6f), N((float)(4)) }), 2) }), 1));
(void)b159(S(W[687]), S(W[688]), S(W[678]), part64(), js_objlit(KT[91], Vs({ js_arr(Vs({ N(2.6f), N(4.2f) }), 2) }), 1));
LIE_922 = js_objlit(KT[96], Vs({ N(0.98f), N(0.23f), N((-0.25f)), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.55f)) }), 3) }), 6);
(void)b159(S(W[689]), S(W[690]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[97], Vs({ N(0.45f), N(0.4f), N(0.12f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 5) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[89], Vs({ N(0.06f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), N(0.2f) }), 8) }), 2), js_arr(Vs({ N(1.6f), LIE_922, js_objlit(KT[98], Vs({ js_arr(Vs({ N(0.16f), N((float)(0)), N(0.1f) }), 3), N(0.8f) }), 2) }), 3), js_arr(Vs({ N(2.4f), LIE_922, js_objlit(KT[99], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3), js_arr(Vs({ N(3.8f), LIE_922, js_objlit(KT[100], Vs({ js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.7f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(5.2f), LIE_922, js_objlit(KT[99], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3) }), 7), js_objlit(KT[91], Vs({ js_arr(Vs({ N(2.4f), N(5.2f) }), 2) }), 1));
(void)b159(S(W[691]), S(W[692]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[101], Vs({ N(0.5f), N(0.8f), js_arr(Vs({ N(0.5f), N(0.8f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[102], Vs({ N(0.45f), N(0.5f), N(0.12f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.4f), js_objlit(KT[103], Vs({ N(0.06f), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(2.1f), LIE_922, js_objlit(KT[104], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.7f), LIE_922, js_objlit(KT[105], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), N(0.35f), N((-0.05f)) }), 5) }), 3), js_arr(Vs({ N(5.3f), LIE_922, js_objlit(KT[104], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3) }), 6), js_objlit(KT[91], Vs({ js_arr(Vs({ N(2.1f), N(5.3f) }), 2) }), 1));
(void)b159(S(W[693]), S(W[694]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[106], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.12f)), N(0.15f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[107], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.25f)), N(0.3f), N(0.9f) }), 6) }), 2) }), 2), js_objlit(KT[108], Vs({ N((float)(1)) }), 1));
DOWN_923 = js_objlit(KT[109], Vs({ N(0.6f), N(0.55f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N((-0.3f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
LAND_924 = js_objlit(KT[109], Vs({ N(0.64f), N(0.45f), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N((-0.25f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
(void)b159(S(W[696]), S(W[697]), S(W[697]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_923 }), 2), js_arr(Vs({ N(0.44f), UP_920, js_objlit(KT[110], Vs({ N((float)(1)), N((float)(1)), N(0.6f) }), 3) }), 3), js_arr(Vs({ N(0.78f), UP_920, js_objlit(KT[111], Vs({ N(0.85f), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), N((float)(1)), N(0.6f) }), 5) }), 3), js_arr(Vs({ N(1.12f), js_objlit(KT[112], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.26f), LAND_924 }), 2), js_arr(Vs({ N(1.6f) }), 1) }), 7), UNDEF);
(void)b159(S(W[698]), S(W[699]), S(W[697]), part68(), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
TUCK_925 = js_objlit(KT[118], Vs({ N(0.52f), N(0.75f), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)), N((float)(1)) }), 9);
(void)b159(S(W[700]), S(W[701]), S(W[697]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[119], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_923, js_objlit(KT[119], Vs({ N(0.19f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_920, js_objlit(KT[120], Vs({ N((float)(1)), N(0.2f), N((-0.05f)), N((float)(1)), N((float)(1)), N((-0.15f)) }), 6) }), 3), js_arr(Vs({ N(0.7f), TUCK_925, js_objlit(KT[121], Vs({ N(0.2f), N((-0.36f)) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_925, js_objlit(KT[121], Vs({ N(0.2f), N((-0.76f)) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[122], Vs({ N(0.2f), N((-0.97f)), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_924, js_objlit(KT[121], Vs({ N(0.2f), N((float)((-1))) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1034 = js_objlit(nullptr, nullptr, 0); js_put(t_1034, W[81], N(0.1f)); js_put(t_1034, W[675], N((float)((-1)))); js_assign(t_1034, UP_920); js_put(t_1034, W[104], N(0.5f)); t_1034; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[123], Vs({ N((float)((-1))) }), 1) }), 2) }), 9), UNDEF);
(void)b159(S(W[702]), S(W[703]), S(W[697]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[119], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_923, js_objlit(KT[119], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_920, js_objlit(KT[124], Vs({ N((float)(1)), N(0.2f), N(0.06f), N((float)(1)), N((float)(1)) }), 5) }), 3), js_arr(Vs({ N(0.7f), TUCK_925, js_objlit(KT[121], Vs({ N(0.2f), N(0.36f) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_925, js_objlit(KT[121], Vs({ N(0.2f), N(0.76f) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[122], Vs({ N(0.2f), N(0.98f), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_924, js_objlit(KT[121], Vs({ N(0.2f), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1035 = js_objlit(nullptr, nullptr, 0); js_put(t_1035, W[81], N(0.1f)); js_put(t_1035, W[675], N((float)(1))); js_assign(t_1035, UP_920); js_put(t_1035, W[104], N(0.5f)); t_1035; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[123], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
WHEEL_926 = js_objlit(KT[125], Vs({ N((float)(1)), N(0.9f), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b159(S(W[198]), S(W[704]), S(W[697]), b161(N(2.1f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[126], Vs({ N((-0.55f)) }), 1) }), 2), js_arr(Vs({ N(0.35f), UP_920, js_objlit(KT[127], Vs({ N((-0.6f)), js_arr(Vs({ N(0.3f), N(0.12f), N((float)(0)) }), 3), N((-0.08f)) }), 3) }), 3), js_arr(Vs({ N(0.55f), WHEEL_926, js_objlit(KT[128], Vs({ N((-0.42f)), N(0.1f) }), 2) }), 3), js_arr(Vs({ N(1.35f), WHEEL_926, js_objlit(KT[128], Vs({ N(0.42f), N(0.9f) }), 2) }), 3), js_arr(Vs({ N(1.6f), UP_920, js_objlit(KT[129], Vs({ N(0.55f), N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.05f), js_objlit(KT[128], Vs({ N(0.55f), N((float)(1)) }), 2) }), 2) }), 6), js_objlit(KT[130], Vs({ N((float)(1)) }), 1)), UNDEF);
HAND_927 = js_objlit(KT[131], Vs({ N((float)(1)), N(0.98f), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), N(0.5f) }), 5);
(void)b159(S(W[218]), S(W[705]), S(W[697]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), UP_920, js_objlit(KT[132], Vs({ N(0.1f), js_arr(Vs({ N(0.3f), N(0.1f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.95f), HAND_927, js_objlit(KT[133], Vs({ js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.1f), N(0.2f) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.4f), HAND_927, js_objlit(KT[133], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.9f), HAND_927, js_objlit(KT[134], Vs({ js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), N(0.51f) }), 3) }), 3), js_arr(Vs({ N(2.4f), HAND_927, js_objlit(KT[134], Vs({ js_arr(Vs({ N(0.05f), N(0.02f), N(0.35f) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N((-0.35f)) }), 3), N(0.49f) }), 3) }), 3), js_arr(Vs({ N(2.9f), HAND_927, js_objlit(KT[133], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.5f), UP_920, js_objlit(KT[135], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N((float)(4)), js_objlit(KT[130], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
(void)b159(S(W[706]), S(W[707]), S(W[697]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[136], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), UP_920, js_objlit(KT[137], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.55f), js_objlit(KT[115], Vs({ N(0.8f), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), N((float)(1)), N(0.7f) }), 7) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[112], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[136], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(1.24f), UP_920, js_objlit(KT[138], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(1.48f), TUCK_925, js_objlit(KT[123], Vs({ N((-0.35f)) }), 1) }), 3), js_arr(Vs({ N(1.86f), TUCK_925, js_objlit(KT[123], Vs({ N((-0.75f)) }), 1) }), 3), js_arr(Vs({ N(2.1f), js_objlit(KT[139], Vs({ N(0.95f), N((float)((-1))), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.24f), js_objlit(KT[140], Vs({ N(0.7f), N(0.2f), N((float)((-1))), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 5) }), 2) }), 10), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[239]), S(W[708]), S(W[697]), part74(), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[709]), S(W[710]), S(W[711]), part75(), UNDEF);
TOE_928 = js_objlit(KT[146], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), N((float)(2)), js_arr(Vs({ N(0.02f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b159(S(W[712]), S(W[713]), S(W[711]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[147], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.25f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.7f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), TOE_928, js_objlit(KT[119], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(2.3f), TOE_928, js_objlit(KT[119], Vs({ N((float)(4)) }), 1) }), 3), js_arr(Vs({ N(2.7f), js_objlit(KT[148], Vs({ N(0.9f), N((float)(4)), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(3.2f), js_objlit(KT[119], Vs({ N((float)(4)) }), 1) }), 2) }), 6), UNDEF);
HORSE_929 = js_objlit(KT[149], Vs({ N(0.66f), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), N(1.6f) }), 4);
(void)b159(S(W[714]), S(W[715]), S(W[716]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FISTS_921 }), 2), js_arr(Vs({ N(0.4f), HORSE_929, FISTS_921 }), 3), js_arr(Vs({ N(0.6f), HORSE_929, js_objlit(KT[150], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.8f), HORSE_929, js_objlit(KT[151], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f) }), 4) }), 3), js_arr(Vs({ N(0.95f), HORSE_929, js_objlit(KT[152], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(1.2f), HORSE_929, js_objlit(KT[153], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)) }), 4) }), 3), js_arr(Vs({ N(1.55f), js_objlit(KT[147], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), N(0.6f) }), 6) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[154], Vs({ N(0.97f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.52f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.36f), N(0.05f) }), 3), N(0.6f), N(0.05f) }), 7) }), 2), js_arr(Vs({ N(2.25f), js_objlit(KT[97], Vs({ N(0.7f), N(0.25f), N(0.18f), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3) }), 5) }), 2), js_arr(Vs({ N(2.37f), js_objlit(KT[155], Vs({ N((float)(1)), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.5f) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.56f), js_objlit(KT[156], Vs({ N(0.85f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.12f), N(0.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.08f), N(0.86f), N(0.8f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N((-0.4f)) }), 3), N((-0.2f)), N(0.8f) }), 9) }), 2), js_arr(Vs({ N(2.9f), ({ V t_1036 = js_objlit(nullptr, nullptr, 0); js_put(t_1036, W[123], N(0.85f)); js_put(t_1036, W[81], N(0.15f)); js_put(t_1036, W[664], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_put(t_1036, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.25f) }), 3)); js_assign(t_1036, GUARD_919); t_1036; }) }), 2), js_arr(Vs({ N(3.1f), HORSE_929, GUARD_919, js_objlit(KT[119], Vs({ N(0.1f) }), 1) }), 4), js_arr(Vs({ N(3.7f), js_objlit(KT[77], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.2f)), N(0.55f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.2f)), N(0.55f) }), 3) }), 2) }), 2), js_arr(Vs({ N(4.1f), js_objlit(KT[157], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.25f)), N(0.5f) }), 3), N(0.4f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(4.6f) }), 1) }), 16), UNDEF);
FRONT_930 = js_objlit(KT[158], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.36f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((-0.3f)) }), 3), N(0.17f) }), 4);
(void)b159(S(W[717]), S(W[718]), S(W[716]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[159], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N(0.85f) }), 1), js_arr(Vs({ N(1.1f), FRONT_930, js_objlit(KT[77], Vs({ js_arr(Vs({ N(0.12f), N((float)(0)), N(0.6f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.35f), FRONT_930, js_objlit(KT[160], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)), N(0.6f) }), 4) }), 3), js_arr(Vs({ N(1.6f), FRONT_930, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)) }), 3) }), 3), js_arr(Vs({ N(1.75f), FRONT_930, js_objlit(KT[160], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f), N(0.6f) }), 4) }), 3), js_arr(Vs({ N((float)(2)), FRONT_930, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f) }), 3) }), 3), js_arr(Vs({ N(2.25f), ({ V t_1037 = js_objlit(nullptr, nullptr, 0); js_put(t_1037, W[123], N(0.97f)); js_put(t_1037, W[664], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1037, W[94], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_1037, GUARD_919); js_put(t_1037, W[81], N((float)(0))); t_1037; }) }), 2), js_arr(Vs({ N(2.42f), js_objlit(KT[162], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.95f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3), N(0.8f) }), 8) }), 2), js_arr(Vs({ N(2.72f), js_objlit(KT[163], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.97f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.95f), ({ V t_1038 = js_objlit(nullptr, nullptr, 0); js_put(t_1038, W[123], N(0.97f)); js_put(t_1038, W[664], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1038, W[94], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_1038, GUARD_919); t_1038; }) }), 2), js_arr(Vs({ N(3.2f), HORSE_929, js_objlit(KT[164], Vs({ js_arr(Vs({ N(0.2f), N(0.85f), N(0.3f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.4f), HORSE_929, js_objlit(KT[165], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.8f) }), 5) }), 3), js_arr(Vs({ N(3.8f), HORSE_929, js_objlit(KT[166], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(4.2f) }), 1), js_arr(Vs({ N(4.6f), js_objlit(KT[159], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N((float)(5)) }), 1) }), 18), UNDEF);
(void)b159(S(W[719]), S(W[720]), S(W[716]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_919, js_objlit(KT[167], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.14f), GUARD_919, js_objlit(KT[168], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N(0.35f) }), 6) }), 3), js_arr(Vs({ N(0.32f), GUARD_919, js_objlit(KT[167], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.46f), GUARD_919, js_objlit(KT[169], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N((-0.5f)), N(0.4f) }), 7) }), 3), js_arr(Vs({ N(0.66f), GUARD_919, js_objlit(KT[170], Vs({ N(0.74f), N(0.1f), N((-0.12f)), N((-0.25f)), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(0.86f), GUARD_919, js_objlit(KT[170], Vs({ N(0.74f), N(0.1f), N(0.12f), N(0.25f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(1.02f), GUARD_919, js_objlit(KT[169], Vs({ N(0.95f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.1f), N(0.8f), N(0.45f) }), 3), N((-0.5f)), N(0.5f) }), 7) }), 3), js_arr(Vs({ N(1.3f), GUARD_919, js_objlit(KT[167], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3) }), 8), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[721]), S(W[722]), S(W[670]), js_mcall(b161(N((float)(1)), part80(), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[171], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[723]), S(W[724]), S(W[670]), js_mcall(b161(N(0.42f), part81(), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.84f), js_objlit(KT[174], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[725]), S(W[726]), S(W[670]), js_mcall(b161(N(0.4f), part82(), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), js_objlit(KT[176], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
RB_931 = js_objlit(KT[77], Vs({ js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), js_arr(Vs({ N(0.55f), N((-0.55f)), N(0.3f) }), 3) }), 2);
(void)b159(S(W[727]), S(W[473]), S(W[670]), js_mcall(b161(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), RB_931, js_objlit(KT[178], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.12f), RB_931, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.5f), RB_931, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.6f), RB_931, js_objlit(KT[179], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.95f), RB_931, js_objlit(KT[179], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3) }), 5), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), RB_931, js_objlit(KT[178], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
G1_932 = js_objlit(KT[180], Vs({ N(0.22f), N(0.12f), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N((-0.05f)), N((float)(0)), N((float)(0)) }), 3), N(0.93f) }), 6);
(void)b159(S(W[728]), S(W[729]), S(W[670]), b161(N(3.6f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), G1_932, js_objlit(KT[181], Vs({ N(0.5f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(0.5f), G1_932, js_objlit(KT[182], Vs({ N(0.25f), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.55f), G1_932, js_objlit(KT[182], Vs({ N(0.24f), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.05f), G1_932, js_objlit(KT[181], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.1f), G1_932, js_objlit(KT[181], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.6f), G1_932, js_objlit(KT[182], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.65f), G1_932, js_objlit(KT[182], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.15f), G1_932, js_objlit(KT[181], Vs({ N((-0.5f)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.2f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.35f), js_objlit(KT[183], Vs({ N((-0.5f)), N(0.22f), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(3.1f), js_objlit(KT[184], Vs({ N((-0.5f)), N((-1.2f)), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3) }), 4) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[185], Vs({ N((-0.5f)), N((-1.22f)), js_arr(Vs({ N((-0.05f)), N((float)(1)), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.05f), N((float)(0)) }), 3) }), 5) }), 2) }), 11), js_objlit(KT[119], Vs({ N((float)((-1))) }), 1)), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[730]), S(W[731]), S(W[670]), js_mcall(b161(N((float)(1)), part85(), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[112], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[732]), S(W[733]), S(W[670]), js_mcall(b161(N(0.5f), part86(), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(1)), js_objlit(KT[187], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[734]), S(W[735]), S(W[670]), js_mcall(js_mcall(b161(N(0.27f), part87(), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.54f), js_objlit(KT[189], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2) }), 1) })), W[268], M_map, 1, Vs({ js_fn(w163, nullptr, 0) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
CRAB_933 = js_objlit(KT[190], Vs({ N((float)(1)), N(0.32f), N((-0.12f)), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), N((float)(1)) }), 7);
HEADS_934 = js_objlit(KT[191], Vs({ N(0.5f), N(0.5f), N(0.97f), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), N((float)(1)) }), 6);
(void)b159(S(W[736]), S(W[737]), S(W[670]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[112], Vs({ N(0.85f), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[192], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N(0.3f) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[112], Vs({ N(0.92f), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[193], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N((-0.3f)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[194], Vs({ N(0.6f), N(0.6f), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(1.25f), CRAB_933, js_objlit(KT[195], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(1.6f), CRAB_933, js_objlit(KT[195], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.5f) }), 3) }), 3), js_arr(Vs({ N(1.95f), CRAB_933, js_objlit(KT[195], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(2.3f), CRAB_933, js_objlit(KT[195], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(1.5f) }), 3) }), 3), js_arr(Vs({ N(2.6f), js_objlit(KT[196], Vs({ N(0.4f), N(0.1f), N(1.8f), N(0.4f), js_arr(Vs({ N(0.4f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N(0.2f), N(0.2f) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), HEADS_934, js_objlit(KT[197], Vs({ N((float)(2)), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.5f), HEADS_934, js_objlit(KT[198], Vs({ N(3.2f), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), N((float)(2)) }), 4) }), 3), js_arr(Vs({ N(4.2f), HEADS_934, js_objlit(KT[197], Vs({ N((float)(5)), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(4.5f), HEADS_934, js_objlit(KT[199], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.2f), HEADS_934, js_objlit(KT[199], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.6f), js_objlit(KT[200], Vs({ N(0.5f), N(0.4f), N((float)(0)), N((float)(5)), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N((float)(6)), js_objlit(KT[201], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(6.8f), js_objlit(KT[201], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(7.2f), js_objlit(KT[119], Vs({ N((float)(5)) }), 1) }), 2) }), 19), UNDEF);
W2_935 = js_objlit(KT[133], Vs({ js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3) }), 2);
(void)b159(S(W[738]), S(W[739]), S(W[716]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_919, js_objlit(KT[202], Vs({ N(0.9f), N(0.08f) }), 2) }), 3), js_arr(Vs({ N(0.3f), GUARD_919, js_objlit(KT[203], Vs({ N(0.8f), N(0.1f), N((-0.5f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.5f), js_objlit(KT[204], Vs({ N(0.98f), N(0.22f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N(0.5f) }), 3), js_arr(Vs({ N(0.5f), N((-0.2f)), N((-0.3f)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[205], Vs({ N(0.99f), N(0.5f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.75f), N(0.98f), N(0.15f) }), 3), N((-0.6f)), js_arr(Vs({ N(0.4f), N(0.2f), N(0.6f) }), 3), js_arr(Vs({ N(0.7f), N((-0.4f)), N((-0.3f)) }), 3), N(0.9f), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.9f), js_objlit(KT[206], Vs({ N(0.98f), N(0.95f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.5f), N(0.1f) }), 3), N((-0.2f)), js_arr(Vs({ N(0.5f), N((float)(0)), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.15f), GUARD_919, js_objlit(KT[167], Vs({ N(0.82f), N(1.08f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(1.7f), GUARD_919, js_objlit(KT[202], Vs({ N(0.9f), N(1.08f) }), 2) }), 3) }), 7), UNDEF);
(void)b159(S(W[312]), S(W[740]), S(W[716]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[207], Vs({ N((-0.5f)), N(0.2f) }), 2) }), 2), js_arr(Vs({ N(0.18f), js_objlit(KT[208], Vs({ N((-0.42f)), N(0.2f), N(0.2f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.35f) }), 3), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[209], Vs({ N((-0.28f)), N(0.2f), N(0.2f), N(0.86f), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[210], Vs({ N((-0.18f)), N(0.2f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[211], Vs({ N(0.12f), N(0.2f), N(0.8f), N((float)(1)), N((-0.35f)), js_arr(Vs({ N(0.1f), N(0.35f), N((-0.15f)) }), 3), js_arr(Vs({ N(0.06f), N(0.72f), N(0.92f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.1f)), N(0.6f) }), 3), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(1.08f), ({ V t_1041 = js_objlit(nullptr, nullptr, 0); js_put(t_1041, W[317], N(0.42f)); js_put(t_1041, W[81], N(0.2f)); js_put(t_1041, W[123], N(0.82f)); js_put(t_1041, W[664], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.2f) }), 3)); js_put(t_1041, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_assign(t_1041, GUARD_919); t_1041; }) }), 2), js_arr(Vs({ N(1.3f), ({ V t_1042 = js_objlit(nullptr, nullptr, 0); js_put(t_1042, W[317], N(0.45f)); js_put(t_1042, W[81], N(0.2f)); js_put(t_1042, W[123], N(0.7f)); js_put(t_1042, W[664], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3)); js_put(t_1042, W[94], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3)); js_assign(t_1042, GUARD_919); t_1042; }) }), 2), js_arr(Vs({ N(1.9f), js_objlit(KT[207], Vs({ N(0.45f), N(0.1f) }), 2) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[207], Vs({ N((-0.5f)), N((-0.1f)) }), 2) }), 2) }), 9), UNDEF);
(void)b159(S(W[741]), S(W[742]), S(W[716]), js_mcall(b161(N(1.2f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), HORSE_929, FISTS_921 }), 3), js_arr(Vs({ N(0.2f), HORSE_929, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.45f), HORSE_929, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.6f), HORSE_929, js_objlit(KT[160], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N((-0.05f)), N(0.55f) }), 3), N((-0.5f)), N(0.5f) }), 4) }), 3), js_arr(Vs({ N(0.8f), HORSE_929, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3), js_arr(Vs({ N(1.05f), HORSE_929, js_objlit(KT[161], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3) }), 6), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(2.4f), HORSE_929, FISTS_921 }), 3) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[743]), S(W[744]), S(W[697]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_923, js_objlit(KT[212], Vs({ N(0.3f) }), 1) }), 3), js_arr(Vs({ N(0.45f), UP_920, js_objlit(KT[213], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N(0.03f), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(0.68f), js_objlit(KT[214], Vs({ N(0.55f), N(0.36f), N(0.15f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[214], Vs({ N(0.55f), N(0.78f), N(0.32f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(1.2f), js_objlit(KT[215], Vs({ N(0.9f), N(0.98f), N(0.45f), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_924, js_objlit(KT[216], Vs({ N((float)(1)), N(0.45f) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_1043 = js_objlit(nullptr, nullptr, 0); js_put(t_1043, W[666], N((float)(1))); js_put(t_1043, W[317], N(0.45f)); js_assign(t_1043, UP_920); js_put(t_1043, W[104], N(0.5f)); t_1043; }) }), 2), js_arr(Vs({ N(2.3f), js_objlit(KT[216], Vs({ N((float)(1)), N(0.45f) }), 2) }), 2), js_arr(Vs({ N(2.9f), js_objlit(KT[216], Vs({ N((float)(1)), N((float)(0)) }), 2) }), 2) }), 10), UNDEF);
(void)b159(S(W[745]), S(W[746]), S(W[697]), part93(), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[747]), S(W[748]), S(W[697]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.28f), DOWN_923 }), 2), js_arr(Vs({ N(0.42f), UP_920, js_objlit(KT[137], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.72f), UP_920, js_objlit(KT[217], Vs({ N(0.7f), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 7) }), 3), js_arr(Vs({ N(1.02f), js_objlit(KT[218], Vs({ N(0.3f), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.2f), ({ V t_1044 = js_objlit(nullptr, nullptr, 0); js_put(t_1044, W[123], N(0.04f)); js_put(t_1044, W[664], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1044, W[94], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_1044, UP_920); js_put(t_1044, W[104], N(0.5f)); t_1044; }) }), 2), js_arr(Vs({ N((float)(2)), ({ V t_1045 = js_objlit(nullptr, nullptr, 0); js_put(t_1045, W[123], N(0.04f)); js_put(t_1045, W[664], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_1045, W[94], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_1045, UP_920); js_put(t_1045, W[104], N(0.5f)); t_1045; }) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[219], Vs({ N(0.6f), N(0.5f), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)) }), 1) }), 9), UNDEF);
(void)b159(S(W[749]), S(W[750]), S(W[678]), part95(), js_objlit(KT[91], Vs({ js_arr(Vs({ N(1.6f), N((float)(4)) }), 2) }), 1));
(void)b159(S(W[751]), S(W[752]), S(W[678]), part96(), js_objlit(KT[91], Vs({ js_arr(Vs({ N(1.6f), N((float)(3)) }), 2) }), 1));
(void)b159(S(W[753]), S(W[754]), S(W[678]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), ({ V t_1046 = js_objlit(nullptr, nullptr, 0); js_put(t_1046, W[123], N(0.84f)); js_assign(t_1046, W2_935); js_put(t_1046, W[662], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1046, W[663], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); t_1046; }) }), 2), js_arr(Vs({ N(0.1f), js_objlit(KT[224], Vs({ N((float)(1)), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[225], Vs({ N(0.96f), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), N(0.8f) }), 4) }), 2), js_arr(Vs({ N(0.5f), ({ V t_1047 = js_objlit(nullptr, nullptr, 0); js_put(t_1047, W[123], N(0.84f)); js_assign(t_1047, W2_935); js_put(t_1047, W[662], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1047, W[663], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1047, W[104], N(0.5f)); t_1047; }) }), 2) }), 4), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[755]), S(W[402]), S(W[678]), part98(), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[756]), S(W[757]), S(W[678]), part99(), js_objlit(KT[108], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[482]), S(W[758]), S(W[670]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), W2_935, js_objlit(KT[233], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.18f), W2_935, js_objlit(KT[234], Vs({ N(0.84f), N(0.6f), js_arr(Vs({ N(0.6f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 6) }), 3), js_arr(Vs({ N(0.42f), W2_935, js_objlit(KT[233], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3) }), 3), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
GTR_936 = ({ V t_1048 = js_objlit(nullptr, nullptr, 0); js_put(t_1048, W[662], js_arr(Vs({ N(0.62f), N((-0.02f)), N(0.45f) }), 3)); js_assign(t_1048, W2_935); js_put(t_1048, W[94], js_arr(Vs({ N(0.3f), N((float)(0)), N(0.1f) }), 3)); t_1048; });
(void)b159(S(W[759]), S(W[760]), S(W[670]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GTR_936, js_objlit(KT[235], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.12f), GTR_936, js_objlit(KT[235], Vs({ N(0.84f), N((-0.05f)), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.24f), GTR_936, js_objlit(KT[236], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.36f), GTR_936, js_objlit(KT[236], Vs({ N(0.8f), N(0.15f), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.6f), GTR_936, js_objlit(KT[237], Vs({ N(0.78f), N((-0.4f)), js_arr(Vs({ N(0.5f), N(0.75f), N(0.2f) }), 3), N(0.1f), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 3), js_arr(Vs({ N(0.84f), GTR_936, js_objlit(KT[236], Vs({ N(0.8f), N(0.2f), js_arr(Vs({ N((-0.02f)), N((-0.7f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N((float)(1)), GTR_936, js_objlit(KT[235], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3) }), 7), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[761]), S(W[762]), S(W[670]), part102(), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
(void)b159(S(W[763]), S(W[764]), S(W[670]), js_mcall(b161(N(0.9f), part103(), UNDEF), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(1.8f), js_objlit(KT[241], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 1) })), js_objlit(KT[82], Vs({ N((float)(1)) }), 1));
FLAT_937 = js_objlit(KT[242], Vs({ N(0.23f), N(0.97f), N((float)(1)) }), 3);
(void)b159(S(W[765]), S(W[766]), S(W[670]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FLAT_937, js_objlit(KT[243], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((-0.4f)) }), 6) }), 3), js_arr(Vs({ N(0.25f), FLAT_937, js_objlit(KT[244], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3), N((-0.3f)) }), 7) }), 3), js_arr(Vs({ N(0.5f), FLAT_937, js_objlit(KT[245], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N((-0.2f)) }), 8) }), 3), js_arr(Vs({ N(0.75f), FLAT_937, js_objlit(KT[246], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), N((-0.1f)) }), 7) }), 3), js_arr(Vs({ N((float)(1)), FLAT_937, js_objlit(KT[243], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)) }), 6) }), 3), js_arr(Vs({ N(1.25f), FLAT_937, js_objlit(KT[247], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), N(0.1f) }), 6) }), 3), js_arr(Vs({ N(1.5f), FLAT_937, js_objlit(KT[245], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N(0.2f) }), 8) }), 3), js_arr(Vs({ N(1.75f), FLAT_937, js_objlit(KT[248], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), N(0.3f) }), 5) }), 3), js_arr(Vs({ N((float)(2)), FLAT_937, js_objlit(KT[243], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N(0.4f) }), 6) }), 3), js_arr(Vs({ N(2.5f), js_objlit(KT[249], Vs({ N(0.4f), N(0.6f), N(0.15f), N(0.4f), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[126], Vs({ N(0.3f) }), 1) }), 2), js_arr(Vs({ N(3.6f), js_objlit(KT[126], Vs({ N((-0.4f)) }), 1) }), 2) }), 12), UNDEF);
BACK_938 = js_objlit(KT[250], Vs({ N((-0.23f)), N(0.45f), N((float)(0)), N((float)(1)), js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3) }), 5);
(void)b159(S(W[767]), S(W[768]), S(W[670]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[136], Vs({ N(0.7f), N(0.4f), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[251], Vs({ N(0.3f), N(0.4f), N(0.1f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.7f), BACK_938, js_objlit(KT[252], Vs({ N(0.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.6f), BACK_938, js_objlit(KT[252], Vs({ N(3.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N((float)(3)), js_objlit(KT[253], Vs({ N(0.3f), N(0.4f), N(3.15f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[97], Vs({ N(0.7f), N(0.3f), N((float)(3)), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(3.7f), ({ V t_1049 = js_objlit(nullptr, nullptr, 0); js_put(t_1049, W[81], N((float)(3))); js_put(t_1049, W[662], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1049, W[663], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1049, W[661], N((-0.14f))); js_assign(t_1049, W2_935); t_1049; }) }), 2), js_arr(Vs({ N(4.4f), ({ V t_1050 = js_objlit(nullptr, nullptr, 0); js_put(t_1050, W[81], N((float)(3))); js_put(t_1050, W[662], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1050, W[663], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1050, W[661], N((-0.14f))); js_assign(t_1050, W2_935); t_1050; }) }), 2), js_arr(Vs({ N(4.8f), js_objlit(KT[119], Vs({ N((float)(3)) }), 1) }), 2) }), 9), UNDEF);
made_939 = js_objlit(nullptr, nullptr, 0);


set(js_global("window"), W[774], js_objlit(KT[254], Vs({ STAND_913, M_915, js_fn(w171, nullptr, 0), dance_940, flip_916 }), 5), &C[597]);

}
/* mix, avatar-body.js:6 */
static float b177(float a_1116, float b_1117, float k_1118) {
return (a_1116 + ((b_1117 - a_1116) * k_1118));
}
static V w177(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b177((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* sizes, avatar-body.js:12 */
static V b186(V av_1135) {
V b_1136 = get(av_1135, W[329], &C[598]); (void)b_1136;
V tall_1137 = get(b_1136, W[25], &C[599]); (void)tall_1137;
bool woman_1138 = eq(get(b_1136, W[327], &C[600]), N((float)(1))); (void)woman_1138;
float broad_1139 = b177(0.72f, 1.34f, num(get(b_1136, W[26], &C[601]))); (void)broad_1139;
float leg_1140 = ((float)(3) * b177(0.5f, 1.42f, num(tall_1137))); (void)leg_1140;
float torso_1141 = ((float)(2) * b177(0.74f, 1.24f, num(tall_1137))); (void)torso_1141;
float head_1142 = b177(1.08f, 1.5f, num(get(get(av_1135, W[215], &C[602]), W[24], &C[603]))); (void)head_1142;
return js_objlit(KT[255], Vs({ B(woman_1138), N(broad_1139), N(leg_1140), N(torso_1141), N(head_1142), N(mx((2.62f * b177(0.72f, 1.26f, num(tall_1137))), ((head_1142 * (float)(2)) + 0.75f))), N(0.16f), N((((woman_1138) ? 0.68f : 0.84f) * broad_1139)), N((((woman_1138) ? 0.4f : 0.34f) * broad_1139)), N(0.24f), ((woman_1138) ? js_arr(Vs({ N(0.74f), N(0.56f), N(0.66f), N(0.7f) }), 4) : js_arr(Vs({ N(0.62f), N(0.62f), N(0.78f), N(0.86f) }), 4)), N(broad_1139), N(b177(0.86f, 1.16f, num(get(b_1136, W[26], &C[604])))) }), 13);
return UNDEF;
}
static V w186(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b186((n > 0 ? A[0] : UNDEF))); }
/* sub, avatar-body.js:7 */
static V b180(V a_1123, V b_1124) {
return js_arr(Vs({ N((num(idx(a_1123, 0)) - num(idx(b_1124, 0)))), N((num(idx(a_1123, 1)) - num(idx(b_1124, 1)))), N((num(idx(a_1123, 2)) - num(idx(b_1124, 2)))) }), 3);
}
static V w180(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b180((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* len, avatar-body.js:7 */
static float b182(V a_1127) {
return hyp(num(idx(a_1127, 0)), num(idx(a_1127, 1)), num(idx(a_1127, 2)));
}
static V w182(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b182((n > 0 ? A[0] : UNDEF))); }
/* unit, avatar-body.js:8 */
static V b183(V a_1128, V or_1129) {
if (or_1129.t == T_UNDEF) or_1129 = js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3); float l_1130 = b182(a_1128); (void)l_1130;
return (((l_1130 < 0.00001f)) ? or_1129 : js_arr(Vs({ N((num(idx(a_1128, 0)) / l_1130)), N((num(idx(a_1128, 1)) / l_1130)), N((num(idx(a_1128, 2)) / l_1130)) }), 3));
return UNDEF;
}
static V w183(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b183((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* add, avatar-body.js:7 */
static V b179(V a_1120, V b_1121, float k_1122) {
return js_arr(Vs({ js_add(idx(a_1120, 0), (num(idx(b_1121, 0)) * k_1122)), js_add(idx(a_1120, 1), (num(idx(b_1121, 1)) * k_1122)), js_add(idx(a_1120, 2), (num(idx(b_1121, 2)) * k_1122)) }), 3);
}
static V w179(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b179((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* dot, avatar-body.js:7 */
static float b181(V a_1125, V b_1126) {
return (((num(idx(a_1125, 0)) * num(idx(b_1126, 0))) + (num(idx(a_1125, 1)) * num(idx(b_1126, 1)))) + (num(idx(a_1125, 2)) * num(idx(b_1126, 2))));
}
static V w181(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b181((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cross, avatar-body.js:8 */
static V b184(V a_1131, V b_1132) {
return js_arr(Vs({ N(((num(idx(a_1131, 1)) * num(idx(b_1132, 2))) - (num(idx(a_1131, 2)) * num(idx(b_1132, 1))))), N(((num(idx(a_1131, 2)) * num(idx(b_1132, 0))) - (num(idx(a_1131, 0)) * num(idx(b_1132, 2))))), N(((num(idx(a_1131, 0)) * num(idx(b_1132, 1))) - (num(idx(a_1131, 1)) * num(idx(b_1132, 0))))) }), 3);
}
static V w184(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b184((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bend, avatar-body.js:21 */
static V b188(V a_1144, V t_1145, float l_1146, V pole_1147) {
V v_1148 = b180(t_1145, a_1144); (void)v_1148;
float d_1149 = b182(v_1148); (void)d_1149;
if (((d_1149 > (1.995f * l_1146)))) { v_1148 = b183(v_1148, UNDEF);
t_1145 = b179(a_1144, v_1148, (1.995f * l_1146));
d_1149 = (1.995f * l_1146); }
v_1148 = b183(v_1148, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3));
V p_1150 = b179(pole_1147, v_1148, (-b181(pole_1147, v_1148))); (void)p_1150;
p_1150 = b183(p_1150, b183(b184(v_1148, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)));
return js_arr(Vs({ b179(b179(a_1144, v_1148, (d_1149 / (float)(2))), p_1150, sqrtf(mx((float)(0), ((l_1146 * l_1146) - ((d_1149 * d_1149) / (float)(4)))))), t_1145 }), 2);
return UNDEF;
}
static V w188(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b188((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* cl, avatar-body.js:6 */
static float b176(float v_1113, float a_1114, float b_1115) {
return (((v_1113 < a_1114)) ? a_1114 : (((v_1113 > b_1115)) ? b_1115 : v_1113));
}
static V w176(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b176((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* rest, avatar-body.js:44 */
static V b190(V i_1197, V D_1198) {
return ((eq(i_1197, HEAD_1068)) ? N((num(get(D_1198, W[482], &C[648])) * 1.02f)) : ((eq(i_1197, HIP_1066)) ? N(0.42f) : ((eq(i_1197, CHEST_1067)) ? N(0.5f) : (((eq(i_1197, HL_1073)) || (eq(i_1197, HR_1074))) ? N(0.24f) : (((eq(i_1197, FL_1079)) || (eq(i_1197, FR_1080))) ? get(D_1198, W[781], &C[649]) : N((((eq(i_1197, SL_1069)) || (eq(i_1197, SR_1070))) ? 0.32f : 0.2f)))))));
}
static V w190(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b190((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* place, avatar-body.js:25 */
static V b189(V P_1151, V D_1152) {
V hip_1153 = js_arr(Vs({ N((num(get(P_1151, W[296], &C[605])) * num(get(D_1152, W[776], &C[606])))), js_add((num(get(P_1151, W[123], &C[607])) * num(get(D_1152, W[776], &C[608]))), get(D_1152, W[781], &C[609])), N((num(get(P_1151, W[674], &C[610])) * num(get(D_1152, W[776], &C[611])))) }), 3); (void)hip_1153;
float cb_1154 = cosf(num(get(P_1151, W[661], &C[612]))); (void)cb_1154;
float sb_1155 = sinf(num(get(P_1151, W[661], &C[613]))); (void)sb_1155;
float cs_1156 = cosf(num(get(P_1151, W[327], &C[614]))); (void)cs_1156;
float ss_1157 = sinf(num(get(P_1151, W[327], &C[615]))); (void)ss_1157;
V up_1158 = js_arr(Vs({ N(ss_1157), N((cs_1156 * cb_1154)), N((cs_1156 * sb_1155)) }), 3); (void)up_1158;
V r_1159 = js_arr(Vs({ N(cosf(num(get(P_1151, W[87], &C[616])))), N((float)(0)), N((-sinf(num(get(P_1151, W[87], &C[617]))))) }), 3); (void)r_1159;
r_1159 = b183(b179(r_1159, up_1158, (-b181(r_1159, up_1158))), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3));
V f_1160 = b184(r_1159, up_1158); (void)f_1160;
V chest_1161 = b179(hip_1153, up_1158, num(get(D_1152, W[777], &C[618]))); (void)chest_1161;
V q_1162 = js_newarr(N((float)(16))); (void)q_1162;
V t_1459 = get(P_1151, W[314], &C[619]); V nod_1163 = idx(t_1459, 0); (void)nod_1163; V tilt_1164 = idx(t_1459, 1); (void)tilt_1164; V turn_1165 = idx(t_1459, 2); (void)turn_1165;
V hu_1166 = ({ auto a_1460 = b179(up_1158, f_1160, tanf(b176(num(nod_1163), (-1.2f), 1.2f))); auto a_1461 = r_1159; auto a_1462 = tanf(b176(num(tilt_1164), (-1.2f), 1.2f)); b179(a_1460, a_1461, a_1462); }); (void)hu_1166;
hu_1166 = b183(hu_1166, UNDEF);
V hf_1167 = b179(f_1160, r_1159, tanf(b176(num(turn_1165), (-1.3f), 1.3f))); (void)hf_1167;
hf_1167 = b183(b179(hf_1167, hu_1166, (-b181(hf_1167, hu_1166))), f_1160);
setidx(q_1162, HIP_1066, hip_1153);
setidx(q_1162, CHEST_1067, chest_1161);
setidx(q_1162, HEAD_1068, b179(chest_1161, hu_1166, num(js_add(get(D_1152, W[186], &C[620]), get(D_1152, W[482], &C[621])))));
setidx(q_1162, NOSE_1081, b179(idx(q_1162, HEAD_1068), hf_1167, num(get(D_1152, W[482], &C[622]))));
{ V l_1463 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_1463.t != T_OBJ || l_1463.o->kind != K_ARR) js_bad("for of"); else for (int i_1464 = 0; i_1464 < l_1463.o->n; i_1464++) { V m_1180 = l_1463.o->v[i_1464]; (void)m_1180; { int s_1181 = (tru(m_1180) ? 1 : (-1)); (void)s_1181;
V a_1182 = (tru(m_1180) ? get(P_1151, W[663], &C[623]) : get(P_1151, W[662], &C[624])); (void)a_1182;
V g_1183 = (tru(m_1180) ? get(P_1151, W[94], &C[625]) : get(P_1151, W[664], &C[626])); (void)g_1183;
V sh_1184 = b179(b179(chest_1161, up_1158, (-0.24f)), r_1159, ((float)(s_1181) * num(get(D_1152, W[779], &C[627])))); (void)sh_1184;
V hj_1185 = b179(hip_1153, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3), ((float)(s_1181) * num(get(D_1152, W[780], &C[628])))); (void)hj_1185;
V pole_1186 = b179(b179(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1160, (-0.7f)), r_1159, ((float)(s_1181) * 0.7f)); (void)pole_1186;
({ V t_1466 = pole_1186; auto t_1467 = 1; auto t_1468 = (num(idx(t_1466, t_1467)) - 0.25f); setidx(t_1466, t_1467, val(t_1468)); (void)0; });
V t_1469 = b188(sh_1184, b179(b179(b179(sh_1184, r_1159, (((float)(s_1181) * num(idx(a_1182, 0))) * num(get(D_1152, W[778], &C[629])))), up_1158, (num(idx(a_1182, 1)) * num(get(D_1152, W[778], &C[630])))), f_1160, (num(idx(a_1182, 2)) * num(get(D_1152, W[778], &C[631])))), (num(get(D_1152, W[778], &C[632])) / (float)(2)), pole_1186); V e_1187 = idx(t_1469, 0); (void)e_1187; V h_1188 = idx(t_1469, 1); (void)h_1188;
V t_1470 = b188(hj_1185, js_arr(Vs({ N(((float)(s_1181) * ((num(idx(g_1183, 0)) * num(get(D_1152, W[776], &C[633]))) + (float)((((num(idx(g_1183, 0)) > (float)(0))) ? 0 : 0))))), js_add((num(idx(g_1183, 1)) * num(get(D_1152, W[776], &C[634]))), get(D_1152, W[781], &C[635])), N((num(idx(g_1183, 2)) * num(get(D_1152, W[776], &C[636])))) }), 3), (num(get(D_1152, W[776], &C[637])) / (float)(2)), js_arr(Vs({ N(((float)(s_1181) * num(js_add(0.22f, get(P_1151, W[665], &C[638]))))), N((float)(0)), N((float)(1)) }), 3)); V k_1189 = idx(t_1470, 0); (void)k_1189; V a2_1190 = idx(t_1470, 1); (void)a2_1190;
setidx(q_1162, js_add(SL_1069, m_1180), sh_1184);
setidx(q_1162, js_add(EL_1071, m_1180), e_1187);
setidx(q_1162, js_add(HL_1073, m_1180), h_1188);
setidx(q_1162, js_add(PL_1075, m_1180), hj_1185);
setidx(q_1162, js_add(KL_1077, m_1180), k_1189);
setidx(q_1162, js_add(FL_1079, m_1180), a2_1190); } } }
V c_1168 = js_arr(Vs({ N((float)(0)), js_add(js_add(get(D_1152, W[781], &C[639]), (num(get(D_1152, W[776], &C[640])) * num(get(P_1151, W[123], &C[641])))), (0.3f * num(get(D_1152, W[777], &C[642])))), N((float)(0)) }), 3); (void)c_1168;
float ap_1169 = (num(get(P_1151, W[675], &C[643])) * TAU_1053); (void)ap_1169;
float ao_1170 = (num(get(P_1151, W[666], &C[644])) * TAU_1053); (void)ao_1170;
float ay_1171 = (num(get(P_1151, W[81], &C[645])) * TAU_1053); (void)ay_1171;
float cp_1172 = cosf(ap_1169); (void)cp_1172;
float sp_1173 = sinf(ap_1169); (void)sp_1173;
float co_1174 = cosf(ao_1170); (void)co_1174;
float so_1175 = sinf(ao_1170); (void)so_1175;
float cy_1176 = cosf(ay_1171); (void)cy_1176;
float sy_1177 = sinf(ay_1171); (void)sy_1177;
float low_1178 = 1000000000.f; (void)low_1178;
float reach_1179 = 1000000000.f; (void)reach_1179;
{ int i_1191 = 0; (void)i_1191; for (; ((i_1191 < 16)); i_1191++) { V t_1471 = idx(q_1162, i_1191); V x_1192 = idx(t_1471, 0); (void)x_1192; V y_1193 = idx(t_1471, 1); (void)y_1193; V z_1194 = idx(t_1471, 2); (void)z_1194;
y_1193 = val((num(y_1193) - num(idx(c_1168, 1))));
{ auto t_1472 = ((num(y_1193) * cp_1172) - (num(z_1194) * sp_1173)); auto t_1473 = ((num(y_1193) * sp_1173) + (num(z_1194) * cp_1172)); y_1193 = val(t_1472); z_1194 = val(t_1473); }
{ auto t_1474 = ((num(x_1192) * co_1174) + (num(y_1193) * so_1175)); auto t_1475 = (((-num(x_1192)) * so_1175) + (num(y_1193) * co_1174)); x_1192 = val(t_1474); y_1193 = val(t_1475); }
{ auto t_1476 = ((num(x_1192) * cy_1176) + (num(z_1194) * sy_1177)); auto t_1477 = (((-num(x_1192)) * sy_1177) + (num(z_1194) * cy_1176)); x_1192 = val(t_1476); z_1194 = val(t_1477); }
setidx(q_1162, i_1191, js_arr(Vs({ js_add(x_1192, ((num(get(P_1151, W[317], &C[646])) * num(get(D_1152, W[776], &C[647]))) * 1.2f)), js_add(y_1193, idx(c_1168, 1)), z_1194 }), 3));
if (((((eq(N((float)(i_1191)), HL_1073)) || (eq(N((float)(i_1191)), HR_1074))) || (eq(N((float)(i_1191)), EL_1071))) || (eq(N((float)(i_1191)), ER_1072)))) { reach_1179 = mn(reach_1179, (num(idx(idx(q_1162, i_1191), 1)) - num(b190(N((float)(i_1191)), D_1152)))); } else { if ((!eq(N((float)(i_1191)), NOSE_1081))) { low_1178 = mn(low_1178, (num(idx(idx(q_1162, i_1191), 1)) - num(b190(N((float)(i_1191)), D_1152)))); } } } }
low_1178 = mn(low_1178, b177(low_1178, reach_1179, num(get(P_1151, W[281], &C[650]))));
{ V l_1478 = js_arr(Vs({ EL_1071, ER_1072, HL_1073, HR_1074 }), 4); if (l_1478.t != T_OBJ || l_1478.o->kind != K_ARR) js_bad("for of"); else for (int i_1479 = 0; i_1479 < l_1478.o->n; i_1479++) { V i_1195 = l_1478.o->v[i_1479]; (void)i_1195; { setidx(idx(q_1162, i_1195), 1, val(mx(num(idx(idx(q_1162, i_1195), 1)), num(js_add(low_1178, b190(i_1195, D_1152)))))); } } }
{ V l_1481 = q_1162; if (l_1481.t != T_OBJ || l_1481.o->kind != K_ARR) js_bad("for of"); else for (int i_1482 = 0; i_1482 < l_1481.o->n; i_1482++) { V v_1196 = l_1481.o->v[i_1482]; (void)v_1196; { ({ V t_1484 = v_1196; auto t_1485 = 1; auto t_1486 = (num(idx(t_1484, t_1485)) - low_1178); setidx(t_1484, t_1485, val(t_1486)); (void)0; }); } } }
return q_1162;
return UNDEF;
}
static V w189(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b189((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:48 */
static float b193(V *E, V v_1205, V i_1206) {
return b177(num(idx(idx(E[0], E[1]), i_1206)), num(v_1205), num(E[2]));
}
static V w193(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b193(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* between, avatar-body.js:48 */
static V b192(V a_1200, V b_1201, V k_1202) {
V o_1203 = js_objlit(nullptr, nullptr, 0); (void)o_1203;
{ V l_1487 = js_keys(b_1201); for (int i_1488 = 0; i_1488 < l_1487.o->n; i_1488++) { V n_1204 = l_1487.o->v[i_1488]; (void)n_1204; { setidx(o_1203, n_1204, ((eq(S(js_typeof(idx(b_1201, n_1204))), S(W[668]))) ? N(b177(num(idx(a_1200, n_1204)), num(idx(b_1201, n_1204)), num(k_1202))) : ((({ V t_1489 = idx(b_1201, n_1204); t_1489.t == T_OBJ && t_1489.o->kind == K_ARR; })) ? js_mcall(idx(b_1201, n_1204), W[268], M_map, 1, Vs({ js_fn(w193, Vs({ a_1200, n_1204, k_1202 }), 3) })) : idx(b_1201, n_1204)))); } } }
return o_1203;
return UNDEF;
}
static V w192(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b192((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* soft, avatar-body.js:6 */
static float b178(float k_1119) {
return ((k_1119 * k_1119) * ((float)(3) - ((float)(2) * k_1119)));
}
static V w178(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b178((n > 0 ? num(A[0]) : NAN))); }
/* heart, avatar-body.js:45 */
static float b191(V q_1199) {
return (num(js_add(idx(idx(q_1199, HIP_1066), 1), idx(idx(q_1199, CHEST_1067), 1))) / (float)(2));
}
static V w191(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b191((n > 0 ? A[0] : UNDEF))); }
/* at, avatar-body.js:49 */
static V b194(V M_1207, float t_1208, V D_1209, V carry_1210) {
V K_1211 = get(M_1207, W[672], &C[651]); (void)K_1211;
V end_1212 = get(idx(K_1211, (js_len(K_1211) - (float)(1))), W[222], &C[652]); (void)end_1212;
int i_1213 = 0; (void)i_1213;
while (((((float)(i_1213) < (js_len(K_1211) - (float)(2)))) && ((num(get(idx(K_1211, (i_1213 + 1)), W[222], &C[653])) <= t_1208)))) { (void)i_1213++; }
V a_1214 = idx(K_1211, i_1213); (void)a_1214;
V b_1215 = ({ auto t_1490 = idx(K_1211, (i_1213 + 1)); tru(t_1490) ? t_1490 : a_1214; }); (void)b_1215;
float k_1216 = b176(((t_1208 - num(get(a_1214, W[222], &C[654]))) / mx(0.0001f, (num(get(b_1215, W[222], &C[655])) - num(get(a_1214, W[222], &C[656]))))), (float)(0), (float)(1)); (void)k_1216;
V P_1217 = b192(a_1214, b_1215, N((tru(get(a_1214, W[667], &C[657])) ? k_1216 : b178(k_1216)))); (void)P_1217;
if ((tru(carry_1210) && (eq(get(M_1207, W[331], &C[658]), S(W[676]))))) { set(P_1217, W[663], js_arr(Vs({ js_add(idx(get(P_1217, W[663], &C[659]), 0), 0.24f), js_add(idx(get(P_1217, W[663], &C[660]), 1), 0.6f), js_add(idx(get(P_1217, W[663], &C[661]), 2), 0.42f) }), 3), &C[662]);
if (((num(carry_1210) > (float)(1)))) { set(P_1217, W[663], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[663]);
set(P_1217, W[662], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[664]); } }
V q_1218 = b189(P_1217, D_1209); (void)q_1218;
if (tru(get(a_1214, W[319], &C[665]))) { int i0_1219 = i_1213; (void)i0_1219;
int i1_1220 = (i_1213 + 1); (void)i1_1220;
while ((((i0_1219 > 0)) && tru(get(idx(K_1211, (i0_1219 - 1)), W[319], &C[666])))) { (void)i0_1219--; }
while (((((float)(i1_1220) < (js_len(K_1211) - (float)(1)))) && tru(get(idx(K_1211, i1_1220), W[319], &C[667])))) { (void)i1_1220++; }
V t0_1221 = get(idx(K_1211, i0_1219), W[222], &C[668]); (void)t0_1221;
V t1_1222 = get(idx(K_1211, i1_1220), W[222], &C[669]); (void)t1_1222;
float u_1223 = ((t_1208 - num(t0_1221)) / (num(t1_1222) - num(t0_1221))); (void)u_1223;
float y0_1224 = b191(b189(idx(K_1211, i0_1219), D_1209)); (void)y0_1224;
float y1_1225 = b191(b189(idx(K_1211, i1_1220), D_1209)); (void)y1_1225;
float y_1226 = ((b177(y0_1224, y1_1225, u_1223) + ((((float)(G_1054) / (float)(2)) * (t_1208 - num(t0_1221))) * (num(t1_1222) - t_1208))) - b191(q_1218)); (void)y_1226;
{ V l_1491 = q_1218; if (l_1491.t != T_OBJ || l_1491.o->kind != K_ARR) js_bad("for of"); else for (int i_1492 = 0; i_1492 < l_1491.o->n; i_1492++) { V v_1227 = l_1491.o->v[i_1492]; (void)v_1227; { ({ V t_1494 = v_1227; auto t_1495 = 1; auto t_1496 = js_add(idx(t_1494, t_1495), y_1226); setidx(t_1494, t_1495, t_1496); (void)0; }); } } } }
return js_objlit(KT[256], Vs({ q_1218, P_1217, B((t_1208 >= num(end_1212))) }), 3);
return UNDEF;
}
static V w194(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b194((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* BONES, avatar-body.js:60 */
static V b195(V D_1228) {
return js_arr(Vs({ js_arr(Vs({ HIP_1066, CHEST_1067, get(D_1228, W[777], &C[675]) }), 3), js_arr(Vs({ CHEST_1067, HEAD_1068, js_add(get(D_1228, W[186], &C[676]), get(D_1228, W[482], &C[677])) }), 3), js_arr(Vs({ HEAD_1068, NOSE_1081, get(D_1228, W[482], &C[678]) }), 3), js_arr(Vs({ SL_1069, SR_1070, N(((float)(2) * num(get(D_1228, W[779], &C[679])))) }), 3), js_arr(Vs({ CHEST_1067, SL_1069, N(hyp(0.24f, num(get(D_1228, W[779], &C[680])))) }), 3), js_arr(Vs({ CHEST_1067, SR_1070, N(hyp(0.24f, num(get(D_1228, W[779], &C[681])))) }), 3), js_arr(Vs({ PL_1075, PR_1076, N(((float)(2) * num(get(D_1228, W[780], &C[682])))) }), 3), js_arr(Vs({ HIP_1066, PL_1075, get(D_1228, W[780], &C[683]) }), 3), js_arr(Vs({ HIP_1066, PR_1076, get(D_1228, W[780], &C[684]) }), 3), js_arr(Vs({ CHEST_1067, PL_1075, N(hyp(num(get(D_1228, W[777], &C[685])), num(get(D_1228, W[780], &C[686])))) }), 3), js_arr(Vs({ CHEST_1067, PR_1076, N(hyp(num(get(D_1228, W[777], &C[687])), num(get(D_1228, W[780], &C[688])))) }), 3), js_arr(Vs({ HIP_1066, SL_1069, N(hyp((num(get(D_1228, W[777], &C[689])) - 0.24f), num(get(D_1228, W[779], &C[690])))) }), 3), js_arr(Vs({ HIP_1066, SR_1070, N(hyp((num(get(D_1228, W[777], &C[691])) - 0.24f), num(get(D_1228, W[779], &C[692])))) }), 3), js_arr(Vs({ SL_1069, EL_1071, N((num(get(D_1228, W[778], &C[693])) / (float)(2))) }), 3), js_arr(Vs({ SR_1070, ER_1072, N((num(get(D_1228, W[778], &C[694])) / (float)(2))) }), 3), js_arr(Vs({ EL_1071, HL_1073, N((num(get(D_1228, W[778], &C[695])) / (float)(2))) }), 3), js_arr(Vs({ ER_1072, HR_1074, N((num(get(D_1228, W[778], &C[696])) / (float)(2))) }), 3), js_arr(Vs({ PL_1075, KL_1077, N((num(get(D_1228, W[776], &C[697])) / (float)(2))) }), 3), js_arr(Vs({ PR_1076, KR_1078, N((num(get(D_1228, W[776], &C[698])) / (float)(2))) }), 3), js_arr(Vs({ KL_1077, FL_1079, N((num(get(D_1228, W[776], &C[699])) / (float)(2))) }), 3), js_arr(Vs({ KR_1078, FR_1080, N((num(get(D_1228, W[776], &C[700])) / (float)(2))) }), 3), js_arr(Vs({ SL_1069, HEAD_1068, N(hyp(num(js_add(js_add(get(D_1228, W[186], &C[701]), get(D_1228, W[482], &C[702])), 0.24f)), num(get(D_1228, W[779], &C[703])))) }), 3), js_arr(Vs({ SR_1070, HEAD_1068, N(hyp(num(js_add(js_add(get(D_1228, W[186], &C[704]), get(D_1228, W[482], &C[705])), 0.24f)), num(get(D_1228, W[779], &C[706])))) }), 3), js_arr(Vs({ CHEST_1067, NOSE_1081, N(hyp(num(js_add(get(D_1228, W[186], &C[707]), get(D_1228, W[482], &C[708]))), num(get(D_1228, W[482], &C[709])))) }), 3) }), 24);
}
static V w195(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b195((n > 0 ? A[0] : UNDEF))); }
/* APART, avatar-body.js:61 */
static V b196(V D_1229) {
return js_arr(Vs({ js_arr(Vs({ HL_1073, SL_1069, N(0.5f) }), 3), js_arr(Vs({ HR_1074, SR_1070, N(0.5f) }), 3), js_arr(Vs({ FL_1079, PL_1075, N((num(get(D_1229, W[776], &C[712])) * 0.8f)) }), 3), js_arr(Vs({ FR_1080, PR_1076, N((num(get(D_1229, W[776], &C[713])) * 0.8f)) }), 3), js_arr(Vs({ KL_1077, KR_1078, N(0.3f) }), 3), js_arr(Vs({ HEAD_1068, HIP_1066, N(((num(get(D_1229, W[777], &C[714])) * 0.9f) + (num(get(D_1229, W[482], &C[715])) * 0.5f))) }), 3), js_arr(Vs({ KL_1077, CHEST_1067, N((num(get(D_1229, W[777], &C[716])) * 1.1f)) }), 3), js_arr(Vs({ KR_1078, CHEST_1067, N((num(get(D_1229, W[777], &C[717])) * 1.1f)) }), 3), js_arr(Vs({ HL_1073, HEAD_1068, js_add(get(D_1229, W[482], &C[718]), 0.2f) }), 3), js_arr(Vs({ HR_1074, HEAD_1068, js_add(get(D_1229, W[482], &C[719]), 0.2f) }), 3), js_arr(Vs({ NOSE_1081, HIP_1066, N((num(get(D_1229, W[777], &C[720])) * 0.7f)) }), 3) }), 11);
}
static V w196(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b196((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:66 */
static V b198(V *E, V a_1232) {
V D_1233 = get(E[0], W[787], &C[670]); (void)D_1233;
set(E[0], W[786], a_1232, &C[671]);
set(E[0], W[787], b186(a_1232), &C[672]);
if ((tru(get(E[0], W[784], &C[673])) && (!eq(js_json(D_1233), js_json(get(E[0], W[787], &C[674])))))) { set(E[0], W[797], b195(get(E[0], W[787], &C[710])), &C[711]);
set(E[0], W[28], b196(get(E[0], W[787], &C[721])), &C[722]); }
(void)js_mcall(E[0], W[798], M_none, 0, nullptr);
return UNDEF;
}
static V w198(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b198(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b200(V v_1236) {
return ({ V t_1497 = js_arr(nullptr, 0); js_push_all(t_1497, v_1236); t_1497; });
}
static V w200(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b200((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b199(V *E, V M_1234, V then_1235) {
set(E[0], W[316], (tru(get(E[0], W[784], &C[724])) ? js_mcall(get(E[0], W[784], &C[725]), W[268], M_map, 1, Vs({ js_fn(w200, nullptr, 0) })) : NUL_()), &C[726]);
set(E[0], W[789], val((tru(get(E[0], W[316], &C[727])) ? 0 : 1)), &C[728]);
set(E[0], W[43], M_1234, &C[729]);
set(E[0], W[222], val(0), &C[730]);
set(E[0], W[793], ({ auto t_1498 = then_1235; tru(t_1498) ? t_1498 : NUL_(); }), &C[731]);
if ((tru(get(E[0], W[695], &C[732])) && !tru(get(E[0], W[788], &C[733])))) { set(E[0], W[700], ({ auto t_1499 = get(E[0], W[700], &C[734]); tru(t_1499) ? t_1499 : N(0.001f); }), &C[735]); }
return UNDEF;
}
static V w199(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b199(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b202(V *E, V s_1240, V i_1241) {
V o_1242 = idx(E[0], i_1241); (void)o_1242;
V keep_1243 = ({ auto t_1500 = ({ auto t_1501 = o_1242; tru(t_1501) ? B(eq(get(o_1242, W[314], &C[743]), get(s_1240, W[314], &C[744]))) : t_1501; }); tru(t_1500) ? B(eq(get(o_1242, W[172], &C[745]), get(s_1240, W[172], &C[746]))) : t_1500; }); (void)keep_1243;
return ({ V t_1502 = js_objlit(nullptr, nullptr, 0); js_assign(t_1502, s_1240); js_put(t_1502, W[675], (tru(keep_1243) ? get(o_1242, W[675], &C[747]) : NUL_())); js_put(t_1502, W[802], (tru(keep_1243) ? get(o_1242, W[802], &C[748]) : NUL_())); t_1502; });
return UNDEF;
}
static V w202(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b202(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static bool b203(V s_1244) {
return !tru(get(s_1244, W[675], &C[758]));
}
static V w203(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b203((n > 0 ? A[0] : UNDEF))); }
/* fr, avatar-body.js:107 */
static V b216(V r_1307, V u_1308, V or_1309) {
u_1308 = b183(u_1308, UNDEF);
r_1307 = b183(b179(r_1307, u_1308, (-b181(r_1307, u_1308))), or_1309);
return js_objlit(KT[260], Vs({ r_1307, u_1308, b184(r_1307, u_1308) }), 3);
return UNDEF;
}
static V w216(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b216((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* frames, avatar-body.js:106 */
static V b215(V q_1302, V D_1303) {
V fr_1304 = js_fn(w216, nullptr, 0); (void)fr_1304;
V hu_1305 = b183(b180(idx(q_1302, HEAD_1068), idx(q_1302, CHEST_1067)), UNDEF); (void)hu_1305;
V hf_1306 = b183(({ auto a_1506 = b180(idx(q_1302, NOSE_1081), idx(q_1302, HEAD_1068)); auto a_1507 = hu_1305; auto a_1508 = (-b181(b180(idx(q_1302, NOSE_1081), idx(q_1302, HEAD_1068)), hu_1305)); b179(a_1506, a_1507, a_1508); }), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)); (void)hf_1306;
return js_objlit(KT[262], Vs({ js_objlit(KT[261], Vs({ b184(hu_1305, hf_1306), hu_1305, hf_1306, idx(q_1302, HEAD_1068) }), 4), ({ V t_1509 = js_objlit(nullptr, nullptr, 0); js_assign(t_1509, js_call(fr_1304, 3, Vs({ b180(idx(q_1302, SR_1070), idx(q_1302, SL_1069)), b180(idx(q_1302, CHEST_1067), idx(q_1302, HIP_1066)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1509, W[328], idx(q_1302, CHEST_1067)); t_1509; }), ({ V t_1510 = js_objlit(nullptr, nullptr, 0); js_assign(t_1510, js_call(fr_1304, 3, Vs({ b180(idx(q_1302, SR_1070), idx(q_1302, SL_1069)), b180(idx(q_1302, CHEST_1067), idx(q_1302, HIP_1066)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1510, W[328], idx(q_1302, HR_1074)); t_1510; }), ({ V t_1511 = js_objlit(nullptr, nullptr, 0); js_assign(t_1511, js_call(fr_1304, 3, Vs({ b180(idx(q_1302, PR_1076), idx(q_1302, PL_1075)), b180(idx(q_1302, CHEST_1067), idx(q_1302, HIP_1066)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1511, W[328], idx(q_1302, HIP_1066)); t_1511; }) }), 4);
return UNDEF;
}
static V w215(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b215((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-body.js:115 */
static V b219(V a_1316, V F_1317, float x_1318, float y_1319, float z_1320, float k_1321) {
V c_1322 = get(F_1317, W[328], &C[772]); (void)c_1322;
V r_1323 = get(F_1317, W[94], &C[773]); (void)r_1323;
V u_1324 = get(F_1317, W[802], &C[774]); (void)u_1324;
V f_1325 = get(F_1317, W[804], &C[775]); (void)f_1325;
{ int j_1326 = 0; (void)j_1326; for (; ((j_1326 < 3)); j_1326++) { setidx(a_1316, j_1326, js_add(idx(c_1322, j_1326), ((((num(idx(r_1323, j_1326)) * x_1318) + (num(idx(u_1324, j_1326)) * y_1319)) + (num(idx(f_1325, j_1326)) * z_1320)) * k_1321))); } }
return a_1316;
return UNDEF;
}
static V w219(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b219((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN))); }
/* out, avatar-body.js:110 */
static V b217(V F_1310, V v_1311, float k_1312) {
return js_arr(Vs({ js_add(idx(get(F_1310, W[328], &C[781]), 0), ((((num(idx(get(F_1310, W[94], &C[782]), 0)) * num(idx(v_1311, 0))) + (num(idx(get(F_1310, W[802], &C[783]), 0)) * num(idx(v_1311, 1)))) + (num(idx(get(F_1310, W[804], &C[784]), 0)) * num(idx(v_1311, 2)))) * k_1312)), js_add(idx(get(F_1310, W[328], &C[785]), 1), ((((num(idx(get(F_1310, W[94], &C[786]), 1)) * num(idx(v_1311, 0))) + (num(idx(get(F_1310, W[802], &C[787]), 1)) * num(idx(v_1311, 1)))) + (num(idx(get(F_1310, W[804], &C[788]), 1)) * num(idx(v_1311, 2)))) * k_1312)), js_add(idx(get(F_1310, W[328], &C[789]), 2), ((((num(idx(get(F_1310, W[94], &C[790]), 2)) * num(idx(v_1311, 0))) + (num(idx(get(F_1310, W[802], &C[791]), 2)) * num(idx(v_1311, 1)))) + (num(idx(get(F_1310, W[804], &C[792]), 2)) * num(idx(v_1311, 2)))) * k_1312)) }), 3);
}
static V w217(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b217((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* copy, avatar-body.js:115 */
static V b220(V a_1327, V b_1328) {
{ int j_1329 = 0; (void)j_1329; for (; ((j_1329 < 3)); j_1329++) { setidx(a_1327, j_1329, idx(b_1328, j_1329)); } }
return UNDEF;
}
static V w220(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b220((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* speeds, avatar-body.js:116 */
static V b221(V u_1330, V a_1331, V was_1332, V most_1333) {
{ int j_1334 = 0; (void)j_1334; for (; ((j_1334 < 3)); j_1334++) { setidx(u_1330, j_1334, val(b176(((num(idx(a_1331, j_1334)) - num(idx(was_1332, j_1334))) / DT_1055), (-num(most_1333)), num(most_1333)))); } }
return UNDEF;
}
static V w221(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b221((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* balloon, avatar-body.js:117 */
static V b222(V s_1335) {
V e_1336 = idx(get(s_1335, W[675], &C[801]), get(s_1335, W[314], &C[802])); (void)e_1336;
V u_1337 = idx(get(s_1335, W[802], &C[803]), get(s_1335, W[314], &C[804])); (void)u_1337;
float most_1338 = (num(get(s_1335, W[314], &C[805])) * num(get(s_1335, W[163], &C[806]))); (void)most_1338;
(void)b220(WAS_1104, e_1336);
({ V t_1517 = u_1337; auto t_1518 = 1; auto t_1519 = js_add(idx(t_1517, t_1518), (((float)(G_1054) * num(get(s_1335, W[281], &C[807]))) * DT_1055)); setidx(t_1517, t_1518, t_1519); (void)0; });
{ int j_1341 = 0; (void)j_1341; for (; ((j_1341 < 3)); j_1341++) { ({ V t_1520 = u_1337; auto t_1521 = j_1341; auto t_1522 = (num(idx(t_1520, t_1521)) * ((float)(1) - (num(get(s_1335, W[806], &C[808])) * DT_1055))); setidx(t_1520, t_1521, val(t_1522)); (void)0; });
({ V t_1523 = e_1336; auto t_1524 = j_1341; auto t_1525 = js_add(idx(t_1523, t_1524), (num(idx(u_1337, j_1341)) * DT_1055)); setidx(t_1523, t_1524, t_1525); (void)0; }); } }
float l_1339 = ({ auto t_1526 = hyp((num(idx(e_1336, 0)) - num(idx(ROOT_1101, 0))), (num(idx(e_1336, 1)) - num(idx(ROOT_1101, 1))), (num(idx(e_1336, 2)) - num(idx(ROOT_1101, 2)))); tru(t_1526) ? t_1526 : 0.00001f; }); (void)l_1339;
if (((l_1339 > most_1338))) { { int j_1342 = 0; (void)j_1342; for (; ((j_1342 < 3)); j_1342++) { setidx(e_1336, j_1342, js_add(idx(ROOT_1101, j_1342), (((num(idx(e_1336, j_1342)) - num(idx(ROOT_1101, j_1342))) / l_1339) * most_1338))); } } }
if (((num(idx(e_1336, 1)) < (float)(1)))) { setidx(e_1336, 1, val(1)); }
(void)b221(u_1337, e_1336, WAS_1104, N((float)(14)));
float slack_1340 = (mx((float)(0), (most_1338 - l_1339)) * 0.5f); (void)slack_1340;
(void)b220(idx(get(s_1335, W[675], &C[809]), 0), ROOT_1101);
{ int i_1343 = 1; (void)i_1343; for (; (((float)(i_1343) < num(get(s_1335, W[314], &C[810])))); i_1343++) { float k_1344 = ((float)(i_1343) / num(get(s_1335, W[314], &C[811]))); (void)k_1344;
V a_1345 = idx(get(s_1335, W[675], &C[812]), i_1343); (void)a_1345;
{ int j_1346 = 0; (void)j_1346; for (; ((j_1346 < 3)); j_1346++) { setidx(a_1345, j_1346, val(b177(num(idx(ROOT_1101, j_1346)), num(idx(e_1336, j_1346)), k_1344))); } }
({ V t_1527 = a_1345; auto t_1528 = 1; auto t_1529 = (num(idx(t_1527, t_1528)) - ((((slack_1340 * (float)(4)) * k_1344) * ((float)(1) - k_1344)) * 0.6f)); setidx(t_1527, t_1528, val(t_1529)); (void)0; }); } }
return UNDEF;
}
static V w222(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b222((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:123 */
static V b224() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w224(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b224()); }
/* string, avatar-body.js:122 */
static V b223(V s_1347, V f_1348, V F_1349, V D_1350) {
V p_1351 = get(s_1347, W[675], &C[813]); (void)p_1351;
V n_1352 = get(s_1347, W[314], &C[814]); (void)n_1352;
V step_1353 = get(s_1347, W[163], &C[815]); (void)step_1353;
float slow_1354 = ((float)(1) - (num(get(s_1347, W[806], &C[816])) * DT_1055)); (void)slow_1354;
V stiff_1355 = ({ auto t_1530 = get(s_1347, W[807], &C[817]); tru(t_1530) ? t_1530 : N((float)(0)); }); (void)stiff_1355;
int front_1356 = (tru(get(s_1347, W[702], &C[818])) ? 1 : 0); (void)front_1356;
if (!tru(get(s_1347, W[808], &C[819]))) { set(s_1347, W[808], js_mcall(p_1351, W[268], M_map, 1, Vs({ js_fn(w224, nullptr, 0) })), &C[820]); }
V old_1357 = get(s_1347, W[808], &C[821]); (void)old_1357;
{ int i_1370 = 0; (void)i_1370; for (; (((float)(i_1370) <= num(n_1352))); i_1370++) { (void)b220(idx(old_1357, i_1370), idx(p_1351, i_1370)); } }
(void)b220(idx(p_1351, 0), ROOT_1101);
if (tru(stiff_1355)) { V w_1371 = get(s_1347, W[805], &C[822]); (void)w_1371;
V c_1372 = get(f_1348, W[328], &C[823]); (void)c_1372;
(void)b219(WAY_1102, f_1348, num(idx(w_1371, 0)), num(idx(w_1371, 1)), num(idx(w_1371, 2)), (float)(1));
{ int j_1373 = 0; (void)j_1373; for (; ((j_1373 < 3)); j_1373++) { ({ V t_1531 = WAY_1102; auto t_1532 = j_1373; auto t_1533 = (num(idx(t_1531, t_1532)) - num(idx(c_1372, j_1373))); setidx(t_1531, t_1532, val(t_1533)); (void)0; }); } } }
{ int i_1374 = 1; (void)i_1374; for (; (((float)(i_1374) <= num(n_1352))); i_1374++) { V a_1375 = idx(p_1351, i_1374); (void)a_1375;
V b_1376 = idx(p_1351, (i_1374 - 1)); (void)b_1376;
V u_1377 = idx(get(s_1347, W[802], &C[824]), i_1374); (void)u_1377;
({ V t_1534 = u_1377; auto t_1535 = 1; auto t_1536 = (num(idx(t_1534, t_1535)) - (((float)(G_1054) * 0.8f) * DT_1055)); setidx(t_1534, t_1535, val(t_1536)); (void)0; });
{ int j_1378 = 0; (void)j_1378; for (; ((j_1378 < 3)); j_1378++) { ({ V t_1537 = u_1377; auto t_1538 = j_1378; auto t_1539 = (num(idx(t_1537, t_1538)) * slow_1354); setidx(t_1537, t_1538, val(t_1539)); (void)0; });
({ V t_1540 = a_1375; auto t_1541 = j_1378; auto t_1542 = js_add(idx(t_1540, t_1541), (num(idx(u_1377, j_1378)) * DT_1055)); setidx(t_1540, t_1541, t_1542); (void)0; }); } }
if (tru(stiff_1355)) { V x_1379 = idx(WAY_1102, 0); (void)x_1379;
V y_1380 = idx(WAY_1102, 1); (void)y_1380;
V z_1381 = idx(WAY_1102, 2); (void)z_1381;
if (((i_1374 > 1))) { V c_1383 = idx(p_1351, (i_1374 - 2)); (void)c_1383;
x_1379 = val(((num(idx(b_1376, 0)) - num(idx(c_1383, 0))) + (num(x_1379) * 0.3f)));
y_1380 = val(((num(idx(b_1376, 1)) - num(idx(c_1383, 1))) + (num(y_1380) * 0.3f)));
z_1381 = val(((num(idx(b_1376, 2)) - num(idx(c_1383, 2))) + (num(z_1381) * 0.3f))); }
float l_1382 = hyp(num(x_1379), num(y_1380), num(z_1381)); (void)l_1382;
if (((l_1382 < 0.00001f))) { x_1379 = val(0);
y_1380 = val(1);
z_1381 = val(0); } else { x_1379 = val((num(x_1379) / l_1382));
y_1380 = val((num(y_1380) / l_1382));
z_1381 = val((num(z_1381) / l_1382)); }
({ V t_1543 = a_1375; auto t_1544 = 0; auto t_1545 = js_add(idx(t_1543, t_1544), ((num(js_add(idx(b_1376, 0), (num(x_1379) * num(step_1353)))) - num(idx(a_1375, 0))) * num(stiff_1355))); setidx(t_1543, t_1544, t_1545); (void)0; });
({ V t_1546 = a_1375; auto t_1547 = 1; auto t_1548 = js_add(idx(t_1546, t_1547), ((num(js_add(idx(b_1376, 1), (num(y_1380) * num(step_1353)))) - num(idx(a_1375, 1))) * num(stiff_1355))); setidx(t_1546, t_1547, t_1548); (void)0; });
({ V t_1549 = a_1375; auto t_1550 = 2; auto t_1551 = js_add(idx(t_1549, t_1550), ((num(js_add(idx(b_1376, 2), (num(z_1381) * num(step_1353)))) - num(idx(a_1375, 2))) * num(stiff_1355))); setidx(t_1549, t_1550, t_1551); (void)0; }); } } }
V hc_1358 = get(get(F_1349, W[482], &C[825]), W[328], &C[826]); (void)hc_1358;
V cc_1359 = get(get(F_1349, W[578], &C[827]), W[328], &C[828]); (void)cc_1359;
V cu_1360 = get(get(F_1349, W[578], &C[829]), W[802], &C[830]); (void)cu_1360;
V cf_1361 = get(get(F_1349, W[578], &C[831]), W[804], &C[832]); (void)cf_1361;
V cr_1362 = get(get(F_1349, W[578], &C[833]), W[94], &C[834]); (void)cr_1362;
float hx_1363 = (num(idx(hc_1358, 0)) * (float)(1)); (void)hx_1363;
float hy_1364 = (num(idx(hc_1358, 1)) * (float)(1)); (void)hy_1364;
float hz_1365 = (num(idx(hc_1358, 2)) * (float)(1)); (void)hz_1365;
float r_1366 = (num(get(D_1350, W[482], &C[835])) * (tru(front_1356) ? 0.98f : 1.04f)); (void)r_1366;
V wide_1367 = js_add(get(D_1350, W[779], &C[836]), 0.15f); (void)wide_1367;
float deep0_1368 = (0.55f * num(get(D_1350, W[782], &C[837]))); (void)deep0_1368;
float foot_1369 = ((-num(get(D_1350, W[777], &C[838]))) - 0.4f); (void)foot_1369;
{ int m_1384 = 2; (void)m_1384; for (; tru(m_1384--); ) { { int i_1385 = 1; (void)i_1385; for (; (((float)(i_1385) <= num(n_1352))); i_1385++) { V a_1386 = idx(p_1351, i_1385); (void)a_1386;
V b_1387 = idx(p_1351, (i_1385 - 1)); (void)b_1387;
float bx_1388 = (num(idx(b_1387, 0)) * (float)(1)); (void)bx_1388;
float by_1389 = (num(idx(b_1387, 1)) * (float)(1)); (void)by_1389;
float bz_1390 = (num(idx(b_1387, 2)) * (float)(1)); (void)bz_1390;
float x_1391 = (num(idx(a_1386, 0)) - bx_1388); (void)x_1391;
float y_1392 = (num(idx(a_1386, 1)) - by_1389); (void)y_1392;
float z_1393 = (num(idx(a_1386, 2)) - bz_1390); (void)z_1393;
float k_1394 = (num(step_1353) / ({ auto t_1552 = hyp(x_1391, y_1392, z_1393); tru(t_1552) ? t_1552 : 0.00001f; })); (void)k_1394;
x_1391 = (bx_1388 + (x_1391 * k_1394));
y_1392 = (by_1389 + (y_1392 * k_1394));
z_1393 = (bz_1390 + (z_1393 * k_1394));
float dx_1395 = (x_1391 - hx_1363); (void)dx_1395;
float dy_1396 = (y_1392 - hy_1364); (void)dy_1396;
float dz_1397 = (z_1393 - hz_1365); (void)dz_1397;
float l_1398 = hyp(dx_1395, dy_1396, dz_1397); (void)l_1398;
if (((l_1398 < r_1366))) { k_1394 = (r_1366 / ({ auto t_1553 = l_1398; tru(t_1553) ? t_1553 : 0.00001f; }));
x_1391 = (hx_1363 + (dx_1395 * k_1394));
y_1392 = (hy_1364 + (dy_1396 * k_1394));
z_1393 = (hz_1365 + (dz_1397 * k_1394)); }
float ex_1399 = (x_1391 - num(idx(cc_1359, 0))); (void)ex_1399;
float ey_1400 = (y_1392 - num(idx(cc_1359, 1))); (void)ey_1400;
float ez_1401 = (z_1393 - num(idx(cc_1359, 2))); (void)ez_1401;
float up_1402 = (((ex_1399 * num(idx(cu_1360, 0))) + (ey_1400 * num(idx(cu_1360, 1)))) + (ez_1401 * num(idx(cu_1360, 2)))); (void)up_1402;
if ((((up_1402 < 0.1f)) && ((up_1402 > foot_1369)))) { float o_1403 = (((ex_1399 * num(idx(cf_1361, 0))) + (ey_1400 * num(idx(cf_1361, 1)))) + (ez_1401 * num(idx(cf_1361, 2)))); (void)o_1403;
float t_1404 = ((((ex_1399 * num(idx(cr_1362, 0))) + (ey_1400 * num(idx(cr_1362, 1)))) + (ez_1401 * num(idx(cr_1362, 2)))) / num(wide_1367)); (void)t_1404;
float d_1405 = (deep0_1368 * sqrtf(mx((float)(0), ((float)(1) - (t_1404 * t_1404))))); (void)d_1405;
float g_1406 = (tru(front_1356) ? mx((float)(0), (d_1405 - o_1403)) : mn((float)(0), ((-d_1405) - o_1403))); (void)g_1406;
x_1391 += (num(idx(cf_1361, 0)) * g_1406);
y_1392 += (num(idx(cf_1361, 1)) * g_1406);
z_1393 += (num(idx(cf_1361, 2)) * g_1406); }
setidx(a_1386, 0, val(x_1391));
setidx(a_1386, 1, val((((y_1392 < 0.08f)) ? 0.08f : y_1392)));
setidx(a_1386, 2, val(z_1393)); } } } }
{ int i_1407 = 1; (void)i_1407; for (; (((float)(i_1407) <= num(n_1352))); i_1407++) { (void)b221(idx(get(s_1347, W[802], &C[839]), i_1407), idx(p_1351, i_1407), idx(old_1357, i_1407), N((float)(40))); } }
return UNDEF;
}
static V w223(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b223((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* skirt, avatar-body.js:143 */
static V b225(V H_1408, V f_1409, V q_1410) {
int N_1411 = 8; (void)N_1411;
V c_1412 = get(f_1409, W[328], &C[841]); (void)c_1412;
float l_1413 = hyp((num(get(H_1408, W[257], &C[842])) - num(get(H_1408, W[809], &C[843]))), num(js_add(get(H_1408, W[38], &C[844]), get(H_1408, W[164], &C[845])))); (void)l_1413;
if (!tru(get(H_1408, W[675], &C[846]))) { set(H_1408, W[675], js_arr(nullptr, 0), &C[847]);
set(H_1408, W[802], js_arr(nullptr, 0), &C[848]);
{ int i_1414 = 0; (void)i_1414; for (; ((i_1414 < N_1411)); i_1414++) { float a_1415 = (((float)(i_1414) / (float)(N_1411)) * TAU_1053); (void)a_1415;
(void)js_mcall(get(H_1408, W[675], &C[849]), W[239], M_push, 1, Vs({ b219(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1409, (cosf(a_1415) * num(get(H_1408, W[257], &C[850]))), (-num(get(H_1408, W[38], &C[851]))), (sinf(a_1415) * num(get(H_1408, W[257], &C[852]))), (float)(1)) }));
(void)js_mcall(get(H_1408, W[802], &C[853]), W[239], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (!tru(get(H_1408, W[287], &C[854]))) { set(H_1408, W[287], js_arr(nullptr, 0), &C[855]);
{ int i_1416 = 0; (void)i_1416; for (; ((i_1416 < N_1411)); i_1416++) { (void)js_mcall(get(H_1408, W[287], &C[856]), W[239], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
{ int i_1417 = 0; (void)i_1417; for (; ((i_1417 < N_1411)); i_1417++) { float ca_1418 = cosf((((float)(i_1417) / (float)(N_1411)) * TAU_1053)); (void)ca_1418;
float sa_1419 = sinf((((float)(i_1417) / (float)(N_1411)) * TAU_1053)); (void)sa_1419;
V w_1420 = b219(idx(get(H_1408, W[287], &C[857]), i_1417), f_1409, (ca_1418 * num(get(H_1408, W[809], &C[858]))), num(get(H_1408, W[164], &C[859])), ((sa_1419 * num(get(H_1408, W[809], &C[860]))) * 0.8f), (float)(1)); (void)w_1420;
V p_1421 = idx(get(H_1408, W[675], &C[861]), i_1417); (void)p_1421;
V u_1422 = idx(get(H_1408, W[802], &C[862]), i_1417); (void)u_1422;
(void)b219(IDEAL_1103, f_1409, (ca_1418 * num(get(H_1408, W[257], &C[863]))), (-num(get(H_1408, W[38], &C[864]))), ((sa_1419 * num(get(H_1408, W[257], &C[865]))) * 0.85f), (float)(1));
(void)b220(WAS_1104, p_1421);
({ V t_1554 = u_1422; auto t_1555 = 1; auto t_1556 = (num(idx(t_1554, t_1555)) - (((float)(G_1054) * 0.5f) * DT_1055)); setidx(t_1554, t_1555, val(t_1556)); (void)0; });
{ int j_1425 = 0; (void)j_1425; for (; ((j_1425 < 3)); j_1425++) { ({ V t_1557 = u_1422; auto t_1558 = j_1425; auto t_1559 = js_add(idx(t_1557, t_1558), (((num(idx(IDEAL_1103, j_1425)) - num(idx(p_1421, j_1425))) * (float)(110)) * DT_1055)); setidx(t_1557, t_1558, t_1559); (void)0; });
({ V t_1560 = u_1422; auto t_1561 = j_1425; auto t_1562 = (num(idx(t_1560, t_1561)) * ((float)(1) - ((float)(7) * DT_1055))); setidx(t_1560, t_1561, val(t_1562)); (void)0; });
({ V t_1563 = p_1421; auto t_1564 = j_1425; auto t_1565 = js_add(idx(t_1563, t_1564), (num(idx(u_1422, j_1425)) * DT_1055)); setidx(t_1563, t_1564, t_1565); (void)0; }); } }
{ int m_1426 = 0; (void)m_1426; for (; ((m_1426 < 4)); m_1426++) { V a_1427 = idx(q_1410, (((m_1426 < 2)) ? KL_1077 : KR_1078)); (void)a_1427;
V b_1428 = idx(q_1410, (((m_1426 < 2)) ? FL_1079 : FR_1080)); (void)b_1428;
{ int j_1433 = 0; (void)j_1433; for (; ((j_1433 < 3)); j_1433++) { setidx(SPOT_1105, j_1433, val((tru((m_1426 % 2)) ? (num(js_add(idx(a_1427, j_1433), idx(b_1428, j_1433))) / (float)(2)) : (num(idx(a_1427, j_1433)) * (float)(1))))); } }
float x_1429 = (num(idx(p_1421, 0)) - num(idx(SPOT_1105, 0))); (void)x_1429;
float y_1430 = (num(idx(p_1421, 1)) - num(idx(SPOT_1105, 1))); (void)y_1430;
float z_1431 = (num(idx(p_1421, 2)) - num(idx(SPOT_1105, 2))); (void)z_1431;
float d_1432 = hyp(x_1429, y_1430, z_1431); (void)d_1432;
if (((d_1432 < 0.5f))) { if (((d_1432 < 0.00001f))) { setidx(p_1421, 1, js_add(idx(SPOT_1105, 1), 0.5f)); } else { setidx(p_1421, 0, js_add(idx(SPOT_1105, 0), ((x_1429 / d_1432) * 0.5f)));
setidx(p_1421, 1, js_add(idx(SPOT_1105, 1), ((y_1430 / d_1432) * 0.5f)));
setidx(p_1421, 2, js_add(idx(SPOT_1105, 2), ((z_1431 / d_1432) * 0.5f))); } } } }
float e_1423 = ({ auto t_1566 = hyp((num(idx(p_1421, 0)) - num(idx(w_1420, 0))), (num(idx(p_1421, 1)) - num(idx(w_1420, 1))), (num(idx(p_1421, 2)) - num(idx(w_1420, 2)))); tru(t_1566) ? t_1566 : 0.00001f; }); (void)e_1423;
float k_1424 = (b176(e_1423, (l_1413 * 0.8f), (l_1413 * 1.02f)) / e_1423); (void)k_1424;
{ int j_1434 = 0; (void)j_1434; for (; ((j_1434 < 3)); j_1434++) { setidx(p_1421, j_1434, js_add(idx(w_1420, j_1434), ((num(idx(p_1421, j_1434)) - num(idx(w_1420, j_1434))) * k_1424))); } }
if (((num(idx(p_1421, 1)) < 0.1f))) { setidx(p_1421, 1, val(0.1f)); }
(void)b221(u_1422, p_1421, WAS_1104, N((float)(40))); } }
return UNDEF;
}
static V w225(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b225((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hangs, avatar-body.js:156 */
static V b226(V B_1435, V G0_1436) {
if ((!tru(js_len(get(B_1435, W[790], &C[764]))) && !tru(get(B_1435, W[791], &C[765])))) { return UNDEF; }
V F_1437 = ({ auto t_1512 = G0_1436; tru(t_1512) ? t_1512 : b215(get(B_1435, W[784], &C[766]), get(B_1435, W[787], &C[767])); }); (void)F_1437;
V D_1438 = get(B_1435, W[787], &C[768]); (void)D_1438;
{ V l_1513 = get(B_1435, W[790], &C[769]); if (l_1513.t != T_OBJ || l_1513.o->kind != K_ARR) js_bad("for of"); else for (int i_1514 = 0; i_1514 < l_1513.o->n; i_1514++) { V s_1439 = l_1513.o->v[i_1514]; (void)s_1439; { V f_1440 = idx(F_1437, get(s_1439, W[271], &C[770])); (void)f_1440;
V v_1441 = get(s_1439, W[92], &C[771]); (void)v_1441;
(void)b219(ROOT_1101, f_1440, num(idx(v_1441, 0)), num(idx(v_1441, 1)), num(idx(v_1441, 2)), num(((eq(get(s_1439, W[271], &C[776]), S(W[482]))) ? get(D_1438, W[482], &C[777]) : N((float)(1)))));
if (!tru(get(s_1439, W[675], &C[778]))) { V way_1442 = ({ auto t_1516 = get(s_1439, W[805], &C[779]); tru(t_1516) ? t_1516 : (tru(get(s_1439, W[281], &C[780])) ? js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3) : NUL_()); }); (void)way_1442;
V to_1443 = (tru(way_1442) ? b183(b180(b217(f_1440, way_1442, (float)(1)), get(f_1440, W[328], &C[793])), UNDEF) : js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3)); (void)to_1443;
set(s_1439, W[675], js_arr(nullptr, 0), &C[794]);
set(s_1439, W[802], js_arr(nullptr, 0), &C[795]);
{ int i_1444 = 0; (void)i_1444; for (; (((float)(i_1444) <= num(get(s_1439, W[314], &C[796])))); i_1444++) { (void)js_mcall(get(s_1439, W[675], &C[797]), W[239], M_push, 1, Vs({ b179(ROOT_1101, to_1443, ((float)(i_1444) * num(get(s_1439, W[163], &C[798])))) }));
(void)js_mcall(get(s_1439, W[802], &C[799]), W[239], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (tru(get(s_1439, W[281], &C[800]))) { (void)b222(s_1439); } else { (void)b223(s_1439, f_1440, F_1437, D_1438); } } } }
if (tru(get(B_1435, W[791], &C[840]))) { (void)b225(get(B_1435, W[791], &C[866]), get(F_1437, W[780], &C[867]), get(B_1435, W[784], &C[868])); }
return UNDEF;
}
static V w226(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b226((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* settle, avatar-body.js:112 */
static V b218(V B_1313) {
V F_1314 = b215(get(B_1313, W[784], &C[762]), get(B_1313, W[787], &C[763])); (void)F_1314;
{ int i_1315 = 0; (void)i_1315; for (; ((i_1315 < 60)); i_1315++) { (void)b226(B_1313, F_1314); } }
return UNDEF;
}
static V w218(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b218((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b201(V *E) {
V H_1237 = (tru(get(js_global("window"), W[644], &C[737])) ? js_mcall(get(js_global("window"), W[644], &C[738]), W[801], M_none, 2, Vs({ get(E[0], W[786], &C[739]), get(E[0], W[787], &C[740]) })) : js_objlit(KT[259], Vs({ js_arr(nullptr, 0), NUL_() }), 2)); (void)H_1237;
V old_1238 = get(E[0], W[790], &C[741]); (void)old_1238;
set(E[0], W[790], js_mcall(get(H_1237, W[790], &C[742]), W[268], M_map, 1, Vs({ js_fn(w202, Vs({ old_1238 }), 1) })), &C[749]);
V h_1239 = get(E[0], W[791], &C[750]); (void)h_1239;
set(E[0], W[791], (tru(get(H_1237, W[791], &C[751])) ? ({ V t_1503 = js_objlit(nullptr, nullptr, 0); js_assign(t_1503, get(H_1237, W[791], &C[752])); js_put(t_1503, W[675], ({ auto t_1504 = h_1239; tru(t_1504) ? get(h_1239, W[675], &C[753]) : t_1504; })); js_put(t_1503, W[802], ({ auto t_1505 = h_1239; tru(t_1505) ? get(h_1239, W[802], &C[754]) : t_1505; })); t_1503; }) : NUL_()), &C[755]);
if ((tru(get(E[0], W[784], &C[756])) && (tru(js_mcall(get(E[0], W[790], &C[757]), W[803], M_some, 1, Vs({ js_fn(w203, nullptr, 0) }))) || (tru(get(E[0], W[791], &C[759])) && !tru(get(get(E[0], W[791], &C[760]), W[675], &C[761])))))) { (void)b218(E[0]); }
return UNDEF;
}
static V w201(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b201(E)); }
/* a function, avatar-body.js:70 */
static V b204(V *E, V p_1245) {
V best_1246 = val(0); (void)best_1246;
float d_1247 = 1000000000.f; (void)d_1247;
{ V l_1567 = js_arr(Vs({ HIP_1066, CHEST_1067, HEAD_1068, HL_1073, HR_1074, FL_1079, FR_1080 }), 7); if (l_1567.t != T_OBJ || l_1567.o->kind != K_ARR) js_bad("for of"); else for (int i_1568 = 0; i_1568 < l_1567.o->n; i_1568++) { V i_1248 = l_1567.o->v[i_1568]; (void)i_1248; { V v_1249 = idx(get(E[0], W[784], &C[874]), i_1248); (void)v_1249;
float l_1250 = hyp((num(idx(v_1249, 0)) - num(idx(p_1245, 0))), (num(idx(v_1249, 1)) - num(idx(p_1245, 1)))); (void)l_1250;
if (((l_1250 < d_1247))) { d_1247 = l_1250;
best_1246 = i_1248; } } } }
set(E[0], W[788], js_objlit(KT[263], Vs({ best_1246, js_arr(Vs({ idx(p_1245, 0), N(mx(0.2f, num(idx(p_1245, 1)))), idx(idx(get(E[0], W[784], &C[875]), best_1246), 2) }), 3) }), 2), &C[876]);
set(E[0], W[695], val(1), &C[877]);
set(E[0], W[700], val(0), &C[878]);
return UNDEF;
}
static V w204(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b204(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:71 */
static V b205(V *E, V p_1251) {
if (tru(get(E[0], W[788], &C[880]))) { setidx(get(get(E[0], W[788], &C[881]), W[675], &C[882]), 0, idx(p_1251, 0));
setidx(get(get(E[0], W[788], &C[883]), W[675], &C[884]), 1, val(mx(0.2f, num(idx(p_1251, 1))))); }
return UNDEF;
}
static V w205(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b205(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:72 */
static V b206(V *E) {
if (tru(get(E[0], W[788], &C[886]))) { set(E[0], W[788], NUL_(), &C[887]);
set(E[0], W[795], val(0), &C[888]); }
return UNDEF;
}
static V w206(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b206(E)); }
/* a function, avatar-body.js:85 */
static V b211(V *E, V v_1277, V i_1278) {
return js_arr(Vs({ N(b177(num(idx(idx(get(E[0], W[316], &C[953]), i_1278), 0)), num(idx(v_1277, 0)), num(E[1]))), N(b177(num(idx(idx(get(E[0], W[316], &C[954]), i_1278), 1)), num(idx(v_1277, 1)), num(E[1]))), N(b177(num(idx(idx(get(E[0], W[316], &C[955]), i_1278), 2)), num(idx(v_1277, 2)), num(E[1]))) }), 3);
}
static V w211(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b211(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b212(V v_1279) {
return ({ V t_1585 = js_arr(nullptr, 0); js_push_all(t_1585, v_1279); t_1585; });
}
static V w212(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b212((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b213() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w213(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b213()); }
/* a function, avatar-body.js:87 */
static V b214(V a_1280) {
return ({ V t_1587 = js_arr(nullptr, 0); js_push_all(t_1587, a_1280); t_1587; });
}
static V w214(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b214((n > 0 ? A[0] : UNDEF))); }
/* pull, avatar-body.js:77 */
static V b209(V a_1253, V b_1254, float l_1255, V both_1256) {
float x_1257 = (num(idx(b_1254, 0)) - num(idx(a_1253, 0))); (void)x_1257;
float y_1258 = (num(idx(b_1254, 1)) - num(idx(a_1253, 1))); (void)y_1258;
float z_1259 = (num(idx(b_1254, 2)) - num(idx(a_1253, 2))); (void)z_1259;
float e_1260 = ({ auto t_1615 = hyp(x_1257, y_1258, z_1259); tru(t_1615) ? t_1615 : 0.00001f; }); (void)e_1260;
if ((!tru(both_1256) && ((e_1260 >= l_1255)))) { return UNDEF; }
float f_1261 = (((e_1260 - l_1255) / e_1260) / (float)(2)); (void)f_1261;
({ V t_1616 = a_1253; auto t_1617 = 0; auto t_1618 = js_add(idx(t_1616, t_1617), (x_1257 * f_1261)); setidx(t_1616, t_1617, t_1618); (void)0; });
({ V t_1619 = a_1253; auto t_1620 = 1; auto t_1621 = js_add(idx(t_1619, t_1620), (y_1258 * f_1261)); setidx(t_1619, t_1620, t_1621); (void)0; });
({ V t_1622 = a_1253; auto t_1623 = 2; auto t_1624 = js_add(idx(t_1622, t_1623), (z_1259 * f_1261)); setidx(t_1622, t_1623, t_1624); (void)0; });
({ V t_1625 = b_1254; auto t_1626 = 0; auto t_1627 = (num(idx(t_1625, t_1626)) - (x_1257 * f_1261)); setidx(t_1625, t_1626, val(t_1627)); (void)0; });
({ V t_1628 = b_1254; auto t_1629 = 1; auto t_1630 = (num(idx(t_1628, t_1629)) - (y_1258 * f_1261)); setidx(t_1628, t_1629, val(t_1630)); (void)0; });
({ V t_1631 = b_1254; auto t_1632 = 2; auto t_1633 = (num(idx(t_1631, t_1632)) - (z_1259 * f_1261)); setidx(t_1631, t_1632, val(t_1633)); (void)0; });
return UNDEF;
}
static V w209(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b209((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* tick, avatar-body.js:80 */
static V b210(V B_1262) {
V D_1263 = get(B_1262, W[787], &C[894]); (void)D_1263;
V M_1264 = get(B_1262, W[43], &C[895]); (void)M_1264;
({ V t_1573 = B_1262;  auto t_1575 = js_add(get(t_1573, W[222], &C[896]), (DT_1055 * num(get(B_1262, W[132], &C[897])))); set(t_1573, W[222], t_1575, &C[896]); (void)0; });
V t_1265 = get(B_1262, W[222], &C[898]); (void)t_1265;
V end_1266 = get(idx(get(M_1264, W[672], &C[899]), (js_len(get(M_1264, W[672], &C[900])) - (float)(1))), W[222], &C[901]); (void)end_1266;
if ((tru(get(M_1264, W[686], &C[902])) && ((num(t_1265) > num(end_1266))))) { t_1265 = js_add(idx(get(M_1264, W[686], &C[903]), 0), fmodf((num(t_1265) - num(idx(get(M_1264, W[686], &C[904]), 0))), (num(idx(get(M_1264, W[686], &C[905]), 1)) - num(idx(get(M_1264, W[686], &C[906]), 0))))); } else { if (tru(get(M_1264, W[673], &C[907]))) { if (((num(t_1265) > num(end_1266)))) { set(B_1262, W[222], val(({ auto t_1576 = fmodf(num(t_1265), num(end_1266)); t_1265 = val(t_1576); t_1576; })), &C[908]);
set(B_1262, W[814], val(1), &C[909]); } } else { if (((num(t_1265) > num(end_1266)))) { if ((tru(get(M_1264, W[695], &C[910])) && !tru(get(B_1262, W[695], &C[911])))) { set(B_1262, W[695], val(1), &C[912]);
set(B_1262, W[795], val(0), &C[913]);
set(B_1262, W[700], val(0), &C[914]); } else { if (!tru(get(B_1262, W[695], &C[915]))) { V N_1274 = get(B_1262, W[793], &C[916]); (void)N_1274;
if (tru(N_1274)) { V n_1275 = ((eq(S(js_typeof(N_1274)), S(W[815]))) ? js_call(N_1274, 0, nullptr) : N_1274); (void)n_1275;
set(B_1262, W[316], NUL_(), &C[917]);
set(B_1262, W[43], ({ auto t_1577 = get(n_1275, W[43], &C[918]); tru(t_1577) ? t_1577 : n_1275; }), &C[919]);
set(B_1262, W[793], (tru(get(n_1275, W[43], &C[920])) ? get(n_1275, W[816], &C[921]) : NUL_()), &C[922]);
set(B_1262, W[222], val(({ auto t_1578 = 0; t_1265 = val(t_1578); t_1578; })), &C[923]);
set(B_1262, W[789], val(1), &C[924]);
set(B_1262, W[818], get(B_1262, W[817], &C[925]), &C[926]);
set(B_1262, W[789], val(0), &C[927]);
set(B_1262, W[316], get(B_1262, W[817], &C[928]), &C[929]); } else { t_1265 = end_1266; } } } } } }
V A_1267 = b194(get(B_1262, W[43], &C[930]), num(t_1265), D_1263, N((float)((tru(get(B_1262, W[819], &C[931])) ? 2 : (tru(get(get(get(B_1262, W[786], &C[932]), W[361], &C[933]), W[327], &C[934])) ? 1 : 0))))); (void)A_1267;
V q_1268 = get(A_1267, W[784], &C[935]); (void)q_1268;
({ V t_1579 = get(B_1262, W[215], &C[941]);  auto t_1581 = js_add(get(t_1579, W[223], &C[936]), ((num(get(get(A_1267, W[785], &C[937]), W[223], &C[938])) - num(get(get(B_1262, W[215], &C[939]), W[223], &C[940]))) * 0.12f)); set(t_1579, W[223], t_1581, &C[936]); (void)0; });
({ V t_1582 = get(B_1262, W[215], &C[947]);  auto t_1584 = js_add(get(t_1582, W[104], &C[942]), ((num(get(get(A_1267, W[785], &C[943]), W[104], &C[944])) - num(get(get(B_1262, W[215], &C[945]), W[104], &C[946]))) * 0.16f)); set(t_1582, W[104], t_1584, &C[942]); (void)0; });
if ((((num(get(B_1262, W[789], &C[948])) < (float)(1))) && tru(get(B_1262, W[316], &C[949])))) { set(B_1262, W[789], val(mn((float)(1), num(js_add(get(B_1262, W[789], &C[950]), (DT_1055 / 0.28f))))), &C[951]);
float k_1276 = b178(num(get(B_1262, W[789], &C[952]))); (void)k_1276;
q_1268 = js_mcall(q_1268, W[268], M_map, 1, Vs({ js_fn(w211, Vs({ B_1262, val(k_1276) }), 2) })); }
if (!tru(get(B_1262, W[784], &C[956]))) { set(B_1262, W[784], js_mcall(q_1268, W[268], M_map, 1, Vs({ js_fn(w212, nullptr, 0) })), &C[957]);
set(B_1262, W[315], js_mcall(q_1268, W[268], M_map, 1, Vs({ js_fn(w213, nullptr, 0) })), &C[958]);
(void)b218(B_1262); }
V goal_1269 = ({ auto t_1586 = get(B_1262, W[817], &C[959]); tru(t_1586) ? t_1586 : q_1268; }); (void)goal_1269;
V p_1270 = get(B_1262, W[784], &C[960]); (void)p_1270;
V v_1271 = get(B_1262, W[315], &C[961]); (void)v_1271;
V old_1272 = js_mcall(p_1270, W[268], M_map, 1, Vs({ js_fn(w214, nullptr, 0) })); (void)old_1272;
float m_1273 = (float)(1); (void)m_1273;
if (tru(get(B_1262, W[695], &C[962]))) { m_1273 = (float)(0);
if (!tru(get(B_1262, W[788], &C[963]))) { ({ V t_1588 = B_1262;  auto t_1590 = js_add(get(t_1588, W[795], &C[964]), DT_1055); set(t_1588, W[795], t_1590, &C[964]); (void)0; });
if ((((num(get(B_1262, W[795], &C[965])) > 1.7f)) && !tru(get(B_1262, W[700], &C[966])))) { set(B_1262, W[700], val(0.001f), &C[967]); } }
if (tru(get(B_1262, W[700], &C[968]))) { if (tru(get(get(B_1262, W[43], &C[969]), W[695], &C[970]))) { set(B_1262, W[43], js_mcall(get(js_global("window"), W[774], &C[971]), W[771], M_none, 1, Vs({ S(W[676]) })), &C[972]);
set(B_1262, W[222], val(0), &C[973]); }
({ V t_1591 = B_1262;  auto t_1593 = js_add(get(t_1591, W[700], &C[974]), (DT_1055 / 1.1f)); set(t_1591, W[700], t_1593, &C[974]); (void)0; });
m_1273 = b178(b176(num(get(B_1262, W[700], &C[975])), (float)(0), (float)(1)));
m_1273 *= m_1273;
if (((num(get(B_1262, W[700], &C[976])) >= (float)(1)))) { set(B_1262, W[695], val(0), &C[977]);
set(B_1262, W[700], val(0), &C[978]);
m_1273 = (float)(1); }
({ V t_1594 = get(B_1262, W[215], &C[980]);  auto t_1596 = (num(get(t_1594, W[223], &C[979])) * 0.97f); set(t_1594, W[223], val(t_1596), &C[979]); (void)0; }); } else { ({ V t_1597 = get(B_1262, W[215], &C[985]);  auto t_1599 = js_add(get(t_1597, W[223], &C[981]), (((float)((tru(get(B_1262, W[788], &C[982])) ? 0 : 1)) - num(get(get(B_1262, W[215], &C[983]), W[223], &C[984]))) * 0.05f)); set(t_1597, W[223], t_1599, &C[981]); (void)0; }); }
if (tru(get(B_1262, W[788], &C[986]))) { ({ V t_1600 = get(B_1262, W[215], &C[990]);  auto t_1602 = js_add(get(t_1600, W[104], &C[987]), ((0.7f - num(get(get(B_1262, W[215], &C[988]), W[104], &C[989]))) * 0.1f)); set(t_1600, W[104], t_1602, &C[987]); (void)0; }); } }
{ int i_1281 = 0; (void)i_1281; for (; ((i_1281 < 16)); i_1281++) { float k_1282 = (num(idx(FIRM_1092, i_1281)) * m_1273); (void)k_1282;
float c_1283 = ((((float)(2) * 0.62f) * sqrtf(k_1282)) + (((float)(1) - m_1273) * 0.6f)); (void)c_1283;
{ int j_1284 = 0; (void)j_1284; for (; ((j_1284 < 3)); j_1284++) { float gv_1285 = (tru(get(B_1262, W[817], &C[991])) ? b176(((num(idx(idx(q_1268, i_1281), j_1284)) - num(idx(idx(goal_1269, i_1281), j_1284))) / DT_1055), (float)((-60)), (float)(60)) : (float)(0)); (void)gv_1285;
({ V t_1603 = idx(v_1271, i_1281); auto t_1604 = j_1284; auto t_1605 = js_add(idx(t_1603, t_1604), (((((num(idx(idx(q_1268, i_1281), j_1284)) - num(idx(idx(p_1270, i_1281), j_1284))) * k_1282) + ((((gv_1285 * 0.85f) * m_1273) - num(idx(idx(v_1271, i_1281), j_1284))) * c_1283)) - ((((float)(j_1284) == (float)(1))) ? ((float)(G_1054) * ((float)(1) - m_1273)) : (float)(0))) * DT_1055)); setidx(t_1603, t_1604, t_1605); (void)0; });
({ V t_1606 = idx(p_1270, i_1281); auto t_1607 = j_1284; auto t_1608 = js_add(idx(t_1606, t_1607), (num(idx(idx(v_1271, i_1281), j_1284)) * DT_1055)); setidx(t_1606, t_1607, t_1608); (void)0; }); } } } }
if (tru(get(B_1262, W[788], &C[992]))) { V h_1286 = get(B_1262, W[788], &C[993]); (void)h_1286;
V a_1287 = idx(p_1270, get(h_1286, W[810], &C[994])); (void)a_1287;
{ int j_1288 = 0; (void)j_1288; for (; ((j_1288 < 3)); j_1288++) { ({ V t_1609 = a_1287; auto t_1610 = j_1288; auto t_1611 = js_add(idx(t_1609, t_1610), ((num(idx(get(h_1286, W[675], &C[995]), j_1288)) - num(idx(a_1287, j_1288))) * 0.35f)); setidx(t_1609, t_1610, t_1611); (void)0; }); } } }
{ int n_1289 = (tru(get(B_1262, W[695], &C[996])) ? 8 : 3); (void)n_1289; for (; tru(n_1289--); ) { { V l_1612 = get(B_1262, W[797], &C[997]); if (l_1612.t != T_OBJ || l_1612.o->kind != K_ARR) js_bad("for of"); else for (int i_1613 = 0; i_1613 < l_1612.o->n; i_1613++) { V t_1614 = l_1612.o->v[i_1613]; V a_1290 = idx(t_1614, 0); (void)a_1290; V b_1291 = idx(t_1614, 1); (void)b_1291; V l_1292 = idx(t_1614, 2); (void)l_1292; { (void)b209(idx(p_1270, a_1290), idx(p_1270, b_1291), num(l_1292), N((float)(1))); } } }
if (tru(get(B_1262, W[695], &C[998]))) { { V l_1634 = get(B_1262, W[28], &C[999]); if (l_1634.t != T_OBJ || l_1634.o->kind != K_ARR) js_bad("for of"); else for (int i_1635 = 0; i_1635 < l_1634.o->n; i_1635++) { V t_1636 = l_1634.o->v[i_1635]; V a_1293 = idx(t_1636, 0); (void)a_1293; V b_1294 = idx(t_1636, 1); (void)b_1294; V l_1295 = idx(t_1636, 2); (void)l_1295; { (void)b209(idx(p_1270, a_1293), idx(p_1270, b_1294), num(l_1295), N((float)(0))); } } } }
{ int i_1296 = 0; (void)i_1296; for (; ((i_1296 < 15)); i_1296++) { float r_1297 = (num(b190(N((float)(i_1296)), D_1263)) * (tru(get(B_1262, W[695], &C[1000])) ? (float)(1) : 0.96f)); (void)r_1297;
if (((num(idx(idx(p_1270, i_1296), 1)) < r_1297))) { setidx(idx(p_1270, i_1296), 1, val(r_1297)); } } }
if (tru(get(B_1262, W[695], &C[1001]))) { { int i_1298 = 0; (void)i_1298; for (; ((i_1298 < 16)); i_1298++) { setidx(idx(p_1270, i_1298), 0, val(b176(num(idx(idx(p_1270, i_1298), 0)), (-3.4f), 3.4f)));
setidx(idx(p_1270, i_1298), 2, val(b176(num(idx(idx(p_1270, i_1298), 2)), (-1.6f), 1.6f))); } } } } }
{ int i_1299 = 0; (void)i_1299; for (; ((i_1299 < 16)); i_1299++) { bool down_1300 = (num(idx(idx(p_1270, i_1299), 1)) <= (num(b190(N((float)(i_1299)), D_1263)) * 1.01f)); (void)down_1300;
{ int j_1301 = 0; (void)j_1301; for (; ((j_1301 < 3)); j_1301++) { setidx(idx(v_1271, i_1299), j_1301, val((((num(idx(idx(p_1270, i_1299), j_1301)) - num(idx(idx(old_1272, i_1299), j_1301))) / DT_1055) * (((tru(get(B_1262, W[695], &C[1002])) && (down_1300)) && (((float)(j_1301) != (float)(1)))) ? 0.9f : (float)(1))))); } } } }
set(B_1262, W[817], q_1268, &C[1003]);
(void)b226(B_1262, UNDEF);
return UNDEF;
}
static V w210(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b210((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:73 */
static V b207(V *E, V dt_1252) {
set(E[0], W[259], val(mn(0.05f, num(js_add(get(E[0], W[259], &C[890]), dt_1252)))), &C[891]);
while (((num(get(E[0], W[259], &C[892])) >= DT_1055))) { ({ V t_1570 = E[0];  auto t_1572 = (num(get(t_1570, W[259], &C[893])) - DT_1055); set(t_1570, W[259], val(t_1572), &C[893]); (void)0; });
(void)b210(E[0]); }
return UNDEF;
}
static V w207(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b207(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:74 */
static V b208(V *E) {
return b215(get(E[0], W[784], &C[1005]), get(E[0], W[787], &C[1006]));
}
static V w208(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b208(E)); }
/* make, avatar-body.js:64 */
static V b197(V av_1230) {
V B_1231 = js_objlit(KT[258], Vs({ av_1230, b186(av_1230), NUL_(), NUL_(), NUL_(), N((float)(0)), N((float)(1)), N((float)(0)), NUL_(), NUL_(), N((float)(1)), js_objlit(KT[257], Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(nullptr, 0), NUL_(), N((float)(0)), NUL_(), NUL_(), N((float)(0)), N((float)(0)), N((float)(0)), NUL_() }), 21); (void)B_1231;
set(B_1231, W[799], js_fn(w198, Vs({ B_1231 }), 1), &C[723]);
set(B_1231, W[800], js_fn(w199, Vs({ B_1231 }), 1), &C[736]);
set(B_1231, W[798], js_fn(w201, Vs({ B_1231 }), 1), &C[869]);
set(B_1231, W[797], b195(get(B_1231, W[787], &C[870])), &C[871]);
set(B_1231, W[28], b196(get(B_1231, W[787], &C[872])), &C[873]);
set(B_1231, W[811], js_fn(w204, Vs({ B_1231 }), 1), &C[879]);
set(B_1231, W[812], js_fn(w205, Vs({ B_1231 }), 1), &C[885]);
set(B_1231, W[813], js_fn(w206, Vs({ B_1231 }), 1), &C[889]);
set(B_1231, W[163], js_fn(w207, Vs({ B_1231 }), 1), &C[1004]);
set(B_1231, W[820], js_fn(w208, Vs({ B_1231 }), 1), &C[1007]);
(void)js_mcall(B_1231, W[798], M_none, 0, nullptr);
return B_1231;
return UNDEF;
}
static V w197(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b197((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:166 */
static V b228(V *E) {
V F_1451 = b215(get(E[0], W[784], &C[1016]), get(E[0], W[787], &C[1017])); (void)F_1451;
(void)b226(E[1], F_1451);
(void)b226(E[1], F_1451);
return UNDEF;
}
static V w228(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b228(E)); }
/* a function, avatar-body.js:166 */
static V b229(V *E) {
return b215(get(E[0], W[784], &C[1019]), get(E[0], W[787], &C[1020]));
}
static V w229(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b229(E)); }
/* twin, avatar-body.js:166 */
static V b227(V B_1445, V av_1446) {
V T_1447 = ({ V t_1637 = js_objlit(nullptr, nullptr, 0); js_assign(t_1637, B_1445); js_put(t_1637, W[786], av_1446); js_put(t_1637, W[787], ({ V t_1638 = js_objlit(nullptr, nullptr, 0); js_assign(t_1638, get(B_1445, W[787], &C[1008])); t_1638; })); js_put(t_1637, W[790], js_arr(nullptr, 0)); js_put(t_1637, W[791], NUL_()); t_1637; }); (void)T_1447;
V H_1448 = js_mcall(get(js_global("window"), W[644], &C[1009]), W[801], M_none, 2, Vs({ av_1446, b186(av_1446) })); (void)H_1448;
set(T_1447, W[790], get(H_1448, W[790], &C[1010]), &C[1011]);
set(T_1447, W[791], get(H_1448, W[791], &C[1012]), &C[1013]);
V F0_1449 = b215(get(B_1445, W[784], &C[1014]), get(B_1445, W[787], &C[1015])); (void)F0_1449;
{ int i_1450 = 0; (void)i_1450; for (; ((i_1450 < 50)); i_1450++) { (void)b226(T_1447, F0_1449); } }
set(T_1447, W[163], js_fn(w228, Vs({ B_1445, T_1447 }), 2), &C[1018]);
set(T_1447, W[820], js_fn(w229, Vs({ B_1445 }), 1), &C[1021]);
return T_1447;
return UNDEF;
}
static V w227(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b227((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:167 */
static V b231() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w231(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b231()); }
/* still, avatar-body.js:167 */
static V b230(V av_1452, V move_1453, float t_1454, V show_1455) {
if (move_1453.t == T_UNDEF) move_1453 = S(W[676]); if (show_1455.t == T_UNDEF) show_1455 = B(false); V B_1456 = b197(av_1452); (void)B_1456;
set(B_1456, W[43], js_mcall(get(js_global("window"), W[774], &C[1022]), W[771], M_none, 1, Vs({ move_1453 })), &C[1023]);
set(B_1456, W[784], get(b194(get(B_1456, W[43], &C[1024]), t_1454, get(B_1456, W[787], &C[1025]), N((float)((tru(show_1455) ? 2 : (tru(get(get(av_1452, W[361], &C[1026]), W[327], &C[1027])) ? 1 : 0))))), W[784], &C[1028]), &C[1029]);
set(B_1456, W[315], js_mcall(get(B_1456, W[784], &C[1030]), W[268], M_map, 1, Vs({ js_fn(w231, nullptr, 0) })), &C[1031]);
V F_1457 = b215(get(B_1456, W[784], &C[1032]), get(B_1456, W[787], &C[1033])); (void)F_1457;
{ int i_1458 = 0; (void)i_1458; for (; ((i_1458 < 90)); i_1458++) { (void)b226(B_1456, F_1457); } }
return B_1456;
return UNDEF;
}
static V w230(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b230((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(0)), (n > 3 ? A[3] : UNDEF))); }
/* mid, avatar-body.js:8 */
static V b185(V a_1133, V b_1134) {
return js_arr(Vs({ N((num(js_add(idx(a_1133, 0), idx(b_1134, 0))) / (float)(2))), N((num(js_add(idx(a_1133, 1), idx(b_1134, 1))) / (float)(2))), N((num(js_add(idx(a_1133, 2), idx(b_1134, 2))) / (float)(2))) }), 3);
}
static V w185(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b185((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* total, avatar-body.js:18 */
static V b187(V D_1143) {
return js_add(js_add(js_add(js_add(get(D_1143, W[781], &C[1034]), get(D_1143, W[776], &C[1035])), get(D_1143, W[777], &C[1036])), get(D_1143, W[186], &C[1037])), ((float)(2) * num(get(D_1143, W[482], &C[1038]))));
}
static V w187(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b187((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-body.js */
static void s232(void) {
sizes_1082 = js_fn(w186, nullptr, 0); bend_1084 = js_fn(w188, nullptr, 0); place_1085 = js_fn(w189, nullptr, 0); between_1088 = js_fn(w192, nullptr, 0); at_1089 = js_fn(w194, nullptr, 0); make_1093 = js_fn(w197, nullptr, 0); pull_1094 = js_fn(w209, nullptr, 0); tick_1095 = js_fn(w210, nullptr, 0); frames_1096 = js_fn(w215, nullptr, 0); speeds_1106 = js_fn(w221, nullptr, 0); balloon_1107 = js_fn(w222, nullptr, 0); string_1108 = js_fn(w223, nullptr, 0); skirt_1109 = js_fn(w225, nullptr, 0); hangs_1110 = js_fn(w226, nullptr, 0); twin_1111 = js_fn(w227, nullptr, 0); still_1112 = js_fn(w230, nullptr, 0); 
PI_1052 = 3.14159265f;
TAU_1053 = ((float)(2) * PI_1052);
G_1054 = 36;
DT_1055 = ((float)(1) / (float)(120));
cl_1056 = js_fn(w176, nullptr, 0);
mix_1057 = js_fn(w177, nullptr, 0);
soft_1058 = js_fn(w178, nullptr, 0);
add_1059 = js_fn(w179, nullptr, 0);
sub_1060 = js_fn(w180, nullptr, 0);
dot_1061 = js_fn(w181, nullptr, 0);
len_1062 = js_fn(w182, nullptr, 0);
unit_1063 = js_fn(w183, nullptr, 0);
cross_1064 = js_fn(w184, nullptr, 0);
mid_1065 = js_fn(w185, nullptr, 0);
V t_1639 = js_mcall(js_newarr(N((float)(16))), W[672], M_keys, 0, nullptr); HIP_1066 = idx(t_1639, 0); CHEST_1067 = idx(t_1639, 1); HEAD_1068 = idx(t_1639, 2); SL_1069 = idx(t_1639, 3); SR_1070 = idx(t_1639, 4); EL_1071 = idx(t_1639, 5); ER_1072 = idx(t_1639, 6); HL_1073 = idx(t_1639, 7); HR_1074 = idx(t_1639, 8); PL_1075 = idx(t_1639, 9); PR_1076 = idx(t_1639, 10); KL_1077 = idx(t_1639, 11); KR_1078 = idx(t_1639, 12); FL_1079 = idx(t_1639, 13); FR_1080 = idx(t_1639, 14); NOSE_1081 = idx(t_1639, 15);

total_1083 = js_fn(w187, nullptr, 0);


rest_1086 = js_fn(w190, nullptr, 0);
heart_1087 = js_fn(w191, nullptr, 0);


BONES_1090 = js_fn(w195, nullptr, 0);
APART_1091 = js_fn(w196, nullptr, 0);
FIRM_1092 = js_arr(Vs({ N((float)(1100)), N((float)(1100)), N((float)(1000)), N((float)(1000)), N((float)(1000)), N((float)(760)), N((float)(760)), N((float)(620)), N((float)(620)), N((float)(1200)), N((float)(1200)), N((float)(1100)), N((float)(1100)), N((float)(1500)), N((float)(1500)), N((float)(1000)) }), 16);




out_1097 = js_fn(w217, nullptr, 0);
settle_1098 = js_fn(w218, nullptr, 0);
put_1099 = js_fn(w219, nullptr, 0);
copy_1100 = js_fn(w220, nullptr, 0);
ROOT_1101 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAY_1102 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
IDEAL_1103 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAS_1104 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
SPOT_1105 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);







set(js_global("window"), W[850], js_objlit(KT[265], Vs({ make_1093, twin_1111, still_1112, place_1085, at_1089, sizes_1082, total_1083, frames_1096, out_1097, add_1059, sub_1060, dot_1061, unit_1063, len_1062, mid_1065, mix_1057, cl_1056, soft_1058, cross_1064, js_objlit(KT[264], Vs({ HIP_1066, CHEST_1067, HEAD_1068, SL_1069, SR_1070, EL_1071, ER_1072, HL_1073, HR_1074, PL_1075, PR_1076, KL_1077, KR_1078, FL_1079, FR_1080, NOSE_1081 }), 16) }), 20), &C[1039]);

}
/* line, avatar-draw.js:12 */
static V b244(V p_1755, V w_1756, V c_1757, V close_1758) {
if (((js_len(p_1755) < (float)(1)))) { return UNDEF; }
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ idx(idx(p_1755, 0), 0), idx(idx(p_1755, 0), 1) }));
if (((js_len(p_1755) == (float)(1)))) { (void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ js_add(idx(idx(p_1755, 0), 0), 0.01f), idx(idx(p_1755, 0), 1) })); }
{ int i_1759 = 1; (void)i_1759; for (; (((float)(i_1759) < js_len(p_1755))); i_1759++) { (void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ idx(idx(p_1755, i_1759), 0), idx(idx(p_1755, i_1759), 1) })); } }
if (tru(close_1758)) { (void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr); }
set(g_1664, W[232], w_1756, &C[1040]);
set(g_1664, W[234], c_1757, &C[1041]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr);
return UNDEF;
}
static V w244(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b244((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* area, avatar-draw.js:13 */
static V b245(V p_1760, V c_1761, V round_1762) {
if (round_1762.t == T_UNDEF) round_1762 = N((float)(0)); if (((js_len(p_1760) < (float)(3)))) { return UNDEF; }
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ idx(idx(p_1760, 0), 0), idx(idx(p_1760, 0), 1) }));
{ int i_1763 = 1; (void)i_1763; for (; (((float)(i_1763) < js_len(p_1760))); i_1763++) { (void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ idx(idx(p_1760, i_1763), 0), idx(idx(p_1760, i_1763), 1) })); } }
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], c_1761, &C[1042]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
if (tru(round_1762)) { set(g_1664, W[232], round_1762, &C[1043]);
set(g_1664, W[234], c_1761, &C[1044]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w245(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b245((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ball, avatar-draw.js:14 */
static V b246(V x_1764, V y_1765, V r_1766, V c_1767) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[227], M_arc, 5, Vs({ x_1764, y_1765, N(mx((float)(0), num(r_1766))), N((float)(0)), N(TAU_1652) }));
set(g_1664, W[233], c_1767, &C[1045]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w246(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b246((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* oval, avatar-draw.js:15 */
static V b247(V x_1768, V y_1769, V a_1770, V b_1771, V turn_1772, V c_1773) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[851], M_ellipse, 7, Vs({ x_1768, y_1769, N(mx((float)(0), num(a_1770))), N(mx((float)(0), num(b_1771))), turn_1772, N((float)(0)), N(TAU_1652) }));
set(g_1664, W[233], c_1773, &C[1046]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w247(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b247((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* turn, avatar-draw.js:22 */
static V b255(V *E, V v_1834) {
return js_arr(Vs({ N(((num(idx(v_1834, 0)) * num(E[0])) - (num(idx(v_1834, 1)) * num(E[1])))), N(((num(idx(v_1834, 0)) * num(E[1])) + (num(idx(v_1834, 1)) * num(E[0])))), idx(v_1834, 2) }), 3);
}
static V w255(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b255(E, (n > 0 ? A[0] : UNDEF))); }
/* at, avatar-draw.js:11 */
static V b243(V p_1754) {
return js_arr(Vs({ js_add(ox_1666, (num(idx(p_1754, 0)) * num(S_1665))), N((num(oy_1667) - ((num(idx(p_1754, 1)) - (num(idx(p_1754, 2)) * 0.16f)) * num(S_1665)))) }), 2);
}
static V w243(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b243((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-draw.js:24 */
static V b256(V *E, float x_1835, float y_1836) {
x_1835 *= (num(E[0]) * (((y_1836 < (float)(0))) ? ((float)(1) - (((num(E[1]) * y_1836) * y_1836) * (((num(E[1]) < (float)(0))) ? (mx((float)(0), (1.15f + y_1836)) * (float)(2)) : (float)(1)))) : (float)(1)));
y_1836 *= num(E[2]);
return js_arr(Vs({ js_add(idx(E[3], 0), (((x_1835 * num(E[4])) + (y_1836 * num(E[5]))) * num(E[6]))), N((num(idx(E[3], 1)) - ((((-x_1835) * num(E[5])) + (y_1836 * num(E[4]))) * num(E[6])))) }), 2);
return UNDEF;
}
static V w256(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b256(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* see, avatar-draw.js:25 */
static V b257(V *E, float x_1837, float y_1838, float z_1839) {
return js_arr(Vs({ N((((num(idx(E[0], 0)) * x_1837) + (num(idx(E[1], 0)) * y_1838)) + (num(idx(E[2], 0)) * z_1839))), N((((num(idx(E[0], 1)) * x_1837) + (num(idx(E[1], 1)) * y_1838)) + (num(idx(E[2], 1)) * z_1839))), N((((num(idx(E[0], 2)) * x_1837) + (num(idx(E[1], 2)) * y_1838)) + (num(idx(E[2], 2)) * z_1839))) }), 3);
}
static V w257(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b257(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* pt, avatar-draw.js:25 */
static V b258(V *E, V x_1840, V y_1841, V z_1842) {
V q_1843 = js_call(E[0], 3, Vs({ x_1840, y_1841, z_1842 })); (void)q_1843;
V o_1844 = js_call(E[1], 2, Vs({ idx(q_1843, 0), idx(q_1843, 1) })); (void)o_1844;
(void)js_mcall(o_1844, W[239], M_push, 1, Vs({ idx(q_1843, 2) }));
return o_1844;
return UNDEF;
}
static V w258(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b258(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* headOf, avatar-draw.js:21 */
static V b254(V B_1813) {
V F_1814 = get(js_mcall(B_1813, W[820], M_none, 0, nullptr), W[482], &C[1047]); (void)F_1814;
float up_1815 = hyp(num(idx(get(F_1814, W[802], &C[1048]), 0)), num(idx(get(F_1814, W[802], &C[1049]), 1))); (void)up_1815;
int s_1816 = ((((num(idx(get(F_1814, W[804], &C[1050]), 2)) < (float)(0))) && ((up_1815 < 0.35f))) ? (-1) : 1); (void)s_1816;
float a_1817 = (((up_1815 > 0.35f)) ? atan2f(num(idx(get(F_1814, W[802], &C[1051]), 0)), num(idx(get(F_1814, W[802], &C[1052]), 1))) : atan2f(((-num(idx(get(F_1814, W[94], &C[1053]), 1))) * (float)(s_1816)), (num(idx(get(F_1814, W[94], &C[1054]), 0)) * (float)(s_1816)))); (void)a_1817;
float ca_1818 = cosf(a_1817); (void)ca_1818;
float sa_1819 = sinf(a_1817); (void)sa_1819;
V turn_1820 = js_fn(w255, Vs({ val(ca_1818), val(sa_1819) }), 2); (void)turn_1820;
V r_1821 = js_call(turn_1820, 1, Vs({ get(F_1814, W[94], &C[1055]) })); (void)r_1821;
V u_1822 = js_call(turn_1820, 1, Vs({ get(F_1814, W[802], &C[1056]) })); (void)u_1822;
V f_1823 = js_call(turn_1820, 1, Vs({ get(F_1814, W[804], &C[1057]) })); (void)f_1823;
V c_1824 = b243(get(F_1814, W[328], &C[1058])); (void)c_1824;
float K_1825 = (num(S_1665) * num(get(get(B_1813, W[787], &C[1059]), W[482], &C[1060]))); (void)K_1825;
V t_2926 = idx(TALL_1663, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_1813, W[786], &C[1061]), S(W[215]) }))); V W_1826 = idx(t_2926, 0); (void)W_1826; V T_1827 = idx(t_2926, 1); (void)T_1827; V J_1828 = idx(t_2926, 2); (void)J_1828;
V wide_1829 = js_call(mix_1649, 3, Vs({ N((float)(1)), W_1826, N(fabsf(num(idx(r_1821, 0)))) })); (void)wide_1829;
V tall_1830 = js_call(mix_1649, 3, Vs({ N((float)(1)), T_1827, N(mx((float)(0), num(idx(u_1822, 1)))) })); (void)tall_1830;
V put_1831 = js_fn(w256, Vs({ wide_1829, J_1828, tall_1830, c_1824, val(ca_1818), val(sa_1819), val(K_1825) }), 7); (void)put_1831;
V see_1832 = js_fn(w257, Vs({ r_1821, u_1822, f_1823 }), 3); (void)see_1832;
V pt_1833 = js_fn(w258, Vs({ see_1832, put_1831 }), 2); (void)pt_1833;
return js_objlit(KT[266], Vs({ N(a_1817), r_1821, u_1822, f_1823, c_1824, N(K_1825), put_1831, see_1832, pt_1833, wide_1829, get(B_1813, W[787], &C[1062]), B((num(idx(f_1823, 2)) < (-0.12f))) }), 12);
return UNDEF;
}
static V w254(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b254((n > 0 ? A[0] : UNDEF))); }
/* on, avatar-draw.js:29 */
static V b259(V H_1845, V x_1846, V y_1847, float size_1848, V fn_1849, V z_1850) {
V w_1851 = ((eq(z_1850, UNDEF)) ? N(sqrtf((((float)(1) - ((0.36f * num(x_1846)) * num(x_1846))) - ((0.36f * num(y_1847)) * num(y_1847))))) : z_1850); (void)w_1851;
V n_1852 = idx(js_mcall(H_1845, W[855], M_none, 3, Vs({ N((num(x_1846) * 0.85f)), N((num(y_1847) * 0.5f)), N(0.75f) })), 2); (void)n_1852;
if (((num(n_1852) < 0.1f))) { return UNDEF; }
V c_1853 = js_mcall(H_1845, W[856], M_none, 3, Vs({ x_1846, y_1847, w_1851 })); (void)c_1853;
V sx_1854 = js_call(cl_1650, 3, Vs({ N((num(idx(get(H_1845, W[94], &C[1063]), 0)) - ((0.45f * num(x_1846)) * num(idx(get(H_1845, W[804], &C[1064]), 0))))), N(0.12f), N(1.05f) })); (void)sx_1854;
V sy_1855 = js_call(cl_1650, 3, Vs({ idx(get(H_1845, W[802], &C[1065]), 1), N(0.25f), N((float)(1)) })); (void)sy_1855;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(c_1853, 0), idx(c_1853, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ get(H_1845, W[852], &C[1066]) }));
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ N(((num(sx_1854) * size_1848) * num(get(H_1845, W[853], &C[1067])))), N(((num(sy_1855) * size_1848) * num(get(H_1845, W[853], &C[1068])))) }));
(void)js_call(fn_1849, 0, nullptr);
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w259(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b259((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-draw.js:36 */
static V b261(V *E, V q_1880) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ N((num(idx(q_1880, 0)) * 1.01f)), N((num(idx(q_1880, 1)) * 1.01f)) }));
}
static V w261(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b261(E, (n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:38 */
static V b262(V q_1882) {
float l_1883 = ({ auto t_2927 = hyp(num(idx(q_1882, 0)), num(idx(q_1882, 1))); tru(t_2927) ? t_2927 : (float)(1); }); (void)l_1883;
return js_arr(Vs({ N((num(idx(q_1882, 0)) / l_1883)), N((num(idx(q_1882, 1)) / l_1883)) }), 2);
return UNDEF;
}
static V w262(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b262((n > 0 ? A[0] : UNDEF))); }
/* norm, avatar-draw.js:39 */
static float b263(V *E, float a_1884) {
a_1884 -= num(E[0]);
while (((a_1884 > PI_1651))) { a_1884 -= TAU_1652; }
while (((a_1884 <= (-PI_1651)))) { a_1884 += TAU_1652; }
return a_1884;
return 0;
}
static V w263(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b263(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:39 */
static V b264(V *E, V q_1885) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ N((num(idx(q_1885, 0)) * 1.01f)), N((num(idx(q_1885, 1)) * 1.01f)) }));
}
static V w264(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b264(E, (n > 0 ? A[0] : UNDEF))); }
/* cap, avatar-draw.js:34 */
static V b260(V H_1856, V height_1857, float fat_1858, V c_1859, V under_1860) {
int N_1861 = 48; (void)N_1861;
V p_1862 = js_arr(nullptr, 0); (void)p_1862;
int hid_1863 = 0; (void)hid_1863;
{ int i_1875 = 0; (void)i_1875; for (; ((i_1875 < N_1861)); i_1875++) { float a_1876 = (((float)(i_1875) / (float)(N_1861)) * TAU_1652); (void)a_1876;
V y_1877 = js_call(height_1857, 1, Vs({ N((((a_1876 > PI_1651)) ? (a_1876 - TAU_1652) : a_1876)) })); (void)y_1877;
float k_1878 = sqrtf(mx((float)(0), ((float)(1) - (num(y_1877) * num(y_1877))))); (void)k_1878;
V q_1879 = js_mcall(H_1856, W[855], M_none, 3, Vs({ N((sinf(a_1876) * k_1878)), y_1877, N((cosf(a_1876) * k_1878)) })); (void)q_1879;
if (((fabsf(num(y_1877)) > 0.985f))) { setidx(q_1879, 2, val((-1))); }
(void)js_mcall(p_1862, W[239], M_push, 1, Vs({ q_1879 }));
if (((fabsf(num(idx(q_1879, 2))) < 1e-9f))) { setidx(q_1879, 2, val(0)); }
if (((num(idx(q_1879, 2)) < (float)(0)))) { (void)hid_1863++; } } }
if ((((float)(hid_1863) == (float)(N_1861)))) { return UNDEF; }
if (!tru(hid_1863)) { return b245(js_mcall(p_1862, W[268], M_map, 1, Vs({ js_fn(w261, Vs({ H_1856 }), 1) })), c_1859, UNDEF); }
int i0_1864 = 0; (void)i0_1864;
while (!(((num(idx(idx(p_1862, (((i0_1864 + N_1861) - 1) % N_1861)), 2)) < (float)(0))) && ((num(idx(idx(p_1862, i0_1864), 2)) >= (float)(0))))) { (void)i0_1864++; }
V seen_1865 = js_arr(nullptr, 0); (void)seen_1865;
{ int i_1881 = 0; (void)i_1881; for (; (((i_1881 < N_1861)) && ((num(idx(idx(p_1862, ((i0_1864 + i_1881) % N_1861)), 2)) >= (float)(0)))); i_1881++) { (void)js_mcall(seen_1865, W[239], M_push, 1, Vs({ idx(p_1862, ((i0_1864 + i_1881) % N_1861)) })); } }
V rim_1866 = js_fn(w262, nullptr, 0); (void)rim_1866;
V A_1867 = js_call(rim_1866, 1, Vs({ idx(seen_1865, 0) })); (void)A_1867;
V Z_1868 = js_call(rim_1866, 1, Vs({ idx(seen_1865, (js_len(seen_1865) - (float)(1))) })); (void)Z_1868;
float way_1869 = (tru(under_1860) ? ((-PI_1651) / (float)(2)) : (PI_1651 / (float)(2))); (void)way_1869;
V a0_1870 = val(atan2f(num(idx(Z_1868, 1)), num(idx(Z_1868, 0)))); (void)a0_1870;
V a1_1871 = val(atan2f(num(idx(A_1867, 1)), num(idx(A_1867, 0)))); (void)a1_1871;
V norm_1872 = js_fn(w263, Vs({ val(way_1869) }), 1); (void)norm_1872;
a0_1870 = js_call(norm_1872, 1, Vs({ a0_1870 }));
a1_1871 = js_call(norm_1872, 1, Vs({ a1_1871 }));
V o_1873 = js_mcall(seen_1865, W[268], M_map, 1, Vs({ js_fn(w264, Vs({ H_1856 }), 1) })); (void)o_1873;
int n_1874 = 26; (void)n_1874;
{ int i_1886 = 0; (void)i_1886; for (; ((i_1886 <= n_1874)); i_1886++) { float t_1887 = ((float)(i_1886) / (float)(n_1874)); (void)t_1887;
V a_1888 = js_add(js_call(mix_1649, 3, Vs({ a0_1870, a1_1871, N(t_1887) })), way_1869); (void)a_1888;
float k_1889 = (1.01f + ((fat_1858 - (float)(1)) * mn(mn((float)(1), ((float)(5) * t_1887)), ((float)(5) * ((float)(1) - t_1887))))); (void)k_1889;
(void)js_mcall(o_1873, W[239], M_push, 1, Vs({ js_mcall(H_1856, W[854], M_none, 2, Vs({ N((cosf(num(a_1888)) * k_1889)), N((sinf(num(a_1888)) * k_1889)) })) })); } }
(void)b245(o_1873, c_1859, UNDEF);
return UNDEF;
}
static V w260(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b260((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b266(V *E, V p_2928) {
V y_1896 = idx(p_2928, 0); (void)y_1896; V r_1897 = idx(p_2928, 1); (void)r_1897; return js_objlit(KT[267], Vs({ N((float)(0)), N((num(idx(get(E[0], W[802], &C[1069]), 1)) * num(y_1896))), r_1897, N((num(r_1897) * fabsf(num(idx(get(E[0], W[802], &C[1070]), 2))))) }), 4);
}
static V w266(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b266(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b267(V __1898, V i_1899) {
return i_1899;
}
static V w267(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b267((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* el, avatar-draw.js:45 */
static V b268(V *E, V e_1900) {
V o_1901 = js_arr(nullptr, 0); (void)o_1901;
{ int i_1902 = 0; (void)i_1902; for (; ((i_1902 < 24)); i_1902++) { float a_1903 = (((float)(i_1902) / (float)(24)) * TAU_1652); (void)a_1903;
(void)js_mcall(o_1901, W[239], M_push, 1, Vs({ js_mcall(E[0], W[854], M_none, 2, Vs({ js_add(get(e_1900, W[296], &C[1072]), (cosf(a_1903) * num(get(e_1900, W[852], &C[1073])))), N((mx((-0.4f), num(get(e_1900, W[81], &C[1074]))) + (sinf(a_1903) * num(get(e_1900, W[661], &C[1075]))))) })) })); } }
return o_1901;
return UNDEF;
}
static V w268(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b268(E, (n > 0 ? A[0] : UNDEF))); }
/* rings, avatar-draw.js:43 */
static V b265(V H_1890, V list_1891, V c_1892) {
V E_1893 = js_mcall(list_1891, W[268], M_map, 1, Vs({ js_fn(w266, Vs({ H_1890 }), 1) })); (void)E_1893;
V order_1894 = js_mcall(E_1893, W[268], M_map, 1, Vs({ js_fn(w267, nullptr, 0) })); (void)order_1894;
if (((num(idx(get(H_1890, W[802], &C[1071]), 2)) < (float)(0)))) { (void)js_mcall(order_1894, W[270], M_reverse, 0, nullptr); }
V el_1895 = js_fn(w268, Vs({ H_1890 }), 1); (void)el_1895;
{ int j_1904 = 0; (void)j_1904; for (; (((float)(j_1904) < js_len(order_1894))); j_1904++) { V e_1905 = idx(E_1893, idx(order_1894, j_1904)); (void)e_1905;
(void)b245(js_call(el_1895, 1, Vs({ e_1905 })), c_1892, N((float)(1)));
if (tru(j_1904)) { V d_1906 = idx(E_1893, idx(order_1894, (j_1904 - 1))); (void)d_1906;
(void)b245(js_arr(Vs({ js_mcall(H_1890, W[854], M_none, 2, Vs({ N((-num(get(d_1906, W[852], &C[1076])))), get(d_1906, W[81], &C[1077]) })), js_mcall(H_1890, W[854], M_none, 2, Vs({ get(d_1906, W[852], &C[1078]), get(d_1906, W[81], &C[1079]) })), js_mcall(H_1890, W[854], M_none, 2, Vs({ get(e_1905, W[852], &C[1080]), get(e_1905, W[81], &C[1081]) })), js_mcall(H_1890, W[854], M_none, 2, Vs({ N((-num(get(e_1905, W[852], &C[1082])))), get(e_1905, W[81], &C[1083]) })) }), 4), c_1892, N((float)(1))); } } }
return UNDEF;
}
static V w265(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b265((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* long, avatar-draw.js:65 */
static V b278(float v_1936) {
return (((v_1936 < 0.5f)) ? js_call(mix_1649, 3, Vs({ N(0.45f), N((float)(1)), N((v_1936 * (float)(2))) })) : js_call(mix_1649, 3, Vs({ N((float)(1)), N((float)(2)), N(((v_1936 * (float)(2)) - (float)(1))) })));
}
static V w278(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b278((n > 0 ? num(A[0]) : NAN))); }
/* big, avatar-draw.js:65 */
static V b279(float v_1937) {
return (((v_1937 < 0.5f)) ? js_call(mix_1649, 3, Vs({ N(0.6f), N((float)(1)), N((v_1937 * (float)(2))) })) : js_call(mix_1649, 3, Vs({ N((float)(1)), N(1.6f), N(((v_1937 * (float)(2)) - (float)(1))) })));
}
static V w279(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b279((n > 0 ? num(A[0]) : NAN))); }
/* lock, avatar-draw.js:69 */
static V b281(V *E, V at_1951, V n_1952, float step_1953, float w_1954, V more_1955) {
return js_mcall(E[0], W[239], M_push, 1, Vs({ ({ V t_2929 = js_objlit(nullptr, nullptr, 0); js_put(t_2929, W[271], S(W[482])); js_put(t_2929, W[92], at_1951); js_put(t_2929, W[314], n_1952); js_put(t_2929, W[163], N((step_1953 * num(E[1])))); js_put(t_2929, W[806], N(2.4f)); js_put(t_2929, W[87], N((w_1954 * num(E[1])))); js_put(t_2929, W[171], S(W[161])); js_assign(t_2929, more_1955); t_2929; }) }));
}
static V w281(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b281(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* around, avatar-draw.js:70 */
static V b282(V a_1956, V y_1957, float r_1958) {
if (y_1957.t == T_UNDEF) y_1957 = N(0.05f); return js_arr(Vs({ N((sinf(num(a_1956)) * r_1958)), y_1957, N((cosf(num(a_1956)) * r_1958)) }), 3);
}
static V w282(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b282((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : 1.02f))); }
/* hangs, avatar-draw.js:68 */
static V b280(V av_1938, V D_1939) {
V strings_1940 = js_arr(nullptr, 0); (void)strings_1940;
V h_1941 = idx(HAIR_1686, js_mcall(P_1640, W[23], M_none, 2, Vs({ av_1938, S(W[161]) }))); (void)h_1941;
V L_1942 = b278(num(get(get(av_1938, W[161], &C[1084]), W[27], &C[1085]))); (void)L_1942;
V W_1943 = b279(num(get(get(av_1938, W[161], &C[1086]), W[24], &C[1087]))); (void)W_1943;
V T_1944 = get(D_1939, W[482], &C[1088]); (void)T_1944;
V lock_1945 = js_fn(w281, Vs({ strings_1940, T_1944 }), 2); (void)lock_1945;
V around_1946 = js_fn(w282, nullptr, 0); (void)around_1946;
if ((eq(get(h_1941, W[858], &C[1089]), S(W[859])))) { { int i_1959 = 0; (void)i_1959; for (; ((i_1959 < 9)); i_1959++) { V a_1960 = js_call(mix_1649, 3, Vs({ N(1.25f), N((TAU_1652 - 1.25f)), N(((float)(i_1959) / (float)(8))) })); (void)a_1960;
(void)js_call(lock_1945, 5, Vs({ js_call(around_1946, 2, Vs({ a_1960, N(0.12f) })), N((float)(2)), N((0.46f * num(L_1942))), N((0.52f * num(W_1943))), js_objlit(KT[268], Vs({ N(0.1f), js_arr(Vs({ N((sinf(num(a_1960)) * 0.25f)), N((float)((-1))), N((cosf(num(a_1960)) * 0.25f)) }), 3), S(W[860]) }), 3) })); } } }
if ((eq(get(h_1941, W[858], &C[1090]), S(W[861])))) { { int i_1961 = 0; (void)i_1961; for (; ((i_1961 < 9)); i_1961++) { V a_1962 = js_call(mix_1649, 3, Vs({ N(1.3f), N((TAU_1652 - 1.3f)), N(((float)(i_1961) / (float)(8))) })); (void)a_1962;
(void)js_call(lock_1945, 5, Vs({ js_call(around_1946, 2, Vs({ a_1962, N(0.15f) })), N((float)(3)), N((0.32f * num(L_1942))), N((0.46f * num(W_1943))), js_objlit(KT[269], Vs({ S(W[108]) }), 1) })); } } }
if ((eq(get(h_1941, W[858], &C[1091]), S(W[862])))) { { int i_1963 = 0; (void)i_1963; for (; ((i_1963 < 6)); i_1963++) { V a_1964 = js_call(mix_1649, 3, Vs({ N(2.1f), N((TAU_1652 - 2.1f)), N(((float)(i_1963) / (float)(5))) })); (void)a_1964;
(void)js_call(lock_1945, 5, Vs({ js_call(around_1946, 2, Vs({ a_1964, N((-0.15f)) })), N((float)(3)), N((0.36f * num(L_1942))), N((0.46f * num(W_1943))), js_objlit(KT[269], Vs({ S(W[860]) }), 1) })); } } }
if ((eq(get(h_1941, W[858], &C[1092]), S(W[67])))) { (void)js_call(lock_1945, 5, Vs({ js_arr(Vs({ N(0.88f), N((-0.05f)), N(0.1f) }), 3), N((float)(5)), N((0.4f * num(L_1942))), N((0.46f * num(W_1943))), js_objlit(KT[270], Vs({ S(W[863]), js_arr(Vs({ N((float)(1)), N(0.1f), N(0.1f) }), 3), N((float)(1)) }), 3) })); }
if (((eq(get(h_1941, W[858], &C[1093]), S(W[38]))) || (eq(get(h_1941, W[858], &C[1094]), S(W[864]))))) { bool wave_1965 = eq(get(h_1941, W[858], &C[1095]), S(W[864])); (void)wave_1965;
{ int i_1966 = 0; (void)i_1966; for (; ((i_1966 < 7)); i_1966++) { V a_1967 = js_call(mix_1649, 3, Vs({ N(1.75f), N((TAU_1652 - 1.75f)), N(((float)(i_1966) / (float)(6))) })); (void)a_1967;
(void)js_call(lock_1945, 5, Vs({ js_call(around_1946, 2, Vs({ a_1967, N(0.1f) })), N((float)(5)), N((0.5f * num(L_1942))), N((0.56f * num(W_1943))), js_objlit(KT[269], Vs({ ((wave_1965) ? S(W[108]) : S(W[860])) }), 1) })); } }
{ V l_2930 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2930.t != T_OBJ || l_2930.o->kind != K_ARR) js_bad("for of"); else for (int i_2931 = 0; i_2931 < l_2930.o->n; i_2931++) { V m_1968 = l_2930.o->v[i_2931]; (void)m_1968; { (void)js_call(lock_1945, 5, Vs({ js_call(around_1946, 3, Vs({ N((num(m_1968) * 1.36f)), N(0.2f), N(0.98f) })), N((float)(4)), N((0.5f * num(L_1942))), N((0.36f * num(W_1943))), js_objlit(KT[271], Vs({ ((wave_1965) ? S(W[108]) : S(W[860])), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1941, W[858], &C[1096]), S(W[863])))) { (void)js_call(lock_1945, 5, Vs({ js_arr(Vs({ N((float)(0)), N(0.62f), N((-0.86f)) }), 3), N((float)(6)), N((0.38f * num(L_1942))), N((0.52f * num(W_1943))), js_objlit(KT[272], Vs({ S(W[863]), js_arr(Vs({ N((float)(0)), N(0.45f), N((float)((-1))) }), 3) }), 2) })); }
if ((eq(get(h_1941, W[858], &C[1097]), S(W[865])))) { { V l_2933 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2933.t != T_OBJ || l_2933.o->kind != K_ARR) js_bad("for of"); else for (int i_2934 = 0; i_2934 < l_2933.o->n; i_2934++) { V m_1969 = l_2933.o->v[i_2934]; (void)m_1969; { (void)js_call(lock_1945, 5, Vs({ js_arr(Vs({ N((num(m_1969) * 0.93f)), N(0.3f), N((-0.3f)) }), 3), N((float)(4)), N((0.38f * num(L_1942))), N((0.46f * num(W_1943))), js_objlit(KT[272], Vs({ S(W[863]), js_arr(Vs({ m_1969, N(0.15f), N((-0.3f)) }), 3) }), 2) })); } } } }
if ((eq(get(h_1941, W[858], &C[1098]), S(W[866])))) { { V l_2936 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2936.t != T_OBJ || l_2936.o->kind != K_ARR) js_bad("for of"); else for (int i_2937 = 0; i_2937 < l_2936.o->n; i_2937++) { V m_1970 = l_2936.o->v[i_2937]; (void)m_1970; { (void)js_call(lock_1945, 5, Vs({ js_arr(Vs({ N((num(m_1970) * 0.9f)), N((-0.2f)), N((-0.3f)) }), 3), N((float)(5)), N((0.4f * num(L_1942))), N((0.34f * num(W_1943))), js_objlit(KT[271], Vs({ S(W[866]), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1941, W[858], &C[1099]), S(W[867])))) { { int i_1971 = 0; (void)i_1971; for (; ((i_1971 < 13)); i_1971++) { V a_1972 = js_call(mix_1649, 3, Vs({ N(1.62f), N((TAU_1652 - 1.62f)), N(((float)(i_1971) / (float)(12))) })); (void)a_1972;
(void)js_call(lock_1945, 5, Vs({ js_call(around_1946, 2, Vs({ a_1972, N((0.02f - (0.25f * (float)((i_1971 % 2))))) })), N((float)(4)), N((0.42f * num(L_1942))), N((0.2f * num(W_1943))), js_objlit(KT[269], Vs({ S(W[867]) }), 1) })); } }
{ V l_2939 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2939.t != T_OBJ || l_2939.o->kind != K_ARR) js_bad("for of"); else for (int i_2940 = 0; i_2940 < l_2939.o->n; i_2940++) { V m_1973 = l_2939.o->v[i_2940]; (void)m_1973; { { V l_2942 = js_arr(Vs({ js_arr(Vs({ N(1.1f), N(0.34f) }), 2), js_arr(Vs({ N(1.36f), N(0.4f) }), 2) }), 2); if (l_2942.t != T_OBJ || l_2942.o->kind != K_ARR) js_bad("for of"); else for (int i_2943 = 0; i_2943 < l_2942.o->n; i_2943++) { V t_2944 = l_2942.o->v[i_2943]; V a_1974 = idx(t_2944, 0); (void)a_1974; V l_1975 = idx(t_2944, 1); (void)l_1975; { (void)js_call(lock_1945, 5, Vs({ js_call(around_1946, 3, Vs({ N((num(m_1973) * num(a_1974))), N(0.3f), N((float)(1)) })), N((float)(4)), N((num(l_1975) * num(L_1942))), N((0.19f * num(W_1943))), js_objlit(KT[271], Vs({ S(W[867]), N((float)(1)) }), 2) })); } } } } } } }
if ((eq(js_mcall(P_1640, W[23], M_none, 2, Vs({ av_1938, S(W[186]) })), S(W[595])))) { { V l_2945 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2945.t != T_OBJ || l_2945.o->kind != K_ARR) js_bad("for of"); else for (int i_2946 = 0; i_2946 < l_2945.o->n; i_2946++) { V m_1976 = l_2945.o->v[i_2946]; (void)m_1976; { (void)js_mcall(strings_1940, W[239], M_push, 1, Vs({ js_objlit(KT[273], Vs({ S(W[578]), js_arr(Vs({ N((0.3f + (num(m_1976) * 0.1f))), N((-0.05f)), N((0.5f * num(get(D_1939, W[782], &C[1100])))) }), 3), N((float)(4)), N((0.36f * num(b279(num(get(get(av_1938, W[186], &C[1101]), W[24], &C[1102])))))), N(2.2f), N((0.36f * num(b279(num(get(get(av_1938, W[186], &C[1103]), W[24], &C[1104])))))), S(W[186]), S(W[868]), N((float)(1)) }), 9) })); } } } }
if ((eq(js_mcall(P_1640, W[23], M_none, 2, Vs({ av_1938, S(W[186]) })), S(W[599])))) { { int i_1977 = 0; (void)i_1977; for (; ((i_1977 < 6)); i_1977++) { V x_1978 = js_call(mix_1649, 3, Vs({ N((float)((-1))), N((float)(1)), N(((float)(i_1977) / (float)(5))) })); (void)x_1978;
(void)js_mcall(strings_1940, W[239], M_push, 1, Vs({ js_objlit(KT[274], Vs({ S(W[578]), js_arr(Vs({ N(((num(x_1978) * num(get(D_1939, W[779], &C[1105]))) * 0.95f)), N((-0.02f)), N(((-0.42f) * num(get(D_1939, W[782], &C[1106])))) }), 3), N((float)(6)), N(((0.16f * num(js_add(get(D_1939, W[777], &C[1107]), get(D_1939, W[776], &C[1108])))) * num(js_call(mix_1649, 3, Vs({ N(0.7f), N(1.15f), get(get(av_1938, W[186], &C[1109]), W[24], &C[1110]) }))))), N(3.2f), N(0.2f), S(W[186]), S(W[869]), N(0.05f), js_arr(Vs({ N((num(x_1978) * 0.5f)), N((float)((-1))), N((-0.35f)) }), 3) }), 10) })); } } }
if ((eq(js_mcall(P_1640, W[23], M_none, 2, Vs({ av_1938, S(W[361]) })), S(W[634])))) { (void)js_mcall(strings_1940, W[239], M_push, 1, Vs({ js_objlit(KT[275], Vs({ S(W[218]), js_arr(Vs({ N((float)(0)), N(0.1f), N(0.1f) }), 3), N((float)(6)), N(0.62f), N((float)(5)), N(0.9f), N(0.05f), S(W[361]), S(W[870]) }), 9) })); }
if ((eq(js_mcall(P_1640, W[23], M_none, 2, Vs({ av_1938, S(W[346]) })), S(W[550])))) { { V l_2948 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2948.t != T_OBJ || l_2948.o->kind != K_ARR) js_bad("for of"); else for (int i_2949 = 0; i_2949 < l_2948.o->n; i_2949++) { V m_1979 = l_2948.o->v[i_2949]; (void)m_1979; { (void)js_mcall(strings_1940, W[239], M_push, 1, Vs({ js_objlit(KT[273], Vs({ S(W[482]), js_arr(Vs({ N((num(m_1979) * 1.02f)), N((-0.12f)), N(0.1f) }), 3), N((float)(5)), N(0.42f), N((float)(2)), N(0.07f), S(W[346]), S(W[870]), N((float)(1)) }), 9) })); } } } }
V pants_1947 = js_mcall(P_1640, W[23], M_none, 2, Vs({ av_1938, S(W[354]) })); (void)pants_1947;
bool dress_1948 = eq(js_mcall(P_1640, W[23], M_none, 2, Vs({ av_1938, S(W[350]) })), S(W[406])); (void)dress_1948;
bool skirt_1949 = js_retest("kirt|Kilt|Tutu", pants_1947); (void)skirt_1949;
V hem_1950 = NUL_(); (void)hem_1950;
if (((dress_1948) || (skirt_1949))) { V s_1980 = ((dress_1948) ? get(av_1938, W[350], &C[1111]) : get(av_1938, W[354], &C[1112])); (void)s_1980;
V l_1981 = ((dress_1948) ? js_call(mix_1649, 3, Vs({ N(0.3f), N(0.62f), get(s_1980, W[24], &C[1113]) })) : ((eq(pants_1947, S(W[614]))) ? js_call(mix_1649, 3, Vs({ N(0.6f), N(0.95f), get(s_1980, W[27], &C[1114]) })) : ((eq(pants_1947, S(W[619]))) ? js_call(mix_1649, 3, Vs({ N(0.12f), N(0.3f), get(s_1980, W[27], &C[1115]) })) : ((eq(pants_1947, S(W[618]))) ? js_call(mix_1649, 3, Vs({ N(0.3f), N(0.6f), get(s_1980, W[27], &C[1116]) })) : js_call(mix_1649, 3, Vs({ N(0.22f), N(0.55f), get(s_1980, W[27], &C[1117]) })))))); (void)l_1981;
hem_1950 = js_objlit(KT[276], Vs({ N(((num(idx(get(D_1939, W[180], &C[1118]), 0)) * num(get(D_1939, W[782], &C[1119]))) * 0.9f)), N((((num(idx(get(D_1939, W[180], &C[1120]), 0)) * num(get(D_1939, W[782], &C[1121]))) * ((dress_1948) ? 1.5f : (((eq(pants_1947, S(W[619]))) ? 1.9f : ((eq(pants_1947, S(W[618]))) ? 1.05f : 1.2f)) + (0.8f * num(get(s_1980, W[24], &C[1122])))))) + 0.15f)), N(((dress_1948) ? 0.55f : 0.4f)), N((num(l_1981) * num(get(D_1939, W[776], &C[1123])))), ((dress_1948) ? S(W[350]) : S(W[354])) }), 5); }
return js_objlit(KT[259], Vs({ strings_1940, hem_1950 }), 2);
return UNDEF;
}
static V w280(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b280((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:89 */
static float b284(V *E, V j_1997) {
return (0.5f * (((((float)(2) * num(idx(E[0], j_1997))) + ((num(idx(E[1], j_1997)) - num(idx(E[2], j_1997))) * num(E[3]))) + ((((((float)(2) * num(idx(E[2], j_1997))) - ((float)(5) * num(idx(E[0], j_1997)))) + ((float)(4) * num(idx(E[1], j_1997)))) - num(idx(E[4], j_1997))) * num(E[5]))) + (num(js_add(((((float)(3) * num(idx(E[0], j_1997))) - num(idx(E[2], j_1997))) - ((float)(3) * num(idx(E[1], j_1997)))), idx(E[4], j_1997))) * num(E[6]))));
}
static V w284(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b284(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b236(V *E, V i_1736) {
return N(js_parseint(js_mcall(E[0], W[273], M_slice, 2, Vs({ i_1736, js_add(i_1736, (float)(2)) })), (float)(16)));
}
static V w236(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b236(E, (n > 0 ? A[0] : UNDEF))); }
/* rgb, avatar-draw.js:6 */
static V b235(V h_1735) {
return js_mcall(js_arr(Vs({ N((float)(1)), N((float)(3)), N((float)(5)) }), 3), W[268], M_map, 1, Vs({ js_fn(w236, Vs({ h_1735 }), 1) }));
}
static V w235(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b235((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b238(V *E, V v_1742, V i_1743) {
return js_mcall(js_mcall(N(rnd(num(js_call(mix_1649, 3, Vs({ v_1742, idx(E[0], i_1743), E[1] }))))), W[872], M_toString, 1, Vs({ N((float)(16)) })), W[873], M_padStart, 2, Vs({ N((float)(2)), S(W[874]) }));
}
static V w238(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b238(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* tint, avatar-draw.js:6 */
static V b237(V a_1737, V b_1738, V k_1739) {
return js_tint(val(a_1737), val(b_1738), val(k_1739));
}
static V w237(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b237((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* lum, avatar-draw.js:7 */
static float b239(V h_1744) {
return num(js_lum(val(h_1744)));
}
static V w239(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b239((n > 0 ? A[0] : UNDEF))); }
/* down, avatar-draw.js:7 */
static V b240(V h_1748, V k_1749) {
if (k_1749.t == T_UNDEF) k_1749 = N(0.14f); return b237(h_1748, (((b239(h_1748) < 0.16f)) ? S(W[875]) : S(W[876])), k_1749);
}
static V w240(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b240((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* strand, avatar-draw.js:88 */
static V b283(V s_1982, V c_1983) {
V p_1984 = js_mcall(get(s_1982, W[675], &C[1124]), W[268], M_map, 1, Vs({ at_1668 })); (void)p_1984;
float n_1985 = js_len(p_1984); (void)n_1985;
float w_1986 = (num(get(s_1982, W[87], &C[1125])) * num(S_1665)); (void)w_1986;
if (((n_1985 < (float)(2)))) { return UNDEF; }
V q_1987 = js_arr(nullptr, 0); (void)q_1987;
{ int i_1988 = 0; (void)i_1988; for (; (((float)(i_1988) < (n_1985 - (float)(1)))); i_1988++) { V a_1989 = idx(p_1984, mx((float)(0), (float)((i_1988 - 1)))); (void)a_1989;
V b_1990 = idx(p_1984, i_1988); (void)b_1990;
V d_1991 = idx(p_1984, (i_1988 + 1)); (void)d_1991;
V e_1992 = idx(p_1984, mn((n_1985 - (float)(1)), (float)((i_1988 + 2)))); (void)e_1992;
{ int k_1993 = 0; (void)k_1993; for (; ((k_1993 < 4)); k_1993++) { float t_1994 = ((float)(k_1993) / (float)(4)); (void)t_1994;
float u_1995 = (t_1994 * t_1994); (void)u_1995;
float v_1996 = (u_1995 * t_1994); (void)v_1996;
(void)js_mcall(q_1987, W[239], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[268], M_map, 1, Vs({ js_fn(w284, Vs({ b_1990, d_1991, a_1989, val(t_1994), e_1992, val(u_1995), val(v_1996) }), 7) })) })); } } } }
(void)js_mcall(q_1987, W[239], M_push, 1, Vs({ idx(p_1984, (n_1985 - (float)(1))) }));
if ((eq(get(s_1982, W[105], &C[1126]), S(W[108])))) { { int i_1998 = 1; (void)i_1998; for (; (((float)(i_1998) < js_len(q_1987))); i_1998++) { V d_1999 = js_arr(Vs({ N((num(idx(idx(q_1987, i_1998), 0)) - num(idx(idx(q_1987, (i_1998 - 1)), 0)))), N((num(idx(idx(q_1987, i_1998), 1)) - num(idx(idx(q_1987, (i_1998 - 1)), 1)))) }), 2); (void)d_1999;
float l_2000 = ({ auto t_2951 = ({ V t_2952 = ({ V t_2953 = js_arr(nullptr, 0); js_push_all(t_2953, d_1999); t_2953; }); js_hypot(t_2952.o->n, t_2952.o->v); }); tru(t_2951) ? t_2951 : (float)(1); }); (void)l_2000;
float k_2001 = ((sinf(((float)(i_1998) * 1.05f)) * w_1986) * 0.3f); (void)k_2001;
setidx(q_1987, i_1998, js_arr(Vs({ N((num(idx(idx(q_1987, i_1998), 0)) - ((num(idx(d_1999, 1)) / l_2000) * k_2001))), js_add(idx(idx(q_1987, i_1998), 1), ((num(idx(d_1999, 0)) / l_2000) * k_2001)) }), 2)); } } }
if ((eq(get(s_1982, W[105], &C[1127]), S(W[863])))) { { int i_2002 = 1; (void)i_2002; for (; (((float)(i_2002) < js_len(q_1987))); i_2002++) { (void)b244(js_arr(Vs({ idx(q_1987, (i_2002 - 1)), idx(q_1987, i_2002) }), 2), N(((w_1986 * (0.55f + (0.9f * sinf((PI_1651 * mn((float)(1), ((((float)(i_2002) / js_len(q_1987)) * 0.78f) + 0.12f))))))) * ((((float)(i_2002) > (js_len(q_1987) - (float)(5)))) ? 0.72f : (float)(1)))), c_1983, UNDEF); } }
return UNDEF; }
if ((eq(get(s_1982, W[105], &C[1128]), S(W[866])))) { { int i_2003 = 0; (void)i_2003; for (; (((float)(i_2003) < js_len(q_1987))); ({ auto t_2954 = (i_2003 + 2); i_2003 = t_2954; t_2954; })) { (void)b246(idx(idx(q_1987, i_2003), 0), idx(idx(q_1987, i_2003), 1), N((w_1986 * 0.56f)), (tru((i_2003 % 4)) ? c_1983 : b240(c_1983, N(0.12f)))); } }
(void)b246(idx(idx(p_1984, (n_1985 - (float)(1))), 0), idx(idx(p_1984, (n_1985 - (float)(1))), 1), N((w_1986 * 0.36f)), b240(c_1983, N(0.3f)));
return UNDEF; }
(void)b244(q_1987, N(w_1986), c_1983, UNDEF);
return UNDEF;
}
static V w283(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b283((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b286(V *E, V j_2017) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_2017))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_2017)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_2017))));
}
static V w286(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b286(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b287(V *E, V j_2021) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_2021))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_2021)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_2021))));
}
static V w287(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b287(E, (n > 0 ? A[0] : UNDEF))); }
/* tufts, avatar-draw.js:96 */
static V b285(V tips_2004, V base_2005, float bend_2006) {
V o_2007 = js_arr(nullptr, 0); (void)o_2007;
{ int i_2008 = 0; (void)i_2008; for (; (((float)(i_2008) < js_len(tips_2004))); i_2008++) { V t_2009 = idx(tips_2004, i_2008); (void)t_2009;
V a_2010 = idx(base_2005, i_2008); (void)a_2010;
V b_2011 = idx(base_2005, (i_2008 + 1)); (void)b_2011;
V m_2012 = js_arr(Vs({ N(((num(js_add(idx(a_2010, 0), idx(t_2009, 0))) / (float)(2)) + ((bend_2006 * (num(idx(t_2009, 1)) - num(idx(a_2010, 1)))) * 0.25f))), N(((num(js_add(idx(a_2010, 1), idx(t_2009, 1))) / (float)(2)) - ((bend_2006 * (num(idx(t_2009, 0)) - num(idx(a_2010, 0)))) * 0.25f))) }), 2); (void)m_2012;
V n_2013 = js_arr(Vs({ N(((num(js_add(idx(b_2011, 0), idx(t_2009, 0))) / (float)(2)) + ((bend_2006 * (num(idx(t_2009, 1)) - num(idx(b_2011, 1)))) * 0.3f))), N(((num(js_add(idx(b_2011, 1), idx(t_2009, 1))) / (float)(2)) - ((bend_2006 * (num(idx(t_2009, 0)) - num(idx(b_2011, 0)))) * 0.3f))) }), 2); (void)n_2013;
{ int k_2014 = 0; (void)k_2014; for (; ((k_2014 <= 6)); k_2014++) { float s_2015 = ((float)(k_2014) / (float)(6)); (void)s_2015;
float u_2016 = ((float)(1) - s_2015); (void)u_2016;
(void)js_mcall(o_2007, W[239], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[268], M_map, 1, Vs({ js_fn(w286, Vs({ val(u_2016), a_2010, val(s_2015), m_2012, t_2009 }), 5) })) })); } }
{ int k_2018 = 1; (void)k_2018; for (; ((k_2018 <= 6)); k_2018++) { float s_2019 = ((float)(k_2018) / (float)(6)); (void)s_2019;
float u_2020 = ((float)(1) - s_2019); (void)u_2020;
(void)js_mcall(o_2007, W[239], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[268], M_map, 1, Vs({ js_fn(w287, Vs({ val(u_2020), t_2009, val(s_2019), n_2013, b_2011 }), 5) })) })); } } } }
return o_2007;
return UNDEF;
}
static V w285(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b285((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN))); }
/* F, avatar-draw.js:100 */
static V b289(V *E, V v_2034) {
return ((tru(E[0])) ? N(mn(num(v_2034), 0.5f)) : v_2034);
}
static V w289(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b289(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b290(V *E, V t_2089) {
return js_arr(Vs({ N((num(idx(t_2089, 0)) * ((float)(1) + (0.08f * (num(E[0]) - (float)(1)))))), N((num(idx(t_2089, 1)) * ((float)(1) + (0.25f * (num(E[0]) - (float)(1)))))) }), 2);
}
static V w290(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b290(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b291(V *E, V t_2090) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ N(((num(idx(t_2090, 0)) * num(E[1])) / 1.1f)), idx(t_2090, 1) }));
}
static V w291(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b291(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b292(V *E, V t_2093, V i_2094) {
V b_2095 = js_arr(Vs({ N((num(js_add(idx(idx(BASE_1693, i_2094), 0), idx(idx(BASE_1693, js_add(i_2094, (float)(1))), 0))) / (float)(2))), N((num(js_add(idx(idx(BASE_1693, i_2094), 1), idx(idx(BASE_1693, js_add(i_2094, (float)(1))), 1))) / (float)(2))) }), 2); (void)b_2095;
return js_arr(Vs({ js_add(idx(b_2095, 0), ((num(idx(t_2093, 0)) - num(idx(b_2095, 0))) * num(E[0]))), js_add(idx(b_2095, 1), ((num(idx(t_2093, 1)) - num(idx(b_2095, 1))) * num(E[0]))) }), 2);
return UNDEF;
}
static V w292(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b292(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b293(V *E, V t_2096) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ N((((num(idx(t_2096, 0)) * (float)(num(E[1]))) * num(E[2])) / 1.02f)), N(((num(idx(t_2096, 1)) * num(E[2])) / 1.02f)) }));
}
static V w293(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b293(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b294(V *E, V t_2097, V i_2098) {
return js_arr(Vs({ idx(t_2097, 0), js_call(mix_1649, 3, Vs({ idx(idx(FRONT_1695, i_2098), 1), idx(t_2097, 1), js_call(cl_1650, 3, Vs({ N((0.4f + (0.6f * num(E[0])))), N((float)(0)), N(1.5f) })) })) }), 2);
}
static V w294(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b294(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b295(V *E, V t_2099) {
V q_2100 = js_mcall(E[0], W[855], M_none, 3, Vs({ idx(t_2099, 0), idx(t_2099, 1), N(sqrtf(mx((float)(0), (((float)(1) - (num(idx(t_2099, 0)) * num(idx(t_2099, 0)))) - (num(idx(t_2099, 1)) * num(idx(t_2099, 1))))))) })); (void)q_2100;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2100, 0), idx(q_2100, 1) }));
return UNDEF;
}
static V w295(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b295(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:115 */
static V b296(V *E, V t_2103) {
V q_2104 = js_mcall(E[0], W[855], M_none, 3, Vs({ idx(t_2103, 0), idx(t_2103, 1), idx(t_2103, 2) })); (void)q_2104;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2104, 0), idx(q_2104, 1) }));
return UNDEF;
}
static V w296(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b296(E, (n > 0 ? A[0] : UNDEF))); }
/* mid2, avatar-draw.js:48 */
static V b270(V a_1920, V b_1921) {
return js_arr(Vs({ N((num(js_add(idx(a_1920, 0), idx(b_1921, 0))) / (float)(2))), N((num(js_add(idx(a_1920, 1), idx(b_1921, 1))) / (float)(2))) }), 2);
}
static V w270(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b270((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* smooth, avatar-draw.js:48 */
static V b269(V p_1907, float n_1908) {
V o_1909 = js_arr(nullptr, 0); (void)o_1909;
float N_1910 = js_len(p_1907); (void)N_1910;
{ int i_1911 = 0; (void)i_1911; for (; (((float)(i_1911) < N_1910)); i_1911++) { V a_1912 = idx(p_1907, fmodf((((float)(i_1911) + N_1910) - (float)(1)), N_1910)); (void)a_1912;
V b_1913 = idx(p_1907, i_1911); (void)b_1913;
V c_1914 = idx(p_1907, fmodf((float)((i_1911 + 1)), N_1910)); (void)c_1914;
V m_1915 = b270(a_1912, b_1913); (void)m_1915;
V e_1916 = b270(b_1913, c_1914); (void)e_1916;
{ int k_1917 = 0; (void)k_1917; for (; (((float)(k_1917) < n_1908)); k_1917++) { float t_1918 = ((float)(k_1917) / n_1908); (void)t_1918;
float u_1919 = ((float)(1) - t_1918); (void)u_1919;
(void)js_mcall(o_1909, W[239], M_push, 1, Vs({ js_arr(Vs({ N(((((u_1919 * u_1919) * num(idx(m_1915, 0))) + ((((float)(2) * u_1919) * t_1918) * num(idx(b_1913, 0)))) + ((t_1918 * t_1918) * num(idx(e_1916, 0))))), N(((((u_1919 * u_1919) * num(idx(m_1915, 1))) + ((((float)(2) * u_1919) * t_1918) * num(idx(b_1913, 1)))) + ((t_1918 * t_1918) * num(idx(e_1916, 1))))) }), 2) })); } } } }
return o_1909;
return UNDEF;
}
static V w269(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b269((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(4)))); }
/* hairTop, avatar-draw.js:99 */
static V b288(V B_2022, V H_2023, V back_2024) {
V h_2025 = idx(HAIR_1686, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2022, W[786], &C[1129]), S(W[161]) }))); (void)h_2025;
V c_2026 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2022, W[786], &C[1130]), S(W[161]) })); (void)c_2026;
V hat_2027 = idx(HATS_1687, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2022, W[786], &C[1131]), S(W[160]) }))); (void)hat_2027;
V L_2028 = b278(num(get(get(get(B_2022, W[786], &C[1132]), W[161], &C[1133]), W[27], &C[1134]))); (void)L_2028;
V W_2029 = b279(num(get(get(get(B_2022, W[786], &C[1135]), W[161], &C[1136]), W[24], &C[1137]))); (void)W_2029;
bool low_2030 = eq(hat_2027, N((float)(1))); (void)low_2030;
float fat_2031 = ((float)(1) + ((num(({ auto t_2956 = get(h_2025, W[877], &C[1138]); tru(t_2956) ? t_2956 : N((float)(1)); })) - (float)(1)) * num(W_2029))); (void)fat_2031;
V F_2032 = js_fn(w289, Vs({ val(low_2030) }), 1); (void)F_2032;
bool front_2033 = (num(idx(get(H_2023, W[804], &C[1139]), 2)) >= (float)(0)); (void)front_2033;
if (tru(get(h_2025, W[878], &C[1140]))) { float R_2035 = ((1.18f + (0.42f * num(L_2028))) * ((low_2030) ? 0.92f : (float)(1))); (void)R_2035;
V q_2036 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N((float)(0)), N(((low_2030) ? 0.1f : 0.3f)), N((-0.18f)) })); (void)q_2036;
V o_2037 = js_mcall(H_2023, W[854], M_none, 2, Vs({ idx(q_2036, 0), idx(q_2036, 1) })); (void)o_2037;
if ((eq(back_2024, B(front_2033)))) { (void)b246(idx(o_2037, 0), idx(o_2037, 1), N(((R_2035 * (0.8f + (0.2f * num(W_2029)))) * num(get(H_2023, W[853], &C[1141])))), c_2026); } }
{ V l_2957 = ({ auto t_2960 = get(h_2025, W[879], &C[1142]); tru(t_2960) ? t_2960 : js_arr(nullptr, 0); }); if (l_2957.t != T_OBJ || l_2957.o->kind != K_ARR) js_bad("for of"); else for (int i_2958 = 0; i_2958 < l_2957.o->n; i_2958++) { V t_2959 = l_2957.o->v[i_2958]; V x_2038 = idx(t_2959, 0); (void)x_2038; V y_2039 = idx(t_2959, 1); (void)y_2039; V z_2040 = idx(t_2959, 2); (void)z_2040; V r_2041 = idx(t_2959, 3); (void)r_2041; { if (((low_2030) && ((num(y_2039) > 0.5f)))) { continue; }
float k_2042 = (num(r_2041) * num(W_2029)); (void)k_2042;
V q_2043 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N((num(x_2038) * ((float)(1) + (0.25f * (num(W_2029) - (float)(1)))))), js_add(y_2039, ((num(W_2029) - (float)(1)) * 0.3f)), z_2040 })); (void)q_2043;
V o_2044 = js_mcall(H_2023, W[854], M_none, 2, Vs({ idx(q_2043, 0), idx(q_2043, 1) })); (void)o_2044;
if ((eq(B((num(idx(q_2043, 2)) < (float)(0))), back_2024))) { (void)b246(idx(o_2044, 0), idx(o_2044, 1), N((k_2042 * num(get(H_2023, W[853], &C[1143])))), b240(c_2026, N(0.06f))); } } } }
if (tru(get(h_2025, W[880], &C[1144]))) { float R_2045 = (0.27f * num(W_2029)); (void)R_2045;
float far_2046 = ((float)(1) + (0.1f * num(L_2028))); (void)far_2046;
{ int k_2047 = 0; (void)k_2047; for (; ((k_2047 < 3)); k_2047++) { V y_2048 = idx(js_arr(Vs({ N(0.5f), N(0.86f), N(1.f) }), 3), k_2047); (void)y_2048;
V n_2049 = idx(js_arr(Vs({ N((float)(13)), N((float)(8)), N((float)(1)) }), 3), k_2047); (void)n_2049;
if (((low_2030) && tru(k_2047))) { break; }
{ int i_2050 = 0; (void)i_2050; for (; (((float)(i_2050) < num(n_2049))); i_2050++) { float a_2051 = ((((float)(i_2050) / num(n_2049)) * TAU_1652) + ((float)(k_2047) * 0.3f)); (void)a_2051;
float r_2052 = ((sqrtf(mx((float)(0), ((float)(1) - (num(y_2048) * num(y_2048))))) * far_2046) + ((((float)(k_2047) == (float)(1))) ? 0.1f : (float)(0))); (void)r_2052;
float lower_2053 = ((((fabsf((((a_2051 > PI_1651)) ? (a_2051 - TAU_1652) : a_2051)) > 1.2f)) && (((float)(k_2047) == (float)(0)))) ? 0.32f : (float)(0)); (void)lower_2053;
V q_2054 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N((sinf(a_2051) * (r_2052 + (lower_2053 * 0.4f)))), N(((num(y_2048) - lower_2053) + ((((float)(k_2047) == (float)(2))) ? (0.12f * num(L_2028)) : (float)(0)))), N((cosf(a_2051) * (r_2052 + (lower_2053 * 0.4f)))) })); (void)q_2054;
if ((eq(B((num(idx(q_2054, 2)) < (float)(0))), back_2024))) { V o_2055 = js_mcall(H_2023, W[854], M_none, 2, Vs({ idx(q_2054, 0), idx(q_2054, 1) })); (void)o_2055;
(void)b246(idx(o_2055, 0), idx(o_2055, 1), N((((R_2045 * ((((float)(k_2047) == (float)(2))) ? 1.3f : (float)(1))) * num(js_call(mix_1649, 3, Vs({ N(0.8f), N(1.25f), get(get(get(B_2022, W[786], &C[1145]), W[161], &C[1146]), W[27], &C[1147]) })))) * num(get(H_2023, W[853], &C[1148])))), c_2026); } } } } } }
if ((tru(get(h_2025, W[881], &C[1149])) && !(low_2030))) { float d_2056 = ((num(L_2028) * 0.5f) * (0.7f + (0.3f * num(W_2029)))); (void)d_2056;
{ V l_2961 = js_arr(Vs({ js_arr(Vs({ N(0.45f), N((float)(12)) }), 2), js_arr(Vs({ N(0.78f), N((float)(8)) }), 2), js_arr(Vs({ N(0.98f), N((float)(1)) }), 2) }), 3); if (l_2961.t != T_OBJ || l_2961.o->kind != K_ARR) js_bad("for of"); else for (int i_2962 = 0; i_2962 < l_2961.o->n; i_2962++) { V t_2963 = l_2961.o->v[i_2962]; V y_2057 = idx(t_2963, 0); (void)y_2057; V n_2058 = idx(t_2963, 1); (void)n_2058; { { int i_2059 = 0; (void)i_2059; for (; (((float)(i_2059) < num(n_2058))); i_2059++) { V a_2060 = js_add((((float)(i_2059) / num(n_2058)) * TAU_1652), y_2057); (void)a_2060;
float k_2061 = sqrtf(((float)(1) - (num(y_2057) * num(y_2057)))); (void)k_2061;
float ff_2062 = (cosf(num(a_2060)) * k_2061); (void)ff_2062;
V q_2063 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N((sinf(num(a_2060)) * k_2061)), y_2057, N(ff_2062) })); (void)q_2063;
if (((!eq(B((num(idx(q_2063, 2)) < (float)(0))), back_2024)) || (((num(y_2057) < 0.5f)) && ((ff_2062 > 0.3f))))) { continue; }
float t_2064 = ((float)(1) + d_2056); (void)t_2064;
V tip_2065 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N(((sinf(num(a_2060)) * k_2061) * t_2064)), N(((num(y_2057) * t_2064) + (0.1f * d_2056))), N((ff_2062 * t_2064)) })); (void)tip_2065;
V p_2066 = js_mcall(H_2023, W[854], M_none, 2, Vs({ idx(tip_2065, 0), idx(tip_2065, 1) })); (void)p_2066;
V m_2067 = js_mcall(H_2023, W[854], M_none, 2, Vs({ N((num(idx(q_2063, 0)) * 0.96f)), N((num(idx(q_2063, 1)) * 0.96f)) })); (void)m_2067;
V v_2068 = js_arr(Vs({ N((num(idx(p_2066, 0)) - num(idx(m_2067, 0)))), N((num(idx(p_2066, 1)) - num(idx(m_2067, 1)))) }), 2); (void)v_2068;
float l_2069 = ({ auto t_2964 = ({ V t_2965 = ({ V t_2966 = js_arr(nullptr, 0); js_push_all(t_2966, v_2068); t_2966; }); js_hypot(t_2965.o->n, t_2965.o->v); }); tru(t_2964) ? t_2964 : (float)(1); }); (void)l_2069;
float w_2070 = ((0.24f * num(W_2029)) * num(get(H_2023, W[853], &C[1150]))); (void)w_2070;
V e_2071 = js_arr(Vs({ N((((-num(idx(v_2068, 1))) / l_2069) * w_2070)), N(((num(idx(v_2068, 0)) / l_2069) * w_2070)) }), 2); (void)e_2071;
(void)b245(js_arr(Vs({ js_arr(Vs({ js_add(idx(m_2067, 0), idx(e_2071, 0)), js_add(idx(m_2067, 1), idx(e_2071, 1)) }), 2), p_2066, js_arr(Vs({ N((num(idx(m_2067, 0)) - num(idx(e_2071, 0)))), N((num(idx(m_2067, 1)) - num(idx(e_2071, 1)))) }), 2) }), 3), c_2026, N((0.06f * num(get(H_2023, W[853], &C[1151]))))); } } } } } }
if ((tru(get(h_2025, W[882], &C[1152])) && !(low_2030))) { V o_2072 = js_arr(nullptr, 0); (void)o_2072;
{ int i_2073 = 0; (void)i_2073; for (; ((i_2073 <= 10)); i_2073++) { V a_2074 = js_call(mix_1649, 3, Vs({ N((-0.95f)), N(1.9f), N(((float)(i_2073) / (float)(10))) })); (void)a_2074;
float y_2075 = cosf(num(a_2074)); (void)y_2075;
float z_2076 = (-sinf(num(a_2074))); (void)z_2076;
float t_2077 = ((float)(1) + ((0.55f * num(L_2028)) * (0.75f + (0.25f * (float)((i_2073 % 2)))))); (void)t_2077;
V q_2078 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N((float)(0)), N((y_2075 * 0.97f)), N((z_2076 * 0.97f)) })); (void)q_2078;
V s_2079 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N((float)(0)), N((y_2075 * t_2077)), N((z_2076 * t_2077)) })); (void)s_2079;
(void)js_mcall(o_2072, W[239], M_push, 1, Vs({ js_arr(Vs({ js_mcall(H_2023, W[854], M_none, 2, Vs({ idx(q_2078, 0), idx(q_2078, 1) })), js_mcall(H_2023, W[854], M_none, 2, Vs({ idx(s_2079, 0), idx(s_2079, 1) })), idx(q_2078, 2) }), 3) })); } }
{ int i_2080 = 0; (void)i_2080; for (; (((float)(i_2080) < js_len(o_2072))); i_2080++) { if ((eq(B((num(idx(idx(o_2072, i_2080), 2)) < (float)(0))), back_2024))) { (void)b244(js_arr(Vs({ idx(idx(o_2072, i_2080), 0), idx(idx(o_2072, i_2080), 1) }), 2), N(((0.27f * num(W_2029)) * num(get(H_2023, W[853], &C[1153])))), c_2026, UNDEF); } } }
if (!tru(back_2024)) { { int i_2081 = 1; (void)i_2081; for (; (((float)(i_2081) < js_len(o_2072))); i_2081++) { if ((((num(idx(idx(o_2072, i_2081), 2)) >= (-0.1f))) && ((num(idx(idx(o_2072, (i_2081 - 1)), 2)) >= (-0.1f))))) { (void)b244(js_arr(Vs({ idx(idx(o_2072, (i_2081 - 1)), 0), idx(idx(o_2072, i_2081), 0) }), 2), N(((0.3f * num(W_2029)) * num(get(H_2023, W[853], &C[1154])))), c_2026, UNDEF); } } } } }
if (tru(back_2024)) { return UNDEF; }
if ((tru(get(h_2025, W[96], &C[1155])) && (!eq(get(h_2025, W[96], &C[1156]), S(W[883]))))) { (void)b260(H_2023, idx(LINE_1685, get(h_2025, W[96], &C[1157])), fat_2031, (tru(get(h_2025, W[884], &C[1158])) ? b237(({ auto t_2967 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2022, W[786], &C[1159]), S(W[329]) })); tru(t_2967) ? c_2026 : t_2967; }), idx(get(get(P_1640, W[647], &C[1160]), W[468], &C[1161]), get(get(get(B_2022, W[786], &C[1162]), W[329], &C[1163]), W[328], &C[1164])), N(0.35f)) : c_2026), UNDEF); }
if (tru(get(h_2025, W[885], &C[1165]))) { (void)b260(H_2023, get(LINE_1685, W[886], &C[1166]), 1.015f, b237(c_2026, idx(get(get(P_1640, W[647], &C[1167]), W[468], &C[1168]), get(get(get(B_2022, W[786], &C[1169]), W[329], &C[1170]), W[328], &C[1171])), N(0.55f)), UNDEF);
(void)b260(H_2023, get(LINE_1685, W[287], &C[1172]), fat_2031, c_2026, UNDEF); }
if (tru(get(h_2025, W[213], &C[1173]))) { { int k_2082 = (-4); (void)k_2082; for (; ((k_2082 <= 4)); k_2082++) { V o_2083 = js_arr(nullptr, 0); (void)o_2083;
{ int i_2084 = 0; (void)i_2084; for (; ((i_2084 <= 10)); i_2084++) { V a_2085 = js_call(mix_1649, 3, Vs({ N(0.62f), N((-0.9f)), N(((float)(i_2084) / (float)(10))) })); (void)a_2085;
float x_2086 = ((float)(k_2082) * 0.2f); (void)x_2086;
float e_2087 = sqrtf(mx((float)(0), ((float)(1) - (x_2086 * x_2086)))); (void)e_2087;
V q_2088 = js_mcall(H_2023, W[855], M_none, 3, Vs({ N((x_2086 * 1.02f)), N(((cosf(num(a_2085)) * e_2087) * 1.03f)), N(((sinf(num(a_2085)) * e_2087) * 1.03f)) })); (void)q_2088;
if (((num(idx(q_2088, 2)) > (float)(0)))) { (void)js_mcall(o_2083, W[239], M_push, 1, Vs({ js_mcall(H_2023, W[854], M_none, 2, Vs({ idx(q_2088, 0), idx(q_2088, 1) })) })); } } }
(void)b244(o_2083, N(((0.05f * num(W_2029)) * num(get(H_2023, W[853], &C[1174])))), b237(c_2026, idx(get(get(P_1640, W[647], &C[1175]), W[468], &C[1176]), get(get(get(B_2022, W[786], &C[1177]), W[329], &C[1178]), W[328], &C[1179])), N(0.5f)), UNDEF); } } }
if ((tru(get(h_2025, W[887], &C[1180])) && !(low_2030))) { (void)b245(js_mcall(b285(js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.86f)), N(0.98f) }), 2), js_arr(Vs({ N((-0.5f)), N(1.22f) }), 2), js_arr(Vs({ N((-0.05f)), N(1.3f) }), 2), js_arr(Vs({ N(0.4f), N(1.24f) }), 2), js_arr(Vs({ N(0.8f), N(1.f) }), 2) }), 5), W[268], M_map, 1, Vs({ js_fn(w290, Vs({ L_2028 }), 1) })), js_arr(Vs({ js_arr(Vs({ N((-0.98f)), N(0.5f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.36f)), N(1.02f) }), 2), js_arr(Vs({ N(0.1f), N(1.08f) }), 2), js_arr(Vs({ N(0.55f), N(0.97f) }), 2), js_arr(Vs({ N(0.94f), N(0.55f) }), 2) }), 6), (float)((-1))), W[268], M_map, 1, Vs({ js_fn(w291, Vs({ H_2023, val(fat_2031) }), 2) })), c_2026, UNDEF); }
if (tru(get(h_2025, W[888], &C[1181]))) { int m_2091 = (tru(get(H_2023, W[857], &C[1182])) ? (-1) : 1); (void)m_2091;
if (!(low_2030)) { V T_2092 = js_mcall(TIPS_1694, W[268], M_map, 1, Vs({ js_fn(w292, Vs({ L_2028 }), 1) })); (void)T_2092;
(void)b245(js_mcall(js_mcall(b285(T_2092, BASE_1693, (float)((-1))), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), N(0.62f) }), 2), js_arr(Vs({ N((-0.8f)), N(0.62f) }), 2) }), 2) })), W[268], M_map, 1, Vs({ js_fn(w293, Vs({ H_2023, val(m_2091), val(fat_2031) }), 3) })), c_2026, UNDEF); }
if (((num(idx(get(H_2023, W[804], &C[1183]), 2)) > 0.1f))) { (void)b245(js_mcall(js_mcall(b285(js_mcall(DROP_1696, W[268], M_map, 1, Vs({ js_fn(w294, Vs({ L_2028 }), 1) })), FRONT_1695, (-0.6f)), W[269], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N(0.8f) }), 2), js_arr(Vs({ N(0.6f), N(0.8f) }), 2) }), 2) })), W[268], M_map, 1, Vs({ js_fn(w295, Vs({ H_2023 }), 1) })), c_2026, UNDEF); } }
if (((tru(get(h_2025, W[889], &C[1184])) && !(low_2030)) && ((num(idx(get(H_2023, W[804], &C[1185]), 2)) > (-0.4f))))) { float k_2101 = (num(L_2028) * 0.9f); (void)k_2101;
V o_2102 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.62f), N(0.4f) }), 3), js_arr(Vs({ N((-0.86f)), N(0.95f), N(0.5f) }), 3), js_arr(Vs({ N((-0.55f)), N((1.f + (0.38f * k_2101))), N(0.55f) }), 3), js_arr(Vs({ N(0.1f), N((1.02f + (0.62f * k_2101))), N(0.6f) }), 3), js_arr(Vs({ N(0.78f), N((0.98f + (0.48f * k_2101))), N(0.6f) }), 3), js_arr(Vs({ N(0.98f), N(0.98f), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N(0.74f), N(0.45f) }), 3), js_arr(Vs({ N(0.2f), N(0.66f), N(0.72f) }), 3), js_arr(Vs({ N((-0.3f)), N(0.6f), N(0.75f) }), 3) }), 9), W[268], M_map, 1, Vs({ js_fn(w296, Vs({ H_2023 }), 1) })); (void)o_2102;
(void)b245(b269(o_2102, (float)(4)), c_2026, UNDEF); }
return UNDEF;
}
static V w288(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b288((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* seg, avatar-draw.js:120 */
static V b299(V c_2110, V w_2111, V p_2968) {
V p_2112 = p_2968; (void)p_2112; (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ idx(p_2112, 0), idx(p_2112, 1) }));
if (((js_len(p_2112) == (float)(6)))) { (void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ idx(p_2112, 2), idx(p_2112, 3), idx(p_2112, 4), idx(p_2112, 5) })); } else { if (((js_len(p_2112) == (float)(8)))) { (void)({ V t_2969 = g_1664; V t_2970 = ({ V t_2971 = js_arr(nullptr, 0); js_push_all(t_2971, js_mcall(p_2112, W[273], M_slice, 1, Vs({ N((float)(2)) }))); t_2971; }); js_mcall(t_2969, W[298], M_bezierCurveTo, t_2970.o->n, t_2970.o->v); }); } else { { int i_2113 = 2; (void)i_2113; for (; (((float)(i_2113) < js_len(p_2112))); ({ auto t_2972 = (i_2113 + 2); i_2113 = t_2972; t_2972; })) { (void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ idx(p_2112, i_2113), idx(p_2112, (i_2113 + 1)) })); } } } }
set(g_1664, W[232], w_2111, &C[1186]);
set(g_1664, W[234], c_2110, &C[1187]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr);
return UNDEF;
}
static V w299(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b299((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), js_arr(n > 2 ? A + 2 : nullptr, n > 2 ? n - 2 : 0))); }
/* heart, avatar-draw.js:122 */
static V b301(float r_2119) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((float)(0)), N((r_2119 * 0.9f)) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N(((-r_2119) * 1.5f)), N(((-r_2119) * 0.1f)), N(((-r_2119) * 0.8f)), N(((-r_2119) * 1.15f)), N((float)(0)), N(((-r_2119) * 0.42f)) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N((r_2119 * 0.8f)), N(((-r_2119) * 1.15f)), N((r_2119 * 1.5f)), N(((-r_2119) * 0.1f)), N((float)(0)), N((r_2119 * 0.9f)) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
return UNDEF;
}
static V w301(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b301((n > 0 ? num(A[0]) : NAN))); }
/* other, avatar-draw.js:7 */
static V b241(V h_1750) {
return (((b239(h_1750) < 0.45f)) ? PALE_1656 : DARK_1654);
}
static V w241(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b241((n > 0 ? A[0] : UNDEF))); }
/* star, avatar-draw.js:121 */
static V b300(float r_2114, float k_2115) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
{ int i_2116 = 0; (void)i_2116; for (; ((i_2116 < 10)); i_2116++) { float a_2117 = ((((float)(i_2116) / (float)(10)) * TAU_1652) - (PI_1651 / (float)(2))); (void)a_2117;
float q_2118 = (tru((i_2116 % 2)) ? (r_2114 * k_2115) : r_2114); (void)q_2118;
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((cosf(a_2117) * q_2118)), N((sinf(a_2117) * q_2118)) })); } }
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
return UNDEF;
}
static V w300(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b300((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 0.45f))); }
/* eye, avatar-draw.js:123 */
static V b302(V kind_2120, V m_2121, V c_2122, V skin_2123, float shut_2124, V look_2125) {
V lid_2126 = b240(skin_2123, N(0.5f)); (void)lid_2126;
V ink_2127 = (((b239(skin_2123) < 0.3f)) ? PALE_1656 : DARK_1654); (void)ink_2127;
if ((eq(kind_2120, S(W[492])))) { if (((num(m_2121) > (float)(0)))) { shut_2124 = (float)(1); }
kind_2120 = S(W[336]); }
if ((eq(kind_2120, S(W[490])))) { (void)b299(ink_2127, N(0.3f), js_arr(Vs({ N((-0.9f)), N(0.35f), N((float)(0)), N((-1.15f)), N(0.9f), N(0.35f) }), 6));
return UNDEF; }
if (((shut_2124 > 0.75f))) { (void)b299(ink_2127, N(0.24f), js_arr(Vs({ N((-0.9f)), N((float)(0)), N((float)(0)), N(0.75f), N(0.9f), N((float)(0)) }), 6));
return UNDEF; }
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ N((float)(1)), N(((float)(1) - (shut_2124 * 0.9f))) }));
V x_2128 = val((num(idx(look_2125, 0)) * 0.28f)); (void)x_2128; V y_2129 = val((num(idx(look_2125, 1)) * 0.28f)); (void)y_2129;
if ((eq(kind_2120, S(W[338])))) { if (((fabsf((b239(c_2122) - b239(skin_2123))) < 0.22f))) { (void)b246(N((float)(0)), N((float)(0)), N(1.16f), (((b239(c_2122) < 0.5f)) ? PALE_1656 : DARK_1654)); }
(void)b246(N((float)(0)), N((float)(0)), N((float)(1)), c_2122);
(void)b246(x_2128, y_2129, N(0.44f), (((b239(c_2122) < 0.6f)) ? PALE_1656 : DARK_1654)); } else { if ((eq(kind_2120, S(W[489])))) { if (((fabsf((b239(c_2122) - b239(skin_2123))) < 0.15f))) { (void)b246(N((float)(0)), N((float)(0)), N(0.72f), PALE_1656); }
(void)b246(x_2128, y_2129, N(0.55f), c_2122); } else { if ((eq(kind_2120, S(W[493])))) { (void)b301(1.25f);
set(g_1664, W[233], c_2122, &C[1188]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); } else { if ((eq(kind_2120, S(W[494])))) { (void)b246(N((float)(0)), N((float)(0)), N((float)(1)), PALE_1656);
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
{ int i_2130 = 0; (void)i_2130; for (; ((i_2130 <= 40)); i_2130++) { float a_2131 = ((((float)(i_2130) / (float)(40)) * 4.6f) * PI_1651); (void)a_2131;
float q_2132 = ((0.85f * (float)(i_2130)) / (float)(40)); (void)q_2132;
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((cosf(a_2131) * q_2132)), N((sinf(a_2131) * q_2132)) })); } }
set(g_1664, W[232], val(0.17f), &C[1189]);
set(g_1664, W[234], c_2122, &C[1190]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); } else { if ((eq(kind_2120, S(W[495])))) { (void)b246(N((float)(0)), N((float)(0)), N((float)(1)), c_2122);
{ V l_2973 = js_arr(Vs({ js_arr(Vs({ N((-0.28f)), N((-0.28f)) }), 2), js_arr(Vs({ N(0.28f), N((-0.28f)) }), 2), js_arr(Vs({ N((-0.28f)), N(0.28f) }), 2), js_arr(Vs({ N(0.28f), N(0.28f) }), 2) }), 4); if (l_2973.t != T_OBJ || l_2973.o->kind != K_ARR) js_bad("for of"); else for (int i_2974 = 0; i_2974 < l_2973.o->n; i_2974++) { V t_2975 = l_2973.o->v[i_2974]; V a_2133 = idx(t_2975, 0); (void)a_2133; V b_2134 = idx(t_2975, 1); (void)b_2134; { (void)b246(a_2133, b_2134, N(0.16f), b241(c_2122)); } } } } else { if ((eq(kind_2120, S(W[491])))) { (void)b300(1.3f, 0.45f);
set(g_1664, W[232], val(0.2f), &C[1191]);
set(g_1664, W[233], ({ auto t_2976 = c_2122; set(g_1664, W[234], t_2976, &C[1192]); t_2976; }), &C[1193]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); } else { bool almond_2135 = ((eq(kind_2120, S(W[398]))) || (eq(kind_2120, S(W[400])))); (void)almond_2135;
float R_2136 = ((eq(kind_2120, S(W[399]))) ? 1.28f : (float)(1)); (void)R_2136;
if ((almond_2135)) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-1.15f)), N((num(m_2121) * 0.22f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((-0.1f)), N((-1.25f)), N(1.15f), N(((-num(m_2121)) * 0.22f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(0.1f), N(1.1f), N((-1.15f)), N((num(m_2121) * 0.22f)) }));
set(g_1664, W[233], PALE_1656, &C[1194]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[247], M_clip, 0, nullptr); } else { (void)b246(N((float)(0)), N((float)(0)), N(R_2136), PALE_1656); }
if ((eq(kind_2120, S(W[400])))) { (void)b246(x_2128, y_2129, N(0.8f), c_2122);
(void)b247(x_2128, y_2129, N(0.2f), N(0.66f), N((float)(0)), DARK_1654); } else { (void)b246(x_2128, y_2129, N(((eq(kind_2120, S(W[399]))) ? 0.92f : 0.62f)), c_2122);
(void)b246(x_2128, y_2129, N(((eq(kind_2120, S(W[399]))) ? 0.5f : 0.32f)), (((b239(c_2122) < 0.2f)) ? S(W[890]) : DARK_1654));
(void)b246(N((num(x_2128) - (0.22f * R_2136))), N((num(y_2129) - (0.26f * R_2136))), N((0.17f * R_2136)), PALE_1656); } } } } } } }
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
if ((eq(kind_2120, S(W[367])))) { { V l_2977 = js_arr(Vs({ js_arr(Vs({ N((-0.45f)), N(0.42f) }), 2), js_arr(Vs({ N((-0.85f)), N(0.46f) }), 2), js_arr(Vs({ N((-1.25f)), N(0.4f) }), 2) }), 3); if (l_2977.t != T_OBJ || l_2977.o->kind != K_ARR) js_bad("for of"); else for (int i_2978 = 0; i_2978 < l_2977.o->n; i_2978++) { V t_2979 = l_2977.o->v[i_2978]; V a_2137 = idx(t_2979, 0); (void)a_2137; V l_2138 = idx(t_2979, 1); (void)l_2138; { V q_2139 = (((num(m_2121) > (float)(0))) ? a_2137 : N((PI_1651 - num(a_2137)))); (void)q_2139;
(void)b299(ink_2127, N(0.17f), js_arr(Vs({ N((cosf(num(q_2139)) * 1.02f)), N((sinf(num(q_2139)) * 1.02f)), N((cosf(num(q_2139)) * num(js_add(1.02f, l_2138)))), N(((sinf(num(q_2139)) * num(js_add(1.02f, l_2138))) - 0.06f)) }), 4)); } } } }
if (((eq(kind_2120, S(W[398]))) || (eq(kind_2120, S(W[367]))))) { (void)b299(ink_2127, N(0.16f), js_arr(Vs({ N((-1.12f)), N(((eq(kind_2120, S(W[398]))) ? (num(m_2121) * 0.2f) : (-0.05f))), N((-0.05f)), N(((eq(kind_2120, S(W[398]))) ? (-1.22f) : (-1.95f))), N(1.12f), N(((eq(kind_2120, S(W[398]))) ? ((-num(m_2121)) * 0.2f) : (-0.05f))) }), 6)); }
if ((eq(kind_2120, S(W[496])))) { (void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ m_2121, N((float)(1)) }));
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-1.15f)), N((-0.2f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((-1.15f)), N((-1.2f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(1.15f), N((-1.2f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(1.15f), N((-0.75f)) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], skin_2123, &C[1195]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)b299(ink_2127, N(0.17f), js_arr(Vs({ N((-1.1f)), N((-0.15f)), N(1.1f), N((-0.72f)) }), 4));
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr); }
if ((eq(kind_2120, S(W[488])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[227], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(1.06f), N(PI_1651), N(TAU_1652) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], b240(skin_2123, N(0.16f)), &C[1196]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)b299(lid_2126, N(0.15f), js_arr(Vs({ N((-1.05f)), N((float)(0)), N(1.05f), N((float)(0)) }), 4)); }
return UNDEF;
}
static V w302(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b302((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* brow, avatar-draw.js:142 */
static V b303(V kind_2140, V m_2141, V c_2142) {
V b_2143 = idx(js_objlit(KT[277], Vs({ js_arr(Vs({ N(0.2f), N((-0.55f)), N(0.1f), N((float)(0)), N((-0.42f)), N(0.98f), N(0.16f) }), 7), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(1)), N((float)(0)) }), 7), js_arr(Vs({ N(0.17f), N((-0.2f)), N((-0.1f)), N(0.3f), N((-0.85f)), N(1.05f), N(0.2f) }), 7), js_arr(Vs({ N(0.4f), N((-0.15f)), N((float)(0)), N(0.1f), N((-0.4f)), N((float)(1)), N(0.14f) }), 7), js_arr(Vs({ N(0.1f), N((-0.2f)), N((float)(0)), N(0.2f), N((-0.6f)), N(1.05f), N(0.1f) }), 7), js_arr(Vs({ N(0.24f), N((-0.05f)), N(0.34f), N(0.4f), N((float)(0)), N((float)(1)), N((-0.28f)) }), 7), js_arr(Vs({ N(0.2f), N((-0.05f)), N((-0.34f)), N(0.4f), N((-0.2f)), N((float)(1)), N(0.28f) }), 7), js_arr(Vs({ N(0.3f), N((-1.6f)), N(0.02f), N((float)(0)), N((-0.3f)), N((float)(1)), N(0.1f) }), 7) }), 8), kind_2140); (void)b_2143;
if (!tru(b_2143)) { return UNDEF; }
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ m_2141, N((float)(1)) }));
if ((eq(kind_2140, S(W[340])))) { (void)b299(c_2142, idx(b_2143, 0), js_arr(Vs({ N((-0.95f)), N(0.1f), N((-0.1f)), N((-0.62f)), N(0.95f), N(0.14f) }), 6)); } else { (void)b299(c_2142, idx(b_2143, 0), js_arr(Vs({ N(((eq(kind_2140, S(W[502]))) ? (-1.35f) : (-0.95f))), js_add(idx(b_2143, 2), ((eq(kind_2140, S(W[502]))) ? 0.06f : (float)(0))), idx(b_2143, 3), idx(b_2143, 4), idx(b_2143, 5), idx(b_2143, 6) }), 6)); }
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w303(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b303((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* nose, avatar-draw.js:143 */
static V b304(V kind_2144, V c_2145, V dark_2146) {
if ((eq(kind_2144, S(W[341])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.09f), c_2145); }
if ((eq(kind_2144, S(W[404])))) { (void)b299(c_2145, N(0.07f), js_arr(Vs({ N(0.02f), N((-0.2f)), N(0.2f), N(0.1f), N((-0.05f)), N(0.1f) }), 6)); }
if ((eq(kind_2144, S(W[405])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((float)(0)), N((-0.12f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.13f), N(0.1f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((-0.13f)), N(0.1f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], ({ auto t_2980 = c_2145; set(g_1664, W[234], t_2980, &C[1197]); t_2980; }), &C[1198]);
set(g_1664, W[232], val(0.06f), &C[1199]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); }
if ((eq(kind_2144, S(W[371])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.06f)), N((-0.26f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.06f), N((-0.26f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(0.2f), N(0.2f), N((float)(0)), N(0.2f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((-0.2f)), N(0.2f), N((-0.06f)), N((-0.26f)) }));
set(g_1664, W[233], c_2145, &C[1200]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); }
if ((eq(kind_2144, S(W[484])))) { (void)b247(N((float)(0)), N(0.03f), N(0.22f), N(0.11f), N((float)(0)), c_2145);
(void)b246(N((-0.1f)), N(0.06f), N(0.035f), dark_2146);
(void)b246(N(0.1f), N(0.06f), N(0.035f), dark_2146); }
if ((eq(kind_2144, S(W[507])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.2f), S(W[349]));
(void)b246(N((-0.06f)), N((-0.07f)), N(0.05f), S(W[455])); }
if ((eq(kind_2144, S(W[400])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.11f)), N((-0.06f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.11f), N((-0.06f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((float)(0)), N(0.07f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], ({ auto t_2981 = S(W[891]); set(g_1664, W[234], t_2981, &C[1201]); t_2981; }), &C[1202]);
set(g_1664, W[232], val(0.05f), &C[1203]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr);
(void)b299(dark_2146, N(0.035f), js_arr(Vs({ N((float)(0)), N(0.08f), N((float)(0)), N(0.18f) }), 4)); }
if ((eq(kind_2144, S(W[504])))) { (void)b246(N((float)(0)), N(0.02f), N(0.21f), c_2145); }
if ((eq(kind_2144, S(W[505])))) { (void)b299(c_2145, N(0.08f), js_arr(Vs({ N((-0.04f)), N((-0.26f)), N(0.3f), N((float)(0)), N(0.16f), N(0.22f), N((-0.04f)), N(0.12f) }), 8)); }
if ((eq(kind_2144, S(W[506])))) { (void)b299(c_2145, N(0.07f), js_arr(Vs({ N((-0.12f)), N(0.04f), N((float)(0)), N((-0.14f)), N(0.12f), N(0.04f) }), 6));
(void)b246(N((-0.06f)), N(0.06f), N(0.03f), dark_2146);
(void)b246(N(0.06f), N(0.06f), N(0.03f), dark_2146); }
if ((eq(kind_2144, S(W[489])))) { (void)b246(N((-0.07f)), N(0.04f), N(0.038f), c_2145);
(void)b246(N(0.07f), N(0.04f), N(0.038f), c_2145); }
return UNDEF;
}
static V w304(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b304((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hole, avatar-draw.js:150 */
static V b306(V *E, V w_2154, float h_2155, V y_2156, V teeth_2157) {
if (y_2156.t == T_UNDEF) y_2156 = N((float)(0)); (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-num(w_2154))), y_2156 }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((num(y_2156) - (h_2155 * 0.25f))), w_2154, y_2156 }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ w_2154, js_add(y_2156, (h_2155 * 1.25f)), N((-num(w_2154))), js_add(y_2156, (h_2155 * 1.25f)), N((-num(w_2154))), y_2156 }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], E[0], &C[1204]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[247], M_clip, 0, nullptr);
(void)b247(N((float)(0)), js_add(y_2156, (h_2155 * 1.02f)), N((num(w_2154) * 0.6f)), N((h_2155 * 0.4f)), N((float)(0)), E[1]);
if (tru(teeth_2157)) { set(g_1664, W[233], PALE_1656, &C[1205]);
(void)js_mcall(g_1664, W[249], M_fillRect, 4, Vs({ N((-num(w_2154))), N((num(y_2156) - (h_2155 * 0.3f))), N(((float)(2) * num(w_2154))), N((h_2155 * 0.46f)) })); }
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
if ((!eq(E[2], E[3]))) { set(g_1664, W[232], val(0.14f), &C[1206]);
set(g_1664, W[234], E[2], &C[1207]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w306(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b306(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* mouth, avatar-draw.js:149 */
static V b305(V kind_2147, V c_2148, V ink_2149, float open_2150) {
V IN_2151 = S(W[892]); (void)IN_2151;
V TONGUE_2152 = S(W[893]); (void)TONGUE_2152;
V hole_2153 = js_fn(w306, Vs({ IN_2151, TONGUE_2152, c_2148, ink_2149 }), 4); (void)hole_2153;
if ((((open_2150 > 0.15f)) && !tru(js_mcall(js_arr(Vs({ S(W[402]), S(W[512]), S(W[401]), S(W[511]) }), 4), W[267], M_includes, 1, Vs({ kind_2147 }))))) { (void)js_call(hole_2153, 3, Vs({ N((0.55f + (0.25f * open_2150))), N((0.5f + open_2150)), N((-0.1f)) }));
return UNDEF; }
if ((eq(kind_2147, S(W[342])))) { (void)b299(c_2148, N(0.17f), js_arr(Vs({ N((-0.85f)), N((-0.12f)), N((float)(0)), N(0.85f), N(0.85f), N((-0.12f)) }), 6)); }
if ((eq(kind_2147, S(W[403])))) { (void)b299(c_2148, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.18f), N(0.25f), N(0.5f), N(0.8f), N((-0.22f)) }), 6)); }
if ((eq(kind_2147, S(W[396])))) { (void)b299(c_2148, N(0.17f), js_arr(Vs({ N((-0.6f)), N(0.08f), N(0.6f), N(0.08f) }), 4)); }
if ((eq(kind_2147, S(W[513])))) { (void)b299(c_2148, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.32f), N((float)(0)), N((-0.35f)), N(0.7f), N(0.32f) }), 6)); }
if ((eq(kind_2147, S(W[510])))) { (void)b299(c_2148, N(0.17f), js_arr(Vs({ N((-0.26f)), N(0.04f), N((float)(0)), N(0.3f), N(0.26f), N(0.04f) }), 6)); }
if ((eq(kind_2147, S(W[515])))) { (void)b246(N((float)(0)), N(0.05f), N(0.26f), c_2148);
(void)b246(N((float)(0)), N(0.05f), N(0.11f), IN_2151); }
if ((eq(kind_2147, S(W[516])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.75f)), N(0.1f) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N((-0.5f)), N((-0.25f)), N((-0.3f)), N((-0.25f)), N((-0.1f)), N(0.08f) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N(0.1f), N(0.4f), N(0.3f), N(0.35f), N(0.75f), N((-0.05f)) }));
set(g_1664, W[232], val(0.17f), &C[1208]);
set(g_1664, W[234], c_2148, &C[1209]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); }
if (((eq(kind_2147, S(W[517]))) || (eq(kind_2147, S(W[518]))))) { set(g_1664, W[233], PALE_1656, &C[1210]);
if ((eq(kind_2147, S(W[517])))) { (void)js_mcall(g_1664, W[249], M_fillRect, 4, Vs({ N((-0.24f)), N((float)(0)), N(0.23f), N(0.42f) }));
(void)js_mcall(g_1664, W[249], M_fillRect, 4, Vs({ N(0.01f), N((float)(0)), N(0.23f), N(0.42f) })); } else { { V l_2982 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2982.t != T_OBJ || l_2982.o->kind != K_ARR) js_bad("for of"); else for (int i_2983 = 0; i_2983 < l_2982.o->n; i_2983++) { V m_2158 = l_2982.o->v[i_2983]; (void)m_2158; { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((num(m_2158) * 0.52f)), N(0.1f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((num(m_2158) * 0.26f)), N(0.22f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((num(m_2158) * 0.36f)), N(0.62f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); } } } }
(void)b299(c_2148, N(0.16f), js_arr(Vs({ N((-0.8f)), N((-0.1f)), N((float)(0)), N(((eq(kind_2147, S(W[518]))) ? 0.5f : 0.22f)), N(0.8f), N((-0.1f)) }), 6)); }
if ((eq(kind_2147, S(W[402])))) { (void)js_call(hole_2153, 4, Vs({ N(0.9f), N((0.95f + (0.4f * open_2150))), N((-0.15f)), N((float)(1)) })); }
if ((eq(kind_2147, S(W[512])))) { (void)b247(N((float)(0)), N(0.15f), N(0.32f), N((0.42f + (0.15f * open_2150))), N((float)(0)), IN_2151);
(void)b247(N((float)(0)), N(0.38f), N(0.2f), N(0.14f), N((float)(0)), TONGUE_2152); }
if (((eq(kind_2147, S(W[401]))) || (eq(kind_2147, S(W[514]))))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.05f), N(0.95f), N((-0.2f)) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N(0.8f), N(0.85f), N((-0.8f)), N(0.85f), N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], PALE_1656, &C[1211]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
if ((eq(kind_2147, S(W[514])))) { (void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[247], M_clip, 0, nullptr);
set(g_1664, W[233], IN_2151, &C[1212]);
(void)js_mcall(g_1664, W[249], M_fillRect, 4, Vs({ N((-0.09f)), N((-0.3f)), N(0.2f), N(0.7f) }));
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr); }
set(g_1664, W[232], val(0.13f), &C[1213]);
set(g_1664, W[234], c_2148, &C[1214]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); }
if ((eq(kind_2147, S(W[509])))) { V q_2159 = ((eq(c_2148, ink_2149)) ? b237(c_2148, S(W[454]), N(0.45f)) : c_2148); (void)q_2159;
set(g_1664, W[233], q_2159, &C[1215]);
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((-0.3f)), N((-0.42f)), N((float)(0)), N((-0.18f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(0.3f), N((-0.42f)), N(0.72f), N(0.06f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.78f), N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)b299(b240(q_2159, N(0.4f)), N(0.08f), js_arr(Vs({ N((-0.6f)), N(0.07f), N((float)(0)), N(0.2f), N(0.6f), N(0.07f) }), 6)); }
if ((eq(kind_2147, S(W[511])))) { (void)b299(c_2148, N(0.17f), js_arr(Vs({ N((-0.8f)), N((-0.05f)), N((float)(0)), N(0.7f), N(0.8f), N((-0.05f)) }), 6));
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.05f)), N(0.3f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.5f), N(0.2f) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N(0.6f), N(0.95f), N(0.05f), N(1.05f), N((-0.05f)), N(0.3f) }));
set(g_1664, W[233], TONGUE_2152, &C[1216]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); }
return UNDEF;
}
static V w305(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b305((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN))); }
/* step, avatar-draw.js:51 */
static V b271(float a_1922, V l_1923) {
a_1922 = fabsf(a_1922);
{ int i_1924 = 1; (void)i_1924; for (; (((float)(i_1924) < js_len(l_1923))); i_1924++) { if (((a_1922 <= num(idx(idx(l_1923, i_1924), 0))))) { V t_2985 = idx(l_1923, (i_1924 - 1)); V x0_1925 = idx(t_2985, 0); (void)x0_1925; V y0_1926 = idx(t_2985, 1); (void)y0_1926;
V t_2986 = idx(l_1923, i_1924); V x1_1927 = idx(t_2986, 0); (void)x1_1927; V y1_1928 = idx(t_2986, 1); (void)y1_1928;
float k_1929 = ((a_1922 - num(x0_1925)) / (num(x1_1927) - num(x0_1925))); (void)k_1929;
return js_call(mix_1649, 3, Vs({ y0_1926, y1_1928, N(((k_1929 * k_1929) * ((float)(3) - ((float)(2) * k_1929)))) })); } } }
return idx(idx(l_1923, (js_len(l_1923) - (float)(1))), 1);
return UNDEF;
}
static V w271(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b271((n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:161 */
static V b309(V *E, V a_2169) {
return b271(num(a_2169), js_arr(Vs({ js_arr(Vs({ N((float)(0)), E[0] }), 2), js_arr(Vs({ N(0.42f), js_add(E[0], 0.06f) }), 2), js_arr(Vs({ N(0.75f), E[1] }), 2), js_arr(Vs({ N(1.3f), N(0.05f) }), 2), js_arr(Vs({ N(1.6f), N(0.1f) }), 2), js_arr(Vs({ N(1.62f), N((float)((-1))) }), 2), js_arr(Vs({ N(3.2f), N((float)((-1))) }), 2) }), 7));
}
static V w309(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b309(E, (n > 0 ? A[0] : UNDEF))); }
/* chin, avatar-draw.js:161 */
static V b308(V top_2167, V side_2168) {
return js_fn(w309, Vs({ top_2167, side_2168 }), 2);
}
static V w308(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b308((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:163 */
static V b310(V *E) {
return b247(N((float)(0)), N((float)(0)), N((0.07f * num(E[0]))), N((0.1f * num(E[0]))), N((float)(0)), E[1]);
}
static V w310(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b310(E)); }
/* a function, avatar-draw.js:164 */
static V b311(V *E, V t_2173) {
V q_2174 = ({ V t_2992 = E[0]; V t_2993 = ({ V t_2994 = js_arr(nullptr, 0); js_push_all(t_2994, t_2173); t_2994; }); js_mcall(t_2992, W[855], M_none, t_2993.o->n, t_2993.o->v); }); (void)q_2174;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2174, 0), idx(q_2174, 1) }));
return UNDEF;
}
static V w311(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b311(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:165 */
static V b312(V *E) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.2f)), N((-0.1f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((-0.18f)), N(0.2f), N((-0.1f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(0.16f), N((0.32f * num(E[0]))), N((float)(0)), N((0.42f * num(E[0]))) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((-0.16f)), N((0.32f * num(E[0]))), N((-0.2f)), N((-0.1f)) }));
set(g_1664, W[233], E[1], &C[1228]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w312(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b312(E)); }
/* a function, avatar-draw.js:166 */
static V b313(V *E) {
{ V l_2995 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2995.t != T_OBJ || l_2995.o->kind != K_ARR) js_bad("for of"); else for (int i_2996 = 0; i_2996 < l_2995.o->n; i_2996++) { V m_2175 = l_2995.o->v[i_2996]; (void)m_2175; { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((float)(0)), N((-0.09f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((num(m_2175) * 0.24f)), N((-0.16f)), N(((num(m_2175) * 0.4f) * sqrtf(num(E[0])))), N(0.09f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((num(m_2175) * 0.16f)), N(0.1f), N((float)(0)), N(0.05f) }));
set(g_1664, W[233], E[1], &C[1229]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); } } }
return UNDEF;
}
static V w313(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b313(E)); }
/* a function, avatar-draw.js:167 */
static V b314(V *E) {
{ V l_2998 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2998.t != T_OBJ || l_2998.o->kind != K_ARR) js_bad("for of"); else for (int i_2999 = 0; i_2999 < l_2998.o->n; i_2999++) { V m_2176 = l_2998.o->v[i_2999]; (void)m_2176; { (void)b299(E[0], N(0.1f), js_arr(Vs({ N((float)(0)), N((float)(0)), N((num(m_2176) * 0.2f)), N(0.1f), N(((num(m_2176) * 0.42f) * num(E[1]))), N(0.12f), N(((num(m_2176) * 0.44f) * num(E[1]))), N((-0.12f)) }), 8)); } } }
return UNDEF;
}
static V w314(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b314(E)); }
/* a function, avatar-draw.js:168 */
static V b315(V *E, V p_3004) {
V x_2179 = idx(p_3004, 0); (void)x_2179; V y_2180 = idx(p_3004, 1); (void)y_2180; V q_2181 = js_mcall(E[0], W[855], M_none, 3, Vs({ N(((num(E[1]) * num(x_2179)) * sqrtf(((float)(1) - ((num(y_2180) * num(y_2180)) * 0.8f))))), y_2180, N((((num(x_2179) > 0.9f)) ? 0.05f : 0.5f)) })); (void)q_2181;
return q_2181;
return UNDEF;
}
static V w315(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b315(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:168 */
static V b316(V *E, V q_2182) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2182, 0), idx(q_2182, 1) }));
}
static V w316(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b316(E, (n > 0 ? A[0] : UNDEF))); }
/* beard, avatar-draw.js:160 */
static V b307(V B_2160, V H_2161, V L_2162) {
V kind_2163 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2160, W[786], &C[1217]), S(W[343]) })); (void)kind_2163;
V c_2164 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2160, W[786], &C[1218]), S(W[343]) })); (void)c_2164;
V l_2165 = b278(num(get(get(get(B_2160, W[786], &C[1219]), W[343], &C[1220]), W[27], &C[1221]))); (void)l_2165;
if ((eq(kind_2163, S(W[344])))) { return UNDEF; }
V chin_2166 = js_fn(w308, nullptr, 0); (void)chin_2166;
if ((eq(kind_2163, S(W[520])))) { (void)({ auto a_2987 = H_2161; auto a_2988 = js_call(chin_2166, 2, Vs({ N((-0.42f)), N((-0.3f)) })); auto a_2989 = 1.005f; auto a_2990 = b237(c_2164, idx(get(get(P_1640, W[647], &C[1222]), W[468], &C[1223]), get(get(get(B_2160, W[786], &C[1224]), W[329], &C[1225]), W[328], &C[1226])), N(0.68f)); auto a_2991 = N((float)(1)); b260(a_2987, a_2988, a_2989, a_2990, a_2991); }); }
if ((eq(kind_2163, S(W[527])))) { (void)b260(H_2161, js_call(chin_2166, 2, Vs({ N((-0.84f)), N((-0.62f)) })), (1.02f + (0.05f * num(l_2165))), c_2164, N((float)(1))); }
if ((eq(kind_2163, S(W[528])))) { (void)b259(H_2161, N((float)(0)), N((-0.79f)), (float)(1), js_fn(w310, Vs({ l_2165, c_2164 }), 2), UNDEF); }
if (((eq(kind_2163, S(W[524]))) || (eq(kind_2163, S(W[525]))))) { (void)b260(H_2161, js_call(chin_2166, 2, Vs({ N((-0.36f)), N((-0.22f)) })), ((float)(1) + (0.1f * num(l_2165))), c_2164, N((float)(1)));
if (((eq(kind_2163, S(W[525]))) && ((num(idx(get(H_2161, W[804], &C[1227]), 2)) > (-0.2f))))) { float w_2170 = 0.62f; (void)w_2170;
float d_2171 = ((0.75f * num(l_2165)) + 0.1f); (void)d_2171;
V o_2172 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-w_2170)), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N(w_2170), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N((w_2170 * 0.8f)), N(((float)((-1)) - (d_2171 * 0.5f))), N(0.85f) }), 3), js_arr(Vs({ N((float)(0)), N(((-1.05f) - d_2171)), N(0.95f) }), 3), js_arr(Vs({ N(((-w_2170) * 0.8f)), N(((float)((-1)) - (d_2171 * 0.5f))), N(0.85f) }), 3) }), 5), W[268], M_map, 1, Vs({ js_fn(w311, Vs({ H_2161 }), 1) })); (void)o_2172;
(void)b245(b269(o_2172, (float)(4)), c_2164, UNDEF); } }
if ((eq(kind_2163, S(W[523])))) { (void)b259(H_2161, N((float)(0)), N((-0.9f)), (float)(1), js_fn(w312, Vs({ l_2165, c_2164 }), 2), UNDEF); }
if ((((eq(kind_2163, S(W[521]))) || (eq(kind_2163, S(W[524])))) || (eq(kind_2163, S(W[525]))))) { (void)b259(H_2161, N((float)(0)), N((-0.37f)), (float)(1), js_fn(w313, Vs({ l_2165, c_2164 }), 2), UNDEF); }
if ((eq(kind_2163, S(W[522])))) { (void)b259(H_2161, N((float)(0)), N((-0.36f)), (float)(1), js_fn(w314, Vs({ c_2164, l_2165 }), 2), UNDEF); }
if ((eq(kind_2163, S(W[526])))) { { V l_3001 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3001.t != T_OBJ || l_3001.o->kind != K_ARR) js_bad("for of"); else for (int i_3002 = 0; i_3002 < l_3001.o->n; i_3002++) { V m_2177 = l_3001.o->v[i_3002]; (void)m_2177; { V o_2178 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.99f), N(0.15f) }), 2), js_arr(Vs({ N(0.99f), N(((-0.1f) - (0.3f * num(l_2165)))) }), 2), js_arr(Vs({ N(0.86f), N(((-0.12f) - (0.3f * num(l_2165)))) }), 2), js_arr(Vs({ N(0.83f), N(0.1f) }), 2) }), 4), W[268], M_map, 1, Vs({ js_fn(w315, Vs({ H_2161, m_2177 }), 2) })); (void)o_2178;
if (((num(idx(idx(o_2178, 0), 2)) > (-0.25f)))) { (void)b245(js_mcall(o_2178, W[268], M_map, 1, Vs({ js_fn(w316, Vs({ H_2161 }), 1) })), c_2164, N((0.05f * num(get(H_2161, W[853], &C[1230]))))); } } } } }
return UNDEF;
}
static V w307(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b307((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ear, avatar-draw.js:170 */
static V b317(V B_2183, V H_2184, float m_2185, V near_2186) {
V q_2187 = js_mcall(H_2184, W[855], M_none, 3, Vs({ N((m_2185 * 1.03f)), N((-0.03f)), N((-0.04f)) })); (void)q_2187;
V kind_2188 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2183, W[786], &C[1231]), S(W[162]) })); (void)kind_2188;
if ((!eq(B((num(idx(q_2187, 2)) >= 0.15f)), near_2186))) { return UNDEF; }
float s_2189 = (num(b279(num(get(get(get(B_2183, W[786], &C[1232]), W[162], &C[1233]), W[24], &C[1234])))) * 0.22f); (void)s_2189;
V c_2190 = b240(idx(get(get(P_1640, W[647], &C[1235]), W[468], &C[1236]), get(get(get(B_2183, W[786], &C[1237]), W[329], &C[1238]), W[328], &C[1239])), N((tru(near_2186) ? 0.1f : 0.05f))); (void)c_2190;
V o_2191 = js_mcall(H_2184, W[854], M_none, 2, Vs({ idx(q_2187, 0), idx(q_2187, 1) })); (void)o_2191;
V w_2192 = js_call(mix_1649, 3, Vs({ N(0.72f), N((float)(1)), N(fabsf(num(idx(get(H_2184, W[804], &C[1240]), 0)))) })); (void)w_2192;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(o_2191, 0), idx(o_2191, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ get(H_2184, W[852], &C[1241]) }));
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ N((s_2189 * num(get(H_2184, W[853], &C[1242])))), N((s_2189 * num(get(H_2184, W[853], &C[1243])))) }));
if ((eq(kind_2188, S(W[397])))) { int d_2193 = (((num(idx(q_2187, 0)) >= (float)(0))) ? 1 : (-1)); (void)d_2193;
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N(((float)((-d_2193)) * 0.5f)), N(0.8f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2193) * 1.2f)), N(0.6f), N(((float)(d_2193) * 1.7f)), N((-1.7f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2193) * 0.1f)), N((-1.1f)), N(((float)((-d_2193)) * 0.6f)), N((-0.6f)) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], c_2190, &C[1244]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); } else { (void)b247(N((float)(0)), N((float)(0)), w_2192, N(1.12f), N((float)(0)), c_2190); }
if (tru(near_2186)) { (void)b247(N((float)(0)), N((float)(0)), N((num(w_2192) * 0.5f)), N(0.6f), N((float)(0)), b240(c_2190, N(0.18f))); }
if ((eq(kind_2188, S(W[538])))) { (void)b246(N((float)(0)), N(1.25f), N(0.34f), S(W[894])); }
if ((eq(kind_2188, S(W[539])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[227], M_arc, 5, Vs({ N((float)(0)), N(1.9f), N(0.8f), N((float)(0)), N(TAU_1652) }));
set(g_1664, W[232], val(0.24f), &C[1245]);
set(g_1664, W[234], S(W[894]), &C[1246]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); }
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w317(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b317((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:174 */
static V b319(V *E) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.55f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.95f), N((-0.55f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(0.95f), N(0.95f), N((float)(0)), N(0.95f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((-0.95f)), N(0.95f), N((-0.95f)), N((-0.55f)) }));
set(g_1664, W[233], E[0], &C[1255]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w319(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b319(E)); }
/* a function, avatar-draw.js:175 */
static V b320(V *E, V p_3005) {
V a_2210 = idx(p_3005, 0); (void)a_2210; V y_2211 = idx(p_3005, 1); (void)y_2211; return js_mcall(E[0], W[855], M_none, 3, Vs({ N((sinf(num(a_2210)) * 1.04f)), y_2211, N((cosf(num(a_2210)) * 1.04f)) }));
}
static V w320(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b320(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static bool b321(V q_2212) {
return ((num(idx(q_2212, 2)) > (-0.05f)));
}
static V w321(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b321((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static V b322(V *E, V q_2213) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2213, 0), idx(q_2213, 1) }));
}
static V w322(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b322(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:176 */
static V b323(V *E) {
bool dark_2215 = (((eq(E[0], S(W[541]))) || (eq(E[0], S(W[491])))) || (eq(E[0], S(W[493])))); (void)dark_2215;
if ((eq(E[0], S(W[483])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[258], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.8f)), N(1.9f), N(1.6f), N(0.3f) })); } else { if ((eq(E[0], S(W[542])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N(((-num(E[1])) * 0.9f)), N((-0.35f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 0.2f)), N((-0.85f)), N((num(E[1]) * 1.35f)), N((-1.05f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 1.1f)), N(0.75f), N((float)(0)), N(0.8f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(((-num(E[1])) * 0.95f)), N(0.75f), N(((-num(E[1])) * 0.9f)), N((-0.35f)) })); } else { if ((eq(E[0], S(W[543])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[227], M_arc, 5, Vs({ N((float)(0)), N(0.05f), N(0.92f), N((float)(0)), N(PI_1651) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr); } else { if ((eq(E[0], S(W[541])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((float)((-1))), N((-0.6f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((float)(1)), N((-0.6f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(1.1f), N(0.85f), N((float)(0)), N(0.85f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((-1.1f)), N(0.85f), N((float)((-1))), N((-0.6f)) })); } else { if ((eq(E[0], S(W[491])))) { (void)b300(1.35f, 0.55f); } else { if ((eq(E[0], S(W[493])))) { (void)b301(1.25f); } else { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[227], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(0.95f), N((float)(0)), N(TAU_1652) })); } } } } } }
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], ((dark_2215) ? E[2] : E[3]), &C[1260]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
set(g_1664, W[232], val(0.17f), &C[1261]);
set(g_1664, W[234], E[2], &C[1262]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr);
if ((dark_2215)) { (void)b299(S(W[896]), N(0.12f), js_arr(Vs({ N((-0.5f)), N(0.1f), N((-0.1f)), N((-0.35f)) }), 4)); }
return UNDEF;
}
static V w323(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b323(E)); }
/* glasses, avatar-draw.js:173 */
static V b318(V B_2194, V H_2195) {
V kind_2196 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2194, W[786], &C[1247]), S(W[345]) })); (void)kind_2196;
if ((eq(kind_2196, S(W[344])))) { return UNDEF; }
V c_2197 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2194, W[786], &C[1248]), S(W[345]) })); (void)c_2197;
V s_2198 = js_call(mix_1649, 3, Vs({ N(0.78f), N(1.25f), get(get(get(B_2194, W[786], &C[1249]), W[345], &C[1250]), W[24], &C[1251]) })); (void)s_2198;
float X_2199 = (0.4f * num(js_call(mix_1649, 3, Vs({ N(0.86f), N(1.16f), get(get(get(B_2194, W[786], &C[1252]), W[244], &C[1253]), W[28], &C[1254]) })))); (void)X_2199;
V glass_2200 = S(W[895]); (void)glass_2200;
if ((eq(kind_2196, S(W[547])))) { (void)b259(H_2195, N((-X_2199)), N(0.06f), (0.4f * num(s_2198)), js_fn(w319, Vs({ c_2197 }), 1), UNDEF);
V o_2201 = js_arr(nullptr, 0); (void)o_2201;
{ int i_2202 = 0; (void)i_2202; for (; ((i_2202 <= 14)); i_2202++) { V a_2203 = js_call(mix_1649, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2202) / (float)(14))) })); (void)a_2203;
V q_2204 = js_mcall(H_2195, W[855], M_none, 3, Vs({ N((sinf(num(a_2203)) * 1.02f)), N((0.22f + ((0.22f * num(a_2203)) / 1.5f))), N((cosf(num(a_2203)) * 1.f)) })); (void)q_2204;
if (((num(idx(q_2204, 2)) > (float)(0)))) { (void)js_mcall(o_2201, W[239], M_push, 1, Vs({ js_mcall(H_2195, W[854], M_none, 2, Vs({ idx(q_2204, 0), idx(q_2204, 1) })) })); } } }
(void)b244(o_2201, N((0.06f * num(get(H_2195, W[853], &C[1256])))), c_2197, UNDEF);
return UNDEF; }
if (((eq(kind_2196, S(W[545]))) || (eq(kind_2196, S(W[546]))))) { V o_2205 = js_arr(nullptr, 0); (void)o_2205;
{ int i_2207 = 0; (void)i_2207; for (; ((i_2207 <= 10)); i_2207++) { V a_2208 = js_call(mix_1649, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2207) / (float)(10))) })); (void)a_2208;
(void)js_mcall(o_2205, W[239], M_push, 1, Vs({ js_arr(Vs({ a_2208, N(((0.3f * num(s_2198)) + 0.06f)) }), 2) })); } }
{ int i_2209 = 10; (void)i_2209; for (; ((i_2209 >= 0)); i_2209--) { (void)js_mcall(o_2205, W[239], M_push, 1, Vs({ js_arr(Vs({ js_call(mix_1649, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2209) / (float)(10))) })), N(((((-0.24f) * num(s_2198)) + 0.06f) + (0.1f * expf(((-powr((float)((i_2209 - 5)), (float)(2))) / (float)(2)))))) }), 2) })); } }
V p_2206 = js_mcall(js_mcall(js_mcall(o_2205, W[268], M_map, 1, Vs({ js_fn(w320, Vs({ H_2195 }), 1) })), W[272], M_filter, 1, Vs({ js_fn(w321, nullptr, 0) })), W[268], M_map, 1, Vs({ js_fn(w322, Vs({ H_2195 }), 1) })); (void)p_2206;
if ((eq(kind_2196, S(W[546])))) { (void)b245(p_2206, c_2197, N((0.16f * num(get(H_2195, W[853], &C[1257])))));
(void)b245(p_2206, b237(c_2197, S(W[425]), N(0.75f)), N((0.01f * num(get(H_2195, W[853], &C[1258]))))); } else { (void)b245(p_2206, c_2197, N((0.04f * num(get(H_2195, W[853], &C[1259]))))); }
return UNDEF; }
{ V l_3006 = ((eq(kind_2196, S(W[544]))) ? js_arr(Vs({ N((float)(1)) }), 1) : js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2)); if (l_3006.t != T_OBJ || l_3006.o->kind != K_ARR) js_bad("for of"); else for (int i_3007 = 0; i_3007 < l_3006.o->n; i_3007++) { V m_2214 = l_3006.o->v[i_3007]; (void)m_2214; { (void)b259(H_2195, N((num(m_2214) * X_2199)), N(0.06f), (0.4f * num(s_2198)), js_fn(w323, Vs({ kind_2196, m_2214, c_2197, glass_2200 }), 4), UNDEF); } } }
if ((eq(kind_2196, S(W[544])))) { V p_2216 = js_arr(Vs({ js_mcall(H_2195, W[856], M_none, 3, Vs({ N((X_2199 + (0.36f * num(s_2198)))), N((-0.05f)), N(0.85f) })), js_mcall(H_2195, W[856], M_none, 3, Vs({ N((X_2199 + 0.5f)), N((-0.5f)), N(0.7f) })), js_mcall(H_2195, W[856], M_none, 3, Vs({ N((X_2199 + 0.45f)), N((-1.05f)), N(0.5f) })) }), 3); (void)p_2216;
if (((num(idx(get(H_2195, W[804], &C[1263]), 2)) > 0.1f))) { (void)b244(p_2216, N((0.035f * num(get(H_2195, W[853], &C[1264])))), c_2197, UNDEF); }
return UNDEF; }
if (((num(idx(get(H_2195, W[804], &C[1265]), 2)) > 0.1f))) { (void)b244(js_arr(Vs({ js_mcall(H_2195, W[856], M_none, 3, Vs({ N(((-X_2199) + (0.37f * num(s_2198)))), N(0.1f), N(0.96f) })), js_mcall(H_2195, W[856], M_none, 3, Vs({ N((float)(0)), N(0.15f), N(1.02f) })), js_mcall(H_2195, W[856], M_none, 3, Vs({ N((X_2199 - (0.37f * num(s_2198)))), N(0.1f), N(0.96f) })) }), 3), N((0.075f * num(get(H_2195, W[853], &C[1266])))), c_2197, UNDEF); }
{ V l_3009 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3009.t != T_OBJ || l_3009.o->kind != K_ARR) js_bad("for of"); else for (int i_3010 = 0; i_3010 < l_3009.o->n; i_3010++) { V m_2217 = l_3009.o->v[i_3010]; (void)m_2217; { V a_2218 = js_mcall(H_2195, W[855], M_none, 3, Vs({ N((num(m_2217) * (X_2199 + (0.37f * num(s_2198))))), N(0.12f), N(0.8f) })); (void)a_2218;
V b_2219 = js_mcall(H_2195, W[855], M_none, 3, Vs({ N((num(m_2217) * 1.02f)), N(0.06f), N((float)(0)) })); (void)b_2219;
if ((((num(idx(a_2218, 2)) > 0.1f)) || ((num(idx(b_2219, 2)) > 0.2f)))) { V p_2220 = js_mcall(H_2195, W[854], M_none, 2, Vs({ idx(a_2218, 0), idx(a_2218, 1) })); (void)p_2220;
V q_2221 = js_mcall(H_2195, W[854], M_none, 2, Vs({ idx(b_2219, 0), idx(b_2219, 1) })); (void)q_2221;
if (((num(idx(a_2218, 2)) > (-0.2f)))) { (void)b244(js_arr(Vs({ p_2220, q_2221 }), 2), N((0.07f * num(get(H_2195, W[853], &C[1267])))), c_2197, UNDEF); } } } } }
return UNDEF;
}
static V w318(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b318((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:185 */
static V b325(V *E) {
if ((eq(E[0], S(W[530])))) { (void)b247(N((float)(0)), N((float)(0)), N(0.95f), N(0.62f), N((float)(0)), b237(E[1], E[2], N(0.5f))); }
if ((eq(E[0], S(W[531])))) { { V l_3015 = js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.2f)) }), 2), js_arr(Vs({ N((-0.1f)), N((-0.35f)) }), 2), js_arr(Vs({ N(0.4f), N((-0.1f)) }), 2), js_arr(Vs({ N((-0.3f)), N(0.25f) }), 2), js_arr(Vs({ N(0.2f), N(0.35f) }), 2) }), 5); if (l_3015.t != T_OBJ || l_3015.o->kind != K_ARR) js_bad("for of"); else for (int i_3016 = 0; i_3016 < l_3015.o->n; i_3016++) { V t_3017 = l_3015.o->v[i_3016]; V x_2230 = idx(t_3017, 0); (void)x_2230; V y_2231 = idx(t_3017, 1); (void)y_2231; { (void)b246(N((num(E[3]) * num(x_2230))), y_2231, N(0.12f), E[4]); } } } }
if ((eq(E[0], S(W[533])))) { (void)b299(E[2], N(0.34f), js_arr(Vs({ N((-0.9f)), N((-0.2f)), N(0.9f), N((-0.2f)) }), 4));
(void)b299(E[2], N(0.34f), js_arr(Vs({ N((-0.8f)), N(0.4f), N(0.8f), N(0.4f) }), 4)); }
if ((eq(E[0], S(W[491])))) { (void)b300((float)(1), 0.45f);
set(g_1664, W[233], E[2], &C[1273]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); }
if ((eq(E[0], S(W[535])))) { { V l_3018 = js_arr(Vs({ N((-0.4f)), N(0.1f), N(0.6f) }), 3); if (l_3018.t != T_OBJ || l_3018.o->kind != K_ARR) js_bad("for of"); else for (int i_3019 = 0; i_3019 < l_3018.o->n; i_3019++) { V y_2232 = l_3018.o->v[i_3019]; (void)y_2232; { (void)b299(E[4], N(0.13f), js_arr(Vs({ N(((-num(E[3])) * 0.3f)), N((0.1f + (num(y_2232) * 0.3f))), N((num(E[3]) * 1.4f)), y_2232 }), 4)); } } } }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[532]))))) { (void)b246(N((-0.5f)), N(0.75f), N(0.2f), E[4]); }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[534]))))) { (void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ N((-0.5f)) }));
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[258], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.34f)), N(1.9f), N(0.68f), N(0.34f) }));
set(g_1664, W[233], S(W[899]), &C[1274]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
set(g_1664, W[233], E[2], &C[1275]);
(void)js_mcall(g_1664, W[249], M_fillRect, 4, Vs({ N((-0.32f)), N((-0.34f)), N(0.64f), N(0.68f) }));
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr); }
if ((((num(E[3]) < (float)(0))) && (eq(E[0], S(W[536]))))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N(0.3f), N((-0.6f)) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N((float)(1)), N(0.4f), N(0.7f), N(0.8f), N(0.3f), N(0.8f) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N((-0.1f)), N(0.8f), N((-0.4f)), N(0.4f), N(0.3f), N((-0.6f)) }));
set(g_1664, W[233], S(W[460]), &C[1276]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); }
return UNDEF;
}
static V w325(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b325(E)); }
/* marks, avatar-draw.js:183 */
static V b324(V B_2222, V H_2223, V skin_2224) {
V kind_2225 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2222, W[786], &C[1268]), S(W[359]) })); (void)kind_2225;
if ((eq(kind_2225, S(W[344])))) { return UNDEF; }
V c_2226 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2222, W[786], &C[1269]), S(W[359]) })); (void)c_2226;
V s_2227 = b279(num(get(get(get(B_2222, W[786], &C[1270]), W[359], &C[1271]), W[24], &C[1272]))); (void)s_2227;
V ink_2228 = (((b239(skin_2224) < 0.3f)) ? b237(skin_2224, S(W[897]), N(0.6f)) : b237(skin_2224, S(W[898]), N(0.55f))); (void)ink_2228;
{ V l_3012 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3012.t != T_OBJ || l_3012.o->kind != K_ARR) js_bad("for of"); else for (int i_3013 = 0; i_3013 < l_3012.o->n; i_3013++) { V m_2229 = l_3012.o->v[i_3013]; (void)m_2229; { (void)b259(H_2223, N((num(m_2229) * 0.58f)), N((-0.24f)), (0.2f * num(s_2227)), js_fn(w325, Vs({ kind_2225, skin_2224, c_2226, m_2229, ink_2228 }), 5), UNDEF); } } }
return UNDEF;
}
static V w324(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b324((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b327(V *E, V b_2239) {
return b324(b_2239, E[0], E[1]);
}
static V w327(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b327(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b328(V *E, V b_2240) {
return b307(b_2240, E[0], UNDEF);
}
static V w328(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b328(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:193 */
static V b330(V *E) {
return b305(js_mcall(P_1640, W[23], M_none, 2, Vs({ get(E[0], W[786], &C[1288]), S(W[79]) })), E[1], E[2], num(get(get(E[3], W[215], &C[1289]), W[104], &C[1290])));
}
static V w330(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b330(E)); }
/* a function, avatar-draw.js:193 */
static V b329(V *E, V b_2241) {
V c_2242 = ({ auto t_3021 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2241, W[786], &C[1284]), S(W[79]) })); tru(t_3021) ? t_3021 : E[0]; }); (void)c_2242;
(void)b259(E[1], N((float)(0)), N((-0.56f)), (0.36f * num(js_call(mix_1649, 3, Vs({ N(0.66f), N(1.4f), get(get(get(b_2241, W[786], &C[1285]), W[79], &C[1286]), W[24], &C[1287]) })))), js_fn(w330, Vs({ b_2241, c_2242, E[0], E[2] }), 4), UNDEF);
return UNDEF;
}
static V w329(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b329(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:194 */
static V b332(V *E) {
return ({ auto a_3027 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(E[0], W[786], &C[1297]), S(W[244]) })); auto a_3028 = E[1]; auto a_3029 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(E[0], W[786], &C[1298]), S(W[244]) })); auto a_3030 = E[2]; auto a_3031 = mx(num(get(get(E[3], W[215], &C[1299]), W[223], &C[1300])), num(({ auto t_3025 = get(E[3], W[900], &C[1301]); tru(t_3025) ? t_3025 : N((float)(0)); }))); auto a_3032 = ({ auto t_3026 = get(E[3], W[105], &C[1302]); tru(t_3026) ? t_3026 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); b302(a_3027, a_3028, a_3029, a_3030, a_3031, a_3032); });
}
static V w332(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b332(E)); }
/* a function, avatar-draw.js:194 */
static V b331(V *E, V b_2243) {
float X_2244 = (0.4f * num(js_call(mix_1649, 3, Vs({ N(0.78f), N(1.24f), get(get(get(b_2243, W[786], &C[1291]), W[244], &C[1292]), W[28], &C[1293]) })))); (void)X_2244;
float s_2245 = (0.285f * num(js_call(mix_1649, 3, Vs({ N(0.68f), N(1.36f), get(get(get(b_2243, W[786], &C[1294]), W[244], &C[1295]), W[24], &C[1296]) })))); (void)s_2245;
{ V l_3022 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3022.t != T_OBJ || l_3022.o->kind != K_ARR) js_bad("for of"); else for (int i_3023 = 0; i_3023 < l_3022.o->n; i_3023++) { V m_2246 = l_3022.o->v[i_3023]; (void)m_2246; { (void)b259(E[0], N((num(m_2246) * X_2244)), N(0.06f), s_2245, js_fn(w332, Vs({ b_2243, m_2246, E[1], E[2] }), 4), UNDEF); } } }
return UNDEF;
}
static V w331(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b331(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:195 */
static V b334(V *E) {
return b303(E[0], E[1], E[2].o->v[0]);
}
static V w334(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b334(E)); }
/* a function, avatar-draw.js:195 */
static V b333(V *E, V b_2247) {
V kind_2248 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2247, W[786], &C[1303]), S(W[339]) })); (void)kind_2248;
Obj *c_2249 = box(js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2247, W[786], &C[1304]), S(W[339]) })));
if (((fabsf((b239(c_2249->v[0]) - b239(E[0]))) < 0.1f))) { bset(c_2249, b237(c_2249->v[0], ((tru(E[1])) ? PALE_1656 : DARK_1654), N(0.4f))); }
float up_2250 = ((0.44f + (0.1f * (num(get(get(get(b_2247, W[786], &C[1305]), W[244], &C[1306]), W[24], &C[1307])) - 0.5f))) + (0.1f * num(get(get(E[2], W[215], &C[1308]), W[104], &C[1309])))); (void)up_2250;
float X_2251 = (0.42f * num(js_call(mix_1649, 3, Vs({ N(0.86f), N(1.16f), get(get(get(b_2247, W[786], &C[1310]), W[244], &C[1311]), W[28], &C[1312]) })))); (void)X_2251;
{ V l_3033 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3033.t != T_OBJ || l_3033.o->kind != K_ARR) js_bad("for of"); else for (int i_3034 = 0; i_3034 < l_3033.o->n; i_3034++) { V m_2252 = l_3033.o->v[i_3034]; (void)m_2252; { (void)b259(E[3], N((num(m_2252) * X_2251)), N(up_2250), (0.27f * num(js_call(mix_1649, 3, Vs({ N(0.7f), N(1.35f), get(get(get(b_2247, W[786], &C[1313]), W[339], &C[1314]), W[24], &C[1315]) })))), js_fn(w334, Vs({ kind_2248, m_2252, O(c_2249) }), 3), UNDEF); } } }
return UNDEF;
}
static V w333(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b333(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:196 */
static V b336(V *E) {
return ({ auto a_3036 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(E[0], W[786], &C[1319]), S(W[80]) })); auto a_3037 = E[1]; auto a_3038 = b240(E[1], N(0.45f)); b304(a_3036, a_3037, a_3038); });
}
static V w336(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b336(E)); }
/* a function, avatar-draw.js:196 */
static V b335(V *E, V b_2253) {
V c_2254 = ((tru(E[0])) ? b237(E[1], S(W[897]), N(0.4f)) : b240(E[1], N(0.3f))); (void)c_2254;
(void)b259(E[2], N((float)(0)), N((-0.22f)), num(b279(num(get(get(get(b_2253, W[786], &C[1316]), W[80], &C[1317]), W[24], &C[1318])))), js_fn(w336, Vs({ b_2253, c_2254 }), 2), N(1.06f));
return UNDEF;
}
static V w335(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b335(E, (n > 0 ? A[0] : UNDEF))); }
/* face, avatar-draw.js:190 */
static V b326(V B_2233, V L_2234) {
V H_2235 = get(B_2233, W[482], &C[1277]); (void)H_2235;
V skin_2236 = idx(get(get(P_1640, W[647], &C[1278]), W[468], &C[1279]), get(get(get(B_2233, W[786], &C[1280]), W[329], &C[1281]), W[328], &C[1282])); (void)skin_2236;
bool dark_2237 = (b239(skin_2236) < 0.3f); (void)dark_2237;
V ink_2238 = ((dark_2237) ? b237(skin_2236, S(W[897]), N(0.62f)) : b237(skin_2236, S(W[898]), N(0.62f))); (void)ink_2238;
if (((num(idx(get(H_2235, W[804], &C[1283]), 2)) < (-0.45f)))) { return UNDEF; }
(void)js_call(L_2234, 2, Vs({ S(W[359]), js_fn(w327, Vs({ H_2235, skin_2236 }), 2) }));
(void)js_call(L_2234, 2, Vs({ S(W[343]), js_fn(w328, Vs({ H_2235 }), 1) }));
(void)js_call(L_2234, 2, Vs({ S(W[79]), js_fn(w329, Vs({ ink_2238, H_2235, B_2233 }), 3) }));
(void)js_call(L_2234, 2, Vs({ S(W[244]), js_fn(w331, Vs({ H_2235, skin_2236, B_2233 }), 3) }));
(void)js_call(L_2234, 2, Vs({ S(W[339]), js_fn(w333, Vs({ skin_2236, val(dark_2237), B_2233, H_2235 }), 4) }));
(void)js_call(L_2234, 2, Vs({ S(W[80]), js_fn(w335, Vs({ val(dark_2237), skin_2236, H_2235 }), 3) }));
return UNDEF;
}
static V w326(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b326((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cup, avatar-draw.js:202 */
static V b338(V *E, float m_2266, float x_2267, float w_2268, float h_2269, float d_2270, V col_2271, float round_2272) {
V q_2273 = js_mcall(E[0], W[855], M_none, 3, Vs({ N((m_2266 * x_2267)), N((-0.04f)), N((float)(0)) })); (void)q_2273;
V o_2274 = js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2273, 0), idx(q_2273, 1) })); (void)o_2274;
float W_2275 = (((w_2268 * fabsf(num(idx(get(E[0], W[94], &C[1328]), 0)))) + (d_2270 * fabsf(num(idx(get(E[0], W[804], &C[1329]), 0))))) * num(get(E[0], W[853], &C[1330]))); (void)W_2275;
float T_2276 = (h_2269 * num(get(E[0], W[853], &C[1331]))); (void)T_2276;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(o_2274, 0), idx(o_2274, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ get(E[0], W[852], &C[1332]) }));
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[258], M_roundRect, 5, Vs({ N(((-W_2275) / (float)(2))), N(((-T_2276) / (float)(2))), N(W_2275), N(T_2276), N(((mn(W_2275, T_2276) / (float)(2)) * round_2272)) }));
set(g_1664, W[233], col_2271, &C[1333]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w338(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b338(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* a function, avatar-draw.js:205 */
static V b339(V *E, V p_3045) {
V x_2292 = idx(p_3045, 0); (void)x_2292; V y_2293 = idx(p_3045, 1); (void)y_2293; V q_2294 = js_mcall(E[0], W[855], M_none, 3, Vs({ N((num(E[1]) * num(x_2292))), y_2293, N((float)(0)) })); (void)q_2294;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2294, 0), idx(q_2294, 1) }));
return UNDEF;
}
static V w339(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b339(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:205 */
static V b340(V *E, V p_3046) {
V x_2295 = idx(p_3046, 0); (void)x_2295; V y_2296 = idx(p_3046, 1); (void)y_2296; V q_2297 = js_mcall(E[0], W[855], M_none, 3, Vs({ N((num(E[1]) * num(x_2295))), y_2296, N(0.05f) })); (void)q_2297;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2297, 0), idx(q_2297, 1) }));
return UNDEF;
}
static V w340(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b340(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b341(V *E, V t_2303) {
return ({ V t_3050 = E[0]; V t_3051 = ({ V t_3052 = js_arr(nullptr, 0); js_push_all(t_3052, t_2303); t_3052; }); js_mcall(t_3050, W[855], M_none, t_3051.o->n, t_3051.o->v); });
}
static V w341(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b341(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b342(V *E, V t_2305) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(t_2305, 0), idx(t_2305, 1) }));
}
static V w342(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b342(E, (n > 0 ? A[0] : UNDEF))); }
/* phones, avatar-draw.js:200 */
static V b337(V B_2255, V H_2256, V back_2257) {
V kind_2258 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2255, W[786], &C[1320]), S(W[346]) })); (void)kind_2258;
if ((eq(kind_2258, S(W[344])))) { return UNDEF; }
V c_2259 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2255, W[786], &C[1321]), S(W[346]) })); (void)c_2259;
V s_2260 = b279(num(get(get(get(B_2255, W[786], &C[1322]), W[346], &C[1323]), W[24], &C[1324]))); (void)s_2260;
V hat_2261 = idx(HATS_1687, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2255, W[786], &C[1325]), S(W[160]) }))); (void)hat_2261;
V hair_2262 = idx(HAIR_1686, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2255, W[786], &C[1326]), S(W[161]) }))); (void)hair_2262;
float R_2263 = (tru(get(hair_2262, W[878], &C[1327])) ? 1.3f : 1.17f); (void)R_2263;
V soft_2264 = b240(c_2259, N(0.3f)); (void)soft_2264;
V cup_2265 = js_fn(w338, Vs({ H_2256 }), 1); (void)cup_2265;
if (((eq(kind_2258, S(W[549]))) || (eq(kind_2258, S(W[550]))))) { { V l_3039 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3039.t != T_OBJ || l_3039.o->kind != K_ARR) js_bad("for of"); else for (int i_3040 = 0; i_3040 < l_3039.o->n; i_3040++) { V m_2277 = l_3039.o->v[i_3040]; (void)m_2277; { V q_2278 = js_mcall(H_2256, W[855], M_none, 3, Vs({ N((num(m_2277) * 1.02f)), N((-0.06f)), N(0.06f) })); (void)q_2278;
if ((!eq(B((num(idx(q_2278, 2)) < (-0.12f))), back_2257))) { continue; }
V o_2279 = js_mcall(H_2256, W[854], M_none, 2, Vs({ idx(q_2278, 0), idx(q_2278, 1) })); (void)o_2279;
V e_2280 = js_mcall(H_2256, W[854], M_none, 2, Vs({ idx(q_2278, 0), N((num(idx(q_2278, 1)) - (0.3f * num(s_2260)))) })); (void)e_2280;
if ((eq(kind_2258, S(W[549])))) { (void)b244(js_arr(Vs({ o_2279, e_2280 }), 2), N(((0.11f * num(s_2260)) * num(get(H_2256, W[853], &C[1334])))), c_2259, UNDEF); }
(void)b246(idx(o_2279, 0), idx(o_2279, 1), N(((0.12f * num(s_2260)) * num(get(H_2256, W[853], &C[1335])))), c_2259); } } }
return UNDEF; }
if ((!tru(back_2257) && (!eq(kind_2258, S(W[883]))))) { V o_2281 = js_arr(nullptr, 0); (void)o_2281;
float sq_2282 = ((eq(kind_2258, S(W[483]))) ? 0.55f : (float)(1)); (void)sq_2282;
float w_2283 = ((((eq(kind_2258, S(W[510]))) ? 0.07f : ((eq(kind_2258, S(W[483]))) ? 0.1f : 0.13f)) * sqrtf(num(s_2260))) * num(get(H_2256, W[853], &C[1336]))); (void)w_2283;
{ int i_2284 = 0; (void)i_2284; for (; ((i_2284 <= 28)); i_2284++) { float a_2285 = (((float)(i_2284) / (float)(28)) * PI_1651); (void)a_2285;
float ca_2286 = cosf(a_2285); (void)ca_2286;
float sa_2287 = sinf(a_2285); (void)sa_2287;
V q_2288 = js_mcall(H_2256, W[855], M_none, 3, Vs({ N(((sgn(ca_2286) * powr(fabsf(ca_2286), sq_2282)) * R_2263)), N((powr(sa_2287, sq_2282) * (R_2263 + 0.02f))), N((float)(0)) })); (void)q_2288;
if (((eq(hat_2261, N((float)(1)))) && ((sa_2287 > 0.5f)))) { if (tru(js_len(o_2281))) { (void)b244(o_2281, N(w_2283), c_2259, UNDEF); }
js_set(o_2281, W[901], val(0), &C[1337]);
continue; }
(void)js_mcall(o_2281, W[239], M_push, 1, Vs({ js_mcall(H_2256, W[854], M_none, 2, Vs({ idx(q_2288, 0), idx(q_2288, 1) })) })); } }
(void)b244(o_2281, N(w_2283), c_2259, UNDEF);
if (((eq(kind_2258, S(W[552]))) && (!eq(hat_2261, N((float)(1)))))) { { V l_3042 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3042.t != T_OBJ || l_3042.o->kind != K_ARR) js_bad("for of"); else for (int i_3043 = 0; i_3043 < l_3042.o->n; i_3043++) { V m_2289 = l_3042.o->v[i_3043]; (void)m_2289; { V a_2290 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.28f), N(1.1f) }), 2), js_arr(Vs({ N(0.88f), N(0.78f) }), 2), js_arr(Vs({ N(0.86f), N(1.55f) }), 2) }), 3), W[268], M_map, 1, Vs({ js_fn(w339, Vs({ H_2256, m_2289 }), 2) })); (void)a_2290;
(void)b245(a_2290, c_2259, N((0.1f * num(get(H_2256, W[853], &C[1338])))));
V z_2291 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.45f), N(1.12f) }), 2), js_arr(Vs({ N(0.76f), N(0.96f) }), 2), js_arr(Vs({ N(0.76f), N(1.34f) }), 2) }), 3), W[268], M_map, 1, Vs({ js_fn(w340, Vs({ H_2256, m_2289 }), 2) })); (void)z_2291;
if (((num(idx(get(H_2256, W[804], &C[1339]), 2)) > (float)(0)))) { (void)b245(z_2291, b237(c_2259, S(W[465]), N(0.7f)), N((0.03f * num(get(H_2256, W[853], &C[1340]))))); } } } } } }
{ V l_3047 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3047.t != T_OBJ || l_3047.o->kind != K_ARR) js_bad("for of"); else for (int i_3048 = 0; i_3048 < l_3047.o->n; i_3048++) { V m_2298 = l_3047.o->v[i_3048]; (void)m_2298; { V z_2299 = idx(js_mcall(H_2256, W[855], M_none, 3, Vs({ N((num(m_2298) * 1.2f)), N((float)(0)), N((float)(0)) })), 2); (void)z_2299;
if ((!eq(B((num(z_2299) < (-0.25f))), back_2257))) { continue; }
if ((eq(kind_2258, S(W[510])))) { (void)js_call(cup_2265, 7, Vs({ m_2298, N(1.12f), N((0.2f * num(s_2260))), N((0.56f * num(s_2260))), N((0.56f * num(s_2260))), c_2259, N((float)(1)) }));
continue; }
float h_2300 = (0.92f * num(s_2260)); (void)h_2300;
bool sq_2301 = eq(kind_2258, S(W[483])); (void)sq_2301;
(void)js_call(cup_2265, 7, Vs({ m_2298, N(1.03f), N((0.13f * num(s_2260))), N((h_2300 * 0.84f)), N((0.66f * num(s_2260))), soft_2264, N((float)(1)) }));
(void)js_call(cup_2265, 7, Vs({ m_2298, N((1.24f + (0.05f * (num(s_2260) - (float)(1))))), N((0.3f * num(s_2260))), N(h_2300), N((0.78f * num(s_2260))), c_2259, N(((sq_2301) ? 0.5f : 0.95f)) }));
if (((num(z_2299) > 0.3f))) { (void)js_call(cup_2265, 7, Vs({ m_2298, N(1.24f), N(0.1f), N((h_2300 * 0.46f)), N((0.4f * num(s_2260))), soft_2264, N((float)(1)) })); } } } }
if (((eq(kind_2258, S(W[551]))) && !tru(back_2257))) { V p_2302 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.2f), N((-0.25f)), N(0.1f) }), 3), js_arr(Vs({ N(1.12f), N((-0.62f)), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N((-0.7f)), N(0.92f) }), 3) }), 3), W[268], M_map, 1, Vs({ js_fn(w341, Vs({ H_2256 }), 1) })); (void)p_2302;
if (((num(idx(idx(p_2302, 1), 2)) > (float)(0)))) { V q_2304 = js_mcall(p_2302, W[268], M_map, 1, Vs({ js_fn(w342, Vs({ H_2256 }), 1) })); (void)q_2304;
(void)b244(q_2304, N((0.07f * num(get(H_2256, W[853], &C[1341])))), c_2259, UNDEF);
(void)b246(idx(idx(q_2304, 2), 0), idx(idx(q_2304, 2), 1), N((0.12f * num(get(H_2256, W[853], &C[1342])))), c_2259); } }
return UNDEF;
}
static V w337(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b337((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* trim, avatar-draw.js:7 */
static V b242(V av_1751, V id_1752, V c_1753) {
return ({ auto t_3053 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ av_1751, id_1752 })); tru(t_3053) ? t_3053 : b241(c_1753); });
}
static V w242(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b242((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* Rr, avatar-draw.js:213 */
static V b344(V *E, float k_2323, V y_2324) {
return js_arr(Vs({ y_2324, N((k_2323 * num(E[0]))) }), 2);
}
static V w344(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b344(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b346(V *E) {
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ N((float)(1)), js_call(cl_1650, 3, Vs({ N(((float)(1) - (1.1f * num(idx(get(E[0], W[804], &C[1353]), 1))))), N(0.4f), N((float)(1)) })) }));
(void)b246(N((float)(0)), N((float)(0)), N((float)(1)), E[1]);
if (tru(E[2])) { (void)b246(N((float)(0)), N((float)(0)), N(0.9f), E[2]);
(void)b246(N((float)(0)), N((float)(0)), N(0.79f), E[1]);
(void)b245(HOME_1712, E[2], UNDEF); }
return UNDEF;
}
static V w346(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b346(E)); }
/* badge, avatar-draw.js:214 */
static V b345(V *E, V y_2325, V r_2326, V z0_2327, V col_2328, V hole_2329) {
return b259(E[0], N((float)(0)), y_2325, num(r_2326), js_fn(w346, Vs({ E[0], col_2328, hole_2329 }), 3), z0_2327);
}
static V w345(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b345(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b348(V *E, V p_3055) {
V a_2340 = idx(p_3055, 0); (void)a_2340; V r_2341 = idx(p_3055, 1); (void)r_2341; V y_2342 = idx(p_3055, 2); (void)y_2342; V q_2343 = js_mcall(E[0], W[855], M_none, 3, Vs({ N((sinf(num(a_2340)) * num(r_2341))), y_2342, N(((num(E[1]) * cosf(num(a_2340))) * num(r_2341))) })); (void)q_2343;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2343, 0), idx(q_2343, 1) }));
return UNDEF;
}
static V w348(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b348(E, (n > 0 ? A[0] : UNDEF))); }
/* peak, avatar-draw.js:214 */
static V b347(V *E, float m_2330, V col_2331) {
V o_2332 = js_arr(nullptr, 0); (void)o_2332;
int N_2333 = 14; (void)N_2333;
float a0_2334 = 1.12f; (void)a0_2334;
{ int i_2336 = 0; (void)i_2336; for (; ((i_2336 <= N_2333)); i_2336++) { V a_2337 = js_call(mix_1649, 3, Vs({ N((-a0_2334)), N(a0_2334), N(((float)(i_2336) / (float)(N_2333))) })); (void)a_2337;
(void)js_mcall(o_2332, W[239], M_push, 1, Vs({ js_arr(Vs({ a_2337, N((1.08f * num(E[0]))), N(((num(E[1]) + 0.06f) - (0.2f * powr((num(a_2337) / a0_2334), (float)(2))))) }), 3) })); } }
{ int i_2338 = N_2333; (void)i_2338; for (; ((i_2338 >= 0)); i_2338--) { V a_2339 = js_call(mix_1649, 3, Vs({ N((-a0_2334)), N(a0_2334), N(((float)(i_2338) / (float)(N_2333))) })); (void)a_2339;
(void)js_mcall(o_2332, W[239], M_push, 1, Vs({ js_arr(Vs({ a_2339, N(((1.1f + (0.8f * powr(cosf((((num(a_2339) / a0_2334) * PI_1651) / (float)(2))), 0.8f))) * num(E[0]))), N((((num(E[1]) + 0.02f) - (0.2f * powr((num(a_2339) / a0_2334), (float)(2)))) - (0.2f * cosf((((num(a_2339) / a0_2334) * PI_1651) / (float)(2)))))) }), 3) })); } }
V p_2335 = js_mcall(o_2332, W[268], M_map, 1, Vs({ js_fn(w348, Vs({ E[2], val(m_2330) }), 2) })); (void)p_2335;
(void)b245(p_2335, col_2331, N((0.07f * num(get(E[2], W[853], &C[1354])))));
return UNDEF;
}
static V w347(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b347(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* brim, avatar-draw.js:215 */
static V b349(V *E, V r_2344, V y_2345, V col_2346, float w_2347) {
V o_2348 = js_arr(nullptr, 0); (void)o_2348;
{ int i_2349 = 0; (void)i_2349; for (; ((i_2349 < 40)); i_2349++) { float a_2350 = (((float)(i_2349) / (float)(40)) * TAU_1652); (void)a_2350;
V q_2351 = js_mcall(E[0], W[855], M_none, 3, Vs({ N((sinf(a_2350) * num(js_call(r_2344, 1, Vs({ N(a_2350) }))))), js_call(y_2345, 1, Vs({ N(a_2350) })), N((cosf(a_2350) * num(js_call(r_2344, 1, Vs({ N(a_2350) }))))) })); (void)q_2351;
(void)js_mcall(o_2348, W[239], M_push, 1, Vs({ js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2351, 0), idx(q_2351, 1) })) })); } }
(void)b245(o_2348, col_2346, N((w_2347 * num(get(E[0], W[853], &C[1355])))));
return UNDEF;
}
static V w349(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b349(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : 0.1f))); }
/* dome, avatar-draw.js:216 */
static V b350(V *E, float h_2352, float r_2353) {
V o_2354 = js_arr(nullptr, 0); (void)o_2354;
{ int i_2355 = 0; (void)i_2355; for (; ((i_2355 <= 8)); i_2355++) { float a_2356 = ((((float)(i_2355) / (float)(8)) * PI_1651) / (float)(2)); (void)a_2356;
(void)js_mcall(o_2354, W[239], M_push, 1, Vs({ js_arr(Vs({ N((num(E[0]) + (sinf(a_2356) * h_2352))), N(((r_2353 * num(E[1])) * mx(0.04f, powr(cosf(a_2356), 0.75f)))) }), 2) })); } }
(void)b265(E[2], o_2354, E[3]);
return UNDEF;
}
static V w350(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b350(E, (n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 1.1f))); }
/* a function, avatar-draw.js:217 */
static V b351(V *E, V x_2361, V i_2362) {
V t_2363 = js_mcall(E[0], W[855], M_none, 3, Vs({ x_2361, js_add((num(E[1]) + 0.02f), idx(js_arr(Vs({ N((float)(0)), N(0.24f), N(0.32f), N(0.24f), N((float)(0)) }), 5), i_2362)), N((1.05f * num(E[2]))) })); (void)t_2363;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(t_2363, 0), idx(t_2363, 1) }));
return UNDEF;
}
static V w351(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b351(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:221 */
static float b352(V *E) {
return (1.62f * num(E[0]));
}
static V w352(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b352(E)); }
/* a function, avatar-draw.js:221 */
static float b353(V *E, float a_2366) {
return ((num(E[0]) + 0.02f) + (0.07f * cosf(((float)(2) * a_2366))));
}
static V w353(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b353(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b354(V *E, float a_2367) {
return ((1.72f + (0.1f * cosf(((float)(2) * a_2367)))) * num(E[0]));
}
static V w354(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b354(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b355(V *E, V a_2368) {
return ((num(E[0]) - 0.06f) + (0.42f * powr(sinf(num(a_2368)), (float)(2))));
}
static V w355(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b355(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:225 */
static V b356(V *E, V t_2372) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ N(((num(idx(t_2372, 0)) * num(E[1])) * (float)((tru(get(E[0], W[857], &C[1365])) ? (-1) : 1)))), N(((num(idx(t_2372, 1)) * num(E[1])) + 0.02f)) }));
}
static V w356(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b356(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b357(V *E, V t_2386) {
return ({ V t_3059 = E[0]; V t_3060 = ({ V t_3061 = js_arr(nullptr, 0); js_push_all(t_3061, t_2386); t_3061; }); js_mcall(t_3059, W[855], M_none, t_3060.o->n, t_3060.o->v); });
}
static V w357(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b357(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b358(V q_2387, V t_2388) {
return js_add(q_2387, idx(t_2388, 2));
}
static V w358(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b358((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static float b359(V a_2389, V b_2390) {
return (num(idx(a_2389, 0)) - num(idx(b_2390, 0)));
}
static V w359(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b359((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b361(V *E, V q_2393) {
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(q_2393, 0), idx(q_2393, 1) }));
}
static V w361(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b361(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b360(V *E, V p_3062) {
V front_2391 = idx(p_3062, 0); (void)front_2391; V f_2392 = idx(p_3062, 1); (void)f_2392; return b245(js_mcall(f_2392, W[268], M_map, 1, Vs({ js_fn(w361, Vs({ E[0] }), 1) })), (tru(front_2391) ? E[1] : E[2]), N((0.05f * num(get(E[0], W[853], &C[1367])))));
}
static V w360(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b360(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:227 */
static V b362(V *E) {
if ((tru(E[0]))) { (void)b300(1.3f, 0.45f);
set(g_1664, W[233], E[1], &C[1369]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); } else { (void)b246(N((float)(0)), N((float)(0)), N(0.9f), E[1]); }
return UNDEF;
}
static V w362(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b362(E)); }
/* a function, avatar-draw.js:231 */
static V b363(V *E, V t_2408) {
V p_2409 = js_mcall(E[0], W[855], M_none, 3, Vs({ N((num(E[1]) * num(idx(t_2408, 0)))), idx(t_2408, 1), idx(t_2408, 2) })); (void)p_2409;
return js_mcall(E[0], W[854], M_none, 2, Vs({ idx(p_2409, 0), idx(p_2409, 1) }));
return UNDEF;
}
static V w363(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b363(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:235 */
static V b364(V *E, V t_2428) {
return ({ V t_3085 = E[0]; V t_3086 = ({ V t_3087 = js_arr(nullptr, 0); js_push_all(t_3087, t_2428); t_3087; }); js_mcall(t_3085, W[854], M_none, t_3086.o->n, t_3086.o->v); });
}
static V w364(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b364(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:236 */
static V b365(V *E, V t_2432) {
return js_mcall(E[0], W[856], M_none, 3, Vs({ N(((num(E[1]) * num(idx(t_2432, 0))) * num(E[2]))), idx(t_2432, 1), idx(t_2432, 2) }));
}
static V w365(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b365(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static V b250(V *E, V j_1794) {
return js_add(idx(E[0], j_1794), ((num(idx(E[0], j_1794)) - (num(js_add(idx(E[1], j_1794), idx(E[2], j_1794))) / (float)(2))) * num(E[3])));
}
static V w250(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b250(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, avatar-draw.js:17 */
static V b249(V a_1787, V e_1788, V b_1789, float n_1790, float k_1791) {
V c_1792 = js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[268], M_map, 1, Vs({ js_fn(w250, Vs({ e_1788, a_1787, b_1789, val(k_1791) }), 4) })); (void)c_1792;
V o_1793 = js_arr(nullptr, 0); (void)o_1793;
{ int i_1795 = 0; (void)i_1795; for (; (((float)(i_1795) <= n_1790)); i_1795++) { float t_1796 = ((float)(i_1795) / n_1790); (void)t_1796;
float u_1797 = ((float)(1) - t_1796); (void)u_1797;
float k0_1798 = (u_1797 * u_1797); (void)k0_1798;
float k1_1799 = (((float)(2) * u_1797) * t_1796); (void)k1_1799;
float k2_1800 = (t_1796 * t_1796); (void)k2_1800;
(void)js_mcall(o_1793, W[239], M_push, 1, Vs({ js_arr(Vs({ N((((k0_1798 * num(idx(a_1787, 0))) + (k1_1799 * num(idx(c_1792, 0)))) + (k2_1800 * num(idx(b_1789, 0))))), N((((k0_1798 * num(idx(a_1787, 1))) + (k1_1799 * num(idx(c_1792, 1)))) + (k2_1800 * num(idx(b_1789, 1))))), N((((k0_1798 * num(idx(a_1787, 2))) + (k1_1799 * num(idx(c_1792, 2)))) + (k2_1800 * num(idx(b_1789, 2))))) }), 3) })); } }
return o_1793;
return UNDEF;
}
static V w249(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b249((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : (float)(10)), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : 0.8f))); }
/* a function, avatar-draw.js:237 */
static V b366(V a_2434) {
return b271(num(a_2434), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.42f) }), 2), js_arr(Vs({ N(0.75f), N(0.4f) }), 2), js_arr(Vs({ N(1.f), N((-0.35f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.6f)) }), 2) }), 4));
}
static V w366(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b366((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:238 */
static V b367(V *E, V p_3102) {
V x_2441 = idx(p_3102, 0); (void)x_2441; V y_2442 = idx(p_3102, 1); (void)y_2442; V w_2443 = idx(p_3102, 2); (void)w_2443; return js_mcall(E[0], W[855], M_none, 3, Vs({ N((num(x_2441) * num(E[1]))), N(((num(y_2442) * (0.6f + (0.4f * num(E[2])))) + 0.12f)), N((num(w_2443) * num(E[1]))) }));
}
static V w367(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b367(E, (n > 0 ? A[0] : UNDEF))); }
/* hat, avatar-draw.js:212 */
static V b343(V B_2306, V H_2307, V back_2308) {
V kind_2309 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2306, W[786], &C[1343]), S(W[160]) })); (void)kind_2309;
if ((eq(kind_2309, S(W[344])))) { return UNDEF; }
V c_2310 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2306, W[786], &C[1344]), S(W[160]) })); (void)c_2310;
V z_2311 = b242(get(B_2306, W[786], &C[1345]), S(W[160]), c_2310); (void)z_2311;
V s_2312 = js_call(mix_1649, 3, Vs({ N(0.9f), N(1.22f), get(get(get(B_2306, W[786], &C[1346]), W[160], &C[1347]), W[24], &C[1348]) })); (void)s_2312;
V tall_2313 = js_call(mix_1649, 3, Vs({ N(0.7f), N(1.45f), get(get(get(B_2306, W[786], &C[1349]), W[160], &C[1350]), W[24], &C[1351]) })); (void)tall_2313;
V band_2314 = ({ auto t_3054 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ get(B_2306, W[786], &C[1352]), S(W[160]) })); tru(t_3054) ? t_3054 : b240(c_2310, N(0.3f)); }); (void)band_2314;
float y0_2315 = 0.44f; (void)y0_2315;
V Rr_2316 = js_fn(w344, Vs({ s_2312 }), 1); (void)Rr_2316;
V badge_2317 = js_fn(w345, Vs({ H_2307 }), 1); (void)badge_2317;
V peak_2318 = js_fn(w347, Vs({ s_2312, val(y0_2315), H_2307 }), 3); (void)peak_2318;
V brim_2319 = js_fn(w349, Vs({ H_2307 }), 1); (void)brim_2319;
V dome_2320 = js_fn(w350, Vs({ val(y0_2315), s_2312, H_2307, c_2310 }), 4); (void)dome_2320;
int m_2321 = ((eq(kind_2309, S(W[555]))) ? (-1) : 1); (void)m_2321;
bool peakBack_2322 = (((float)(m_2321) * num(idx(get(H_2307, W[804], &C[1356]), 2))) < (-0.05f)); (void)peakBack_2322;
if (((js_retest("ap", kind_2309)) && (js_retest("Baseball|backwards", kind_2309)))) { V p_2357 = b237(c_2310, z_2311, N(0.28f)); (void)p_2357;
if (tru(back_2308)) { if ((peakBack_2322)) { (void)js_call(peak_2318, 2, Vs({ N((float)(m_2321)), p_2357 })); }
return UNDEF; }
(void)js_call(dome_2320, 1, Vs({ N(0.82f) }));
V top_2358 = js_mcall(H_2307, W[855], M_none, 3, Vs({ N((float)(0)), N((y0_2315 + 0.84f)), N((float)(0)) })); (void)top_2358;
V o_2359 = js_mcall(H_2307, W[854], M_none, 2, Vs({ idx(top_2358, 0), idx(top_2358, 1) })); (void)o_2359;
(void)b246(idx(o_2359, 0), idx(o_2359, 1), N((0.07f * num(get(H_2307, W[853], &C[1357])))), p_2357);
if (((m_2321 > 0))) { (void)js_call(badge_2317, 5, Vs({ N((y0_2315 + 0.445f)), N((0.23f * num(s_2312))), N(0.8f), z_2311, c_2310 })); } else { if (((num(idx(get(H_2307, W[804], &C[1358]), 2)) > (float)(0)))) { V q_2360 = js_mcall(js_arr(Vs({ N((-0.32f)), N((-0.2f)), N((float)(0)), N(0.2f), N(0.32f) }), 5), W[268], M_map, 1, Vs({ js_fn(w351, Vs({ H_2307, val(y0_2315), s_2312 }), 3) })); (void)q_2360;
(void)b245(q_2360, idx(get(get(P_1640, W[647], &C[1359]), W[468], &C[1360]), get(get(get(B_2306, W[786], &C[1361]), W[329], &C[1362]), W[328], &C[1363])), UNDEF); } }
if (!(peakBack_2322)) { (void)js_call(peak_2318, 2, Vs({ N((float)(m_2321)), p_2357 })); }
return UNDEF; }
if (tru(back_2308)) { if (((eq(kind_2309, S(W[565]))) || (eq(kind_2309, S(W[564]))))) { return UNDEF; }
return UNDEF; }
if ((eq(kind_2309, S(W[556])))) { (void)js_call(dome_2320, 2, Vs({ N((0.88f * num(tall_2313))), N(1.13f) }));
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.1f)), N((1.16f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.22f)), N((1.17f * num(s_2312))) }), 2) }), 2), band_2314);
V q_2364 = js_mcall(H_2307, W[855], M_none, 3, Vs({ N((float)(0)), N((y0_2315 + (0.98f * num(tall_2313)))), N((float)(0)) })); (void)q_2364;
V o_2365 = js_mcall(H_2307, W[854], M_none, 2, Vs({ idx(q_2364, 0), idx(q_2364, 1) })); (void)o_2365;
(void)b246(idx(o_2365, 0), idx(o_2365, 1), N(((0.22f * num(s_2312)) * num(get(H_2307, W[853], &C[1364])))), z_2311); }
if ((eq(kind_2309, S(W[557])))) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.02f)), N((1.62f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.05f)), N((1.62f * num(s_2312))) }), 2) }), 2), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(y0_2315), N((1.04f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + (1.15f * num(tall_2313)))), N((1.12f * num(s_2312))) }), 2) }), 2), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 + 0.06f)), N((1.05f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.3f)), N((1.06f * num(s_2312))) }), 2) }), 2), z_2311); }
if ((eq(kind_2309, S(W[558])))) { (void)js_call(brim_2319, 3, Vs({ js_fn(w352, Vs({ s_2312 }), 1), js_fn(w353, Vs({ val(y0_2315) }), 1), c_2310 }));
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(y0_2315), N((1.08f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + (0.6f * num(tall_2313)))), N((0.92f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + (0.76f * num(tall_2313)))), N((0.7f * num(s_2312))) }), 2) }), 3), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 + 0.05f)), N((1.08f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.26f)), N((1.03f * num(s_2312))) }), 2) }), 2), band_2314); }
if ((eq(kind_2309, S(W[559])))) { (void)js_call(brim_2319, 3, Vs({ js_fn(w354, Vs({ s_2312 }), 1), js_fn(w355, Vs({ val(y0_2315) }), 1), c_2310 }));
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(y0_2315), N((1.06f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + (0.62f * num(tall_2313)))), N((0.9f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + (0.8f * num(tall_2313)))), N((0.6f * num(s_2312))) }), 2) }), 3), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 + 0.04f)), N((1.07f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.2f)), N((1.03f * num(s_2312))) }), 2) }), 2), band_2314); }
if ((eq(kind_2309, S(W[560])))) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(y0_2315), N((1.72f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.06f)), N((1.72f * num(s_2312))) }), 2) }), 2), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(y0_2315), N((1.04f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + (0.55f * num(tall_2313)))), N((1.02f * num(s_2312))) }), 2) }), 2), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 + 0.07f)), N((1.05f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.28f)), N((1.05f * num(s_2312))) }), 2) }), 2), z_2311); }
if ((eq(kind_2309, S(W[561])))) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 + 0.1f)), N((1.1f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + (0.72f * num(tall_2313)))), N((0.94f * num(s_2312))) }), 2) }), 2), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.2f)), N((1.42f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.16f)), N((1.1f * num(s_2312))) }), 2) }), 2), b237(c_2310, z_2311, N(0.14f))); }
if ((eq(kind_2309, S(W[562])))) { V q_2369 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-1.02f)), N(y0_2315) }), 2), js_arr(Vs({ N((-1.35f)), N((y0_2315 + 0.3f)) }), 2), js_arr(Vs({ N((-1.f)), N((y0_2315 + 0.72f)) }), 2), js_arr(Vs({ N((float)(0)), N((y0_2315 + 0.84f)) }), 2), js_arr(Vs({ N(1.1f), N((y0_2315 + 0.74f)) }), 2), js_arr(Vs({ N(1.62f), N((y0_2315 + 0.34f)) }), 2), js_arr(Vs({ N(1.45f), N((y0_2315 + 0.05f)) }), 2), js_arr(Vs({ N(0.9f), N((y0_2315 + 0.02f)) }), 2) }), 8), W[268], M_map, 1, Vs({ js_fn(w356, Vs({ H_2307, s_2312 }), 2) })); (void)q_2369;
(void)b245(b269(q_2369, (float)(4)), c_2310, UNDEF);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.06f)), N((1.07f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.08f)), N((1.07f * num(s_2312))) }), 2) }), 2), band_2314);
V a_2370 = js_mcall(H_2307, W[854], M_none, 2, Vs({ N(0.08f), N((y0_2315 + (0.84f * num(s_2312)))) })); (void)a_2370;
V b_2371 = js_mcall(H_2307, W[854], M_none, 2, Vs({ N(0.14f), N((y0_2315 + (1.f * num(s_2312)))) })); (void)b_2371;
(void)b244(js_arr(Vs({ a_2370, b_2371 }), 2), N((0.09f * num(get(H_2307, W[853], &C[1366])))), c_2310, UNDEF); }
if ((eq(kind_2309, S(W[563])))) { float r_2373 = (0.86f * num(s_2312)); (void)r_2373;
int N_2374 = 10; (void)N_2374;
float lo_2375 = (y0_2315 + 0.22f); (void)lo_2375;
V o_2376 = js_arr(nullptr, 0); (void)o_2376;
{ V l_3056 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3056.t != T_OBJ || l_3056.o->kind != K_ARR) js_bad("for of"); else for (int i_3057 = 0; i_3057 < l_3056.o->n; i_3057++) { V w_2377 = l_3056.o->v[i_3057]; (void)w_2377; { V p_2378 = js_arr(nullptr, 0); (void)p_2378;
{ int i_2381 = 0; (void)i_2381; for (; ((i_2381 <= N_2374)); i_2381++) { float a_2382 = ((((float)(i_2381) / (float)(N_2374)) * PI_1651) + (tru(w_2377) ? (float)(0) : PI_1651)); (void)a_2382;
float aa_2383 = (a_2382 - (PI_1651 / (float)(2))); (void)aa_2383;
(void)js_mcall(p_2378, W[239], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2383) * r_2373)), N(((lo_2375 + (0.32f * num(tall_2313))) + (tru((i_2381 % 2)) ? (0.34f * num(tall_2313)) : (float)(0)))), N((cosf(aa_2383) * r_2373)) }), 3) })); } }
{ int i_2384 = N_2374; (void)i_2384; for (; ((i_2384 >= 0)); i_2384--) { float aa_2385 = (((((float)(i_2384) / (float)(N_2374)) * PI_1651) + (tru(w_2377) ? (float)(0) : PI_1651)) - (PI_1651 / (float)(2))); (void)aa_2385;
(void)js_mcall(p_2378, W[239], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2385) * r_2373)), N(lo_2375), N((cosf(aa_2385) * r_2373)) }), 3) })); } }
V f_2379 = js_mcall(p_2378, W[268], M_map, 1, Vs({ js_fn(w357, Vs({ H_2307 }), 1) })); (void)f_2379;
bool front_2380 = (num(js_mcall(f_2379, W[902], M_reduce, 2, Vs({ js_fn(w358, nullptr, 0), N((float)(0)) }))) > (float)(0)); (void)front_2380;
(void)js_mcall(o_2376, W[239], M_push, 1, Vs({ js_arr(Vs({ B(front_2380), f_2379 }), 2) })); } } }
(void)js_mcall(js_mcall(o_2376, W[903], M_sort, 1, Vs({ js_fn(w359, nullptr, 0) })), W[224], M_forEach, 1, Vs({ js_fn(w360, Vs({ H_2307, c_2310, band_2314 }), 3) }));
{ V l_3063 = js_arr(Vs({ N((-0.95f)), N((float)(0)), N(0.95f) }), 3); if (l_3063.t != T_OBJ || l_3063.o->kind != K_ARR) js_bad("for of"); else for (int i_3064 = 0; i_3064 < l_3063.o->n; i_3064++) { V a_2394 = l_3063.o->v[i_3064]; (void)a_2394; { V q_2395 = js_mcall(H_2307, W[855], M_none, 3, Vs({ N((sinf(num(a_2394)) * r_2373)), N((lo_2375 + 0.16f)), N(((cosf(num(a_2394)) * r_2373) * 1.02f)) })); (void)q_2395;
if (((num(idx(q_2395, 2)) > 0.1f))) { V p_2396 = js_mcall(H_2307, W[854], M_none, 2, Vs({ idx(q_2395, 0), idx(q_2395, 1) })); (void)p_2396;
(void)b246(idx(p_2396, 0), idx(p_2396, 1), N((0.075f * num(get(H_2307, W[853], &C[1368])))), (tru(a_2394) ? S(W[349]) : S(W[460]))); } } } } }
if (((eq(kind_2309, S(W[564]))) || (eq(kind_2309, S(W[565]))))) { bool wz_2397 = eq(kind_2309, S(W[565])); (void)wz_2397;
float h_2398 = (((wz_2397) ? 1.75f : 1.15f) * num(tall_2313)); (void)h_2398;
float r_2399 = ((wz_2397) ? 1.06f : 0.66f); (void)r_2399;
float lo_2400 = ((wz_2397) ? y0_2315 : 0.78f); (void)lo_2400;
if ((wz_2397)) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.04f)), N((1.7f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.03f)), N((1.7f * num(s_2312))) }), 2) }), 2), c_2310); }
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(lo_2400), N((r_2399 * num(s_2312))) }), 2), js_arr(Vs({ N((lo_2400 + (h_2398 * 0.5f))), N(((r_2399 * num(s_2312)) * 0.5f)) }), 2), js_arr(Vs({ N((lo_2400 + h_2398)), N(0.03f) }), 2) }), 3), c_2310);
if ((wz_2397)) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((lo_2400 + 0.04f)), N((1.06f * num(s_2312))) }), 2), js_arr(Vs({ N((lo_2400 + 0.24f)), N((0.95f * num(s_2312))) }), 2) }), 2), z_2311); }
{ V l_3066 = ((wz_2397) ? js_arr(Vs({ js_arr(Vs({ N((-0.3f)), N(0.75f) }), 2), js_arr(Vs({ N(0.25f), N(0.95f) }), 2), js_arr(Vs({ N(0.02f), N(0.5f) }), 2) }), 3) : js_arr(Vs({ js_arr(Vs({ N((-0.22f)), N(0.3f) }), 2), js_arr(Vs({ N(0.2f), N(0.38f) }), 2), js_arr(Vs({ N((float)(0)), N(0.66f) }), 2) }), 3)); if (l_3066.t != T_OBJ || l_3066.o->kind != K_ARR) js_bad("for of"); else for (int i_3067 = 0; i_3067 < l_3066.o->n; i_3067++) { V t_3068 = l_3066.o->v[i_3067]; V x_2401 = idx(t_3068, 0); (void)x_2401; V y_2402 = idx(t_3068, 1); (void)y_2402; { (void)b259(H_2307, N((num(x_2401) * r_2399)), N((lo_2400 + ((num(y_2402) * h_2398) * 0.75f))), 0.1f, js_fn(w362, Vs({ val(wz_2397), z_2311 }), 2), N(0.55f)); } } }
if (!(wz_2397)) { V q_2403 = js_mcall(H_2307, W[855], M_none, 3, Vs({ N((float)(0)), N((lo_2400 + h_2398)), N((float)(0)) })); (void)q_2403;
V o_2404 = js_mcall(H_2307, W[854], M_none, 2, Vs({ idx(q_2403, 0), idx(q_2403, 1) })); (void)o_2404;
(void)b246(idx(o_2404, 0), idx(o_2404, 1), N((0.16f * num(get(H_2307, W[853], &C[1370])))), z_2311); } }
if ((eq(kind_2309, S(W[566])))) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(0.5f), N((1.f * powr(num(s_2312), 0.3f))) }), 2), js_arr(Vs({ N((0.5f + (0.24f * num(s_2312)))), N((0.97f * powr(num(s_2312), 0.3f))) }), 2) }), 2), c_2310); }
if ((eq(kind_2309, S(W[567])))) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.02f)), N((1.34f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.06f)), N((1.3f * num(s_2312))) }), 2) }), 2), c_2310);
(void)js_call(dome_2320, 2, Vs({ N(0.86f), N(1.14f) }));
{ V l_3069 = js_arr(Vs({ N((-0.32f)), N((float)(0)), N(0.32f) }), 3); if (l_3069.t != T_OBJ || l_3069.o->kind != K_ARR) js_bad("for of"); else for (int i_3070 = 0; i_3070 < l_3069.o->n; i_3070++) { V x_2405 = l_3069.o->v[i_3070]; (void)x_2405; { if (((num(idx(get(H_2307, W[804], &C[1371]), 2)) > 0.1f))) { (void)({ auto a_3072 = js_arr(Vs({ js_mcall(H_2307, W[856], M_none, 3, Vs({ x_2405, N((y0_2315 + 0.2f)), N(1.05f) })), js_mcall(H_2307, W[856], M_none, 3, Vs({ N((num(x_2405) * 0.9f)), N(((y0_2315 + 0.86f) - (fabsf(num(x_2405)) * 0.3f))), N(0.45f) })) }), 2); auto a_3073 = N((0.12f * num(get(H_2307, W[853], &C[1372])))); auto a_3074 = b237(c_2310, z_2311, N(0.25f)); auto a_3075 = UNDEF; b244(a_3072, a_3073, a_3074, a_3075); }); } } } } }
if ((eq(kind_2309, S(W[569])))) { (void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 + 0.28f)), N((1.06f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.52f)), N(((1.38f * num(s_2312)) * (0.8f + (0.2f * num(tall_2313))))) }), 2), js_arr(Vs({ N((y0_2315 + 0.7f)), N((1.2f * num(s_2312))) }), 2) }), 3), c_2310);
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(y0_2315), N((1.08f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.3f)), N((1.08f * num(s_2312))) }), 2) }), 2), band_2314);
(void)js_call(badge_2317, 4, Vs({ N((y0_2315 + 0.5f)), N((0.17f * num(s_2312))), N(1.1f), z_2311 }));
if (!(peakBack_2322)) { (void)js_call(peak_2318, 2, Vs({ N((float)(1)), DARK_1654 })); } }
if ((eq(kind_2309, S(W[570])))) { { V l_3076 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3076.t != T_OBJ || l_3076.o->kind != K_ARR) js_bad("for of"); else for (int i_3077 = 0; i_3077 < l_3076.o->n; i_3077++) { V m_2406 = l_3076.o->v[i_3077]; (void)m_2406; { V q_2407 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.34f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(1.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.56f), N((1.35f + (0.75f * num(tall_2313)))), N((-0.1f)) }), 3) }), 3), W[268], M_map, 1, Vs({ js_fn(w363, Vs({ H_2307, m_2406 }), 2) })); (void)q_2407;
(void)b244(q_2407, N(((0.36f * num(s_2312)) * num(get(H_2307, W[853], &C[1373])))), c_2310, UNDEF);
if (((num(idx(get(H_2307, W[804], &C[1374]), 2)) > (float)(0)))) { (void)b244(js_arr(Vs({ idx(q_2407, 1), idx(q_2407, 2) }), 2), N(((0.15f * num(s_2312)) * num(get(H_2307, W[853], &C[1375])))), (((eq(z_2311, DARK_1654)) || (eq(z_2311, PALE_1656))) ? S(W[465]) : z_2311), UNDEF); } } } } }
if ((eq(kind_2309, S(W[571])))) { { int i_2410 = 0; (void)i_2410; for (; ((i_2410 < 12)); i_2410++) { float a_2411 = (((float)(i_2410) / (float)(12)) * TAU_1652); (void)a_2411;
V q_2412 = js_mcall(H_2307, W[855], M_none, 3, Vs({ N((sinf(a_2411) * 0.92f)), N(0.55f), N((cosf(a_2411) * 0.92f)) })); (void)q_2412;
if (((num(idx(q_2412, 2)) < (-0.1f)))) { continue; }
V o_2413 = js_mcall(H_2307, W[854], M_none, 2, Vs({ idx(q_2412, 0), idx(q_2412, 1) })); (void)o_2413;
float k_2414 = (((tru((i_2410 % 2)) ? 0.2f : 0.15f) * num(s_2312)) * num(get(H_2307, W[853], &C[1376]))); (void)k_2414;
V col_2415 = (tru((i_2410 % 2)) ? c_2310 : b237(c_2310, PALE_1656, N(0.55f))); (void)col_2415;
{ int j_2416 = 0; (void)j_2416; for (; ((j_2416 < 5)); j_2416++) { (void)b246(js_add(idx(o_2413, 0), ((cosf(((float)(j_2416) * 1.257f)) * k_2414) * 0.7f)), js_add(idx(o_2413, 1), ((sinf(((float)(j_2416) * 1.257f)) * k_2414) * 0.7f)), N((k_2414 * 0.55f)), col_2415); } }
(void)b246(idx(o_2413, 0), idx(o_2413, 1), N((k_2414 * 0.45f)), ((eq(z_2311, DARK_1654)) ? S(W[463]) : z_2311)); } } }
if ((eq(kind_2309, S(W[572])))) { (void)js_call(dome_2320, 1, Vs({ N(0.8f) }));
(void)js_call(peak_2318, 2, Vs({ N((float)(1)), z_2311 }));
float a_2417 = ((num(({ auto t_3079 = get(B_2306, W[222], &C[1377]); tru(t_3079) ? t_3079 : N((float)(0)); })) * (float)(9)) + (num(({ auto t_3080 = idx(idx(get(B_2306, W[784], &C[1378]), get(I_1642, W[823], &C[1379])), 1); tru(t_3080) ? t_3080 : N((float)(0)); })) * (float)(3))); (void)a_2417;
V t_2418 = js_arr(Vs({ N(((cosf(a_2417) * 0.62f) * num(s_2312))), N((y0_2315 + 1.02f)), N(((sinf(a_2417) * 0.62f) * num(s_2312))) }), 3); (void)t_2418;
V n_2419 = js_mcall(H_2307, W[856], M_none, 3, Vs({ N((float)(0)), N((y0_2315 + 0.8f)), N((float)(0)) })); (void)n_2419;
V k_2420 = js_mcall(H_2307, W[856], M_none, 3, Vs({ N((float)(0)), N((y0_2315 + 1.02f)), N((float)(0)) })); (void)k_2420;
(void)b244(js_arr(Vs({ n_2419, k_2420 }), 2), N((0.07f * num(get(H_2307, W[853], &C[1380])))), DARK_1654, UNDEF);
(void)b244(js_arr(Vs({ js_mcall(H_2307, W[856], M_none, 3, Vs({ N((-num(idx(t_2418, 0)))), idx(t_2418, 1), N((-num(idx(t_2418, 2)))) })), ({ V t_3081 = H_2307; V t_3082 = ({ V t_3083 = js_arr(nullptr, 0); js_push_all(t_3083, t_2418); t_3083; }); js_mcall(t_3081, W[856], M_none, t_3082.o->n, t_3082.o->v); }) }), 2), N((0.15f * num(get(H_2307, W[853], &C[1381])))), z_2311, UNDEF); }
if ((eq(kind_2309, S(W[573])))) { V o_2421 = js_arr(nullptr, 0); (void)o_2421;
{ int i_2422 = 0; (void)i_2422; for (; ((i_2422 < 28)); i_2422++) { float a_2423 = (((float)(i_2422) / (float)(28)) * TAU_1652); (void)a_2423;
(void)js_mcall(o_2421, W[239], M_push, 1, Vs({ js_mcall(H_2307, W[856], M_none, 3, Vs({ N(((sinf(a_2423) * 0.8f) * num(s_2312))), N(((1.45f + (0.06f * sinf((num(({ auto t_3084 = get(B_2306, W[222], &C[1382]); tru(t_3084) ? t_3084 : N((float)(0)); })) * (float)(3))))) + (cosf(a_2423) * 0.16f))), N(((cosf(a_2423) * 0.8f) * num(s_2312))) })) })); } }
(void)b244(o_2421, N((0.13f * num(get(H_2307, W[853], &C[1383])))), c_2310, N((float)(1))); }
if ((eq(kind_2309, S(W[574])))) { float h_2424 = (1.05f * num(tall_2313)); (void)h_2424;
float sw_2425 = (mx((-0.7f), mn(0.7f, (tru(get(B_2306, W[315], &C[1384])) ? ((-num(idx(idx(get(B_2306, W[315], &C[1385]), get(I_1642, W[823], &C[1386])), 0))) * 0.06f) : (float)(0)))) + 0.5f); (void)sw_2425;
V o_2426 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(((-1.08f) * num(s_2312))), N((y0_2315 + 0.1f)) }), 2), js_arr(Vs({ N(((-0.7f) * num(s_2312))), N((y0_2315 + (0.62f * h_2424))) }), 2), js_arr(Vs({ N((sw_2425 * 0.5f)), N((y0_2315 + (h_2424 * 1.1f))) }), 2), js_arr(Vs({ N((sw_2425 * 1.6f)), N((y0_2315 + (h_2424 * 0.72f))) }), 2), js_arr(Vs({ N((0.95f * num(s_2312))), N((y0_2315 + (0.5f * h_2424))) }), 2), js_arr(Vs({ N((1.08f * num(s_2312))), N((y0_2315 + 0.1f)) }), 2) }), 6), W[268], M_map, 1, Vs({ js_fn(w364, Vs({ H_2307 }), 1) })); (void)o_2426;
(void)b245(b269(o_2426, (float)(4)), c_2310, N((0.06f * num(get(H_2307, W[853], &C[1387])))));
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.08f)), N((1.14f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.2f)), N((1.14f * num(s_2312))) }), 2) }), 2), ((eq(z_2311, DARK_1654)) ? PALE_1656 : z_2311));
V p_2427 = js_mcall(H_2307, W[854], M_none, 2, Vs({ N((sw_2425 * 1.7f)), N((y0_2315 + (h_2424 * 0.62f))) })); (void)p_2427;
(void)b246(idx(p_2427, 0), idx(p_2427, 1), N(((0.2f * num(s_2312)) * num(get(H_2307, W[853], &C[1388])))), ((eq(z_2311, DARK_1654)) ? PALE_1656 : z_2311)); }
if ((eq(kind_2309, S(W[575])))) { { V l_3088 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3088.t != T_OBJ || l_3088.o->kind != K_ARR) js_bad("for of"); else for (int i_3089 = 0; i_3089 < l_3088.o->n; i_3089++) { V m_2429 = l_3088.o->v[i_3089]; (void)m_2429; { V q_2430 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.02f), N((y0_2315 + 0.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.5f), N((y0_2315 + 0.35f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.72f), N(((y0_2315 + 0.6f) + (0.45f * num(tall_2313)))), N((float)(0)) }), 3) }), 3), W[268], M_map, 1, Vs({ js_fn(w365, Vs({ H_2307, m_2429, s_2312 }), 3) })); (void)q_2430;
V e_2431 = ({ auto a_3094 = ({ V t_3091 = js_arr(nullptr, 0); js_push_all(t_3091, js_mcall(idx(q_2430, 0), W[273], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3091, N((float)(0))); t_3091; }); auto a_3095 = ({ V t_3092 = js_arr(nullptr, 0); js_push_all(t_3092, js_mcall(idx(q_2430, 1), W[273], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3092, N((float)(0))); t_3092; }); auto a_3096 = ({ V t_3093 = js_arr(nullptr, 0); js_push_all(t_3093, js_mcall(idx(q_2430, 2), W[273], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3093, N((float)(0))); t_3093; }); auto a_3097 = (float)(8); auto a_3098 = 0.6f; b249(a_3094, a_3095, a_3096, a_3097, a_3098); }); (void)e_2431;
{ int i_2433 = 1; (void)i_2433; for (; (((float)(i_2433) < js_len(e_2431))); i_2433++) { (void)b244(js_arr(Vs({ idx(e_2431, (i_2433 - 1)), idx(e_2431, i_2433) }), 2), N(((0.34f * num(get(H_2307, W[853], &C[1389]))) * ((float)(1) - (((float)(i_2433) / js_len(e_2431)) * 0.75f)))), ((eq(z_2311, DARK_1654)) ? PALE_1656 : z_2311), UNDEF); } } } } }
(void)js_call(dome_2320, 2, Vs({ N(0.86f), N(1.12f) }));
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N((y0_2315 - 0.03f)), N((1.13f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.16f)), N((1.13f * num(s_2312))) }), 2) }), 2), b240(c_2310, N(0.3f))); }
if ((eq(kind_2309, S(W[576])))) { (void)js_call(dome_2320, 2, Vs({ N(0.86f), N(1.2f) }));
(void)b260(H_2307, js_fn(w366, nullptr, 0), (1.17f * powr(num(s_2312), 0.5f)), c_2310, UNDEF);
{ V l_3099 = js_arr(Vs({ N((-0.13f)), N(0.13f) }), 2); if (l_3099.t != T_OBJ || l_3099.o->kind != K_ARR) js_bad("for of"); else for (int i_3100 = 0; i_3100 < l_3099.o->n; i_3100++) { V x_2435 = l_3099.o->v[i_3100]; (void)x_2435; { V o_2436 = js_arr(nullptr, 0); (void)o_2436;
{ int i_2437 = 0; (void)i_2437; for (; ((i_2437 <= 10)); i_2437++) { V a_2438 = js_call(mix_1649, 3, Vs({ N(1.05f), N((-0.9f)), N(((float)(i_2437) / (float)(10))) })); (void)a_2438;
V q_2439 = js_mcall(H_2307, W[855], M_none, 3, Vs({ x_2435, N((cosf(num(a_2438)) * 1.22f)), N((sinf(num(a_2438)) * 1.22f)) })); (void)q_2439;
if (((num(idx(q_2439, 2)) > (float)(0)))) { (void)js_mcall(o_2436, W[239], M_push, 1, Vs({ js_mcall(H_2307, W[854], M_none, 2, Vs({ idx(q_2439, 0), idx(q_2439, 1) })) })); } } }
(void)b244(o_2436, N((0.1f * num(get(H_2307, W[853], &C[1390])))), z_2311, UNDEF); } } } }
if ((eq(kind_2309, S(W[568])))) { V q_2440 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.55f)), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N((-0.5f)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N(0.5f) }), 3), js_arr(Vs({ N((float)(0)), N(1.35f), N((float)(0)) }), 3) }), 5), W[268], M_map, 1, Vs({ js_fn(w367, Vs({ H_2307, s_2312, tall_2313 }), 3) })); (void)q_2440;
{ V l_3103 = q_2440; if (l_3103.t != T_OBJ || l_3103.o->kind != K_ARR) js_bad("for of"); else for (int i_3104 = 0; i_3104 < l_3103.o->n; i_3104++) { V t_2444 = l_3103.o->v[i_3104]; (void)t_2444; { V o_2445 = js_mcall(H_2307, W[854], M_none, 2, Vs({ idx(t_2444, 0), idx(t_2444, 1) })); (void)o_2445;
(void)b246(idx(o_2445, 0), idx(o_2445, 1), N(((0.56f * num(s_2312)) * num(get(H_2307, W[853], &C[1391])))), c_2310); } } }
(void)b265(H_2307, js_arr(Vs({ js_arr(Vs({ N(y0_2315), N((1.02f * num(s_2312))) }), 2), js_arr(Vs({ N((y0_2315 + 0.55f)), N((1.05f * num(s_2312))) }), 2) }), 2), b237(c_2310, z_2311, N(0.1f))); }
return UNDEF;
}
static V w343(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b343((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:243 */
static float b369(V *E, float v_2461) {
return (v_2461 * num(get(E[0], W[782], &C[1401])));
}
static V w369(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b369(E, (n > 0 ? num(A[0]) : NAN))); }
/* C, avatar-draw.js:244 */
static V b370(V *E, V v_2462) {
return js_call(add_1643, 3, Vs({ idx(E[0], get(I_1642, W[821], &C[1402])), js_call(sub_1644, 2, Vs({ idx(E[0], get(I_1642, W[822], &C[1403])), idx(E[0], get(I_1642, W[821], &C[1404])) })), v_2462 }));
}
static V w370(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b370(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-draw.js:244 */
static V b371(V *E, V v_2463) {
V k_2464 = js_arr(Vs({ N((float)(0)), N(0.38f), N(0.74f), N((float)(1)) }), 4); (void)k_2464;
V x_2465 = js_call(cl_1650, 3, Vs({ v_2463, N((float)(0)), N((float)(1)) })); (void)x_2465;
int i_2466 = 0; (void)i_2466;
while ((((i_2466 < 2)) && ((num(idx(k_2464, (i_2466 + 1))) < num(x_2465))))) { (void)i_2466++; }
float t_2467 = ((num(x_2465) - num(idx(k_2464, i_2466))) / (num(idx(k_2464, (i_2466 + 1))) - num(idx(k_2464, i_2466)))); (void)t_2467;
return js_call(mix_1649, 3, Vs({ idx(E[0], i_2466), idx(E[0], (i_2466 + 1)), N(((t_2467 * t_2467) * ((float)(3) - ((float)(2) * t_2467)))) }));
return UNDEF;
}
static V w371(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b371(E, (n > 0 ? A[0] : UNDEF))); }
/* turn, avatar-draw.js:245 */
static V b372(V *E, float v_2468) {
return js_call(unit_1646, 2, Vs({ js_call(add_1643, 3, Vs({ js_arr(Vs({ N((num(idx(E[0], 0)) * v_2468)), N((num(idx(E[0], 1)) * v_2468)), N((num(idx(E[0], 2)) * v_2468)) }), 3), E[1], N(((float)(1) - v_2468)) })), E[0] }));
}
static V w372(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b372(E, (n > 0 ? num(A[0]) : NAN))); }
/* skin, avatar-draw.js:246 */
static V b373(V *E, V v_2469, V a_2470, V more_2471) {
if (more_2471.t == T_UNDEF) more_2471 = N((float)(0)); V R_2472 = js_call(E[0], 1, Vs({ js_call(cl_1650, 1, Vs({ v_2469 })) })); (void)R_2472;
V w_2473 = js_add(js_call(E[1], 1, Vs({ v_2469 })), more_2471); (void)w_2473;
float x_2474 = (sinf(num(a_2470)) * num(w_2473)); (void)x_2474;
float z_2475 = ((cosf(num(a_2470)) * num(w_2473)) * num(E[2])); (void)z_2475;
V c_2476 = js_call(E[3], 1, Vs({ v_2469 })); (void)c_2476;
return js_arr(Vs({ js_add(js_add(idx(c_2476, 0), (num(idx(R_2472, 0)) * x_2474)), (((num(idx(R_2472, 1)) * num(idx(E[4], 2))) - (num(idx(R_2472, 2)) * num(idx(E[4], 1)))) * z_2475)), js_add(js_add(idx(c_2476, 1), (num(idx(R_2472, 1)) * x_2474)), (((num(idx(R_2472, 2)) * num(idx(E[4], 0))) - (num(idx(R_2472, 0)) * num(idx(E[4], 2)))) * z_2475)), js_add(js_add(idx(c_2476, 2), (num(idx(R_2472, 2)) * x_2474)), (((num(idx(R_2472, 0)) * num(idx(E[4], 1))) - (num(idx(R_2472, 1)) * num(idx(E[4], 0)))) * z_2475)) }), 3);
return UNDEF;
}
static V w373(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b373(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ring, avatar-draw.js:247 */
static V b374(V *E, V v_2477, float n_2478, V more_2479) {
V R_2480 = js_call(E[0], 1, Vs({ js_call(cl_1650, 1, Vs({ v_2477 })) })); (void)R_2480;
V w_2481 = js_add(js_call(E[1], 1, Vs({ v_2477 })), more_2479); (void)w_2481;
V c_2482 = js_call(E[2], 1, Vs({ v_2477 })); (void)c_2482;
float Zx_2483 = ((num(idx(R_2480, 1)) * num(idx(E[3], 2))) - (num(idx(R_2480, 2)) * num(idx(E[3], 1)))); (void)Zx_2483;
float Zy_2484 = ((num(idx(R_2480, 2)) * num(idx(E[3], 0))) - (num(idx(R_2480, 0)) * num(idx(E[3], 2)))); (void)Zy_2484;
float Zz_2485 = ((num(idx(R_2480, 0)) * num(idx(E[3], 1))) - (num(idx(R_2480, 1)) * num(idx(E[3], 0)))); (void)Zz_2485;
V l_2486 = js_arr(nullptr, 0); (void)l_2486;
{ int k_2487 = 0; (void)k_2487; for (; (((float)(k_2487) < n_2478)); k_2487++) { float a_2488 = (((float)(k_2487) / n_2478) * TAU_1652); (void)a_2488;
float x_2489 = (sinf(a_2488) * num(w_2481)); (void)x_2489;
float z_2490 = ((cosf(a_2488) * num(w_2481)) * num(E[4])); (void)z_2490;
(void)js_mcall(l_2486, W[239], M_push, 1, Vs({ js_arr(Vs({ js_add(ox_1666, (num(js_add(js_add(idx(c_2482, 0), (num(idx(R_2480, 0)) * x_2489)), (Zx_2483 * z_2490))) * num(S_1665))), N((num(oy_1667) - ((num(js_add(js_add(idx(c_2482, 1), (num(idx(R_2480, 1)) * x_2489)), (Zy_2484 * z_2490))) - (num(js_add(js_add(idx(c_2482, 2), (num(idx(R_2480, 2)) * x_2489)), (Zz_2485 * z_2490))) * 0.16f)) * num(S_1665)))) }), 2) })); } }
return l_2486;
return UNDEF;
}
static V w374(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b374(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* torsoOf, avatar-draw.js:242 */
static V b368(V B_2446) {
V F_2447 = js_mcall(B_2446, W[820], M_none, 0, nullptr); (void)F_2447;
V D_2448 = get(B_2446, W[787], &C[1392]); (void)D_2448;
V q_2449 = get(B_2446, W[784], &C[1393]); (void)q_2449;
V r_2450 = get(get(F_2447, W[578], &C[1394]), W[94], &C[1395]); (void)r_2450;
V f_2451 = get(get(F_2447, W[578], &C[1396]), W[804], &C[1397]); (void)f_2451;
V u_2452 = get(get(F_2447, W[578], &C[1398]), W[802], &C[1399]); (void)u_2452;
V H_2453 = js_mcall(get(D_2448, W[180], &C[1400]), W[268], M_map, 1, Vs({ js_fn(w369, Vs({ D_2448 }), 1) })); (void)H_2453;
float deep_2454 = 0.62f; (void)deep_2454;
V C_2455 = js_fn(w370, Vs({ q_2449 }), 1); (void)C_2455;
V half_2456 = js_fn(w371, Vs({ H_2453 }), 1); (void)half_2456;
V hr_2457 = get(get(F_2447, W[780], &C[1405]), W[94], &C[1406]); (void)hr_2457;
V turn_2458 = js_fn(w372, Vs({ r_2450, hr_2457 }), 2); (void)turn_2458;
V skin_2459 = js_fn(w373, Vs({ turn_2458, half_2456, val(deep_2454), C_2455, u_2452 }), 5); (void)skin_2459;
V ring_2460 = js_fn(w374, Vs({ turn_2458, half_2456, C_2455, u_2452, val(deep_2454) }), 5); (void)ring_2460;
return js_objlit(KT[278], Vs({ F_2447, D_2448, C_2455, half_2456, skin_2459, ring_2460, f_2451, B((num(idx(f_2451, 2)) > 0.06f)), N(fabsf(num(idx(f_2451, 0)))) }), 9);
return UNDEF;
}
static V w368(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b368((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:251 */
static float b377(V a_2495, V b_2496) {
return ({ auto t_3106 = (num(idx(a_2495, 0)) - num(idx(b_2496, 0))); tru(t_3106) ? t_3106 : (num(idx(a_2495, 1)) - num(idx(b_2496, 1))); });
}
static V w377(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b377((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* c, avatar-draw.js:251 */
static float b378(V o_2497, V a_2498, V b_2499) {
return (((num(idx(a_2498, 0)) - num(idx(o_2497, 0))) * (num(idx(b_2499, 1)) - num(idx(o_2497, 1)))) - ((num(idx(a_2498, 1)) - num(idx(o_2497, 1))) * (num(idx(b_2499, 0)) - num(idx(o_2497, 0)))));
}
static V w378(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b378((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hull, avatar-draw.js:251 */
static V b376(V p_2492) {
p_2492 = js_mcall(js_mcall(p_2492, W[273], M_slice, 0, nullptr), W[903], M_sort, 1, Vs({ js_fn(w377, nullptr, 0) }));
V c_2493 = js_fn(w378, nullptr, 0); (void)c_2493;
V h_2494 = js_arr(nullptr, 0); (void)h_2494;
{ V l_3107 = js_arr(Vs({ p_2492, js_mcall(js_mcall(p_2492, W[273], M_slice, 0, nullptr), W[270], M_reverse, 0, nullptr) }), 2); if (l_3107.t != T_OBJ || l_3107.o->kind != K_ARR) js_bad("for of"); else for (int i_3108 = 0; i_3108 < l_3107.o->n; i_3108++) { V l_2500 = l_3107.o->v[i_3108]; (void)l_2500; { float s_2501 = js_len(h_2494); (void)s_2501;
{ V l_3110 = l_2500; if (l_3110.t != T_OBJ || l_3110.o->kind != K_ARR) js_bad("for of"); else for (int i_3111 = 0; i_3111 < l_3110.o->n; i_3111++) { V q_2502 = l_3110.o->v[i_3111]; (void)q_2502; { while ((((js_len(h_2494) > (s_2501 + (float)(1)))) && ((num(js_call(c_2493, 3, Vs({ idx(h_2494, (js_len(h_2494) - (float)(2))), idx(h_2494, (js_len(h_2494) - (float)(1))), q_2502 }))) <= (float)(0))))) { (void)js_mcall(h_2494, W[906], M_pop, 0, nullptr); }
(void)js_mcall(h_2494, W[239], M_push, 1, Vs({ q_2502 })); } } }
(void)js_mcall(h_2494, W[906], M_pop, 0, nullptr); } } }
return h_2494;
return UNDEF;
}
static V w376(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b376((n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:253 */
static V b380(V *E, V v_2514) {
return js_mcall(E[0], W[130], M_none, 3, Vs({ v_2514, N((float)(12)), N((num(E[1]) - (num(E[2]) / (float)(2)))) }));
}
static V w380(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b380(E, (n > 0 ? A[0] : UNDEF))); }
/* trunk, avatar-draw.js:252 */
static V b379(V T_2503, V v0_2504, V v1_2505, float more_2506, V c_2507, float round_2508) {
V a_2509 = b243(js_mcall(T_2503, W[905], M_none, 1, Vs({ v0_2504 }))); (void)a_2509;
V b_2510 = b243(js_mcall(T_2503, W[905], M_none, 1, Vs({ v1_2505 }))); (void)b_2510;
float d_2511 = hyp((num(idx(b_2510, 0)) - num(idx(a_2509, 0))), (num(idx(b_2510, 1)) - num(idx(a_2509, 1)))); (void)d_2511;
V rim_2512 = js_fn(w380, Vs({ T_2503, val(more_2506), val(round_2508) }), 3); (void)rim_2512;
if (((d_2511 > (((0.55f * fabsf((num(v1_2505) - num(v0_2504)))) * num(get(get(T_2503, W[787], &C[1407]), W[777], &C[1408]))) * num(S_1665))))) { V n_2515 = js_arr(Vs({ N(((-(num(idx(b_2510, 1)) - num(idx(a_2509, 1)))) / d_2511)), N(((num(idx(b_2510, 0)) - num(idx(a_2509, 0))) / d_2511)) }), 2); (void)n_2515;
V l_2516 = js_arr(nullptr, 0); (void)l_2516;
V r_2517 = js_arr(nullptr, 0); (void)r_2517;
float M_2518 = mx((float)(2), rnd(((num(v1_2505) - num(v0_2504)) * (float)(12)))); (void)M_2518;
{ int i_2519 = 0; (void)i_2519; for (; (((float)(i_2519) <= M_2518)); i_2519++) { V p_2520 = js_call(rim_2512, 1, Vs({ js_call(mix_1649, 3, Vs({ v0_2504, v1_2505, N(((float)(i_2519) / M_2518)) })) })); (void)p_2520;
V lo_2521 = idx(p_2520, 0); (void)lo_2521;
V hi_2522 = idx(p_2520, 0); (void)hi_2522;
float least_2523 = 1000000000.f; (void)least_2523;
float most_2524 = (-1000000000.f); (void)most_2524;
{ V l_3113 = p_2520; if (l_3113.t != T_OBJ || l_3113.o->kind != K_ARR) js_bad("for of"); else for (int i_3114 = 0; i_3114 < l_3113.o->n; i_3114++) { V q_2525 = l_3113.o->v[i_3114]; (void)q_2525; { float k_2526 = ((num(idx(q_2525, 0)) * num(idx(n_2515, 0))) + (num(idx(q_2525, 1)) * num(idx(n_2515, 1)))); (void)k_2526;
if (((k_2526 < least_2523))) { least_2523 = k_2526;
lo_2521 = q_2525; }
if (((k_2526 > most_2524))) { most_2524 = k_2526;
hi_2522 = q_2525; } } } }
(void)js_mcall(l_2516, W[239], M_push, 1, Vs({ lo_2521 }));
(void)js_mcall(r_2517, W[239], M_push, 1, Vs({ hi_2522 })); } }
(void)b245(js_mcall(l_2516, W[269], M_concat, 1, Vs({ js_mcall(r_2517, W[270], M_reverse, 0, nullptr) })), c_2507, N((round_2508 * num(S_1665))));
(void)b245(b376(js_call(rim_2512, 1, Vs({ v0_2504 }))), c_2507, N((round_2508 * num(S_1665))));
(void)b245(b376(js_call(rim_2512, 1, Vs({ v1_2505 }))), c_2507, N((round_2508 * num(S_1665))));
return UNDEF; }
V p_2513 = js_arr(nullptr, 0); (void)p_2513;
{ int i_2527 = 0; (void)i_2527; for (; ((i_2527 <= 6)); i_2527++) { (void)js_mcall(p_2513, W[239], M_push, 1, Vs({ js_mcall(T_2503, W[130], M_none, 3, Vs({ js_call(mix_1649, 3, Vs({ v0_2504, v1_2505, N(((float)(i_2527) / (float)(6))) })), N((float)(8)), N((more_2506 - (round_2508 / (float)(2)))) })) })); } }
{ int i_2528 = 0; (void)i_2528; for (; ((i_2528 < 6)); i_2528++) { (void)b245(b376(js_mcall(idx(p_2513, i_2528), W[269], M_concat, 1, Vs({ idx(p_2513, (i_2528 + 1)) }))), c_2507, N((round_2508 * num(S_1665)))); } }
return UNDEF;
}
static V w379(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b379((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : 0.16f))); }
/* dim, avatar-draw.js:267 */
static V b382(V *E, V c_2539) {
return (tru(E[0]) ? b240(c_2539, N(0.12f)) : c_2539);
}
static V w382(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b382(E, (n > 0 ? A[0] : UNDEF))); }
/* dim, avatar-draw.js:277 */
static V b387(V *E, V c_2586) {
return (tru(E[0]) ? b240(c_2586, N(0.12f)) : c_2586);
}
static V w387(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b387(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:18 */
static V b253(V *E, V v_1810, V j_1811) {
return js_call(mix_1649, 3, Vs({ v_1810, idx(idx(E[0], (num(E[1]) + (float)(1))), j_1811), N(num(E[2])) }));
}
static V w253(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b253(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-draw.js:18 */
static V b252(V *E, float t_1807) {
float i_1808 = mn((num(E[0]) - (float)(1)), floorf((t_1807 * num(E[0])))); (void)i_1808;
float k_1809 = ((t_1807 * num(E[0])) - i_1808); (void)k_1809;
(void)js_mcall(E[1], W[239], M_push, 1, Vs({ js_mcall(idx(E[2], i_1808), W[268], M_map, 1, Vs({ js_fn(w253, Vs({ E[2], val(i_1808), val(k_1809) }), 3) })) }));
return UNDEF;
}
static V w252(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b252(E, (n > 0 ? num(A[0]) : NAN))); }
/* some, avatar-draw.js:18 */
static V b251(V p_1801, V a_1802, V b_1803) {
float n_1804 = (js_len(p_1801) - (float)(1)); (void)n_1804;
V o_1805 = js_arr(nullptr, 0); (void)o_1805;
V put_1806 = js_fn(w252, Vs({ val(n_1804), o_1805, p_1801 }), 3); (void)put_1806;
(void)js_call(put_1806, 1, Vs({ a_1802 }));
{ int i_1812 = 0; (void)i_1812; for (; (((float)(i_1812) <= n_1804)); i_1812++) { if ((((((float)(i_1812) / n_1804) > num(a_1802))) && ((((float)(i_1812) / n_1804) < num(b_1803))))) { (void)js_mcall(o_1805, W[239], M_push, 1, Vs({ idx(p_1801, i_1812) })); } } }
(void)js_call(put_1806, 1, Vs({ b_1803 }));
return o_1805;
return UNDEF;
}
static V w251(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b251((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sh, avatar-draw.js:280 */
static V b388(V p_2591) {
return b243(js_call(add_1643, 3, Vs({ p_2591, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3), N(0.1f) })));
}
static V w388(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b388((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:277 */
static V b386(V *E, V b_2574) {
V k_2575 = idx(SHOE_1720, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2574, W[786], &C[1435]), S(W[357]) }))); (void)k_2575;
V s_2576 = js_call(mix_1649, 3, Vs({ N(0.8f), N(1.45f), get(get(get(b_2574, W[786], &C[1436]), W[357], &C[1437]), W[24], &C[1438]) })); (void)s_2576;
V dim_2577 = js_fn(w387, Vs({ E[0] }), 1); (void)dim_2577;
V c_2578 = js_call(dim_2577, 1, Vs({ js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2574, W[786], &C[1439]), S(W[357]) })) })); (void)c_2578;
V low_2579 = js_call(add_1643, 3, Vs({ E[1], E[2], N(0.02f) })); (void)low_2579;
float len_2580 = (((tru(get(k_2575, W[38], &C[1440])) ? 1.35f : 0.62f) * num(s_2576)) * (tru(get(k_2575, W[36], &C[1441])) ? 1.08f : (float)(1))); (void)len_2580;
float w_2581 = (((tru(get(k_2575, W[907], &C[1442])) ? 0.4f : (tru(get(k_2575, W[36], &C[1443])) ? 0.38f : (tru(get(k_2575, W[877], &C[1444])) ? 0.58f : 0.5f))) * num(js_call(mix_1649, 3, Vs({ N(0.9f), N(1.25f), get(get(get(b_2574, W[786], &C[1445]), W[357], &C[1446]), W[24], &C[1447]) })))) * num(S_1665)); (void)w_2581;
float lift_2582 = (tru(get(k_2575, W[908], &C[1448])) ? 0.16f : (float)(0)); (void)lift_2582;
V heel_2583 = js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N((-0.1f)) })), E[2], N((-lift_2582)) })); (void)heel_2583;
V toe_2584 = js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N(len_2580) })); (void)toe_2584;
if (tru(E[4])) { if (((num(get(k_2575, W[909], &C[1449])) > 0.5f))) { V p_2587 = js_mcall(b251(b249(idx(E[5], js_add(get(I_1642, W[830], &C[1450]), E[6])), idx(E[5], js_add(get(I_1642, W[832], &C[1451]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2575, W[909], &C[1452])) * 0.5f))), N((float)(1))), W[268], M_map, 1, Vs({ at_1668 })); (void)p_2587;
set(g_1664, W[231], S(W[250]), &C[1453]);
(void)b244(p_2587, N(((0.6f * num(get(E[7], W[783], &C[1454]))) * num(S_1665))), c_2578, UNDEF);
set(g_1664, W[231], S(W[229]), &C[1455]);
(void)({ auto a_3120 = js_mcall(p_2587, W[273], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3121 = N((0.2f * num(S_1665))); auto a_3122 = js_call(dim_2577, 1, Vs({ b240(js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2574, W[786], &C[1456]), S(W[357]) })), N(0.22f)) })); auto a_3123 = UNDEF; b244(a_3120, a_3121, a_3122, a_3123); }); }
return UNDEF; }
if (tru(get(k_2575, W[910], &C[1457]))) { { V l_3124 = js_arr(Vs({ N((-0.12f)), N((len_2580 - 0.02f)) }), 2); if (l_3124.t != T_OBJ || l_3124.o->kind != K_ARR) js_bad("for of"); else for (int i_3125 = 0; i_3125 < l_3124.o->n; i_3125++) { V t_2588 = l_3124.o->v[i_3125]; (void)t_2588; { V p_2589 = b243(js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], t_2588 })), E[2], N(0.3f) }))); (void)p_2589;
(void)b246(idx(p_2589, 0), idx(p_2589, 1), N((0.13f * num(S_1665))), js_call(dim_2577, 1, Vs({ DARK_1654 }))); } } } }
if (tru(get(k_2575, W[908], &C[1458]))) { (void)b244(js_arr(Vs({ b243(js_call(add_1643, 3, Vs({ heel_2583, E[3].o->v[0], N((-0.02f)) }))), b243(js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ heel_2583, E[3].o->v[0], N((-0.04f)) })), E[2], N(0.34f) }))) }), 2), N((0.1f * num(S_1665))), c_2578, UNDEF); }
if (tru(get(k_2575, W[911], &C[1459]))) { V sh_2590 = js_fn(w388, nullptr, 0); (void)sh_2590;
(void)({ auto a_3127 = js_arr(Vs({ js_call(sh_2590, 1, Vs({ heel_2583 })), js_call(sh_2590, 1, Vs({ toe_2584 })) }), 2); auto a_3128 = N(w_2581); auto a_3129 = js_call(dim_2577, 1, Vs({ (tru(get(k_2575, W[912], &C[1460])) ? S(W[458]) : PALE_1656) })); auto a_3130 = UNDEF; b244(a_3127, a_3128, a_3129, a_3130); }); }
if ((tru(get(k_2575, W[909], &C[1461])) && ((num(get(k_2575, W[909], &C[1462])) < 0.5f)))) { (void)b244(js_mcall(b251(b249(idx(E[5], js_add(get(I_1642, W[830], &C[1463]), E[6])), idx(E[5], js_add(get(I_1642, W[832], &C[1464]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2575, W[909], &C[1465])) * 0.5f))), N((float)(1))), W[268], M_map, 1, Vs({ at_1668 })), N(((0.56f * num(get(E[7], W[783], &C[1466]))) * num(S_1665))), c_2578, UNDEF); }
V body_2585 = (tru(get(k_2575, W[907], &C[1467])) ? js_call(dim_2577, 1, Vs({ E[8] })) : c_2578); (void)body_2585;
(void)b244(js_arr(Vs({ b243(heel_2583), b243(js_call(add_1643, 3, Vs({ heel_2583, E[3].o->v[0], N((len_2580 * 0.5f)) }))), b243(toe_2584) }), 3), N(w_2581), body_2585, UNDEF);
if ((tru(get(k_2575, W[36], &C[1468])) && !tru(get(k_2575, W[907], &C[1469])))) { (void)b244(js_arr(Vs({ b243(js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N((len_2580 * 0.7f)) }))), b243(js_call(add_1643, 3, Vs({ toe_2584, E[3].o->v[0], N(0.1f) }))) }), 2), N((w_2581 * 0.62f)), body_2585, UNDEF); }
if (tru(get(k_2575, W[913], &C[1470]))) { V p_2592 = js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N((len_2580 * 0.55f)) })); (void)p_2592;
(void)b244(js_arr(Vs({ b243(js_call(add_1643, 3, Vs({ p_2592, E[2], N((-0.2f)) }))), b243(js_call(add_1643, 3, Vs({ p_2592, E[2], N(0.1f) }))) }), 2), N((0.13f * num(S_1665))), c_2578, UNDEF);
(void)b244(js_arr(Vs({ b243(js_call(add_1643, 3, Vs({ heel_2583, E[2], N((-0.2f)) }))), b243(js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N(0.12f) }))) }), 2), N((0.12f * num(S_1665))), c_2578, UNDEF); }
if (tru(get(k_2575, W[914], &C[1471]))) { { V l_3131 = js_arr(Vs({ N(0.3f), N(0.55f) }), 2); if (l_3131.t != T_OBJ || l_3131.o->kind != K_ARR) js_bad("for of"); else for (int i_3132 = 0; i_3132 < l_3131.o->n; i_3132++) { V t_2593 = l_3131.o->v[i_3132]; (void)t_2593; { V p_2594 = js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N((len_2580 * num(t_2593))) })), E[2], N((((-w_2581) / num(S_1665)) * 0.3f)) })); (void)p_2594;
V e_2595 = js_call(add_1643, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(E[9], W[94], &C[1472]), N(0.1f) })); (void)e_2595;
(void)({ auto a_3134 = js_arr(Vs({ b243(js_call(sub_1644, 2, Vs({ p_2594, e_2595 }))), b243(js_call(add_1643, 2, Vs({ p_2594, e_2595 }))) }), 2); auto a_3135 = N((0.06f * num(S_1665))); auto a_3136 = js_call(dim_2577, 1, Vs({ b242(get(b_2574, W[786], &C[1473]), S(W[357]), js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2574, W[786], &C[1474]), S(W[357]) }))) })); auto a_3137 = UNDEF; b244(a_3134, a_3135, a_3136, a_3137); }); } } } }
if (tru(get(k_2575, W[38], &C[1475]))) { V p_2596 = b243(toe_2584); (void)p_2596;
(void)b246(idx(p_2596, 0), idx(p_2596, 1), N((w_2581 * 0.85f)), c_2578); }
if (tru(get(k_2575, W[915], &C[1476]))) { { V l_3138 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3138.t != T_OBJ || l_3138.o->kind != K_ARR) js_bad("for of"); else for (int i_3139 = 0; i_3139 < l_3138.o->n; i_3139++) { V t_2598 = l_3138.o->v[i_3139]; (void)t_2598; { V p_2599 = js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N((len_2580 * 0.55f)) })), get(E[9], W[94], &C[1477]), N((num(t_2598) * 0.1f)) })); (void)p_2599;
(void)b244(js_arr(Vs({ b243(p_2599), b243(js_call(add_1643, 3, Vs({ js_call(add_1643, 2, Vs({ p_2599, js_arr(Vs({ N((float)(0)), N(0.38f), N((float)(0)) }), 3) })), get(E[9], W[94], &C[1478]), N((num(t_2598) * 0.06f)) }))) }), 2), N((0.13f * num(S_1665))), c_2578, UNDEF); } } }
V n_2597 = b243(js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N((len_2580 * 1.25f)) }))); (void)n_2597;
(void)b246(idx(n_2597, 0), idx(n_2597, 1), N((0.06f * num(S_1665))), js_call(dim_2577, 1, Vs({ b242(get(b_2574, W[786], &C[1479]), S(W[357]), js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2574, W[786], &C[1480]), S(W[357]) }))) }))); }
if (tru(get(k_2575, W[916], &C[1481]))) { V p_2600 = b243(js_call(add_1643, 3, Vs({ low_2579, E[3].o->v[0], N(0.06f) }))); (void)p_2600;
(void)b246(idx(p_2600, 0), N((num(idx(p_2600, 1)) - (0.06f * num(S_1665)))), N((0.27f * num(S_1665))), js_call(dim_2577, 1, Vs({ PALE_1656 }))); }
return UNDEF;
}
static V w386(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b386(E, (n > 0 ? A[0] : UNDEF))); }
/* shoe, avatar-draw.js:275 */
static V b385(V B_2559, V m_2560, V L_2561, V far_2562, V over_2563) {
V q_2564 = get(B_2559, W[784], &C[1420]); (void)q_2564;
V D_2565 = get(B_2559, W[787], &C[1421]); (void)D_2565;
V F_2566 = get(js_mcall(B_2559, W[820], M_none, 0, nullptr), W[780], &C[1422]); (void)F_2566;
V a_2567 = idx(q_2564, js_add(get(I_1642, W[834], &C[1423]), m_2560)); (void)a_2567;
V sh_2568 = js_call(unit_1646, 1, Vs({ js_call(sub_1644, 2, Vs({ a_2567, idx(q_2564, js_add(get(I_1642, W[832], &C[1424]), m_2560)) })) })); (void)sh_2568;
int o_2569 = (tru(m_2560) ? 1 : (-1)); (void)o_2569;
Obj *v_2570 = box(js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2566, W[804], &C[1425]), N((float)(1)) })), get(F_2566, W[94], &C[1426]), N(((float)(o_2569) * 0.62f)) })));
bset(v_2570, js_call(add_1643, 3, Vs({ v_2570->v[0], get(F_2566, W[802], &C[1427]), N(0.38f) })));
bset(v_2570, js_call(add_1643, 3, Vs({ v_2570->v[0], sh_2568, N((-num(js_call(dot_1645, 2, Vs({ v_2570->v[0], sh_2568 }))))) })));
float flat_2571 = (num(js_call(cl_1650, 1, Vs({ N(((float)(1) - ((num(idx(a_2567, 1)) - num(get(D_2565, W[781], &C[1428]))) / 0.5f))) }))) * num(js_call(cl_1650, 1, Vs({ N(((num(idx(get(F_2566, W[802], &C[1429]), 1)) - 0.3f) * (float)(2))) })))); (void)flat_2571;
bset(v_2570, js_call(unit_1646, 2, Vs({ v_2570->v[0], js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
bset(v_2570, js_call(unit_1646, 2, Vs({ js_arr(Vs({ idx(v_2570->v[0], 0), N((num(idx(v_2570->v[0], 1)) * ((float)(1) - flat_2571))), idx(v_2570->v[0], 2) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
V dn_2572 = js_call(unit_1646, 2, Vs({ js_call(add_1643, 3, Vs({ sh_2568, v_2570->v[0], N((-num(js_call(dot_1645, 2, Vs({ sh_2568, v_2570->v[0] }))))) })), js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3) })); (void)dn_2572;
V skin_2573 = idx(get(get(P_1640, W[647], &C[1430]), W[468], &C[1431]), get(get(get(B_2559, W[786], &C[1432]), W[329], &C[1433]), W[328], &C[1434])); (void)skin_2573;
(void)js_call(L_2561, 2, Vs({ S(W[357]), js_fn(w386, Vs({ far_2562, a_2567, dn_2572, O(v_2570), over_2563, q_2564, m_2560, D_2565, skin_2573, F_2566 }), 10) }));
return UNDEF;
}
static V w385(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b385((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:271 */
static V b384(V *E, V v_2555) {
return js_arr(Vs({ js_add(idx(v_2555, 0), num(E[0])), idx(v_2555, 1) }), 2);
}
static V w384(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b384(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:269 */
static V b383(V *E, V b_2540) {
V kind_2541 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2540, W[786], &C[1482]), S(W[354]) })); (void)kind_2541;
V t_3141 = idx(PANTS_1721, kind_2541); V l_2542 = idx(t_3141, 0); (void)l_2542; V fat_2543 = idx(t_3141, 1); (void)fat_2543; V more_2544 = idx(t_3141, 2); (void)more_2544;
V c_2545 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2540, W[786], &C[1483]), S(W[354]) })); (void)c_2545;
V A_2546 = get(get(b_2540, W[786], &C[1484]), W[354], &C[1485]); (void)A_2546;
if (!tru(l_2542)) { return UNDEF; }
V e_2547 = js_call(cl_1650, 3, Vs({ N((num(l_2542) * num(((eq(kind_2541, S(W[408]))) ? js_call(mix_1649, 3, Vs({ N(0.5f), N(1.7f), get(A_2546, W[27], &C[1486]) })) : js_call(mix_1649, 3, Vs({ N(0.7f), N((float)(1)), N(mn((float)(1), (num(get(A_2546, W[27], &C[1487])) * (float)(2)))) })))))), N(0.1f), N((float)(1)) })); (void)e_2547;
float W_2548 = (num(E[0]) + (((num(fat_2543) * num(js_call(mix_1649, 3, Vs({ N(0.3f), N(1.9f), get(A_2546, W[24], &C[1488]) })))) + 0.05f) * num(S_1665))); (void)W_2548;
V t_2549 = js_mcall(b251(E[1], N((float)(0)), e_2547), W[268], M_map, 1, Vs({ at_1668 })); (void)t_2549;
set(g_1664, W[231], S(W[250]), &C[1489]);
(void)b244(t_2549, N(W_2548), js_call(E[2], 1, Vs({ c_2545 })), UNDEF);
set(g_1664, W[231], S(W[229]), &C[1490]);
(void)b246(idx(idx(t_2549, 0), 0), idx(idx(t_2549, 0), 1), N((W_2548 / (float)(2))), js_call(E[2], 1, Vs({ c_2545 })));
if ((eq(more_2544, S(W[917])))) { V k_2550 = js_mcall(b251(E[1], N((num(e_2547) * 0.55f)), e_2547), W[268], M_map, 1, Vs({ at_1668 })); (void)k_2550;
{ int i_2551 = 1; (void)i_2551; for (; (((float)(i_2551) < js_len(k_2550))); i_2551++) { set(g_1664, W[231], ((((float)(i_2551) == (js_len(k_2550) - (float)(1)))) ? S(W[250]) : S(W[229])), &C[1491]);
(void)b244(js_arr(Vs({ idx(k_2550, (i_2551 - 1)), idx(k_2550, i_2551) }), 2), N((W_2548 * ((float)(1) + (0.75f * powr(((float)(i_2551) / (js_len(k_2550) - (float)(1))), 1.5f))))), js_call(E[2], 1, Vs({ c_2545 })), UNDEF); } }
set(g_1664, W[231], S(W[229]), &C[1492]); }
if ((eq(more_2544, S(W[918])))) { set(g_1664, W[231], S(W[250]), &C[1493]);
(void)({ auto a_3142 = js_mcall(b251(E[1], N((num(e_2547) - 0.06f)), e_2547), W[268], M_map, 1, Vs({ at_1668 })); auto a_3143 = N((W_2548 * 0.9f)); auto a_3144 = js_call(E[2], 1, Vs({ b240(c_2545, N(0.28f)) })); auto a_3145 = UNDEF; b244(a_3142, a_3143, a_3144, a_3145); });
set(g_1664, W[231], S(W[229]), &C[1494]); }
if ((eq(more_2544, S(W[919])))) { V s_2552 = get(js_mcall(E[3], W[820], M_none, 0, nullptr), W[780], &C[1495]); (void)s_2552;
int o_2553 = (tru(E[4]) ? 1 : (-1)); (void)o_2553;
float k_2554 = (((fabsf(num(idx(get(s_2552, W[94], &C[1496]), 2))) < 0.75f)) ? (((float)((o_2553 * (((num(idx(get(s_2552, W[94], &C[1497]), 0)) > (float)(0))) ? 1 : (-1)))) * W_2548) * 0.33f) : (float)(0)); (void)k_2554;
(void)({ auto a_3146 = js_mcall(js_mcall(b251(E[1], N(0.06f), e_2547), W[268], M_map, 1, Vs({ at_1668 })), W[268], M_map, 1, Vs({ js_fn(w384, Vs({ val(k_2554) }), 1) })); auto a_3147 = N((0.09f * num(S_1665))); auto a_3148 = js_call(E[2], 1, Vs({ b242(get(b_2540, W[786], &C[1498]), S(W[354]), c_2545) })); auto a_3149 = UNDEF; b244(a_3146, a_3147, a_3148, a_3149); }); }
if ((eq(more_2544, S(W[920])))) { V k_2556 = js_mcall(b251(E[1], N(0.34f), N(0.5f)), W[268], M_map, 1, Vs({ at_1668 })); (void)k_2556;
set(g_1664, W[231], S(W[250]), &C[1499]);
(void)b244(k_2556, N((W_2548 * 1.16f)), js_call(E[2], 1, Vs({ b240(c_2545, N(0.16f)) })), UNDEF);
(void)({ auto a_3151 = js_mcall(k_2556, W[273], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3152 = N((W_2548 * 1.18f)); auto a_3153 = js_call(E[2], 1, Vs({ ({ auto t_3150 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ get(b_2540, W[786], &C[1500]), S(W[354]) })); tru(t_3150) ? t_3150 : b240(c_2545, N(0.32f)); }) })); auto a_3154 = UNDEF; b244(a_3151, a_3152, a_3153, a_3154); });
set(g_1664, W[231], S(W[229]), &C[1501]); }
if ((eq(more_2544, S(W[921])))) { set(g_1664, W[231], S(W[250]), &C[1502]);
{ V l_3155 = js_arr(Vs({ N(0.47f), N(0.53f), N(0.3f) }), 3); if (l_3155.t != T_OBJ || l_3155.o->kind != K_ARR) js_bad("for of"); else for (int i_3156 = 0; i_3156 < l_3155.o->n; i_3156++) { V v_2557 = l_3155.o->v[i_3156]; (void)v_2557; { (void)({ auto a_3158 = js_mcall(b251(E[1], v_2557, js_add(v_2557, 0.03f)), W[268], M_map, 1, Vs({ at_1668 })); auto a_3159 = N((W_2548 * 0.72f)); auto a_3160 = js_call(E[2], 1, Vs({ E[5] })); auto a_3161 = UNDEF; b244(a_3158, a_3159, a_3160, a_3161); }); } } }
set(g_1664, W[231], S(W[229]), &C[1503]); }
if ((eq(more_2544, S(W[922])))) { set(g_1664, W[231], S(W[250]), &C[1504]);
{ float v_2558 = 0.1f; (void)v_2558; for (; ((v_2558 < num(e_2547))); ({ auto t_3162 = (v_2558 + 0.14f); v_2558 = t_3162; t_3162; })) { (void)({ auto a_3164 = js_mcall(b251(E[1], N(v_2558), N((v_2558 + 0.03f))), W[268], M_map, 1, Vs({ at_1668 })); auto a_3165 = N(W_2548); auto a_3166 = js_call(E[2], 1, Vs({ ({ auto t_3163 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ get(b_2540, W[786], &C[1505]), S(W[354]) })); tru(t_3163) ? t_3163 : b240(c_2545, N(0.3f)); }) })); auto a_3167 = UNDEF; b244(a_3164, a_3165, a_3166, a_3167); }); } }
set(g_1664, W[231], S(W[229]), &C[1506]);
(void)({ auto a_3169 = js_mcall(b251(E[1], N(0.03f), N((num(e_2547) - 0.01f))), W[268], M_map, 1, Vs({ at_1668 })); auto a_3170 = N((0.07f * num(S_1665))); auto a_3171 = js_call(E[2], 1, Vs({ ({ auto t_3168 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ get(b_2540, W[786], &C[1507]), S(W[354]) })); tru(t_3168) ? t_3168 : b240(c_2545, N(0.3f)); }) })); auto a_3172 = UNDEF; b244(a_3169, a_3170, a_3171, a_3172); }); }
return UNDEF;
}
static V w383(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b383(E, (n > 0 ? A[0] : UNDEF))); }
/* leg, avatar-draw.js:266 */
static V b381(V B_2529, V m_2530, V L_2531, V far_2532) {
V q_2533 = get(B_2529, W[784], &C[1409]); (void)q_2533;
V D_2534 = get(B_2529, W[787], &C[1410]); (void)D_2534;
V skin_2535 = idx(get(get(P_1640, W[647], &C[1411]), W[468], &C[1412]), get(get(get(B_2529, W[786], &C[1413]), W[329], &C[1414]), W[328], &C[1415])); (void)skin_2535;
V p_2536 = b249(idx(q_2533, js_add(get(I_1642, W[830], &C[1416]), m_2530)), idx(q_2533, js_add(get(I_1642, W[832], &C[1417]), m_2530)), idx(q_2533, js_add(get(I_1642, W[834], &C[1418]), m_2530)), (float)(12), 0.55f); (void)p_2536;
float w_2537 = ((0.44f * num(get(D_2534, W[783], &C[1419]))) * num(S_1665)); (void)w_2537;
V dim_2538 = js_fn(w382, Vs({ far_2532 }), 1); (void)dim_2538;
(void)({ auto a_3116 = js_mcall(p_2536, W[268], M_map, 1, Vs({ at_1668 })); auto a_3117 = N(w_2537); auto a_3118 = js_call(dim_2538, 1, Vs({ skin_2535 })); auto a_3119 = UNDEF; b244(a_3116, a_3117, a_3118, a_3119); });
(void)b385(B_2529, m_2530, L_2531, far_2532, N((float)(0)));
(void)js_call(L_2531, 2, Vs({ S(W[354]), js_fn(w383, Vs({ val(w_2537), p_2536, dim_2538, B_2529, m_2530, skin_2535 }), 6) }));
(void)b385(B_2529, m_2530, L_2531, far_2532, N((float)(1)));
return UNDEF;
}
static V w381(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b381((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* f, avatar-draw.js:292 */
static V b390(V *E, V x0_2626, V y0_2627, V x1_2628, V y1_2629, V w_2630, V col_2631) {
if (w_2630.t == T_UNDEF) w_2630 = N(0.52f); if (col_2631.t == T_UNDEF) col_2631 = E[0]; return b299(col_2631, w_2630, js_arr(Vs({ x0_2626, y0_2627, x1_2628, y1_2629 }), 4));
}
static V w390(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b390(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* cuff, avatar-draw.js:292 */
static V b391(V *E, V x_2632, V w_2633, V col_2634) {
return js_call(E[0], 6, Vs({ x_2632, N((-num(w_2633))), x_2632, w_2633, N(0.5f), col_2634 }));
}
static V w391(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b391(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hands, avatar-draw.js:286 */
static V b389(V B_2601, V m_2602, V far_2603) {
V q_2604 = get(B_2601, W[784], &C[1508]); (void)q_2604;
V F_2605 = get(js_mcall(B_2601, W[820], M_none, 0, nullptr), W[578], &C[1509]); (void)F_2605;
V h_2606 = idx(q_2604, js_add(get(I_1642, W[828], &C[1510]), m_2602)); (void)h_2606;
V e_2607 = js_call(unit_1646, 1, Vs({ js_call(sub_1644, 2, Vs({ h_2606, idx(q_2604, js_add(get(I_1642, W[826], &C[1511]), m_2602)) })) })); (void)e_2607;
V a_2608 = b243(h_2606); (void)a_2608;
V b_2609 = b243(js_call(add_1643, 3, Vs({ h_2606, e_2607, N(0.5f) }))); (void)b_2609;
V th_2610 = js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2605, W[804], &C[1512]), N(0.5f) })), get(F_2605, W[94], &C[1513]), N((tru(m_2602) ? (-0.5f) : 0.5f)) })); (void)th_2610;
V t_2611 = js_call(unit_1646, 1, Vs({ js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ th_2610, e_2607, N((-num(js_call(dot_1645, 2, Vs({ th_2610, e_2607 }))))) })), get(F_2605, W[802], &C[1514]), N(1.1f) })) })); (void)t_2611;
V n_2612 = b243(js_call(add_1643, 3, Vs({ h_2606, t_2611, N(0.5f) }))); (void)n_2612;
V kind_2613 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2601, W[786], &C[1515]), S(W[362]) })); (void)kind_2613;
if (((tru(m_2602) && tru(get(get(get(B_2601, W[786], &C[1516]), W[361], &C[1517]), W[327], &C[1518]))) && tru(idx(GRIP_1724, kind_2613)))) { kind_2613 = S(W[603]); }
V own_2614 = js_mcall(P_1640, W[218], M_none, 1, Vs({ get(B_2601, W[786], &C[1519]) })); (void)own_2614;
V c_2615 = b240(own_2614, N((tru(far_2603) ? 0.16f : 0.06f))); (void)c_2615;
V ink_2616 = b240(c_2615, N(0.34f)); (void)ink_2616;
float k_2617 = ((((0.27f * num(get(get(B_2601, W[787], &C[1520]), W[783], &C[1521]))) * num(b279(num(get(get(get(B_2601, W[786], &C[1522]), W[362], &C[1523]), W[24], &C[1524]))))) * ((float)(1) + (num(idx(h_2606, 2)) * 0.05f))) * num(S_1665)); (void)k_2617;
if ((eq(kind_2613, S(W[363])))) { (void)b246(idx(a_2608, 0), idx(a_2608, 1), N(k_2617), c_2615);
V p_2625 = js_call(unit_1646, 1, Vs({ js_call(add_1643, 3, Vs({ t_2611, e_2607, N(0.55f) })) })); (void)p_2625;
(void)b244(js_arr(Vs({ a_2608, b243(js_call(add_1643, 3, Vs({ h_2606, p_2625, N(((0.3f * num(get(get(B_2601, W[787], &C[1525]), W[783], &C[1526]))) * num(b279(num(get(get(get(B_2601, W[786], &C[1527]), W[362], &C[1528]), W[24], &C[1529])))))) }))) }), 2), N(((0.15f / 0.27f) * k_2617)), c_2615, UNDEF);
return UNDEF; }
float X_2618 = (num(idx(b_2609, 0)) - num(idx(a_2608, 0))); (void)X_2618;
float Y1_2619 = (num(idx(b_2609, 1)) - num(idx(a_2608, 1))); (void)Y1_2619;
float long_2620 = (hyp(X_2618, Y1_2619) / (0.5f * num(S_1665))); (void)long_2620;
float side_2621 = (((X_2618 * (num(idx(n_2612, 1)) - num(idx(a_2608, 1)))) - (Y1_2619 * (num(idx(n_2612, 0)) - num(idx(a_2608, 0))))) / (num(S_1665) * num(S_1665))); (void)side_2621;
V keep_2622 = ({ auto t_3173 = ({ auto t_3174 = get(B_2601, W[923], &C[1530]); tru(t_3174) ? t_3174 : js_arr(Vs({ N((float)(1)), N((float)((-1))) }), 2); }); set(B_2601, W[923], t_3173, &C[1531]); t_3173; }); (void)keep_2622;
if (((fabsf(side_2621) > 0.02f))) { setidx(keep_2622, m_2602, val((((side_2621 < (float)(0))) ? 1 : (-1)))); }
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(a_2608, 0), idx(a_2608, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ N(atan2f(Y1_2619, X_2618)) }));
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ N(((k_2617 * 1.32f) * num(js_call(mix_1649, 3, Vs({ N(0.72f), N((float)(1)), js_call(cl_1650, 1, Vs({ N(long_2620) })) }))))), N(((k_2617 * 1.32f) * num(idx(keep_2622, m_2602)))) }));
V f_2623 = js_fn(w390, Vs({ c_2615 }), 1); (void)f_2623;
V cuff_2624 = js_fn(w391, Vs({ f_2623 }), 1); (void)cuff_2624;
if ((eq(kind_2613, S(W[411])))) { (void)b246(N((float)(0)), N(0.12f), N(1.08f), c_2615);
(void)js_call(f_2623, 5, Vs({ N(0.2f), N((-0.42f)), N(2.25f), N((-0.36f)), N(0.6f) }));
(void)js_call(f_2623, 5, Vs({ N((-0.45f)), N((-0.55f)), N(0.55f), N((-1.02f)), N(0.6f) }));
(void)b299(ink_2616, N(0.16f), js_arr(Vs({ N(0.72f), N((-0.72f)), N(0.12f), N((-0.12f)) }), 4));
(void)b299(ink_2616, N(0.16f), js_arr(Vs({ N(0.22f), N(0.3f), N(0.6f), N(0.38f) }), 4));
(void)b299(ink_2616, N(0.16f), js_arr(Vs({ N(0.22f), N(0.72f), N(0.56f), N(0.72f) }), 4)); }
if ((eq(kind_2613, S(W[603])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[258], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.95f)), N(1.95f), N(1.95f), N(0.75f) }));
set(g_1664, W[233], c_2615, &C[1532]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_call(f_2623, 5, Vs({ N((-0.3f)), N((-0.72f)), N(0.6f), N((-0.62f)), N(0.56f) }));
{ V l_3175 = js_arr(Vs({ N((-0.12f)), N(0.3f), N(0.7f) }), 3); if (l_3175.t != T_OBJ || l_3175.o->kind != K_ARR) js_bad("for of"); else for (int i_3176 = 0; i_3176 < l_3175.o->n; i_3176++) { V y_2635 = l_3175.o->v[i_3176]; (void)y_2635; { (void)b299(ink_2616, N(0.13f), js_arr(Vs({ N(0.62f), y_2635, N(1.02f), y_2635 }), 4)); } } }
(void)b299(ink_2616, N(0.13f), js_arr(Vs({ N((-0.25f)), N((-0.38f)), N(0.72f), N((-0.3f)) }), 4)); }
if ((eq(kind_2613, S(W[602])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.95f), c_2615);
{ V l_3178 = js_arr(Vs({ js_arr(Vs({ N(1.62f), N((-0.92f)) }), 2), js_arr(Vs({ N(2.f), N((-0.3f)) }), 2), js_arr(Vs({ N(1.95f), N(0.35f) }), 2), js_arr(Vs({ N(1.55f), N(0.92f) }), 2) }), 4); if (l_3178.t != T_OBJ || l_3178.o->kind != K_ARR) js_bad("for of"); else for (int i_3179 = 0; i_3179 < l_3178.o->n; i_3179++) { V t_3180 = l_3178.o->v[i_3179]; V x_2636 = idx(t_3180, 0); (void)x_2636; V y_2637 = idx(t_3180, 1); (void)y_2637; { (void)js_call(f_2623, 5, Vs({ N(0.3f), N((num(y_2637) * 0.55f)), x_2636, y_2637, N(0.5f) })); } } }
(void)js_call(f_2623, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.4f)), N(0.54f) })); }
if ((eq(kind_2613, S(W[340])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.9f), c_2615);
{ V l_3181 = js_arr(Vs({ js_arr(Vs({ N(2.f), N((-0.22f)) }), 2), js_arr(Vs({ N(1.9f), N(0.2f) }), 2), js_arr(Vs({ N(1.55f), N(0.55f) }), 2) }), 3); if (l_3181.t != T_OBJ || l_3181.o->kind != K_ARR) js_bad("for of"); else for (int i_3182 = 0; i_3182 < l_3181.o->n; i_3182++) { V t_3183 = l_3181.o->v[i_3182]; V x_2638 = idx(t_3183, 0); (void)x_2638; V y_2639 = idx(t_3183, 1); (void)y_2639; { (void)js_call(f_2623, 5, Vs({ N(0.1f), N((num(y_2639) * 0.8f)), x_2638, y_2639, N(0.62f) })); } } }
(void)js_call(f_2623, 5, Vs({ N((-0.1f)), N((-0.3f)), N(1.f), N((-0.92f)), N(0.5f) }));
(void)b299(ink_2616, N(0.12f), js_arr(Vs({ N(0.95f), N(0.02f), N(1.7f), N(0.02f) }), 4));
(void)b299(ink_2616, N(0.12f), js_arr(Vs({ N(0.85f), N(0.42f), N(1.45f), N(0.4f) }), 4)); }
if ((eq(kind_2613, S(W[604])))) { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[258], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.75f)), N(1.9f), N(1.75f), N(0.7f) }));
set(g_1664, W[233], c_2615, &C[1533]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_call(f_2623, 5, Vs({ N((-0.05f)), N((-0.4f)), N(0.02f), N((-1.75f)), N(0.66f) }));
{ V l_3184 = js_arr(Vs({ N((-0.2f)), N(0.2f), N(0.6f) }), 3); if (l_3184.t != T_OBJ || l_3184.o->kind != K_ARR) js_bad("for of"); else for (int i_3185 = 0; i_3185 < l_3184.o->n; i_3185++) { V y_2640 = l_3184.o->v[i_3185]; (void)y_2640; { (void)b299(ink_2616, N(0.13f), js_arr(Vs({ N(0.45f), y_2640, N(0.95f), y_2640 }), 4)); } } } }
if (((eq(kind_2613, S(W[605]))) || (eq(kind_2613, S(W[575]))))) { (void)b246(N((float)(0)), N(0.05f), N((float)(1)), c_2615);
bool p_2641 = eq(kind_2613, S(W[605])); (void)p_2641;
(void)js_call(f_2623, 5, Vs({ N(0.2f), N((-0.5f)), N(((p_2641) ? 2.1f : 2.f)), N(((p_2641) ? (-0.95f) : (-0.72f))), N(0.5f) }));
(void)js_call(f_2623, 5, Vs({ N(0.2f), N(((p_2641) ? 0.05f : 0.55f)), N(((p_2641) ? 2.2f : 1.8f)), N(((p_2641) ? 0.15f : 0.75f)), N(((p_2641) ? 0.5f : 0.46f)) }));
(void)js_call(f_2623, 6, Vs({ N((-0.2f)), N((-0.5f)), N(((p_2641) ? 0.85f : 0.55f)), N(((p_2641) ? 0.5f : (-0.02f))), N(0.48f), b240(c_2615, N(0.08f)) }));
if ((p_2641)) { (void)b299(ink_2616, N(0.13f), js_arr(Vs({ N(0.5f), N(0.78f), N(0.8f), N(0.7f) }), 4)); } else { { V l_3187 = js_arr(Vs({ N((float)(0)), N(0.32f) }), 2); if (l_3187.t != T_OBJ || l_3187.o->kind != K_ARR) js_bad("for of"); else for (int i_3188 = 0; i_3188 < l_3187.o->n; i_3188++) { V y_2642 = l_3187.o->v[i_3188]; (void)y_2642; { (void)b299(ink_2616, N(0.13f), js_arr(Vs({ N(0.7f), y_2642, N((float)(1)), y_2642 }), 4)); } } } } }
if ((eq(kind_2613, S(W[470])))) { (void)b247(N(0.35f), N(0.05f), N(1.35f), N(0.98f), N((float)(0)), c_2615);
(void)js_call(f_2623, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.75f), N((-1.15f)), N(0.7f) }));
(void)js_call(cuff_2624, 3, Vs({ N((-0.95f)), N(0.72f), b240(c_2615, N(0.28f)) })); }
if ((eq(kind_2613, S(W[471])))) { (void)b246(N(0.05f), N((float)(0)), N(1.f), c_2615);
{ V l_3190 = js_arr(Vs({ N((-0.55f)), N((float)(0)), N(0.55f) }), 3); if (l_3190.t != T_OBJ || l_3190.o->kind != K_ARR) js_bad("for of"); else for (int i_3191 = 0; i_3191 < l_3190.o->n; i_3191++) { V y_2643 = l_3190.o->v[i_3191]; (void)y_2643; { (void)js_call(f_2623, 5, Vs({ N(0.3f), y_2643, N((1.6f - (fabsf(num(y_2643)) * 0.4f))), N((num(y_2643) * 1.25f)), N(0.62f) })); } } }
(void)js_call(f_2623, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.25f)), N(0.6f) }));
{ V l_3193 = js_arr(Vs({ N((-0.3f)), N((float)(0)), N(0.3f) }), 3); if (l_3193.t != T_OBJ || l_3193.o->kind != K_ARR) js_bad("for of"); else for (int i_3194 = 0; i_3194 < l_3193.o->n; i_3194++) { V y_2644 = l_3193.o->v[i_3194]; (void)y_2644; { (void)b299(ink_2616, N(0.11f), js_arr(Vs({ N((-0.35f)), y_2644, N(0.25f), y_2644 }), 4)); } } }
(void)js_call(cuff_2624, 3, Vs({ N((-1.f)), N(0.7f), b240(c_2615, N(0.14f)) })); }
if ((eq(kind_2613, S(W[472])))) { (void)b247(N(0.45f), N(0.1f), N(1.5f), N(1.28f), N((float)(0)), c_2615);
(void)js_call(f_2623, 6, Vs({ N((-0.1f)), N((-0.65f)), N(0.85f), N((-1.f)), N(0.85f), b240(c_2615, N(0.1f)) }));
(void)b247(N(0.75f), N((-0.35f)), N(0.3f), N(0.18f), N((float)(0)), b237(c_2615, PALE_1656, N(0.35f)));
(void)js_call(f_2623, 6, Vs({ N((-1.1f)), N((-0.7f)), N((-1.1f)), N(0.7f), N(0.7f), PALE_1656 })); }
if ((eq(kind_2613, S(W[606])))) { (void)b247(N(0.2f), N((float)(0)), N(1.25f), N(1.08f), N((float)(0)), c_2615);
{ V l_3196 = js_arr(Vs({ N((-0.72f)), N((float)(0)), N(0.72f) }), 3); if (l_3196.t != T_OBJ || l_3196.o->kind != K_ARR) js_bad("for of"); else for (int i_3197 = 0; i_3197 < l_3196.o->n; i_3197++) { V y_2646 = l_3196.o->v[i_3197]; (void)y_2646; { (void)b246(N((1.2f - (fabsf(num(y_2646)) * 0.25f))), y_2646, N(0.44f), c_2615); } } }
V pad_2645 = (((b239(own_2614) < 0.3f)) ? S(W[455]) : S(W[924])); (void)pad_2645;
(void)b247(N(0.1f), N((float)(0)), N(0.42f), N(0.5f), N((float)(0)), pad_2645);
{ V l_3199 = js_arr(Vs({ N((-0.66f)), N((float)(0)), N(0.66f) }), 3); if (l_3199.t != T_OBJ || l_3199.o->kind != K_ARR) js_bad("for of"); else for (int i_3200 = 0; i_3200 < l_3199.o->n; i_3200++) { V y_2647 = l_3199.o->v[i_3200]; (void)y_2647; { (void)b246(N((1.05f - (fabsf(num(y_2647)) * 0.22f))), y_2647, N(0.19f), pad_2645); } } } }
if ((eq(kind_2613, S(W[607])))) { (void)b246(N((float)(0)), N((float)(0)), N((float)(1)), c_2615);
{ V l_3202 = js_arr(Vs({ N((-0.85f)), N((-0.28f)), N(0.28f), N(0.85f) }), 4); if (l_3202.t != T_OBJ || l_3202.o->kind != K_ARR) js_bad("for of"); else for (int i_3203 = 0; i_3203 < l_3202.o->n; i_3203++) { V y_2648 = l_3202.o->v[i_3203]; (void)y_2648; { float x_2649 = (1.35f - (fabsf(num(y_2648)) * 0.4f)); (void)x_2649;
(void)js_call(f_2623, 5, Vs({ N(0.2f), N((num(y_2648) * 0.7f)), N(x_2649), y_2648, N(0.44f) }));
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N(x_2649), N((num(y_2648) - 0.24f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((x_2649 + 0.75f)), N((num(y_2648) - 0.12f)), N((x_2649 + 0.95f)), js_add(y_2648, 0.28f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((x_2649 + 0.4f)), js_add(y_2648, 0.22f), N(x_2649), js_add(y_2648, 0.24f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], PALE_1656, &C[1534]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); } } } }
if ((eq(kind_2613, S(W[473])))) { (void)js_call(f_2623, 5, Vs({ N((-0.5f)), N((float)(0)), N(0.1f), N((float)(0)), N(0.8f) }));
(void)b246(N(0.25f), N((float)(0)), N(0.62f), b240(c_2615, N(0.2f)));
{ V l_3205 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3205.t != T_OBJ || l_3205.o->kind != K_ARR) js_bad("for of"); else for (int i_3206 = 0; i_3206 < l_3205.o->n; i_3206++) { V s_2650 = l_3205.o->v[i_3206]; (void)s_2650; { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N(0.3f), N((num(s_2650) * 0.3f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(0.75f), N((num(s_2650) * 1.35f)), N(1.7f), N((num(s_2650) * 0.5f)) }));
set(g_1664, W[232], val(0.42f), &C[1535]);
set(g_1664, W[234], c_2615, &C[1536]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); } } }
(void)b246(N(0.25f), N((float)(0)), N(0.22f), b241(own_2614)); }
if ((eq(kind_2613, S(W[474])))) { (void)js_call(f_2623, 6, Vs({ N((-0.45f)), N((-0.45f)), N((-0.45f)), N(0.45f), N(0.9f), S(W[458]) }));
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N(0.1f), N((float)(0)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.65f), N((float)(0)) }));
(void)js_mcall(g_1664, W[227], M_arc, 5, Vs({ N(1.05f), N(0.55f), N(0.7f), N(((-PI_1651) * 0.62f)), N((PI_1651 * 0.72f)) }));
set(g_1664, W[232], val(0.32f), &C[1537]);
set(g_1664, W[234], c_2615, &C[1538]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); }
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w389(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b389((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* dim, avatar-draw.js:309 */
static V b393(V *E, V c_2662) {
return b240(c_2662, N((tru(E[0]) ? 0.16f : 0.06f)));
}
static V w393(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b393(E, (n > 0 ? A[0] : UNDEF))); }
/* plain, avatar-draw.js:310 */
static V b394(V *E, V b_2663) {
return ({ auto t_3212 = B(eq(js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2663, W[786], &C[1550]), S(W[362]) })), S(W[363]))); tru(t_3212) ? t_3212 : ({ auto t_3213 = E[0]; tru(t_3213) ? get(get(get(b_2663, W[786], &C[1551]), W[361], &C[1552]), W[327], &C[1553]) : t_3213; }); });
}
static V w394(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b394(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:310 */
static V b395(V *E, V b_2664) {
if (tru(js_call(E[0], 1, Vs({ b_2664 })))) { (void)b389(b_2664, E[1], E[2]); }
return UNDEF;
}
static V w395(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b395(E, (n > 0 ? A[0] : UNDEF))); }
/* under, avatar-draw.js:250 */
static V b375(V c_2491) {
return (((b239(c_2491) > 0.8f)) ? S(W[425]) : PALE_1656);
}
static V w375(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b375((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:311 */
static V b396(V *E, V b_2665) {
V s_2666 = idx(SHIRT_1719, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2665, W[786], &C[1554]), S(W[350]) }))); (void)s_2666;
V A_2667 = get(get(b_2665, W[786], &C[1555]), W[350], &C[1556]); (void)A_2667;
if (!tru(get(s_2666, W[29], &C[1557]))) { return UNDEF; }
V l_2668 = js_call(cl_1650, 3, Vs({ N((num(get(s_2666, W[29], &C[1558])) * num((((num(get(s_2666, W[29], &C[1559])) > 0.7f)) ? js_call(mix_1649, 3, Vs({ N(0.45f), N(1.02f), N(mn((float)(1), (num(get(A_2667, W[29], &C[1560])) * (float)(2)))) })) : js_call(mix_1649, 3, Vs({ N(0.4f), N(1.9f), get(A_2667, W[29], &C[1561]) })))))), N(0.1f), N(0.97f) })); (void)l_2668;
V c0_2669 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2665, W[786], &C[1562]), S(W[350]) })); (void)c0_2669;
V z1_2670 = b242(get(b_2665, W[786], &C[1563]), S(W[350]), c0_2669); (void)z1_2670;
V c_2671 = (tru(get(s_2666, W[925], &C[1564])) ? b375(c0_2669) : (tru(get(s_2666, W[926], &C[1565])) ? ((eq(z1_2670, DARK_1654)) ? PALE_1656 : z1_2670) : c0_2669)); (void)c_2671;
float W_2672 = (num(E[0]) + (num(js_add(js_add(({ auto t_3214 = get(s_2666, W[877], &C[1566]); tru(t_3214) ? t_3214 : N((float)(0)); }), 0.06f), (0.16f * num(get(A_2667, W[24], &C[1567]))))) * num(S_1665))); (void)W_2672;
V o_2673 = js_mcall(b251(E[1], N((float)(0)), l_2668), W[268], M_map, 1, Vs({ at_1668 })); (void)o_2673;
(void)b244(o_2673, N(W_2672), js_call(E[2], 1, Vs({ c_2671 })), UNDEF);
if (tru(get(s_2666, W[927], &C[1568]))) { set(g_1664, W[231], S(W[250]), &C[1569]);
(void)({ auto a_3215 = js_mcall(b251(E[1], N((num(l_2668) * 0.55f)), l_2668), W[268], M_map, 1, Vs({ at_1668 })); auto a_3216 = N((W_2672 * 1.35f)); auto a_3217 = js_call(E[2], 1, Vs({ c_2671 })); auto a_3218 = UNDEF; b244(a_3215, a_3216, a_3217, a_3218); });
set(g_1664, W[231], S(W[229]), &C[1570]); }
if (tru(get(s_2666, W[928], &C[1571]))) { V q_2674 = RAINBOW_1718; (void)q_2674;
set(g_1664, W[231], S(W[250]), &C[1572]);
{ int i_2675 = 0; (void)i_2675; for (; ((i_2675 < 5)); i_2675++) { (void)({ auto a_3219 = js_mcall(b251(E[1], N(((num(l_2668) * (float)(i_2675)) / (float)(5))), N(((num(l_2668) * (float)((i_2675 + 1))) / (float)(5)))), W[268], M_map, 1, Vs({ at_1668 })); auto a_3220 = N(W_2672); auto a_3221 = js_call(E[2], 1, Vs({ idx(q_2674, i_2675) })); auto a_3222 = UNDEF; b244(a_3219, a_3220, a_3221, a_3222); }); } }
set(g_1664, W[231], S(W[229]), &C[1573]); }
if (tru(get(s_2666, W[929], &C[1574]))) { set(g_1664, W[231], S(W[250]), &C[1575]);
{ float v_2676 = 0.12f; (void)v_2676; for (; ((v_2676 < num(l_2668))); ({ auto t_3223 = (v_2676 + 0.16f); v_2676 = t_3223; t_3223; })) { (void)({ auto a_3225 = js_mcall(b251(E[1], N(v_2676), N((v_2676 + 0.035f))), W[268], M_map, 1, Vs({ at_1668 })); auto a_3226 = N(W_2672); auto a_3227 = js_call(E[2], 1, Vs({ ({ auto t_3224 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ get(b_2665, W[786], &C[1576]), S(W[350]) })); tru(t_3224) ? t_3224 : b240(c_2671, N(0.3f)); }) })); auto a_3228 = UNDEF; b244(a_3225, a_3226, a_3227, a_3228); }); } }
set(g_1664, W[231], S(W[229]), &C[1577]); }
if (tru(get(s_2666, W[930], &C[1578]))) { { V l_3229 = js_arr(Vs({ N(0.3f), N(0.72f) }), 2); if (l_3229.t != T_OBJ || l_3229.o->kind != K_ARR) js_bad("for of"); else for (int i_3230 = 0; i_3230 < l_3229.o->n; i_3230++) { V v_2677 = l_3229.o->v[i_3230]; (void)v_2677; { V k_2678 = b243(idx(b251(E[1], N((num(l_2668) * num(v_2677))), N(((num(l_2668) * num(v_2677)) + 0.01f))), 0)); (void)k_2678;
(void)b246(idx(k_2678, 0), idx(k_2678, 1), N((0.09f * num(S_1665))), js_call(E[2], 1, Vs({ z1_2670 }))); } } } }
if (tru(get(s_2666, W[931], &C[1579]))) { { int i_2679 = 1; (void)i_2679; for (; ((i_2679 < 4)); i_2679++) { V z_2680 = js_mcall(b251(E[1], N(((num(l_2668) * (float)(i_2679)) / (float)(4))), N((((num(l_2668) * (float)(i_2679)) / (float)(4)) + 0.05f))), W[268], M_map, 1, Vs({ at_1668 })); (void)z_2680;
set(g_1664, W[231], S(W[250]), &C[1580]);
(void)b244(z_2680, N(W_2672), js_call(E[2], 1, Vs({ z1_2670 })), UNDEF);
set(g_1664, W[231], S(W[229]), &C[1581]); } } }
if (tru(get(s_2666, W[932], &C[1582]))) { (void)({ auto a_3232 = js_mcall(b251(E[1], N((num(l_2668) - 0.05f)), l_2668), W[268], M_map, 1, Vs({ at_1668 })); auto a_3233 = N((W_2672 * 0.95f)); auto a_3234 = js_call(E[2], 1, Vs({ b240(c_2671, N(0.22f)) })); auto a_3235 = UNDEF; b244(a_3232, a_3233, a_3234, a_3235); }); }
if ((tru(get(s_2666, W[933], &C[1583])) && !tru(get(s_2666, W[926], &C[1584])))) { (void)({ auto a_3236 = js_mcall(b251(E[1], l_2668, N(mn((float)(1), num(js_add(l_2668, 0.03f))))), W[268], M_map, 1, Vs({ at_1668 })); auto a_3237 = N((W_2672 * 0.86f)); auto a_3238 = js_call(E[2], 1, Vs({ PALE_1656 })); auto a_3239 = UNDEF; b244(a_3236, a_3237, a_3238, a_3239); }); }
if (tru(get(s_2666, W[934], &C[1585]))) { (void)({ auto a_3240 = js_mcall(b251(E[1], N((num(l_2668) - 0.03f)), l_2668), W[268], M_map, 1, Vs({ at_1668 })); auto a_3241 = N((W_2672 * 0.98f)); auto a_3242 = js_call(E[2], 1, Vs({ z1_2670 })); auto a_3243 = UNDEF; b244(a_3240, a_3241, a_3242, a_3243); }); }
return UNDEF;
}
static V w396(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b396(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:314 */
static V b397(V *E, V b_2681) {
if (!tru(js_call(E[0], 1, Vs({ b_2681 })))) { (void)b389(b_2681, E[1], E[2]); }
return UNDEF;
}
static V w397(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b397(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, avatar-draw.js:308 */
static V b392(V B_2651, V m_2652, V L_2653, V far_2654) {
V q_2655 = get(B_2651, W[784], &C[1539]); (void)q_2655;
V D_2656 = get(B_2651, W[787], &C[1540]); (void)D_2656;
V skin_2657 = idx(get(get(P_1640, W[647], &C[1541]), W[468], &C[1542]), get(get(get(B_2651, W[786], &C[1543]), W[329], &C[1544]), W[328], &C[1545])); (void)skin_2657;
V p_2658 = b249(idx(q_2655, js_add(get(I_1642, W[824], &C[1546]), m_2652)), idx(q_2655, js_add(get(I_1642, W[826], &C[1547]), m_2652)), idx(q_2655, js_add(get(I_1642, W[828], &C[1548]), m_2652)), (float)(12), 0.7f); (void)p_2658;
float w_2659 = ((0.36f * num(get(D_2656, W[783], &C[1549]))) * num(S_1665)); (void)w_2659;
V dim_2660 = js_fn(w393, Vs({ far_2654 }), 1); (void)dim_2660;
(void)({ auto a_3208 = js_mcall(p_2658, W[268], M_map, 1, Vs({ at_1668 })); auto a_3209 = N(w_2659); auto a_3210 = js_call(dim_2660, 1, Vs({ skin_2657 })); auto a_3211 = UNDEF; b244(a_3208, a_3209, a_3210, a_3211); });
V plain_2661 = js_fn(w394, Vs({ m_2652 }), 1); (void)plain_2661;
(void)js_call(L_2653, 2, Vs({ S(W[362]), js_fn(w395, Vs({ plain_2661, m_2652, far_2654 }), 3) }));
(void)js_call(L_2653, 2, Vs({ S(W[350]), js_fn(w396, Vs({ val(w_2659), p_2658, dim_2660 }), 3) }));
(void)js_call(L_2653, 2, Vs({ S(W[362]), js_fn(w397, Vs({ plain_2661, m_2652, far_2654 }), 3) }));
return UNDEF;
}
static V w392(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b392((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:319 */
static V b399(V *E, V b_2688) {
if ((tru(get(b_2688, W[791], &C[1600])) && (eq(get(get(b_2688, W[791], &C[1601]), W[171], &C[1602]), S(W[350]))))) { return UNDEF; }
V c_2689 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2688, W[786], &C[1603]), S(W[354]) })); (void)c_2689;
(void)b379(E[0], N((-0.12f)), N(0.16f), (0.03f + (0.06f * num(get(get(get(b_2688, W[786], &C[1604]), W[354], &C[1605]), W[24], &C[1606])))), c_2689, 0.3f);
return UNDEF;
}
static V w399(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b399(E, (n > 0 ? A[0] : UNDEF))); }
/* on1, avatar-draw.js:322 */
static V b401(V *E, V v_2702, V a_2703, V k_2704) {
if (k_2704.t == T_UNDEF) k_2704 = N((float)(0)); return b243(js_mcall(E[0], W[468], M_none, 3, Vs({ v_2702, a_2703, js_add(E[1], k_2704) })));
}
static V w401(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b401(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* around, avatar-draw.js:326 */
static V b402(V *E, V v_2706, float w_2707, V col_2708) {
V p_2709 = js_arr(nullptr, 0); (void)p_2709;
{ int k_2710 = (-5); (void)k_2710; for (; ((k_2710 <= 5)); k_2710++) { float a_2711 = ((((float)(k_2710) / (float)(5)) * PI_1651) / (float)(2)); (void)a_2711;
V F_2712 = get(get(E[0], W[904], &C[1630]), W[578], &C[1631]); (void)F_2712;
(void)js_mcall(p_2709, W[239], M_push, 1, Vs({ js_call(E[1], 2, Vs({ v_2706, N((a_2711 - atan2f(num(idx(get(F_2712, W[804], &C[1632]), 0)), num(idx(get(F_2712, W[804], &C[1633]), 2))))) })) })); } }
(void)b244(p_2709, N((w_2707 * num(S_1665))), col_2708, UNDEF);
return UNDEF;
}
static V w402(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b402(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* seen, avatar-draw.js:326 */
static V b403(V *E, V v_2713, V a_2714) {
V p_2715 = js_mcall(E[0], W[468], M_none, 3, Vs({ v_2713, a_2714, E[1] })); (void)p_2715;
return (((num(idx(js_call(sub_1644, 2, Vs({ p_2715, js_mcall(E[0], W[905], M_none, 1, Vs({ v_2713 })) })), 2)) > 0.06f)) ? b243(p_2715) : NUL_());
return UNDEF;
}
static V w403(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b403(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:327 */
static V b404(V *E, V v_2722) {
return js_call(E[0], 2, Vs({ v_2722, N(num(E[1])) }));
}
static V w404(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b404(E, (n > 0 ? A[0] : UNDEF))); }
/* neck, avatar-draw.js:331 */
static V b405(V *E, float d_2732, V w_2733, V col_2734) {
return b245(js_arr(Vs({ js_call(E[0], 2, Vs({ N(1.02f), N((-num(w_2733))) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2732 * 0.7f))), N(((-num(w_2733)) * 0.6f)) })), js_call(E[0], 2, Vs({ N((1.02f - d_2732)), N((float)(0)) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2732 * 0.7f))), N((num(w_2733) * 0.6f)) })), js_call(E[0], 2, Vs({ N(1.02f), w_2733 })) }), 5), col_2734, N((0.05f * num(S_1665))));
}
static V w405(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b405(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:321 */
static V b400(V *E, V b_2690) {
V s_2691 = idx(SHIRT_1719, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2690, W[786], &C[1609]), S(W[350]) }))); (void)s_2691;
V A_2692 = get(get(b_2690, W[786], &C[1610]), W[350], &C[1611]); (void)A_2692;
V c_2693 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2690, W[786], &C[1612]), S(W[350]) })); (void)c_2693;
V z_2694 = b242(get(b_2690, W[786], &C[1613]), S(W[350]), c_2693); (void)z_2694;
V more_2695 = js_add(js_add(({ auto t_3248 = get(s_2691, W[877], &C[1614]); tru(t_3248) ? t_3248 : N((float)(0)); }), 0.02f), (0.2f * (num(get(A_2692, W[24], &C[1615])) - 0.3f))); (void)more_2695;
V base_2696 = (tru(get(s_2691, W[925], &C[1616])) ? b375(c_2693) : c_2693); (void)base_2696;
V front_2697 = get(E[0], W[702], &C[1617]); (void)front_2697;
V on1_2698 = js_fn(w401, Vs({ E[0], more_2695 }), 2); (void)on1_2698;
V sh_2699 = js_mcall(js_arr(Vs({ idx(E[1], get(I_1642, W[824], &C[1618])), idx(E[1], get(I_1642, W[825], &C[1619])) }), 2), W[268], M_map, 1, Vs({ at_1668 })); (void)sh_2699;
if (tru(get(s_2691, W[936], &C[1620]))) { (void)b379(E[0], N((float)(0)), N(0.1f), 0.02f, E[2], 0.16f);
(void)b379(E[0], N(0.5f), N(0.98f), (-0.02f), E[2], 0.16f);
(void)b244(sh_2699, N(((0.42f * num(get(E[3], W[783], &C[1621]))) * num(S_1665))), E[2], UNDEF); }
if (tru(get(s_2691, W[937], &C[1622]))) { V p_2705 = b243(js_call(add_1643, 3, Vs({ js_mcall(E[0], W[905], M_none, 1, Vs({ N(0.98f) })), get(E[0], W[804], &C[1623]), N((-0.35f)) }))); (void)p_2705;
(void)b246(idx(p_2705, 0), idx(p_2705, 1), N((0.62f * num(S_1665))), b240(c_2693, N(0.14f))); }
(void)b379(E[0], N((num(get(s_2691, W[938], &C[1624])) - (0.1f * (num(get(A_2692, W[24], &C[1625])) - 0.5f)))), N((tru(get(s_2691, W[936], &C[1626])) ? 0.78f : 0.96f)), num(more_2695), base_2696, 0.22f);
if (!tru(get(s_2691, W[936], &C[1627]))) { (void)b244(js_arr(Vs({ idx(sh_2699, 0), b243(js_mcall(E[0], W[905], M_none, 1, Vs({ N(0.98f) }))), idx(sh_2699, 1) }), 3), N((num(js_add((0.46f * num(get(E[3], W[783], &C[1628]))), more_2695)) * num(S_1665))), (tru(get(s_2691, W[928], &C[1629])) ? idx(RAINBOW_1718, 0) : base_2696), UNDEF); }
V around_2700 = js_fn(w402, Vs({ E[0], on1_2698 }), 2); (void)around_2700;
V seen_2701 = js_fn(w403, Vs({ E[0], more_2695 }), 2); (void)seen_2701;
if (tru(get(s_2691, W[928], &C[1634]))) { { int i_2716 = 4; (void)i_2716; for (; ((i_2716 >= 0)); i_2716--) { (void)b379(E[0], js_add(get(s_2691, W[938], &C[1635]), 0.02f), js_call(mix_1649, 3, Vs({ get(s_2691, W[938], &C[1636]), N(0.9f), N(((float)((5 - i_2716)) / (float)(5))) })), num(js_add(more_2695, (0.004f * (float)((4 - i_2716))))), idx(RAINBOW_1718, i_2716), 0.06f); } } }
if (tru(get(s_2691, W[929], &C[1637]))) { V col_2717 = ({ auto t_3249 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ get(b_2690, W[786], &C[1638]), S(W[350]) })); tru(t_3249) ? t_3249 : b240(c_2693, N(0.3f)); }); (void)col_2717;
{ int i_2718 = 0; (void)i_2718; for (; ((i_2718 < 5)); i_2718++) { (void)js_call(around_2700, 3, Vs({ N((0.02f + ((float)(i_2718) * 0.2f))), N(0.07f), col_2717 })); } }
{ int k_2719 = 0; (void)k_2719; for (; ((k_2719 < 10)); k_2719++) { float a_2720 = (((float)(k_2719) / (float)(10)) * TAU_1652); (void)a_2720;
V p_2721 = js_mcall(js_mcall(js_arr(Vs({ N((float)(0)), N(0.3f), N(0.6f), N(0.9f) }), 4), W[268], M_map, 1, Vs({ js_fn(w404, Vs({ seen_2701, val(a_2720) }), 2) })), W[272], M_filter, 1, Vs({ js_global("Boolean") })); (void)p_2721;
if (((js_len(p_2721) > (float)(1)))) { (void)b244(p_2721, N((0.07f * num(S_1665))), col_2717, UNDEF); } } } }
if (tru(get(s_2691, W[930], &C[1639]))) { { int i_2723 = 0; (void)i_2723; for (; ((i_2723 < 4)); i_2723++) { { int k_2724 = 0; (void)k_2724; for (; ((k_2724 < 9)); k_2724++) { V p_2725 = js_call(seen_2701, 2, Vs({ N((0.05f + ((float)(i_2723) * 0.25f))), N(((((float)(k_2724) + ((float)((i_2723 % 2)) / (float)(2))) / (float)(9)) * TAU_1652)) })); (void)p_2725;
if (tru(p_2725)) { (void)b246(idx(p_2725, 0), idx(p_2725, 1), N((0.085f * num(S_1665))), z_2694); } } } } } }
if (tru(get(s_2691, W[936], &C[1640]))) { { V l_3250 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3250.t != T_OBJ || l_3250.o->kind != K_ARR) js_bad("for of"); else for (int i_3251 = 0; i_3251 < l_3250.o->n; i_3251++) { V m_2726 = l_3250.o->v[i_3251]; (void)m_2726; { { V l_3253 = js_arr(Vs({ N((float)(0)), N(PI_1651) }), 2); if (l_3253.t != T_OBJ || l_3253.o->kind != K_ARR) js_bad("for of"); else for (int i_3254 = 0; i_3254 < l_3253.o->n; i_3254++) { V z0_2727 = l_3253.o->v[i_3254]; (void)z0_2727; { V a_2728 = js_add(z0_2727, (num(m_2726) * (tru(z0_2727) ? (-0.6f) : 0.6f))); (void)a_2728;
V F_2729 = js_mcall(E[0], W[468], M_none, 3, Vs({ N(0.74f), a_2728, more_2695 })); (void)F_2729;
V G2_2730 = js_mcall(E[0], W[468], M_none, 3, Vs({ N(1.02f), a_2728, N((-0.12f)) })); (void)G2_2730;
if (((num(idx(js_call(sub_1644, 2, Vs({ F_2729, js_mcall(E[0], W[905], M_none, 1, Vs({ N(0.74f) })) })), 2)) > (-0.05f)))) { (void)b244(js_arr(Vs({ b243(F_2729), b243(G2_2730) }), 2), N((0.24f * num(S_1665))), base_2696, UNDEF); } } } } } } } }
if (tru(front_2697)) { V neck_2731 = js_fn(w405, Vs({ on1_2698 }), 1); (void)neck_2731;
if (((((!tru(get(s_2691, W[939], &C[1641])) && !tru(get(s_2691, W[933], &C[1642]))) && !tru(get(s_2691, W[937], &C[1643]))) && !tru(get(s_2691, W[940], &C[1644]))) && !tru(get(s_2691, W[936], &C[1645])))) { (void)js_call(neck_2731, 3, Vs({ N(0.13f), N(0.5f), b240(E[2], N(0.06f)) })); }
if (tru(get(s_2691, W[936], &C[1646]))) { (void)js_call(neck_2731, 3, Vs({ N(0.28f), N(0.6f), E[2] })); }
if (tru(get(s_2691, W[940], &C[1647]))) { (void)({ auto a_3256 = js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(0.96f), N((float)(0)) })), js_call(on1_2698, 2, Vs({ N((-0.06f)), N((float)(0)) })) }), 2); auto a_3257 = N((0.05f * num(S_1665))); auto a_3258 = b240(c_2693, N(0.2f)); auto a_3259 = UNDEF; b244(a_3256, a_3257, a_3258, a_3259); });
{ V l_3260 = js_arr(Vs({ N(0.74f), N(0.5f), N(0.26f), N(0.04f) }), 4); if (l_3260.t != T_OBJ || l_3260.o->kind != K_ARR) js_bad("for of"); else for (int i_3261 = 0; i_3261 < l_3260.o->n; i_3261++) { V v_2735 = l_3260.o->v[i_3261]; (void)v_2735; { V p_2736 = js_call(on1_2698, 2, Vs({ v_2735, N((float)(0)) })); (void)p_2736;
(void)b246(idx(p_2736, 0), idx(p_2736, 1), N((0.055f * num(S_1665))), z_2694); } } } }
if (tru(get(s_2691, W[941], &C[1648]))) { (void)js_call(neck_2731, 3, Vs({ N(0.16f), N(0.4f), E[2] }));
{ V l_3263 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3263.t != T_OBJ || l_3263.o->kind != K_ARR) js_bad("for of"); else for (int i_3264 = 0; i_3264 < l_3263.o->n; i_3264++) { V m_2737 = l_3263.o->v[i_3264]; (void)m_2737; { (void)({ auto a_3266 = js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(1.04f), N((num(m_2737) * 0.62f)) })), js_call(on1_2698, 2, Vs({ N(0.8f), N((num(m_2737) * 0.34f)) })), js_call(on1_2698, 2, Vs({ N(0.92f), N((num(m_2737) * 0.04f)) })) }), 3); auto a_3267 = b240(c_2693, N(0.1f)); auto a_3268 = N((0.05f * num(S_1665))); b245(a_3266, a_3267, a_3268); }); } } } }
if (tru(get(s_2691, W[933], &C[1649]))) { (void)b245(js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(1.03f), N((-0.55f)) })), js_call(on1_2698, 2, Vs({ N(0.45f), N((float)(0)) })), js_call(on1_2698, 2, Vs({ N(1.03f), N(0.55f) })) }), 3), ((tru(get(s_2691, W[926], &C[1650])) && (!eq(z_2694, DARK_1654))) ? z_2694 : PALE_1656), N((0.05f * num(S_1665))));
{ V l_3269 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3269.t != T_OBJ || l_3269.o->kind != K_ARR) js_bad("for of"); else for (int i_3270 = 0; i_3270 < l_3269.o->n; i_3270++) { V m_2738 = l_3269.o->v[i_3270]; (void)m_2738; { (void)({ auto a_3272 = js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(1.03f), N((num(m_2738) * 0.5f)) })), js_call(on1_2698, 2, Vs({ N(0.42f), N((num(m_2738) * 0.02f)) })), js_call(on1_2698, 2, Vs({ N(0.7f), N((num(m_2738) * 0.75f)) })), js_call(on1_2698, 2, Vs({ N(0.95f), N((num(m_2738) * 0.85f)) })) }), 4); auto a_3273 = b240(c_2693, N(0.22f)); auto a_3274 = N((0.05f * num(S_1665))); b245(a_3272, a_3273, a_3274); }); } } }
{ V l_3275 = js_arr(Vs({ N(0.3f), N(0.1f) }), 2); if (l_3275.t != T_OBJ || l_3275.o->kind != K_ARR) js_bad("for of"); else for (int i_3276 = 0; i_3276 < l_3275.o->n; i_3276++) { V v_2739 = l_3275.o->v[i_3276]; (void)v_2739; { V p_2740 = js_call(on1_2698, 2, Vs({ v_2739, N(0.06f) })); (void)p_2740;
(void)b246(idx(p_2740, 0), idx(p_2740, 1), N((0.06f * num(S_1665))), z_2694); } } }
(void)({ auto a_3278 = js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(0.42f), N(0.02f) })), js_call(on1_2698, 2, Vs({ N((-0.18f)), N((float)(0)) })) }), 2); auto a_3279 = N((0.045f * num(S_1665))); auto a_3280 = b240(c_2693, N(0.3f)); auto a_3281 = UNDEF; b244(a_3278, a_3279, a_3280, a_3281); }); }
if (tru(get(s_2691, W[939], &C[1651]))) { (void)js_call(neck_2731, 3, Vs({ N(0.34f), N(0.42f), E[2] }));
(void)({ auto a_3282 = js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(1.02f), N(0.55f) })), js_call(on1_2698, 2, Vs({ N(0.62f), N(0.02f) })), js_call(on1_2698, 2, Vs({ N(0.2f), N((-0.7f)) })) }), 3); auto a_3283 = N((0.17f * num(S_1665))); auto a_3284 = b240(c_2693, N(0.16f)); auto a_3285 = UNDEF; b244(a_3282, a_3283, a_3284, a_3285); });
(void)({ auto a_3286 = js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(1.02f), N((-0.55f)) })), js_call(on1_2698, 2, Vs({ N(0.66f), N((-0.05f)) })) }), 2); auto a_3287 = N((0.17f * num(S_1665))); auto a_3288 = b240(c_2693, N(0.16f)); auto a_3289 = UNDEF; b244(a_3286, a_3287, a_3288, a_3289); }); }
if (tru(get(s_2691, W[937], &C[1652]))) { (void)js_call(neck_2731, 3, Vs({ N(0.12f), N(0.5f), b240(E[2], N(0.06f)) }));
{ V l_3290 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3290.t != T_OBJ || l_3290.o->kind != K_ARR) js_bad("for of"); else for (int i_3291 = 0; i_3291 < l_3290.o->n; i_3291++) { V m_2741 = l_3290.o->v[i_3291]; (void)m_2741; { (void)b244(js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(0.9f), N((num(m_2741) * 0.3f)) })), js_call(on1_2698, 2, Vs({ N(0.66f), N((num(m_2741) * 0.3f)) })) }), 2), N((0.06f * num(S_1665))), z_2694, UNDEF); } } }
(void)({ auto a_3293 = js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(0.3f), N((-0.5f)) })), js_call(on1_2698, 2, Vs({ N(0.3f), N(0.5f) })), js_call(on1_2698, 2, Vs({ N(0.06f), N(0.85f) })), js_call(on1_2698, 2, Vs({ N(0.06f), N((-0.85f)) })) }), 4); auto a_3294 = b240(c_2693, N(0.12f)); auto a_3295 = N((0.08f * num(S_1665))); b245(a_3293, a_3294, a_3295); }); }
if (tru(get(s_2691, W[942], &C[1653]))) { V p_2742 = js_call(on1_2698, 2, Vs({ N(0.55f), N((float)(0)) })); (void)p_2742;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(p_2742, 0), idx(p_2742, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ N(atan2f(num(idx(get(get(get(E[0], W[904], &C[1654]), W[578], &C[1655]), W[802], &C[1656]), 0)), num(idx(get(get(get(E[0], W[904], &C[1657]), W[578], &C[1658]), W[802], &C[1659]), 1)))) }));
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ js_call(cl_1650, 3, Vs({ idx(get(get(get(E[0], W[904], &C[1660]), W[578], &C[1661]), W[94], &C[1662]), 0), N(0.12f), N((float)(1)) })), N((float)(1)) }));
if ((eq(get(s_2691, W[942], &C[1663]), S(W[943])))) { (void)b301((0.3f * num(S_1665))); } else { (void)b300((0.36f * num(S_1665)), 0.45f); }
set(g_1664, W[233], z_2694, &C[1664]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr); }
if (tru(get(s_2691, W[934], &C[1665]))) { V p_2743 = js_call(on1_2698, 2, Vs({ N(0.56f), N((float)(0)) })); (void)p_2743;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
set(g_1664, W[232], val((0.1f * num(S_1665))), &C[1666]);
set(g_1664, W[234], z_2694, &C[1667]);
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[851], M_ellipse, 7, Vs({ idx(p_2743, 0), idx(p_2743, 1), N(((0.27f * num(S_1665)) * mx(0.1f, num(idx(get(get(get(E[0], W[904], &C[1668]), W[578], &C[1669]), W[94], &C[1670]), 0))))), N((0.27f * num(S_1665))), N((float)(0)), N((float)(0)), N(TAU_1652) }));
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr);
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr); } }
if (tru(get(s_2691, W[931], &C[1671]))) { { int i_2744 = 0; (void)i_2744; for (; ((i_2744 < 5)); i_2744++) { float v_2745 = (0.02f + ((float)(i_2744) * 0.19f)); (void)v_2745;
V p_2746 = js_arr(nullptr, 0); (void)p_2746;
{ int k_2747 = (-5); (void)k_2747; for (; ((k_2747 <= 5)); k_2747++) { float a_2748 = ((((float)(k_2747) / (float)(5)) * PI_1651) / (float)(2)); (void)a_2748;
V F_2749 = get(get(E[0], W[904], &C[1672]), W[578], &C[1673]); (void)F_2749;
float y_2750 = atan2f(num(idx(get(F_2749, W[804], &C[1674]), 0)), num(idx(get(F_2749, W[804], &C[1675]), 2))); (void)y_2750;
(void)js_mcall(p_2746, W[239], M_push, 1, Vs({ js_call(on1_2698, 2, Vs({ N(v_2745), N((a_2748 - y_2750)) })) })); } }
(void)b244(p_2746, N((0.13f * num(S_1665))), z_2694, UNDEF); } } }
if (tru(get(s_2691, W[932], &C[1676]))) { (void)b379(E[0], N((num(get(s_2691, W[938], &C[1677])) - 0.02f)), js_add(get(s_2691, W[938], &C[1678]), 0.06f), num(more_2695), b240(c_2693, N(0.22f)), 0.2f); }
if (tru(get(s_2691, W[939], &C[1679]))) { (void)b379(E[0], N(0.13f), N(0.2f), num(js_add(more_2695, 0.02f)), DARK_1654, 0.1f);
if (tru(front_2697)) { { V l_3296 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3296.t != T_OBJ || l_3296.o->kind != K_ARR) js_bad("for of"); else for (int i_3297 = 0; i_3297 < l_3296.o->n; i_3297++) { V m_2751 = l_3296.o->v[i_3297]; (void)m_2751; { (void)b244(js_arr(Vs({ js_call(on1_2698, 3, Vs({ N(0.16f), N((num(m_2751) * 0.06f)), N(0.04f) })), js_call(on1_2698, 3, Vs({ N((-0.12f)), N((num(m_2751) * 0.22f)), N(0.06f) })) }), 2), N((0.12f * num(S_1665))), DARK_1654, UNDEF); } } } } }
if (tru(get(s_2691, W[279], &C[1680]))) { (void)b379(E[0], N(0.3f), N(0.35f), num(more_2695), b240(c_2693, N(0.22f)), 0.1f); }
if (tru(get(s_2691, W[925], &C[1681]))) { (void)b379(E[0], N((-0.06f)), N(0.3f), num(js_add(more_2695, 0.03f)), c_2693, 0.2f);
{ V l_3299 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3299.t != T_OBJ || l_3299.o->kind != K_ARR) js_bad("for of"); else for (int i_3300 = 0; i_3300 < l_3299.o->n; i_3300++) { V m_2752 = l_3299.o->v[i_3300]; (void)m_2752; { { V l_3302 = js_arr(Vs({ N((float)(0)), N(PI_1651) }), 2); if (l_3302.t != T_OBJ || l_3302.o->kind != K_ARR) js_bad("for of"); else for (int i_3303 = 0; i_3303 < l_3302.o->n; i_3303++) { V z0_2753 = l_3302.o->v[i_3303]; (void)z0_2753; { V a_2754 = js_add(z0_2753, (num((tru(z0_2753) ? N((-num(m_2752))) : m_2752)) * 0.55f)); (void)a_2754;
V p_2755 = js_mcall(E[0], W[468], M_none, 3, Vs({ N(0.72f), a_2754, js_add(more_2695, 0.02f) })); (void)p_2755;
if (((num(idx(js_call(sub_1644, 2, Vs({ p_2755, js_mcall(E[0], W[905], M_none, 1, Vs({ N(0.72f) })) })), 2)) > (-0.02f)))) { (void)b244(js_arr(Vs({ b243(p_2755), b243(js_mcall(E[0], W[468], M_none, 3, Vs({ N(1.02f), a_2754, N(0.04f) }))) }), 2), N((0.16f * num(S_1665))), c_2693, UNDEF); } } } } } } }
if (((num(idx(get(get(get(E[0], W[904], &C[1682]), W[578], &C[1683]), W[804], &C[1684]), 2)) > 0.06f))) { (void)b245(js_arr(Vs({ js_call(on1_2698, 2, Vs({ N(0.3f), N((-0.75f)) })), js_call(on1_2698, 2, Vs({ N(0.74f), N((-0.6f)) })), js_call(on1_2698, 2, Vs({ N(0.74f), N(0.6f) })), js_call(on1_2698, 2, Vs({ N(0.3f), N(0.75f) })) }), 4), c_2693, N((0.08f * num(S_1665))));
{ V l_3305 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3305.t != T_OBJ || l_3305.o->kind != K_ARR) js_bad("for of"); else for (int i_3306 = 0; i_3306 < l_3305.o->n; i_3306++) { V m_2756 = l_3305.o->v[i_3306]; (void)m_2756; { V p_2757 = js_call(on1_2698, 2, Vs({ N(0.72f), N((num(m_2756) * 0.55f)) })); (void)p_2757;
(void)b246(idx(p_2757, 0), idx(p_2757, 1), N((0.065f * num(S_1665))), z_2694); } } } } }
return UNDEF;
}
static V w400(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b400(E, (n > 0 ? A[0] : UNDEF))); }
/* body, avatar-draw.js:316 */
static V b398(V B_2682, V L_2683, V T_2684) {
V D_2685 = get(B_2682, W[787], &C[1586]); (void)D_2685;
V skin_2686 = idx(get(get(P_1640, W[647], &C[1587]), W[468], &C[1588]), get(get(get(B_2682, W[786], &C[1589]), W[329], &C[1590]), W[328], &C[1591])); (void)skin_2686;
V q_2687 = get(B_2682, W[784], &C[1592]); (void)q_2687;
if ((((eq(get(B_2682, W[935], &C[1593]), S(W[350]))) || (eq(get(B_2682, W[935], &C[1594]), S(W[354])))) || (tru(get(B_2682, W[796], &C[1595])) && (tru(get(get(B_2682, W[796], &C[1596]), W[350], &C[1597])) || tru(get(get(B_2682, W[796], &C[1598]), W[354], &C[1599])))))) { (void)b379(T_2684, N((float)(0)), N(0.95f), (-0.03f), S(W[875]), 0.16f); }
(void)js_call(L_2683, 2, Vs({ S(W[354]), js_fn(w399, Vs({ T_2684 }), 1) }));
(void)({ auto a_3244 = js_arr(Vs({ b243(js_mcall(T_2684, W[905], M_none, 1, Vs({ N(0.98f) }))), b243(idx(q_2687, get(I_1642, W[823], &C[1607]))) }), 2); auto a_3245 = N(((0.5f * num(get(D_2685, W[783], &C[1608]))) * num(S_1665))); auto a_3246 = b240(skin_2686, N(0.12f)); auto a_3247 = UNDEF; b244(a_3244, a_3245, a_3246, a_3247); });
(void)js_call(L_2683, 2, Vs({ S(W[350]), js_fn(w400, Vs({ T_2684, q_2687, skin_2686, D_2685 }), 4) }));
return UNDEF;
}
static V w398(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b398((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b407(V s_2766, V p_2767) {
return js_add(s_2766, idx(p_2767, 1));
}
static V w407(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b407((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b408(V s_2768, V p_2769) {
return js_add(s_2768, idx(p_2769, 1));
}
static V w408(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b408((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hem, avatar-draw.js:345 */
static V b406(V B_2758) {
V h_2759 = get(B_2758, W[791], &C[1685]); (void)h_2759;
if (((!tru(h_2759) || !tru(get(h_2759, W[675], &C[1686]))) || !tru(get(h_2759, W[287], &C[1687])))) { return UNDEF; }
V c_2760 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2758, W[786], &C[1688]), get(h_2759, W[171], &C[1689]) })); (void)c_2760;
V top_2761 = js_mcall(get(h_2759, W[287], &C[1690]), W[268], M_map, 1, Vs({ at_1668 })); (void)top_2761;
V bot_2762 = js_mcall(get(h_2759, W[675], &C[1691]), W[268], M_map, 1, Vs({ at_1668 })); (void)bot_2762;
(void)b245(b376(js_mcall(top_2761, W[269], M_concat, 1, Vs({ bot_2762 }))), c_2760, N((0.14f * num(S_1665))));
float inside_2763 = ((num(js_mcall(get(h_2759, W[675], &C[1692]), W[902], M_reduce, 2, Vs({ js_fn(w407, nullptr, 0), N((float)(0)) }))) / (float)(8)) - (num(js_mcall(get(h_2759, W[287], &C[1693]), W[902], M_reduce, 2, Vs({ js_fn(w408, nullptr, 0), N((float)(0)) }))) / (float)(8))); (void)inside_2763;
V low_2764 = b376(bot_2762); (void)low_2764;
(void)b245(low_2764, b240(c_2760, N((((inside_2763 < (float)(0))) ? 0.1f : 0.25f))), N((0.06f * num(S_1665))));
V kind_2765 = ((eq(get(h_2759, W[171], &C[1694]), S(W[354]))) ? js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2758, W[786], &C[1695]), S(W[354]) })) : S(W[412])); (void)kind_2765;
if (((eq(kind_2765, S(W[618]))) || (eq(kind_2765, S(W[619]))))) { V col_2770 = ({ auto t_3308 = js_mcall(P_1640, W[31], M_trim, 2, Vs({ get(B_2758, W[786], &C[1696]), S(W[354]) })); tru(t_3308) ? t_3308 : b240(c_2760, N(0.24f)); }); (void)col_2770;
{ int i_2771 = 0; (void)i_2771; for (; ((i_2771 < 8)); i_2771++) { if ((((num(idx(idx(get(h_2759, W[675], &C[1697]), i_2771), 2)) - num(idx(idx(get(B_2758, W[784], &C[1698]), get(I_1642, W[821], &C[1699])), 2))) > (-0.1f)))) { (void)b244(js_arr(Vs({ idx(top_2761, i_2771), idx(bot_2762, i_2771) }), 2), N((((eq(kind_2765, S(W[618]))) ? 0.08f : 0.05f) * num(S_1665))), col_2770, UNDEF); } } } }
return UNDEF;
}
static V w406(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b406((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:347 */
static bool b411(V s_2778) {
return (eq(get(s_2778, W[105], &C[1701]), S(W[869])));
}
static V w411(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b411((n > 0 ? A[0] : UNDEF))); }
/* cape, avatar-draw.js:347 */
static V b410(V B_2774) {
V l_2775 = js_mcall(get(B_2774, W[790], &C[1700]), W[272], M_filter, 1, Vs({ js_fn(w411, nullptr, 0) })); (void)l_2775;
if (!tru(js_len(l_2775))) { return UNDEF; }
V c_2776 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2774, W[786], &C[1702]), S(W[186]) })); (void)c_2776;
V n_2777 = get(idx(l_2775, 0), W[314], &C[1703]); (void)n_2777;
{ int i_2779 = 0; (void)i_2779; for (; (((float)(i_2779) < (js_len(l_2775) - (float)(1)))); i_2779++) { V a_2780 = js_mcall(get(idx(l_2775, i_2779), W[675], &C[1704]), W[268], M_map, 1, Vs({ at_1668 })); (void)a_2780;
V b_2781 = js_mcall(get(idx(l_2775, (i_2779 + 1)), W[675], &C[1705]), W[268], M_map, 1, Vs({ at_1668 })); (void)b_2781;
{ int k_2782 = 0; (void)k_2782; for (; (((float)(k_2782) < num(n_2777))); k_2782++) { (void)b245(js_arr(Vs({ idx(a_2780, k_2782), idx(b_2781, k_2782), idx(b_2781, (k_2782 + 1)), idx(a_2780, (k_2782 + 1)) }), 4), (tru((i_2779 % 2)) ? b240(c_2776, N(0.07f)) : c_2776), N((0.06f * num(S_1665)))); } } } }
return UNDEF;
}
static V w410(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b410((n > 0 ? A[0] : UNDEF))); }
/* q0, avatar-draw.js:346 */
static V b409(V b_2772, V i_2773) {
return idx(get(b_2772, W[784], &C[1709]), i_2773);
}
static V w409(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b409((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* p, avatar-draw.js:351 */
static V b414(V *E, V v_2797) {
return js_mcall(E[0], W[468], M_none, 3, Vs({ v_2797, N((float)(0)), E[1] }));
}
static V w414(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b414(E, (n > 0 ? A[0] : UNDEF))); }
/* flat, avatar-draw.js:351 */
static V b415(V *E, V v_2798, V fn_2799) {
if (((num(idx(get(E[0], W[804], &C[1721]), 2)) < 0.05f))) { return UNDEF; }
V o_2800 = b243(js_call(E[1], 1, Vs({ v_2798 }))); (void)o_2800;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(o_2800, 0), idx(o_2800, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ N(atan2f(num(idx(get(E[0], W[802], &C[1722]), 0)), num(idx(get(E[0], W[802], &C[1723]), 1)))) }));
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ N(((num(S_1665) * num(E[2])) * num(js_call(cl_1650, 3, Vs({ idx(get(E[0], W[94], &C[1724]), 0), N(0.15f), N((float)(1)) }))))), N((num(S_1665) * num(E[2]))) }));
(void)js_call(fn_2799, 0, nullptr);
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w415(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b415(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:352 */
static V b416(V *E) {
{ V l_3312 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3312.t != T_OBJ || l_3312.o->kind != K_ARR) js_bad("for of"); else for (int i_3313 = 0; i_3313 < l_3312.o->n; i_3313++) { V m_2801 = l_3312.o->v[i_3313]; (void)m_2801; { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((num(m_2801) * 0.06f)), N((-0.09f)) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N((num(m_2801) * 0.3f)), N((-0.28f)), N((num(m_2801) * 0.56f)), N((-0.36f)), N((num(m_2801) * 0.54f)), N((-0.08f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((num(m_2801) * 0.5f)), N(0.02f), N((num(m_2801) * 0.54f)), N(0.12f) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N((num(m_2801) * 0.56f)), N(0.38f), N((num(m_2801) * 0.3f)), N(0.28f), N((num(m_2801) * 0.06f)), N(0.09f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], E[0], &C[1725]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); } } }
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[258], M_roundRect, 5, Vs({ N((-0.12f)), N((-0.12f)), N(0.24f), N(0.24f), N(0.08f) }));
set(g_1664, W[233], b240(E[0], N(0.3f)), &C[1726]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w416(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b416(E)); }
/* a function, avatar-draw.js:353 */
static V b417(V *E) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.06f)), N(0.05f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.06f), N(0.05f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.17f), N(0.95f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((float)(0)), N(1.15f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((-0.17f)), N(0.95f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], E[0], &C[1727]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.14f)), N((-0.12f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.14f), N((-0.12f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.07f), N(0.1f) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((-0.07f)), N(0.1f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], b240(E[0], N(0.25f)), &C[1728]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w417(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b417(E)); }
/* loop, avatar-draw.js:354 */
static V b418(V *E, V v0_2802, V v1_2803, float n_2804, float w_2805, V col_2806) {
V o_2807 = js_arr(nullptr, 0); (void)o_2807;
{ int i_2808 = 0; (void)i_2808; for (; (((float)(i_2808) <= n_2804)); i_2808++) { V a_2809 = js_call(mix_1649, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2808) / n_2804)) })); (void)a_2809;
V v_2810 = js_call(mix_1649, 3, Vs({ v0_2802, v1_2803, N(cosf(((num(a_2809) * PI_1651) / (float)(3)))) })); (void)v_2810;
V q_2811 = js_mcall(E[0], W[468], M_none, 3, Vs({ v_2810, N((num(a_2809) * 0.8f)), E[1] })); (void)q_2811;
if (((num(idx(js_call(sub_1644, 2, Vs({ q_2811, js_mcall(E[0], W[905], M_none, 1, Vs({ v_2810 })) })), 2)) > (-0.08f)))) { (void)js_mcall(o_2807, W[239], M_push, 1, Vs({ b243(q_2811) })); } } }
(void)b244(o_2807, N((w_2805 * num(S_1665))), col_2806, UNDEF);
return UNDEF;
}
static V w418(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b418(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:355 */
static V b419(V *E) {
(void)b246(N((float)(0)), N((float)(0)), N(((eq(E[0], S(W[597]))) ? 0.24f : 0.11f)), ((eq(E[0], S(W[597]))) ? S(W[894]) : E[1]));
if ((eq(E[0], S(W[597])))) { (void)b300(0.14f, 0.45f);
set(g_1664, W[233], S(W[944]), &C[1729]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr); }
return UNDEF;
}
static V w419(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b419(E)); }
/* a function, avatar-draw.js:357 */
static V b420(V *E, V q_2819, float i_2820) {
if (((eq(get(q_2819, W[171], &C[1731]), S(W[186]))) && ((num(idx(get(get(get(E[0], W[904], &C[1732]), W[578], &C[1733]), W[804], &C[1734]), 2)) > (-0.2f))))) { (void)b283(q_2819, b240(E[1], N((tru(fmodf(i_2820, (float)(2))) ? 0.12f : (float)(0))))); }
return UNDEF;
}
static V w420(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b420(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, avatar-draw.js:358 */
static V b421(V *E) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.5f)), N((-0.16f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.02f), N(0.5f), N((-0.16f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.06f), N(0.5f) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.58f), N((-0.06f)), N(0.5f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], E[0], &C[1737]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
{ V l_3315 = js_arr(Vs({ js_arr(Vs({ N((-0.2f)), N(0.05f) }), 2), js_arr(Vs({ N(0.2f), N(0.05f) }), 2), js_arr(Vs({ N((float)(0)), N(0.28f) }), 2) }), 3); if (l_3315.t != T_OBJ || l_3315.o->kind != K_ARR) js_bad("for of"); else for (int i_3316 = 0; i_3316 < l_3315.o->n; i_3316++) { V t_3317 = l_3315.o->v[i_3316]; V x_2821 = idx(t_3317, 0); (void)x_2821; V y_2822 = idx(t_3317, 1); (void)y_2822; { (void)b246(x_2821, y_2822, N(0.05f), b241(E[0])); } } }
return UNDEF;
}
static V w421(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b421(E)); }
/* a function, avatar-draw.js:349 */
static V b413(V *E, V b_2786) {
if ((eq(js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2786, W[786], &C[1706]), S(W[186]) })), S(W[599])))) { if (tru(get(E[0], W[702], &C[1707]))) { V c_2795 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2786, W[786], &C[1708]), S(W[186]) })); (void)c_2795;
V l_2796 = js_mcall(js_arr(Vs({ b409(b_2786, get(I_1642, W[824], &C[1710])), js_mcall(E[0], W[905], M_none, 1, Vs({ N(0.94f) })), b409(b_2786, get(I_1642, W[825], &C[1711])) }), 3), W[268], M_map, 1, Vs({ at_1668 })); (void)l_2796;
(void)b244(b249(({ V t_3309 = js_arr(nullptr, 0); js_push_all(t_3309, idx(l_2796, 0)); js_push(t_3309, N((float)(0))); t_3309; }), js_arr(Vs({ idx(idx(l_2796, 1), 0), js_add(idx(idx(l_2796, 1), 1), (0.12f * num(S_1665))), N((float)(0)) }), 3), ({ V t_3310 = js_arr(nullptr, 0); js_push_all(t_3310, idx(l_2796, 2)); js_push(t_3310, N((float)(0))); t_3310; }), (float)(8), 0.4f), N((0.16f * num(S_1665))), c_2795, UNDEF);
(void)b246(idx(idx(l_2796, 1), 0), js_add(idx(idx(l_2796, 1), 1), (0.06f * num(S_1665))), N((0.12f * num(S_1665))), S(W[894])); }
return UNDEF; }
V kind_2787 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2786, W[786], &C[1712]), S(W[186]) })); (void)kind_2787;
V c_2788 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(b_2786, W[786], &C[1713]), S(W[186]) })); (void)c_2788;
V s_2789 = b279(num(get(get(get(b_2786, W[786], &C[1714]), W[186], &C[1715]), W[24], &C[1716]))); (void)s_2789;
V F_2790 = get(get(E[0], W[904], &C[1717]), W[578], &C[1718]); (void)F_2790;
if ((eq(kind_2787, S(W[344])))) { return UNDEF; }
V fat_2791 = js_add(({ auto t_3311 = get(idx(SHIRT_1719, js_mcall(P_1640, W[23], M_none, 2, Vs({ get(b_2786, W[786], &C[1719]), S(W[350]) }))), W[877], &C[1720]); tru(t_3311) ? t_3311 : N((float)(0)); }), 0.06f); (void)fat_2791;
V p_2792 = js_fn(w414, Vs({ E[0], fat_2791 }), 2); (void)p_2792;
V flat_2793 = js_fn(w415, Vs({ F_2790, p_2792, s_2789 }), 3); (void)flat_2793;
if ((eq(kind_2787, S(W[353])))) { (void)js_call(flat_2793, 2, Vs({ N(0.93f), js_fn(w416, Vs({ c_2788 }), 1) })); }
if ((eq(kind_2787, S(W[594])))) { (void)js_call(flat_2793, 2, Vs({ N(0.93f), js_fn(w417, Vs({ c_2788 }), 1) })); }
V loop_2794 = js_fn(w418, Vs({ E[0], fat_2791 }), 2); (void)loop_2794;
if (((eq(kind_2787, S(W[596]))) || (eq(kind_2787, S(W[597]))))) { (void)js_call(loop_2794, 5, Vs({ N(1.04f), N(((eq(kind_2787, S(W[597]))) ? 0.52f : 0.78f)), N((float)(12)), N(((eq(kind_2787, S(W[597]))) ? 0.1f : 0.06f)), ((eq(kind_2787, S(W[597]))) ? c_2788 : S(W[894])) }));
(void)js_call(flat_2793, 2, Vs({ N(((eq(kind_2787, S(W[597]))) ? 0.48f : 0.74f)), js_fn(w419, Vs({ kind_2787, c_2788 }), 2) })); }
if (((eq(kind_2787, S(W[571]))) || (eq(kind_2787, S(W[600]))))) { { int i_2812 = 0; (void)i_2812; for (; ((i_2812 < 13)); i_2812++) { V a_2813 = js_call(mix_1649, 3, Vs({ N((-1.7f)), N(1.7f), N(((float)(i_2812) / (float)(12))) })); (void)a_2813;
V q_2814 = js_mcall(E[0], W[468], M_none, 3, Vs({ js_call(mix_1649, 3, Vs({ N(1.04f), N(0.56f), N(powr(cosf((((num(a_2813) / 1.7f) * PI_1651) / (float)(2))), 0.8f)) })), N((num(a_2813) * 0.75f)), fat_2791 })); (void)q_2814;
V o_2815 = b243(q_2814); (void)o_2815;
if (((num(idx(js_call(sub_1644, 2, Vs({ q_2814, js_mcall(E[0], W[905], M_none, 1, Vs({ N(0.8f) })) })), 2)) < (-0.1f)))) { continue; }
if ((eq(kind_2787, S(W[600])))) { (void)b246(idx(o_2815, 0), idx(o_2815, 1), N(((0.085f * num(s_2789)) * num(S_1665))), c_2788); } else { float k_2816 = ((0.13f * num(s_2789)) * num(S_1665)); (void)k_2816;
{ int j_2817 = 0; (void)j_2817; for (; ((j_2817 < 5)); j_2817++) { (void)b246(js_add(idx(o_2815, 0), ((cosf(((float)(j_2817) * 1.257f)) * k_2816) * 0.75f)), js_add(idx(o_2815, 1), ((sinf(((float)(j_2817) * 1.257f)) * k_2816) * 0.75f)), N((k_2816 * 0.6f)), (tru((i_2812 % 2)) ? c_2788 : b237(c_2788, PALE_1656, N(0.5f)))); } }
(void)b246(idx(o_2815, 0), idx(o_2815, 1), N((k_2816 * 0.5f)), S(W[463])); } } } }
if ((eq(kind_2787, S(W[595])))) { (void)js_mcall(get(b_2786, W[790], &C[1730]), W[224], M_forEach, 1, Vs({ js_fn(w420, Vs({ E[0], c_2788 }), 2) }));
V y_2818 = b243(js_mcall(E[0], W[905], M_none, 1, Vs({ N(1.f) }))); (void)y_2818;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(y_2818, 0), idx(y_2818, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ N(atan2f(num(idx(get(F_2790, W[802], &C[1735]), 0)), num(idx(get(F_2790, W[802], &C[1736]), 1)))) }));
(void)b247(N((float)(0)), N(((-0.06f) * num(S_1665))), N(((0.6f * powr(num(s_2789), 0.5f)) * num(S_1665))), N(((0.27f * powr(num(s_2789), 0.5f)) * num(S_1665))), N((float)(0)), c_2788);
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr); }
if ((eq(kind_2787, S(W[598])))) { (void)js_call(flat_2793, 2, Vs({ N(0.94f), js_fn(w421, Vs({ c_2788 }), 1) })); }
return UNDEF;
}
static V w413(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b413(E, (n > 0 ? A[0] : UNDEF))); }
/* tie, avatar-draw.js:348 */
static V b412(V B_2783, V L_2784, V T_2785) {
(void)js_call(L_2784, 2, Vs({ S(W[186]), js_fn(w413, Vs({ T_2785 }), 1) }));
return UNDEF;
}
static V w412(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b412((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* P1, avatar-draw.js:363 */
static V b423(V *E, float k_2837) {
return b243(js_call(add_1643, 3, Vs({ E[0], E[1], N((k_2837 * num(E[2]))) })));
}
static V w423(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b423(E, (n > 0 ? num(A[0]) : NAN))); }
/* turned, avatar-draw.js:363 */
static V b424(V *E, V k_2838, V fn_2839) {
V o_2840 = js_call(E[0], 1, Vs({ k_2838 })); (void)o_2840;
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(o_2840, 0), idx(o_2840, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ N(num(E[1])) }));
(void)js_mcall(g_1664, W[303], M_scale, 2, Vs({ N(num(E[2])), N(num(E[2])) }));
(void)js_call(fn_2839, 0, nullptr);
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w424(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b424(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:364 */
static bool b425(V v_2845) {
return (eq(get(v_2845, W[171], &C[1749]), S(W[361])));
}
static V w425(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b425((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:365 */
static V b426(V *E) {
(void)b300(0.34f, 0.45f);
set(g_1664, W[233], E[0], &C[1753]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w426(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b426(E)); }
/* a function, avatar-draw.js:366 */
static V b427(V *E) {
{ int i_2848 = 0; (void)i_2848; for (; ((i_2848 < 6)); i_2848++) { (void)b246(N((cosf(((float)(i_2848) * 1.047f)) * 0.22f)), N((sinf(((float)(i_2848) * 1.047f)) * 0.22f)), N(0.16f), E[0]); } }
(void)b246(N((float)(0)), N((float)(0)), N(0.15f), S(W[463]));
return UNDEF;
}
static V w427(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b427(E)); }
/* a function, avatar-draw.js:366 */
static V b428(V *E) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((-0.22f)), N((-0.3f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(0.22f), N((-0.3f)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((float)(0)), N(0.35f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], S(W[945]), &C[1754]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)b246(N((float)(0)), N((-0.42f)), N(0.28f), E[0]);
(void)b246(N((float)(0)), N((-0.72f)), N(0.2f), b237(E[0], PALE_1656, N(0.55f)));
return UNDEF;
}
static V w428(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b428(E)); }
/* a function, avatar-draw.js:367 */
static V b429(V *E) {
float w_2849 = (sinf((num(({ auto t_3318 = get(E[0], W[222], &C[1755]); tru(t_3318) ? t_3318 : N((float)(0)); })) * (float)(7))) * 0.08f); (void)w_2849;
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((float)(0)), N((float)(0)) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N(0.4f), N(((-0.16f) + w_2849)), N(0.7f), N((0.16f - w_2849)), N(1.1f), N(w_2849) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(1.1f), N((0.68f + w_2849)) }));
(void)js_mcall(g_1664, W[298], M_bezierCurveTo, 6, Vs({ N(0.7f), N((0.84f - w_2849)), N(0.4f), N((0.52f + w_2849)), N((float)(0)), N(0.68f) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], E[1], &C[1756]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
return UNDEF;
}
static V w429(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b429(E)); }
/* a function, avatar-draw.js:368 */
static V b430(V *E) {
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[227], M_arc, 5, Vs({ N((float)(0)), N(0.55f), N(1.25f), N(PI_1651), N(TAU_1652) }));
{ int i_2850 = 0; (void)i_2850; for (; ((i_2850 < 4)); i_2850++) { (void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N(((1.25f - 0.3125f) - ((float)(i_2850) * 0.625f))), N(0.32f), N((0.625f - ((float)(i_2850) * 0.625f))), N(0.55f) })); } }
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], E[0], &C[1757]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
{ V l_3319 = js_arr(Vs({ N((-0.31f)), N(0.31f) }), 2); if (l_3319.t != T_OBJ || l_3319.o->kind != K_ARR) js_bad("for of"); else for (int i_3320 = 0; i_3320 < l_3319.o->n; i_3320++) { V x_2851 = l_3319.o->v[i_3320]; (void)x_2851; { (void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((float)(0)), N((-0.7f)) }));
(void)js_mcall(g_1664, W[252], M_quadraticCurveTo, 4, Vs({ N((num(x_2851) * 1.9f)), N((-0.3f)), N((num(x_2851) * (float)(2))), N(0.52f) }));
set(g_1664, W[232], val(0.04f), &C[1758]);
set(g_1664, W[234], b240(E[0], N(0.25f)), &C[1759]);
(void)js_mcall(g_1664, W[236], M_stroke, 0, nullptr); } } }
return UNDEF;
}
static V w430(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b430(E)); }
/* hold, avatar-draw.js:362 */
static V b422(V B_2823) {
V kind_2824 = js_mcall(P_1640, W[23], M_none, 2, Vs({ get(B_2823, W[786], &C[1738]), S(W[361]) })); (void)kind_2824;
if ((eq(kind_2824, S(W[344])))) { return UNDEF; }
V c_2825 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2823, W[786], &C[1739]), S(W[361]) })); (void)c_2825;
float s_2826 = (1.25f * num(b279(num(get(get(get(B_2823, W[786], &C[1740]), W[361], &C[1741]), W[24], &C[1742]))))); (void)s_2826;
V q_2827 = get(B_2823, W[784], &C[1743]); (void)q_2827;
V F_2828 = get(js_mcall(B_2823, W[820], M_none, 0, nullptr), W[578], &C[1744]); (void)F_2828;
V h_2829 = idx(q_2827, get(I_1642, W[829], &C[1745])); (void)h_2829;
V e_2830 = js_call(unit_1646, 1, Vs({ js_call(sub_1644, 2, Vs({ h_2829, idx(q_2827, get(I_1642, W[827], &C[1746])) })) })); (void)e_2830;
V up_2831 = js_call(unit_1646, 1, Vs({ js_call(add_1643, 3, Vs({ js_call(add_1643, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2828, W[802], &C[1747]), N(0.9f) })), e_2830, N(0.35f) })) })); (void)up_2831;
V P1_2832 = js_fn(w423, Vs({ h_2829, up_2831, val(s_2826) }), 3); (void)P1_2832;
V a_2833 = js_call(P1_2832, 1, Vs({ N((float)(0)) })); (void)a_2833;
float z_2834 = atan2f((num(idx(js_call(P1_2832, 1, Vs({ N((float)(1)) })), 0)) - num(idx(a_2833, 0))), (num(idx(a_2833, 1)) - num(idx(js_call(P1_2832, 1, Vs({ N((float)(1)) })), 1)))); (void)z_2834;
float K_2835 = (num(S_1665) * s_2826); (void)K_2835;
V turned_2836 = js_fn(w424, Vs({ P1_2832, val(z_2834), val(K_2835) }), 3); (void)turned_2836;
if ((eq(kind_2824, S(W[634])))) { V t_2841 = js_mcall(get(B_2823, W[790], &C[1748]), W[330], M_find, 1, Vs({ js_fn(w425, nullptr, 0) })); (void)t_2841;
if ((!tru(t_2841) || !tru(get(t_2841, W[675], &C[1750])))) { return UNDEF; }
V p_2842 = js_mcall(get(t_2841, W[675], &C[1751]), W[268], M_map, 1, Vs({ at_1668 })); (void)p_2842;
V o_2843 = idx(p_2842, (js_len(p_2842) - (float)(1))); (void)o_2843;
V d_2844 = idx(p_2842, (js_len(p_2842) - (float)(2))); (void)d_2844;
(void)b244(p_2842, N((0.045f * num(S_1665))), DARK_1654, UNDEF);
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ idx(o_2843, 0), idx(o_2843, 1) }));
(void)js_mcall(g_1664, W[302], M_rotate, 1, Vs({ N(atan2f((num(idx(o_2843, 0)) - num(idx(d_2844, 0))), (num(idx(d_2844, 1)) - num(idx(o_2843, 1))))) }));
(void)b247(N((float)(0)), N(((-0.75f) * K_2835)), N((0.68f * K_2835)), N((0.82f * K_2835)), N((float)(0)), c_2825);
(void)js_mcall(g_1664, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_1664, W[226], M_moveTo, 2, Vs({ N((float)(0)), N(((-0.02f) * K_2835)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N(((-0.12f) * K_2835)), N((0.12f * K_2835)) }));
(void)js_mcall(g_1664, W[241], M_lineTo, 2, Vs({ N((0.12f * K_2835)), N((0.12f * K_2835)) }));
(void)js_mcall(g_1664, W[235], M_closePath, 0, nullptr);
set(g_1664, W[233], c_2825, &C[1752]);
(void)js_mcall(g_1664, W[167], M_fill, 0, nullptr);
(void)b247(N(((-0.26f) * K_2835)), N(((-1.02f) * K_2835)), N((0.11f * K_2835)), N((0.2f * K_2835)), N(0.5f), b237(c_2825, PALE_1656, N(0.6f)));
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF; }
if ((eq(kind_2824, S(W[635])))) { (void)b244(js_arr(Vs({ js_call(P1_2832, 1, Vs({ N((-0.15f)) })), js_call(P1_2832, 1, Vs({ N(0.6f) })) }), 2), N((0.17f * K_2835)), DARK_1654, UNDEF);
V o_2846 = js_call(P1_2832, 1, Vs({ N(0.8f) })); (void)o_2846;
(void)b246(idx(o_2846, 0), idx(o_2846, 1), N((0.23f * K_2835)), c_2825); }
if ((eq(kind_2824, S(W[638])))) { (void)b244(js_arr(Vs({ js_call(P1_2832, 1, Vs({ N((-0.2f)) })), js_call(P1_2832, 1, Vs({ N(0.95f) })) }), 2), N((0.1f * K_2835)), DARK_1654, UNDEF);
(void)js_call(turned_2836, 2, Vs({ N(1.15f), js_fn(w426, Vs({ c_2825 }), 1) })); }
if ((eq(kind_2824, S(W[637])))) { V o_2847 = js_call(P1_2832, 1, Vs({ N(0.5f) })); (void)o_2847;
(void)b246(idx(o_2847, 0), idx(o_2847, 1), N((0.38f * K_2835)), c_2825);
(void)b246(N((num(idx(o_2847, 0)) - (0.12f * K_2835))), N((num(idx(o_2847, 1)) - (0.13f * K_2835))), N((0.09f * K_2835)), b237(c_2825, PALE_1656, N(0.6f))); }
if ((eq(kind_2824, S(W[636])))) { (void)b244(js_arr(Vs({ js_call(P1_2832, 1, Vs({ N((-0.35f)) })), js_call(P1_2832, 1, Vs({ N(0.75f) })) }), 2), N((0.08f * K_2835)), S(W[461]), UNDEF);
(void)js_call(turned_2836, 2, Vs({ N(0.9f), js_fn(w427, Vs({ c_2825 }), 1) })); }
if ((eq(kind_2824, S(W[641])))) { (void)js_call(turned_2836, 2, Vs({ N(0.42f), js_fn(w428, Vs({ c_2825 }), 1) })); }
if ((eq(kind_2824, S(W[639])))) { (void)b244(js_arr(Vs({ js_call(P1_2832, 1, Vs({ N((-0.3f)) })), js_call(P1_2832, 1, Vs({ N(1.7f) })) }), 2), N((0.08f * K_2835)), DARK_1654, UNDEF);
(void)js_call(turned_2836, 2, Vs({ N(1.68f), js_fn(w429, Vs({ B_2823, c_2825 }), 2) })); }
if ((eq(kind_2824, S(W[640])))) { (void)b244(js_arr(Vs({ js_call(P1_2832, 1, Vs({ N((-0.25f)) })), js_call(P1_2832, 1, Vs({ N(1.75f) })) }), 2), N((0.08f * K_2835)), DARK_1654, UNDEF);
(void)js_call(turned_2836, 2, Vs({ N(1.75f), js_fn(w430, Vs({ c_2825 }), 1) })); }
return UNDEF;
}
static V w422(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b422((n > 0 ? A[0] : UNDEF))); }
/* L, avatar-draw.js:375 */
static V b432(V *E, V part_2875, V fn_2876) {
if ((tru(get(E[0], W[796], &C[1776])) && tru(idx(get(E[0], W[796], &C[1777]), part_2875)))) { return UNDEF; }
if ((!tru(E[1]) || (!eq(get(E[2], W[171], &C[1778]), part_2875)))) { return js_call(fn_2876, 1, Vs({ E[0] })); }
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ N((float)(0)), get(E[2], W[948], &C[1779]) }));
(void)js_call(fn_2876, 1, Vs({ E[0] }));
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
(void)js_mcall(g_1664, W[301], M_translate, 2, Vs({ N((float)(0)), N((num(get(E[2], W[948], &C[1780])) - (sgn(num(({ auto t_3324 = get(E[2], W[948], &C[1781]); tru(t_3324) ? t_3324 : N((float)(1)); }))) * num(get(E[2], W[257], &C[1782]))))) }));
(void)js_call(fn_2876, 1, Vs({ get(E[2], W[947], &C[1783]) }));
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w432(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b432(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* front, avatar-draw.js:376 */
static bool b433(V *E, V m_2877) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1642, W[828], &C[1790]), m_2877)), 2), idx(idx(E[0], js_add(get(I_1642, W[826], &C[1791]), m_2877)), 2))) / (float)(2)) > (num(js_call(mix_1649, 3, Vs({ E[1], E[2], N(0.4f) }))) - 0.12f)));
}
static V w433(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b433(E, (n > 0 ? A[0] : UNDEF))); }
/* high, avatar-draw.js:376 */
static bool b434(V *E, V m_2878) {
return ((num(idx(idx(E[0], js_add(get(I_1642, W[828], &C[1792]), m_2878)), 2)) > num(js_add(idx(idx(E[0], get(I_1642, W[823], &C[1793])), 2), (0.35f * num(get(get(E[1], W[787], &C[1794]), W[482], &C[1795])))))));
}
static V w434(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b434(E, (n > 0 ? A[0] : UNDEF))); }
/* fore, avatar-draw.js:376 */
static bool b435(V *E, V m_2879) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1642, W[832], &C[1796]), m_2879)), 2), idx(idx(E[0], js_add(get(I_1642, W[834], &C[1797]), m_2879)), 2))) / (float)(2)) > num(js_add(E[1], 0.75f))));
}
static V w435(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b435(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:117 */
static V b298(V *E, V s_2108, float i_2109) {
if (((eq(get(s_2108, W[171], &C[1809]), S(W[161]))) && (eq(B((!!tru(get(s_2108, W[702], &C[1810])))), E[0])))) { (void)b283(s_2108, (((eq(get(s_2108, W[105], &C[1811]), S(W[867]))) && tru(fmodf(i_2109, (float)(2)))) ? b240(E[1], N(0.1f)) : E[1])); }
return UNDEF;
}
static V w298(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b298(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* locks, avatar-draw.js:117 */
static V b297(V B_2105, V front_2106) {
V c_2107 = js_mcall(P_1640, W[30], M_none, 2, Vs({ get(B_2105, W[786], &C[1807]), S(W[161]) })); (void)c_2107;
(void)js_mcall(get(B_2105, W[790], &C[1808]), W[224], M_forEach, 1, Vs({ js_fn(w298, Vs({ front_2106, c_2107 }), 2) }));
return UNDEF;
}
static V w297(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b297((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b437(V b_2882) {
(void)b297(b_2882, B(false));
return UNDEF;
}
static V w437(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b437((n > 0 ? A[0] : UNDEF))); }
/* hangBack, avatar-draw.js:378 */
static V b436(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w437, nullptr, 0) }));
return UNDEF;
}
static V w436(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b436(E)); }
/* a function, avatar-draw.js:378 */
static V b440(V *E, V s_2884) {
if ((eq(get(s_2884, W[171], &C[1813]), S(W[346])))) { (void)b283(s_2884, js_mcall(P_1640, W[30], M_none, 2, Vs({ get(E[0], W[786], &C[1814]), S(W[346]) }))); }
return UNDEF;
}
static V w440(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b440(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b439(V b_2883) {
return js_mcall(get(b_2883, W[790], &C[1812]), W[224], M_forEach, 1, Vs({ js_fn(w440, Vs({ b_2883 }), 1) }));
}
static V w439(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b439((n > 0 ? A[0] : UNDEF))); }
/* wires, avatar-draw.js:378 */
static V b438(V *E) {
return js_call(E[0], 2, Vs({ S(W[346]), js_fn(w439, nullptr, 0) }));
}
static V w438(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b438(E)); }
/* a function, avatar-draw.js:380 */
static V b442(V *E, V b_2886) {
return b343(b_2886, E[0], B(true));
}
static V w442(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b442(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b443(V *E, V b_2887) {
return b288(b_2887, E[0], B(true));
}
static V w443(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b443(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b444(V *E, V b_2888) {
return b337(b_2888, E[0], B(true));
}
static V w444(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b444(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b445(V *E, V b_2890) {
return b317(b_2890, E[0], num(E[1]), B(false));
}
static V w445(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b445(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b446(V *E, V b_2893) {
return b288(b_2893, E[0], B(false));
}
static V w446(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b446(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b447(V *E, V b_2895) {
return b317(b_2895, E[0], num(E[1]), B(true));
}
static V w447(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b447(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b448(V *E, V b_2896) {
return b318(b_2896, E[0]);
}
static V w448(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b448(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b449(V b_2897) {
return b297(b_2897, B(true));
}
static V w449(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b449((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b450(V b_2898) {

return UNDEF;
}
static V w450(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b450((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b451(V *E, V b_2899) {
return b337(b_2899, E[0], B(false));
}
static V w451(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b451(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b452(V *E, V b_2900) {
return b343(b_2900, E[0], B(false));
}
static V w452(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b452(E, (n > 0 ? A[0] : UNDEF))); }
/* head, avatar-draw.js:379 */
static V b441(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w442, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w443, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[346]), js_fn(w444, Vs({ E[1] }), 1) }));
{ V l_3325 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3325.t != T_OBJ || l_3325.o->kind != K_ARR) js_bad("for of"); else for (int i_3326 = 0; i_3326 < l_3325.o->n; i_3326++) { V m_2889 = l_3325.o->v[i_3326]; (void)m_2889; { (void)js_call(E[0], 2, Vs({ S(W[162]), js_fn(w445, Vs({ E[1], m_2889 }), 2) })); } } }
V o_2885 = js_arr(nullptr, 0); (void)o_2885;
{ int i_2891 = 0; (void)i_2891; for (; ((i_2891 < 40)); i_2891++) { float a_2892 = (((float)(i_2891) / (float)(40)) * TAU_1652); (void)a_2892;
(void)js_mcall(o_2885, W[239], M_push, 1, Vs({ js_mcall(E[1], W[854], M_none, 2, Vs({ N(cosf(a_2892)), N(sinf(a_2892)) })) })); } }
(void)b245(o_2885, idx(get(get(P_1640, W[647], &C[1815]), W[468], &C[1816]), get(get(get(E[2], W[786], &C[1817]), W[329], &C[1818]), W[328], &C[1819])), UNDEF);
if (((tru(E[3])) || ((num(idx(get(E[1], W[804], &C[1820]), 2)) > (-0.45f))))) { (void)b326(E[2], E[0]); }
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w446, Vs({ E[1] }), 1) }));
{ V l_3328 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3328.t != T_OBJ || l_3328.o->kind != K_ARR) js_bad("for of"); else for (int i_3329 = 0; i_3329 < l_3328.o->n; i_3329++) { V m_2894 = l_3328.o->v[i_3329]; (void)m_2894; { (void)js_call(E[0], 2, Vs({ S(W[162]), js_fn(w447, Vs({ E[1], m_2894 }), 2) })); } } }
(void)js_call(E[0], 2, Vs({ S(W[345]), js_fn(w448, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[161]), js_fn(w449, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w450, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[346]), js_fn(w451, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w452, Vs({ E[1] }), 1) }));
return UNDEF;
}
static V w441(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b441(E)); }
/* a function, avatar-draw.js:386 */
static V b453(V b_2903) {
if ((tru(get(b_2903, W[791], &C[1831])) && (eq(get(get(b_2903, W[791], &C[1832]), W[171], &C[1833]), S(W[350]))))) { (void)b406(b_2903); }
return UNDEF;
}
static V w453(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b453((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:386 */
static V b454(V b_2904) {
if ((tru(get(b_2904, W[791], &C[1834])) && (eq(get(get(b_2904, W[791], &C[1835]), W[171], &C[1836]), S(W[354]))))) { (void)b406(b_2904); }
return UNDEF;
}
static V w454(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b454((n > 0 ? A[0] : UNDEF))); }
/* draw, avatar-draw.js:373 */
static V b431(V ctx_2852, V B_2853, V cam_2854, V slide_2855) {
g_1664 = ctx_2852;
S_1665 = get(cam_2854, W[946], &C[1760]);
ox_1666 = get(cam_2854, W[296], &C[1761]);
oy_1667 = get(cam_2854, W[81], &C[1762]);
(void)js_mcall(g_1664, W[228], M_save, 0, nullptr);
set(g_1664, W[231], ({ auto t_3322 = S(W[229]); set(g_1664, W[230], t_3322, &C[1763]); t_3322; }), &C[1764]);
V q_2856 = get(B_2853, W[784], &C[1765]); (void)q_2856;
V two_2857 = ({ auto t_3323 = slide_2855; tru(t_3323) ? get(slide_2855, W[947], &C[1766]) : t_3323; }); (void)two_2857;
set(B_2853, W[482], b254(B_2853), &C[1767]);
if (tru(two_2857)) { set(get(slide_2855, W[947], &C[1769]), W[784], get(B_2853, W[784], &C[1768]), &C[1770]);
set(get(slide_2855, W[947], &C[1772]), W[482], get(B_2853, W[482], &C[1771]), &C[1773]); }
set(B_2853, W[935], (tru(two_2857) ? get(slide_2855, W[171], &C[1774]) : NUL_()), &C[1775]);
V L_2858 = js_fn(w432, Vs({ B_2853, two_2857, slide_2855 }), 3); (void)L_2858;
V H_2859 = get(B_2853, W[482], &C[1784]); (void)H_2859;
V T_2860 = b368(B_2853); (void)T_2860;
V F_2861 = get(T_2860, W[904], &C[1785]); (void)F_2861;
bool facing_2862 = (num(idx(get(get(F_2861, W[482], &C[1786]), W[804], &C[1787]), 2)) >= (-0.08f)); (void)facing_2862;
V chestZ_2863 = idx(idx(q_2856, get(I_1642, W[822], &C[1788])), 2); (void)chestZ_2863;
V hipZ_2864 = idx(idx(q_2856, get(I_1642, W[821], &C[1789])), 2); (void)hipZ_2864;
V front_2865 = js_fn(w433, Vs({ q_2856, chestZ_2863, hipZ_2864 }), 3); (void)front_2865;
V high_2866 = js_fn(w434, Vs({ q_2856, B_2853 }), 2); (void)high_2866;
V fore_2867 = js_fn(w435, Vs({ q_2856, hipZ_2864 }), 2); (void)fore_2867;
if ((!eq(get(cam_2854, W[62], &C[1798]), N((float)(0))))) { V x_2880 = js_add(ox_1666, ((num(js_add(idx(idx(q_2856, get(I_1642, W[821], &C[1799])), 0), (num(js_add(idx(idx(q_2856, get(I_1642, W[834], &C[1800])), 0), idx(idx(q_2856, get(I_1642, W[835], &C[1801])), 0))) / (float)(2)))) / (float)(2)) * num(S_1665))); (void)x_2880;
V h_2881 = js_call(cl_1650, 3, Vs({ N(((float)(1) - (mn(mn(num(idx(idx(q_2856, get(I_1642, W[834], &C[1802])), 1)), num(idx(idx(q_2856, get(I_1642, W[835], &C[1803])), 1))), num(idx(idx(q_2856, get(I_1642, W[821], &C[1804])), 1))) / (float)(5)))), N(0.25f), N((float)(1)) })); (void)h_2881;
set(g_1664, W[248], val(0.16f), &C[1805]);
(void)b247(x_2880, js_add(oy_1667, (0.06f * num(S_1665))), N(((1.7f * num(h_2881)) * num(S_1665))), N(((0.34f * num(h_2881)) * num(S_1665))), N((float)(0)), DARK_1654);
set(g_1664, W[248], val(1), &C[1806]); }
V hangBack_2868 = js_fn(w436, Vs({ L_2858 }), 1); (void)hangBack_2868;
V wires_2869 = js_fn(w438, Vs({ L_2858 }), 1); (void)wires_2869;
V head_2870 = js_fn(w441, Vs({ L_2858, H_2859, B_2853, val(facing_2862) }), 4); (void)head_2870;
bool body0_2871 = (num(idx(get(get(F_2861, W[578], &C[1821]), W[804], &C[1822]), 2)) >= (float)(0)); (void)body0_2871;
if ((body0_2871)) { (void)js_call(L_2858, 2, Vs({ S(W[186]), cape_1730 })); }
if ((facing_2862)) { (void)js_call(hangBack_2868, 0, nullptr); }
bool low_2872 = (num(idx(idx(q_2856, get(I_1642, W[823], &C[1823])), 2)) < (num(chestZ_2863) - 0.5f)); (void)low_2872;
V order_2873 = (((num(js_add(idx(idx(q_2856, get(I_1642, W[832], &C[1824])), 2), idx(idx(q_2856, get(I_1642, W[834], &C[1825])), 2))) < num(js_add(idx(idx(q_2856, get(I_1642, W[833], &C[1826])), 2), idx(idx(q_2856, get(I_1642, W[835], &C[1827])), 2))))) ? js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2) : js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2)); (void)order_2873;
if ((low_2872)) { (void)js_call(head_2870, 0, nullptr); }
{ V l_3331 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3331.t != T_OBJ || l_3331.o->kind != K_ARR) js_bad("for of"); else for (int i_3332 = 0; i_3332 < l_3331.o->n; i_3332++) { V m_2901 = l_3331.o->v[i_3332]; (void)m_2901; { if (!tru(js_call(front_2865, 1, Vs({ m_2901 })))) { if (tru(m_2901)) { (void)js_call(L_2858, 2, Vs({ S(W[361]), hold_1732 })); }
(void)b392(B_2853, m_2901, L_2858, B(true)); } } } }
V farLeg_2874 = (((fabsf(num(idx(get(get(F_2861, W[780], &C[1828]), W[94], &C[1829]), 0))) < 0.8f)) ? idx(order_2873, 0) : N((float)((-1)))); (void)farLeg_2874;
{ V l_3334 = order_2873; if (l_3334.t != T_OBJ || l_3334.o->kind != K_ARR) js_bad("for of"); else for (int i_3335 = 0; i_3335 < l_3334.o->n; i_3335++) { V m_2902 = l_3334.o->v[i_3335]; (void)m_2902; { if (!tru(js_call(fore_2867, 1, Vs({ m_2902 })))) { (void)b381(B_2853, m_2902, L_2858, B(eq(m_2902, farLeg_2874))); } } } }
if ((!eq(idx(idx(q_2856, get(I_1642, W[821], &C[1830])), 1), UNDEF))) { (void)js_call(L_2858, 2, Vs({ S(W[350]), js_fn(w453, nullptr, 0) })); }
(void)js_call(L_2858, 2, Vs({ S(W[354]), js_fn(w454, nullptr, 0) }));
(void)b398(B_2853, L_2858, T_2860);
{ V l_3337 = order_2873; if (l_3337.t != T_OBJ || l_3337.o->kind != K_ARR) js_bad("for of"); else for (int i_3338 = 0; i_3338 < l_3337.o->n; i_3338++) { V m_2905 = l_3337.o->v[i_3338]; (void)m_2905; { if (tru(js_call(fore_2867, 1, Vs({ m_2905 })))) { (void)b381(B_2853, m_2905, L_2858, B(eq(m_2905, farLeg_2874))); } } } }
(void)b412(B_2853, L_2858, T_2860);
(void)js_call(wires_2869, 0, nullptr);
if (!(body0_2871)) { (void)js_call(L_2858, 2, Vs({ S(W[186]), cape_1730 })); }
{ V l_3340 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3340.t != T_OBJ || l_3340.o->kind != K_ARR) js_bad("for of"); else for (int i_3341 = 0; i_3341 < l_3340.o->n; i_3341++) { V m_2906 = l_3340.o->v[i_3341]; (void)m_2906; { if ((tru(js_call(front_2865, 1, Vs({ m_2906 }))) && !tru(js_call(high_2866, 1, Vs({ m_2906 }))))) { if (tru(m_2906)) { (void)js_call(L_2858, 2, Vs({ S(W[361]), hold_1732 })); }
(void)b392(B_2853, m_2906, L_2858, B(false)); } } } }
if (!(low_2872)) { (void)js_call(head_2870, 0, nullptr); }
if (!(facing_2862)) { (void)js_call(hangBack_2868, 0, nullptr); }
{ V l_3343 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3343.t != T_OBJ || l_3343.o->kind != K_ARR) js_bad("for of"); else for (int i_3344 = 0; i_3344 < l_3343.o->n; i_3344++) { V m_2907 = l_3343.o->v[i_3344]; (void)m_2907; { if ((tru(js_call(front_2865, 1, Vs({ m_2907 }))) && tru(js_call(high_2866, 1, Vs({ m_2907 }))))) { if (tru(m_2907)) { (void)js_call(L_2858, 2, Vs({ S(W[361]), hold_1732 })); }
(void)b392(B_2853, m_2907, L_2858, B(false)); } } } }
(void)js_mcall(g_1664, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w431(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b431((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* camera, avatar-draw.js:390 */
static V b455(V B_2908, V view_2909, float R_2910, float cx_2911, V cy_2912, float follow_2913) {
V D_2914 = get(B_2908, W[787], &C[1837]); (void)D_2914;
V q_2915 = get(B_2908, W[784], &C[1838]); (void)q_2915;
V all_2916 = js_mcall(Y_1641, W[841], M_none, 1, Vs({ D_2914 })); (void)all_2916;
V t_3346 = view_2909; V what_2917 = idx(t_3346, 0); (void)what_2917; V r_2918 = idx(t_3346, 1); (void)r_2918;
V k_2919 = get(D_2914, W[482], &C[1839]); (void)k_2919;
V y_2920 = UNDEF; (void)y_2920;
V x_2921 = val(0); (void)x_2921;
V S0_2922 = UNDEF; (void)S0_2922;
V hd_2923 = (tru(q_2915) ? idx(q_2915, get(I_1642, W[823], &C[1840])) : js_arr(Vs({ N((float)(0)), N((num(all_2916) - num(k_2919))), N((float)(0)) }), 3)); (void)hd_2923;
if ((eq(what_2917, S(W[476])))) { float h_2924 = (mx(6.4f, num(js_call(mix_1649, 3, Vs({ N(7.4f), all_2916, N(0.62f) })))) + 0.5f); (void)h_2924;
S0_2922 = val(((((float)(2) * R_2910) * 0.8f) / h_2924));
return js_objlit(KT[279], Vs({ S0_2922, N((cx_2911 - (((num(idx(idx(q_2915, get(I_1642, W[821], &C[1841])), 0)) * 0.35f) * follow_2913) * num(S0_2922)))), js_add(cy_2912, (R_2910 * 0.8f)) }), 3); }
if ((((eq(what_2917, S(W[482]))) || (eq(what_2917, S(W[161])))) || (eq(what_2917, S(W[160]))))) { S0_2922 = val(((R_2910 * 0.72f) / (num(r_2918) * num(k_2919))));
y_2920 = js_add(idx(hd_2923, 1), (((eq(what_2917, S(W[160]))) ? 0.55f : ((eq(what_2917, S(W[161]))) ? 0.18f : (float)(0))) * num(k_2919)));
x_2921 = idx(hd_2923, 0);
V z_2925 = idx(hd_2923, 2); (void)z_2925;
return js_objlit(KT[279], Vs({ S0_2922, N((cx_2911 - (num(x_2921) * num(S0_2922)))), js_add(cy_2912, ((num(y_2920) - (num(z_2925) * 0.16f)) * num(S0_2922))) }), 3); }
if ((eq(what_2917, S(W[362])))) { S0_2922 = val(((R_2910 * 0.7f) / num(r_2918)));
y_2920 = val((num(js_add(idx(idx(q_2915, get(I_1642, W[828], &C[1842])), 1), idx(idx(q_2915, get(I_1642, W[829], &C[1843])), 1))) / (float)(2)));
x_2921 = val((num(js_add(idx(idx(q_2915, get(I_1642, W[828], &C[1844])), 0), idx(idx(q_2915, get(I_1642, W[829], &C[1845])), 0))) / (float)(2)));
return js_objlit(KT[279], Vs({ S0_2922, N((cx_2911 - (num(x_2921) * num(S0_2922)))), js_add(cy_2912, ((num(y_2920) - (num(js_add(idx(idx(q_2915, get(I_1642, W[828], &C[1846])), 2), idx(idx(q_2915, get(I_1642, W[829], &C[1847])), 2))) * 0.08f)) * num(S0_2922))) }), 3); }
if ((eq(what_2917, S(W[578])))) { S0_2922 = val(((R_2910 * 0.64f) / num(r_2918)));
y_2920 = val((num(idx(idx(q_2915, get(I_1642, W[822], &C[1848])), 1)) - 0.55f));
x_2921 = idx(idx(q_2915, get(I_1642, W[822], &C[1849])), 0); }
if ((eq(what_2917, S(W[609])))) { S0_2922 = val(((R_2910 * 0.6f) / ((num(get(D_2914, W[776], &C[1850])) * 0.5f) + 0.55f)));
y_2920 = val(((num(idx(idx(q_2915, get(I_1642, W[821], &C[1851])), 1)) * 0.5f) + 0.2f));
x_2921 = idx(idx(q_2915, get(I_1642, W[821], &C[1852])), 0); }
if ((eq(what_2917, S(W[621])))) { S0_2922 = val(((R_2910 * 0.6f) / num(r_2918)));
y_2920 = val((mn(num(idx(idx(q_2915, get(I_1642, W[834], &C[1853])), 1)), num(idx(idx(q_2915, get(I_1642, W[835], &C[1854])), 1))) + 0.4f));
x_2921 = val((num(js_add(idx(idx(q_2915, get(I_1642, W[834], &C[1855])), 0), idx(idx(q_2915, get(I_1642, W[835], &C[1856])), 0))) / (float)(2))); }
return js_objlit(KT[279], Vs({ S0_2922, N((cx_2911 - (num(x_2921) * num(S0_2922)))), js_add(cy_2912, (num(y_2920) * num(S0_2922))) }), 3);
return UNDEF;
}
static V w455(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b455((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : (float)(0)))); }
/* bez, avatar-draw.js:16 */
static V b248(V a_1774, V b_1775, V c_1776, V d_1777, float n_1778) {
V o_1779 = js_arr(nullptr, 0); (void)o_1779;
{ int i_1780 = 0; (void)i_1780; for (; (((float)(i_1780) <= n_1778)); i_1780++) { float t_1781 = ((float)(i_1780) / n_1778); (void)t_1781;
float u_1782 = ((float)(1) - t_1781); (void)u_1782;
float k0_1783 = ((u_1782 * u_1782) * u_1782); (void)k0_1783;
float k1_1784 = ((((float)(3) * u_1782) * u_1782) * t_1781); (void)k1_1784;
float k2_1785 = ((((float)(3) * u_1782) * t_1781) * t_1781); (void)k2_1785;
float k3_1786 = ((t_1781 * t_1781) * t_1781); (void)k3_1786;
(void)js_mcall(o_1779, W[239], M_push, 1, Vs({ js_arr(Vs({ N(((((k0_1783 * num(idx(a_1774, 0))) + (k1_1784 * num(idx(b_1775, 0)))) + (k2_1785 * num(idx(c_1776, 0)))) + (k3_1786 * num(idx(d_1777, 0))))), N(((((k0_1783 * num(idx(a_1774, 1))) + (k1_1784 * num(idx(b_1775, 1)))) + (k2_1785 * num(idx(c_1776, 1)))) + (k3_1786 * num(idx(d_1777, 1))))) }), 2) })); } }
return o_1779;
return UNDEF;
}
static V w248(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b248((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : (float)(10)))); }
/* a function, avatar-draw.js:52 */
static V b273(V *E, V a_1931) {
return b271(num(a_1931), ({ V t_3361 = js_arr(nullptr, 0); js_push_all(t_3361, E[0]); js_push_all(t_3361, SIDE_1683); t_3361; }));
}
static V w273(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b273(E, (n > 0 ? A[0] : UNDEF))); }
/* edge, avatar-draw.js:52 */
static V b272(V p_3360) {
V front_1930 = p_3360; (void)front_1930; return js_fn(w273, Vs({ front_1930 }), 1);
}
static V w272(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b272(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* a function, avatar-draw.js:55 */
static V b274(V a_1932) {
return ((((num(a_1932) > (-0.45f))) && ((num(a_1932) < 1.1f))) ? b271((1.1f - num(a_1932)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.1f) }), 2), js_arr(Vs({ N(0.55f), N(0.34f) }), 2), js_arr(Vs({ N(1.2f), N(0.5f) }), 2), js_arr(Vs({ N(1.55f), N(0.74f) }), 2) }), 4)) : js_call(b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.74f) }), 2), js_arr(Vs({ N(0.45f), N(0.74f) }), 2), js_arr(Vs({ N(0.8f), N(0.4f) }), 2) }), 3)), 1, Vs({ a_1932 })));
}
static V w274(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b274((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b275(V a_1933) {
return b271(num(a_1933), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.36f) }), 2), js_arr(Vs({ N(0.9f), N(0.34f) }), 2), js_arr(Vs({ N(1.3f), N(0.16f) }), 2), js_arr(Vs({ N(3.2f), N(0.02f) }), 2) }), 4));
}
static V w275(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b275((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b276(V a_1934) {
return b271(num(a_1934), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.58f) }), 2), js_arr(Vs({ N(0.45f), N(0.6f) }), 2), js_arr(Vs({ N(0.95f), N(0.8f) }), 2), js_arr(Vs({ N(3.2f), N(0.74f) }), 2) }), 4));
}
static V w276(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b276((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b277(V a_1935) {
return b271(num(a_1935), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2), js_arr(Vs({ N(1.2f), N((-0.1f)) }), 2), js_arr(Vs({ N(1.6f), N((-0.5f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.7f)) }), 2) }), 5));
}
static V w277(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b277((n > 0 ? A[0] : UNDEF))); }
static __attribute__((noinline)) V part106(void) { return js_objlit(KT[298], Vs({ js_objlit(KT[282], Vs({ S(W[886]), N(1.06f), N((float)(1)) }), 3), js_objlit(KT[283], Vs({ S(W[886]), N(1.1f), N((float)(1)) }), 3), js_objlit(KT[284], Vs({ S(W[886]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[285], Vs({ S(W[67]), N(1.16f) }), 2), js_objlit(KT[286], Vs({ S(W[164]), N(1.07f), N((float)(1)) }), 3), js_objlit(KT[287], Vs({ S(W[886]), N(1.05f), N((float)(1)) }), 3), js_objlit(KT[288], Vs({ S(W[886]), N(1.12f), N((float)(1)) }), 3), js_objlit(KT[289], Vs({ S(W[938]), N(1.2f), N((float)(1)) }), 3), js_objlit(KT[290], Vs({ S(W[883]), N((float)(1)) }), 2), js_objlit(KT[285], Vs({ S(W[950]), N(1.13f) }), 2), js_objlit(KT[291], Vs({ S(W[938]), N(1.12f), S(W[859]) }), 3), js_objlit(KT[291], Vs({ S(W[949]), N(1.08f), S(W[38]) }), 3), js_objlit(KT[291], Vs({ S(W[67]), N(1.13f), S(W[864]) }), 3), js_objlit(KT[291], Vs({ S(W[164]), N(1.05f), S(W[863]) }), 3), js_objlit(KT[292], Vs({ S(W[164]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.18f), N((-0.25f)), N(0.5f) }), 4) }), 1) }), 3), js_objlit(KT[291], Vs({ S(W[949]), N(1.05f), S(W[865]) }), 3), js_objlit(KT[291], Vs({ S(W[949]), N(1.05f), S(W[866]) }), 3), js_objlit(KT[291], Vs({ S(W[886]), N(1.12f), S(W[867]) }), 3), js_objlit(KT[292], Vs({ S(W[949]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.92f), N((-0.1f)), N(0.42f) }), 4), js_arr(Vs({ N(0.72f), N(0.92f), N((-0.1f)), N(0.42f) }), 4) }), 2) }), 3), js_objlit(nullptr, nullptr, 0), js_objlit(KT[293], Vs({ S(W[164]), N(1.03f), N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.12f), N((-0.05f)), N(0.36f) }), 4) }), 1) }), 4), js_objlit(KT[294], Vs({ S(W[886]), N(1.09f), N((float)(1)), S(W[862]) }), 4), js_objlit(KT[291], Vs({ S(W[67]), N(1.07f), S(W[67]) }), 3), js_objlit(KT[295], Vs({ S(W[164]), N(1.06f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.14f), N((-0.2f)), N(0.34f) }), 4) }), 1), S(W[38]) }), 4), js_objlit(KT[296], Vs({ S(W[287]), N(1.1f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[297], Vs({ S(W[886]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[291], Vs({ S(W[938]), N(1.1f), S(W[38]) }), 3), js_objlit(KT[291], Vs({ S(W[67]), N(1.12f), S(W[861]) }), 3) }), 28); }
static __attribute__((noinline)) V part107(void) { return js_arr(Vs({ js_arr(Vs({ N((-0.561f)), N(0.55f) }), 2), js_arr(Vs({ N((-0.465f)), N(0.473f) }), 2), js_arr(Vs({ N((-0.358f)), N(0.412f) }), 2), js_arr(Vs({ N((-0.243f)), N(0.367f) }), 2), js_arr(Vs({ N((-0.123f)), N(0.339f) }), 2), js_arr(Vs({ N(0.f), N(0.33f) }), 2), js_arr(Vs({ N(0.123f), N(0.339f) }), 2), js_arr(Vs({ N(0.243f), N(0.367f) }), 2), js_arr(Vs({ N(0.358f), N(0.412f) }), 2), js_arr(Vs({ N(0.465f), N(0.473f) }), 2), js_arr(Vs({ N(0.561f), N(0.55f) }), 2), js_arr(Vs({ N(0.495f), N(0.61f) }), 2), js_arr(Vs({ N(0.423f), N(0.663f) }), 2), js_arr(Vs({ N(0.345f), N(0.706f) }), 2), js_arr(Vs({ N(0.263f), N(0.741f) }), 2), js_arr(Vs({ N(0.177f), N(0.766f) }), 2), js_arr(Vs({ N(0.089f), N(0.781f) }), 2), js_arr(Vs({ N((-0.f)), N(0.786f) }), 2), js_arr(Vs({ N((-0.089f)), N(0.781f) }), 2), js_arr(Vs({ N((-0.177f)), N(0.766f) }), 2), js_arr(Vs({ N((-0.263f)), N(0.741f) }), 2), js_arr(Vs({ N((-0.345f)), N(0.706f) }), 2), js_arr(Vs({ N((-0.423f)), N(0.663f) }), 2), js_arr(Vs({ N((-0.495f)), N(0.61f) }), 2) }), 24); }
static __attribute__((noinline)) V part108(void) { return js_objlit(KT[316], Vs({ js_objlit(KT[300], Vs({ N(0.38f), N((-0.1f)) }), 2), js_objlit(KT[300], Vs({ N(0.93f), N((-0.1f)) }), 2), js_objlit(KT[301], Vs({ N(0.93f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[302], Vs({ N(0.93f), N((-0.2f)), N((float)(1)), N(0.06f) }), 4), js_objlit(KT[303], Vs({ N(0.93f), N((-0.1f)), N((float)(1)), N(0.1f) }), 4), js_objlit(KT[304], Vs({ N((float)(0)), N((-0.08f)), N((float)(1)) }), 3), js_objlit(KT[305], Vs({ N(0.5f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[306], Vs({ N(0.24f), N((-0.16f)), N((float)(1)) }), 3), js_objlit(KT[307], Vs({ N(0.8f), N((-0.24f)), N((float)(1)), N(0.1f), N((float)(1)) }), 5), js_objlit(KT[308], Vs({ N(0.95f), N((-0.1f)), N((float)(1)), N(0.09f) }), 4), js_objlit(KT[309], Vs({ N(0.42f), N((-0.12f)), N((float)(1)), N(0.04f) }), 4), js_objlit(KT[310], Vs({ N(0.38f), N((float)(0)), N((float)(1)) }), 3), js_objlit(KT[311], Vs({ N(0.4f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[312], Vs({ N(0.4f), N((-0.1f)), S(W[943]) }), 3), js_objlit(KT[312], Vs({ N(0.93f), N((-0.1f)), S(W[698]) }), 3), js_objlit(KT[313], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[314], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)), N((float)(1)) }), 5), js_objlit(KT[315], Vs({ N(0.9f), N((-0.1f)), N((float)(1)) }), 3) }), 18); }
static __attribute__((noinline)) V part109(void) { return js_objlit(KT[330], Vs({ js_objlit(KT[317], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[318], Vs({ N((float)(1)), N((float)(1)), N(0.2f) }), 3), js_objlit(KT[319], Vs({ N((float)(1)), N((float)(1)), N(0.32f) }), 3), js_objlit(KT[319], Vs({ N((float)(1)), N((float)(1)), N(0.85f) }), 3), js_objlit(KT[320], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3), js_objlit(KT[321], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[322], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[323], Vs({ N(0.28f), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[324], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[325], Vs({ N((float)(1)) }), 1), js_objlit(KT[326], Vs({ N((float)(1)), N(0.55f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[327], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[328], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[329], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 14); }
static __attribute__((noinline)) V part110(void) { return js_objlit(KT[331], Vs({ js_arr(Vs({ N(0.97f), N(0.1f) }), 2), js_arr(Vs({ N(0.9f), N(0.16f), S(W[918]) }), 3), js_arr(Vs({ N(0.98f), N(0.26f) }), 2), js_arr(Vs({ N(0.98f), N(0.06f), S(W[917]) }), 3), js_arr(Vs({ N(0.46f), N(0.18f) }), 2), js_arr(Vs({ N((float)(1)), N(0.01f) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.96f), N(0.12f), S(W[919]) }), 3), js_arr(Vs({ N(0.97f), N(0.2f), S(W[920]) }), 3), js_arr(Vs({ N(0.97f), N(0.1f), S(W[921]) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.97f), N(0.12f), S(W[922]) }), 3) }), 14); }
/* the script avatar-draw.js */
static void s456(void) {
line_1669 = js_fn(w244, nullptr, 0); area_1670 = js_fn(w245, nullptr, 0); ball_1671 = js_fn(w246, nullptr, 0); oval_1672 = js_fn(w247, nullptr, 0); headOf_1676 = js_fn(w254, nullptr, 0); on_1677 = js_fn(w259, nullptr, 0); cap_1678 = js_fn(w260, nullptr, 0); rings_1679 = js_fn(w265, nullptr, 0); hangs_1690 = js_fn(w280, nullptr, 0); strand_1691 = js_fn(w283, nullptr, 0); tufts_1692 = js_fn(w285, nullptr, 0); hairTop_1697 = js_fn(w288, nullptr, 0); eye_1702 = js_fn(w302, nullptr, 0); brow_1703 = js_fn(w303, nullptr, 0); nose_1704 = js_fn(w304, nullptr, 0); mouth_1705 = js_fn(w305, nullptr, 0); beard_1706 = js_fn(w307, nullptr, 0); ear_1707 = js_fn(w317, nullptr, 0); glasses_1708 = js_fn(w318, nullptr, 0); marks_1709 = js_fn(w324, nullptr, 0); face_1710 = js_fn(w326, nullptr, 0); phones_1711 = js_fn(w337, nullptr, 0); hat_1713 = js_fn(w343, nullptr, 0); torsoOf_1714 = js_fn(w368, nullptr, 0); hull_1716 = js_fn(w376, nullptr, 0); trunk_1717 = js_fn(w379, nullptr, 0); leg_1722 = js_fn(w381, nullptr, 0); shoe_1723 = js_fn(w385, nullptr, 0); hands_1725 = js_fn(w389, nullptr, 0); arm_1726 = js_fn(w392, nullptr, 0); body_1727 = js_fn(w398, nullptr, 0); hem_1728 = js_fn(w406, nullptr, 0); cape_1730 = js_fn(w410, nullptr, 0); tie_1731 = js_fn(w412, nullptr, 0); hold_1732 = js_fn(w422, nullptr, 0); draw_1733 = js_fn(w431, nullptr, 0); camera_1734 = js_fn(w455, nullptr, 0); 
P_1640 = get(js_global("window"), W[660], &C[1857]);
Y_1641 = get(js_global("window"), W[850], &C[1858]);
V t_3347 = Y_1641; I_1642 = get(t_3347, W[849], &C[1859]); add_1643 = get(t_3347, W[842], &C[1860]); sub_1644 = get(t_3347, W[843], &C[1861]); dot_1645 = get(t_3347, W[68], &C[1862]); unit_1646 = get(t_3347, W[844], &C[1863]); len_1647 = get(t_3347, W[27], &C[1864]); mid_1648 = get(t_3347, W[845], &C[1865]); mix_1649 = get(t_3347, W[846], &C[1866]); cl_1650 = get(t_3347, W[847], &C[1867]);
PI_1651 = 3.14159265f;
TAU_1652 = ((float)(2) * PI_1651);
HOUSE_1653 = ({ auto t_3357 = get(js_global("window"), W[6], &C[1868]); tru(t_3357) ? t_3357 : js_objlit(nullptr, nullptr, 0); });
DARK_1654 = ({ auto t_3358 = get(HOUSE_1653, W[3], &C[1869]); tru(t_3358) ? t_3358 : S(W[0]); });
LIGHT_1655 = ({ auto t_3359 = get(HOUSE_1653, W[4], &C[1870]); tru(t_3359) ? t_3359 : S(W[1]); });
PALE_1656 = S(W[352]);
rgb_1657 = js_fn(w235, nullptr, 0);
tint_1658 = js_fn(w237, nullptr, 0);
lum_1659 = js_fn(w239, nullptr, 0);
down_1660 = js_fn(w240, nullptr, 0);
other_1661 = js_fn(w241, nullptr, 0);
trim_1662 = js_fn(w242, nullptr, 0);
TALL_1663 = js_objlit(KT[280], Vs({ js_arr(Vs({ N((float)(1)), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(0.93f), N(1.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.86f), N(1.2f), N(0.06f) }), 3), js_arr(Vs({ N(0.95f), N(1.05f), N((-0.55f)) }), 3), js_arr(Vs({ N(1.12f), N(0.96f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.98f), N(1.1f), N(0.42f) }), 3), js_arr(Vs({ N(1.06f), N(1.04f), N((-0.34f)) }), 3) }), 7);

S_1665 = val(40);
ox_1666 = val(0);
oy_1667 = val(0);
at_1668 = js_fn(w243, nullptr, 0);




bez_1673 = js_fn(w248, nullptr, 0);
curve_1674 = js_fn(w249, nullptr, 0);
some_1675 = js_fn(w251, nullptr, 0);




smooth_1680 = js_fn(w269, nullptr, 0);
mid2_1681 = js_fn(w270, nullptr, 0);
step_1682 = js_fn(w271, nullptr, 0);
SIDE_1683 = js_arr(Vs({ js_arr(Vs({ N(1.12f), N(0.05f) }), 2), js_arr(Vs({ N(1.35f), N((-0.12f)) }), 2), js_arr(Vs({ N(1.55f), N(0.1f) }), 2), js_arr(Vs({ N(1.95f), N(0.1f) }), 2), js_arr(Vs({ N(2.2f), N((-0.45f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.55f)) }), 2) }), 6);
edge_1684 = js_fn(w272, nullptr, 0);
LINE_1685 = js_objlit(KT[281], Vs({ b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.56f) }), 2), js_arr(Vs({ N(0.7f), N(0.52f) }), 2) }), 2)), b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2) }), 2)), b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.68f) }), 2), js_arr(Vs({ N(0.7f), N(0.6f) }), 2) }), 2)), b272(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.72f) }), 2), js_arr(Vs({ N(0.5f), N(0.46f) }), 2), js_arr(Vs({ N(0.9f), N(0.2f) }), 2) }), 3)), js_fn(w274, nullptr, 0), js_fn(w275, nullptr, 0), js_fn(w276, nullptr, 0), js_fn(w277, nullptr, 0) }), 8);
HAIR_1686 = part106();
HATS_1687 = js_objlit(KT[299], Vs({ N((float)(0)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(2)), N((float)(2)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(3)), N((float)(3)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)) }), 24);
long_1688 = js_fn(w278, nullptr, 0);
big_1689 = js_fn(w279, nullptr, 0);



BASE_1693 = js_arr(Vs({ js_arr(Vs({ N((-0.99f)), N(0.1f) }), 2), js_arr(Vs({ N((-0.98f)), N(0.4f) }), 2), js_arr(Vs({ N((-0.88f)), N(0.65f) }), 2), js_arr(Vs({ N((-0.68f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.42f)), N(0.97f) }), 2), js_arr(Vs({ N((-0.12f)), N(1.04f) }), 2), js_arr(Vs({ N(0.18f), N(1.03f) }), 2), js_arr(Vs({ N(0.47f), N(0.94f) }), 2), js_arr(Vs({ N(0.72f), N(0.76f) }), 2), js_arr(Vs({ N(0.9f), N(0.5f) }), 2), js_arr(Vs({ N(0.98f), N(0.16f) }), 2) }), 11);
TIPS_1694 = js_arr(Vs({ js_arr(Vs({ N((-1.2f)), N(0.33f) }), 2), js_arr(Vs({ N((-1.22f)), N(0.72f) }), 2), js_arr(Vs({ N((-1.05f)), N(1.08f) }), 2), js_arr(Vs({ N((-0.72f)), N(1.36f) }), 2), js_arr(Vs({ N((-0.28f)), N(1.54f) }), 2), js_arr(Vs({ N(0.24f), N(1.58f) }), 2), js_arr(Vs({ N(0.7f), N(1.45f) }), 2), js_arr(Vs({ N(1.02f), N(1.12f) }), 2), js_arr(Vs({ N(1.18f), N(0.74f) }), 2), js_arr(Vs({ N(1.16f), N(0.34f) }), 2) }), 10);
FRONT_1695 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.3f) }), 2), js_arr(Vs({ N(0.8f), N(0.52f) }), 2), js_arr(Vs({ N(0.6f), N(0.62f) }), 2), js_arr(Vs({ N(0.38f), N(0.66f) }), 2), js_arr(Vs({ N(0.14f), N(0.63f) }), 2), js_arr(Vs({ N((-0.08f)), N(0.68f) }), 2), js_arr(Vs({ N((-0.3f)), N(0.66f) }), 2), js_arr(Vs({ N((-0.52f)), N(0.63f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.52f) }), 2), js_arr(Vs({ N((-0.93f)), N(0.28f) }), 2) }), 10);
DROP_1696 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.1f) }), 2), js_arr(Vs({ N(0.76f), N(0.37f) }), 2), js_arr(Vs({ N(0.56f), N(0.45f) }), 2), js_arr(Vs({ N(0.28f), N(0.42f) }), 2), js_arr(Vs({ N(0.06f), N(0.47f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.43f) }), 2), js_arr(Vs({ N((-0.4f)), N(0.47f) }), 2), js_arr(Vs({ N((-0.6f)), N(0.41f) }), 2), js_arr(Vs({ N((-0.86f)), N(0.06f) }), 2) }), 9);

locks_1698 = js_fn(w297, nullptr, 0);
seg_1699 = js_fn(w299, nullptr, 0);
star_1700 = js_fn(w300, nullptr, 0);
heart_1701 = js_fn(w301, nullptr, 0);










HOME_1712 = part107();


under_1715 = js_fn(w375, nullptr, 0);


RAINBOW_1718 = js_arr(Vs({ S(W[349]), S(W[464]), S(W[463]), S(W[461]), S(W[356]) }), 5);
SHIRT_1719 = part108();
SHOE_1720 = part109();
PANTS_1721 = part110();


GRIP_1724 = js_objlit(KT[332], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 6);




q0_1729 = js_fn(w409, nullptr, 0);





set(js_global("window"), W[644], js_objlit(KT[333], Vs({ draw_1733, hangs_1690, camera_1734, tint_1658, lum_1659, down_1660, other_1661, DARK_1654, LIGHT_1655, PALE_1656 }), 10), &C[1871]);

}
/* a function, avatar-stage.js:11 */
static V b465(V *E, V B_3395, V dt_3396, V at_3397) {
bset(E[0].o, js_add(E[0].o->v[0], dt_3396));
bset(E[1].o, val((num(E[1].o->v[0]) - num(dt_3396))));
if (((num(E[1].o->v[0]) < (-0.13f)))) { bset(E[1].o, val((1.6f + (js_random() * (float)(3))))); }
set(B_3395, W[900], val((((num(E[1].o->v[0]) < (float)(0))) ? 1 : 0)), &C[1872]);
V to_3398 = ({ auto t_3515 = at_3397; tru(t_3515) ? t_3515 : js_arr(Vs({ N((sinf((num(E[0].o->v[0]) / 1.9f)) * 0.7f)), N((sinf((num(E[0].o->v[0]) / 2.7f)) * 0.3f)) }), 2); }); (void)to_3398;
V was_3399 = ({ auto t_3516 = get(B_3395, W[105], &C[1873]); tru(t_3516) ? t_3516 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3399;
set(B_3395, W[105], js_arr(Vs({ js_call(mix_3367, 3, Vs({ idx(was_3399, 0), idx(to_3398, 0), N(0.12f) })), js_call(mix_3367, 3, Vs({ idx(was_3399, 1), idx(to_3398, 1), N(0.12f) })) }), 2), &C[1874]);
return UNDEF;
}
static V w465(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b465(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* alive, avatar-stage.js:10 */
static V b464() {
Obj *blink_3393 = box(val(2));
Obj *clock_3394 = box(val(0));
return js_objlit(KT[334], Vs({ js_fn(w465, Vs({ O(clock_3394), O(blink_3393) }), 2) }), 1);
return UNDEF;
}
static V w464(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b464()); }
/* less, avatar-stage.js:17 */
static V b466(V av_3400, V on_3401) {
V a_3402 = js_mcall(P_3362, W[655], M_none, 1, Vs({ av_3400 })); (void)a_3402;
V hide_3403 = js_objlit(nullptr, nullptr, 0); (void)hide_3403;
V left_3404 = on_3401; (void)left_3404;
{ V l_3517 = BOXES_3374; if (l_3517.t != T_OBJ || l_3517.o->kind != K_ARR) js_bad("for of"); else for (int i_3518 = 0; i_3518 < l_3517.o->n; i_3518++) { V id_3405 = l_3517.o->v[i_3518]; (void)id_3405; { float yes_3406 = fmodf(num(left_3404), (float)(2)); (void)yes_3406;
left_3404 = val(floorf((num(left_3404) / (float)(2))));
if (tru(yes_3406)) { continue; }
V s_3407 = js_mcall(P_3362, W[13], M_none, 2, Vs({ id_3405, ({ auto t_3520 = idx(NOTHING_3375, id_3405); tru(t_3520) ? t_3520 : S(W[344]); }) })); (void)s_3407;
if (((num(s_3407) >= (float)(0)))) { set(idx(a_3402, id_3405), W[327], s_3407, &C[1875]); } else { setidx(hide_3403, id_3405, val(1)); } } } }
return js_objlit(KT[335], Vs({ a_3402, hide_3403 }), 2);
return UNDEF;
}
static V w466(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b466((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* eyes, avatar-stage.js:28 */
static V b469(V *E, V g_3417, V x_3418, V y_3419, V r_3420, V lx_3421, V ly_3422) {
return js_mcall(E[0], W[274], M_none, 9, Vs({ g_3417, x_3418, y_3419, r_3420, ({ V t_3521 = js_objlit(nullptr, nullptr, 0); js_assign(t_3521, get(E[0], W[293], &C[1876])); js_put(t_3521, W[109], lx_3421); js_put(t_3521, W[110], ly_3422); js_put(t_3521, W[245], get(E[1], W[900], &C[1877])); js_put(t_3521, W[246], get(E[1], W[900], &C[1878])); t_3521; }), js_objlit(nullptr, nullptr, 0), idx(LINES_3378, 0), idx(LINES_3378, 1), PAGE_3379 }));
}
static V w469(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b469(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* him, avatar-stage.js:29 */
static V b470(V *E, V g_3423, V x_3424, V y_3425, float k_3426, V p_3427) {
float e_3428 = ((float)(E_3377) * k_3426); (void)e_3428;
V on_3429 = js_mcall(E[0], W[278], M_none, 0, nullptr); (void)on_3429;
V has_3430 = js_mcall(E[0], W[291], M_none, 0, nullptr); (void)has_3430;
V q_3431 = ({ V t_3522 = js_objlit(nullptr, nullptr, 0); js_assign(t_3522, get(E[0], W[293], &C[1879])); js_assign(t_3522, p_3427); js_put(t_3522, W[245], get(E[1], W[900], &C[1880])); js_put(t_3522, W[246], get(E[1], W[900], &C[1881])); t_3522; }); (void)q_3431;
(void)js_mcall(g_3423, W[228], M_save, 0, nullptr);
(void)js_mcall(g_3423, W[301], M_translate, 2, Vs({ x_3424, js_add(y_3425, ({ auto t_3523 = get(p_3427, W[321], &C[1882]); tru(t_3523) ? t_3523 : N((float)(0)); })) }));
if (tru(get(p_3427, W[320], &C[1883]))) { (void)js_mcall(g_3423, W[302], M_rotate, 1, Vs({ get(p_3427, W[320], &C[1884]) })); }
if (tru(js_len(on_3429))) { (void)js_mcall(E[0], W[280], M_none, 10, Vs({ g_3423, N((float)(0)), N((float)(0)), N(e_3428), on_3429, idx(LINES_3378, 0), idx(LINES_3378, 1), PAGE_3379, has_3430, q_3431 })); }
(void)js_mcall(E[0], W[274], M_none, 9, Vs({ g_3423, N((float)(0)), N((float)(0)), N(e_3428), q_3431, has_3430, idx(LINES_3378, 0), idx(LINES_3378, 1), PAGE_3379 }));
(void)js_mcall(g_3423, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w470(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b470(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:34 */
static V b471(V *E, V dt_3432) {
(void)js_mcall(E[0], W[163], M_none, 3, Vs({ E[1], dt_3432, NUL_() }));
return UNDEF;
}
static V w471(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b471(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:34 */
static V b472(V *E, V g_3433, V r_3434, V eye_3435, V lx_3436, V ly_3437) {
(void)js_call(E[0], 6, Vs({ g_3433, N((float)(0)), N((float)(0)), eye_3435, lx_3436, ly_3437 }));
return UNDEF;
}
static V w472(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b472(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:35 */
static V b473(V *E, V g_3438) {
V on_3439 = js_mcall(E[0], W[278], M_none, 0, nullptr); (void)on_3439;
V has_3440 = js_mcall(E[0], W[291], M_none, 0, nullptr); (void)has_3440;
V a_3441 = js_mcall(E[0], W[281], M_none, 2, Vs({ has_3440, on_3439 })); (void)a_3441;
V b_3442 = js_mcall(E[0], W[282], M_none, 2, Vs({ has_3440, on_3439 })); (void)b_3442;
float k_3443 = mn(mn((float)(1), (((0.8f * (float)(R_3366)) / mx(num(a_3441), num(b_3442))) / (float)(E_3377))), (((1.5f * (float)(R_3366)) / num(js_add(a_3441, b_3442))) / (float)(E_3377))); (void)k_3443;
(void)js_call(E[1], 5, Vs({ g_3438, N((float)(0)), N(((((num(a_3441) - num(b_3442)) / (float)(2)) * (float)(E_3377)) * k_3443)), N(k_3443), js_objlit(KT[337], Vs({ idx(get(E[2], W[105], &C[1885]), 0), idx(get(E[2], W[105], &C[1886]), 1) }), 2) }));
return UNDEF;
}
static V w473(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b473(E, (n > 0 ? A[0] : UNDEF))); }
/* jonemo, avatar-stage.js:27 */
static V b468(V FACE_3412) {
V life_3413 = b464(); (void)life_3413;
V B_3414 = js_objlit(KT[336], Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), N((float)(0)) }), 2); (void)B_3414;
V eyes_3415 = js_fn(w469, Vs({ FACE_3412, B_3414 }), 2); (void)eyes_3415;
V him_3416 = js_fn(w470, Vs({ FACE_3412, B_3414 }), 2); (void)him_3416;
return js_objlit(KT[338], Vs({ js_fn(w471, Vs({ life_3413, B_3414 }), 2), js_fn(w472, Vs({ eyes_3415 }), 1), js_fn(w473, Vs({ FACE_3412, him_3416, B_3414 }), 3), him_3416 }), 4);
return UNDEF;
}
static V w468(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b468((n > 0 ? A[0] : UNDEF))); }
/* head, avatar-stage.js:40 */
static V b475(V *E, V g_3448, V x_3449, V y_3450, V r_3451) {
(void)js_mcall(g_3448, W[228], M_save, 0, nullptr);
(void)js_mcall(g_3448, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_3448, W[227], M_arc, 5, Vs({ x_3449, y_3450, r_3451, N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3448, W[247], M_clip, 0, nullptr);
(void)js_mcall(V_3364, W[274], M_none, 4, Vs({ g_3448, E[0], js_mcall(V_3364, W[952], M_none, 5, Vs({ E[0], js_arr(Vs({ S(W[482]), N(1.22f) }), 2), r_3451, x_3449, y_3450 })), NUL_() }));
(void)js_mcall(g_3448, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w475(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b475(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-stage.js:41 */
static V b476(V *E, V dt_3452) {
(void)js_mcall(E[0], W[163], M_none, 1, Vs({ dt_3452 }));
(void)js_mcall(E[1], W[163], M_none, 3, Vs({ E[0], dt_3452, E[2].o->v[0] }));
return UNDEF;
}
static V w476(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b476(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:41 */
static V b477(V *E, V g_3453, V r_3454, V eye_3455, V lx_3456, V ly_3457) {
bset(E[0].o, js_arr(Vs({ lx_3456, ly_3457 }), 2));
(void)js_call(E[1], 4, Vs({ g_3453, N((float)(0)), N((float)(0)), r_3454 }));
return UNDEF;
}
static V w477(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b477(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:41 */
static V b478(V *E, V g_3458, V x_3459, V y_3460, float k_3461, V p_3462) {
bset(E[0].o, js_arr(Vs({ get(p_3462, W[109], &C[1887]), get(p_3462, W[110], &C[1888]) }), 2));
(void)js_call(E[1], 4, Vs({ g_3458, x_3459, js_add(y_3460, ({ auto t_3524 = get(p_3462, W[321], &C[1889]); tru(t_3524) ? t_3524 : N((float)(0)); })), N((k_3461 * (float)(150))) }));
return UNDEF;
}
static V w478(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b478(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* other, avatar-stage.js:39 */
static V b474(V B_3444) {
V life_3445 = b464(); (void)life_3445;
Obj *at_3446 = box(NUL_());
V head_3447 = js_fn(w475, Vs({ B_3444 }), 1); (void)head_3447;
return js_objlit(KT[339], Vs({ js_fn(w476, Vs({ B_3444, life_3445, O(at_3446) }), 3), js_fn(w477, Vs({ O(at_3446), head_3447 }), 2), js_fn(w478, Vs({ O(at_3446), head_3447 }), 2) }), 3);
return UNDEF;
}
static V w474(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b474((n > 0 ? A[0] : UNDEF))); }
/* any, avatar-stage.js:6 */
static float b459(float n_3389) {
return floorf((js_random() * n_3389));
}
static V w459(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b459((n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-stage.js:8 */
static V b462(V *E) {
return js_objlit(KT[340], Vs({ E[0], b460(E[0]) }), 2);
}
static V w462(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b462(E)); }
/* a function, avatar-stage.js:8 */
static V b461(V *E) {
return js_objlit(KT[340], Vs({ rest_3370, js_fn(w462, Vs({ E[0] }), 1) }), 2);
}
static V w461(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b461(E)); }
/* again, avatar-stage.js:8 */
static V b460(V m_3390) {
return js_fn(w461, Vs({ m_3390 }), 1);
}
static V w460(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b460((n > 0 ? A[0] : UNDEF))); }
/* start, avatar-stage.js:9 */
static V b463(V B_3391, V m_3392) {
(void)js_mcall(B_3391, W[800], M_none, 2, Vs({ m_3392, ((tru(get(m_3392, W[673], &C[1897])) || tru(get(m_3392, W[686], &C[1898]))) ? NUL_() : b460(m_3392)) }));
return UNDEF;
}
static V w463(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b463((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-stage.js:23 */
static int b467(V av_3408) {
int n_3409 = 0; (void)n_3409;
int bit_3410 = 1; (void)bit_3410;
{ V l_3529 = BOXES_3374; if (l_3529.t != T_OBJ || l_3529.o->kind != K_ARR) js_bad("for of"); else for (int i_3530 = 0; i_3530 < l_3529.o->n; i_3530++) { V id_3411 = l_3529.o->v[i_3530]; (void)id_3411; { if ((!eq(get(idx(av_3408, id_3411), W[327], &C[1900]), js_mcall(P_3362, W[13], M_none, 2, Vs({ id_3411, ({ auto t_3532 = idx(NOTHING_3375, id_3411); tru(t_3532) ? t_3532 : S(W[344]); }) }))))) { n_3409 += bit_3410; }
bit_3410 *= 2; } } }
return n_3409;
return 0;
}
static V w467(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b467((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:48 */
static bool b479(V minute_3463, float second_3464) {
return (((eq(minute_3463, N((float)(59)))) && ((second_3464 >= (float)(46)))) || ((eq(minute_3463, N((float)(0)))) && ((second_3464 < (float)(7)))));
}
static V w479(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b479((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* soft, avatar-stage.js:51 */
static float b480(float t_3465) {
t_3465 = mx((float)(0), mn((float)(1), t_3465));
return ((t_3465 * t_3465) * ((float)(3) - ((float)(2) * t_3465)));
return 0;
}
static V w480(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b480((n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-stage.js:54 */
static V b484(V *E, V av_3493) {
bset(E[0].o, av_3493);
V l_3494 = b466(av_3493, get(E[1], W[181], &C[1905])); (void)l_3494;
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[799], M_none, 1, Vs({ get(l_3494, W[786], &C[1906]) })); } else { bset(E[2].o, js_mcall(Y_3363, W[837], M_none, 1, Vs({ get(l_3494, W[786], &C[1907]) }))); }
set(E[2].o->v[0], W[796], get(l_3494, W[796], &C[1908]), &C[1909]);
return UNDEF;
}
static V w484(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b484(E, (n > 0 ? A[0] : UNDEF))); }
/* next, avatar-stage.js:56 */
static V b486(V *E) {
float k_3496 = fmodf(num(E[0].o->v[0]), (float)(4)); (void)k_3496;
V l_3497 = (tru(k_3496) ? E[1].o->v[0] : E[2].o->v[0]); (void)l_3497;
(void)({ float t_3534 = num(E[0].o->v[0]); bset(E[0].o, val((t_3534 + 1))); t_3534; });
if (((k_3496 == (float)(3)))) { bset(E[3].o, val(1));
bset(E[4].o, val(0));
(void)js_mcall(E[5].o->v[0], W[800], M_none, 1, Vs({ idle_3369 }));
return UNDEF; }
bset(E[6].o, val((((k_3496 == (float)(1))) ? 6 : 8)));
(void)b463(E[5].o->v[0], (((k_3496 == (float)(1))) ? js_mcall(M_3365, W[771], M_none, 1, Vs({ S(W[723]) })) : idx(l_3497, b459(js_len(l_3497)))));
return UNDEF;
}
static V w486(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b486(E)); }
/* tell, avatar-stage.js:59 */
static V b487(V *E) {
(void)({ float t_3535 = num(E[0].o->v[0]); bset(E[0].o, val((t_3535 + 1))); t_3535; });
V near_3498 = js_call(HOUR_NEAR_3384, 2, Vs({ js_mcall(E[1], W[323], M_none, 0, nullptr), js_mcall(E[1], W[324], M_none, 0, nullptr) })); (void)near_3498;
bool digits_3499 = ((eq(get(E[1], W[964], &C[1910]), N((float)(2)))) || ((eq(get(E[1], W[964], &C[1911]), N((float)(3)))) && ((fmodf(num(E[0].o->v[0]), (float)(5)) > (float)(2))))); (void)digits_3499;
float face_3500 = ((tru(near_3498) && tru(E[2].o->v[0])) ? (float)(4) : ((digits_3499) ? (float)((((((eq(get(E[1], W[964], &C[1912]), N((float)(2)))) ? ((fmodf(num(E[0].o->v[0]), (float)(3)) == (float)(2))) : ((fmodf(num(E[0].o->v[0]), (float)(5)) == (float)(4))))) && tru(E[2].o->v[0])) ? 4 : 3)) : fmodf(num(E[0].o->v[0]), (float)(((eq(get(E[1], W[964], &C[1913]), N((float)(3)))) ? 5 : 3))))); (void)face_3500;
bset(E[3].o, js_mcall(js_global("window"), W[326], M_none, 1, Vs({ js_objlit(KT[343], Vs({ N(face_3500), get(E[1], W[214], &C[1914]), get(E[1], W[307], &C[1915]), get(E[1], W[180], &C[1916]), get(E[1], W[322], &C[1917]), get(E[1], W[323], &C[1918]), get(E[1], W[324], &C[1919]), E[2].o->v[0] }), 8) })));
bset(E[4].o, val(0));
bset(E[5].o, val((face_3500 == (float)(4))));
return UNDEF;
}
static V w487(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b487(E)); }
/* change, avatar-stage.js:63 */
static V b488(V *E) {
bset(E[0].o, E[1].o->v[0]);
(void)js_call(E[2].o->v[0], 0, nullptr);
bset(E[3].o, val(0));
return UNDEF;
}
static V w488(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b488(E)); }
/* a function, avatar-stage.js:53 */
static bool b482(V m_3491) {
return ((eq(get(m_3491, W[671], &C[1921]), S(W[670]))) && (!eq(get(m_3491, W[331], &C[1922]), S(W[723]))));
}
static V w482(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b482((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:53 */
static bool b483(V m_3492) {
return (eq(get(m_3492, W[671], &C[1924]), S(W[697])));
}
static V w483(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b483((n > 0 ? A[0] : UNDEF))); }
/* him, avatar-stage.js:55 */
static V b485(V *E, V g_3495) {
(void)js_mcall(g_3495, W[228], M_save, 0, nullptr);
(void)js_mcall(g_3495, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_3495, W[227], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(HEAD_3385), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3495, W[247], M_clip, 0, nullptr);
(void)js_mcall(V_3364, W[274], M_none, 4, Vs({ g_3495, E[0].o->v[0], js_mcall(V_3364, W[952], M_none, 5, Vs({ E[0].o->v[0], VIEW_3386, N(HEAD_3385), N((float)(0)), N((float)(0)) })), NUL_() }));
(void)js_mcall(g_3495, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w485(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b485(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:68 */
static V b489(V *E, V dt_3501) {
dt_3501 = val(mn(0.05f, num(dt_3501)));
if ((tru(E[0]))) { bset(E[1].o, js_add(E[1].o->v[0], dt_3501));
bset(E[2].o, val(mn((float)(1), num(js_add(E[2].o->v[0], (num(dt_3501) / OPENS_S_3383))))));
if (((num(E[2].o->v[0]) >= (float)(1)))) { bset(E[3].o, NUL_()); }
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[163], M_none, 1, Vs({ dt_3501 })); }
if (!tru(E[5].o->v[0])) { return UNDEF; }
V hour_3504 = js_call(HOUR_NEAR_3384, 2, Vs({ js_mcall(E[6], W[323], M_none, 0, nullptr), js_mcall(E[6], W[324], M_none, 0, nullptr) })); (void)hour_3504;
if ((!tru(E[3].o->v[0]) && tru((tru(hour_3504) ? ({ auto t_3536 = E[4].o->v[0]; tru(t_3536) ? B((!tru(E[7].o->v[0]))) : t_3536; }) : ({ auto t_3537 = B((num(E[1].o->v[0]) > (float)(FACE_S_3382))); tru(t_3537) ? ({ auto t_3538 = E[4].o->v[0]; tru(t_3538) ? t_3538 : B(!eq(get(E[6], W[964], &C[1936]), N((float)(2)))); }) : t_3537; }))))) { (void)js_call(E[8].o->v[0], 0, nullptr); }
(void)js_mcall(E[5].o->v[0], W[163], M_none, 1, Vs({ dt_3501 }));
if (tru(E[3].o->v[0])) { (void)js_mcall(E[3].o->v[0], W[163], M_none, 1, Vs({ dt_3501 })); }
return UNDEF; }
if ((eq(E[9].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[6], W[966], &C[1937]), W[163], M_none, 1, Vs({ dt_3501 }));
float n_3505 = mn((float)(1), (num(dt_3501) * (float)(12))); (void)n_3505;
V was_3506 = ({ auto t_3539 = get(E[10].o->v[0], W[105], &C[1938]); tru(t_3539) ? t_3539 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3506;
set(E[10].o->v[0], W[105], js_arr(Vs({ js_call(mix_3367, 3, Vs({ idx(was_3506, 0), js_mcall(get(E[6], W[966], &C[1939]), W[802], M_none, 0, nullptr), N(n_3505) })), js_call(mix_3367, 3, Vs({ idx(was_3506, 1), js_mcall(get(E[6], W[966], &C[1940]), W[315], M_none, 0, nullptr), N(n_3505) })) }), 2), &C[1941]);
set(E[10].o->v[0], W[900], val((((num(js_mcall(get(E[6], W[966], &C[1942]), W[967], M_none, 0, nullptr)) < 0.24f)) ? 1 : 0)), &C[1943]);
if (!tru(js_mcall(get(E[6], W[966], &C[1944]), W[271], M_none, 0, nullptr))) { bset(E[9].o, val(3));
bset(E[11].o, val(0)); }
return UNDEF; }
if (tru(E[9].o->v[0])) { bset(E[11].o, js_add(E[11].o->v[0], dt_3501));
float p_3507 = b480((num(E[11].o->v[0]) / TRIP_S_3387)); (void)p_3507;
bset(E[12].o, val(((eq(E[9].o->v[0], N((float)(1)))) ? p_3507 : ((float)(1) - p_3507))));
if (((num(E[11].o->v[0]) > (TRIP_S_3387 + 0.3f)))) { if ((eq(E[9].o->v[0], N((float)(1))))) { bset(E[9].o, val(2));
set(E[10].o->v[0], W[900], val(0), &C[1945]);
(void)js_mcall(get(E[6], W[966], &C[1946]), W[968], M_none, 1, Vs({ E[13] }));
return UNDEF; }
bset(E[9].o, val(0));
bset(E[14].o, val(0.5f)); } } else { bset(E[14].o, val((num(E[14].o->v[0]) - num(dt_3501))));
if (((num(E[14].o->v[0]) < (float)(0)))) { (void)js_call(E[15].o->v[0], 0, nullptr); } }
(void)js_mcall(E[10].o->v[0], W[163], M_none, 1, Vs({ dt_3501 }));
(void)js_mcall(E[16], W[163], M_none, 3, Vs({ E[10].o->v[0], dt_3501, NUL_() }));
V to_3502 = ((eq(E[9].o->v[0], N((float)(1)))) ? js_mcall(V_3364, W[952], M_none, 5, Vs({ E[10].o->v[0], VIEW_3386, N(HEAD_3385), N((float)(R_3366)), N((float)(R_3366)) })) : js_mcall(V_3364, W[952], M_none, 6, Vs({ E[10].o->v[0], js_arr(Vs({ S(W[476]) }), 1), N((0.86f * (float)(R_3366))), N((float)(R_3366)), N((0.95f * (float)(R_3366))), N((float)(1)) }))); (void)to_3502;
float k_3503 = mn((float)(1), (num(dt_3501) * (float)(5))); (void)k_3503;
if (!tru(E[17].o->v[0])) { bset(E[17].o, ({ V t_3540 = js_objlit(nullptr, nullptr, 0); js_assign(t_3540, to_3502); t_3540; })); } else { set(E[17].o->v[0], W[946], js_call(mix_3367, 3, Vs({ get(E[17].o->v[0], W[946], &C[1947]), get(to_3502, W[946], &C[1948]), N(k_3503) })), &C[1949]);
set(E[17].o->v[0], W[296], js_call(mix_3367, 3, Vs({ get(E[17].o->v[0], W[296], &C[1950]), get(to_3502, W[296], &C[1951]), N(k_3503) })), &C[1952]);
set(E[17].o->v[0], W[81], js_call(mix_3367, 3, Vs({ get(E[17].o->v[0], W[81], &C[1953]), get(to_3502, W[81], &C[1954]), N(k_3503) })), &C[1955]); }
return UNDEF;
}
static V w489(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b489(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:79 */
static V b490(V *E, V parts_3508) {
if ((eq(get(E[0], W[181], &C[1956]), parts_3508))) { return UNDEF; }
set(E[0], W[181], parts_3508, &C[1957]);
if (tru(E[1].o->v[0])) { (void)js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] })); }
return UNDEF;
}
static V w490(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b490(E, (n > 0 ? A[0] : UNDEF))); }
/* it, avatar-stage.js:81 */
static V b492(V *E, V f_3514) {
(void)js_mcall(E[0], W[228], M_save, 0, nullptr);
(void)js_mcall(E[0], W[301], M_translate, 2, Vs({ js_add((float)(R_3366), E[1]), js_add((float)(R_3366), E[2]) }));
(void)js_mcall(E[0], W[303], M_scale, 2, Vs({ E[3], E[3] }));
(void)js_call(f_3514, 0, nullptr);
(void)js_mcall(E[0], W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w492(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b492(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:82 */
static V b493(V *E) {
if ((eq(E[0].o->v[0], N((float)(2))))) { (void)js_mcall(get(E[1], W[966], &C[1960]), W[325], M_none, 2, Vs({ E[2], E[3] })); } else { if (((num(E[4].o->v[0]) > (float)(0)))) { (void)js_mcall(E[2], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2], W[227], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), js_call(mix_3367, 3, Vs({ N((1.5f * (float)(R_3366))), N(HEAD_3385), E[4].o->v[0] })), N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2], W[247], M_clip, 0, nullptr); }
(void)js_mcall(E[2], W[301], M_translate, 2, Vs({ N((float)((-R_3366))), N((float)((-R_3366))) }));
(void)js_mcall(V_3364, W[274], M_none, 4, Vs({ E[2], E[5].o->v[0], E[6].o->v[0], NUL_() })); }
return UNDEF;
}
static V w493(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b493(E)); }
/* a function, avatar-stage.js:83 */
static V b494(V *E) {
return js_mcall(E[0].o->v[0], W[325], M_none, 1, Vs({ E[1] }));
}
static V w494(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b494(E)); }
/* a function, avatar-stage.js:83 */
static V b495(V *E) {
return js_mcall(E[0].o->v[0], W[325], M_none, 1, Vs({ E[1] }));
}
static V w495(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b495(E)); }
/* a function, avatar-stage.js:83 */
static V b496(V *E) {
return js_mcall(E[0].o->v[0], W[958], M_none, 1, Vs({ E[1] }));
}
static V w496(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b496(E)); }
/* a function, avatar-stage.js:80 */
static V b491(V *E, V g_3509, V x_3510, V y_3511, V k_3512) {
(void)js_mcall(g_3509, W[228], M_save, 0, nullptr);
(void)js_mcall(g_3509, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_3509, W[227], M_arc, 5, Vs({ N((float)(R_3366)), N((float)(R_3366)), N((float)(R_3366)), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3509, W[247], M_clip, 0, nullptr);
set(g_3509, W[233], ((tru(E[0])) ? PAGE_3379 : get(V_3364, W[956], &C[1958])), &C[1959]);
(void)js_mcall(g_3509, W[249], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3366))), N((float)((2 * R_3366))) }));
V it_3513 = js_fn(w492, Vs({ g_3509, x_3510, y_3511, k_3512 }), 4); (void)it_3513;
if (!(tru(E[0]))) { if (tru(E[1].o->v[0])) { (void)js_call(it_3513, 1, Vs({ js_fn(w493, Vs({ O(E[2].o), E[3], g_3509, E[4], O(E[5].o), O(E[6].o), O(E[1].o) }), 7) })); }
(void)js_mcall(g_3509, W[237], M_restore, 0, nullptr);
return UNDEF; }
if (tru(E[7].o->v[0])) { (void)js_call(it_3513, 1, Vs({ js_fn(w494, Vs({ O(E[7].o), g_3509 }), 2) }));
(void)js_mcall(g_3509, W[225], M_beginPath, 0, nullptr);
(void)js_mcall(g_3509, W[227], M_arc, 5, Vs({ N((float)(R_3366)), N((float)(R_3366)), N(mx((float)(1), ((((float)(R_3366) * num(E[8].o->v[0])) * num(E[8].o->v[0])) * ((float)(3) - ((float)(2) * num(E[8].o->v[0])))))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3509, W[247], M_clip, 0, nullptr);
set(g_3509, W[233], PAGE_3379, &C[1961]);
(void)js_mcall(g_3509, W[249], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3366))), N((float)((2 * R_3366))) })); }
if (tru(E[9].o->v[0])) { (void)js_call(it_3513, 1, Vs({ js_fn(w495, Vs({ O(E[9].o), g_3509 }), 2) })); } else { if (tru(E[10].o->v[0])) { (void)js_call(it_3513, 1, Vs({ js_fn(w496, Vs({ O(E[10].o), g_3509 }), 2) })); } }
if (tru(get(E[3], W[969], &C[1962]))) { (void)js_mcall(E[3], W[969], M_none, 1, Vs({ g_3509 })); }
(void)js_mcall(g_3509, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w491(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b491(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-stage.js:85 */
static bool b497(V *E) {
return (tru(E[0]));
}
static V w497(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b497(E)); }
/* a function, avatar-stage.js:85 */
static V b498(V *E) {
(void)js_mcall(get(E[0], W[966], &C[1963]), W[970], M_none, 0, nullptr);
return UNDEF;
}
static V w498(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b498(E)); }
/* a function, avatar-stage.js:52 */
static V b481(V opt_3466) {
Obj *B_3467 = box(UNDEF); Obj *turn_3469 = box(UNDEF); Obj *left_3470 = box(UNDEF); Obj *clock_3471 = box(UNDEF); Obj *stands_3472 = box(UNDEF); Obj *held_3473 = box(UNDEF); Obj *was_3474 = box(UNDEF); Obj *over_3475 = box(UNDEF); Obj *juggled_3476 = box(UNDEF); Obj *no_3477 = box(UNDEF); Obj *trip_3478 = box(UNDEF); Obj *tt_3479 = box(UNDEF); Obj *DANCES_3482 = box(UNDEF); Obj *JUMPS_3483 = box(UNDEF); Obj *whole_3484 = box(UNDEF); Obj *put_3485 = box(UNDEF); Obj *next_3487 = box(UNDEF); Obj *tell_3488 = box(UNDEF); Obj *change_3489 = box(UNDEF); bset(put_3485, js_fn(w484, Vs({ O(whole_3484), opt_3466, O(B_3467) }), 3)); bset(next_3487, js_fn(w486, Vs({ O(turn_3469), O(JUMPS_3483), O(DANCES_3482), O(trip_3478), O(tt_3479), O(B_3467), O(left_3470) }), 7)); bset(tell_3488, js_fn(w487, Vs({ O(no_3477), opt_3466, O(stands_3472), O(clock_3471), O(held_3473), O(juggled_3476) }), 6)); bset(change_3489, js_fn(w488, Vs({ O(was_3474), O(clock_3471), O(tell_3488), O(over_3475) }), 4)); bset(B_3467, NUL_());
Obj *cam_3468 = box(NUL_());
bset(turn_3469, val(0));
bset(left_3470, val(1.2f));
bset(clock_3471, NUL_());
bset(stands_3472, NUL_());
bset(held_3473, val(0));
bset(was_3474, NUL_());
bset(over_3475, val(1));
bset(juggled_3476, val(false));
bset(no_3477, val(b459((float)(3))));
bset(trip_3478, val(0));
bset(tt_3479, val(0));
Obj *close_3480 = box(val(0));
V life_3481 = b464(); (void)life_3481;
bset(DANCES_3482, js_mcall(get(M_3365, W[770], &C[1920]), W[272], M_filter, 1, Vs({ js_fn(w482, nullptr, 0) })));
bset(JUMPS_3483, js_mcall(get(M_3365, W[770], &C[1923]), W[272], M_filter, 1, Vs({ js_fn(w483, nullptr, 0) })));
bset(whole_3484, NUL_());

V him_3486 = js_fn(w485, Vs({ O(B_3467) }), 1); (void)him_3486;



if (((num(get(opt_3466, W[40], &C[1925])) > (float)(0)))) { (void)js_call(put_3485->v[0], 1, Vs({ ((eq(get(opt_3466, W[40], &C[1926]), N((float)(2)))) ? js_mcall(P_3362, W[44], M_none, 1, Vs({ N(((float)(1) + b459((float)(999999)))) })) : get(opt_3466, W[50], &C[1927])) }));
(void)js_mcall(B_3467->v[0], W[800], M_none, 1, Vs({ idle_3369 }));
(void)js_mcall(B_3467->v[0], W[163], M_none, 1, Vs({ N(0.05f) })); }
if ((((num(get(opt_3466, W[40], &C[1928])) >= (float)(0))) && (tru(get(opt_3466, W[964], &C[1929])) || !tru(get(opt_3466, W[40], &C[1930]))))) { bset(stands_3472, (tru(get(opt_3466, W[40], &C[1931])) ? b474(B_3467->v[0]) : b468(get(opt_3466, W[965], &C[1932])))); }
if (tru(get(opt_3466, W[964], &C[1933]))) { (void)js_call(tell_3488->v[0], 0, nullptr); }
bool dark_3490 = (((num(get(opt_3466, W[40], &C[1934])) <= (float)(0))) || !!tru(get(opt_3466, W[964], &C[1935]))); (void)dark_3490;
return js_objlit(KT[344], Vs({ js_fn(w489, Vs({ val(dark_3490), O(held_3473), O(over_3475), O(was_3474), O(stands_3472), O(clock_3471), opt_3466, O(juggled_3476), O(change_3489), O(trip_3478), O(B_3467), O(tt_3479), O(close_3480), him_3486, O(left_3470), O(next_3487), life_3481, O(cam_3468) }), 18), js_fn(w490, Vs({ opt_3466, O(B_3467), O(put_3485), O(whole_3484) }), 4), js_fn(w491, Vs({ val(dark_3490), O(cam_3468), O(trip_3478), opt_3466, him_3486, O(close_3480), O(B_3467), O(was_3474), O(over_3475), O(clock_3471), O(stands_3472) }), 11), js_fn(w497, Vs({ val(dark_3490) }), 1), js_fn(w498, Vs({ opt_3466 }), 1) }), 5);
return UNDEF;
}
static V w481(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b481((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-stage.js */
static void s499(void) {
alive_3373 = js_fn(w464, nullptr, 0); less_3376 = js_fn(w466, nullptr, 0); jonemo_3380 = js_fn(w468, nullptr, 0); other_3381 = js_fn(w474, nullptr, 0); 
P_3362 = get(js_global("window"), W[660], &C[1890]);
Y_3363 = get(js_global("window"), W[850], &C[1891]);
V_3364 = get(js_global("window"), W[644], &C[1892]);
M_3365 = get(js_global("window"), W[774], &C[1893]);
R_3366 = 180;
V t_3525 = Y_3363; mix_3367 = get(t_3525, W[846], &C[1894]);
any_3368 = js_fn(w459, nullptr, 0);
idle_3369 = js_mcall(M_3365, W[771], M_none, 1, Vs({ S(W[676]) }));
rest_3370 = ({ V t_3527 = js_objlit(nullptr, nullptr, 0); js_assign(t_3527, idle_3369); js_put(t_3527, W[673], N((float)(0))); js_put(t_3527, W[672], js_arr(Vs({ idx(get(idle_3369, W[672], &C[1895]), 0), ({ V t_3528 = js_objlit(nullptr, nullptr, 0); js_assign(t_3528, idx(get(idle_3369, W[672], &C[1896]), 1)); js_put(t_3528, W[222], N(0.5f)); t_3528; }) }), 2)); t_3527; });
again_3371 = js_fn(w460, nullptr, 0);
start_3372 = js_fn(w463, nullptr, 0);

set(js_global("window"), W[961], js_objlit(KT[341], Vs({ start_3372, alive_3373 }), 2), &C[1899]);
BOXES_3374 = js_arr(Vs({ S(W[161]), S(W[339]), S(W[80]), S(W[79]), S(W[343]), S(W[359]), S(W[162]), S(W[345]), S(W[346]), S(W[160]), S(W[350]), S(W[186]), S(W[362]), S(W[354]), S(W[357]), S(W[361]) }), 16);
NOTHING_3375 = js_objlit(KT[342], Vs({ S(W[392]), S(W[628]) }), 2);

set(js_global("window"), W[962], js_fn(w467, nullptr, 0), &C[1901]);
E_3377 = 30;
LINES_3378 = js_arr(Vs({ get(V_3364, W[956], &C[1902]), get(V_3364, W[955], &C[1903]) }), 2);
PAGE_3379 = S(W[304]);


FACE_S_3382 = 60;
OPENS_S_3383 = 0.7f;
HOUR_NEAR_3384 = ({ auto t_3533 = js_fn(w479, nullptr, 0); set(js_global("window"), W[963], t_3533, &C[1904]); t_3533; });
HEAD_3385 = (0.8f * (float)(R_3366));
VIEW_3386 = js_arr(Vs({ S(W[482]), N(1.25f) }), 2);
TRIP_S_3387 = 1.4f;
soft_3388 = js_fn(w480, nullptr, 0);
set(js_global("window"), W[972], js_fn(w481, nullptr, 0), &C[1964]);

}
/* beside, avatar-round.js:17 */
static V b511(V *E, V way_3629) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[1965]), S(W[40])))) { if (!tru(E[1].o->v[0])) { setidx(E[2].o->v[0], 0, get(E[3].o->v[0], W[786], &C[1966])); }
return (((num(js_add(E[1].o->v[0], way_3629)) < (float)(0))) ? NUL_() : js_call(E[4].o->v[0], 1, Vs({ js_add(E[1].o->v[0], way_3629) }))); }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[1967]), S(W[43])))) { return get(E[3].o->v[0], W[786], &C[1968]); }
float n_3630 = js_len(get(js_call(E[5].o->v[0], 0, nullptr), W[332], &C[1969])); (void)n_3630;
return js_mcall(E[6].o->v[0], W[656], M_none, 4, Vs({ get(E[3].o->v[0], W[786], &C[1970]), get(js_call(E[5].o->v[0], 0, nullptr), W[331], &C[1971]), S(W[23]), N(fmodf(num(js_add(js_add(get(idx(get(E[3].o->v[0], W[786], &C[1972]), get(js_call(E[5].o->v[0], 0, nullptr), W[331], &C[1973])), W[327], &C[1974]), way_3629), n_3630)), n_3630)) }));
return UNDEF;
}
static V w511(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b511(E, (n > 0 ? A[0] : UNDEF))); }
/* wear, avatar-round.js:21 */
static V b512(V *E, V av_3631) {
(void)js_mcall(E[0].o->v[0], W[799], M_none, 1, Vs({ av_3631 }));
return UNDEF;
}
static V w512(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b512(E, (n > 0 ? A[0] : UNDEF))); }
/* take, avatar-round.js:22 */
static V b513(V *E, V way_3632) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[1975]), S(W[43])))) { (void)js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], way_3632) }));
return UNDEF; }
V av_3633 = js_call(E[3].o->v[0], 1, Vs({ way_3632 })); (void)av_3633;
if (!tru(av_3633)) { return UNDEF; }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[1976]), S(W[40])))) { bset(E[4].o, js_add(E[4].o->v[0], way_3632)); }
(void)js_call(E[5].o->v[0], 1, Vs({ av_3633 }));
bset(E[6].o, val(0));
(void)js_call(E[7].o->v[0], 0, nullptr);
return UNDEF;
}
static V w513(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b513(E, (n > 0 ? A[0] : UNDEF))); }
/* play, avatar-round.js:25 */
static V b514(V *E, V i_3634) {
bset(E[0].o, js_call(E[1].o->v[0], 1, Vs({ i_3634 })));
V m_3635 = js_call(E[2].o->v[0], 1, Vs({ E[0].o->v[0] })); (void)m_3635;
(void)js_call(E[3].o->v[0], 1, Vs({ m_3635 }));
bset(E[4].o, val(0));
(void)js_call(E[5].o->v[0], 0, nullptr);
return UNDEF;
}
static V w514(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b514(E, (n > 0 ? A[0] : UNDEF))); }
/* go, avatar-round.js:27 */
static V b516(V *E, V i_3637, V a_3638) {
V was_3639 = get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[1977]); (void)was_3639;
bset(E[1].o, js_call(E[2].o->v[0], 3, Vs({ i_3637, N((float)(0)), N((js_len(E[3].o->v[0]) - (float)(1))) })));
bset(E[4].o, ((tru(a_3638) && tru(js_mcall(get(js_call(E[0].o->v[0], 0, nullptr), W[45], &C[1978]), W[267], M_includes, 1, Vs({ a_3638 })))) ? a_3638 : S(W[23])));
bset(E[5].o, val(0));
bset(E[6].o, val(0));
bset(E[7].o, NUL_());
bset(E[8].o, NUL_());
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[1979]), S(W[43])))) { if ((!eq(was_3639, S(W[43])))) { (void)js_call(E[9].o->v[0], 1, Vs({ js_call(E[10].o->v[0], 1, Vs({ E[11].o->v[0] })) })); } } else { if ((eq(was_3639, S(W[43])))) { (void)js_mcall(E[12].o->v[0], W[800], M_none, 1, Vs({ E[13].o->v[0] })); } }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[1980]), S(W[40])))) { bset(E[14].o, js_arr(Vs({ get(E[12].o->v[0], W[786], &C[1981]) }), 1));
bset(E[15].o, val(0)); }
(void)js_call(E[16].o->v[0], 0, nullptr);
return UNDEF;
}
static V w516(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b516(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:32 */
static bool b518(V p_3641) {
return (eq(get(p_3641, W[331], &C[1983]), S(W[215])));
}
static V w518(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b518((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:32 */
static V b519(V *E) {
return js_objlit(KT[345], Vs({ E[0].o->v[0] }), 1);
}
static V w519(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b519(E)); }
/* anyone, avatar-round.js:31 */
static V b517(V *E) {
(void)js_call(E[0].o->v[0], 0, nullptr);
V av_3640 = js_mcall(E[1].o->v[0], W[44], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })); (void)av_3640;
bset(E[2].o, js_add((float)(1), js_mcall(get(E[1].o->v[0], W[646], &C[1982]), W[973], M_findIndex, 1, Vs({ js_fn(w518, nullptr, 0) }))));
bset(E[3].o, S(W[23]));
bset(E[4].o, E[2].o->v[0]);
bset(E[5].o, val(0));
bset(E[6].o, NUL_());
bset(E[7].o, val(0));
bset(E[8].o, js_arr(Vs({ av_3640 }), 1));
bset(E[9].o, val(0));
(void)js_call(E[10].o->v[0], 1, Vs({ av_3640 }));
bset(E[11].o, get(E[12].o->v[0], W[74], &C[1984]));
bset(E[13].o, val(1));
(void)js_mcall(E[14].o->v[0], W[800], M_none, 2, Vs({ js_mcall(E[15].o->v[0], W[771], M_none, 1, Vs({ S(W[108]) })), js_fn(w519, Vs({ O(E[16].o) }), 1) }));
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w517(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b517(E)); }
/* to, avatar-round.js:37 */
static V b520(V *E, V i_3642) {
bset(E[0].o, js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(i_3642))), N((float)(0)), E[2].o->v[0] })));
return UNDEF;
}
static V w520(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b520(E, (n > 0 ? A[0] : UNDEF))); }
/* roll, avatar-round.js:38 */
static V b521(V *E, V p_3643) {
bset(E[0].o, p_3643);
V i_3644 = js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(p_3643))), N((float)(0)), E[2].o->v[0] })); (void)i_3644;
if ((!eq(i_3644, E[3].o->v[0]))) { (void)js_call(E[4].o->v[0], 1, Vs({ i_3644 })); }
return UNDEF;
}
static V w521(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b521(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:39 */
static float b523(V *E, V s_3646) {
return (num(get(js_mcall(E[0].o->v[0], W[255], M_measureText, 1, Vs({ get(s_3646, W[478], &C[1987]) })), W[256], &C[1988])) / num(E[1]));
}
static V w523(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b523(E, (n > 0 ? A[0] : UNDEF))); }
/* widths, avatar-round.js:39 */
static V b522(V *E) {
float px_3645 = (num(get(E[0].o->v[0], W[54], &C[1985])) * num(E[1].o->v[0])); (void)px_3645;
set(E[2].o->v[0], W[254], js_add(js_add(js_add(S(W[974]), px_3645), S(W[975])), E[3].o->v[0]), &C[1986]);
bset(E[4].o, js_mcall(E[5].o->v[0], W[268], M_map, 1, Vs({ js_fn(w523, Vs({ O(E[2].o), val(px_3645) }), 2) })));
return UNDEF;
}
static V w522(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b522(E)); }
/* settle, avatar-round.js:45 */
static V b531(V *E) {
if (tru(E[0].o->v[0])) { V w_3649 = get(E[0].o->v[0], W[805], &C[1989]); (void)w_3649;
bset(E[0].o, NUL_());
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
if (tru(w_3649)) { (void)js_call(E[3].o->v[0], 1, Vs({ w_3649 })); } }
return UNDEF;
}
static V w531(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b531(E)); }
/* press, avatar-round.js:46 */
static V b532(V *E, V p_3650) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
bset(E[3].o, js_objlit(KT[346], Vs({ p_3650, p_3650, E[4].o->v[0], E[5].o->v[0], NUL_(), js_arr(Vs({ ({ V t_3791 = js_arr(nullptr, 0); js_push(t_3791, E[4].o->v[0]); js_push_all(t_3791, p_3650); t_3791; }) }), 1), (((tru(js_call(E[6].o->v[0], 0, nullptr)) && (!eq(E[7].o->v[0], S(W[23])))) && !tru(js_call(E[8].o->v[0], 0, nullptr))) ? idx(idx(get(E[9].o->v[0], W[786], &C[1990]), get(js_call(E[10].o->v[0], 0, nullptr), W[331], &C[1991])), E[7].o->v[0]) : N((float)(0))), ((tru(js_call(E[6].o->v[0], 0, nullptr)) && tru(js_call(E[8].o->v[0], 0, nullptr))) ? idx(idx(get(E[9].o->v[0], W[786], &C[1992]), get(js_call(E[10].o->v[0], 0, nullptr), W[331], &C[1993])), js_call(E[11].o->v[0], 0, nullptr)) : N((float)(0))), B(false) }), 9));
(void)js_call(E[12].o->v[0], 1, Vs({ p_3650 }));
return UNDEF;
}
static V w532(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b532(E, (n > 0 ? A[0] : UNDEF))); }
/* drag, avatar-round.js:47 */
static V b533(V *E, V p_3651) {
(void)js_call(E[0].o->v[0], 1, Vs({ p_3651 }));
if (!tru(E[1].o->v[0])) { return UNDEF; }
V d_3652 = E[1].o->v[0]; (void)d_3652;
float dx_3653 = (num(idx(p_3651, 0)) - num(idx(get(d_3652, W[675], &C[1994]), 0))); (void)dx_3653;
float dy_3654 = (num(idx(p_3651, 1)) - num(idx(get(d_3652, W[675], &C[1995]), 1))); (void)dy_3654;
set(d_3652, W[976], p_3651, &C[1996]);
(void)js_mcall(get(d_3652, W[979], &C[1997]), W[239], M_push, 1, Vs({ ({ V t_3792 = js_arr(nullptr, 0); js_push(t_3792, E[2].o->v[0]); js_push_all(t_3792, p_3651); t_3792; }) }));
if (((js_len(get(d_3652, W[979], &C[1998])) > (float)(6)))) { (void)js_mcall(get(d_3652, W[979], &C[1999]), W[982], M_shift, 0, nullptr); }
if (tru(get(d_3652, W[788], &C[2000]))) { (void)js_mcall(E[3].o->v[0], W[812], M_none, 1, Vs({ js_call(E[4].o->v[0], 1, Vs({ p_3651 })) }));
return UNDEF; }
if (!tru(get(d_3652, W[978], &C[2001]))) { if (((hyp(dx_3653, dy_3654) < (float)(9)))) { return UNDEF; }
set(d_3652, W[978], (((fabsf(dx_3653) > fabsf(dy_3654))) ? S(W[296]) : S(W[81])), &C[2002]); }
if ((eq(get(d_3652, W[978], &C[2003]), S(W[296])))) { if (!tru(E[5].o->v[0])) { return UNDEF; }
float n_3655 = (num(get(d_3652, W[977], &C[2004])) - (dx_3653 / num(js_call(E[6].o->v[0], 1, Vs({ js_call(E[7].o->v[0], 3, Vs({ N(floorf(num(js_add(get(d_3652, W[977], &C[2005]), (((dx_3653 < (float)(0))) ? (float)(0) : (-0.01f)))))), N((float)(0)), N((num(E[8].o->v[0]) - (float)(1))) })) }))))); (void)n_3655;
(void)js_call(E[9].o->v[0], 1, Vs({ (((n_3655 < (float)(0))) ? N((n_3655 * 0.3f)) : (((n_3655 > num(E[8].o->v[0]))) ? js_add(E[8].o->v[0], ((n_3655 - num(E[8].o->v[0])) * 0.3f)) : N(n_3655))) }));
return UNDEF; }
{ if ((eq(E[10].o->v[0], S(W[23])))) { int w_3656 = (((dy_3654 < (float)(0))) ? 1 : (-1)); (void)w_3656;
V ok_3657 = js_call(E[11].o->v[0], 1, Vs({ N((float)(w_3656)) })); (void)ok_3657;
bset(E[12].o, val((tru(ok_3657) ? dy_3654 : (dy_3654 * 0.25f))));
if (((((!eq(get(js_call(E[13].o->v[0], 0, nullptr), W[331], &C[2006]), S(W[43]))) && tru(ok_3657)) && !tru(js_call(E[14].o->v[0], 0, nullptr))) && (!tru(E[15].o->v[0]) || (!eq(get(E[15].o->v[0], W[87], &C[2007]), N((float)(w_3656))))))) { bset(E[15].o, js_objlit(KT[347], Vs({ N((float)(w_3656)), js_mcall(E[16].o->v[0], W[838], M_none, 2, Vs({ E[3].o->v[0], ok_3657 })) }), 2)); }
if (((tru(js_call(E[14].o->v[0], 0, nullptr)) && tru(ok_3657)) && (!tru(E[15].o->v[0]) || (!eq(get(E[15].o->v[0], W[87], &C[2008]), N((float)(w_3656))))))) { bset(E[15].o, js_objlit(KT[347], Vs({ N((float)(w_3656)), js_mcall(E[16].o->v[0], W[838], M_none, 2, Vs({ E[3].o->v[0], ok_3657 })) }), 2)); }
if (!tru(ok_3657)) { bset(E[15].o, NUL_()); } } else { if (tru(js_call(E[17].o->v[0], 0, nullptr))) { float n_3658 = js_len(js_call(E[18].o->v[0], 0, nullptr)); (void)n_3658;
V f_3659 = js_call(E[7].o->v[0], 3, Vs({ N((num(get(d_3652, W[981], &C[2009])) - (dy_3654 / num(E[19].o->v[0])))), N((float)(0)), N((n_3658 - (float)(1))) })); (void)f_3659;
float i_3660 = rnd(num(f_3659)); (void)i_3660;
bset(E[20].o, val((num(f_3659) - i_3660)));
if ((!eq(N(i_3660), idx(idx(get(E[3].o->v[0], W[786], &C[2010]), get(js_call(E[21].o->v[0], 0, nullptr), W[331], &C[2011])), js_call(E[22].o->v[0], 0, nullptr))))) { (void)js_call(E[23].o->v[0], 1, Vs({ js_mcall(E[24].o->v[0], W[656], M_none, 4, Vs({ get(E[3].o->v[0], W[786], &C[2012]), get(js_call(E[21].o->v[0], 0, nullptr), W[331], &C[2013]), E[10].o->v[0], N(i_3660) })) }));
(void)js_call(E[25].o->v[0], 0, nullptr); } } else { V v_3661 = js_call(E[7].o->v[0], 1, Vs({ N((num(get(d_3652, W[980], &C[2014])) - (dy_3654 / num(E[26].o->v[0])))) })); (void)v_3661;
(void)js_call(E[23].o->v[0], 1, Vs({ js_mcall(E[24].o->v[0], W[656], M_none, 4, Vs({ get(E[3].o->v[0], W[786], &C[2015]), get(js_call(E[21].o->v[0], 0, nullptr), W[331], &C[2016]), E[10].o->v[0], N((rnd((num(v_3661) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[25].o->v[0], 0, nullptr); } } }
return UNDEF;
}
static V w533(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b533(E, (n > 0 ? A[0] : UNDEF))); }
/* end, avatar-round.js:55 */
static V b534(V *E) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
if ((eq(get(js_call(E[1].o->v[0], 0, nullptr), W[331], &C[2017]), S(W[43])))) { bset(E[2].o, val(0)); }
V d_3662 = E[0].o->v[0]; (void)d_3662;
V p_3663 = get(d_3662, W[976], &C[2018]); (void)p_3663;
V a_3664 = idx(get(d_3662, W[979], &C[2019]), 0); (void)a_3664;
V z_3665 = idx(get(d_3662, W[979], &C[2020]), (js_len(get(d_3662, W[979], &C[2021])) - (float)(1))); (void)z_3665;
float dt_3666 = mx((float)(16), (num(idx(z_3665, 0)) - num(idx(a_3664, 0)))); (void)dt_3666;
float vx_3667 = ((num(idx(z_3665, 1)) - num(idx(a_3664, 1))) / dt_3666); (void)vx_3667;
float vy_3668 = ((num(idx(z_3665, 2)) - num(idx(a_3664, 2))) / dt_3666); (void)vy_3668;
float dx_3669 = (num(idx(p_3663, 0)) - num(idx(get(d_3662, W[675], &C[2022]), 0))); (void)dx_3669;
float dy_3670 = (num(idx(p_3663, 1)) - num(idx(get(d_3662, W[675], &C[2023]), 1))); (void)dy_3670;
bset(E[0].o, NUL_());
if (tru(get(d_3662, W[788], &C[2024]))) { { V l_3793 = get(E[3].o->v[0], W[315], &C[2025]); if (l_3793.t != T_OBJ || l_3793.o->kind != K_ARR) js_bad("for of"); else for (int i_3794 = 0; i_3794 < l_3793.o->n; i_3794++) { V v_3673 = l_3793.o->v[i_3794]; (void)v_3673; { ({ V t_3796 = v_3673; auto t_3797 = 0; auto t_3798 = js_add(idx(t_3796, t_3797), (num(js_call(E[4].o->v[0], 3, Vs({ N(((vx_3667 * (float)(1000)) / num(get(E[5].o->v[0], W[946], &C[2026])))), N((float)((-22))), N((float)(22)) }))) * 0.8f)); setidx(t_3796, t_3797, t_3798); (void)0; });
({ V t_3799 = v_3673; auto t_3800 = 1; auto t_3801 = js_add(idx(t_3799, t_3800), (num(js_call(E[4].o->v[0], 3, Vs({ N((((-vy_3668) * (float)(1000)) / num(get(E[5].o->v[0], W[946], &C[2027])))), N((float)((-22))), N((float)(26)) }))) * 0.8f)); setidx(t_3799, t_3800, t_3801); (void)0; }); } } }
(void)js_mcall(E[3].o->v[0], W[813], M_none, 0, nullptr);
return UNDEF; }
if (!tru(get(d_3662, W[978], &C[2028]))) { return js_call(E[6].o->v[0], 1, Vs({ p_3663 })); }
if ((eq(get(d_3662, W[978], &C[2029]), S(W[296])))) { V n_3674 = (((fabsf(vx_3667) > 0.3f)) ? N((num(E[7].o->v[0]) - ((vx_3667 * (float)(160)) / num(js_call(E[8].o->v[0], 1, Vs({ js_call(E[4].o->v[0], 3, Vs({ E[9].o->v[0], N((float)(0)), N((num(E[10].o->v[0]) - (float)(1))) })) })))))) : E[7].o->v[0]); (void)n_3674;
(void)js_call(E[11].o->v[0], 1, Vs({ ((((rnd(num(n_3674)) == rnd(num(get(d_3662, W[977], &C[2030]))))) && ((fabsf(vx_3667) > 0.3f))) ? N((num(get(d_3662, W[977], &C[2031])) - sgn(vx_3667))) : n_3674) }));
return UNDEF; }
if ((!eq(E[12].o->v[0], S(W[23])))) { bset(E[13].o, val(0));
return UNDEF; }
int w_3671 = (((num(E[14].o->v[0]) < (float)(0))) ? 1 : (-1)); (void)w_3671;
V yes_3672 = ({ auto t_3802 = B(((((fabsf(dy_3670) > (0.3f * num(E[15].o->v[0])))) || ((fabsf(vy_3668) > 0.4f))) && ((sgn(({ auto t_3803 = vy_3668; tru(t_3803) ? t_3803 : dy_3670; })) == sgn(dy_3670))))); tru(t_3802) ? js_call(E[16].o->v[0], 1, Vs({ N((float)(w_3671)) })) : t_3802; }); (void)yes_3672;
bset(E[17].o, js_objlit(KT[348], Vs({ N((float)((tru(yes_3672) ? w_3671 : 0))), N((tru(yes_3672) ? ((float)((-w_3671)) * num(js_call(E[18].o->v[0], 0, nullptr))) : (float)(0))) }), 2));
return UNDEF;
}
static V w534(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b534(E)); }
/* a function, avatar-round.js:70 */
static V b537(V *E) {
return js_objlit(KT[345], Vs({ E[0].o->v[0] }), 1);
}
static V w537(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b537(E)); }
/* tap, avatar-round.js:62 */
static V b536(V *E, V p_3677) {
if ((((fabsf((num(idx(p_3677, 0)) - (num(idx(get(E[0].o->v[0], W[44], &C[2032]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[73], &C[2033])) * num(E[1].o->v[0])))) && ((fabsf((num(idx(p_3677, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[44], &C[2034]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[73], &C[2035])) * num(E[1].o->v[0])))))) { return js_call(E[2].o->v[0], 0, nullptr); }
{ V l_3804 = E[3].o->v[0]; if (l_3804.t != T_OBJ || l_3804.o->kind != K_ARR) js_bad("for of"); else for (int i_3805 = 0; i_3805 < l_3804.o->n; i_3805++) { V w_3679 = l_3804.o->v[i_3805]; (void)w_3679; { if ((((fabsf((num(idx(p_3677, 0)) - num(get(w_3679, W[296], &C[2036])))) < ((num(get(w_3679, W[87], &C[2037])) / (float)(2)) + (float)(6)))) && ((fabsf((num(idx(p_3677, 1)) - num(get(w_3679, W[81], &C[2038])))) < (float)(22))))) { bset(E[4].o, get(w_3679, W[852], &C[2039]));
bset(E[5].o, val(0));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; } } } }
if (((hyp(num(idx(p_3677, 0)), (num(idx(p_3677, 1)) - (num(get(E[0].o->v[0], W[61], &C[2040])) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[60], &C[2041])) * num(E[1].o->v[0]))))) { if (tru(E[7].o->v[0])) { V x_3680 = idx(p_3677, 0); (void)x_3680;
V i_3681 = E[8].o->v[0]; (void)i_3681;
while ((((num(x_3680) > ((((num(idx(E[7].o->v[0], i_3681)) / (float)(2)) * num(get(E[0].o->v[0], W[54], &C[2042]))) + (num(get(E[0].o->v[0], W[57], &C[2043])) / (float)(2))) * num(E[1].o->v[0])))) && ((num(i_3681) < num(E[9].o->v[0]))))) { x_3680 = val((num(x_3680) - num(js_call(E[10].o->v[0], 1, Vs({ i_3681 })))));
(void)({ float t_3807 = num(i_3681); i_3681 = val((t_3807 + 1)); t_3807; }); }
while ((((num(x_3680) < ((-(((num(idx(E[7].o->v[0], i_3681)) / (float)(2)) * num(get(E[0].o->v[0], W[54], &C[2044]))) + (num(get(E[0].o->v[0], W[57], &C[2045])) / (float)(2)))) * num(E[1].o->v[0])))) && ((num(i_3681) > (float)(0))))) { (void)({ float t_3808 = num(i_3681); i_3681 = val((t_3808 + -1)); t_3808; });
x_3680 = js_add(x_3680, js_call(E[10].o->v[0], 1, Vs({ i_3681 }))); }
(void)js_call(E[11].o->v[0], 1, Vs({ i_3681 })); }
return UNDEF; }
if (((((tru(js_call(E[12].o->v[0], 0, nullptr)) && (!eq(E[4].o->v[0], S(W[23])))) && ((fabsf((num(idx(p_3677, 0)) - (num(get(E[0].o->v[0], W[66], &C[2046])) * num(E[1].o->v[0])))) < (0.16f * num(E[1].o->v[0]))))) && ((num(idx(p_3677, 1)) > ((num(idx(get(E[0].o->v[0], W[67], &C[2047]), 0)) - 0.12f) * num(E[1].o->v[0]))))) && ((num(idx(p_3677, 1)) < (num(js_add(idx(get(E[0].o->v[0], W[67], &C[2048]), 1), 0.12f)) * num(E[1].o->v[0])))))) { if (!tru(js_call(E[13].o->v[0], 0, nullptr))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[656], M_none, 4, Vs({ get(E[16].o->v[0], W[786], &C[2049]), get(js_call(E[17].o->v[0], 0, nullptr), W[331], &C[2050]), E[4].o->v[0], N((rnd((num(js_call(E[18].o->v[0], 1, Vs({ N((((num(idx(get(E[0].o->v[0], W[67], &C[2051]), 1)) * num(E[1].o->v[0])) - num(idx(p_3677, 1))) / num(E[19].o->v[0]))) }))) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; }
V i_3682 = js_add(idx(idx(get(E[16].o->v[0], W[786], &C[2052]), get(js_call(E[17].o->v[0], 0, nullptr), W[331], &C[2053])), js_call(E[20].o->v[0], 0, nullptr)), rnd(((num(idx(p_3677, 1)) - ((num(js_add(idx(get(E[0].o->v[0], W[67], &C[2054]), 0), idx(get(E[0].o->v[0], W[67], &C[2055]), 1))) / (float)(2)) * num(E[1].o->v[0]))) / num(E[21].o->v[0])))); (void)i_3682;
if ((((num(i_3682) >= (float)(0))) && ((num(i_3682) < js_len(js_call(E[22].o->v[0], 0, nullptr)))))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[656], M_none, 4, Vs({ get(E[16].o->v[0], W[786], &C[2056]), get(js_call(E[17].o->v[0], 0, nullptr), W[331], &C[2057]), E[4].o->v[0], i_3682 })) }));
(void)js_call(E[6].o->v[0], 0, nullptr); }
return UNDEF; }
if ((eq(get(js_call(E[23].o->v[0], 0, nullptr), W[331], &C[2058]), S(W[43])))) { (void)js_call(E[24].o->v[0], 1, Vs({ js_call(E[25].o->v[0], 1, Vs({ E[26].o->v[0] })) }));
return UNDEF; }
V m_3678 = idx(js_arr(Vs({ S(W[696]), S(W[108]), S(W[709]) }), 3), floorf((js_random() * (float)(3)))); (void)m_3678;
(void)js_mcall(E[16].o->v[0], W[800], M_none, 2, Vs({ js_mcall(E[27].o->v[0], W[771], M_none, 1, Vs({ m_3678 })), js_fn(w537, Vs({ O(E[28].o) }), 1) }));
return UNDEF;
}
static V w536(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b536(E, (n > 0 ? A[0] : UNDEF))); }
/* key, avatar-round.js:72 */
static V b538(V *E, V k_3683) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if (((eq(k_3683, S(W[984]))) || (eq(k_3683, S(W[985]))))) { return js_call(E[1].o->v[0], 1, Vs({ js_add(((eq(E[2].o->v[0], NUL_())) ? E[3].o->v[0] : E[2].o->v[0]), (float)(((eq(k_3683, S(W[985]))) ? 1 : (-1)))) })); }
int w_3684 = ((eq(k_3683, S(W[986]))) ? 1 : (-1)); (void)w_3684;
if ((eq(E[4].o->v[0], S(W[23])))) { V ok_3685 = js_call(E[5].o->v[0], 1, Vs({ N((float)(w_3684)) })); (void)ok_3685;
if (!tru(ok_3685)) { return UNDEF; }
if ((eq(get(js_call(E[6].o->v[0], 0, nullptr), W[331], &C[2059]), S(W[43])))) { return js_call(E[7].o->v[0], 1, Vs({ N((float)(w_3684)) })); }
bset(E[8].o, js_objlit(KT[347], Vs({ N((float)(w_3684)), js_mcall(E[9].o->v[0], W[838], M_none, 2, Vs({ E[10].o->v[0], ok_3685 })) }), 2));
bset(E[11].o, val((-w_3684)));
bset(E[12].o, js_objlit(KT[348], Vs({ N((float)(w_3684)), N(((float)((-w_3684)) * num(js_call(E[13].o->v[0], 0, nullptr)))) }), 2)); } else { if (tru(js_call(E[14].o->v[0], 0, nullptr))) { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[656], M_none, 4, Vs({ get(E[10].o->v[0], W[786], &C[2060]), get(js_call(E[17].o->v[0], 0, nullptr), W[331], &C[2061]), E[4].o->v[0], js_call(E[18].o->v[0], 3, Vs({ js_add(idx(idx(get(E[10].o->v[0], W[786], &C[2062]), get(js_call(E[17].o->v[0], 0, nullptr), W[331], &C[2063])), js_call(E[19].o->v[0], 0, nullptr)), (float)(w_3684)), N((float)(0)), N((js_len(js_call(E[20].o->v[0], 0, nullptr)) - (float)(1))) })) })) })); } else { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[656], M_none, 4, Vs({ get(E[10].o->v[0], W[786], &C[2064]), get(js_call(E[17].o->v[0], 0, nullptr), W[331], &C[2065]), E[4].o->v[0], js_call(E[18].o->v[0], 1, Vs({ N((num(idx(idx(get(E[10].o->v[0], W[786], &C[2066]), get(js_call(E[17].o->v[0], 0, nullptr), W[331], &C[2067])), E[4].o->v[0])) - ((float)(w_3684) * 0.06f))) })) })) })); } }
(void)js_call(E[21].o->v[0], 0, nullptr);
return UNDEF;
}
static V w538(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b538(E, (n > 0 ? A[0] : UNDEF))); }
/* text, avatar-round.js:75 */
static V b539(V *E, V t_3686, V x_3687, V y_3688, V px_3689, V weight_3690, V c_3691, V a_3692) {
if (a_3692.t == T_UNDEF) a_3692 = N((float)(1)); set(E[0].o->v[0], W[248], a_3692, &C[2068]);
set(E[0].o->v[0], W[254], js_add(js_add(js_add(js_add(weight_3690, S(W[987])), px_3689), S(W[975])), E[1].o->v[0]), &C[2069]);
set(E[0].o->v[0], W[260], S(W[266]), &C[2070]);
set(E[0].o->v[0], W[262], S(W[261]), &C[2071]);
set(E[0].o->v[0], W[233], c_3691, &C[2072]);
(void)js_mcall(E[0].o->v[0], W[263], M_fillText, 3, Vs({ t_3686, x_3687, y_3688 }));
set(E[0].o->v[0], W[248], val(1), &C[2073]);
return UNDEF;
}
static V w539(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b539(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* where, avatar-round.js:77 */
static V b542(V *E) {
V held_3696 = ({ auto t_3809 = ({ auto t_3810 = E[0].o->v[0]; tru(t_3810) ? get(E[0].o->v[0], W[788], &C[2074]) : t_3810; }); tru(t_3809) ? t_3809 : get(E[1].o->v[0], W[695], &C[2075]); }); (void)held_3696;
V all_3697 = ({ auto t_3811 = ({ auto t_3812 = held_3696; tru(t_3812) ? t_3812 : B((num(E[2].o->v[0]) > (float)(0))); }); tru(t_3811) ? t_3811 : B(eq(idx(get(js_call(E[3].o->v[0], 0, nullptr), W[479], &C[2076]), 0), S(W[476]))); }); (void)all_3697;
if (tru(all_3697)) { V tools_3699 = ({ auto t_3813 = ({ auto t_3814 = js_call(E[4].o->v[0], 0, nullptr); tru(t_3814) ? B((!tru(held_3696))) : t_3814; }); tru(t_3813) ? B((!((num(E[2].o->v[0]) > (float)(0))))) : t_3813; }); (void)tools_3699;
bool who_3700 = ((eq(get(js_call(E[3].o->v[0], 0, nullptr), W[331], &C[2077]), S(W[40]))) && !tru(held_3696)); (void)who_3700;
float r_3701 = ((tru(tools_3699) ? 0.64f : ((who_3700) ? 0.74f : 0.86f)) * num(E[5].o->v[0])); (void)r_3701;
return js_mcall(E[6].o->v[0], W[952], M_none, 6, Vs({ E[1].o->v[0], js_arr(Vs({ S(W[476]) }), 1), N(r_3701), E[5].o->v[0], js_add(E[5].o->v[0], ((tru(tools_3699) ? (-0.03f) : ((who_3700) ? 0.04f : (-0.05f))) * num(E[5].o->v[0]))), N((float)((tru(held_3696) ? 0 : 1))) })); }
V c_3698 = js_mcall(E[6].o->v[0], W[952], M_none, 5, Vs({ E[1].o->v[0], get(js_call(E[3].o->v[0], 0, nullptr), W[479], &C[2078]), E[5].o->v[0], E[5].o->v[0], N((num(E[5].o->v[0]) - (0.04f * num(E[5].o->v[0])))) })); (void)c_3698;
if ((!eq(E[7].o->v[0], S(W[23])))) { ({ V t_3815 = c_3698;  auto t_3817 = (num(get(t_3815, W[81], &C[2079])) - (0.1f * num(E[5].o->v[0]))); set(t_3815, W[81], val(t_3817), &C[2079]); (void)0; }); }
return c_3698;
return UNDEF;
}
static V w542(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b542(E)); }
/* step, avatar-round.js:81 */
static V b543(V *E, V dt_3702) {
set(E[0].o->v[0], W[819], val(eq(get(js_call(E[1].o->v[0], 0, nullptr), W[331], &C[2080]), S(W[362]))), &C[2081]);
dt_3702 = val(mn(0.05f, num(dt_3702)));
bset(E[2].o, js_add(E[2].o->v[0], (num(dt_3702) * (float)(1000))));
bset(E[3].o, js_add(E[3].o->v[0], dt_3702));
bset(E[4].o, val(mx((float)(0), (num(E[4].o->v[0]) - num(dt_3702)))));
bset(E[5].o, val(mx((float)(0), (num(E[5].o->v[0]) - (num(dt_3702) * 1.6f)))));
if (((((tru(E[6].o->v[0]) && !tru(get(E[6].o->v[0], W[978], &C[2082]))) && !tru(get(E[6].o->v[0], W[788], &C[2083]))) && (((num(E[2].o->v[0]) - num(get(E[6].o->v[0], W[222], &C[2084]))) > num(get(E[7].o->v[0], W[69], &C[2085]))))) && ((num(idx(get(E[6].o->v[0], W[675], &C[2086]), 1)) < (num(get(E[7].o->v[0], W[70], &C[2087])) * num(E[8].o->v[0])))))) { set(E[6].o->v[0], W[788], val(true), &C[2088]);
(void)js_mcall(E[0].o->v[0], W[811], M_none, 1, Vs({ js_call(E[9].o->v[0], 1, Vs({ get(E[6].o->v[0], W[976], &C[2089]) })) }));
(void)js_mcall(E[0].o->v[0], W[812], M_none, 1, Vs({ js_call(E[9].o->v[0], 1, Vs({ get(E[6].o->v[0], W[976], &C[2090]) })) }));
if (tru(get(js_global("navigator"), W[988], &C[2091]))) { { (void)js_mcall(js_global("navigator"), W[988], M_none, 1, Vs({ N((float)(8)) })); } } }
if ((!eq(E[10].o->v[0], NUL_()))) { V n_3706 = js_add(js_add(E[11].o->v[0], ((num(E[10].o->v[0]) - num(E[11].o->v[0])) * mn((float)(1), (num(dt_3702) * (float)(11))))), (sgn((num(E[10].o->v[0]) - num(E[11].o->v[0]))) * mn(fabsf((num(E[10].o->v[0]) - num(E[11].o->v[0]))), (num(dt_3702) * 0.6f)))); (void)n_3706;
if (((fabsf((num(E[10].o->v[0]) - num(n_3706))) < 0.01f))) { V i_3707 = E[10].o->v[0]; (void)i_3707;
bset(E[10].o, NUL_());
(void)js_call(E[12].o->v[0], 1, Vs({ i_3707 })); } else { (void)js_call(E[12].o->v[0], 1, Vs({ n_3706 })); } }
if (tru(E[13].o->v[0])) { bset(E[14].o, js_add(E[14].o->v[0], (((num(get(E[13].o->v[0], W[983], &C[2092])) - num(E[14].o->v[0])) * mn((float)(1), (num(dt_3702) * (float)(15)))) + (sgn((num(get(E[13].o->v[0], W[983], &C[2093])) - num(E[14].o->v[0]))) * mn(fabsf((num(get(E[13].o->v[0], W[983], &C[2094])) - num(E[14].o->v[0]))), (num(dt_3702) * (float)(260)))))));
if (((fabsf((num(get(E[13].o->v[0], W[983], &C[2095])) - num(E[14].o->v[0]))) < (float)(3)))) { (void)js_call(E[15].o->v[0], 0, nullptr); } }
bool still_3703 = ((!!tru(E[13].o->v[0]) || (!eq(E[10].o->v[0], NUL_()))) || !!(((tru(E[6].o->v[0]) && !tru(get(E[6].o->v[0], W[788], &C[2096]))) && tru(get(E[6].o->v[0], W[978], &C[2097]))) && ((eq(get(E[6].o->v[0], W[978], &C[2098]), S(W[296]))) || (eq(E[16].o->v[0], S(W[23])))))); (void)still_3703;
if (!(still_3703)) { (void)js_mcall(E[0].o->v[0], W[163], M_none, 1, Vs({ dt_3702 })); }
if ((tru(E[17].o->v[0]) && (!(still_3703) || !tru(get(E[17].o->v[0], W[989], &C[2099]))))) { (void)js_mcall(get(E[17].o->v[0], W[947], &C[2100]), W[163], M_none, 0, nullptr);
set(E[17].o->v[0], W[989], val(true), &C[2101]); }
(void)js_mcall(E[18].o->v[0], W[163], M_none, 3, Vs({ E[0].o->v[0], dt_3702, (tru(E[6].o->v[0]) ? E[19].o->v[0] : NUL_()) }));
if (tru(E[17].o->v[0])) { set(get(E[17].o->v[0], W[947], &C[2103]), W[900], get(E[0].o->v[0], W[900], &C[2102]), &C[2104]);
set(get(E[17].o->v[0], W[947], &C[2106]), W[105], get(E[0].o->v[0], W[105], &C[2105]), &C[2107]);
set(get(E[17].o->v[0], W[947], &C[2109]), W[215], get(E[0].o->v[0], W[215], &C[2108]), &C[2110]); }
if (((still_3703) && tru(E[20].o->v[0]))) { return UNDEF; }
V to_3704 = js_call(E[21].o->v[0], 0, nullptr); (void)to_3704;
float k_3705 = mn((float)(1), (num(dt_3702) * (float)((((((num(E[4].o->v[0]) > (float)(0))) || ((num(E[3].o->v[0]) > num(js_add(get(E[7].o->v[0], W[74], &C[2111]), 1.5f))))) || (!eq(idx(E[22].o->v[0], 0), get(E[0].o->v[0], W[786], &C[2112])))) ? 9 : 4)))); (void)k_3705;
if (!tru(E[20].o->v[0])) { bset(E[20].o, ({ V t_3818 = js_objlit(nullptr, nullptr, 0); js_assign(t_3818, to_3704); t_3818; })); } else { set(E[20].o->v[0], W[946], val(expf(num(js_call(E[23].o->v[0], 3, Vs({ N(logf(num(get(E[20].o->v[0], W[946], &C[2113])))), N(logf(num(get(to_3704, W[946], &C[2114])))), N(k_3705) }))))), &C[2115]);
set(E[20].o->v[0], W[296], js_call(E[23].o->v[0], 3, Vs({ get(E[20].o->v[0], W[296], &C[2116]), get(to_3704, W[296], &C[2117]), N(k_3705) })), &C[2118]);
set(E[20].o->v[0], W[81], js_call(E[23].o->v[0], 3, Vs({ get(E[20].o->v[0], W[81], &C[2119]), get(to_3704, W[81], &C[2120]), N(k_3705) })), &C[2121]); }
return UNDEF;
}
static V w543(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b543(E, (n > 0 ? A[0] : UNDEF))); }
/* ring, avatar-round.js:97 */
static V b545(V *E, V r_3729, V w_3730, V c_3731) {
(void)js_mcall(E[0].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[0].o->v[0], W[227], M_arc, 5, Vs({ E[1].o->v[0], E[2], r_3729, N(0.3f), N((3.14159265f - 0.3f)) }));
set(E[0].o->v[0], W[232], w_3730, &C[2132]);
set(E[0].o->v[0], W[234], c_3731, &C[2133]);
(void)js_mcall(E[0].o->v[0], W[236], M_stroke, 0, nullptr);
return UNDEF;
}
static V w545(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b545(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sq, avatar-round.js:97 */
static float b546(float v_3732) {
return (v_3732 * v_3732);
}
static V w546(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b546((n > 0 ? num(A[0]) : NAN))); }
/* half, avatar-round.js:101 */
static float b547(V *E, V i_3735, V big_3736) {
return (((num(idx(E[0].o->v[0], i_3735)) * num(js_call(E[1].o->v[0], 3, Vs({ get(E[2].o->v[0], W[55], &C[2141]), get(E[2].o->v[0], W[54], &C[2142]), big_3736 })))) / (float)(2)) * num(E[3].o->v[0]));
}
static V w547(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b547(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, avatar-round.js:101 */
static V b548(V *E, float i_3737) {
return js_call(E[0].o->v[0], 1, Vs({ N(((float)(1) - fabsf((i_3737 - num(E[1].o->v[0]))))) }));
}
static V w548(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b548(E, (n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-round.js:101 */
static V b549(V *E, V i_3738, V x_3739) {
return js_call(E[0].o->v[0], 7, Vs({ get(idx(E[1].o->v[0], i_3738), W[478], &C[2143]), js_add(E[2].o->v[0], x_3739), js_add(js_add(E[2].o->v[0], (num(get(E[3].o->v[0], W[53], &C[2144])) * num(E[2].o->v[0]))), num(E[4])), N((num(js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[55], &C[2145]), get(E[3].o->v[0], W[54], &C[2146]), js_call(E[6], 1, Vs({ i_3738 })) }))) * num(E[2].o->v[0]))), N((float)(600)), E[7].o->v[0], js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[56], &C[2147]), N((float)(1)), js_call(E[6], 1, Vs({ i_3738 })) })) }));
}
static V w549(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b549(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b550(V *E, V n_3762) {
return js_objlit(KT[350], Vs({ n_3762, ({ auto t_3823 = ({ auto t_3824 = B(eq(n_3762, S(W[30]))); tru(t_3824) ? get(js_call(E[0].o->v[0], 0, nullptr), W[480], &C[2161]) : t_3824; }); tru(t_3823) ? t_3823 : idx(get(E[1].o->v[0], W[648], &C[2162]), n_3762); }) }), 2);
}
static V w550(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b550(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b551(V *E, V l_3763) {
return js_add(get(js_mcall(E[0].o->v[0], W[255], M_measureText, 1, Vs({ get(l_3763, W[222], &C[2165]) })), W[256], &C[2166]), (0.12f * num(E[1].o->v[0])));
}
static V w551(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b551(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b552(V s_3764, V v_3765) {
return js_add(s_3764, v_3765);
}
static V w552(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b552((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:107 */
static V b553(V *E, float v_3766, V i_3767) {
setidx(E[0], i_3767, val((v_3766 * num(E[1]))));
return UNDEF;
}
static V w553(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b553(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:108 */
static V b554(V *E, V l_3768, V i_3769) {
V mid_3770 = js_add(E[0].o->v[0], (num(idx(E[1], i_3769)) / (float)(2))); (void)mid_3770;
bool on_3771 = eq(get(l_3768, W[852], &C[2168]), E[2].o->v[0]); (void)on_3771;
if ((on_3771)) { (void)js_mcall(E[3].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[258], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[64], &C[2169])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3769), N((num(get(E[6].o->v[0], W[64], &C[2170])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[64], &C[2171])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[233], S(W[994]), &C[2172]);
(void)js_mcall(E[3].o->v[0], W[167], M_fill, 0, nullptr); } else { (void)js_mcall(E[3].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[258], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[64], &C[2173])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3769), N((num(get(E[6].o->v[0], W[64], &C[2174])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[64], &C[2175])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[233], S(W[993]), &C[2176]);
(void)js_mcall(E[3].o->v[0], W[167], M_fill, 0, nullptr); }
(void)js_call(E[7].o->v[0], 6, Vs({ get(l_3768, W[222], &C[2177]), js_add(E[4].o->v[0], mid_3770), js_add(js_add(E[4].o->v[0], num(E[5])), (0.003f * num(E[4].o->v[0]))), N((num(E[8]) * num(E[9]))), N((float)(600)), ((on_3771) ? E[10].o->v[0] : E[11].o->v[0]) }));
(void)js_mcall(E[12].o->v[0], W[239], M_push, 1, Vs({ js_objlit(KT[351], Vs({ get(l_3768, W[852], &C[2178]), mid_3770, N(num(E[5])), idx(E[1], i_3769) }), 4) }));
bset(E[0].o, js_add(E[0].o->v[0], js_add(idx(E[1], i_3769), ((0.015f * num(E[4].o->v[0])) * num(E[9])))));
return UNDEF;
}
static V w554(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b554(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* paint, avatar-round.js:91 */
static V b544(V *E, V ctx_3708) {
if (!tru(E[0].o->v[0])) { (void)js_call(E[1].o->v[0], 1, Vs({ N((float)(0)) })); }
bset(E[2].o, ctx_3708);
(void)js_mcall(E[2].o->v[0], W[228], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ E[3].o->v[0], E[3].o->v[0], E[3].o->v[0], N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[247], M_clip, 0, nullptr);
set(E[2].o->v[0], W[233], E[4].o->v[0], &C[2122]);
(void)js_mcall(E[2].o->v[0], W[249], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N(((float)(2) * num(E[3].o->v[0]))), N(((float)(2) * num(E[3].o->v[0]))) }));
if (!tru(E[5].o->v[0])) { (void)js_call(E[6].o->v[0], 0, nullptr); }
V c_3709 = E[0].o->v[0]; (void)c_3709;
bool moves_3710 = eq(get(js_call(E[7].o->v[0], 0, nullptr), W[331], &C[2123]), S(W[43])); (void)moves_3710;
if (((tru(E[8].o->v[0]) && tru(js_call(E[9].o->v[0], 0, nullptr))) && tru(E[10].o->v[0]))) { (void)js_mcall(E[11].o->v[0], W[274], M_none, 3, Vs({ E[2].o->v[0], E[12].o->v[0], ({ V t_3819 = js_objlit(nullptr, nullptr, 0); js_assign(t_3819, c_3709); js_put(t_3819, W[81], js_add(get(c_3709, W[81], &C[2124]), E[8].o->v[0])); t_3819; }) }));
(void)js_mcall(E[11].o->v[0], W[274], M_none, 3, Vs({ E[2].o->v[0], get(E[10].o->v[0], W[947], &C[2125]), ({ V t_3820 = js_objlit(nullptr, nullptr, 0); js_assign(t_3820, c_3709); js_put(t_3820, W[81], N((num(js_add(get(c_3709, W[81], &C[2126]), E[8].o->v[0])) - (sgn(num(E[8].o->v[0])) * num(js_call(E[13].o->v[0], 0, nullptr)))))); t_3820; }) })); } else { (void)js_mcall(E[11].o->v[0], W[274], M_none, 4, Vs({ E[2].o->v[0], E[12].o->v[0], c_3709, (((tru(E[8].o->v[0]) && tru(E[10].o->v[0])) && !(moves_3710)) ? js_objlit(KT[349], Vs({ get(js_call(E[14].o->v[0], 0, nullptr), W[331], &C[2127]), get(E[10].o->v[0], W[947], &C[2128]), E[8].o->v[0], js_call(E[13].o->v[0], 0, nullptr) }), 4) : NUL_()) })); }
V a_3711 = (((num(E[15].o->v[0]) > (float)(0))) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(get(E[17].o->v[0], W[74], &C[2129])) - num(E[15].o->v[0])) * (float)(5)))) })) : (((moves_3710) && !tru(E[18].o->v[0])) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(E[19].o->v[0]) - num(get(E[17].o->v[0], W[75], &C[2130]))) * 2.5f))) })) : N((float)(1)))); (void)a_3711;
float fade_3712 = (num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf(num(E[8].o->v[0])) / (0.7f * num(E[3].o->v[0]))))) }))) * num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf((num(E[20].o->v[0]) - num(E[21].o->v[0]))) * 2.4f))) })))); (void)fade_3712;
float up_3713 = (((-((float)(1) - num(a_3711))) * 0.36f) * num(E[3].o->v[0])); (void)up_3713;
if (((num(a_3711) > (float)(0)))) { V ay_3714 = js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[61], &C[2131])) * num(E[3].o->v[0]))), up_3713); (void)ay_3714;
V ring_3715 = js_fn(w545, Vs({ O(E[2].o), O(E[3].o), ay_3714 }), 3); (void)ring_3715;
V t_3821 = get(E[17].o->v[0], W[62], &C[2134]); V n_3716 = idx(t_3821, 0); (void)n_3716; V w_3717 = idx(t_3821, 1); (void)w_3717; V inner_3718 = idx(t_3821, 2); (void)inner_3718; V outer_3719 = idx(t_3821, 3); (void)outer_3719;
V sq_3720 = js_fn(w546, nullptr, 0); (void)sq_3720;
set(E[2].o->v[0], W[231], S(W[250]), &C[2135]);
{ int i_3733 = 0; (void)i_3733; for (; (((float)(i_3733) < num(n_3716))); i_3733++) { (void)js_call(ring_3715, 3, Vs({ N(((num(get(E[17].o->v[0], W[60], &C[2136])) * num(E[3].o->v[0])) + (((num(w_3717) * num(E[3].o->v[0])) * ((float)(i_3733) + 0.5f)) / num(n_3716)))), N(((num(w_3717) * num(E[3].o->v[0])) / num(n_3716))), js_add(js_add(S(W[990]), (num(outer_3719) * num(js_call(sq_3720, 1, Vs({ N(((float)(1) - ((float)(i_3733) / num(n_3716)))) }))))), S(W[991])) })); } }
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ E[3].o->v[0], ay_3714, N((num(get(E[17].o->v[0], W[60], &C[2137])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[233], E[22].o->v[0], &C[2138]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
{ int i_3734 = 0; (void)i_3734; for (; (((float)(i_3734) < num(n_3716))); i_3734++) { (void)js_call(ring_3715, 3, Vs({ N(((num(get(E[17].o->v[0], W[60], &C[2139])) * num(E[3].o->v[0])) - (((num(w_3717) * num(E[3].o->v[0])) * ((float)(i_3734) + 0.5f)) / num(n_3716)))), N(((num(w_3717) * num(E[3].o->v[0])) / num(n_3716))), js_add(js_add(S(W[992]), (num(inner_3718) * num(js_call(sq_3720, 1, Vs({ N(((float)(1) - ((float)(i_3734) / num(n_3716)))) }))))), S(W[991])) })); } }
(void)js_mcall(E[2].o->v[0], W[228], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ E[3].o->v[0], ay_3714, N((num(get(E[17].o->v[0], W[60], &C[2140])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[247], M_clip, 0, nullptr);
V b_3721 = js_call(E[16].o->v[0], 3, Vs({ N(floorf(num(E[20].o->v[0]))), N((float)(0)), N((num(E[23].o->v[0]) - (float)(1))) })); (void)b_3721;
float f_3722 = (num(E[20].o->v[0]) - num(b_3721)); (void)f_3722;
V half_3723 = js_fn(w547, Vs({ O(E[5].o), O(E[24].o), O(E[17].o), O(E[3].o) }), 4); (void)half_3723;
V big_3724 = js_fn(w548, Vs({ O(E[16].o), O(E[20].o) }), 2); (void)big_3724;
V put_3725 = js_fn(w549, Vs({ O(E[25].o), O(E[26].o), O(E[3].o), O(E[17].o), val(up_3713), O(E[24].o), big_3724, O(E[4].o) }), 8); (void)put_3725;
float gap_3726 = (num(get(E[17].o->v[0], W[57], &C[2148])) * num(E[3].o->v[0])); (void)gap_3726;
V d_3727 = js_add(js_add(js_call(half_3723, 2, Vs({ b_3721, js_call(big_3724, 1, Vs({ b_3721 })) })), js_call(half_3723, 2, Vs({ js_add(b_3721, (float)(1)), js_call(big_3724, 1, Vs({ js_add(b_3721, (float)(1)) })) }))), gap_3726); (void)d_3727;
V x_3728 = val(((-f_3722) * num(d_3727))); (void)x_3728;
(void)js_call(put_3725, 2, Vs({ b_3721, x_3728 }));
{ float i_3740 = (num(b_3721) - (float)(1)); (void)i_3740; for (; (((i_3740 >= (float)(0))) && ((num(x_3728) > (-num(E[3].o->v[0]))))); ({ float u_ = i_3740; i_3740 += -1; u_; })) { x_3728 = val((num(x_3728) - num(js_add(js_add(js_call(half_3723, 2, Vs({ N((i_3740 + (float)(1))), js_call(big_3724, 1, Vs({ N((i_3740 + (float)(1))) })) })), js_call(half_3723, 2, Vs({ N(i_3740), js_call(big_3724, 1, Vs({ N(i_3740) })) }))), gap_3726))));
(void)js_call(put_3725, 2, Vs({ N(i_3740), x_3728 })); } }
x_3728 = val((((float)(1) - f_3722) * num(d_3727)));
(void)js_call(put_3725, 2, Vs({ js_add(b_3721, (float)(1)), x_3728 }));
{ V i_3741 = js_add(b_3721, (float)(2)); (void)i_3741; for (; (((num(i_3741) <= num(E[23].o->v[0]))) && ((num(x_3728) < num(E[3].o->v[0])))); ({ float t_3822 = num(i_3741); i_3741 = val((t_3822 + 1)); t_3822; })) { x_3728 = js_add(x_3728, js_add(js_add(js_call(half_3723, 2, Vs({ N((num(i_3741) - (float)(1))), js_call(big_3724, 1, Vs({ N((num(i_3741) - (float)(1))) })) })), js_call(half_3723, 2, Vs({ i_3741, js_call(big_3724, 1, Vs({ i_3741 })) }))), gap_3726));
(void)js_call(put_3725, 2, Vs({ i_3741, x_3728 })); } }
(void)js_mcall(E[2].o->v[0], W[237], M_restore, 0, nullptr);
(void)js_call(E[25].o->v[0], 7, Vs({ js_call(E[27].o->v[0], 0, nullptr), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[58], &C[2149])) * num(E[3].o->v[0]))), up_3713), N((num(get(E[17].o->v[0], W[59], &C[2150])) * num(E[3].o->v[0]))), N((float)(450)), E[4].o->v[0], N(fade_3712) })); }
{ V X_3742 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[44], &C[2151]), 0)) * num(E[3].o->v[0]))); (void)X_3742;
V Y_3743 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[44], &C[2152]), 1)) * num(E[3].o->v[0]))); (void)Y_3743;
float q_3744 = (num(get(E[17].o->v[0], W[71], &C[2153])) * num(E[3].o->v[0])); (void)q_3744;
float a0_3745 = ((-0.9f) + (6.283f * num(js_call(E[28].o->v[0], 1, Vs({ E[29].o->v[0] }))))); (void)a0_3745;
float a1_3746 = (a0_3745 + 5.1f); (void)a1_3746;
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_roundRect, 5, Vs({ N((num(X_3742) - (0.16f * num(E[3].o->v[0])))), N((num(Y_3743) - (0.115f * num(E[3].o->v[0])))), N((0.32f * num(E[3].o->v[0]))), N((0.33f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[233], S(W[993]), &C[2154]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
set(E[2].o->v[0], W[234], E[22].o->v[0], &C[2155]);
set(E[2].o->v[0], W[232], val((0.022f * num(E[3].o->v[0]))), &C[2156]);
set(E[2].o->v[0], W[231], S(W[229]), &C[2157]);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ X_3742, Y_3743, N(q_3744), N(a0_3745), N(a1_3746) }));
(void)js_mcall(E[2].o->v[0], W[236], M_stroke, 0, nullptr);
V ex_3747 = js_add(X_3742, (q_3744 * cosf(a1_3746))); (void)ex_3747;
V ey_3748 = js_add(Y_3743, (q_3744 * sinf(a1_3746))); (void)ey_3748;
float z_3749 = (0.62f * q_3744); (void)z_3749;
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[226], M_moveTo, 2, Vs({ js_add(ex_3747, (z_3749 * cosf((a1_3746 - 2.5f)))), js_add(ey_3748, (z_3749 * sinf((a1_3746 - 2.5f)))) }));
(void)js_mcall(E[2].o->v[0], W[241], M_lineTo, 2, Vs({ ex_3747, ey_3748 }));
(void)js_mcall(E[2].o->v[0], W[241], M_lineTo, 2, Vs({ js_add(ex_3747, (z_3749 * cosf((a1_3746 - 0.75f)))), js_add(ey_3748, (z_3749 * sinf((a1_3746 - 0.75f)))) }));
(void)js_mcall(E[2].o->v[0], W[236], M_stroke, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ get(E[30].o->v[0], W[44], &C[2158]), X_3742, js_add(Y_3743, (0.155f * num(E[3].o->v[0]))), N((num(get(E[17].o->v[0], W[72], &C[2159])) * num(E[3].o->v[0]))), N((float)(550)), E[22].o->v[0] })); }
bset(E[31].o, js_arr(nullptr, 0));
if ((tru(js_call(E[32].o->v[0], 0, nullptr)) && !((num(E[15].o->v[0]) > (float)(0))))) { V list_3750 = js_mcall(get(js_call(E[7].o->v[0], 0, nullptr), W[45], &C[2160]), W[268], M_map, 1, Vs({ js_fn(w550, Vs({ O(E[14].o), O(E[33].o) }), 2) })); (void)list_3750;
float px_3751 = (num(get(E[17].o->v[0], W[65], &C[2163])) * num(E[3].o->v[0])); (void)px_3751;
set(E[2].o->v[0], W[254], js_add(js_add(js_add(S(W[974]), px_3751), S(W[975])), E[34].o->v[0]), &C[2164]);
V w_3752 = js_mcall(list_3750, W[268], M_map, 1, Vs({ js_fn(w551, Vs({ O(E[2].o), O(E[3].o) }), 2) })); (void)w_3752;
V sum0_3753 = js_add(js_mcall(w_3752, W[902], M_reduce, 2, Vs({ js_fn(w552, nullptr, 0), N((float)(0)) })), ((0.015f * num(E[3].o->v[0])) * (js_len(list_3750) - (float)(1)))); (void)sum0_3753;
float fit_3754 = mn((float)(1), ((1.5f * num(E[3].o->v[0])) / num(sum0_3753))); (void)fit_3754;
float sum_3755 = (num(sum0_3753) * fit_3754); (void)sum_3755;
(void)js_mcall(w_3752, W[224], M_forEach, 1, Vs({ js_fn(w553, Vs({ w_3752, val(fit_3754) }), 2) }));
Obj *x_3756 = box(val(((-sum_3755) / (float)(2))));
float y_3757 = (num(get(E[17].o->v[0], W[63], &C[2167])) * num(E[3].o->v[0])); (void)y_3757;
(void)js_mcall(list_3750, W[224], M_forEach, 1, Vs({ js_fn(w554, Vs({ O(x_3756), w_3752, O(E[35].o), O(E[2].o), O(E[3].o), val(y_3757), O(E[17].o), O(E[25].o), val(px_3751), val(fit_3754), O(E[4].o), O(E[22].o), O(E[31].o) }), 13) }));
V X_3758 = js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[66], &C[2179])) * num(E[3].o->v[0]))); (void)X_3758;
V y0_3759 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[67], &C[2180]), 0)) * num(E[3].o->v[0]))); (void)y0_3759;
V y1_3760 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[67], &C[2181]), 1)) * num(E[3].o->v[0]))); (void)y1_3760;
float px1_3761 = (0.066f * num(E[3].o->v[0])); (void)px1_3761;
if (tru(js_call(E[36].o->v[0], 0, nullptr))) { V C_3772 = js_call(E[37].o->v[0], 0, nullptr); (void)C_3772;
V n_3773 = js_add(idx(idx(get(E[12].o->v[0], W[786], &C[2182]), get(js_call(E[14].o->v[0], 0, nullptr), W[331], &C[2183])), js_call(E[38].o->v[0], 0, nullptr)), E[39].o->v[0]); (void)n_3773;
float y_3774 = (num(js_add(y0_3759, y1_3760)) / (float)(2)); (void)y_3774;
{ int i_3775 = 0; (void)i_3775; for (; (((float)(i_3775) < js_len(C_3772))); i_3775++) { float d_3776 = (((float)(i_3775) - num(n_3773)) * num(E[40].o->v[0])); (void)d_3776;
if (((fabsf(d_3776) > (2.4f * num(E[40].o->v[0]))))) { continue; }
float k_3777 = expf(((-powr(((float)(i_3775) - num(n_3773)), (float)(2))) * 1.2f)); (void)k_3777;
float r_3778 = ((0.066f + (0.04f * k_3777)) * num(E[3].o->v[0])); (void)r_3778;
set(E[2].o->v[0], W[248], js_call(E[16].o->v[0], 1, Vs({ N((2.4f - fabsf(((float)(i_3775) - num(n_3773))))) })), &C[2184]);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ X_3758, N((y_3774 + d_3776)), N((r_3778 + (0.014f * num(E[3].o->v[0])))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[233], E[4].o->v[0], &C[2185]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ X_3758, N((y_3774 + d_3776)), N(r_3778), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[233], ({ auto t_3825 = idx(C_3772, i_3775); tru(t_3825) ? t_3825 : js_mcall(E[33].o->v[0], W[652], M_none, 3, Vs({ get(E[12].o->v[0], W[786], &C[2186]), get(js_call(E[14].o->v[0], 0, nullptr), W[331], &C[2187]), E[35].o->v[0] })); }), &C[2188]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
set(E[2].o->v[0], W[248], val(1), &C[2189]); } } } else { if ((!eq(E[35].o->v[0], S(W[23])))) { V v_3779 = idx(idx(get(E[12].o->v[0], W[786], &C[2190]), get(js_call(E[14].o->v[0], 0, nullptr), W[331], &C[2191])), E[35].o->v[0]); (void)v_3779;
V t_3826 = idx(get(E[33].o->v[0], W[649], &C[2192]), E[35].o->v[0]); V e0_3780 = idx(t_3826, 0); (void)e0_3780; V e1_3781 = idx(t_3826, 1); (void)e1_3781;
float y_3782 = (num(y1_3760) - ((num(y1_3760) - num(y0_3759)) * num(v_3779))); (void)y_3782;
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[258], M_roundRect, 5, Vs({ N((num(X_3758) - (0.13f * num(E[3].o->v[0])))), N((num(y0_3759) - (0.19f * num(E[3].o->v[0])))), N((0.26f * num(E[3].o->v[0]))), N(((num(y1_3760) - num(y0_3759)) + (0.38f * num(E[3].o->v[0])))), N((0.12f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[233], S(W[995]), &C[2193]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
set(E[2].o->v[0], W[231], S(W[229]), &C[2194]);
set(E[2].o->v[0], W[232], val((0.028f * num(E[3].o->v[0]))), &C[2195]);
set(E[2].o->v[0], W[234], S(W[996]), &C[2196]);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[226], M_moveTo, 2, Vs({ X_3758, y0_3759 }));
(void)js_mcall(E[2].o->v[0], W[241], M_lineTo, 2, Vs({ X_3758, y1_3760 }));
(void)js_mcall(E[2].o->v[0], W[236], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[234], E[22].o->v[0], &C[2197]);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[226], M_moveTo, 2, Vs({ X_3758, y1_3760 }));
(void)js_mcall(E[2].o->v[0], W[241], M_lineTo, 2, Vs({ X_3758, N(y_3782) }));
(void)js_mcall(E[2].o->v[0], W[236], M_stroke, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ X_3758, N(y_3782), N((0.066f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[233], E[22].o->v[0], &C[2198]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ e1_3781, X_3758, N((num(y0_3759) - (0.125f * num(E[3].o->v[0])))), N(px1_3761), N((float)(500)), E[22].o->v[0] }));
(void)js_call(E[25].o->v[0], 6, Vs({ e0_3780, X_3758, js_add(y1_3760, (0.125f * num(E[3].o->v[0]))), N(px1_3761), N((float)(500)), E[22].o->v[0] })); } } }
if ((!eq(get(E[41].o->v[0], W[288], &C[2199]), B(false)))) { (void)js_mcall(E[2].o->v[0], W[225], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[227], M_arc, 5, Vs({ E[3].o->v[0], js_add(E[3].o->v[0], (2.62f * num(E[3].o->v[0]))), N((1.82f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[233], E[22].o->v[0], &C[2200]);
(void)js_mcall(E[2].o->v[0], W[167], M_fill, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ ({ auto t_3827 = get(E[41].o->v[0], W[227], &C[2201]); tru(t_3827) ? t_3827 : S(W[997]); }), E[3].o->v[0], js_add(E[3].o->v[0], (0.9f * num(E[3].o->v[0]))), N((0.076f * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0] })); }
(void)js_mcall(E[2].o->v[0], W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w544(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b544(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static bool b503(V *E, V m_3625) {
return (eq(get(m_3625, W[671], &C[2217]), E[0]));
}
static V w503(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b503(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static V b502(V *E, V n_3624) {
return js_mcall(get(E[0].o->v[0], W[770], &C[2216]), W[272], M_filter, 1, Vs({ js_fn(w503, Vs({ n_3624 }), 1) }));
}
static V w502(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b502(E, (n > 0 ? A[0] : UNDEF))); }
/* stop, avatar-round.js:11 */
static V b504(V *E) {
return idx(E[0].o->v[0], E[1].o->v[0]);
}
static V w504(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b504(E)); }
/* part, avatar-round.js:11 */
static V b505(V *E) {
return idx(get(E[0].o->v[0], W[646], &C[2222]), (num(E[1].o->v[0]) - (float)(1)));
}
static V w505(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b505(E)); }
/* isPart, avatar-round.js:11 */
static bool b506(V *E) {
return (((num(E[0].o->v[0]) > (float)(0))) && ((num(E[0].o->v[0]) <= js_len(get(E[1].o->v[0], W[646], &C[2223])))));
}
static V w506(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b506(E)); }
/* tell, avatar-round.js:11 */
static V b507(V *E) {
return ({ auto t_3837 = get(E[0].o->v[0], W[656], &C[2224]); tru(t_3837) ? js_mcall(E[0].o->v[0], W[656], M_none, 1, Vs({ E[1].o->v[0] })) : t_3837; });
}
static V w507(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b507(E)); }
/* moveOf, avatar-round.js:15 */
static V b508(V *E, float i_3626) {
return (((i_3626 >= js_len(E[0]))) ? js_mcall(E[1].o->v[0], W[772], M_none, 1, Vs({ N(((i_3626 - js_len(E[0])) + (float)(1))) })) : idx(E[0], fmodf((i_3626 + js_len(E[0])), js_len(E[0]))));
}
static V w508(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b508(E, (n > 0 ? num(A[0]) : NAN))); }
/* fix, avatar-round.js:15 */
static float b509(V *E, float i_3627) {
return (((i_3627 < (float)(0))) ? (i_3627 + js_len(E[0])) : i_3627);
}
static V w509(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b509(E, (n > 0 ? num(A[0]) : NAN))); }
/* person, avatar-round.js:16 */
static V b510(V *E, float i_3628) {
while (((js_len(E[0].o->v[0]) <= i_3628))) { (void)js_mcall(E[0].o->v[0], W[239], M_push, 1, Vs({ js_mcall(E[1].o->v[0], W[44], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })) })); }
return idx(E[0].o->v[0], i_3628);
return UNDEF;
}
static V w510(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b510(E, (n > 0 ? num(A[0]) : NAN))); }
/* start, avatar-round.js:26 */
static V b515(V *E, V m_3636) {
(void)js_mcall(get(js_global("window"), W[961], &C[2225]), W[959], M_none, 2, Vs({ E[0].o->v[0], m_3636 }));
return UNDEF;
}
static V w515(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b515(E, (n > 0 ? A[0] : UNDEF))); }
/* next_, avatar-round.js:40 */
static float b524(V *E, V i_3647) {
return (num(js_add((((num(js_add(idx(E[0].o->v[0], i_3647), idx(E[0].o->v[0], js_add(i_3647, (float)(1))))) / (float)(2)) * num(js_add(get(E[1].o->v[0], W[54], &C[2226]), get(E[1].o->v[0], W[55], &C[2227])))) / (float)(2)), get(E[1].o->v[0], W[57], &C[2228]))) * num(E[2].o->v[0]));
}
static V w524(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b524(E, (n > 0 ? A[0] : UNDEF))); }
/* toBody, avatar-round.js:43 */
static V b525(V *E, V p_3648) {
return js_arr(Vs({ N(((num(js_add(idx(p_3648, 0), E[0].o->v[0])) - num(get(E[1].o->v[0], W[296], &C[2229]))) / num(get(E[1].o->v[0], W[946], &C[2230])))), N((((num(get(E[1].o->v[0], W[81], &C[2231])) - num(idx(p_3648, 1))) - num(E[0].o->v[0])) / num(get(E[1].o->v[0], W[946], &C[2232])))) }), 2);
}
static V w525(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b525(E, (n > 0 ? A[0] : UNDEF))); }
/* whole, avatar-round.js:44 */
static V b526(V *E) {
return idx(js_objlit(KT[353], Vs({ N((float)(1)), N((float)(1)) }), 2), get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[2233]));
}
static V w526(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b526(E)); }
/* WIDE, avatar-round.js:44 */
static float b527(V *E) {
return (1.55f * num(E[0].o->v[0]));
}
static V w527(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b527(E)); }
/* colors, avatar-round.js:44 */
static V b528(V *E) {
return js_mcall(E[0].o->v[0], W[651], M_none, 2, Vs({ js_call(E[1].o->v[0], 0, nullptr), E[2].o->v[0] }));
}
static V w528(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b528(E)); }
/* isColor, avatar-round.js:44 */
static bool b529(V *E) {
return ((eq(E[0].o->v[0], S(W[30]))) || (eq(E[0].o->v[0], S(W[31]))));
}
static V w529(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b529(E)); }
/* cKey, avatar-round.js:44 */
static V b530(V *E) {
return ((eq(E[0].o->v[0], S(W[31]))) ? S(W[222]) : S(W[328]));
}
static V w530(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b530(E)); }
/* aim, avatar-round.js:61 */
static V b535(V *E, V p_3675) {
float n_3676 = ({ auto t_3838 = ({ V t_3839 = ({ V t_3840 = js_arr(nullptr, 0); js_push_all(t_3840, p_3675); t_3840; }); js_hypot(t_3839.o->n, t_3839.o->v); }); tru(t_3838) ? t_3838 : (float)(1); }); (void)n_3676;
bset(E[0].o, js_arr(Vs({ N((num(idx(p_3675, 0)) / mx(n_3676, (num(E[1].o->v[0]) * 0.5f)))), N((num(idx(p_3675, 1)) / mx(n_3676, (num(E[1].o->v[0]) * 0.5f)))) }), 2));
return UNDEF;
}
static V w535(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b535(E, (n > 0 ? A[0] : UNDEF))); }
/* nth, avatar-round.js:76 */
static V b540(V *E, V t_3693, V i_3694, V n_3695) {
return js_add(js_add(js_add(js_add(js_add(js_add(t_3693, S(W[999])), js_add(i_3694, (float)(1))), S(W[987])), get(E[0].o->v[0], W[13], &C[2237])), S(W[987])), n_3695);
}
static V w540(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b540(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* name, avatar-round.js:76 */
static V b541(V *E) {
return ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[2238]), S(W[40]))) ? (tru(E[1].o->v[0]) ? get(E[2].o->v[0], W[40], &C[2239]) : get(E[2].o->v[0], W[41], &C[2240])) : ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[2241]), S(W[43]))) ? (((num(E[3].o->v[0]) < js_len(E[4]))) ? js_call(E[5], 3, Vs({ get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[478], &C[2242]), E[3].o->v[0], N(js_len(E[4])) })) : get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[478], &C[2243])) : js_call(E[5], 3, Vs({ idx(get(js_call(E[7].o->v[0], 0, nullptr), W[332], &C[2244]), get(idx(get(E[8].o->v[0], W[786], &C[2245]), get(js_call(E[7].o->v[0], 0, nullptr), W[331], &C[2246])), W[327], &C[2247])), get(idx(get(E[8].o->v[0], W[786], &C[2248]), get(js_call(E[7].o->v[0], 0, nullptr), W[331], &C[2249])), W[327], &C[2250]), N(js_len(get(js_call(E[7].o->v[0], 0, nullptr), W[332], &C[2251]))) }))));
}
static V w541(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b541(E)); }
/* a function, avatar-round.js:116 */
static V b555(V *E) {
return get(E[0].o->v[0], W[786], &C[2252]);
return UNDEF;
}
static V w555(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b555(E)); }
/* a function, avatar-round.js:116 */
static V b556(V *E) {
return get(js_call(E[0].o->v[0], 0, nullptr), W[331], &C[2253]);
return UNDEF;
}
static V w556(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b556(E)); }
/* a function, avatar-round.js:116 */
static V b557(V *E) {
return E[0].o->v[0];
return UNDEF;
}
static V w557(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b557(E)); }
/* a function, avatar-round.js:116 */
static V b558(V *E) {
return get(js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })), W[331], &C[2254]);
return UNDEF;
}
static V w558(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b558(E)); }
/* a function, avatar-round.js:117 */
static V b559(V *E, V av_3783) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 1, Vs({ av_3783 }));
if ((!eq(get(js_call(E[2].o->v[0], 0, nullptr), W[331], &C[2255]), S(W[40])))) { bset(E[3].o, js_arr(Vs({ av_3783 }), 1)); }
(void)js_call(E[4].o->v[0], 0, nullptr);
return UNDEF;
}
static V w559(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b559(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:117 */
static bool b561(V *E, V s_3786) {
return (eq(get(s_3786, W[331], &C[2256]), E[0]));
}
static V w561(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b561(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:117 */
static V b560(V *E, V id_3784, V a_3785) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, NUL_());
bset(E[2].o, js_mcall(E[3].o->v[0], W[973], M_findIndex, 1, Vs({ js_fn(w561, Vs({ id_3784 }), 1) })));
(void)js_call(E[4].o->v[0], 2, Vs({ E[2].o->v[0], a_3785 }));
return UNDEF;
}
static V w560(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b560(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:118 */
static bool b563(V *E, V m_3788) {
return (eq(get(m_3788, W[331], &C[2258]), E[0]));
}
static V w563(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b563(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:118 */
static V b562(V *E, V id_3787) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if ((!eq(get(js_call(E[1].o->v[0], 0, nullptr), W[331], &C[2257]), S(W[43])))) { bset(E[2].o, val(({ auto t_3842 = (js_len(E[4].o->v[0]) - (float)(1)); bset(E[3].o, val(t_3842)); t_3842; })));
bset(E[5].o, NUL_());
bset(E[6].o, S(W[23])); }
(void)js_call(E[7].o->v[0], 1, Vs({ ((eq(S(js_typeof(id_3787)), S(W[668]))) ? N((num(js_add(js_len(E[8]), id_3787)) - (float)(1))) : js_mcall(E[8], W[973], M_findIndex, 1, Vs({ js_fn(w563, Vs({ id_3787 }), 1) }))) }));
return UNDEF;
}
static V w562(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b562(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:118 */
static V b564(V *E, V v_3789) {
set(E[0].o->v[0], W[132], v_3789, &C[2259]);
return UNDEF;
}
static V w564(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b564(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:118 */
static V b565(V *E) {
return js_arr(Vs({ get(js_call(E[0].o->v[0], 0, nullptr), W[478], &C[2260]), js_call(E[1].o->v[0], 0, nullptr) }), 2);
return UNDEF;
}
static V w565(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b565(E)); }
/* a function, avatar-round.js:5 */
static V b501(V p_3790) {
Obj *opt_3541 = box(p_3790); Obj *P_3542 = box(UNDEF); Obj *Y_3543 = box(UNDEF); Obj *V_3544 = box(UNDEF); Obj *M_3545 = box(UNDEF); Obj *cl_3546 = box(UNDEF); Obj *mix_3547 = box(UNDEF); Obj *soft_3548 = box(UNDEF); Obj *LIGHT_3549 = box(UNDEF); Obj *DARK_3550 = box(UNDEF); Obj *FACE_3551 = box(UNDEF); Obj *T_3552 = box(UNDEF); Obj *L_3553 = box(UNDEF); Obj *STOPS_3554 = box(UNDEF); Obj *g_3557 = box(UNDEF); Obj *B_3558 = box(UNDEF); Obj *R_3559 = box(UNDEF); Obj *at_3560 = box(UNDEF); Obj *attr_3561 = box(UNDEF); Obj *cam_3562 = box(UNDEF); Obj *down_3563 = box(UNDEF); Obj *slide_3564 = box(UNDEF); Obj *goal_3565 = box(UNDEF); Obj *tw_3566 = box(UNDEF); Obj *shown_3567 = box(UNDEF); Obj *moveNo_3568 = box(UNDEF); Obj *people_3569 = box(UNDEF); Obj *who_3570 = box(UNDEF); Obj *strip_3572 = box(UNDEF); Obj *words_3573 = box(UNDEF); Obj *row_3574 = box(UNDEF); Obj *wide_3575 = box(UNDEF); Obj *run_3576 = box(UNDEF); Obj *look_3577 = box(UNDEF); Obj *clock_3578 = box(UNDEF); Obj *meet_3579 = box(UNDEF); Obj *turn_3580 = box(UNDEF); Obj *life_3581 = box(UNDEF); Obj *idle_3582 = box(UNDEF); Obj *stop_3583 = box(UNDEF); Obj *part_3584 = box(UNDEF); Obj *isPart_3585 = box(UNDEF); Obj *tell_3586 = box(UNDEF); Obj *moveOf_3587 = box(UNDEF); Obj *fix_3588 = box(UNDEF); Obj *person_3589 = box(UNDEF); Obj *beside_3590 = box(UNDEF); Obj *wear_3591 = box(UNDEF); Obj *take_3592 = box(UNDEF); Obj *play_3593 = box(UNDEF); Obj *start_3594 = box(UNDEF); Obj *go_3595 = box(UNDEF); Obj *anyone_3596 = box(UNDEF); Obj *last__3597 = box(UNDEF); Obj *to_3598 = box(UNDEF); Obj *roll_3599 = box(UNDEF); Obj *widths_3600 = box(UNDEF); Obj *next__3601 = box(UNDEF); Obj *toBody_3602 = box(UNDEF); Obj *whole_3603 = box(UNDEF); Obj *WIDE_3604 = box(UNDEF); Obj *LONG_3605 = box(UNDEF); Obj *STEP_3606 = box(UNDEF); Obj *colors_3607 = box(UNDEF); Obj *isColor_3608 = box(UNDEF); Obj *cKey_3609 = box(UNDEF); Obj *settle_3610 = box(UNDEF); Obj *aim_3614 = box(UNDEF); Obj *tap_3615 = box(UNDEF); Obj *text_3617 = box(UNDEF); Obj *name_3619 = box(UNDEF); Obj *where_3620 = box(UNDEF); Obj *step_3621 = box(UNDEF); Obj *api_3623 = box(UNDEF); bset(beside_3590, js_fn(w511, Vs({ O(stop_3583), O(who_3570), O(people_3569), O(B_3558), O(person_3589), O(part_3584), O(P_3542) }), 7)); bset(wear_3591, js_fn(w512, Vs({ O(B_3558) }), 1)); bset(take_3592, js_fn(w513, Vs({ O(stop_3583), O(play_3593), O(moveNo_3568), O(beside_3590), O(who_3570), O(wear_3591), O(shown_3567), O(tell_3586) }), 8)); bset(play_3593, js_fn(w514, Vs({ O(moveNo_3568), O(fix_3588), O(moveOf_3587), O(start_3594), O(shown_3567), O(tell_3586) }), 6)); bset(go_3595, js_fn(w516, Vs({ O(stop_3583), O(at_3560), O(cl_3546), O(STOPS_3554), O(attr_3561), O(shown_3567), O(slide_3564), O(goal_3565), O(tw_3566), O(start_3594), O(moveOf_3587), O(moveNo_3568), O(B_3558), O(idle_3582), O(people_3569), O(who_3570), O(tell_3586) }), 17)); bset(anyone_3596, js_fn(w517, Vs({ O(settle_3610), O(P_3542), O(at_3560), O(attr_3561), O(run_3576), O(slide_3564), O(tw_3566), O(shown_3567), O(people_3569), O(who_3570), O(wear_3591), O(meet_3579), O(L_3553), O(turn_3580), O(B_3558), O(M_3545), O(idle_3582), O(tell_3586) }), 18)); bset(to_3598, js_fn(w520, Vs({ O(run_3576), O(cl_3546), O(last__3597) }), 3)); bset(roll_3599, js_fn(w521, Vs({ O(row_3574), O(cl_3546), O(last__3597), O(at_3560), O(go_3595) }), 5)); bset(widths_3600, js_fn(w522, Vs({ O(L_3553), O(R_3559), O(g_3557), O(FACE_3551), O(wide_3575), O(STOPS_3554) }), 6)); bset(settle_3610, js_fn(w531, Vs({ O(goal_3565), O(slide_3564), O(tw_3566), O(take_3592) }), 4)); V press_3611 = js_fn(w532, Vs({ O(settle_3610), O(meet_3579), O(run_3576), O(down_3563), O(clock_3578), O(row_3574), O(isPart_3585), O(attr_3561), O(isColor_3608), O(B_3558), O(part_3584), O(cKey_3609), O(aim_3614) }), 13); (void)press_3611; V drag_3612 = js_fn(w533, Vs({ O(aim_3614), O(down_3563), O(clock_3578), O(B_3558), O(toBody_3602), O(wide_3575), O(next__3601), O(cl_3546), O(last__3597), O(roll_3599), O(attr_3561), O(beside_3590), O(slide_3564), O(stop_3583), O(whole_3603), O(tw_3566), O(Y_3543), O(isColor_3608), O(colors_3607), O(STEP_3606), O(strip_3572), O(part_3584), O(cKey_3609), O(wear_3591), O(P_3542), O(tell_3586), O(LONG_3605) }), 27); (void)drag_3612; V end_3613 = js_fn(w534, Vs({ O(down_3563), O(stop_3583), O(shown_3567), O(B_3558), O(cl_3546), O(cam_3562), O(tap_3615), O(row_3574), O(next__3601), O(at_3560), O(last__3597), O(to_3598), O(attr_3561), O(strip_3572), O(slide_3564), O(R_3559), O(beside_3590), O(goal_3565), O(WIDE_3604) }), 19); (void)end_3613; bset(tap_3615, js_fn(w536, Vs({ O(L_3553), O(R_3559), O(anyone_3596), O(words_3573), O(attr_3561), O(shown_3567), O(tell_3586), O(wide_3575), O(at_3560), O(last__3597), O(next__3601), O(to_3598), O(isPart_3585), O(isColor_3608), O(wear_3591), O(P_3542), O(B_3558), O(part_3584), O(cl_3546), O(LONG_3605), O(cKey_3609), O(STEP_3606), O(colors_3607), O(stop_3583), O(start_3594), O(moveOf_3587), O(moveNo_3568), O(M_3545), O(idle_3582) }), 29)); V key_3616 = js_fn(w538, Vs({ O(settle_3610), O(to_3598), O(run_3576), O(at_3560), O(attr_3561), O(beside_3590), O(stop_3583), O(take_3592), O(tw_3566), O(Y_3543), O(B_3558), O(slide_3564), O(goal_3565), O(WIDE_3604), O(isColor_3608), O(wear_3591), O(P_3542), O(part_3584), O(cl_3546), O(cKey_3609), O(colors_3607), O(tell_3586) }), 22); (void)key_3616; bset(text_3617, js_fn(w539, Vs({ O(g_3557), O(FACE_3551) }), 2)); bset(where_3620, js_fn(w542, Vs({ O(down_3563), O(B_3558), O(meet_3579), O(stop_3583), O(isPart_3585), O(R_3559), O(V_3544), O(attr_3561) }), 8)); bset(step_3621, js_fn(w543, Vs({ O(B_3558), O(stop_3583), O(clock_3578), O(shown_3567), O(meet_3579), O(turn_3580), O(down_3563), O(L_3553), O(R_3559), O(toBody_3602), O(run_3576), O(row_3574), O(roll_3599), O(goal_3565), O(slide_3564), O(settle_3610), O(attr_3561), O(tw_3566), O(life_3581), O(look_3577), O(cam_3562), O(where_3620), O(people_3569), O(mix_3547) }), 24)); V paint_3622 = js_fn(w544, Vs({ O(cam_3562), O(step_3621), O(g_3557), O(R_3559), O(LIGHT_3549), O(wide_3575), O(widths_3600), O(stop_3583), O(slide_3564), O(whole_3603), O(tw_3566), O(V_3544), O(B_3558), O(WIDE_3604), O(part_3584), O(meet_3579), O(cl_3546), O(L_3553), O(down_3563), O(shown_3567), O(row_3574), O(at_3560), O(DARK_3550), O(last__3597), O(mix_3547), O(text_3617), O(STOPS_3554), O(name_3619), O(soft_3548), O(turn_3580), O(T_3552), O(words_3573), O(isPart_3585), O(P_3542), O(FACE_3551), O(attr_3561), O(isColor_3608), O(colors_3607), O(cKey_3609), O(strip_3572), O(STEP_3606), O(opt_3541) }), 42); (void)paint_3622; 
bset(opt_3541, ({ auto t_3828 = opt_3541->v[0]; tru(t_3828) ? t_3828 : js_objlit(nullptr, nullptr, 0); }));
bset(P_3542, get(js_global("window"), W[660], &C[2202]));
bset(Y_3543, get(js_global("window"), W[850], &C[2203]));
bset(V_3544, get(js_global("window"), W[644], &C[2204]));
bset(M_3545, get(js_global("window"), W[774], &C[2205]));
V t_3829 = Y_3543->v[0]; bset(cl_3546, get(t_3829, W[847], &C[2206])); bset(mix_3547, get(t_3829, W[846], &C[2207])); bset(soft_3548, get(t_3829, W[848], &C[2208]));
bset(LIGHT_3549, get(V_3544->v[0], W[956], &C[2209]));
bset(DARK_3550, get(V_3544->v[0], W[955], &C[2210]));
bset(FACE_3551, S(W[998]));
bset(T_3552, ({ V t_3833 = js_objlit(nullptr, nullptr, 0); js_put(t_3833, W[40], S(W[8])); js_put(t_3833, W[41], S(W[9])); js_put(t_3833, W[42], S(W[10])); js_put(t_3833, W[43], S(W[11])); js_put(t_3833, W[44], S(W[12])); js_put(t_3833, W[13], S(W[13])); js_assign(t_3833, get(opt_3541->v[0], W[49], &C[2211])); t_3833; }));
bset(L_3553, ({ V t_3834 = js_objlit(nullptr, nullptr, 0); js_put(t_3834, W[53], N((-0.86f))); js_put(t_3834, W[54], N(0.122f)); js_put(t_3834, W[55], N(0.072f)); js_put(t_3834, W[56], N(0.52f)); js_put(t_3834, W[57], N(0.115f)); js_put(t_3834, W[58], N((-0.725f))); js_put(t_3834, W[59], N(0.076f)); js_put(t_3834, W[60], N(1.82f)); js_put(t_3834, W[61], N((-2.455f))); js_put(t_3834, W[62], js_arr(Vs({ N((float)(8)), N(0.11f), N(0.45f), N(0.26f) }), 4)); js_put(t_3834, W[63], N(0.595f)); js_put(t_3834, W[64], N(0.146f)); js_put(t_3834, W[65], N(0.074f)); js_put(t_3834, W[66], N((-0.76f))); js_put(t_3834, W[67], js_arr(Vs({ N((-0.27f)), N(0.33f) }), 2)); js_put(t_3834, W[68], N(0.2f)); js_put(t_3834, W[69], N((float)(360))); js_put(t_3834, W[70], N(0.5f)); js_put(t_3834, W[44], js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2)); js_put(t_3834, W[71], N(0.07f)); js_put(t_3834, W[72], N(0.068f)); js_put(t_3834, W[73], N(0.2f)); js_put(t_3834, W[74], N(1.8f)); js_put(t_3834, W[75], N((float)(4))); js_assign(t_3834, get(opt_3541->v[0], W[105], &C[2212])); t_3834; }));
bset(STOPS_3554, ({ V t_3835 = js_arr(nullptr, 0); js_push(t_3835, js_objlit(KT[352], Vs({ S(W[40]), get(T_3552->v[0], W[42], &C[2213]), js_arr(Vs({ S(W[476]) }), 1), js_arr(Vs({ S(W[23]) }), 1) }), 4)); js_push_all(t_3835, get(P_3542->v[0], W[646], &C[2214])); js_push(t_3835, js_objlit(KT[352], Vs({ S(W[43]), get(T_3552->v[0], W[43], &C[2215]), js_arr(Vs({ S(W[476]) }), 1), js_arr(Vs({ S(W[23]) }), 1) }), 4)); t_3835; }));
V ORDER_3555 = js_arr(Vs({ S(W[670]), S(W[697]), S(W[716]), S(W[711]), S(W[678]) }), 5); (void)ORDER_3555;
V MOVES_3556 = js_mcall(ORDER_3555, W[413], M_flatMap, 1, Vs({ js_fn(w502, Vs({ O(M_3545) }), 1) })); (void)MOVES_3556;
bset(g_3557, NUL_());
bset(B_3558, js_mcall(Y_3543->v[0], W[837], M_none, 1, Vs({ ({ auto t_3836 = get(opt_3541->v[0], W[50], &C[2218]); tru(t_3836) ? t_3836 : js_mcall(P_3542->v[0], W[653], M_none, 0, nullptr); }) })));
bset(R_3559, val(180));
bset(at_3560, ((eq(get(opt_3541->v[0], W[92], &C[2219]), UNDEF)) ? N((float)(1)) : get(opt_3541->v[0], W[92], &C[2220])));
bset(attr_3561, S(W[23]));
bset(cam_3562, NUL_());
bset(down_3563, NUL_());
bset(slide_3564, val(0));
bset(goal_3565, NUL_());
bset(tw_3566, NUL_());
bset(shown_3567, val(0));
bset(moveNo_3568, val(0));
bset(people_3569, js_arr(Vs({ NUL_() }), 1));
bset(who_3570, val(0));
int last_3571 = 0; (void)last_3571;
bset(strip_3572, val(0));
bset(words_3573, js_arr(nullptr, 0));
bset(row_3574, val(0));
bset(wide_3575, NUL_());
bset(run_3576, NUL_());
bset(look_3577, js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2));
bset(clock_3578, val(0));
bset(meet_3579, val(0));
bset(turn_3580, val(0));
bset(life_3581, js_mcall(get(js_global("window"), W[961], &C[2221]), W[960], M_none, 0, nullptr));
bset(idle_3582, js_mcall(M_3545->v[0], W[771], M_none, 1, Vs({ S(W[676]) })));
bset(stop_3583, js_fn(w504, Vs({ O(STOPS_3554), O(at_3560) }), 2));
bset(part_3584, js_fn(w505, Vs({ O(P_3542), O(at_3560) }), 2));
bset(isPart_3585, js_fn(w506, Vs({ O(at_3560), O(P_3542) }), 2));
bset(tell_3586, js_fn(w507, Vs({ O(opt_3541), O(api_3623) }), 2));
(void)js_mcall(B_3558->v[0], W[800], M_none, 1, Vs({ idle_3582->v[0] }));
(void)js_mcall(B_3558->v[0], W[163], M_none, 1, Vs({ N(0.05f) }));
bset(row_3574, at_3560->v[0]);
bset(moveOf_3587, js_fn(w508, Vs({ MOVES_3556, O(M_3545) }), 2));
bset(fix_3588, js_fn(w509, Vs({ MOVES_3556 }), 1));
bset(person_3589, js_fn(w510, Vs({ O(people_3569), O(P_3542) }), 2));




bset(start_3594, js_fn(w515, Vs({ O(B_3558) }), 1));


bset(last__3597, val((js_len(STOPS_3554->v[0]) - (float)(1))));



bset(next__3601, js_fn(w524, Vs({ O(wide_3575), O(L_3553), O(R_3559) }), 3));
bset(toBody_3602, js_fn(w525, Vs({ O(R_3559), O(cam_3562) }), 2));
bset(whole_3603, js_fn(w526, Vs({ O(stop_3583) }), 1));
bset(WIDE_3604, js_fn(w527, Vs({ O(R_3559) }), 1));
bset(LONG_3605, val(((num(idx(get(L_3553->v[0], W[67], &C[2234]), 1)) - num(idx(get(L_3553->v[0], W[67], &C[2235]), 0))) * num(R_3559->v[0]))));
bset(STEP_3606, val((num(get(L_3553->v[0], W[68], &C[2236])) * num(R_3559->v[0]))));
bset(colors_3607, js_fn(w528, Vs({ O(P_3542), O(part_3584), O(attr_3561) }), 3));
bset(isColor_3608, js_fn(w529, Vs({ O(attr_3561) }), 1));
bset(cKey_3609, js_fn(w530, Vs({ O(attr_3561) }), 1));




bset(aim_3614, js_fn(w535, Vs({ O(look_3577), O(R_3559) }), 2));



V nth_3618 = js_fn(w540, Vs({ O(T_3552) }), 1); (void)nth_3618;
bset(name_3619, js_fn(w541, Vs({ O(stop_3583), O(who_3570), O(T_3552), O(moveNo_3568), MOVES_3556, nth_3618, O(moveOf_3587), O(part_3584), O(B_3558) }), 9));



bset(api_3623, ({ V t_3841 = js_objlit(nullptr, nullptr, 0); { V g_ = js_fn(w555, Vs({ O(B_3558) }), 1); g_.t = T_GET; js_put(t_3841, W[50], g_); } { V g_ = js_fn(w556, Vs({ O(stop_3583) }), 1); g_.t = T_GET; js_put(t_3841, W[970], g_); } { V g_ = js_fn(w557, Vs({ O(attr_3561) }), 1); g_.t = T_GET; js_put(t_3841, W[1000], g_); } { V g_ = js_fn(w558, Vs({ O(moveOf_3587), O(moveNo_3568) }), 2); g_.t = T_GET; js_put(t_3841, W[43], g_); } js_put(t_3841, W[1001], MOVES_3556); js_put(t_3841, W[329], B_3558->v[0]); js_put(t_3841, W[799], js_fn(w559, Vs({ O(settle_3610), O(wear_3591), O(stop_3583), O(people_3569), O(tell_3586) }), 5)); js_put(t_3841, W[968], js_fn(w560, Vs({ O(settle_3610), O(run_3576), O(row_3574), O(STOPS_3554), O(go_3595) }), 5)); js_put(t_3841, W[1002], anyone_3596->v[0]); js_put(t_3841, W[800], js_fn(w562, Vs({ O(settle_3610), O(stop_3583), O(at_3560), O(row_3574), O(STOPS_3554), O(run_3576), O(attr_3561), O(play_3593), MOVES_3556 }), 9)); js_put(t_3841, W[132], js_fn(w564, Vs({ O(B_3558) }), 1)); js_put(t_3841, W[1003], press_3611); js_put(t_3841, W[806], drag_3612); js_put(t_3841, W[971], end_3613); js_put(t_3841, W[1004], aim_3614->v[0]); js_put(t_3841, W[1005], key_3616); js_put(t_3841, W[163], step_3621->v[0]); js_put(t_3841, W[325], paint_3622); { V g_ = js_fn(w565, Vs({ O(stop_3583), O(name_3619) }), 2); g_.t = T_GET; js_put(t_3841, W[47], g_); } t_3841; }));
return api_3623->v[0];
return UNDEF;
}
static V w501(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b501((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-round.js */
static void s566(void) {
set(js_global("window"), W[1006], js_fn(w501, nullptr, 0), &C[2261]);

}
/* kept, circle-avatar.js:6 */
static V b569(V *E) {
{ return js_mcall(get(js_global("window"), W[660], &C[2274]), W[659], M_none, 1, Vs({ js_mcall(js_global("localStorage"), W[1008], M_getItem, 1, Vs({ E[0] })) })); }
return UNDEF;
}
static V w569(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b569(E)); }
/* keep, circle-avatar.js:6 */
static V b570(V *E) {
{ (void)js_mcall(js_global("localStorage"), W[1009], M_setItem, 2, Vs({ E[0], js_mcall(get(js_global("window"), W[660], &C[2275]), W[658], M_none, 1, Vs({ get(E[1].o->v[0], W[50], &C[2276]) })) })); }
return UNDEF;
}
static V w570(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b570(E)); }
/* open, circle-avatar.js:7 */
static V b571(V *E) {
return ({ auto t_3893 = E[0].o->v[0]; tru(t_3893) ? t_3893 : ({ auto t_3894 = js_mcall(js_global("window"), W[1006], M_none, 1, Vs({ js_objlit(KT[354], Vs({ ({ auto t_3895 = js_call(E[1], 0, nullptr); tru(t_3895) ? t_3895 : js_mcall(get(js_global("window"), W[660], &C[2277]), W[653], M_none, 0, nullptr); }), N((float)(3)), B(false), E[2], E[3] }), 5) })); bset(E[0].o, t_3894); t_3894; }); });
}
static V w571(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b571(E)); }
/* at, circle-avatar.js:7 */
static V b572(V *E, float x_3855, float y_3856) {
V t_3896 = js_mcall(E[0], W[1010], M_none, 0, nullptr); V cx_3857 = get(t_3896, W[1011], &C[2278]); (void)cx_3857; V cy_3858 = get(t_3896, W[1012], &C[2279]); (void)cy_3858; V R_3859 = get(t_3896, W[663], &C[2280]); (void)R_3859;
return js_arr(Vs({ N((((x_3855 - num(cx_3857)) / num(R_3859)) * (float)(180))), N((((y_3856 - num(cy_3858)) / num(R_3859)) * (float)(180))) }), 2);
return UNDEF;
}
static V w572(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b572(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-avatar.js:9 */
static V b574(V *E, V x_3860, float cx_3861, float cy_3862, float R_3863) {
(void)js_mcall(x_3860, W[228], M_save, 0, nullptr);
(void)js_mcall(x_3860, W[301], M_translate, 2, Vs({ N((cx_3861 - R_3863)), N((cy_3862 - R_3863)) }));
(void)js_mcall(x_3860, W[303], M_scale, 2, Vs({ N((R_3863 / (float)(180))), N((R_3863 / (float)(180))) }));
(void)js_mcall(js_call(E[0], 0, nullptr), W[325], M_none, 1, Vs({ x_3860 }));
(void)js_mcall(x_3860, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w574(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b574(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:10 */
static V b576(V *E, V p_3866, V q_3867) {
return js_mcall(E[0].o->v[0], W[806], M_none, 1, Vs({ js_call(E[1], 2, Vs({ p_3866, q_3867 })) }));
}
static V w576(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b576(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:10 */
static V b577(V *E) {
(void)js_mcall(E[0].o->v[0], W[971], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr);
return UNDEF;
}
static V w577(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b577(E)); }
/* a function, circle-avatar.js:10 */
static V b575(V *E, V x_3864, V y_3865) {
(void)({ V t_3900 = js_call(E[0], 0, nullptr); js_mcall(t_3900, W[1003], M_none, 1, Vs({ js_call(E[1], 2, Vs({ x_3864, y_3865 })) })); });
return js_objlit(KT[355], Vs({ js_fn(w576, Vs({ O(E[2].o), E[1] }), 2), js_fn(w577, Vs({ O(E[2].o), E[3] }), 2) }), 2);
return UNDEF;
}
static V w575(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b575(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static bool b578(V *E, V dt_3868) {
(void)js_mcall(js_call(E[0], 0, nullptr), W[163], M_none, 1, Vs({ dt_3868 }));
return (true);
return 0;
}
static V w578(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b578(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static V b579(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[971], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr); }
return UNDEF;
}
static V w579(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b579(E)); }
/* page, circle-avatar.js:8 */
static V b573(V *E) {
return js_objlit(KT[356], Vs({ B(true), S(W[412]), B(true), js_arr(nullptr, 0), js_fn(w574, Vs({ E[0] }), 1), js_fn(w575, Vs({ E[0], E[1], O(E[2].o), E[3] }), 4), js_fn(w578, Vs({ E[0] }), 1), js_fn(w579, Vs({ O(E[2].o), E[3] }), 2) }), 8);
}
static V w573(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b573(E)); }
/* a function, circle-avatar.js:15 */
static V b581(V *E) {
return js_mcall(E[0], W[1018], M_none, 0, nullptr);
}
static V w581(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b581(E)); }
/* a function, circle-avatar.js:15 */
static bool b582(V *E) {
return ((num(js_mcall(E[0], W[1019], M_none, 0, nullptr)) > (float)(0)));
}
static V w582(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b582(E)); }
/* a function, circle-avatar.js:15 */
static V b583(V *E, V dt_3870) {
return js_mcall(E[0], W[1020], M_none, 1, Vs({ dt_3870 }));
}
static V w583(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b583(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:15 */
static V b584(V *E) {
return js_mcall(E[0], W[1021], M_none, 0, nullptr);
}
static V w584(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b584(E)); }
/* a function, circle-avatar.js:15 */
static V b585(V *E) {
return js_mcall(E[0], W[1022], M_none, 0, nullptr);
}
static V w585(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b585(E)); }
/* a function, circle-avatar.js:15 */
static V b586(V *E) {
return js_mcall(E[0], W[1023], M_none, 0, nullptr);
}
static V w586(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b586(E)); }
/* a function, circle-avatar.js:15 */
static V b587(V *E) {
return js_mcall(E[0], W[1024], M_none, 0, nullptr);
}
static V w587(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b587(E)); }
/* a function, circle-avatar.js:15 */
static V b588(V *E, V g_3871, V him_3872) {
(void)js_mcall(g_3871, W[228], M_save, 0, nullptr);
(void)js_mcall(g_3871, W[301], M_translate, 2, Vs({ js_mcall(E[0], W[1025], M_none, 0, nullptr), js_mcall(E[0], W[1026], M_none, 0, nullptr) }));
(void)js_mcall(g_3871, W[302], M_rotate, 1, Vs({ js_mcall(E[0], W[1027], M_none, 0, nullptr) }));
(void)js_mcall(g_3871, W[303], M_scale, 2, Vs({ js_mcall(E[0], W[1028], M_none, 0, nullptr), js_mcall(E[0], W[1028], M_none, 0, nullptr) }));
(void)js_mcall(g_3871, W[301], M_translate, 2, Vs({ N((float)(0)), N((-num(js_mcall(E[0], W[1029], M_none, 0, nullptr)))) }));
(void)js_call(him_3872, 1, Vs({ g_3871 }));
(void)js_mcall(g_3871, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w588(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b588(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b589(V *E, V him_3873) {
V q_3874 = js_mcall(get(js_global("window"), W[1017], &C[2282]), W[1030], M_none, 2, Vs({ him_3873, get(E[0], W[1031], &C[2283]) })); (void)q_3874;
bset(E[1].o, (tru(q_3874) ? js_mcall(js_global("window"), W[1017], M_none, 2, Vs({ get(q_3874, W[151], &C[2284]), get(q_3874, W[845], &C[2285]) })) : NUL_()));
return UNDEF;
}
static V w589(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b589(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static bool b590(V *E) {
return !!tru(E[0].o->v[0]);
}
static V w590(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b590(E)); }
/* a function, circle-avatar.js:16 */
static V b591(V *E, V dt_3875) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[163], M_none, 1, Vs({ dt_3875 }));
if (tru(get(E[0].o->v[0], W[1032], &C[2286]))) { bset(E[0].o, NUL_()); } }
return UNDEF;
}
static V w591(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b591(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b592(V *E) {
bset(E[0].o, NUL_());
return UNDEF;
}
static V w592(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b592(E)); }
/* a function, circle-avatar.js:16 */
static V b593(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1033], &C[2287]), 0) : N((float)(0)));
}
static V w593(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b593(E)); }
/* a function, circle-avatar.js:16 */
static V b594(V *E) {
return (tru(E[0].o->v[0]) ? idx(get(E[0].o->v[0], W[1033], &C[2288]), 1) : N((float)(0)));
}
static V w594(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b594(E)); }
/* a function, circle-avatar.js:16 */
static V b595(V *E) {
return (tru(E[0].o->v[0]) ? get(E[0].o->v[0], W[1034], &C[2289]) : N((float)(9)));
}
static V w595(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b595(E)); }
/* a function, circle-avatar.js:16 */
static V b596(V *E, V g_3876, V him_3877) {
V m_3878 = js_mcall(g_3876, W[1035], M_none, 0, nullptr); (void)m_3878;
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[325], M_none, 4, Vs({ g_3876, N(hyp(num(get(m_3878, W[852], &C[2290])), num(get(m_3878, W[661], &C[2291])))), him_3877, get(E[1], W[1031], &C[2292]) })); } else { (void)js_call(him_3877, 1, Vs({ g_3876 })); }
return UNDEF;
}
static V w596(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b596(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* across, circle-avatar.js:14 */
static V b580(V *E) {
if (!tru(get(js_global("window"), W[1017], &C[2281]))) { return js_objlit(KT[357], Vs({ js_fn(w581, Vs({ E[0] }), 1), js_fn(w582, Vs({ E[0] }), 1), js_fn(w583, Vs({ E[0] }), 1), js_fn(w584, Vs({ E[0] }), 1), js_fn(w585, Vs({ E[0] }), 1), js_fn(w586, Vs({ E[0] }), 1), js_fn(w587, Vs({ E[0] }), 1), js_fn(w588, Vs({ E[0] }), 1) }), 8); }
Obj *b_3869 = box(NUL_());
return js_objlit(KT[357], Vs({ js_fn(w589, Vs({ E[0], O(b_3869) }), 2), js_fn(w590, Vs({ O(b_3869) }), 1), js_fn(w591, Vs({ O(b_3869) }), 1), js_fn(w592, Vs({ O(b_3869) }), 1), js_fn(w593, Vs({ O(b_3869) }), 1), js_fn(w594, Vs({ O(b_3869) }), 1), js_fn(w595, Vs({ O(b_3869) }), 1), js_fn(w596, Vs({ O(b_3869), E[0] }), 2) }), 8);
return UNDEF;
}
static V w580(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b580(E)); }
/* a function, circle-avatar.js:19 */
static V b598(V *E, V q_3884) {
return js_mcall(E[0], W[271], M_none, 1, Vs({ q_3884 }));
}
static V w598(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b598(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:19 */
static bool b599() {
return (false);
}
static V w599(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b599()); }
/* a function, circle-avatar.js:20 */
static V b601(V *E) {
return js_mcall(E[0], W[214], M_none, 0, nullptr);
}
static V w601(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b601(E)); }
/* a function, circle-avatar.js:20 */
static V b602(V *E) {
return js_mcall(E[0], W[307], M_none, 0, nullptr);
}
static V w602(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b602(E)); }
/* a function, circle-avatar.js:20 */
static V b603(V *E) {
return js_mcall(E[0], W[322], M_none, 0, nullptr);
}
static V w603(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b603(E)); }
/* a function, circle-avatar.js:20 */
static V b604(V *E) {
return js_mcall(E[0], W[323], M_none, 0, nullptr);
}
static V w604(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b604(E)); }
/* a function, circle-avatar.js:20 */
static V b605(V *E) {
return js_mcall(E[0], W[324], M_none, 0, nullptr);
}
static V w605(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b605(E)); }
/* make, circle-avatar.js:20 */
static V b600(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[971], M_none, 0, nullptr); }
bset(E[1].o, js_mcall(E[2], W[40], M_none, 0, nullptr));
bset(E[3].o, js_mcall(E[2], W[964], M_none, 0, nullptr));
V own_3885 = ({ auto t_3901 = js_call(E[4], 0, nullptr); tru(t_3901) ? t_3901 : js_mcall(get(js_global("window"), W[660], &C[2293]), W[653], M_none, 0, nullptr); }); (void)own_3885;
(void)js_mcall(E[2], W[291], M_none, 1, Vs({ js_mcall(js_global("window"), W[962], M_none, 1, Vs({ own_3885 })) }));
bset(E[0].o, js_mcall(js_global("window"), W[972], M_none, 1, Vs({ js_objlit(KT[359], Vs({ own_3885, E[1].o->v[0], js_mcall(E[2], W[181], M_none, 0, nullptr), E[3].o->v[0], js_fn(w601, Vs({ E[2] }), 1), js_fn(w602, Vs({ E[2] }), 1), js_mcall(E[2], W[180], M_none, 0, nullptr), js_fn(w603, Vs({ E[2] }), 1), js_fn(w604, Vs({ E[2] }), 1), js_fn(w605, Vs({ E[2] }), 1), E[5], get(E[2], W[969], &C[2294]), js_call(E[6], 0, nullptr) }), 13) })));
return UNDEF;
}
static V w600(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b600(E)); }
/* a function, circle-avatar.js:22 */
static bool b606(V *E, V dt_3886) {
if (((!eq(E[0].o->v[0], js_mcall(E[1], W[40], M_none, 0, nullptr))) || (!eq(E[2].o->v[0], js_mcall(E[1], W[964], M_none, 0, nullptr))))) { (void)js_call(E[3], 0, nullptr); }
(void)js_mcall(E[4].o->v[0], W[854], M_none, 1, Vs({ js_mcall(E[1], W[181], M_none, 0, nullptr) }));
(void)js_mcall(E[4].o->v[0], W[163], M_none, 1, Vs({ dt_3886 }));
return (true);
return 0;
}
static V w606(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b606(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:22 */
static V b607(V *E, V x_3887, float cx_3888, float cy_3889, float R_3890) {
(void)js_mcall(x_3887, W[228], M_save, 0, nullptr);
(void)js_mcall(x_3887, W[301], M_translate, 2, Vs({ N((cx_3888 - R_3890)), N((cy_3889 - R_3890)) }));
(void)js_mcall(x_3887, W[303], M_scale, 2, Vs({ N((R_3890 / (float)(180))), N((R_3890 / (float)(180))) }));
(void)js_mcall(E[0].o->v[0], W[325], M_none, 4, Vs({ x_3887, js_mcall(E[1], W[1036], M_none, 0, nullptr), js_mcall(E[1], W[1037], M_none, 0, nullptr), js_mcall(E[1], W[1038], M_none, 0, nullptr) }));
(void)js_mcall(x_3887, W[237], M_restore, 0, nullptr);
return UNDEF;
}
static V w607(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b607(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:22 */
static V b608() {

return UNDEF;
}
static V w608(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b608()); }
/* a function, circle-avatar.js:22 */
static V b609(V *E) {
return js_mcall(E[0].o->v[0], W[912], M_none, 0, nullptr);
}
static V w609(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b609(E)); }
/* stage, circle-avatar.js:18 */
static V b597(V *E) {
V FACE_3879 = js_mcall(js_global("window"), W[295], M_none, 1, Vs({ js_objlit(KT[358], Vs({ js_fn(w598, Vs({ E[0] }), 1), js_fn(w599, nullptr, 0) }), 2) })); (void)FACE_3879;
Obj *S_3880 = box(NUL_());
Obj *who_3881 = box(val(0));
Obj *clock_3882 = box(val(0));
V make_3883 = js_fn(w600, Vs({ O(S_3880), O(who_3881), E[0], O(clock_3882), E[1], FACE_3879, E[2] }), 7); (void)make_3883;
(void)js_call(make_3883, 0, nullptr);
return js_objlit(KT[360], Vs({ js_fn(w606, Vs({ O(who_3881), E[0], O(clock_3882), make_3883, O(S_3880) }), 5), js_fn(w607, Vs({ O(S_3880), E[0] }), 2), js_fn(w608, nullptr, 0), js_fn(w609, Vs({ O(S_3880) }), 1) }), 4);
return UNDEF;
}
static V w597(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b597(E)); }
/* a function, circle-avatar.js:24 */
static bool b610(V *E) {
return !!tru(js_call(E[0], 0, nullptr));
}
static V w610(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b610(E)); }
/* a function, circle-avatar.js:24 */
static V b611(V *E) {
{ return ({ auto t_3902 = js_mcall(js_global("localStorage"), W[1008], M_getItem, 1, Vs({ E[0] })); tru(t_3902) ? t_3902 : S(W[412]); }); }
return UNDEF;
}
static V w611(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b611(E)); }
/* a function, circle-avatar.js:24 */
static V b612(V *E) {
return js_mcall(js_global("window"), W[962], M_none, 1, Vs({ ({ auto t_3903 = js_call(E[0], 0, nullptr); tru(t_3903) ? t_3903 : js_mcall(get(js_global("window"), W[660], &C[2295]), W[653], M_none, 0, nullptr); }) }));
}
static V w612(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b612(E)); }
/* a function, circle-avatar.js:24 */
static V b613(V *E) {
return E[0].o->v[0];
}
static V w613(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b613(E)); }
/* a function, circle-avatar.js:3 */
static V b568(V api_3843) {

V KEY_3844 = S(W[1007]); (void)KEY_3844;
V T_3845 = get(get(get(get(js_global("window"), W[52], &C[2262]), W[51], &C[2263]), W[50], &C[2264]), W[49], &C[2265]); (void)T_3845;
V L_3846 = get(get(js_global("window"), W[221], &C[2266]), W[50], &C[2267]); (void)L_3846;
Obj *A_3847 = box(NUL_());
(void)({ V t_3891 = get(get(js_global("window"), W[660], &C[2268]), W[648], &C[2269]); js_assign(t_3891, get(T_3845, W[45], &C[2270])); t_3891; });
(void)({ V t_3892 = get(get(js_global("window"), W[660], &C[2271]), W[649], &C[2272]); js_assign(t_3892, get(T_3845, W[46], &C[2273])); t_3892; });
V kept_3848 = js_fn(w569, Vs({ KEY_3844 }), 1); (void)kept_3848;
V keep_3849 = js_fn(w570, Vs({ KEY_3844, O(A_3847) }), 2); (void)keep_3849;
V open_3850 = js_fn(w571, Vs({ O(A_3847), kept_3848, T_3845, L_3846 }), 4); (void)open_3850;
V at_3851 = js_fn(w572, Vs({ api_3843 }), 1); (void)at_3851;
V page_3852 = js_fn(w573, Vs({ open_3850, at_3851, O(A_3847), keep_3849 }), 4); (void)page_3852;
V across_3853 = js_fn(w580, Vs({ api_3843 }), 1); (void)across_3853;
V stage_3854 = js_fn(w597, Vs({ api_3843, kept_3848, across_3853 }), 3); (void)stage_3854;
return js_objlit(KT[362], Vs({ js_objlit(KT[361], Vs({ page_3852, stage_3854 }), 2), stage_3854, js_fn(w610, Vs({ kept_3848 }), 1), js_fn(w611, Vs({ KEY_3844 }), 1), js_fn(w612, Vs({ kept_3848 }), 1), js_fn(w613, Vs({ O(A_3847) }), 1) }), 6);
return UNDEF;
}
static V w568(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b568((n > 0 ? A[0] : UNDEF))); }
/* the script circle-avatar.js */
static void s614(void) {
set(js_global("window"), W[1042], js_fn(w568, nullptr, 0), &C[2296]);

}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < 363; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (V &g : G) g = UNDEF; s2(); s59(); s71(); s112(); s154(); s173(); s232(); s456(); s499(); s566(); s614(); }
extern const JsPart js_avatar = { WS, W, 1043, G, 250, start };
