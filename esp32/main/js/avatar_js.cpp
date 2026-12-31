/* made by tools/js2cpp.mjs from shared/, js/circle-face.js, js/his-hand.js, js/clock-faces.js, js/avatar-parts.js, js/avatar-moves.js, js/avatar-body.js, js/avatar-draw.js, js/avatar-stage.js, js/avatar-round.js, js/circle-avatar.js: don't change it here, change the script. (acorn 8.18.0) */
#include "jsrt.h"
#include "js_methods.h"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Wunused-function"
#pragma GCC diagnostic ignored "-Wunused-value"
static const char *const WS[] = {
"#1C2840", "#C8D3EA", "Deep Blue, iPhone 17 Pro", "default_base_blue", "default_base_light_blue", "from", "SHARED_COLORS", "Create avatar", "Somebody new", "Swipe for a new one", "Person", "Moves", "Random", "of", "Style", "Size", "Height", "Build", "Length", "Apart", "Sleeves", "Color", "Trim", "style", "size", "height", "build", "len", "apart", "sleeve", "color", "trim", "small", "big", "short", "tall", "slim", "broad", "long", "close", "who", "hint", "person", "move", "random", "attrs", "ends", "title", "items", "words", "avatar", "screens", "SHARED_MENU", "name_y", "name_px", "beside_px", "beside", "gap", "style_y", "style_px", "arc_r", "arc_y", "words_y", "words_h", "words_px", "side_x", "side", "dot", "hold_ms", "hold_low", "random_r", "random_px", "random_w", "whole_s", "brow", "lash", "eye", "mouth", "nose", "y", "y_lash", "in_x", "out_x", "arch", "out_y", "w", "lift", "tilt_in", "tilt_out", "shut_y", "at", "open", "r", "turn", "line", "y_nose", "bend", "open_up", "bl", "br", "mw", "mc", "mo", "look", "line_min", "pr", "wave", "px", "py", "mx", "tilt", "hear", "work", "good", "care", "calm", "huh", "faces", "every_ms", "for_ms", "ease", "h", "low_h", "eye_px", "room", "face_w", "pad", "word_px", "ring", "ring_rest", "speed", "edge_gap", "eye_y", "top_gap", "edge", "pupil", "tops", "bottoms", "rest", "asleep", "on_light", "moods", "self", "follow", "title_gap", "bar", "open_y", "side_y", "middle_y", "reach", "line_end", "clear_from", "blink_down_ms", "blink_up_ms", "sleep_ms", "wake_ms", "tie", "headphones", "hat", "hair", "ears", "step", "high", "grip", "both", "fill", "pair", "page", "ink", "part", "kind", "form", "tone", "pts", "whole", "one", "beside_hat", "under_hat", "half", "parts", "contact", "band", "tie_high", "tie_free", "neck", "out", "layers", "shut", "point", "folds", "track", "ms", "eyes_y", "eyes_px", "eyes_room", "face", "eyelids", "clothes", "hand", "meter", "SHARED_STYLES", "t", "e", "wide_px", "forEach", "beginPath", "moveTo", "arc", "save", "round", "lineJoin", "lineCap", "lineWidth", "fillStyle", "strokeStyle", "closePath", "stroke", "restore", "tm", "push", "unshift", "lineTo", "lid", "lidR", "clip", "globalAlpha", "fillRect", "butt", "lk", "quadraticCurveTo", "nk", "font", "measureText", "width", "wide", "roundRect", "left", "textAlign", "middle", "textBaseline", "fillText", "0px", "letterSpacing", "center", "includes", "map", "concat", "reverse", "off", "on", "filter", "slice", "draw", "smile", "seat", "place", "between", "wears", "dress", "dressed", "up", "down", "CL", "barFits", "meterHigh", "mood", "top", "bottom", "MOODS", "BAR", "has", "smallWide", "REST", "sleepy", "CIRCLE_FACE", "x", "U", "bezierCurveTo", "pointing", "HIS_HAND", "translate", "rotate", "scale", "#1C2841", "#7A859D", "seconds", "him", "M", "H", "T", "fly", "Y", "n", "v", "was", "X", "sx", "air", "lean", "nod", "hour", "minute", "second", "paint", "CLOCK_FACE", "s", "c", "body", "find", "id", "styles", "indexOf", "pal", "Man", "Round", "Windblown", "eyes", "Rings", "brows", "Soft", "Button", "Smile", "beard", "None", "glasses", "phones", "Big round", "wear", "#D9483B", "shirt", "T-shirt", "#F4F6FB", "Bow tie", "pants", "Jeans", "#3D63B8", "shoes", "Sneakers", "marks", "#E86FA0", "hold", "hands", "Plain", "Woman", "Oval", "Ponytail", "Lashes", "Arched", "late", "Bob", "Long", "Long waves", "High bun", "Pigtails", "Braids", "Space buns", "Curls", "Afro", "Side part", "Dreadlocks", "Top knot", "Side tail", "Half up", "Long with bangs", "Short waves", "Short", "Buzz cut", "Quiff", "Spikes", "Mohawk", "Bowl", "Bald", "Mullet", "Shaved sides", "Cornrows", "Straight", "Pointed", "Almond", "Big", "Cat", "Grin", "Laugh", "Smirk", "Side line", "Triangle", "Dress", "Jacket", "Shorts", "Heels", "Boots", "Cartoon", "", "flatMap", "A", "#F9DCC4", "#F3C9A5", "#E8B088", "#D9966B", "#C17F55", "#A06540", "#7E4B2E", "#5C3522", "#3F2419", "#A9BBDD", "#8FB8DE", "#9CCB9A", "#C7A6E0", "#F2A7B8", "#17130F", "#3B2417", "#5E3A21", "#8A5A2F", "#B98242", "#E2B866", "#F3DFA6", "#B5482A", "#D9693B", "#8C8F98", "#DCDFE6", "#7C5CD6", "#2F8FD8", "#2FA58A", "#3E2A1C", "#6B4423", "#A8752E", "#5B7F3A", "#2F9E77", "#3A86D1", "#7FB4E6", "#7A5CC9", "#7C8794", "#C2415B", "#E0A21B", "#E0607E", "#F08FA6", "#8E2F3F", "#B5563C", "#30343D", "#8C939F", "#4FA3E0", "#5E8C4A", "#A9C25D", "#F2C53D", "#EE8A3C", "#F5B5C8", "#C2A6EA", "#D9B98A", "skin", "lips", "Mittens", "White gloves", "Boxing gloves", "Robot", "Hooks", "Body", "all", "Skin", "name", "view", "colorName", "Face", "head", "Square", "Wide", "Full", "Hair", "Eyes", "Sleepy", "Dots", "Smiling", "Stars", "Wink", "Hearts", "Swirls", "Buttons", "Angry", "Eyebrows", "Bushy", "Thin", "Cross", "Worried", "One brow", "Nose", "Big and round", "Hook", "Turned up", "Clown", "Mouth", "Full lips", "Small", "Tongue out", "Surprised", "Sad", "Gap tooth", "Whistle", "Wavy", "Big teeth", "Fangs", "Beard", "Stubble", "Mustache", "Handlebar", "Goatee", "Full beard", "Long beard", "Sideburns", "Chin strap", "Soul patch", "Cheeks", "Blush", "Freckles", "Beauty spot", "War paint", "Plaster", "Whiskers", "Tear", "Ears", "Earrings", "Hoops", "Glasses", "Sunglasses", "Cat eye", "Half moon", "Monocle", "Visor", "Ski goggles", "Eye patch", "Headphones", "Ear buds", "With a wire", "With a mic", "Cat ears", "Hat", "Baseball cap", "Cap backwards", "Knitted", "Top hat", "Fedora", "Cowboy", "Straw hat", "Bucket hat", "Beret", "Crown", "Party hat", "Wizard", "Headband", "Hard hat", "Chef", "Captain", "Bunny ears", "Flowers", "Propeller", "Halo", "Winter hat", "Horns", "Helmet", "Shirt", "chest", "Long sleeves", "Buttoned", "Hoodie", "Tank top", "Stripes", "Karate suit", "Sweater", "Jersey", "Overalls", "Heart", "Star", "Vest", "Checked", "Rainbow", "Neck", "Tie", "Scarf", "Necklace", "Medal", "Bandana", "Cape", "Pearls", "Hands", "Open", "Fists", "Thumbs up", "Peace", "Paws", "Claws", "Pants", "legs", "Joggers", "Flared", "Tights", "Skirt", "Long skirt", "Striped side", "Cargo", "Ripped", "Kilt", "Tutu", "Shoes", "feet", "High tops", "Tall boots", "Dress shoes", "Sandals", "Roller skates", "Slippers", "Barefoot", "Cowboy boots", "Flippers", "Ballet shoes", "Bunny slippers", "Holding", "Balloon", "Microphone", "Flower", "Marble", "Magic wand", "Flag", "Umbrella", "Ice cream", "ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnpqrstuvwxyz23456789", "join", "AVATAR_DRAW", "other", "PARTS", "COLORS", "ATTR", "ENDS", "sliders", "palette", "auto", "MAN", "WOMAN", "copy", "change", "dice", "code", "read", "AVATAR_PARTS", "b", "L", "R", "l", "k", "o", "lin", "number", "Dance ", "Dance", "group", "keys", "loop", "z", "p", "idle", "Stand", "Easy", "Wave", "bow", "Bow", "clap", "Clap", "sit", "Sit down", "stay", "cross", "Sit cross-legged", "lie", "Lie down", "sleep", "Sleep", "faint", "Fall over", "limp", "jump", "Jump", "star", "Star jumps", "back", "Backflip", "front", "Front flip", "wheel", "Cartwheel", "Handstand", "tramp", "Trampoline", "Push-ups", "spin", "Spin around", "Turn", "pirouette", "Pirouette", "kungfu", "Kung fu", "Fight", "karate", "Karate", "box", "Shadow boxing", "disco", "Disco", "prance", "Prance", "twist", "The twist", "robot", "moonwalk", "Moonwalk", "cancan", "High kicks", "hips", "Hip swing", "run", "Run", "break", "Breakdance", "kick", "Roundhouse kick", "Flying kick", "blocks", "Blocks and strikes", "sideflip", "Side flip", "rope", "Skip rope", "splits", "Jump into the splits", "tree", "Yoga tree", "kneel", "Kneel", "cheer", "Cheer", "laugh", "slip", "Slip and fall", "Headbanging", "guitar", "Air guitar", "arms", "Arm wave", "salsa", "Salsa", "worm", "The worm", "windmill", "Windmill", "STAND", "list", "get", "dance", "flip", "AVATAR_MOVES", "woman", "leg", "torso", "arm", "shoulder", "hip", "ankle", "thick", "limb", "q", "P", "over", "av", "D", "held", "fade", "strings", "hem", "ghost", "next", "wild", "limpFor", "hide", "bones", "hang", "set", "play", "hangs", "u", "some", "f", "way", "drag", "stiff", "old", "waist", "i", "grab", "pull", "drop", "lap", "function", "then", "goal", "q0", "show", "frames", "HIP", "CHEST", "HEAD", "SL", "SR", "EL", "ER", "HL", "HR", "PL", "PR", "KL", "KR", "FL", "FR", "NOSE", "make", "twin", "still", "sizes", "total", "add", "sub", "unit", "mid", "mix", "cl", "soft", "I", "AVATAR_BODY", "ellipse", "a", "K", "put", "see", "pt", "away", "locks", "bob", "lock", "curl", "mullet", "tail", "waves", "pig", "braid", "dread", "scarf", "cape", "wire", "#", "toString", "padStart", "0", "#8FA0C4", "#141C30", "fat", "afro", "buns", "curls", "spikes", "mohawk", "none", "thin", "sides", "plain", "rows", "crop", "tufts", "quiff", "#0B101C", "#D9738A", "#5A1420", "#E4677C", "#E9C25A", "rgba(200,211,234,.28)", "rgba(244,246,251,.5)", "#F2D6C8", "#4A1522", "#E9C9A2", "blink", "length", "reduce", "sort", "F", "C", "pop", "bare", "heel", "shaft", "wheels", "sole", "dark", "strap", "lace", "bunny", "fluff", "flare", "cuff", "stripe", "pocket", "rip", "check", "thumbs", "#C76A7F", "bib", "vest", "loose", "rainbow", "checks", "dots", "stripes", "knit", "jacket", "jersey", "slides", "tank", "hood", "low", "gi", "buttons", "collar", "sign", "heart", "#B98A22", "#D9A15E", "S", "B", "by", "shade", "parted", "bowl", "full", "camera", "tint", "lum", "DARK", "LIGHT", "PALE", "start", "alive", "AVATAR_LIFE", "AVATAR_HAS", "HOUR_NEAR", "clock", "FACE", "glass", "AVATAR_STAGE", "findIndex", "600 ", "px ", "now", "row", "axis", "trail", "v0", "c0", "shift", "to", "ArrowLeft", "ArrowRight", "ArrowDown", " ", "vibrate", "rgba(200,211,234,.72)", "rgba(90,95,106,.86)", "rgba(200,211,234,.82)", "rgba(28,40,64,.3)", "Extras", "Inter, -apple-system, system-ui, sans-serif", " \302\267 ", "stop", "attr", "MOVES", "go", "anyone", "press", "end", "aim", "key", "AVATAR_SCREEN", "jonemo.avatar", "getItem", "setItem", "circle", "cx", "cy", "no_eyes", "balls", "tick", "leave", "room_y", "room_k", "stage", "made", "probe", "CIRCLE_AVATAR"
};
JS_OUT static const Str *W[999];
JS_OUT static const Str *KT_[1950]; JS_OUT static const Str **KT[355];
static const uint16_t KI[] = { 3, 3, 4, 5, 9, 23, 24, 25, 26, 27, 28, 29, 30, 31, 6, 24, 25, 26, 27, 28, 29, 8, 40, 41, 42, 43, 44, 13, 45, 46, 3, 47, 48, 49, 1, 50, 1, 51, 22, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 44, 70, 71, 72, 73, 3, 74, 75, 76, 3, 77, 78, 76, 11, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 6, 90, 27, 91, 92, 93, 94, 2, 79, 92, 5, 79, 95, 96, 85, 97, 5, 98, 99, 100, 101, 102, 2, 92, 103, 2, 94, 104, 6, 98, 99, 105, 100, 101, 106, 7, 107, 108, 98, 99, 100, 101, 109, 7, 108, 105, 98, 99, 100, 101, 102, 7, 98, 99, 110, 105, 108, 100, 101, 4, 98, 99, 100, 101, 8, 98, 99, 107, 105, 100, 101, 102, 109, 6, 111, 112, 113, 114, 115, 116, 2, 100, 101, 4, 117, 118, 119, 120, 15, 79, 121, 122, 123, 124, 125, 126, 57, 127, 94, 128, 129, 130, 68, 131, 23, 123, 132, 133, 124, 28, 134, 135, 103, 136, 137, 74, 75, 78, 77, 138, 139, 32, 140, 141, 142, 143, 144, 145, 11, 146, 147, 148, 149, 94, 150, 151, 152, 153, 154, 155, 7, 5, 161, 74, 75, 159, 157, 158, 7, 159, 74, 75, 76, 162, 163, 86, 4, 77, 164, 78, 76, 4, 157, 160, 158, 159, 6, 169, 170, 171, 172, 134, 173, 5, 169, 170, 171, 172, 173, 6, 169, 170, 171, 172, 85, 173, 14, 179, 180, 107, 134, 124, 178, 181, 159, 182, 183, 158, 184, 185, 186, 6, 91, 187, 188, 189, 94, 24, 10, 85, 121, 190, 57, 127, 191, 79, 192, 193, 194, 6, 50, 195, 196, 197, 198, 199, 2, 202, 79, 4, 107, 85, 202, 234, 3, 168, 178, 167, 3, 90, 201, 191, 4, 74, 75, 78, 77, 32, 248, 252, 77, 253, 254, 255, 256, 257, 258, 259, 260, 261, 185, 262, 145, 263, 199, 264, 142, 120, 265, 266, 267, 268, 269, 270, 32, 271, 272, 273, 143, 144, 3, 252, 278, 24, 8, 275, 79, 92, 66, 276, 187, 188, 94, 4, 107, 108, 101, 100, 7, 275, 79, 92, 296, 293, 297, 266, 7, 275, 79, 92, 66, 276, 187, 188, 9, 107, 108, 298, 299, 98, 99, 100, 101, 102, 6, 289, 290, 295, 291, 260, 90, 3, 292, 294, 293, 2, 287, 288, 2, 161, 303, 1, 306, 1, 201, 19, 307, 195, 159, 316, 318, 78, 77, 322, 160, 324, 325, 158, 329, 184, 333, 336, 338, 340, 341, 1, 305, 3, 305, 306, 24, 5, 447, 159, 316, 448, 327, 5, 449, 450, 451, 452, 453, 7, 309, 457, 458, 312, 459, 45, 310, 5, 309, 457, 458, 45, 310, 6, 309, 457, 458, 312, 45, 310, 7, 309, 457, 348, 458, 312, 45, 310, 21, 625, 626, 627, 628, 169, 13, 629, 630, 631, 198, 31, 632, 633, 634, 635, 44, 636, 637, 638, 30, 23, 12, 121, 275, 305, 640, 85, 292, 641, 642, 643, 92, 644, 102, 4, 260, 641, 642, 121, 5, 309, 457, 650, 651, 652, 21, 121, 275, 653, 641, 642, 643, 92, 640, 305, 85, 292, 79, 654, 645, 295, 644, 202, 102, 260, 297, 646, 2, 641, 642, 4, 121, 641, 642, 292, 3, 275, 305, 292, 6, 121, 275, 305, 641, 642, 292, 3, 121, 275, 305, 1, 652, 4, 642, 305, 292, 102, 3, 642, 305, 292, 7, 640, 121, 653, 641, 642, 292, 202, 3, 641, 642, 102, 4, 641, 642, 121, 102, 6, 121, 640, 653, 641, 642, 79, 8, 121, 640, 653, 643, 92, 641, 642, 79, 9, 121, 640, 653, 643, 92, 641, 642, 79, 292, 1, 665, 6, 121, 640, 653, 641, 642, 644, 6, 121, 643, 92, 644, 641, 642, 8, 121, 640, 643, 92, 644, 641, 642, 202, 7, 121, 643, 92, 644, 641, 642, 202, 6, 121, 79, 654, 641, 642, 292, 5, 121, 640, 79, 641, 642, 2, 643, 121, 4, 641, 642, 643, 92, 5, 641, 642, 643, 92, 292, 3, 202, 102, 641, 6, 121, 640, 79, 202, 641, 642, 8, 121, 653, 643, 92, 79, 202, 641, 642, 3, 202, 641, 642, 5, 202, 641, 642, 102, 640, 5, 641, 642, 202, 640, 305, 6, 641, 642, 202, 640, 305, 121, 1, 674, 6, 121, 640, 653, 641, 642, 292, 3, 121, 297, 102, 5, 121, 643, 92, 297, 102, 3, 121, 641, 642, 2, 121, 640, 4, 121, 641, 642, 297, 7, 121, 641, 642, 643, 92, 297, 102, 5, 121, 641, 642, 643, 92, 6, 121, 641, 642, 643, 92, 297, 9, 121, 640, 641, 642, 643, 92, 292, 297, 646, 1, 79, 6, 121, 79, 654, 297, 646, 640, 2, 79, 654, 5, 79, 654, 121, 641, 642, 1, 654, 5, 121, 79, 654, 297, 646, 7, 260, 121, 641, 642, 643, 92, 646, 1, 295, 3, 295, 92, 305, 2, 295, 645, 3, 295, 645, 643, 1, 645, 5, 260, 121, 641, 642, 645, 2, 305, 643, 2, 643, 92, 3, 643, 92, 645, 2, 645, 643, 4, 121, 640, 641, 642, 2, 121, 297, 3, 121, 297, 646, 4, 121, 654, 641, 642, 5, 121, 640, 654, 641, 642, 7, 260, 121, 654, 79, 641, 642, 292, 8, 260, 121, 654, 79, 641, 642, 292, 202, 5, 121, 85, 641, 642, 640, 4, 641, 642, 79, 646, 4, 641, 642, 79, 121, 7, 121, 92, 641, 642, 644, 643, 646, 6, 121, 643, 92, 641, 642, 644, 6, 121, 79, 641, 642, 92, 644, 4, 121, 643, 92, 644, 5, 641, 642, 85, 79, 102, 4, 641, 642, 85, 79, 5, 642, 641, 85, 79, 102, 4, 642, 641, 85, 79, 7, 121, 643, 92, 641, 642, 644, 305, 7, 121, 79, 297, 643, 92, 641, 642, 9, 121, 79, 297, 643, 92, 641, 642, 640, 102, 5, 641, 642, 640, 292, 202, 4, 121, 643, 92, 79, 3, 640, 292, 202, 4, 641, 642, 85, 102, 3, 641, 642, 85, 8, 121, 643, 92, 641, 642, 305, 292, 102, 7, 121, 643, 92, 641, 642, 305, 292, 2, 642, 641, 5, 121, 640, 642, 641, 102, 4, 121, 640, 642, 641, 4, 121, 79, 643, 92, 6, 121, 79, 643, 92, 641, 85, 7, 121, 79, 643, 92, 642, 85, 102, 6, 121, 79, 275, 305, 643, 92, 8, 275, 642, 641, 305, 121, 643, 92, 102, 6, 275, 642, 641, 121, 643, 92, 7, 275, 642, 641, 305, 121, 643, 92, 4, 121, 92, 641, 642, 9, 121, 297, 643, 92, 641, 642, 305, 292, 102, 9, 121, 85, 79, 275, 641, 642, 643, 92, 644, 6, 121, 641, 642, 643, 92, 644, 2, 85, 292, 4, 641, 642, 305, 292, 6, 79, 640, 641, 642, 292, 121, 3, 295, 643, 92, 5, 295, 643, 92, 641, 642, 5, 295, 79, 641, 642, 646, 4, 295, 79, 641, 642, 5, 295, 79, 642, 641, 643, 6, 121, 92, 640, 641, 642, 102, 7, 275, 305, 121, 641, 642, 643, 92, 6, 275, 121, 641, 642, 643, 92, 7, 79, 640, 121, 643, 92, 641, 642, 7, 260, 121, 654, 653, 641, 642, 646, 6, 260, 645, 121, 641, 642, 646, 6, 121, 643, 92, 641, 642, 85, 6, 121, 92, 643, 642, 641, 85, 5, 121, 640, 641, 642, 644, 3, 643, 92, 79, 8, 121, 645, 79, 640, 641, 642, 643, 92, 3, 79, 643, 92, 4, 79, 643, 92, 644, 5, 79, 645, 643, 92, 646, 7, 121, 640, 645, 79, 641, 642, 644, 7, 79, 641, 642, 640, 643, 92, 292, 2, 121, 79, 5, 121, 79, 85, 643, 92, 7, 121, 79, 643, 92, 641, 642, 646, 9, 121, 79, 643, 92, 305, 641, 642, 102, 646, 7, 121, 79, 643, 92, 305, 641, 642, 2, 295, 79, 7, 295, 79, 640, 643, 92, 641, 642, 8, 295, 79, 640, 121, 643, 92, 641, 642, 9, 295, 79, 121, 297, 643, 92, 641, 642, 646, 10, 295, 79, 121, 297, 640, 643, 92, 641, 642, 102, 1, 640, 5, 121, 297, 646, 645, 295, 9, 121, 645, 295, 297, 646, 641, 642, 643, 92, 5, 121, 645, 295, 641, 642, 2, 645, 295, 7, 121, 643, 92, 641, 642, 297, 102, 5, 121, 643, 92, 641, 642, 6, 121, 640, 643, 92, 641, 642, 8, 121, 643, 92, 644, 641, 642, 202, 305, 7, 121, 643, 92, 79, 640, 641, 642, 8, 121, 643, 92, 79, 642, 641, 102, 292, 7, 121, 643, 92, 79, 642, 641, 292, 5, 121, 641, 642, 297, 102, 4, 121, 641, 642, 102, 5, 640, 641, 642, 102, 202, 6, 640, 121, 641, 642, 102, 202, 6, 640, 641, 642, 102, 202, 292, 7, 295, 79, 640, 92, 643, 642, 641, 8, 295, 79, 654, 92, 643, 641, 642, 102, 10, 295, 79, 654, 121, 92, 643, 641, 642, 102, 297, 9, 295, 79, 654, 121, 92, 643, 641, 642, 102, 5, 121, 640, 292, 641, 642, 6, 121, 640, 292, 641, 642, 202, 5, 121, 640, 642, 85, 102, 4, 121, 640, 642, 85, 7, 121, 640, 642, 85, 102, 202, 292, 3, 641, 642, 275, 4, 641, 642, 305, 121, 3, 641, 642, 121, 8, 275, 305, 85, 121, 641, 642, 643, 92, 3, 79, 121, 260, 6, 654, 640, 641, 642, 292, 295, 7, 654, 640, 121, 641, 642, 292, 295, 8, 654, 640, 121, 641, 642, 643, 92, 295, 7, 654, 640, 641, 642, 643, 92, 295, 6, 654, 640, 121, 641, 642, 295, 5, 654, 640, 641, 642, 295, 6, 121, 640, 79, 295, 641, 642, 5, 654, 121, 260, 646, 292, 8, 121, 640, 79, 654, 641, 642, 643, 92, 5, 79, 643, 92, 641, 642, 9, 121, 640, 79, 654, 641, 642, 643, 92, 644, 5, 749, 750, 751, 752, 753, 13, 755, 37, 756, 757, 461, 758, 184, 759, 760, 761, 178, 762, 763, 3, 764, 765, 766, 2, 202, 102, 21, 767, 768, 764, 293, 43, 201, 130, 674, 769, 294, 770, 195, 771, 772, 236, 773, 774, 775, 776, 679, 777, 2, 771, 772, 3, 92, 783, 785, 4, 92, 783, 785, 306, 4, 461, 557, 198, 760, 2, 791, 654, 16, 802, 803, 804, 805, 806, 807, 808, 809, 810, 811, 812, 813, 814, 815, 816, 817, 20, 818, 819, 820, 255, 90, 821, 822, 801, 185, 823, 824, 67, 825, 27, 826, 827, 828, 829, 666, 830, 12, 833, 92, 783, 785, 306, 834, 835, 836, 837, 234, 768, 838, 4, 275, 79, 833, 640, 3, 788, 786, 103, 1, 103, 3, 103, 786, 681, 2, 103, 681, 2, 103, 786, 9, 249, 90, 292, 161, 787, 85, 169, 103, 681, 10, 249, 90, 292, 161, 787, 85, 169, 103, 788, 786, 9, 249, 90, 292, 161, 787, 260, 85, 169, 103, 5, 790, 234, 162, 38, 169, 8, 319, 375, 347, 477, 478, 479, 480, 481, 9, 886, 768, 887, 178, 447, 128, 785, 681, 66, 3, 928, 275, 79, 7, 314, 344, 350, 462, 463, 376, 464, 8, 867, 920, 162, 932, 66, 933, 266, 934, 3, 94, 858, 870, 3, 94, 858, 869, 3, 94, 858, 865, 2, 94, 858, 3, 94, 858, 871, 3, 94, 858, 862, 3, 94, 858, 861, 3, 94, 858, 859, 2, 94, 863, 3, 94, 858, 839, 3, 94, 858, 860, 4, 94, 858, 865, 860, 4, 94, 858, 869, 839, 4, 94, 858, 860, 839, 4, 94, 858, 871, 866, 3, 94, 858, 868, 28, 315, 365, 366, 358, 367, 368, 356, 357, 369, 370, 349, 350, 351, 345, 352, 353, 354, 359, 355, 371, 360, 372, 361, 362, 373, 374, 363, 364, 24, 323, 533, 534, 535, 536, 537, 538, 539, 540, 541, 542, 543, 544, 545, 546, 547, 548, 549, 550, 551, 552, 553, 554, 555, 2, 29, 920, 4, 29, 920, 922, 923, 4, 29, 920, 915, 858, 4, 29, 920, 919, 858, 3, 29, 920, 918, 3, 29, 920, 913, 3, 29, 920, 258, 5, 29, 920, 921, 858, 909, 4, 29, 920, 914, 858, 4, 29, 920, 916, 858, 3, 29, 920, 907, 3, 29, 920, 912, 3, 29, 920, 924, 4, 29, 920, 915, 908, 5, 29, 920, 911, 923, 922, 3, 29, 920, 910, 18, 330, 558, 559, 386, 560, 561, 562, 385, 563, 564, 565, 566, 468, 567, 568, 569, 570, 571, 2, 893, 896, 3, 893, 896, 891, 3, 893, 894, 891, 3, 36, 893, 894, 2, 36, 890, 4, 889, 895, 893, 894, 4, 891, 892, 896, 893, 2, 858, 898, 1, 889, 4, 36, 891, 893, 894, 2, 36, 38, 2, 36, 895, 2, 858, 897, 14, 337, 601, 389, 602, 603, 388, 604, 605, 606, 607, 608, 609, 610, 611, 14, 334, 589, 463, 590, 387, 591, 592, 593, 594, 595, 596, 597, 598, 570, 6, 390, 581, 583, 584, 554, 319, 10, 252, 782, 935, 936, 937, 261, 624, 938, 939, 940, 1, 161, 2, 767, 777, 2, 103, 882, 3, 161, 238, 286, 2, 43, 797, 2, 941, 942, 2, 159, 336, 7, 195, 285, 178, 300, 301, 302, 40, 3, 161, 303, 894, 1, 43, 9, 654, 953, 201, 954, 955, 956, 957, 958, 769, 2, 85, 929, 2, 786, 960, 4, 169, 929, 930, 234, 2, 833, 201, 4, 833, 275, 79, 85, 4, 309, 457, 458, 45, 2, 40, 307, 5, 50, 90, 267, 49, 103, 2, 43, 260, 8, 245, 47, 989, 990, 303, 792, 991, 992, 2, 249, 248, 12, 50, 40, 179, 461, 946, 285, 178, 300, 301, 302, 947, 948, 4, 991, 303, 992, 894, 2, 50, 995, 6, 51, 995, 996, 637, 270, 997 };
JS_OUT static uint8_t C[2255];
JS_OUT static V G[248];
#define PT_408 G[0]
#define cl_409 G[1]
#define smooth_410 G[2]
#define draw_411 G[3]
#define HOUSE_457 G[4]
#define DARK_458 G[5]
#define LIGHT_459 G[6]
#define HALF_460 G[7]
#define PT_461 G[8]
#define cl_463 G[9]
#define mix_464 G[10]
#define ease_465 G[11]
#define px_466 G[12]
#define py_467 G[13]
#define DIGITS_468 G[14]
#define digit_469 G[15]
#define number_470 G[16]
#define disc_471 G[17]
#define bar_472 G[18]
#define ring_473 G[19]
#define part_474 G[20]
#define ball_477 G[21]
#define seconds_478 G[22]
#define COLORS_736 G[23]
#define GLOVES_737 G[24]
#define STYLE_738 G[25]
#define COLOR_739 G[26]
#define TRIM_740 G[27]
#define PARTS_741 G[28]
#define ATTR_742 G[29]
#define ENDS_743 G[30]
#define part_744 G[31]
#define of_745 G[32]
#define sliders_746 G[33]
#define palette_747 G[34]
#define col_748 G[35]
#define set_749 G[36]
#define MAN_750 G[37]
#define WOMAN_751 G[38]
#define copy_752 G[39]
#define change_753 G[40]
#define dice_754 G[41]
#define random_755 G[42]
#define ABC_756 G[43]
#define list_757 G[44]
#define fields_758 G[45]
#define isSlider_759 G[46]
#define code_760 G[47]
#define read_761 G[48]
#define hand_762 G[49]
#define STAND_867 G[50]
#define q_868 G[51]
#define M_869 G[52]
#define flip_870 G[53]
#define move_871 G[54]
#define both_872 G[55]
#define GUARD_873 G[56]
#define UP_874 G[57]
#define FISTS_875 G[58]
#define LIE_876 G[59]
#define DOWN_877 G[60]
#define LAND_878 G[61]
#define TUCK_879 G[62]
#define WHEEL_880 G[63]
#define HAND_881 G[64]
#define TOE_882 G[65]
#define HORSE_883 G[66]
#define FRONT_884 G[67]
#define RB_885 G[68]
#define G1_886 G[69]
#define CRAB_887 G[70]
#define HEADS_888 G[71]
#define W2_889 G[72]
#define GTR_890 G[73]
#define FLAT_891 G[74]
#define BACK_892 G[75]
#define made_893 G[76]
#define dance_894 G[77]
#define UPS_895 G[78]
#define cl_1010 G[79]
#define mix_1011 G[80]
#define soft_1012 G[81]
#define add_1013 G[82]
#define sub_1014 G[83]
#define dot_1015 G[84]
#define len_1016 G[85]
#define unit_1017 G[86]
#define cross_1018 G[87]
#define mid_1019 G[88]
#define HIP_1020 G[89]
#define CHEST_1021 G[90]
#define HEAD_1022 G[91]
#define SL_1023 G[92]
#define SR_1024 G[93]
#define EL_1025 G[94]
#define ER_1026 G[95]
#define HL_1027 G[96]
#define HR_1028 G[97]
#define PL_1029 G[98]
#define PR_1030 G[99]
#define KL_1031 G[100]
#define KR_1032 G[101]
#define FL_1033 G[102]
#define FR_1034 G[103]
#define NOSE_1035 G[104]
#define sizes_1036 G[105]
#define total_1037 G[106]
#define bend_1038 G[107]
#define place_1039 G[108]
#define rest_1040 G[109]
#define heart_1041 G[110]
#define between_1042 G[111]
#define at_1043 G[112]
#define BONES_1044 G[113]
#define APART_1045 G[114]
#define FIRM_1046 G[115]
#define make_1047 G[116]
#define pull_1048 G[117]
#define tick_1049 G[118]
#define frames_1050 G[119]
#define out_1051 G[120]
#define settle_1052 G[121]
#define put_1053 G[122]
#define copy_1054 G[123]
#define ROOT_1055 G[124]
#define WAY_1056 G[125]
#define IDEAL_1057 G[126]
#define WAS_1058 G[127]
#define SPOT_1059 G[128]
#define speeds_1060 G[129]
#define balloon_1061 G[130]
#define string_1062 G[131]
#define skirt_1063 G[132]
#define hangs_1064 G[133]
#define twin_1065 G[134]
#define still_1066 G[135]
#define P_1594 G[136]
#define Y_1595 G[137]
#define I_1596 G[138]
#define add_1597 G[139]
#define sub_1598 G[140]
#define dot_1599 G[141]
#define unit_1600 G[142]
#define len_1601 G[143]
#define mid_1602 G[144]
#define mix_1603 G[145]
#define cl_1604 G[146]
#define HOUSE_1607 G[147]
#define DARK_1608 G[148]
#define LIGHT_1609 G[149]
#define PALE_1610 G[150]
#define rgb_1611 G[151]
#define tint_1612 G[152]
#define lum_1613 G[153]
#define down_1614 G[154]
#define other_1615 G[155]
#define trim_1616 G[156]
#define TALL_1617 G[157]
#define g_1618 G[158]
#define S_1619 G[159]
#define ox_1620 G[160]
#define oy_1621 G[161]
#define at_1622 G[162]
#define line_1623 G[163]
#define area_1624 G[164]
#define ball_1625 G[165]
#define oval_1626 G[166]
#define bez_1627 G[167]
#define curve_1628 G[168]
#define some_1629 G[169]
#define headOf_1630 G[170]
#define on_1631 G[171]
#define cap_1632 G[172]
#define rings_1633 G[173]
#define smooth_1634 G[174]
#define mid2_1635 G[175]
#define step_1636 G[176]
#define SIDE_1637 G[177]
#define edge_1638 G[178]
#define LINE_1639 G[179]
#define HAIR_1640 G[180]
#define HATS_1641 G[181]
#define long_1642 G[182]
#define big_1643 G[183]
#define hangs_1644 G[184]
#define strand_1645 G[185]
#define tufts_1646 G[186]
#define BASE_1647 G[187]
#define TIPS_1648 G[188]
#define FRONT_1649 G[189]
#define DROP_1650 G[190]
#define hairTop_1651 G[191]
#define locks_1652 G[192]
#define seg_1653 G[193]
#define star_1654 G[194]
#define heart_1655 G[195]
#define eye_1656 G[196]
#define brow_1657 G[197]
#define nose_1658 G[198]
#define mouth_1659 G[199]
#define beard_1660 G[200]
#define ear_1661 G[201]
#define glasses_1662 G[202]
#define marks_1663 G[203]
#define face_1664 G[204]
#define phones_1665 G[205]
#define HOME_1666 G[206]
#define hat_1667 G[207]
#define torsoOf_1668 G[208]
#define under_1669 G[209]
#define hull_1670 G[210]
#define trunk_1671 G[211]
#define RAINBOW_1672 G[212]
#define SHIRT_1673 G[213]
#define SHOE_1674 G[214]
#define PANTS_1675 G[215]
#define leg_1676 G[216]
#define shoe_1677 G[217]
#define GRIP_1678 G[218]
#define hands_1679 G[219]
#define arm_1680 G[220]
#define body_1681 G[221]
#define hem_1682 G[222]
#define q0_1683 G[223]
#define cape_1684 G[224]
#define tie_1685 G[225]
#define hold_1686 G[226]
#define draw_1687 G[227]
#define camera_1688 G[228]
#define P_3316 G[229]
#define Y_3317 G[230]
#define V_3318 G[231]
#define M_3319 G[232]
#define mix_3321 G[233]
#define any_3322 G[234]
#define idle_3323 G[235]
#define rest_3324 G[236]
#define again_3325 G[237]
#define start_3326 G[238]
#define alive_3327 G[239]
#define BOXES_3328 G[240]
#define NOTHING_3329 G[241]
#define less_3330 G[242]
#define LINES_3332 G[243]
#define PAGE_3333 G[244]
#define jonemo_3334 G[245]
#define other_3335 G[246]
#define HOUR_NEAR_3340 G[247]
static float TAU_462;
static float EDGE_475;
static float BALL_476;
static float PI_1006;
static float TAU_1007;
static int G_1008;
static float DT_1009;
static float PI_1605;
static float TAU_1606;
static int R_3320;
static int E_3331;
static int MOVES_S_3336;
static int CLOCK_S_3337;
static int ALONE_S_3338;
static float OPENS_S_3339;
static void s2(void);
static V b9(V *E, float dt_56, V can_57);
static V w9(V *E, int n, const V *A);
static V b22(V *E, V h_72, float k_73, V worn_74);
static V w22(V *E, int n, const V *A);
static V b23(V *E, V h_79, float k_80, V C_81);
static V w23(V *E, int n, const V *A);
static V b29(V *E, V p_114, float j_115);
static V w29(V *E, int n, const V *A);
static V b28(V *E, float q_106, V i_107);
static V w28(V *E, int n, const V *A);
static V b27(V *E, V x_95, V at_96, float e_97, float u_98, V shut_99, V lidY_100, V grow_101);
static V w27(V *E, int n, const V *A);
static V b31(V *E, float d_128, V back_129);
static V w31(V *E, int n, const V *A);
static V b30(V g_119, V x_120, float y_121, float w_122, V s_123, V o_124, V line_125, V ink_126);
static V w30(V *E, int n, const V *A);
static V b33(V *E, V q_149, V i_150);
static V w33(V *E, int n, const V *A);
static V b34(V *E, V q_151);
static V w34(V *E, int n, const V *A);
static V b32(V *E, V x_132, V cx_133, V cy_134, float e_135, V p_136, V ink_137, V back_138, V w_139);
static V w32(V *E, int n, const V *A);
static V b36(V *E, V ex_167, float u_168, float v_169);
static V w36(V *E, int n, const V *A);
static V b37(V *E, float w_170, V path_171);
static V w37(V *E, int n, const V *A);
static V b38(V *E, float q_179);
static V w38(V *E, int n, const V *A);
static V b39(V *E, float w_182);
static V w39(V *E, int n, const V *A);
static V b40(V *E, V a_189, V b_190);
static V w40(V *E, int n, const V *A);
static V b41(V *E);
static V w41(V *E, int n, const V *A);
static V b35(V *E, V x_152, V cx_153, V cy_154, V e_155, V p_156, V h_157, V ink_158, V dark_159, V back_160);
static V w35(V *E, int n, const V *A);
static V b44(V *E, V x_200, V text_201, float room_202, V font_203, V k_204, V q_205, float h_206);
static V w44(V *E, int n, const V *A);
static V b46(V *E);
static V w46(V *E, int n, const V *A);
static bool b45(V *E, V x_211, float cx_212, V y_213, V h_214, V k_215, V open_216, V from_217, V p_218, V q_219, V text_220, V room_221, V font_222, V ink_223, V dark_224, V back_225);
static V w45(V *E, int n, const V *A);
static V b48(V *E, V l_256);
static V w48(V *E, int n, const V *A);
static V b47(V *E, V x_236, V cx_237, float y_238, float k_239, float a_240, V part_241, V p_242, V q_243, V text_244, V font_245, V ink_246, V dark_247, V back_248);
static V w47(V *E, int n, const V *A);
static V b51(V *E, V p_381, V hair_279);
static V w51(V *E, int n, const V *A);
static V b52(V p_386);
static V w52(V *E, int n, const V *A);
static V b53(V *E, V q_286);
static V w53(V *E, int n, const V *A);
static V b54(V *E, V r_287, V i_288);
static V w54(V *E, int n, const V *A);
static V b50(V *E, V x_258, V cx_259, V y_260, float c_261, V on_262, V ink_263, V dark_264, V back_265, V ey_266, float e_267, V h_268, V raise_269, float grow_270);
static V w50(V *E, int n, const V *A);
static float b57(V *E, V x_301, V cx_302, V cy_303, float h_304, V ink_305, V dark_306);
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
static V b11(V *E);
static V w11(V *E, int n, const V *A);
static V b13(V *E, V q_60);
static V w13(V *E, int n, const V *A);
static V b12(V *E);
static V w12(V *E, int n, const V *A);
static V b14(V *E, V h_61, V on_62);
static V w14(V *E, int n, const V *A);
static V b15(V *E, V h_63, V on_64);
static V w15(V *E, int n, const V *A);
static V b16(V *E, V h_65);
static V w16(V *E, int n, const V *A);
static V b17(V *E, V h_66, V on_67);
static V w17(V *E, int n, const V *A);
static V b19(V *E, V q_69);
static V w19(V *E, int n, const V *A);
static float b18(V *E, V on_68);
static V w18(V *E, int n, const V *A);
static V b20(V *E, V h_70);
static V w20(V *E, int n, const V *A);
static V b21(V *E, V h_71);
static V w21(V *E, int n, const V *A);
static float b24(V c_86);
static V w24(V *E, int n, const V *A);
static float b26(V *E, V m_94);
static V w26(V *E, int n, const V *A);
static V b25(V p_88, float n_89);
static V w25(V *E, int n, const V *A);
static V b42(V *E, V q_197);
static V w42(V *E, int n, const V *A);
static float b43(V *E, float e_198, float k_199);
static V w43(V *E, int n, const V *A);
static float b49(V *E, float k_257);
static V w49(V *E, int n, const V *A);
static V b55(V *E, V h_289, V p_290);
static V w55(V *E, int n, const V *A);
static V b56(V *E, V x_291, V cx_292, V ey_293, V e_294, V on_295, V ink_296, V dark_297, V back_298, V h_299, V p_300);
static V w56(V *E, int n, const V *A);
static float b58(V *E, float h_308);
static V w58(V *E, int n, const V *A);
static V b4(V api_1);
static V w4(V *E, int n, const V *A);
static void s59(void);
static float b62(V v_412);
static V w62(V *E, int n, const V *A);
static V b66(V *E, V p_444);
static V w66(V *E, int n, const V *A);
static V b64(V *E, V i_416);
static V w64(V *E, int n, const V *A);
static V b63(V x_413, V P_414);
static V w63(V *E, int n, const V *A);
static V b68(V *E, V k_436);
static V w68(V *E, int n, const V *A);
static V b67(V *E, V o_434, V i_435);
static V w67(V *E, int n, const V *A);
static V b69(V *E, V k_439);
static V w69(V *E, int n, const V *A);
static V b65(V x_422, V H_423, V ink_424, V back_425);
static V w65(V *E, int n, const V *A);
static V b70(V x_440, V H_441, V ink_442, V back_443);
static V w70(V *E, int n, const V *A);
static void s71(void);
static V b80(V *E, V q_500, V i_501);
static V w80(V *E, int n, const V *A);
static V b79(V g_489, V n_490, V x_491, V y_492, float h_493, float pen_494, V ink_495, V r_496, V sx_497, V rim_498);
static V w79(V *E, int n, const V *A);
static V b81(V g_502, float v_503, V two_504, float x_505, V y_506, float h_507, V pen_508, V gap_509, V ink_510);
static V w81(V *E, int n, const V *A);
static V b82(V g_513, V x_514, V y_515, V r_516, V c_517);
static V w82(V *E, int n, const V *A);
static float b77(V a_485, float r_486);
static V w77(V *E, int n, const V *A);
static float b78(V a_487, float r_488);
static V w78(V *E, int n, const V *A);
static V b86(V g_534, V a_535, V r_536);
static V w86(V *E, int n, const V *A);
static float b74(V v_479);
static V w74(V *E, int n, const V *A);
static float b76(V v_483);
static V w76(V *E, int n, const V *A);
static float b75(float a_480, float b_481, float k_482);
static V w75(V *E, int n, const V *A);
static V b85(V g_530, float a_531, V f_532);
static V w85(V *E, int n, const V *A);
static V b84(V g_524, V x_525, V y_526, V r_527, V w_528, V c_529);
static V w84(V *E, int n, const V *A);
static V b88(V *E);
static V w88(V *E, int n, const V *A);
static V b83(V g_518, V a_519, V r0_520, V r1_521, V pen_522, V c_523);
static V w83(V *E, int n, const V *A);
static V b87(V g_537, V how_538, float s_539, V from_540);
static V w87(V *E, int n, const V *A);
static V b96(V *E, V w_588);
static V w96(V *E, int n, const V *A);
static V b95(V *E, V g_577, V a_578, float tip_579, V U_580, V full_581);
static V w95(V *E, int n, const V *A);
static V b97(V *E, V g_591, V s_592);
static V w97(V *E, int n, const V *A);
static V b98(V *E, V g_596, V s_597);
static V w98(V *E, int n, const V *A);
static V b100(V *E);
static V w100(V *E, int n, const V *A);
static V b99(V *E, V g_600, V s_601);
static V w99(V *E, int n, const V *A);
static V b102(V *E, V v_614, V i_615);
static V w102(V *E, int n, const V *A);
static V b101(V *E, V g_608, V s_609);
static V w101(V *E, int n, const V *A);
static V b103(V *E, float i_616, V target_617);
static V w103(V *E, int n, const V *A);
static V b105(V *E, V v_645, V i_646);
static V w105(V *E, int n, const V *A);
static V b107(V *E, V i_659);
static V w107(V *E, int n, const V *A);
static V b108(V *E, V i_660, V j_661, V k_662);
static V w108(V *E, int n, const V *A);
static V b106(V *E, V e_649);
static V w106(V *E, int n, const V *A);
static V b104(V *E, V g_632, V s_633);
static V w104(V *E, int n, const V *A);
static V b90(V g_569, V H_570, V ink_571, V back_572);
static V w90(V *E, int n, const V *A);
static float b91(V *E, float q_573);
static V w91(V *E, int n, const V *A);
static V b92(V *E);
static V w92(V *E, int n, const V *A);
static V b93(V v_575);
static V w93(V *E, int n, const V *A);
static V b94(V *E);
static V w94(V *E, int n, const V *A);
static V b109(V *E, V dt_666);
static V w109(V *E, int n, const V *A);
static V b110(V *E, V g_670);
static V w110(V *E, int n, const V *A);
static V b89(V opt_546);
static V w89(V *E, int n, const V *A);
static void s111(void);
static V b125(V a_778);
static V w125(V *E, int n, const V *A);
static bool b115(V *E, V p_764);
static V w115(V *E, int n, const V *A);
static V b114(V id_763);
static V w114(V *E, int n, const V *A);
static V b116(V id_765, V name_766);
static V w116(V *E, int n, const V *A);
static bool b118(V a_768);
static V w118(V *E, int n, const V *A);
static V b117(V p_767);
static V w117(V *E, int n, const V *A);
static V b122(V a_777);
static V w122(V *E, int n, const V *A);
static V b121(V id_773, V style_774, V c_775, V more_776);
static V w121(V *E, int n, const V *A);
static V b120(V pal_771, V hex_772);
static V w120(V *E, int n, const V *A);
static V b123();
static V w123(V *E, int n, const V *A);
static V b124();
static V w124(V *E, int n, const V *A);
static V b126(V av_779, V id_780, V attr_781, V v_782);
static V w126(V *E, int n, const V *A);
static float b128(V *E);
static V w128(V *E, int n, const V *A);
V js_dice(V);
static V b127(float seed_788);
static V w127(V *E, int n, const V *A);
static float b130(V *E, float n_800);
static V w130(V *E, int n, const V *A);
static float b131(V *E, float w_801);
static V w131(V *E, int n, const V *A);
static V b132(V *E, V l_802);
static V w132(V *E, int n, const V *A);
static V b133(V *E, V id_805, V p_856);
static V w133(V *E, int n, const V *A);
static V b134(V *E, V id_807, float chance_808);
static V w134(V *E, int n, const V *A);
static V b129(V seed_791);
static V w129(V *E, int n, const V *A);
static V b137(V *E, V a_811);
static V w137(V *E, int n, const V *A);
static V b136(V p_810);
static V w136(V *E, int n, const V *A);
static V b135(V l_809);
static V w135(V *E, int n, const V *A);
static bool b147(V p_825);
static V w147(V *E, int n, const V *A);
static bool b143(V k_817);
static V w143(V *E, int n, const V *A);
static V b146(V text_821);
static V w146(V *E, int n, const V *A);
static V b119(V p_769, V attr_770);
static V w119(V *E, int n, const V *A);
static bool b138(V p_812);
static V w138(V *E, int n, const V *A);
static bool b139(V p_813);
static V w139(V *E, int n, const V *A);
static V b140(V p_814);
static V w140(V *E, int n, const V *A);
static V b141(V p_815);
static V w141(V *E, int n, const V *A);
static bool b142(V p_816);
static V w142(V *E, int n, const V *A);
static V b145(V *E, V p_864);
static V w145(V *E, int n, const V *A);
static V b144(V av_818);
static V w144(V *E, int n, const V *A);
static V b148(V av_831);
static V w148(V *E, int n, const V *A);
static V b149(V av_832, V id_833, V attr_834);
static V w149(V *E, int n, const V *A);
static V b150(V av_835, V id_836);
static V w150(V *E, int n, const V *A);
static V b151(V av_837, V id_838);
static V w151(V *E, int n, const V *A);
static V b152(V av_839, V id_840);
static V w152(V *E, int n, const V *A);
static void s153(void);
static float b164(V *E, float a_925, float b_926);
static V w164(V *E, int n, const V *A);
static V b165(V *E);
static V w165(V *E, int n, const V *A);
static V b167(V *E, V m_936);
static V w167(V *E, int n, const V *A);
static V b156(V p_948);
static V w156(V *E, int n, const V *A);
static V b166(V *E);
static V w166(V *E, int n, const V *A);
static V b168(V *E, V P_937, V dt_938);
static V w168(V *E, int n, const V *A);
static V b157(V P_897);
static V w157(V *E, int n, const V *A);
static V b169();
static V w169(V *E, int n, const V *A);
static V b163(V seed_914);
static V w163(V *E, int n, const V *A);
static V b159(V p_975);
static V w159(V *E, int n, const V *A);
static V b158(V id_898, V name_899, V group_900, V keys_901, V more_902);
static V w158(V *E, int n, const V *A);
static V b161(V *E, V p_980);
static V w161(V *E, int n, const V *A);
static V b160(V len_905, V keys_906, V on_907);
static V w160(V *E, int n, const V *A);
static V b162(V p_993);
static V w162(V *E, int n, const V *A);
static bool b171(V *E, V m_947);
static V w171(V *E, int n, const V *A);
static V b170(V id_946);
static V w170(V *E, int n, const V *A);
static void s172(void);
static float b176(float a_1070, float b_1071, float k_1072);
static V w176(V *E, int n, const V *A);
static V b185(V av_1089);
static V w185(V *E, int n, const V *A);
static V b179(V a_1077, V b_1078);
static V w179(V *E, int n, const V *A);
static float b181(V a_1081);
static V w181(V *E, int n, const V *A);
static V b182(V a_1082, V or_1083);
static V w182(V *E, int n, const V *A);
static V b178(V a_1074, V b_1075, float k_1076);
static V w178(V *E, int n, const V *A);
static float b180(V a_1079, V b_1080);
static V w180(V *E, int n, const V *A);
static V b183(V a_1085, V b_1086);
static V w183(V *E, int n, const V *A);
static V b187(V a_1098, V t_1099, float l_1100, V pole_1101);
static V w187(V *E, int n, const V *A);
static float b175(float v_1067, float a_1068, float b_1069);
static V w175(V *E, int n, const V *A);
static V b189(V i_1151, V D_1152);
static V w189(V *E, int n, const V *A);
static V b188(V P_1105, V D_1106);
static V w188(V *E, int n, const V *A);
static float b192(V *E, V v_1159, V i_1160);
static V w192(V *E, int n, const V *A);
static V b191(V a_1154, V b_1155, V k_1156);
static V w191(V *E, int n, const V *A);
static float b177(float k_1073);
static V w177(V *E, int n, const V *A);
static float b190(V q_1153);
static V w190(V *E, int n, const V *A);
static V b193(V M_1161, float t_1162, V D_1163, V carry_1164);
static V w193(V *E, int n, const V *A);
static V b194(V D_1182);
static V w194(V *E, int n, const V *A);
static V b195(V D_1183);
static V w195(V *E, int n, const V *A);
static V b197(V *E, V a_1186);
static V w197(V *E, int n, const V *A);
static V b199(V v_1190);
static V w199(V *E, int n, const V *A);
static V b198(V *E, V M_1188, V then_1189);
static V w198(V *E, int n, const V *A);
static V b201(V *E, V s_1194, V i_1195);
static V w201(V *E, int n, const V *A);
static bool b202(V s_1198);
static V w202(V *E, int n, const V *A);
static V b215(V r_1261, V u_1262, V or_1263);
static V w215(V *E, int n, const V *A);
static V b214(V q_1256, V D_1257);
static V w214(V *E, int n, const V *A);
static V b218(V a_1270, V F_1271, float x_1272, float y_1273, float z_1274, float k_1275);
static V w218(V *E, int n, const V *A);
static V b216(V F_1264, V v_1265, float k_1266);
static V w216(V *E, int n, const V *A);
static V b219(V a_1281, V b_1282);
static V w219(V *E, int n, const V *A);
static V b220(V u_1284, V a_1285, V was_1286, V most_1287);
static V w220(V *E, int n, const V *A);
static V b221(V s_1289);
static V w221(V *E, int n, const V *A);
static V b223();
static V w223(V *E, int n, const V *A);
static V b222(V s_1301, V f_1302, V F_1303, V D_1304);
static V w222(V *E, int n, const V *A);
static V b224(V H_1362, V f_1363, V q_1364);
static V w224(V *E, int n, const V *A);
static V b225(V B_1389, V G0_1390);
static V w225(V *E, int n, const V *A);
static V b217(V B_1267);
static V w217(V *E, int n, const V *A);
static V b200(V *E);
static V w200(V *E, int n, const V *A);
static V b203(V *E, V p_1199);
static V w203(V *E, int n, const V *A);
static V b204(V *E, V p_1205);
static V w204(V *E, int n, const V *A);
static V b205(V *E);
static V w205(V *E, int n, const V *A);
static V b210(V *E, V v_1231, V i_1232);
static V w210(V *E, int n, const V *A);
static V b211(V v_1233);
static V w211(V *E, int n, const V *A);
static V b212();
static V w212(V *E, int n, const V *A);
static V b213(V a_1234);
static V w213(V *E, int n, const V *A);
static V b208(V a_1207, V b_1208, float l_1209, V both_1210);
static V w208(V *E, int n, const V *A);
static V b209(V B_1216);
static V w209(V *E, int n, const V *A);
static V b206(V *E, V dt_1206);
static V w206(V *E, int n, const V *A);
static V b207(V *E);
static V w207(V *E, int n, const V *A);
static V b196(V av_1184);
static V w196(V *E, int n, const V *A);
static V b227(V *E);
static V w227(V *E, int n, const V *A);
static V b228(V *E);
static V w228(V *E, int n, const V *A);
static V b226(V B_1399, V av_1400);
static V w226(V *E, int n, const V *A);
static V b230();
static V w230(V *E, int n, const V *A);
static V b229(V av_1406, V move_1407, float t_1408, V show_1409);
static V w229(V *E, int n, const V *A);
static V b184(V a_1087, V b_1088);
static V w184(V *E, int n, const V *A);
static V b186(V D_1097);
static V w186(V *E, int n, const V *A);
static void s231(void);
static V b243(V p_1709, V w_1710, V c_1711, V close_1712);
static V w243(V *E, int n, const V *A);
static V b244(V p_1714, V c_1715, V round_1716);
static V w244(V *E, int n, const V *A);
static V b245(V x_1718, V y_1719, V r_1720, V c_1721);
static V w245(V *E, int n, const V *A);
static V b246(V x_1722, V y_1723, V a_1724, V b_1725, V turn_1726, V c_1727);
static V w246(V *E, int n, const V *A);
static V b254(V *E, V v_1788);
static V w254(V *E, int n, const V *A);
static V b242(V p_1708);
static V w242(V *E, int n, const V *A);
static V b255(V *E, float x_1789, float y_1790);
static V w255(V *E, int n, const V *A);
static V b256(V *E, float x_1791, float y_1792, float z_1793);
static V w256(V *E, int n, const V *A);
static V b257(V *E, V x_1794, V y_1795, V z_1796);
static V w257(V *E, int n, const V *A);
static V b253(V B_1767);
static V w253(V *E, int n, const V *A);
static V b258(V H_1799, V x_1800, V y_1801, float size_1802, V fn_1803, V z_1804);
static V w258(V *E, int n, const V *A);
static V b260(V *E, V q_1834);
static V w260(V *E, int n, const V *A);
static V b261(V q_1836);
static V w261(V *E, int n, const V *A);
static float b262(V *E, float a_1838);
static V w262(V *E, int n, const V *A);
static V b263(V *E, V q_1839);
static V w263(V *E, int n, const V *A);
static V b259(V H_1810, V height_1811, float fat_1812, V c_1813, V under_1814);
static V w259(V *E, int n, const V *A);
static V b265(V *E, V p_2882);
static V w265(V *E, int n, const V *A);
static V b266(V __1852, V i_1853);
static V w266(V *E, int n, const V *A);
static V b267(V *E, V e_1854);
static V w267(V *E, int n, const V *A);
static V b264(V H_1844, V list_1845, V c_1846);
static V w264(V *E, int n, const V *A);
static V b277(float v_1890);
static V w277(V *E, int n, const V *A);
static V b278(float v_1891);
static V w278(V *E, int n, const V *A);
static V b280(V *E, V at_1905, V n_1906, float step_1907, float w_1908, V more_1909);
static V w280(V *E, int n, const V *A);
static V b281(V a_1910, V y_1911, float r_1912);
static V w281(V *E, int n, const V *A);
static V b279(V av_1892, V D_1893);
static V w279(V *E, int n, const V *A);
static float b283(V *E, V j_1951);
static V w283(V *E, int n, const V *A);
static V b235(V *E, V i_1690);
static V w235(V *E, int n, const V *A);
static V b234(V h_1689);
static V w234(V *E, int n, const V *A);
static V b237(V *E, V v_1696, V i_1697);
static V w237(V *E, int n, const V *A);
V js_tint(V, V, V);
static V b236(V a_1691, V b_1692, V k_1693);
static V w236(V *E, int n, const V *A);
V js_lum(V);
static float b238(V h_1698);
static V w238(V *E, int n, const V *A);
static V b239(V h_1702, V k_1703);
static V w239(V *E, int n, const V *A);
static V b282(V s_1936, V c_1937);
static V w282(V *E, int n, const V *A);
static float b285(V *E, V j_1971);
static V w285(V *E, int n, const V *A);
static float b286(V *E, V j_1975);
static V w286(V *E, int n, const V *A);
static V b284(V tips_1958, V base_1959, float bend_1960);
static V w284(V *E, int n, const V *A);
static V b288(V *E, V v_1988);
static V w288(V *E, int n, const V *A);
static V b289(V *E, V t_2043);
static V w289(V *E, int n, const V *A);
static V b290(V *E, V t_2044);
static V w290(V *E, int n, const V *A);
static V b291(V *E, V t_2047, V i_2048);
static V w291(V *E, int n, const V *A);
static V b292(V *E, V t_2050);
static V w292(V *E, int n, const V *A);
static V b293(V *E, V t_2051, V i_2052);
static V w293(V *E, int n, const V *A);
static V b294(V *E, V t_2053);
static V w294(V *E, int n, const V *A);
static V b295(V *E, V t_2057);
static V w295(V *E, int n, const V *A);
static V b269(V a_1874, V b_1875);
static V w269(V *E, int n, const V *A);
static V b268(V p_1861, float n_1862);
static V w268(V *E, int n, const V *A);
static V b287(V B_1976, V H_1977, V back_1978);
static V w287(V *E, int n, const V *A);
static V b298(V c_2064, V w_2065, V p_2922);
static V w298(V *E, int n, const V *A);
static V b300(float r_2073);
static V w300(V *E, int n, const V *A);
static V b240(V h_1704);
static V w240(V *E, int n, const V *A);
static V b299(float r_2068, float k_2069);
static V w299(V *E, int n, const V *A);
static V b301(V kind_2074, V m_2075, V c_2076, V skin_2077, float shut_2078, V look_2079);
static V w301(V *E, int n, const V *A);
static V b302(V kind_2094, V m_2095, V c_2096);
static V w302(V *E, int n, const V *A);
static V b303(V kind_2098, V c_2099, V dark_2100);
static V w303(V *E, int n, const V *A);
static V b305(V *E, V w_2108, float h_2109, V y_2110, V teeth_2111);
static V w305(V *E, int n, const V *A);
static V b304(V kind_2101, V c_2102, V ink_2103, float open_2104);
static V w304(V *E, int n, const V *A);
static V b270(float a_1876, V l_1877);
static V w270(V *E, int n, const V *A);
static V b308(V *E, V a_2123);
static V w308(V *E, int n, const V *A);
static V b307(V top_2121, V side_2122);
static V w307(V *E, int n, const V *A);
static V b309(V *E);
static V w309(V *E, int n, const V *A);
static V b310(V *E, V t_2127);
static V w310(V *E, int n, const V *A);
static V b311(V *E);
static V w311(V *E, int n, const V *A);
static V b312(V *E);
static V w312(V *E, int n, const V *A);
static V b313(V *E);
static V w313(V *E, int n, const V *A);
static V b314(V *E, V p_2958);
static V w314(V *E, int n, const V *A);
static V b315(V *E, V q_2136);
static V w315(V *E, int n, const V *A);
static V b306(V B_2114, V H_2115, V L_2116);
static V w306(V *E, int n, const V *A);
static V b316(V B_2137, V H_2138, float m_2139, V near_2140);
static V w316(V *E, int n, const V *A);
static V b318(V *E);
static V w318(V *E, int n, const V *A);
static V b319(V *E, V p_2959);
static V w319(V *E, int n, const V *A);
static bool b320(V q_2166);
static V w320(V *E, int n, const V *A);
static V b321(V *E, V q_2167);
static V w321(V *E, int n, const V *A);
static V b322(V *E);
static V w322(V *E, int n, const V *A);
static V b317(V B_2148, V H_2149);
static V w317(V *E, int n, const V *A);
static V b324(V *E);
static V w324(V *E, int n, const V *A);
static V b323(V B_2176, V H_2177, V skin_2178);
static V w323(V *E, int n, const V *A);
static V b326(V *E, V b_2193);
static V w326(V *E, int n, const V *A);
static V b327(V *E, V b_2194);
static V w327(V *E, int n, const V *A);
static V b329(V *E);
static V w329(V *E, int n, const V *A);
static V b328(V *E, V b_2195);
static V w328(V *E, int n, const V *A);
static V b331(V *E);
static V w331(V *E, int n, const V *A);
static V b330(V *E, V b_2197);
static V w330(V *E, int n, const V *A);
static V b333(V *E);
static V w333(V *E, int n, const V *A);
static V b332(V *E, V b_2201);
static V w332(V *E, int n, const V *A);
static V b335(V *E);
static V w335(V *E, int n, const V *A);
static V b334(V *E, V b_2207);
static V w334(V *E, int n, const V *A);
static V b325(V B_2187, V L_2188);
static V w325(V *E, int n, const V *A);
static V b337(V *E, float m_2220, float x_2221, float w_2222, float h_2223, float d_2224, V col_2225, float round_2226);
static V w337(V *E, int n, const V *A);
static V b338(V *E, V p_2999);
static V w338(V *E, int n, const V *A);
static V b339(V *E, V p_3000);
static V w339(V *E, int n, const V *A);
static V b340(V *E, V t_2257);
static V w340(V *E, int n, const V *A);
static V b341(V *E, V t_2259);
static V w341(V *E, int n, const V *A);
static V b336(V B_2209, V H_2210, V back_2211);
static V w336(V *E, int n, const V *A);
static V b241(V av_1705, V id_1706, V c_1707);
static V w241(V *E, int n, const V *A);
static V b343(V *E, float k_2277, V y_2278);
static V w343(V *E, int n, const V *A);
static V b345(V *E);
static V w345(V *E, int n, const V *A);
static V b344(V *E, V y_2279, V r_2280, V z0_2281, V col_2282, V hole_2283);
static V w344(V *E, int n, const V *A);
static V b347(V *E, V p_3009);
static V w347(V *E, int n, const V *A);
static V b346(V *E, float m_2284, V col_2285);
static V w346(V *E, int n, const V *A);
static V b348(V *E, V r_2298, V y_2299, V col_2300, float w_2301);
static V w348(V *E, int n, const V *A);
static V b349(V *E, float h_2306, float r_2307);
static V w349(V *E, int n, const V *A);
static V b350(V *E, V x_2315, V i_2316);
static V w350(V *E, int n, const V *A);
static float b351(V *E);
static V w351(V *E, int n, const V *A);
static float b352(V *E, float a_2320);
static V w352(V *E, int n, const V *A);
static float b353(V *E, float a_2321);
static V w353(V *E, int n, const V *A);
static float b354(V *E, V a_2322);
static V w354(V *E, int n, const V *A);
static V b355(V *E, V t_2326);
static V w355(V *E, int n, const V *A);
static V b356(V *E, V t_2340);
static V w356(V *E, int n, const V *A);
static V b357(V q_2341, V t_2342);
static V w357(V *E, int n, const V *A);
static float b358(V a_2343, V b_2344);
static V w358(V *E, int n, const V *A);
static V b360(V *E, V q_2347);
static V w360(V *E, int n, const V *A);
static V b359(V *E, V p_3016);
static V w359(V *E, int n, const V *A);
static V b361(V *E);
static V w361(V *E, int n, const V *A);
static V b362(V *E, V t_2362);
static V w362(V *E, int n, const V *A);
static V b363(V *E, V t_2382);
static V w363(V *E, int n, const V *A);
static V b364(V *E, V t_2386);
static V w364(V *E, int n, const V *A);
static V b249(V *E, V j_1748);
static V w249(V *E, int n, const V *A);
static V b248(V a_1741, V e_1742, V b_1743, float n_1744, float k_1745);
static V w248(V *E, int n, const V *A);
static V b365(V a_2388);
static V w365(V *E, int n, const V *A);
static V b366(V *E, V p_3056);
static V w366(V *E, int n, const V *A);
static V b342(V B_2260, V H_2261, V back_2262);
static V w342(V *E, int n, const V *A);
static float b368(V *E, float v_2415);
static V w368(V *E, int n, const V *A);
static V b369(V *E, V v_2416);
static V w369(V *E, int n, const V *A);
static V b370(V *E, V v_2417);
static V w370(V *E, int n, const V *A);
static V b371(V *E, float v_2422);
static V w371(V *E, int n, const V *A);
static V b372(V *E, V v_2423, V a_2424, V more_2425);
static V w372(V *E, int n, const V *A);
static V b373(V *E, V v_2431, float n_2432, V more_2433);
static V w373(V *E, int n, const V *A);
static V b367(V B_2400);
static V w367(V *E, int n, const V *A);
static float b376(V a_2449, V b_2450);
static V w376(V *E, int n, const V *A);
static float b377(V o_2451, V a_2452, V b_2453);
static V w377(V *E, int n, const V *A);
static V b375(V p_2446);
static V w375(V *E, int n, const V *A);
static V b379(V *E, V v_2468);
static V w379(V *E, int n, const V *A);
static V b378(V T_2457, V v0_2458, V v1_2459, float more_2460, V c_2461, float round_2462);
static V w378(V *E, int n, const V *A);
static V b381(V *E, V c_2493);
static V w381(V *E, int n, const V *A);
static V b386(V *E, V c_2540);
static V w386(V *E, int n, const V *A);
static V b252(V *E, V v_1764, V j_1765);
static V w252(V *E, int n, const V *A);
static V b251(V *E, float t_1761);
static V w251(V *E, int n, const V *A);
static V b250(V p_1755, V a_1756, V b_1757);
static V w250(V *E, int n, const V *A);
static V b387(V p_2545);
static V w387(V *E, int n, const V *A);
static V b385(V *E, V b_2528);
static V w385(V *E, int n, const V *A);
static V b384(V B_2513, V m_2514, V L_2515, V far_2516, V over_2517);
static V w384(V *E, int n, const V *A);
static V b383(V *E, V v_2509);
static V w383(V *E, int n, const V *A);
static V b382(V *E, V b_2494);
static V w382(V *E, int n, const V *A);
static V b380(V B_2483, V m_2484, V L_2485, V far_2486);
static V w380(V *E, int n, const V *A);
static V b389(V *E, V x0_2580, V y0_2581, V x1_2582, V y1_2583, V w_2584, V col_2585);
static V w389(V *E, int n, const V *A);
static V b390(V *E, V x_2586, V w_2587, V col_2588);
static V w390(V *E, int n, const V *A);
static V b388(V B_2555, V m_2556, V far_2557);
static V w388(V *E, int n, const V *A);
static V b392(V *E, V c_2616);
static V w392(V *E, int n, const V *A);
static V b393(V *E, V b_2617);
static V w393(V *E, int n, const V *A);
static V b394(V *E, V b_2618);
static V w394(V *E, int n, const V *A);
static V b374(V c_2445);
static V w374(V *E, int n, const V *A);
static V b395(V *E, V b_2619);
static V w395(V *E, int n, const V *A);
static V b396(V *E, V b_2635);
static V w396(V *E, int n, const V *A);
static V b391(V B_2605, V m_2606, V L_2607, V far_2608);
static V w391(V *E, int n, const V *A);
static V b398(V *E, V b_2642);
static V w398(V *E, int n, const V *A);
static V b400(V *E, V v_2656, V a_2657, V k_2658);
static V w400(V *E, int n, const V *A);
static V b401(V *E, V v_2660, float w_2661, V col_2662);
static V w401(V *E, int n, const V *A);
static V b402(V *E, V v_2667, V a_2668);
static V w402(V *E, int n, const V *A);
static V b403(V *E, V v_2676);
static V w403(V *E, int n, const V *A);
static V b404(V *E, float d_2686, V w_2687, V col_2688);
static V w404(V *E, int n, const V *A);
static V b399(V *E, V b_2644);
static V w399(V *E, int n, const V *A);
static V b397(V B_2636, V L_2637, V T_2638);
static V w397(V *E, int n, const V *A);
static V b406(V s_2720, V p_2721);
static V w406(V *E, int n, const V *A);
static V b407(V s_2722, V p_2723);
static V w407(V *E, int n, const V *A);
static V b405(V B_2712);
static V w405(V *E, int n, const V *A);
static bool b410(V s_2732);
static V w410(V *E, int n, const V *A);
static V b409(V B_2728);
static V w409(V *E, int n, const V *A);
static V b408(V b_2726, V i_2727);
static V w408(V *E, int n, const V *A);
static V b413(V *E, V v_2751);
static V w413(V *E, int n, const V *A);
static V b414(V *E, V v_2752, V fn_2753);
static V w414(V *E, int n, const V *A);
static V b415(V *E);
static V w415(V *E, int n, const V *A);
static V b416(V *E);
static V w416(V *E, int n, const V *A);
static V b417(V *E, V v0_2756, V v1_2757, float n_2758, float w_2759, V col_2760);
static V w417(V *E, int n, const V *A);
static V b418(V *E);
static V w418(V *E, int n, const V *A);
static V b419(V *E, V q_2773, float i_2774);
static V w419(V *E, int n, const V *A);
static V b420(V *E);
static V w420(V *E, int n, const V *A);
static V b412(V *E, V b_2740);
static V w412(V *E, int n, const V *A);
static V b411(V B_2737, V L_2738, V T_2739);
static V w411(V *E, int n, const V *A);
static V b422(V *E, float k_2791);
static V w422(V *E, int n, const V *A);
static V b423(V *E, V k_2792, V fn_2793);
static V w423(V *E, int n, const V *A);
static bool b424(V v_2799);
static V w424(V *E, int n, const V *A);
static V b425(V *E);
static V w425(V *E, int n, const V *A);
static V b426(V *E);
static V w426(V *E, int n, const V *A);
static V b427(V *E);
static V w427(V *E, int n, const V *A);
static V b428(V *E);
static V w428(V *E, int n, const V *A);
static V b429(V *E);
static V w429(V *E, int n, const V *A);
static V b421(V B_2777);
static V w421(V *E, int n, const V *A);
static V b431(V *E, V part_2829, V fn_2830);
static V w431(V *E, int n, const V *A);
static bool b432(V *E, V m_2831);
static V w432(V *E, int n, const V *A);
static bool b433(V *E, V m_2832);
static V w433(V *E, int n, const V *A);
static bool b434(V *E, V m_2833);
static V w434(V *E, int n, const V *A);
static V b297(V *E, V s_2062, float i_2063);
static V w297(V *E, int n, const V *A);
static V b296(V B_2059, V front_2060);
static V w296(V *E, int n, const V *A);
static V b436(V b_2836);
static V w436(V *E, int n, const V *A);
static V b435(V *E);
static V w435(V *E, int n, const V *A);
static V b439(V *E, V s_2838);
static V w439(V *E, int n, const V *A);
static V b438(V b_2837);
static V w438(V *E, int n, const V *A);
static V b437(V *E);
static V w437(V *E, int n, const V *A);
static V b441(V *E, V b_2840);
static V w441(V *E, int n, const V *A);
static V b442(V *E, V b_2841);
static V w442(V *E, int n, const V *A);
static V b443(V *E, V b_2842);
static V w443(V *E, int n, const V *A);
static V b444(V *E, V b_2844);
static V w444(V *E, int n, const V *A);
static V b445(V *E, V b_2847);
static V w445(V *E, int n, const V *A);
static V b446(V *E, V b_2849);
static V w446(V *E, int n, const V *A);
static V b447(V *E, V b_2850);
static V w447(V *E, int n, const V *A);
static V b448(V b_2851);
static V w448(V *E, int n, const V *A);
static V b449(V b_2852);
static V w449(V *E, int n, const V *A);
static V b450(V *E, V b_2853);
static V w450(V *E, int n, const V *A);
static V b451(V *E, V b_2854);
static V w451(V *E, int n, const V *A);
static V b440(V *E);
static V w440(V *E, int n, const V *A);
static V b452(V b_2857);
static V w452(V *E, int n, const V *A);
static V b453(V b_2858);
static V w453(V *E, int n, const V *A);
static V b430(V ctx_2806, V B_2807, V cam_2808, V slide_2809);
static V w430(V *E, int n, const V *A);
static V b454(V B_2862, V view_2863, float R_2864, float cx_2865, V cy_2866, float follow_2867);
static V w454(V *E, int n, const V *A);
static V b247(V a_1728, V b_1729, V c_1730, V d_1731, float n_1732);
static V w247(V *E, int n, const V *A);
static V b272(V *E, V a_1885);
static V w272(V *E, int n, const V *A);
static V b271(V p_3314);
static V w271(V *E, int n, const V *A);
static V b273(V a_1886);
static V w273(V *E, int n, const V *A);
static V b274(V a_1887);
static V w274(V *E, int n, const V *A);
static V b275(V a_1888);
static V w275(V *E, int n, const V *A);
static V b276(V a_1889);
static V w276(V *E, int n, const V *A);
static void s455(void);
static V b464(V *E, V B_3347, V dt_3348, V at_3349);
static V w464(V *E, int n, const V *A);
static V b463();
static V w463(V *E, int n, const V *A);
static V b465(V av_3352, V on_3353);
static V w465(V *E, int n, const V *A);
static V b468(V *E, V g_3368, V x_3369, V y_3370, V r_3371, V lx_3372, V ly_3373);
static V w468(V *E, int n, const V *A);
static V b469(V *E, V dt_3374);
static V w469(V *E, int n, const V *A);
static V b470(V *E, V g_3375, V r_3376, V eye_3377, V lx_3378, V ly_3379);
static V w470(V *E, int n, const V *A);
static V b471(V *E, V g_3380, V x_3381, V y_3382, float k_3383, V p_3384);
static V w471(V *E, int n, const V *A);
static V b467(V FACE_3364);
static V w467(V *E, int n, const V *A);
static V b473(V *E, V g_3393, V x_3394, V y_3395, V r_3396);
static V w473(V *E, int n, const V *A);
static V b474(V *E, V dt_3397);
static V w474(V *E, int n, const V *A);
static V b475(V *E, V g_3398, V r_3399, V eye_3400, V lx_3401, V ly_3402);
static V w475(V *E, int n, const V *A);
static V b476(V *E, V g_3403, V x_3404, V y_3405, float k_3406, V p_3407);
static V w476(V *E, int n, const V *A);
static V b472(V B_3389);
static V w472(V *E, int n, const V *A);
static float b458(float n_3341);
static V w458(V *E, int n, const V *A);
static V b461(V *E);
static V w461(V *E, int n, const V *A);
static V b460(V *E);
static V w460(V *E, int n, const V *A);
static V b459(V m_3342);
static V w459(V *E, int n, const V *A);
static V b462(V B_3343, V m_3344);
static V w462(V *E, int n, const V *A);
static int b466(V av_3360);
static V w466(V *E, int n, const V *A);
static bool b477(V minute_3408, float second_3409);
static V w477(V *E, int n, const V *A);
static V b481(V *E, V av_3433);
static V w481(V *E, int n, const V *A);
static V b482(V *E);
static V w482(V *E, int n, const V *A);
static V b483(V *E);
static V w483(V *E, int n, const V *A);
static V b484(V *E);
static V w484(V *E, int n, const V *A);
static bool b479(V m_3431);
static V w479(V *E, int n, const V *A);
static bool b480(V m_3432);
static V w480(V *E, int n, const V *A);
static V b485(V *E, V dt_3440);
static V w485(V *E, int n, const V *A);
static V b487(V *E, V c_3449);
static V w487(V *E, int n, const V *A);
static V b486(V *E, V g_3444, V y_3445, V k_3446);
static V w486(V *E, int n, const V *A);
static bool b488(V *E);
static V w488(V *E, int n, const V *A);
static V b478(V opt_3410);
static V w478(V *E, int n, const V *A);
static void s489(void);
static V b501(V *E, V way_3563);
static V w501(V *E, int n, const V *A);
static V b502(V *E, V av_3565);
static V w502(V *E, int n, const V *A);
static V b503(V *E, V way_3566);
static V w503(V *E, int n, const V *A);
static V b504(V *E, V i_3568);
static V w504(V *E, int n, const V *A);
static V b506(V *E, V i_3571, V a_3572);
static V w506(V *E, int n, const V *A);
static bool b508(V p_3575);
static V w508(V *E, int n, const V *A);
static V b509(V *E);
static V w509(V *E, int n, const V *A);
static V b507(V *E);
static V w507(V *E, int n, const V *A);
static V b510(V *E, V i_3576);
static V w510(V *E, int n, const V *A);
static V b511(V *E, V p_3577);
static V w511(V *E, int n, const V *A);
static float b513(V *E, V s_3580);
static V w513(V *E, int n, const V *A);
static V b512(V *E);
static V w512(V *E, int n, const V *A);
static V b521(V *E);
static V w521(V *E, int n, const V *A);
static V b522(V *E, V p_3584);
static V w522(V *E, int n, const V *A);
static V b523(V *E, V p_3585);
static V w523(V *E, int n, const V *A);
static V b524(V *E);
static V w524(V *E, int n, const V *A);
static V b527(V *E);
static V w527(V *E, int n, const V *A);
static V b526(V *E, V p_3611);
static V w526(V *E, int n, const V *A);
static V b528(V *E, V k_3617);
static V w528(V *E, int n, const V *A);
static V b529(V *E, V t_3620, V x_3621, V y_3622, V px_3623, V weight_3624, V c_3625, V a_3626);
static V w529(V *E, int n, const V *A);
static V b532(V *E);
static V w532(V *E, int n, const V *A);
static V b533(V *E, V dt_3636);
static V w533(V *E, int n, const V *A);
static float b535(V *E, V i_3655, V big_3656);
static V w535(V *E, int n, const V *A);
static V b536(V *E, float i_3657);
static V w536(V *E, int n, const V *A);
static V b537(V *E, V i_3658, V x_3659);
static V w537(V *E, int n, const V *A);
static V b538(V *E, V n_3682);
static V w538(V *E, int n, const V *A);
static V b539(V *E, V l_3683);
static V w539(V *E, int n, const V *A);
static V b540(V s_3684, V v_3685);
static V w540(V *E, int n, const V *A);
static V b541(V *E, float v_3686, V i_3687);
static V w541(V *E, int n, const V *A);
static V b542(V *E, V l_3688, V i_3689);
static V w542(V *E, int n, const V *A);
static V b534(V *E, V ctx_3641);
static V w534(V *E, int n, const V *A);
static bool b493(V *E, V m_3559);
static V w493(V *E, int n, const V *A);
static V b492(V *E, V n_3558);
static V w492(V *E, int n, const V *A);
static V b494(V *E);
static V w494(V *E, int n, const V *A);
static V b495(V *E);
static V w495(V *E, int n, const V *A);
static bool b496(V *E);
static V w496(V *E, int n, const V *A);
static V b497(V *E);
static V w497(V *E, int n, const V *A);
static V b498(V *E, float i_3560);
static V w498(V *E, int n, const V *A);
static float b499(V *E, float i_3561);
static V w499(V *E, int n, const V *A);
static V b500(V *E, float i_3562);
static V w500(V *E, int n, const V *A);
static V b505(V *E, V m_3570);
static V w505(V *E, int n, const V *A);
static float b514(V *E, V i_3581);
static V w514(V *E, int n, const V *A);
static V b515(V *E, V p_3582);
static V w515(V *E, int n, const V *A);
static V b516(V *E);
static V w516(V *E, int n, const V *A);
static float b517(V *E);
static V w517(V *E, int n, const V *A);
static V b518(V *E);
static V w518(V *E, int n, const V *A);
static bool b519(V *E);
static V w519(V *E, int n, const V *A);
static V b520(V *E);
static V w520(V *E, int n, const V *A);
static V b525(V *E, V p_3609);
static V w525(V *E, int n, const V *A);
static V b530(V *E, V t_3627, V i_3628, V n_3629);
static V w530(V *E, int n, const V *A);
static V b531(V *E);
static V w531(V *E, int n, const V *A);
static V b543(V *E);
static V w543(V *E, int n, const V *A);
static V b544(V *E);
static V w544(V *E, int n, const V *A);
static V b545(V *E);
static V w545(V *E, int n, const V *A);
static V b546(V *E);
static V w546(V *E, int n, const V *A);
static V b547(V *E, V av_3703);
static V w547(V *E, int n, const V *A);
static bool b549(V *E, V s_3706);
static V w549(V *E, int n, const V *A);
static V b548(V *E, V id_3704, V a_3705);
static V w548(V *E, int n, const V *A);
static bool b551(V *E, V m_3708);
static V w551(V *E, int n, const V *A);
static V b550(V *E, V id_3707);
static V w550(V *E, int n, const V *A);
static V b552(V *E, V v_3709);
static V w552(V *E, int n, const V *A);
static V b553(V *E);
static V w553(V *E, int n, const V *A);
static V b491(V p_3710);
static V w491(V *E, int n, const V *A);
static void s554(void);
static V b557(V *E);
static V w557(V *E, int n, const V *A);
static V b558(V *E);
static V w558(V *E, int n, const V *A);
static V b559(V *E);
static V w559(V *E, int n, const V *A);
static V b560(V *E, float x_3773, float y_3774);
static V w560(V *E, int n, const V *A);
static V b562(V *E, V x_3778, float cx_3779, float cy_3780, float R_3781);
static V w562(V *E, int n, const V *A);
static V b564(V *E, V p_3784, V q_3785);
static V w564(V *E, int n, const V *A);
static V b565(V *E);
static V w565(V *E, int n, const V *A);
static V b563(V *E, V x_3782, V y_3783);
static V w563(V *E, int n, const V *A);
static bool b566(V *E, V dt_3786);
static V w566(V *E, int n, const V *A);
static V b567(V *E);
static V w567(V *E, int n, const V *A);
static V b561(V *E);
static V w561(V *E, int n, const V *A);
static V b569(V *E, V q_3790);
static V w569(V *E, int n, const V *A);
static bool b570();
static V w570(V *E, int n, const V *A);
static V b571(V *E);
static V w571(V *E, int n, const V *A);
static V b572(V *E);
static V w572(V *E, int n, const V *A);
static V b573(V *E);
static V w573(V *E, int n, const V *A);
static bool b574(V *E, V dt_3791);
static V w574(V *E, int n, const V *A);
static V b575(V *E, V x_3792, float cx_3793, float cy_3794, float R_3795);
static V w575(V *E, int n, const V *A);
static V b576();
static V w576(V *E, int n, const V *A);
static V b577(V *E);
static V w577(V *E, int n, const V *A);
static V b568(V *E);
static V w568(V *E, int n, const V *A);
static bool b578(V *E);
static V w578(V *E, int n, const V *A);
static V b579(V *E);
static V w579(V *E, int n, const V *A);
static V b580(V *E);
static V w580(V *E, int n, const V *A);
static V b581(V *E);
static V w581(V *E, int n, const V *A);
static V b556(V api_3762);
static V w556(V *E, int n, const V *A);
static void s582(void);
/* the script avatar-shared.js */
static void s2(void) {
set(js_global("window"), W[6], js_objlit(KT[0], Vs({ S(W[0]), S(W[1]), S(W[2]) }), 3), &C[0]);
set(js_global("window"), W[52], js_objlit(KT[6], Vs({ js_objlit(KT[5], Vs({ js_objlit(KT[4], Vs({ S(W[7]), js_arr(nullptr, 0), js_objlit(KT[3], Vs({ S(W[8]), S(W[9]), S(W[10]), S(W[11]), S(W[12]), S(W[13]), js_objlit(KT[1], Vs({ S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]) }), 9), js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[32]), S(W[33]) }), 2), js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2), js_arr(Vs({ S(W[39]), S(W[28]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2) }), 6) }), 8) }), 3) }), 1) }), 1), &C[1]);
set(js_global("window"), W[200], js_objlit(KT[39], Vs({ js_objlit(KT[7], Vs({ N((-0.86f)), N(0.122f), N(0.072f), N(0.52f), N(0.115f), N((-0.725f)), N(0.076f), N(1.82f), N((-2.455f)), N(0.595f), N(0.146f), N(0.074f), N((-0.76f)), js_arr(Vs({ N((-0.27f)), N(0.33f) }), 2), N(0.2f), N((float)(360)), N(0.5f), js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2), N(0.07f), N(0.068f), N(0.2f), N(1.8f) }), 22), js_objlit(KT[27], Vs({ N((float)(15)), N((float)(45)), N((float)(13)), N((float)(54)), N(1.2f), N(0.0667f), N(0.45f), N(0.42f), js_objlit(KT[8], Vs({ N(2.3f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[9], Vs({ N(2.9f), N(1.45f), N((float)(1)) }), 3), js_objlit(KT[10], Vs({ N((-1.5f)), N((-1.6f)), N(0.72f), N(0.82f), N(0.26f), N(0.1f), N(0.27f), N(0.75f), N(0.55f), N(0.35f), N(0.15f) }), 11), js_objlit(KT[11], Vs({ js_arr(Vs({ N(0.1f), N(0.5f), N(0.92f) }), 3), js_arr(Vs({ N(0.2f), N(0.26f), N(0.31f) }), 3), js_arr(Vs({ N(0.16f), N(0.19f), N(0.21f) }), 3), js_arr(Vs({ N(0.06f), N(0.032f) }), 2), js_arr(Vs({ N(0.72f), N((float)(1)) }), 2), N(0.1f) }), 6), js_objlit(KT[12], Vs({ N(1.06f), N(0.225f) }), 2), js_objlit(KT[13], Vs({ N(2.1f), N(2.4f), N(0.62f), N(0.18f), N(0.35f) }), 5), js_objlit(KT[14], Vs({ N((float)(0)), N((float)(0)), N(0.75f), N(0.35f), N((float)(0)) }), 5), js_objlit(KT[14], Vs({ N((-0.2f)), N((-0.2f)), N(0.3f), N(0.1f), N(0.12f) }), 5), js_objlit(KT[15], Vs({ N(0.62f), js_arr(Vs({ N((-0.35f)), N(0.35f) }), 2) }), 2), js_objlit(KT[16], Vs({ N(0.1f), N(1.3f) }), 2), js_objlit(KT[23], Vs({ js_objlit(KT[17], Vs({ N(0.35f), N(0.35f), N(0.52f), N((float)(1)), N(0.35f), N(0.13f) }), 6), js_objlit(KT[18], Vs({ N(0.75f), N((-0.86f)), N(0.1f), N(0.5f), N(0.5f), N((-0.1f)), N(0.45f) }), 7), js_objlit(KT[19], Vs({ N((-0.54f)), N(0.38f), N(0.3f), N(0.3f), N(1.15f), N((float)(1)), N(0.5f) }), 7), js_objlit(KT[20], Vs({ N(0.2f), N(0.2f), N(0.5f), N(0.36f), N(0.21f), N(0.8f), N((-0.55f)) }), 7), js_objlit(KT[21], Vs({ N(0.1f), N(0.1f), N(0.7f), N((float)(0)) }), 4), js_objlit(KT[22], Vs({ N((-0.25f)), N(0.55f), N((-0.32f)), N(0.4f), N(0.22f), N((float)(0)), N(0.32f), N(0.1f) }), 8) }), 6), js_objlit(KT[25], Vs({ js_arr(Vs({ js_arr(Vs({ N(0.6f), js_objlit(KT[24], Vs({ N(0.95f), N((float)(1)) }), 2) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[24], Vs({ N(0.5f), N((float)(0)) }), 2) }), 2) }), 2), js_arr(Vs({ N((float)(5000)), N((float)(12000)) }), 2), js_arr(Vs({ N((float)(1800)), N((float)(3500)) }), 2), N((float)(5)) }), 4), N((float)(11)), N((float)(20)), js_objlit(KT[26], Vs({ N((float)(56)), N((float)(58)), N((float)(44)), N((float)(11)), N((float)(46)), N(5.3f), N((float)(26)), N((float)(7)), N((float)(14)), N(1.5f), N((float)(3)), N(0.35f), N((float)(8)), N((float)(2600)), N((float)(6)) }), 15) }), 23), js_objlit(KT[28], Vs({ N((-1.25f)), N(0.12f), N(0.8f), N(1.02f), js_arr(Vs({ N(0.08f), N(0.19f) }), 2), N(0.87f), N(0.8f), N((float)(160)), N((float)(200)), N((float)(1500)), N((float)(280)) }), 11), js_objlit(KT[36], Vs({ js_arr(Vs({ S(W[156]), S(W[157]), S(W[158]), S(W[159]), S(W[160]) }), 5), js_objlit(KT[29], Vs({ N((-2.4f)), N(0.1f), js_arr(Vs({ NUL_(), NUL_(), N(0.17f), N(1.52f), N(1.55f), N(1.6f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.6f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(1.63f), N(1.65f), N(1.68f), N(1.7f), N(1.73f), N(1.73f), N(1.75f), N(1.75f), N(1.75f), N(1.73f), N(1.73f), N(1.7f), N(1.68f), N(1.65f), N(1.63f), N(1.57f), N(1.55f), N(1.5f), NUL_(), NUL_(), NUL_() }), 49), js_arr(Vs({ NUL_(), NUL_(), N(0.8f), N(0.72f), N(0.68f), N(0.72f), N(1.07f), N((float)(1)), N(0.93f), N(0.95f), N(1.18f), N(1.13f), N((float)(1)), N((float)(1)), N(0.97f), N(0.95f), N(0.93f), N(0.85f), N(0.8f), N(0.7f), N(0.57f), N(0.42f), NUL_(), NUL_(), NUL_(), NUL_(), N(0.17f), N(0.47f), N(0.63f), N(0.72f), N(0.82f), N(0.88f), N(0.93f), N(0.95f), N(0.97f), N((float)(1)), N((float)(1)), N(1.18f), N(0.97f), N(0.95f), N(0.93f), N(1.02f), N(1.1f), N(0.7f), N(0.7f), N(0.75f), N(0.78f), NUL_(), NUL_() }), 49), js_arr(Vs({ N(4.4f), N(4.35f), N(4.25f), N(4.13f), N(5.3f), N(5.25f), N(5.2f), N(5.15f), N(5.08f), N(4.97f), N(4.85f), N(4.7f), N(4.4f), N(4.45f), N(4.63f), N(4.8f), N(5.08f), N(5.78f), N(5.67f), N(5.58f), N(5.42f), N(5.2f), N(4.55f), N(4.63f), N(4.7f), N(4.78f), N(4.88f), N(4.97f), N(5.1f), N(5.22f), N(5.38f), N(5.58f), N(5.85f), N(5.7f), N(4.53f), N(4.58f), N(4.63f), N(4.67f), N(4.72f), N(4.8f), N(4.85f), N(4.92f), N(5.03f), N(5.1f), N(5.2f), N(5.33f), N(5.45f), N(4.15f), N(4.17f) }), 49), js_arr(Vs({ N(3.67f), N(3.75f), N(3.83f), N(3.9f), N(3.95f), N(4.03f), N(4.08f), N(4.13f), N(4.17f), N(4.2f), N(4.25f), N(4.28f), N(4.33f), N(4.35f), N(4.38f), N(4.4f), N(4.42f), N(4.45f), N(4.45f), N(4.47f), N(4.47f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.5f), N(4.47f), N(4.47f), N(4.45f), N(4.42f), N(4.4f), N(4.4f), N(4.38f), N(4.35f), N(4.3f), N(4.28f), N(4.25f), N(4.2f), N(4.15f), N(4.1f), N(4.05f), N((float)(4)), N(3.95f), N(3.88f), N(3.83f), N(3.73f), N(3.65f) }), 49), js_arr(Vs({ N(1.55f), N(1.65f), N(1.75f), N(1.85f), N(1.93f), N((float)(2)), N(2.05f), N(2.1f), N(2.15f), N(2.2f), N(2.25f), N(2.28f), N(2.33f), N(2.35f), N(2.38f), N(2.4f), N(2.42f), N(2.45f), N(2.45f), N(2.48f), N(2.48f), N(2.5f), N(2.55f), N(2.65f), N(2.67f), N(2.63f), N(2.5f), N(2.5f), N(2.48f), N(2.48f), N(2.45f), N(2.45f), N(2.42f), N(2.4f), N(2.38f), N(2.35f), N(2.3f), N(2.28f), N(2.22f), N(2.2f), N(2.15f), N(2.1f), N(2.05f), N(1.97f), N(1.9f), N(1.82f), N(1.72f), N(1.62f), N(1.5f) }), 49) }), 7), N((float)(21)), N(0.17f), N((float)(126)), N(0.5f), N(4.52f), N(5.95f), N(0.95f), N(0.24f), js_objlit(KT[30], Vs({ N(3.5f), N(2.8f), N(1.95f), N(1.55f), N(2.7f), N(2.95f), N(0.5f) }), 7), js_objlit(KT[31], Vs({ N(3.05f), N(0.22f), N(2.55f), N(2.4f) }), 4), js_objlit(KT[32], Vs({ N(4.56f), N(3.9f), N(3.1f), N(3.62f) }), 4), js_arr(Vs({ js_objlit(KT[33], Vs({ S(W[156]), S(W[165]), S(W[166]), S(W[167]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N(0.06f), N(0.42f) }), 2), js_arr(Vs({ N(0.1058f), N(0.4018f) }), 2), js_arr(Vs({ N(0.1531f), N(0.378f) }), 2), js_arr(Vs({ N(0.2019f), N(0.3495f) }), 2), js_arr(Vs({ N(0.2519f), N(0.3174f) }), 2), js_arr(Vs({ N(0.3029f), N(0.2826f) }), 2), js_arr(Vs({ N(0.355f), N(0.2462f) }), 2), js_arr(Vs({ N(0.4079f), N(0.2092f) }), 2), js_arr(Vs({ N(0.4615f), N(0.1726f) }), 2), js_arr(Vs({ N(0.5156f), N(0.1373f) }), 2), js_arr(Vs({ N(0.5702f), N(0.1045f) }), 2), js_arr(Vs({ N(0.625f), N(0.075f) }), 2), js_arr(Vs({ N(0.68f), N(0.05f) }), 2), js_arr(Vs({ N(0.7235f), N(0.036f) }), 2), js_arr(Vs({ N(0.7639f), N(0.0287f) }), 2), js_arr(Vs({ N(0.8011f), N(0.0277f) }), 2), js_arr(Vs({ N(0.8348f), N(0.0326f) }), 2), js_arr(Vs({ N(0.8649f), N(0.0431f) }), 2), js_arr(Vs({ N(0.8912f), N(0.0587f) }), 2), js_arr(Vs({ N(0.9136f), N(0.0792f) }), 2), js_arr(Vs({ N(0.9319f), N(0.1041f) }), 2), js_arr(Vs({ N(0.9458f), N(0.133f) }), 2), js_arr(Vs({ N(0.9552f), N(0.1655f) }), 2), js_arr(Vs({ N(0.96f), N(0.2013f) }), 2), js_arr(Vs({ N(0.96f), N(0.24f) }), 2), js_arr(Vs({ N(0.9554f), N(0.2796f) }), 2), js_arr(Vs({ N(0.9517f), N(0.3185f) }), 2), js_arr(Vs({ N(0.9489f), N(0.3569f) }), 2), js_arr(Vs({ N(0.947f), N(0.3948f) }), 2), js_arr(Vs({ N(0.9461f), N(0.4325f) }), 2), js_arr(Vs({ N(0.9462f), N(0.47f) }), 2), js_arr(Vs({ N(0.9474f), N(0.5075f) }), 2), js_arr(Vs({ N(0.9496f), N(0.5452f) }), 2), js_arr(Vs({ N(0.953f), N(0.5831f) }), 2), js_arr(Vs({ N(0.9575f), N(0.6215f) }), 2), js_arr(Vs({ N(0.9631f), N(0.6604f) }), 2), js_arr(Vs({ N(0.97f), N(0.7f) }), 2), js_arr(Vs({ N(0.9721f), N(0.7406f) }), 2), js_arr(Vs({ N(0.9687f), N(0.7772f) }), 2), js_arr(Vs({ N(0.96f), N(0.8097f) }), 2), js_arr(Vs({ N(0.9463f), N(0.8378f) }), 2), js_arr(Vs({ N(0.9279f), N(0.8613f) }), 2), js_arr(Vs({ N(0.905f), N(0.88f) }), 2), js_arr(Vs({ N(0.878f), N(0.8937f) }), 2), js_arr(Vs({ N(0.847f), N(0.9022f) }), 2), js_arr(Vs({ N(0.8125f), N(0.9053f) }), 2), js_arr(Vs({ N(0.7746f), N(0.9028f) }), 2), js_arr(Vs({ N(0.7337f), N(0.8944f) }), 2), js_arr(Vs({ N(0.69f), N(0.88f) }), 2), js_arr(Vs({ N(0.6327f), N(0.8534f) }), 2), js_arr(Vs({ N(0.576f), N(0.8243f) }), 2), js_arr(Vs({ N(0.5198f), N(0.7931f) }), 2), js_arr(Vs({ N(0.4644f), N(0.7607f) }), 2), js_arr(Vs({ N(0.4099f), N(0.7278f) }), 2), js_arr(Vs({ N(0.3563f), N(0.695f) }), 2), js_arr(Vs({ N(0.3037f), N(0.663f) }), 2), js_arr(Vs({ N(0.2522f), N(0.6326f) }), 2), js_arr(Vs({ N(0.202f), N(0.6044f) }), 2), js_arr(Vs({ N(0.1532f), N(0.5791f) }), 2), js_arr(Vs({ N(0.1058f), N(0.5574f) }), 2), js_arr(Vs({ N(0.06f), N(0.54f) }), 2) }), 61) }), 6), js_objlit(KT[33], Vs({ S(W[156]), S(W[165]), S(W[174]), S(W[167]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.25f) }), 2), js_arr(Vs({ N(0.0404f), N(0.2515f) }), 2), js_arr(Vs({ N(0.0768f), N(0.2559f) }), 2), js_arr(Vs({ N(0.1092f), N(0.2634f) }), 2), js_arr(Vs({ N(0.1378f), N(0.2741f) }), 2), js_arr(Vs({ N(0.1626f), N(0.2879f) }), 2), js_arr(Vs({ N(0.1837f), N(0.305f) }), 2), js_arr(Vs({ N(0.2014f), N(0.3254f) }), 2), js_arr(Vs({ N(0.2156f), N(0.3493f) }), 2), js_arr(Vs({ N(0.2264f), N(0.3766f) }), 2), js_arr(Vs({ N(0.234f), N(0.4074f) }), 2), js_arr(Vs({ N(0.2385f), N(0.4419f) }), 2), js_arr(Vs({ N(0.24f), N(0.48f) }), 2), js_arr(Vs({ N(0.2385f), N(0.5181f) }), 2), js_arr(Vs({ N(0.234f), N(0.5526f) }), 2), js_arr(Vs({ N(0.2264f), N(0.5834f) }), 2), js_arr(Vs({ N(0.2156f), N(0.6107f) }), 2), js_arr(Vs({ N(0.2014f), N(0.6346f) }), 2), js_arr(Vs({ N(0.1837f), N(0.655f) }), 2), js_arr(Vs({ N(0.1626f), N(0.6721f) }), 2), js_arr(Vs({ N(0.1378f), N(0.6859f) }), 2), js_arr(Vs({ N(0.1092f), N(0.6966f) }), 2), js_arr(Vs({ N(0.0768f), N(0.7041f) }), 2), js_arr(Vs({ N(0.0404f), N(0.7085f) }), 2), js_arr(Vs({ N((float)(0)), N(0.71f) }), 2) }), 25) }), 6), js_objlit(KT[34], Vs({ S(W[159]), S(W[165]), S(W[175]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N((-2.917f)), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.479f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.984f)), N((-1.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-1.104f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.917f)), N((-0.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.895f)), N((-1.287f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.84f)), N((-1.624f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.752f)), N((-1.926f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.631f)), N((-2.195f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.531f)), N((-2.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.417f)), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.356f)), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.28f)), N((-2.303f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.189f)), N((-2.227f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.042f)), N((-2.435f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.973f)), N((-2.65f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.876f)), N((-2.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.75f)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.703f)), N((-2.759f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.632f)), N((-2.616f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.537f)), N((-2.488f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.417f)), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.348f)), N((-2.617f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.255f)), N((-2.802f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.139f)), N((-2.93f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-1))), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N((-0.967f)), N((-2.79f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.901f)), N((-2.595f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.801f)), N((-2.415f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.667f)), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.609f)), N((-2.544f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.521f)), N((-2.781f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.401f)), N((-2.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-3.083f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.194f)), N((-2.878f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.105f)), N((-2.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.015f), N((-2.524f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.167f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.224f), N((-2.571f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.299f), N((-2.712f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.391f), N((-2.8f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-2.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.541f), N((-2.655f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.61f), N((-2.491f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.708f), N((-2.342f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-2.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.893f), N((-2.492f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-2.719f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.101f), N((-2.888f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.21f), N((-2.977f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.25f), N((float)((-3))), N((float)(0)) }), 3), js_arr(Vs({ N(1.355f), N((-2.753f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.472f), N((-2.581f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.62f), N((-2.431f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.75f), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.78f), N((-2.556f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.831f), N((-2.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.905f), N((-2.847f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(2)), N((-2.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.038f), N((-2.728f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.107f), N((-2.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.205f), N((-2.394f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-2.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.382f), N((-2.389f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.44f), N((-2.477f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.507f), N((-2.514f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-2.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.545f), N((-2.108f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.573f), N((-1.727f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.67f), N((-1.358f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((float)((-1))), N((float)(0)) }), 3), js_arr(Vs({ N(2.821f), N((-1.38f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.848f), N((-1.535f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-1.623f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.109f), N((-1.705f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.271f), N((-1.788f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.401f), N((-1.914f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.5f), N((-2.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.279f), N((-2.229f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.094f), N((-2.375f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.945f), N((-2.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.833f), N((-2.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.096f), N((-2.749f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.208f), N((-2.811f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.308f), N((-2.887f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.396f), N((-2.978f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.471f), N((-3.082f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.583f), N((-3.333f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.255f), N((-3.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.938f), N((-3.344f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.63f), N((-3.404f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.333f), N((-3.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.503f), N((-3.57f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.654f), N((-3.656f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.786f), N((-3.758f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.9f), N((-3.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.995f), N((-4.008f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-4.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.128f), N((-4.32f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.81f), N((-4.31f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.427f), N((-4.177f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.018f), N((-4.102f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.583f), N((-4.083f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.76f), N((-4.217f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.909f), N((-4.362f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.033f), N((-4.521f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.129f), N((-4.692f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.199f), N((-4.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.243f), N((-5.071f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.26f), N((-5.279f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.25f), N((-5.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.111f), N((-5.314f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.956f), N((-5.143f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.783f), N((-4.986f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.594f), N((-4.844f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.387f), N((-4.715f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.164f), N((-4.602f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.924f), N((-4.502f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.667f), N((-4.417f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.786f), N((-4.593f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.877f), N((-4.773f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.94f), N((-4.956f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.975f), N((-5.142f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.982f), N((-5.331f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.96f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.911f), N((-5.718f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.833f), N((-5.917f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.775f), N((-5.717f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.695f), N((-5.523f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.593f), N((-5.337f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.469f), N((-5.156f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.322f), N((-4.982f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.154f), N((-4.815f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.037f)), N((-4.654f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-4.5f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.225f)), N((-4.89f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.25f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.3f)), N((-5.242f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.375f)), N((-5.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.475f)), N((-5.556f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.6f)), N((-5.699f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.75f)), N((-5.833f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.72f)), N((-5.66f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.714f)), N((-5.482f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.73f)), N((-5.3f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.771f)), N((-5.115f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.835f)), N((-4.925f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.922f)), N((-4.732f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.167f)), N((-4.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.216f)), N((-4.518f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.283f)), N((-4.686f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.37f)), N((-4.837f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.475f)), N((-4.971f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.599f)), N((-5.087f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.742f)), N((-5.186f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.903f)), N((-5.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.083f)), N((-5.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((-5.208f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.938f)), N((-5.07f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.76f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.875f)), N((-4.588f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.896f)), N((-4.404f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-2))), N((float)((-4))), N((float)(0)) }), 3), js_arr(Vs({ N((-2.097f)), N((-4.144f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.205f)), N((-4.268f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.324f)), N((-4.371f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.454f)), N((-4.454f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.595f)), N((-4.517f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.747f)), N((-4.559f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.91f)), N((-4.582f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.083f)), N((-4.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.967f)), N((-4.497f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.87f)), N((-4.393f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.79f)), N((-4.273f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.729f)), N((-4.135f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.686f)), N((-3.981f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.661f)), N((-3.81f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.667f)), N((-3.417f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.877f)), N((-3.561f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.1f)), N((-3.637f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.335f)), N((-3.645f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-3.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.456f)), N((-3.527f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.344f)), N((-3.451f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.247f)), N((-3.355f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-3.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.102f)), N((-3.105f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.052f)), N((-2.951f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)((-3))), N((-2.583f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.174f)), N((-2.586f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.329f)), N((-2.546f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.466f)), N((-2.461f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.583f)), N((-2.333f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.464f)), N((-2.323f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.354f)), N((-2.292f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.255f)), N((-2.24f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.167f)), N((-2.167f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.089f)), N((-2.073f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.021f)), N((-1.958f)), N((float)(0)) }), 3) }), 204) }), 5), js_objlit(KT[34], Vs({ S(W[176]), S(W[165]), S(W[166]), S(W[167]), js_arr(Vs({ js_arr(Vs({ N(2.37f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N((-0.6f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.4f), N(3.4f), N((float)(2)) }), 3), js_arr(Vs({ N(2.37f), N(3.4f), N((float)(2)) }), 3) }), 4) }), 5), js_objlit(KT[35], Vs({ S(W[157]), S(W[94]), S(W[175]), S(W[167]), N(0.7f), js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33) }), 6), js_objlit(KT[35], Vs({ S(W[157]), S(W[94]), S(W[175]), S(W[168]), N(0.375f), js_arr(Vs({ js_arr(Vs({ N((-3.458f)), N((-0.75f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.446f)), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.393f)), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.305f)), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.182f)), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N((-3.027f)), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.844f)), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.634f)), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.401f)), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N((-2.147f)), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.874f)), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.586f)), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N((-1.285f)), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.973f)), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.653f)), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.328f)), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N((-4.312f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.328f), N((-4.299f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.653f), N((-4.257f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.973f), N((-4.187f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.285f), N((-4.09f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.586f), N((-3.965f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.874f), N((-3.812f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.147f), N((-3.631f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.401f), N((-3.422f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.634f), N((-3.185f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.844f), N((-2.921f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.027f), N((-2.629f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.182f), N((-2.309f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.305f), N((-1.961f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.393f), N((-1.585f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.446f), N((-1.181f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-0.75f)), N((float)(0)) }), 3) }), 33) }), 6), js_objlit(KT[34], Vs({ S(W[177]), S(W[165]), S(W[175]), S(W[167]), js_arr(Vs({ js_arr(Vs({ N((-4.8f)), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N((-4.8f)), N((float)(2)) }), 3), js_arr(Vs({ N(4.8f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N(0.302f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N(0.312f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N(0.341f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N(0.388f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.455f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.541f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.647f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.771f), N((float)(2)) }), 3), js_arr(Vs({ N((-4.8f)), N(0.771f), N((float)(2)) }), 3) }), 19) }), 5), js_objlit(KT[35], Vs({ S(W[160]), S(W[94]), S(W[166]), S(W[168]), N(0.21f), js_arr(Vs({ js_arr(Vs({ N(2.583f), N((-0.5f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.717f), N((-0.713f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.884f), N((-0.855f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.071f), N((-0.926f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N((-0.929f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.442f), N((-0.867f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.596f), N((-0.741f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.708f), N((-0.553f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.765f), N((-0.305f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.75f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(3.689f), N(0.253f), N((float)(0)) }), 3), js_arr(Vs({ N(3.599f), N(0.444f), N((float)(0)) }), 3), js_arr(Vs({ N(3.49f), N(0.594f), N((float)(0)) }), 3), js_arr(Vs({ N(3.373f), N(0.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.262f), N(0.851f), N((float)(0)) }), 3), js_arr(Vs({ N(3.167f), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(3.066f), N(1.126f), N((float)(0)) }), 3), js_arr(Vs({ N(2.941f), N(1.176f), N((float)(0)) }), 3), js_arr(Vs({ N(2.812f), N(1.156f), N((float)(0)) }), 3), js_arr(Vs({ N(2.698f), N(1.074f), N((float)(0)) }), 3), js_arr(Vs({ N(2.615f), N(0.936f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(0.75f), N((float)(0)) }), 3) }), 22) }), 6), js_objlit(KT[34], Vs({ S(W[157]), S(W[165]), S(W[166]), S(W[167]), js_arr(Vs({ js_arr(Vs({ N(4.667f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N(1.75f), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N(1.722f), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N(1.638f), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N(1.506f), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N(1.132f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N(0.917f), N((float)(0)) }), 3), js_arr(Vs({ N(2.5f), N((-0.833f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.528f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.612f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.744f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.917f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.118f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.333f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.833f), N((-1.667f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.049f), N((-1.638f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.25f), N((-1.555f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.423f), N((-1.423f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.555f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.638f), N((-1.049f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.667f), N((-0.833f)), N((float)(0)) }), 3) }), 28) }), 5), js_objlit(KT[34], Vs({ S(W[157]), S(W[165]), S(W[166]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N(4.542f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N(1.625f), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N(1.602f), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N(1.536f), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N(1.43f), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N(1.292f), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N(1.131f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N(0.958f), N((float)(0)) }), 3), js_arr(Vs({ N(3.125f), N((-0.875f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.148f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.214f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.32f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.458f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.619f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.792f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(3.875f), N((-1.542f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.048f), N((-1.519f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.208f), N((-1.452f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.346f), N((-1.346f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.452f), N((-1.208f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.519f), N((-1.048f)), N((float)(0)) }), 3), js_arr(Vs({ N(4.542f), N((-0.875f)), N((float)(0)) }), 3) }), 28) }), 5), js_objlit(KT[34], Vs({ S(W[157]), S(W[165]), S(W[166]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N(2.958f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N(1.333f), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N(1.319f), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N(1.278f), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N(1.218f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N(1.146f), N((float)(0)) }), 3), js_arr(Vs({ N(2.583f), N((-1.062f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.598f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.638f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.699f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.771f), N((-1.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.843f), N((-1.236f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.903f), N((-1.195f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.944f), N((-1.134f)), N((float)(0)) }), 3), js_arr(Vs({ N(2.958f), N((-1.062f)), N((float)(0)) }), 3) }), 20) }), 5), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27) }), 5), js_objlit(KT[35], Vs({ S(W[158]), S(W[94]), S(W[175]), S(W[168]), N(0.25f), js_arr(Vs({ js_arr(Vs({ N((-2.625f)), N((-0.25f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.632f)), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.589f)), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.5f)), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.369f)), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.201f)), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.999f)), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.768f)), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.511f)), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.234f)), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.94f)), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.634f)), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.319f)), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.375f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.319f), N((-2.362f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.634f), N((-2.325f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.94f), N((-2.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.234f), N((-2.174f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.511f), N((-2.061f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.768f), N((-1.922f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.999f), N((-1.759f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.201f), N((-1.57f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.369f), N((-1.357f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.5f), N((-1.118f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.589f), N((-0.854f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.632f), N((-0.564f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.625f), N((-0.25f)), N((float)(2)) }), 3) }), 27) }), 6), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N(0.208f), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.255f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.295f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.368f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.208f)), N((-2.458f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.188f)), N((-2.549f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.13f)), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.046f)), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.046f), N((-2.661f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.13f), N((-2.621f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.188f), N((-2.549f)), N((float)(2)) }), 3) }), 14) }), 5), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[167]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.262f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-1.271f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.483f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.474f), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.446f), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.402f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.342f), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.185f), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.095f), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.228f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-2.219f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-2.191f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.147f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-2.087f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.93f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.84f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.483f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.474f)), N((-1.651f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.446f)), N((-1.56f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.402f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.342f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.343f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.185f)), N((-1.299f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.095f)), N((-1.271f)), N((float)(2)) }), 3) }), 32) }), 5), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.31f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-1.319f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.435f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.426f), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.401f), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.361f), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.307f), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.241f), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.085f), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.18f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-2.171f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-2.146f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-2.106f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-2.052f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.986f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.912f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.83f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.435f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.426f)), N((-1.66f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.401f)), N((-1.578f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.361f)), N((-1.504f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.307f)), N((-1.438f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.241f)), N((-1.384f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.344f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.085f)), N((-1.319f)), N((float)(2)) }), 3) }), 32) }), 5), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[167]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-1.371f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.381f), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.373f), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.352f), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.317f), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.269f), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.211f), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.146f), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.075f), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-2.126f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-2.118f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-2.097f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-2.062f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-2.014f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.957f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.891f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.82f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.381f)), N((-1.745f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.373f)), N((-1.67f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.352f)), N((-1.599f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.317f)), N((-1.534f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.269f)), N((-1.476f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.211f)), N((-1.428f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.146f)), N((-1.393f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.075f)), N((-1.371f)), N((float)(2)) }), 3) }), 32) }), 5), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[168]), js_arr(Vs({ js_arr(Vs({ N((-0.272f)), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.225f)), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.174f)), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.118f)), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.059f)), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.585f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.059f), N((-1.58f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.118f), N((-1.567f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.174f), N((-1.545f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.225f), N((-1.516f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.272f), N((-1.479f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.24f), N((-1.449f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.205f), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.167f), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.127f), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.086f), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.043f), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-1.364f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.043f)), N((-1.366f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.086f)), N((-1.374f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.127f)), N((-1.386f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.167f)), N((-1.403f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.205f)), N((-1.424f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.24f)), N((-1.449f)), N((float)(2)) }), 3) }), 24) }), 5), js_objlit(KT[35], Vs({ S(W[158]), S(W[94]), S(W[175]), S(W[167]), N(0.46f), js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3) }), 37) }), 6), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[167]), js_arr(Vs({ js_arr(Vs({ N((-2.958f)), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.859f)), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.711f)), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.519f)), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.289f)), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.025f)), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.732f)), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.414f)), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.078f)), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.727f)), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.366f)), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.875f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.366f), N((-0.865f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.727f), N((-0.834f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.078f), N((-0.782f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.414f), N((-0.71f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.732f), N((-0.617f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.025f), N((-0.503f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.289f), N((-0.369f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.519f), N((-0.214f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.711f), N((-0.038f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.859f), N(0.158f), N((float)(2)) }), 3), js_arr(Vs({ N(2.958f), N(0.375f), N((float)(2)) }), 3), js_arr(Vs({ N(2.652f), N(0.251f), N((float)(2)) }), 3), js_arr(Vs({ N(2.292f), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N(1.887f), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N(1.446f), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.979f), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.494f), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.094f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.494f)), N((-0.084f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.979f)), N((-0.055f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.446f)), N((-0.008f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.887f)), N(0.059f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.292f)), N(0.145f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.652f)), N(0.251f), N((float)(2)) }), 3) }), 36) }), 5), js_objlit(KT[34], Vs({ S(W[158]), S(W[165]), S(W[175]), S(W[178]), js_arr(Vs({ js_arr(Vs({ N((-2.927f)), N(0.452f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.624f)), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.271f)), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.872f)), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N((-1.436f)), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.972f)), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N((-0.491f)), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N((float)(0)), N((-0.01f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.491f), N((-0.001f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.972f), N(0.028f), N((float)(2)) }), 3), js_arr(Vs({ N(1.436f), N(0.075f), N((float)(2)) }), 3), js_arr(Vs({ N(1.872f), N(0.141f), N((float)(2)) }), 3), js_arr(Vs({ N(2.271f), N(0.226f), N((float)(2)) }), 3), js_arr(Vs({ N(2.624f), N(0.329f), N((float)(2)) }), 3), js_arr(Vs({ N(2.948f), N(0.458f), N((float)(2)) }), 3), js_arr(Vs({ N(2.97f), N(0.457f), N((float)(2)) }), 3), js_arr(Vs({ N(3.01f), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N(3.036f), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N(3.041f), N(0.383f), N((float)(2)) }), 3), js_arr(Vs({ N(3.034f), N(0.34f), N((float)(2)) }), 3), js_arr(Vs({ N(2.934f), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N(2.767f), N((-0.1f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.566f), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.327f), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N(2.055f), N((-0.581f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.755f), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.432f), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N(1.095f), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.734f), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N(0.368f), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.002f)), N((-0.958f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.368f)), N((-0.948f)), N((float)(2)) }), 3), js_arr(Vs({ N((-0.734f)), N((-0.917f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.095f)), N((-0.863f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.432f)), N((-0.791f)), N((float)(2)) }), 3), js_arr(Vs({ N((-1.755f)), N((-0.697f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.063f)), N((-0.577f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.327f)), N((-0.443f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.566f)), N((-0.283f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.777f)), N((-0.088f)), N((float)(2)) }), 3), js_arr(Vs({ N((-2.934f)), N(0.123f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.041f)), N(0.361f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.036f)), N(0.405f), N((float)(2)) }), 3), js_arr(Vs({ N((-3.01f)), N(0.44f), N((float)(2)) }), 3), js_arr(Vs({ N((-2.97f)), N(0.457f), N((float)(2)) }), 3) }), 45) }), 5) }), 21) }), 14), js_objlit(KT[37], Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2), js_arr(Vs({ N((-0.524f)), N((-0.281f)) }), 2), js_arr(Vs({ N((-0.598f)), N((-0.575f)) }), 2), js_arr(Vs({ N((-0.478f)), N((-0.708f)) }), 2), js_arr(Vs({ N((-0.308f)), N((-0.653f)) }), 2), js_arr(Vs({ N((-0.225f)), N((-0.362f)) }), 2), js_arr(Vs({ N((-0.148f)), N((-0.136f)) }), 2), js_arr(Vs({ N((-0.13f)), N((-0.453f)) }), 2), js_arr(Vs({ N((-0.119f)), N((-0.807f)) }), 2), js_arr(Vs({ N(0.038f), N((-0.905f)) }), 2), js_arr(Vs({ N(0.192f), N((-0.802f)) }), 2), js_arr(Vs({ N(0.19f), N((-0.447f)) }), 2), js_arr(Vs({ N(0.196f), N((-0.116f)) }), 2), js_arr(Vs({ N(0.36f), N((-0.571f)) }), 2), js_arr(Vs({ N(0.527f), N((-0.619f)) }), 2), js_arr(Vs({ N(0.639f), N((-0.486f)) }), 2), js_arr(Vs({ N(0.561f), N((-0.216f)) }), 2), js_arr(Vs({ N(0.515f), N(0.25f) }), 2), js_arr(Vs({ N(0.37f), N(0.54f) }), 2), js_arr(Vs({ N(0.08f), N(0.655f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.6f) }), 2), js_arr(Vs({ N((-0.38f)), N(0.45f) }), 2), js_arr(Vs({ N((-0.824f)), N(0.117f) }), 2), js_arr(Vs({ N((-0.833f)), N((-0.05f)) }), 2), js_arr(Vs({ N((-0.683f)), N((-0.126f)) }), 2), js_arr(Vs({ N((-0.45f)), N(0.02f) }), 2), js_arr(Vs({ N((-0.46f)), N((-0.04f)) }), 2) }), 27), js_arr(Vs({ js_arr(Vs({ N((-0.35f)), N((float)(0)) }), 2), js_arr(Vs({ N((-0.335f)), N((-0.07f)) }), 2), js_arr(Vs({ N((-0.3f)), N((-0.13f)) }), 2), js_arr(Vs({ N((-0.25f)), N((-0.18f)) }), 2), js_arr(Vs({ N((-0.19f)), N((-0.213f)) }), 2), js_arr(Vs({ N((-0.125f)), N((-0.23f)) }), 2), js_arr(Vs({ N((-0.06f)), N((-0.236f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27), js_arr(Vs({ js_arr(Vs({ N((-0.303f)), N((-0.185f)) }), 2), js_arr(Vs({ N((-0.289f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.274f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.17f)), N((-1.147f)) }), 2), js_arr(Vs({ N((-0.067f)), N((-1.043f)) }), 2), js_arr(Vs({ N((-0.059f)), N((-0.629f)) }), 2), js_arr(Vs({ N((-0.052f)), N((-0.215f)) }), 2), js_arr(Vs({ N((float)(0)), N((-0.236f)) }), 2), js_arr(Vs({ N(0.06f), N((-0.247f)) }), 2), js_arr(Vs({ N(0.12f), N((-0.245f)) }), 2), js_arr(Vs({ N(0.185f), N((-0.229f)) }), 2), js_arr(Vs({ N(0.255f), N((-0.197f)) }), 2), js_arr(Vs({ N(0.32f), N((-0.152f)) }), 2), js_arr(Vs({ N(0.375f), N((-0.105f)) }), 2), js_arr(Vs({ N(0.422f), N((-0.052f)) }), 2), js_arr(Vs({ N(0.462f), N(0.04f) }), 2), js_arr(Vs({ N(0.488f), N(0.15f) }), 2), js_arr(Vs({ N(0.496f), N(0.259f) }), 2), js_arr(Vs({ N(0.333f), N(0.555f) }), 2), js_arr(Vs({ N(0.052f), N(0.644f) }), 2), js_arr(Vs({ N((-0.215f)), N(0.54f) }), 2), js_arr(Vs({ N((-0.392f)), N(0.333f) }), 2), js_arr(Vs({ N((-0.585f)), N(0.096f) }), 2), js_arr(Vs({ N((-0.614f)), N((-0.111f)) }), 2), js_arr(Vs({ N((-0.466f)), N((-0.17f)) }), 2), js_arr(Vs({ N((-0.289f)), N(0.052f) }), 2), js_arr(Vs({ N((-0.155f)), N(0.185f) }), 2) }), 27), js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N(0.081f), N((-0.007f)) }), 2), js_arr(Vs({ N(0.111f), N(0.141f) }), 2) }), 2), js_arr(Vs({ js_arr(Vs({ N(0.259f), N(0.052f) }), 2), js_arr(Vs({ N(0.259f), N(0.185f) }), 2) }), 2) }), 2), N(0.115f), N(1.36f) }), 6), js_objlit(KT[38], Vs({ N((float)(150)), N((float)(8)), N(0.18f), N((float)(5)), N((float)(13)), N((float)(200)), N((float)((-130))), N((float)((-153))), N((float)(11)), N((float)(22)) }), 10) }), 6), &C[2]);

}
/* self, circle-face.js:13 */
static V b9(V *E, float dt_56, V can_57) {
if ((!tru(can_57) || !tru(get(js_call(E[0].o->v[0], 0, nullptr), W[77], &C[3])))) { set(E[1].o->v[0], W[90], val((-1)), &C[4]);
set(E[1].o->v[0], W[191], val(0), &C[5]);
return UNDEF; }
({ V t_309 = E[1].o->v[0];  auto t_311 = js_add(get(t_309, W[201], &C[6]), (dt_56 * (float)(1000))); set(t_309, W[201], t_311, &C[6]); (void)0; });
if ((tru(get(E[1].o->v[0], W[191], &C[7])) && ((num(get(E[1].o->v[0], W[201], &C[8])) < num(get(E[1].o->v[0], W[191], &C[9])))))) { return UNDEF; }
if ((tru(get(E[1].o->v[0], W[191], &C[10])) && ((num(get(E[1].o->v[0], W[90], &C[11])) < (float)(0))))) { float r_58 = js_random(); (void)r_58;
set(E[1].o->v[0], W[90], val(0), &C[12]);
while ((((num(get(E[1].o->v[0], W[90], &C[13])) < (js_len(get(E[2].o->v[0], W[117], &C[14])) - (float)(1)))) && ((r_58 >= num(idx(idx(get(E[2].o->v[0], W[117], &C[15]), get(E[1].o->v[0], W[90], &C[16])), 0)))))) { r_58 -= num(idx(idx(get(E[2].o->v[0], W[117], &C[17]), ({ V t_312 = E[1].o->v[0];  float t_314 = num(get(t_312, W[90], &C[18])); set(t_312, W[90], N(t_314 + 1), &C[18]); t_314; })), 0)); } } else { set(E[1].o->v[0], W[90], val((-1)), &C[19]); }
set(E[1].o->v[0], W[201], val(0), &C[20]);
set(E[1].o->v[0], W[191], js_call(E[3].o->v[0], 1, Vs({ (((num(get(E[1].o->v[0], W[90], &C[21])) < (float)(0))) ? get(E[2].o->v[0], W[118], &C[22]) : get(E[2].o->v[0], W[119], &C[23])) })), &C[24]);
return UNDEF;
}
static V w9(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b9(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* place, circle-face.js:28 */
static V b22(V *E, V h_72, float k_73, V worn_74) {
V on_75 = (tru(worn_74) ? js_call(E[0].o->v[0], 0, nullptr) : js_arr(nullptr, 0)); (void)on_75;
V a_76 = js_call(E[1].o->v[0], 2, Vs({ h_72, on_75 })); (void)a_76;
V b_77 = js_call(E[2].o->v[0], 2, Vs({ h_72, on_75 })); (void)b_77;
float e_78 = mn(num(get(E[3].o->v[0], W[123], &C[25])), (num((tru(js_len(on_75)) ? get(E[4].o->v[0], W[124], &C[26]) : get(E[3].o->v[0], W[124], &C[27]))) / num(js_add(a_76, b_77)))); (void)e_78;
return js_objlit(KT[40], Vs({ N((e_78 * k_73)), N((mx(num(get(E[3].o->v[0], W[132], &C[28])), num(js_add(get(E[3].o->v[0], W[133], &C[29]), (num(a_76) * e_78)))) * k_73)) }), 2);
return UNDEF;
}
static V w22(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b22(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* between, circle-face.js:30 */
static V b23(V *E, V h_79, float k_80, V C_81) {
V on_82 = js_call(E[0].o->v[0], 0, nullptr); (void)on_82;
V a_83 = js_call(E[1].o->v[0], 2, Vs({ h_79, on_82 })); (void)a_83;
V b_84 = js_call(E[2].o->v[0], 2, Vs({ h_79, on_82 })); (void)b_84;
float e_85 = mn(mn(num(get(C_81, W[123], &C[30])), (((num(idx(get(C_81, W[79], &C[31]), 1)) - num(idx(get(C_81, W[79], &C[32]), 0))) * (float)(180)) / num(js_add(a_83, b_84)))), (num(get(C_81, W[203], &C[33])) / num(js_call(E[3].o->v[0], 1, Vs({ on_82 }))))); (void)e_85;
return js_objlit(KT[40], Vs({ N((e_85 * k_80)), N(((((float)(180) * ((float)(1) + (num(js_add(idx(get(C_81, W[79], &C[34]), 0), idx(get(C_81, W[79], &C[35]), 1))) / (float)(2)))) + (((num(a_83) - num(b_84)) / (float)(2)) * e_85)) * k_80)) }), 2);
return UNDEF;
}
static V w23(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b23(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* a function, circle-face.js:42 */
static V b29(V *E, V p_114, float j_115) {
V t_315 = js_call(E[0], 2, Vs({ N((num(E[1]) * num(idx(p_114, 0)))), idx(p_114, 1) })); V X_116 = idx(t_315, 0); (void)X_116; V Y_117 = idx(t_315, 1); (void)Y_117;
float r_118 = (num(js_call(E[2].o->v[0], 3, Vs({ idx(get(E[3], W[92], &C[44]), 0), idx(get(E[3], W[92], &C[45]), 1), N((j_115 / (float)(36))) }))) * num(E[4])); (void)r_118;
(void)js_mcall(E[5], W[206], M_moveTo, 2, Vs({ js_add(X_116, r_118), Y_117 }));
(void)js_mcall(E[5], W[207], M_arc, 5, Vs({ X_116, Y_117, N(r_118), N((float)(0)), E[6].o->v[0] }));
return UNDEF;
}
static V w29(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b29(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-face.js:39 */
static V b28(V *E, float q_106, V i_107) {
V X_108 = js_call(E[0].o->v[0], 3, Vs({ N(sinf(q_106)), N((q_106 * 0.95f)), E[1] })); (void)X_108;
V m_109 = js_arr(Vs({ X_108, N(mx((-sqrtf(mx((float)(0), ((float)(1) - (num(X_108) * num(X_108)))))), num(js_call(E[2], 1, Vs({ X_108 }))))) }), 2); (void)m_109;
float l_110 = (num(((tru(E[3])) ? js_add(idx(get(E[4], W[27], &C[41]), i_107), get(E[4], W[94], &C[42])) : idx(get(E[4], W[91], &C[43]), i_107))) * num(E[5])); (void)l_110;
V d_111 = ((tru(E[3])) ? js_arr(Vs({ N(((0.05f + (0.35f * q_106)) * l_110)), N((0.95f * l_110)) }), 2) : js_arr(Vs({ N((sinf(q_106) * l_110)), N(((-cosf(q_106)) * l_110)) }), 2)); (void)d_111;
V a_112 = js_arr(Vs({ js_add(idx(m_109, 0), (num(idx(d_111, 0)) * 0.75f)), js_add(idx(m_109, 1), (num(idx(d_111, 1)) * 0.75f)) }), 2); (void)a_112;
V line_113 = js_call(E[6].o->v[0], 2, Vs({ js_arr(Vs({ m_109, a_112, js_arr(Vs({ js_add(js_add(idx(a_112, 0), (num(idx(d_111, 0)) * 0.05f)), (((tru(E[3])) ? 0.15f : 0.3f) * l_110)), N((num(js_add(idx(a_112, 1), (num(idx(d_111, 1)) * 0.05f))) - (((tru(E[3])) ? (float)(0) : 0.25f) * l_110))) }), 2) }), 3), N((float)(36)) })); (void)line_113;
(void)js_mcall(E[7], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(line_113, W[204], M_forEach, 1, Vs({ js_fn(w29, Vs({ E[8], val(num(E[9])), O(E[0].o), E[4], val(num(E[10])), E[7], O(E[11].o) }), 7) }));
(void)js_mcall(E[7], W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w28(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b28(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lashes, circle-face.js:36 */
static V b27(V *E, V x_95, V at_96, float e_97, float u_98, V shut_99, V lidY_100, V grow_101) {
V LASH_102 = get(E[0].o->v[0], W[75], &C[36]); (void)LASH_102;
float s_103 = mx((float)(0), mn((float)(1), ((num(shut_99) - num(idx(get(LASH_102, W[93], &C[37]), 0))) / (num(idx(get(LASH_102, W[93], &C[38]), 1)) - num(idx(get(LASH_102, W[93], &C[39]), 0)))))); (void)s_103;
bool down_104 = (s_103 > 0.5f); (void)down_104;
float k_105 = (fabsf((((float)(2) * s_103) - (float)(1))) * mx((float)(0), num(grow_101))); (void)k_105;
if (((k_105 < 0.08f))) { return UNDEF; }
(void)js_mcall(get(LASH_102, W[90], &C[40]), W[204], M_forEach, 1, Vs({ js_fn(w28, Vs({ O(E[1].o), shut_99, lidY_100, val(down_104), LASH_102, val(k_105), O(E[2].o), x_95, at_96, val(u_98), val(e_97), O(E[3].o) }), 12) }));
return UNDEF;
}
static V w27(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b27(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* arc, circle-face.js:48 */
static V b31(V *E, float d_128, V back_129) {
float r_130 = (((num(E[0]) * num(E[0])) + (d_128 * d_128)) / ((float)(2) * d_128)); (void)r_130;
float a_131 = atan2f(num(E[0]), (r_130 - d_128)); (void)a_131;
(void)js_mcall(E[1], W[207], M_arc, 6, Vs({ E[2], N((((num(E[3]) - num(E[4])) + d_128) - r_130)), N(r_130), N(((3.14159265f / (float)(2)) + (tru(back_129) ? (-a_131) : a_131))), N(((3.14159265f / (float)(2)) + (tru(back_129) ? a_131 : (-a_131)))), B((!tru(back_129))) }));
return UNDEF;
}
static V w31(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b31(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* smile, circle-face.js:47 */
static V b30(V g_119, V x_120, float y_121, float w_122, V s_123, V o_124, V line_125, V ink_126) {
V arc_127 = js_fn(w31, Vs({ val(w_122), g_119, x_120, val(y_121), s_123 }), 5); (void)arc_127;
(void)js_mcall(g_119, W[208], M_save, 0, nullptr);
set(g_119, W[211], ({ auto t_316 = S(W[209]); set(g_119, W[210], t_316, &C[46]); t_316; }), &C[47]);
set(g_119, W[212], line_125, &C[48]);
set(g_119, W[214], ({ auto t_317 = ink_126; set(g_119, W[213], t_317, &C[49]); t_317; }), &C[50]);
(void)js_mcall(g_119, W[205], M_beginPath, 0, nullptr);
(void)js_call(arc_127, 1, Vs({ s_123 }));
if (((num(o_124) > (0.02f * w_122)))) { (void)js_call(arc_127, 2, Vs({ js_add(s_123, o_124), B(true) }));
(void)js_mcall(g_119, W[215], M_closePath, 0, nullptr);
(void)js_mcall(g_119, W[165], M_fill, 0, nullptr); }
(void)js_mcall(g_119, W[216], M_stroke, 0, nullptr);
(void)js_mcall(g_119, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w30(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b30((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* a function, circle-face.js:54 */
static V b33(V *E, V q_149, V i_150) {
if (tru(i_150)) { (void)({ V t_321 = E[0]; V t_322 = ({ V t_323 = js_arr(nullptr, 0); js_push_all(t_323, q_149); t_323; }); js_mcall(t_321, W[221], M_lineTo, t_322.o->n, t_322.o->v); }); } else { (void)({ V t_324 = E[0]; V t_325 = ({ V t_326 = js_arr(nullptr, 0); js_push_all(t_326, q_149); t_326; }); js_mcall(t_324, W[206], M_moveTo, t_325.o->n, t_325.o->v); }); }
return UNDEF;
}
static V w33(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b33(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:54 */
static V b34(V *E, V q_151) {
return ({ V t_327 = E[0]; V t_328 = ({ V t_329 = js_arr(nullptr, 0); js_push_all(t_329, q_151); t_329; }); js_mcall(t_327, W[221], M_lineTo, t_328.o->n, t_328.o->v); });
}
static V w34(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b34(E, (n > 0 ? A[0] : UNDEF))); }
/* mouth, circle-face.js:51 */
static V b32(V *E, V x_132, V cx_133, V cy_134, float e_135, V p_136, V ink_137, V back_138, V w_139) {
if (w_139.t == T_UNDEF) w_139 = get(get(E[0].o->v[0], W[77], &C[51]), W[85], &C[52]); V T_140 = js_arr(nullptr, 0); (void)T_140;
V B_141 = js_arr(nullptr, 0); (void)B_141;
V wave_142 = ({ auto t_318 = get(p_136, W[106], &C[53]); tru(t_318) ? t_318 : N((float)(0)); }); (void)wave_142;
V tm_143 = ({ auto t_319 = get(p_136, W[218], &C[54]); tru(t_319) ? t_319 : N((float)(0)); }); (void)tm_143;
{ int i_144 = 0; (void)i_144; for (; ((i_144 <= 28)); i_144++) { float t_145 = (((float)(i_144) / (float)(14)) - (float)(1)); (void)t_145;
float b_146 = (((num(get(p_136, W[101], &C[55])) * num(get(get(E[0].o->v[0], W[77], &C[56]), W[96], &C[57]))) * (0.5f - (t_145 * t_145))) + (((num(wave_142) * sinf(((t_145 * (float)(8)) + (num(tm_143) * (float)(9))))) * ((float)(1) - (t_145 * t_145))) * (0.6f + (0.4f * sinf((num(tm_143) * 5.3f)))))); (void)b_146;
float o_147 = (num(get(p_136, W[102], &C[58])) * sqrtf(((float)(1) - (t_145 * t_145)))); (void)o_147;
V X_148 = js_add(cx_133, (num(js_add((t_145 * num(get(p_136, W[100], &C[59]))), get(p_136, W[109], &C[60]))) * e_135)); (void)X_148;
(void)js_mcall(T_140, W[219], M_push, 1, Vs({ js_arr(Vs({ X_148, js_add(cy_134, ((b_146 - (o_147 * num(get(get(E[0].o->v[0], W[77], &C[61]), W[97], &C[62])))) * e_135)) }), 2) }));
(void)js_mcall(B_141, W[220], M_unshift, 1, Vs({ js_arr(Vs({ X_148, js_add(cy_134, ((b_146 + o_147) * e_135)) }), 2) })); } }
(void)js_mcall(x_132, W[208], M_save, 0, nullptr);
set(x_132, W[211], ({ auto t_320 = S(W[209]); set(x_132, W[210], t_320, &C[63]); t_320; }), &C[64]);
(void)js_mcall(x_132, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(T_140, W[204], M_forEach, 1, Vs({ js_fn(w33, Vs({ x_132 }), 1) }));
if (((num(get(p_136, W[102], &C[65])) > 0.02f))) { (void)js_mcall(B_141, W[204], M_forEach, 1, Vs({ js_fn(w34, Vs({ x_132 }), 1) }));
(void)js_mcall(x_132, W[215], M_closePath, 0, nullptr);
set(x_132, W[213], back_138, &C[66]);
(void)js_mcall(x_132, W[165], M_fill, 0, nullptr); }
set(x_132, W[212], val((num(w_139) * e_135)), &C[67]);
set(x_132, W[214], ink_137, &C[68]);
(void)js_mcall(x_132, W[216], M_stroke, 0, nullptr);
(void)js_mcall(x_132, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w32(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b32(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF))); }
/* at, circle-face.js:61 */
static V b36(V *E, V ex_167, float u_168, float v_169) {
return js_arr(Vs({ js_add(ex_167, (u_168 * num(E[0]))), js_add(E[1], (v_169 * num(E[0]))) }), 2);
}
static V w36(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b36(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* line, circle-face.js:61 */
static V b37(V *E, float w_170, V path_171) {
(void)js_mcall(E[0], W[205], M_beginPath, 0, nullptr);
(void)js_call(path_171, 0, nullptr);
set(E[0], W[212], val((w_170 * num(E[1]))), &C[71]);
set(E[0], W[214], E[2], &C[72]);
(void)js_mcall(E[0], W[216], M_stroke, 0, nullptr);
return UNDEF;
}
static V w37(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b37(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* lidY, circle-face.js:64 */
static V b38(V *E, float q_179) {
return js_add(E[0], ((num(E[1]) - num(E[0])) * powr((q_179 / num(get(E[2].o->v[0], W[149], &C[84]))), (float)(2))));
}
static V w38(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b38(E, (n > 0 ? num(A[0]) : NAN))); }
/* edge, circle-face.js:69 */
static V b39(V *E, float w_182) {
{ int i_183 = (-20); (void)i_183; for (; ((i_183 <= 20)); i_183++) { float q_184 = (((float)(i_183) / (float)(20)) * w_182); (void)q_184;
V a_185 = js_call(E[0], 3, Vs({ E[1], N(q_184), js_call(E[2], 1, Vs({ N(q_184) })) })); (void)a_185;
if ((((float)(i_183) == (float)((-20))))) { (void)({ V t_343 = E[3]; V t_344 = ({ V t_345 = js_arr(nullptr, 0); js_push_all(t_345, a_185); t_345; }); js_mcall(t_343, W[206], M_moveTo, t_344.o->n, t_344.o->v); }); } else { (void)({ V t_346 = E[3]; V t_347 = ({ V t_348 = js_arr(nullptr, 0); js_push_all(t_348, a_185); t_348; }); js_mcall(t_346, W[221], M_lineTo, t_347.o->n, t_347.o->v); }); } } }
return UNDEF;
}
static V w39(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b39(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:76 */
static V b40(V *E, V a_189, V b_190) {
return js_call(E[0], 3, Vs({ E[1], a_189, b_190 }));
}
static V w40(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b40(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:78 */
static V b41(V *E) {
(void)({ V t_367 = E[0]; V t_368 = ({ V t_369 = js_arr(nullptr, 0); js_push_all(t_369, js_call(E[1], 3, Vs({ E[2], N(((-num(E[3])) * num(get(E[4], W[81], &C[134])))), N((num(E[5]) + num(E[6]))) }))); t_369; }); js_mcall(t_367, W[206], M_moveTo, t_368.o->n, t_368.o->v); });
(void)({ V t_370 = E[0]; V t_371 = ({ V t_372 = js_arr(nullptr, 0); js_push_all(t_372, js_call(E[1], 3, Vs({ E[2], N((float)(0)), N(((num(E[5]) - num(get(E[4], W[83], &C[135]))) + ((num(E[6]) + num(E[7])) / (float)(3)))) }))); js_push_all(t_372, js_call(E[1], 3, Vs({ E[2], N((num(E[3]) * num(get(E[4], W[82], &C[136])))), js_add(js_add(num(E[5]), get(E[4], W[84], &C[137])), num(E[7])) }))); t_372; }); js_mcall(t_370, W[229], M_quadraticCurveTo, t_371.o->n, t_371.o->v); });
return UNDEF;
}
static V w41(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b41(E)); }
/* draw, circle-face.js:58 */
static V b35(V *E, V x_152, V cx_153, V cy_154, V e_155, V p_156, V h_157, V ink_158, V dark_159, V back_160) {
if (tru(js_call(E[0].o->v[0], 0, nullptr))) { return UNDEF; }
(void)js_mcall(x_152, W[208], M_save, 0, nullptr);
set(x_152, W[211], ({ auto t_330 = S(W[209]); set(x_152, W[210], t_330, &C[69]); t_330; }), &C[70]);
bool day_161 = (num(js_call(E[1].o->v[0], 1, Vs({ dark_159 }))) > num(js_call(E[1].o->v[0], 1, Vs({ ink_158 })))); (void)day_161;
V eye_162 = ((day_161) ? dark_159 : ink_158); (void)eye_162;
V pupil_163 = ((day_161) ? ink_158 : dark_159); (void)pupil_163;
V at_164 = js_fn(w36, Vs({ e_155, cy_154 }), 2); (void)at_164;
V line_165 = js_fn(w37, Vs({ x_152, e_155, ink_158 }), 3); (void)line_165;
V alone_166 = ({ auto t_331 = ({ auto t_332 = ({ auto t_333 = ({ auto t_334 = ({ auto t_335 = ({ auto t_336 = back_160; tru(t_336) ? B(!eq(get(E[2], W[134], &C[73]), B(false))) : t_336; }); tru(t_335) ? B((!tru(get(h_157, W[74], &C[74])))) : t_335; }); tru(t_334) ? B((!tru(get(h_157, W[75], &C[75])))) : t_334; }); tru(t_333) ? B((!tru(get(h_157, W[78], &C[76])))) : t_333; }); tru(t_332) ? B((!tru(get(h_157, W[77], &C[77])))) : t_332; }); tru(t_331) ? B((!tru(js_len(js_call(E[3].o->v[0], 0, nullptr))))) : t_331; }); (void)alone_166;
{ V l_337 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_337.t != T_OBJ || l_337.o->kind != K_ARR) js_bad("for of"); else for (int i_338 = 0; i_338 < l_337.o->n; i_338++) { V u_172 = l_337.o->v[i_338]; (void)u_172; { V t_173 = (((num(u_172) < (float)(0))) ? get(p_156, W[222], &C[78]) : get(p_156, W[223], &C[79])); (void)t_173;
float shut_174 = ((num(t_173) * num(t_173)) * ((float)(3) - ((float)(2) * num(t_173)))); (void)shut_174;
V side_175 = js_call(E[4].o->v[0], 3, Vs({ get(E[5].o->v[0], W[146], &C[80]), get(E[5].o->v[0], W[147], &C[81]), N(shut_174) })); (void)side_175;
V mid_176 = js_call(E[4].o->v[0], 3, Vs({ get(E[5].o->v[0], W[146], &C[82]), get(E[5].o->v[0], W[148], &C[83]), N(shut_174) })); (void)mid_176;
V lidY_177 = js_fn(w38, Vs({ mid_176, side_175, O(E[5].o) }), 3); (void)lidY_177;
V ex_178 = js_add(cx_153, ((num(u_172) * num(get(E[6].o->v[0], W[28], &C[85]))) * num(e_155))); (void)ex_178;
if (tru(alone_166)) { (void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[207], M_arc, 5, Vs({ ex_178, cy_154, e_155, N((float)(0)), E[7].o->v[0] }));
set(x_152, W[212], val((((float)(2) * num(get(E[6].o->v[0], W[134], &C[86]))) * num(e_155))), &C[87]);
set(x_152, W[214], back_160, &C[88]);
(void)js_mcall(x_152, W[216], M_stroke, 0, nullptr); }
(void)js_mcall(x_152, W[208], M_save, 0, nullptr);
(void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[207], M_arc, 5, Vs({ ex_178, cy_154, e_155, N((float)(0)), E[7].o->v[0] }));
set(x_152, W[213], eye_162, &C[89]);
if (((shut_174 < 0.97f))) { (void)js_mcall(x_152, W[165], M_fill, 0, nullptr); }
(void)js_mcall(x_152, W[224], M_clip, 0, nullptr);
(void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)({ V t_340 = x_152; V t_341 = ({ V t_342 = js_arr(nullptr, 0); js_push_all(t_342, js_call(at_164, 3, Vs({ ex_178, N((num(get(p_156, W[107], &C[90])) * num(get(E[6].o->v[0], W[103], &C[91])))), N((num(get(p_156, W[108], &C[92])) * num(get(E[6].o->v[0], W[103], &C[93])))) }))); js_push(t_342, N((num(get(p_156, W[105], &C[94])) * num(e_155)))); js_push(t_342, N((float)(0))); js_push(t_342, E[7].o->v[0]); t_342; }); js_mcall(t_340, W[207], M_arc, t_341.o->n, t_341.o->v); });
set(x_152, W[213], pupil_163, &C[95]);
(void)js_mcall(x_152, W[165], M_fill, 0, nullptr);
if (((num(t_173) > (float)(0)))) { V edge_180 = js_fn(w39, Vs({ at_164, ex_178, lidY_177, x_152 }), 4); (void)edge_180;
float all_181 = ((shut_174 - num(get(E[5].o->v[0], W[151], &C[96]))) / ((float)(1) - num(get(E[5].o->v[0], W[151], &C[97])))); (void)all_181;
set(x_152, W[213], ({ auto t_349 = back_160; tru(t_349) ? t_349 : dark_159; }), &C[98]);
if (((all_181 > (float)(0)))) { (void)js_mcall(x_152, W[208], M_save, 0, nullptr);
({ V t_350 = x_152;  auto t_352 = (num(get(t_350, W[225], &C[99])) * all_181); set(t_350, W[225], val(t_352), &C[99]); (void)0; });
(void)js_mcall(x_152, W[226], M_fillRect, 4, Vs({ N((num(ex_178) - num(e_155))), N((num(cy_154) - num(e_155))), N(((float)(2) * num(e_155))), N(((float)(2) * num(e_155))) }));
(void)js_mcall(x_152, W[217], M_restore, 0, nullptr); }
(void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)js_call(edge_180, 1, Vs({ get(E[5].o->v[0], W[149], &C[100]) }));
(void)({ V t_353 = x_152; V t_354 = ({ V t_355 = js_arr(nullptr, 0); js_push_all(t_355, js_call(at_164, 3, Vs({ ex_178, N(1.1f), N((-1.1f)) }))); t_355; }); js_mcall(t_353, W[221], M_lineTo, t_354.o->n, t_354.o->v); });
(void)({ V t_356 = x_152; V t_357 = ({ V t_358 = js_arr(nullptr, 0); js_push_all(t_358, js_call(at_164, 3, Vs({ ex_178, N((-1.1f)), N((-1.1f)) }))); t_358; }); js_mcall(t_356, W[221], M_lineTo, t_357.o->n, t_357.o->v); });
(void)js_mcall(x_152, W[215], M_closePath, 0, nullptr);
(void)js_mcall(x_152, W[165], M_fill, 0, nullptr);
(void)js_mcall(x_152, W[208], M_save, 0, nullptr);
({ V t_359 = x_152;  auto t_361 = (num(get(t_359, W[225], &C[101])) * mn((float)(1), (shut_174 * (float)(4)))); set(t_359, W[225], val(t_361), &C[101]); (void)0; });
(void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)js_call(edge_180, 1, Vs({ get(E[5].o->v[0], W[150], &C[102]) }));
set(x_152, W[212], val((num(js_call(E[4].o->v[0], 3, Vs({ idx(get(E[5].o->v[0], W[94], &C[103]), 0), idx(get(E[5].o->v[0], W[94], &C[104]), 1), N(shut_174) }))) * num(e_155))), &C[105]);
set(x_152, W[214], ink_158, &C[106]);
(void)js_mcall(x_152, W[216], M_stroke, 0, nullptr);
(void)js_mcall(x_152, W[217], M_restore, 0, nullptr); }
(void)js_mcall(x_152, W[217], M_restore, 0, nullptr);
if ((((num(t_173) > 0.02f)) && ((num(side_175) > (float)((-1)))))) { float a_186 = asinf(num(js_call(E[8].o->v[0], 3, Vs({ side_175, N((float)((-1))), N((float)(1)) })))); (void)a_186;
(void)js_mcall(x_152, W[208], M_save, 0, nullptr);
set(x_152, W[214], ({ auto t_362 = back_160; tru(t_362) ? t_362 : dark_159; }), &C[107]);
set(x_152, W[212], val((0.047f * num(e_155))), &C[108]);
set(x_152, W[211], S(W[227]), &C[109]);
(void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[207], M_arc, 5, Vs({ ex_178, cy_154, js_add(e_155, (0.013f * num(e_155))), N((3.14159265f - a_186)), js_add(a_186, E[7].o->v[0]) }));
(void)js_mcall(x_152, W[216], M_stroke, 0, nullptr);
(void)js_mcall(x_152, W[217], M_restore, 0, nullptr); }
if (((day_161) && ((shut_174 < 0.97f)))) { float a_187 = asinf(num(js_call(E[8].o->v[0], 3, Vs({ side_175, N((float)((-1))), N((float)(1)) })))); (void)a_187;
float w_188 = mx(num(get(get(E[6].o->v[0], W[140], &C[110]), W[104], &C[111])), (num(get(get(E[6].o->v[0], W[140], &C[112]), W[94], &C[113])) * num(e_155))); (void)w_188;
(void)js_mcall(x_152, W[208], M_save, 0, nullptr);
set(x_152, W[211], S(W[227]), &C[114]);
(void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)({ V t_363 = x_152; V t_364 = ({ V t_365 = js_arr(nullptr, 0); js_push(t_365, ex_178); js_push(t_365, cy_154); js_push(t_365, N((num(e_155) - (w_188 / (float)(2))))); js_push_all(t_365, (((num(side_175) > (float)((-1)))) ? js_arr(Vs({ N(a_187), N((3.14159265f - a_187)) }), 2) : js_arr(Vs({ N((float)(0)), E[7].o->v[0] }), 2))); t_365; }); js_mcall(t_363, W[207], M_arc, t_364.o->n, t_364.o->v); });
set(x_152, W[212], val(w_188), &C[115]);
set(x_152, W[214], ink_158, &C[116]);
(void)js_mcall(x_152, W[216], M_stroke, 0, nullptr);
(void)js_mcall(x_152, W[217], M_restore, 0, nullptr); }
if (tru(get(h_157, W[75], &C[117]))) { set(x_152, W[213], ink_158, &C[118]);
(void)js_call(E[9].o->v[0], 7, Vs({ x_152, js_fn(w40, Vs({ at_164, ex_178 }), 2), e_155, u_172, N(shut_174), lidY_177, ({ auto t_366 = get(p_156, W[228], &C[119]); t_366.t > T_NULL ? t_366 : N((float)(1)); }) })); }
if (tru(get(h_157, W[74], &C[120]))) { V B_191 = get(E[6].o->v[0], W[74], &C[121]); (void)B_191;
float y_192 = ((num((tru(get(h_157, W[75], &C[122])) ? get(B_191, W[80], &C[123]) : get(B_191, W[79], &C[124]))) - (num((((num(u_172) < (float)(0))) ? get(p_156, W[98], &C[125]) : get(p_156, W[99], &C[126]))) * num(get(B_191, W[86], &C[127])))) + (((num(t_173) > 0.5f)) ? (num(get(B_191, W[89], &C[128])) * mn((float)(1), ((num(t_173) - 0.5f) * (float)(4)))) : (float)(0))); (void)y_192;
float i_193 = ((-num(get(p_156, W[110], &C[129]))) * num(get(B_191, W[87], &C[130]))); (void)i_193;
float o_194 = (num(get(p_156, W[110], &C[131])) * num(get(B_191, W[88], &C[132]))); (void)o_194;
(void)js_call(line_165, 2, Vs({ get(B_191, W[85], &C[133]), js_fn(w41, Vs({ x_152, at_164, ex_178, u_172, B_191, val(y_192), val(i_193), val(o_194) }), 8) })); } } } }
if (tru(get(h_157, W[78], &C[138]))) { V t_373 = js_call(at_164, 3, Vs({ cx_153, N((float)(0)), get(get(E[6].o->v[0], W[78], &C[139]), W[79], &C[140]) })); V X_195 = idx(t_373, 0); (void)X_195; V Y_196 = idx(t_373, 1); (void)Y_196;
set(x_152, W[213], ink_158, &C[141]);
(void)js_mcall(x_152, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(x_152, W[207], M_arc, 5, Vs({ X_195, Y_196, N(mx((float)(0), ((num(get(get(E[6].o->v[0], W[78], &C[142]), W[92], &C[143])) * num(e_155)) * num(({ auto t_374 = get(p_156, W[230], &C[144]); t_374.t > T_NULL ? t_374 : N((float)(1)); }))))), N((float)(0)), E[7].o->v[0] }));
(void)js_mcall(x_152, W[165], M_fill, 0, nullptr); }
if (tru(get(h_157, W[77], &C[145]))) { (void)js_call(E[10].o->v[0], 7, Vs({ x_152, cx_153, js_add(cy_154, (num((tru(get(h_157, W[78], &C[146])) ? get(get(E[6].o->v[0], W[77], &C[147]), W[95], &C[148]) : get(get(E[6].o->v[0], W[77], &C[149]), W[79], &C[150]))) * num(e_155))), e_155, p_156, ink_158, ({ auto t_375 = back_160; tru(t_375) ? t_375 : dark_159; }) })); }
(void)js_mcall(x_152, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w35(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b35(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* barFits, circle-face.js:88 */
static V b44(V *E, V x_200, V text_201, float room_202, V font_203, V k_204, V q_205, float h_206) {
float e_207 = (mn(num(get(E[0].o->v[0], W[123], &C[151])), (((num(get(E[0].o->v[0], W[124], &C[152])) * h_206) / (num(get(E[0].o->v[0], W[121], &C[153])) * num(k_204))) / num(js_call(E[1].o->v[0], 1, Vs({ q_205 }))))) * num(k_204)); (void)e_207;
{ V l_376 = js_arr(Vs({ get(E[0].o->v[0], W[127], &C[154]), N((num(get(E[0].o->v[0], W[127], &C[155])) - (float)(1))), N((num(get(E[0].o->v[0], W[127], &C[156])) - (float)(2))) }), 3); if (l_376.t != T_OBJ || l_376.o->kind != K_ARR) js_bad("for of"); else for (int i_377 = 0; i_377 < l_376.o->n; i_377++) { V px_208 = l_376.o->v[i_377]; (void)px_208; { set(x_200, W[231], js_call(font_203, 1, Vs({ px_208 })), &C[157]);
V w_209 = get(js_mcall(x_200, W[232], M_measureText, 1, Vs({ text_201 })), W[233], &C[158]); (void)w_209;
V fw_210 = js_call(E[2].o->v[0], 2, Vs({ N(e_207), k_204 })); (void)fw_210;
if (((num(js_add(js_add(fw_210, w_209), (num(get(E[0].o->v[0], W[126], &C[159])) * num(k_204)))) <= room_202))) { return js_objlit(KT[41], Vs({ px_208, w_209, N(e_207), js_add(js_add(fw_210, w_209), (num(get(E[0].o->v[0], W[126], &C[160])) * num(k_204))) }), 4); } } } }
return NUL_();
return UNDEF;
}
static V w44(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b44(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* pill, circle-face.js:92 */
static V b46(V *E) {
(void)js_mcall(E[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[235], M_roundRect, 5, Vs({ N(num(E[1])), N((num(E[2]) - (num(E[3]) / (float)(2)))), E[4], E[3], N((num(E[3]) / (float)(2))) }));
return UNDEF;
}
static V w46(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b46(E)); }
/* bar, circle-face.js:89 */
static bool b45(V *E, V x_211, float cx_212, V y_213, V h_214, V k_215, V open_216, V from_217, V p_218, V q_219, V text_220, V room_221, V font_222, V ink_223, V dark_224, V back_225) {
V f_226 = js_call(E[0].o->v[0], 7, Vs({ x_211, text_220, room_221, font_222, k_215, q_219, h_214 })); (void)f_226;
if (!tru(f_226)) { return (false); }
V e_227 = (tru(from_217) ? js_call(E[1].o->v[0], 3, Vs({ get(from_217, W[202], &C[161]), get(f_226, W[202], &C[162]), open_216 })) : get(f_226, W[202], &C[163])); (void)e_227;
V fw_228 = js_call(E[2].o->v[0], 2, Vs({ e_227, k_215 })); (void)fw_228;
V w_229 = (tru(from_217) ? js_call(E[1].o->v[0], 3, Vs({ js_add(fw_228, ((float)(6) * num(k_215))), get(f_226, W[234], &C[164]), open_216 })) : N((num(get(f_226, W[234], &C[165])) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_216 })))))); (void)w_229;
V hh_230 = (tru(from_217) ? js_call(E[1].o->v[0], 3, Vs({ N(mn(num(h_214), ((num(js_call(E[3].o->v[0], 1, Vs({ q_219 }))) * num(e_227)) + ((float)(6) * num(k_215))))), h_214, open_216 })) : N((num(h_214) * num(js_call(E[1].o->v[0], 3, Vs({ N(0.5f), N((float)(1)), open_216 })))))); (void)hh_230;
V my_231 = (tru(from_217) ? js_call(E[1].o->v[0], 3, Vs({ get(from_217, W[79], &C[166]), y_213, open_216 })) : y_213); (void)my_231;
float L_232 = (cx_212 - (num(w_229) / (float)(2))); (void)L_232;
V a0_233 = get(x_211, W[225], &C[167]); (void)a0_233;
V pill_234 = js_fn(w46, Vs({ x_211, val(L_232), my_231, hh_230, w_229 }), 5); (void)pill_234;
float a_235 = (num(a0_233) * num(js_call(E[4].o->v[0], 1, Vs({ N((num(open_216) * 1.5f)) })))); (void)a_235;
(void)js_mcall(x_211, W[208], M_save, 0, nullptr);
set(x_211, W[225], val(a_235), &C[168]);
(void)js_call(pill_234, 0, nullptr);
set(x_211, W[213], back_225, &C[169]);
(void)js_mcall(x_211, W[165], M_fill, 0, nullptr);
set(x_211, W[214], ink_223, &C[170]);
set(x_211, W[212], val((num(get(E[5].o->v[0], W[94], &C[171])) * num(k_215))), &C[172]);
(void)js_call(pill_234, 0, nullptr);
(void)js_mcall(x_211, W[216], M_stroke, 0, nullptr);
(void)js_call(pill_234, 0, nullptr);
(void)js_mcall(x_211, W[224], M_clip, 0, nullptr);
set(x_211, W[225], val((num(a0_233) * num(js_call(E[4].o->v[0], 1, Vs({ N(((num(open_216) * (float)(2)) - (float)(1))) }))))), &C[173]);
set(x_211, W[213], ink_223, &C[174]);
set(x_211, W[231], js_call(font_222, 1, Vs({ get(f_226, W[107], &C[175]) })), &C[176]);
set(x_211, W[237], S(W[236]), &C[177]);
set(x_211, W[239], S(W[238]), &C[178]);
(void)js_mcall(x_211, W[240], M_fillText, 3, Vs({ text_220, js_add(js_add(L_232, fw_228), (num(get(E[5].o->v[0], W[57], &C[179])) * num(k_215))), js_add(my_231, 0.5f) }));
(void)js_mcall(x_211, W[217], M_restore, 0, nullptr);
if (!tru(from_217)) { (void)js_mcall(x_211, W[208], M_save, 0, nullptr);
set(x_211, W[225], val(a_235), &C[180]); }
(void)js_call(E[6].o->v[0], 9, Vs({ x_211, N(((L_232 + (num(fw_228) / (float)(2))) + (num(js_call(E[1].o->v[0], 3, Vs({ N((float)(3)), N((float)(4)), open_216 }))) * num(k_215)))), N((num(my_231) - (((num(js_call(E[7].o->v[0], 1, Vs({ q_219 }))) - num(js_call(E[8].o->v[0], 1, Vs({ q_219 })))) / (float)(2)) * num(e_227)))), e_227, p_218, q_219, ink_223, dark_224, back_225 }));
if (!tru(from_217)) { (void)js_mcall(x_211, W[217], M_restore, 0, nullptr); }
return (true);
return 0;
}
static V w45(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b45(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF), (n > 13 ? A[13] : UNDEF), (n > 14 ? A[14] : UNDEF))); }
/* pill, circle-face.js:102 */
static V b48(V *E, V l_256) {
(void)js_mcall(E[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[0], W[235], M_roundRect, 5, Vs({ N((num(E[1]) - (num(E[2]) / (float)(2)))), N((num(E[3]) - (num(E[4]) / (float)(2)))), l_256, N(num(E[4])), N((num(E[4]) / (float)(2))) }));
(void)js_mcall(E[0], W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w48(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b48(E, (n > 0 ? A[0] : UNDEF))); }
/* meter, circle-face.js:101 */
static V b47(V *E, V x_236, V cx_237, float y_238, float k_239, float a_240, V part_241, V p_242, V q_243, V text_244, V font_245, V ink_246, V dark_247, V back_248) {
float u_249 = ((k_239 * (float)(390)) / (float)(360)); (void)u_249;
float w_250 = (num(get(E[0].o->v[0], W[85], &C[181])) * u_249); (void)w_250;
float h_251 = (num(get(E[0].o->v[0], W[121], &C[182])) * u_249); (void)h_251;
float e_252 = (mn(num(get(E[0].o->v[0], W[193], &C[183])), (num(get(E[0].o->v[0], W[194], &C[184])) / num(js_call(E[1].o->v[0], 1, Vs({ q_243 }))))) * u_249); (void)e_252;
float by_253 = (y_238 - ((num(js_add(js_add((((num(get(E[0].o->v[0], W[192], &C[185])) - num(get(E[0].o->v[0], W[79], &C[186]))) - num(get(E[0].o->v[0], W[193], &C[187]))) + (num(get(E[0].o->v[0], W[121], &C[188])) / (float)(2))), get(E[0].o->v[0], W[57], &C[189])), get(E[0].o->v[0], W[127], &C[190]))) / (float)(2)) * u_249)); (void)by_253;
V a0_254 = get(x_236, W[225], &C[191]); (void)a0_254;
V pill_255 = js_fn(w48, Vs({ x_236, cx_237, val(w_250), val(by_253), val(h_251) }), 5); (void)pill_255;
(void)js_mcall(x_236, W[208], M_save, 0, nullptr);
set(x_236, W[213], ink_246, &C[192]);
set(x_236, W[225], val(((num(a0_254) * a_240) * num(get(E[0].o->v[0], W[190], &C[193])))), &C[194]);
(void)js_call(pill_255, 1, Vs({ N(w_250) }));
set(x_236, W[225], val((num(a0_254) * a_240)), &C[195]);
if (((num(part_241) > (float)(0)))) { (void)js_call(pill_255, 1, Vs({ N(mx(h_251, (w_250 * num(js_call(E[2].o->v[0], 1, Vs({ part_241 })))))) })); }
set(x_236, W[242], S(W[241]), &C[196]);
set(x_236, W[231], js_call(font_245, 1, Vs({ N(((num(get(E[0].o->v[0], W[127], &C[197])) * (float)(390)) / (float)(360))) })), &C[198]);
set(x_236, W[237], S(W[243]), &C[199]);
set(x_236, W[239], S(W[238]), &C[200]);
(void)js_mcall(x_236, W[240], M_fillText, 3, Vs({ text_244, cx_237, N((by_253 + (num(js_add(js_add((num(get(E[0].o->v[0], W[121], &C[201])) / (float)(2)), get(E[0].o->v[0], W[57], &C[202])), (num(get(E[0].o->v[0], W[127], &C[203])) * 0.6f))) * u_249))) }));
(void)js_call(E[3].o->v[0], 9, Vs({ x_236, cx_237, N(((by_253 + ((num(get(E[0].o->v[0], W[192], &C[204])) - num(get(E[0].o->v[0], W[79], &C[205]))) * u_249)) - (((num(js_call(E[4].o->v[0], 1, Vs({ q_243 }))) - num(js_call(E[5].o->v[0], 1, Vs({ q_243 })))) / (float)(2)) * e_252))), N(e_252), p_242, q_243, ink_246, dark_247, back_248 }));
(void)js_mcall(x_236, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w47(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b47(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 ? A[12] : UNDEF))); }
/* at, circle-face.js:114 */
static V b51(V *E, V p_381, V hair_279) {
V u_276 = idx(p_381, 0); (void)u_276; V v_277 = idx(p_381, 1); (void)v_277; V w_278 = idx(p_381, 2); (void)w_278; return (tru(hair_279) ? js_arr(Vs({ js_add(E[0], ((num(u_276) * (0.5f + (0.5f * num(E[1])))) * num(E[2]))), js_add(E[3], (((num(E[4].o->v[0]) - num(E[5])) + ((num(v_277) - num(E[4].o->v[0])) * num(E[1]))) * num(E[2]))) }), 2) : ((eq(w_278, N((float)(0)))) ? js_arr(Vs({ js_add(E[0], (num(u_276) * num(E[2]))), js_add(E[3], (num(v_277) * num(E[2]))) }), 2) : ((eq(w_278, N((float)(2)))) ? js_arr(Vs({ js_add(E[0], (num(u_276) * num(E[2]))), js_add(E[3], ((num(v_277) - num(E[6])) * num(E[2]))) }), 2) : js_arr(Vs({ js_add(E[0], (num(u_276) * num(E[7]))), js_add(E[8], (num(v_277) * num(E[7]))) }), 2))));
}
static V w51(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b51(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:116 */
static V b52(V p_386) {
V u_282 = idx(p_386, 0); (void)u_282; V v_283 = idx(p_386, 1); (void)v_283; V w_284 = idx(p_386, 2); (void)w_284; return js_arr(Vs({ N((-num(u_282))), v_283, w_284 }), 3);
}
static V w52(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b52((n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:118 */
static V b53(V *E, V q_286) {
return js_call(E[0], 2, Vs({ q_286, B(eq(get(E[1], W[169], &C[224]), S(W[159]))) }));
}
static V w53(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b53(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:118 */
static V b54(V *E, V r_287, V i_288) {
if (tru(i_288)) { (void)({ V t_391 = E[0]; V t_392 = ({ V t_393 = js_arr(nullptr, 0); js_push_all(t_393, r_287); t_393; }); js_mcall(t_391, W[221], M_lineTo, t_392.o->n, t_392.o->v); }); } else { (void)({ V t_394 = E[0]; V t_395 = ({ V t_396 = js_arr(nullptr, 0); js_push_all(t_396, r_287); t_396; }); js_mcall(t_394, W[206], M_moveTo, t_395.o->n, t_395.o->v); }); }
return UNDEF;
}
static V w54(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b54(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dress, circle-face.js:112 */
static V b50(V *E, V x_258, V cx_259, V y_260, float c_261, V on_262, V ink_263, V dark_264, V back_265, V ey_266, float e_267, V h_268, V raise_269, float grow_270) {
if (raise_269.t == T_UNDEF) raise_269 = N((float)(0)); V shown_271 = get(x_258, W[225], &C[206]); (void)shown_271;
V tone_272 = js_objlit(KT[42], Vs({ ink_263, ink_263, ({ auto t_379 = back_265; tru(t_379) ? t_379 : dark_264; }) }), 3); (void)tone_272;
V rest_273 = (tru(js_mcall(on_262, W[244], M_includes, 1, Vs({ S(W[158]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_268, on_262 })), raise_269) : N((float)(0))); (void)rest_273;
V all_274 = ((tru(js_mcall(on_262, W[244], M_includes, 1, Vs({ S(W[158]) }))) && (tru(js_mcall(on_262, W[244], M_includes, 1, Vs({ S(W[159]) }))) || tru(js_mcall(on_262, W[244], M_includes, 1, Vs({ S(W[157]) }))))) ? ({ V t_380 = js_arr(nullptr, 0); js_push_all(t_380, on_262); js_push(t_380, S(W[177])); js_push_all(t_380, (tru(js_mcall(on_262, W[244], M_includes, 1, Vs({ S(W[159]) }))) ? js_arr(Vs({ S(W[176]) }), 1) : js_arr(nullptr, 0))); t_380; }) : on_262); (void)all_274;
V at_275 = js_fn(w51, Vs({ cx_259, val(grow_270), val(e_267), ey_266, O(E[1].o), raise_269, rest_273, val(c_261), y_260 }), 9); (void)at_275;
(void)js_mcall(x_258, W[208], M_save, 0, nullptr);
set(x_258, W[211], ({ auto t_382 = S(W[209]); set(x_258, W[210], t_382, &C[207]); t_382; }), &C[208]);
{ V l_383 = get(E[2].o->v[0], W[186], &C[209]); if (l_383.t != T_OBJ || l_383.o->kind != K_ARR) js_bad("for of"); else for (int i_384 = 0; i_384 < l_383.o->n; i_384++) { V l_280 = l_383.o->v[i_384]; (void)l_280; { if ((!tru(js_mcall(all_274, W[244], M_includes, 1, Vs({ get(l_280, W[169], &C[210]) }))) || ((eq(get(l_280, W[169], &C[211]), S(W[159]))) && ((grow_270 < 0.03f))))) { continue; }
V flip_281 = js_mcall(get(l_280, W[173], &C[212]), W[245], M_map, 1, Vs({ js_fn(w52, nullptr, 0) })); (void)flip_281;
{ V l_387 = ((eq(get(l_280, W[171], &C[213]), S(W[174]))) ? js_arr(Vs({ js_mcall(get(l_280, W[173], &C[214]), W[246], M_concat, 1, Vs({ js_mcall(flip_281, W[247], M_reverse, 0, nullptr) })) }), 1) : ((eq(get(l_280, W[171], &C[215]), S(W[166]))) ? js_arr(Vs({ get(l_280, W[173], &C[216]), flip_281 }), 2) : js_arr(Vs({ get(l_280, W[173], &C[217]) }), 1))); if (l_387.t != T_OBJ || l_387.o->kind != K_ARR) js_bad("for of"); else for (int i_388 = 0; i_388 < l_387.o->n; i_388++) { V pts_285 = l_387.o->v[i_388]; (void)pts_285; { set(x_258, W[225], ((eq(get(l_280, W[172], &C[218]), S(W[178]))) ? N((num(shown_271) * num(get(E[2].o->v[0], W[178], &C[219])))) : shown_271), &C[220]);
set(x_258, W[213], ({ auto t_390 = idx(tone_272, get(l_280, W[172], &C[221])); set(x_258, W[214], t_390, &C[222]); t_390; }), &C[223]);
(void)js_mcall(x_258, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(js_mcall(pts_285, W[245], M_map, 1, Vs({ js_fn(w53, Vs({ at_275, l_280 }), 2) })), W[204], M_forEach, 1, Vs({ js_fn(w54, Vs({ x_258 }), 1) }));
if ((eq(get(l_280, W[170], &C[225]), S(W[94])))) { set(x_258, W[212], val((num(get(l_280, W[85], &C[226])) * e_267)), &C[227]);
(void)js_mcall(x_258, W[216], M_stroke, 0, nullptr);
continue; }
(void)js_mcall(x_258, W[215], M_closePath, 0, nullptr);
(void)js_mcall(x_258, W[165], M_fill, 0, nullptr);
if (tru(get(l_280, W[134], &C[228]))) { set(x_258, W[214], idx(tone_272, get(l_280, W[134], &C[229])), &C[230]);
set(x_258, W[212], val((num(get(E[2].o->v[0], W[134], &C[231])) * e_267)), &C[232]);
(void)js_mcall(x_258, W[216], M_stroke, 0, nullptr); } } } } } } }
(void)js_mcall(x_258, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w50(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b50(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? num(A[9]) : NAN), (n > 10 ? A[10] : UNDEF), (n > 11 ? A[11] : UNDEF), (n > 12 && A[12].t != T_UNDEF ? num(A[12]) : (float)(1)))); }
/* small, circle-face.js:127 */
static float b57(V *E, V x_301, V cx_302, V cy_303, float h_304, V ink_305, V dark_306) {
float r_307 = (h_304 * num(get(get(E[0].o->v[0], W[32], &C[233]), W[92], &C[234]))); (void)r_307;
(void)js_call(E[1].o->v[0], 9, Vs({ x_301, cx_302, cy_303, N(r_307), ({ V t_397 = js_objlit(nullptr, nullptr, 0); js_assign(t_397, E[2].o->v[0]); js_put(t_397, W[107], N((num(idx(get(get(E[0].o->v[0], W[32], &C[235]), W[103], &C[236]), 0)) / num(get(E[0].o->v[0], W[103], &C[237]))))); js_put(t_397, W[108], N((num(idx(get(get(E[0].o->v[0], W[32], &C[238]), W[103], &C[239]), 1)) / num(get(E[0].o->v[0], W[103], &C[240]))))); t_397; }), E[3].o->v[0], ink_305, dark_306, NUL_() }));
return (((float)(2) * num(js_add(get(E[0].o->v[0], W[28], &C[241]), (float)(1)))) * r_307);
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
return ({ V t_399 = js_objlit(nullptr, nullptr, 0); js_assign(t_399, E[0].o->v[0]); js_assign(t_399, ((!tru(idx(E[1], n_54)) && ((num(get(E[2].o->v[0], W[90], &C[253])) >= (float)(0)))) ? idx(idx(get(E[3].o->v[0], W[117], &C[254]), get(E[2].o->v[0], W[90], &C[255])), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_399, ({ auto t_400 = idx(E[1], n_54); tru(t_400) ? t_400 : js_objlit(nullptr, nullptr, 0); })); t_399; });
}
static V w7(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b7(E, (n > 0 ? A[0] : UNDEF))); }
/* some, circle-face.js:12 */
static V b8(V q_55) {
return js_add(idx(q_55, 0), (js_random() * (num(idx(q_55, 1)) - num(idx(q_55, 0)))));
}
static V w8(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b8((n > 0 ? A[0] : UNDEF))); }
/* off, circle-face.js:18 */
static bool b10(V *E) {
return !!(tru(get(E[0], W[248], &C[256])) && tru(js_mcall(E[0], W[248], M_none, 0, nullptr)));
}
static V w10(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b10(E)); }
/* has, circle-face.js:19 */
static V b11(V *E) {
bool on_59 = (!tru(js_call(E[0].o->v[0], 0, nullptr))); (void)on_59;
return js_objlit(KT[44], Vs({ ({ auto t_401 = B(on_59); tru(t_401) ? js_mcall(E[1], W[249], M_none, 1, Vs({ S(W[74]) })) : t_401; }), ({ auto t_402 = B(on_59); tru(t_402) ? js_mcall(E[1], W[249], M_none, 1, Vs({ S(W[75]) })) : t_402; }), ({ auto t_403 = B(on_59); tru(t_403) ? js_mcall(E[1], W[249], M_none, 1, Vs({ S(W[78]) })) : t_403; }), ({ auto t_404 = B(on_59); tru(t_404) ? js_mcall(E[1], W[249], M_none, 1, Vs({ S(W[77]) })) : t_404; }) }), 4);
return UNDEF;
}
static V w11(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b11(E)); }
/* a function, circle-face.js:20 */
static V b13(V *E, V q_60) {
return js_mcall(E[0], W[249], M_none, 1, Vs({ q_60 }));
}
static V w13(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b13(E, (n > 0 ? A[0] : UNDEF))); }
/* wears, circle-face.js:20 */
static V b12(V *E) {
return (tru(js_call(E[0].o->v[0], 0, nullptr)) ? js_arr(nullptr, 0) : js_mcall(get(E[1].o->v[0], W[179], &C[257]), W[250], M_filter, 1, Vs({ js_fn(w13, Vs({ E[2] }), 1) })));
}
static V w12(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b12(E)); }
/* seat, circle-face.js:22 */
static V b14(V *E, V h_61, V on_62) {
return idx(get(E[0].o->v[0], W[158], &C[258]), (tru(js_mcall(on_62, W[244], M_includes, 1, Vs({ S(W[159]) }))) ? S(W[159]) : (tru(get(h_61, W[74], &C[259])) ? S(W[74]) : (tru(get(h_61, W[75], &C[260])) ? S(W[75]) : S(W[76])))));
}
static V w14(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b14(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* up, circle-face.js:23 */
static V b15(V *E, V h_63, V on_64) {
return (tru(js_mcall(on_64, W[244], M_includes, 1, Vs({ S(W[158]) }))) ? js_add(js_call(E[0].o->v[0], 2, Vs({ h_63, on_64 })), get(get(E[1].o->v[0], W[158], &C[261]), W[162], &C[262])) : N(mx(mx(num(js_call(E[2].o->v[0], 1, Vs({ h_63 }))), num((tru(js_mcall(on_64, W[244], M_includes, 1, Vs({ S(W[157]) }))) ? get(E[1].o->v[0], W[181], &C[263]) : N((float)(0))))), num((tru(js_mcall(on_64, W[244], M_includes, 1, Vs({ S(W[159]) }))) ? get(E[1].o->v[0], W[159], &C[264]) : N((float)(0)))))));
}
static V w15(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b15(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* neck, circle-face.js:24 */
static V b16(V *E, V h_65) {
return (tru(get(h_65, W[77], &C[265])) ? js_add(get(get(E[0].o->v[0], W[184], &C[266]), W[77], &C[267]), (tru(get(h_65, W[78], &C[268])) ? get(get(E[0].o->v[0], W[184], &C[269]), W[164], &C[270]) : N((float)(0)))) : (tru(get(h_65, W[78], &C[271])) ? get(get(E[0].o->v[0], W[184], &C[272]), W[78], &C[273]) : get(get(E[0].o->v[0], W[184], &C[274]), W[76], &C[275])));
}
static V w16(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b16(E, (n > 0 ? A[0] : UNDEF))); }
/* down, circle-face.js:25 */
static V b17(V *E, V h_66, V on_67) {
return (tru(js_mcall(on_67, W[244], M_includes, 1, Vs({ S(W[156]) }))) ? js_add(js_call(E[0], 1, Vs({ h_66 })), ((num(get(E[1].o->v[0], W[182], &C[276])) * num(get(E[1].o->v[0], W[107], &C[277]))) / (float)(15))) : js_call(E[2].o->v[0], 1, Vs({ h_66 })));
}
static V w17(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b17(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-face.js:25 */
static V b19(V *E, V q_69) {
return ({ auto t_407 = idx(get(E[0].o->v[0], W[185], &C[279]), q_69); tru(t_407) ? t_407 : N((float)(0)); });
}
static V w19(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b19(E, (n > 0 ? A[0] : UNDEF))); }
/* out, circle-face.js:25 */
static float b18(V *E, V on_68) {
return ({ V t_405 = ({ V t_406 = js_arr(nullptr, 0); js_push(t_406, js_add(get(E[0].o->v[0], W[28], &C[278]), (float)(1))); js_push_all(t_406, js_mcall(on_68, W[245], M_map, 1, Vs({ js_fn(w19, Vs({ O(E[1].o) }), 1) }))); t_406; }); js_minmax(true, t_405.o->n, t_405.o->v); });
}
static V w18(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b18(E, (n > 0 ? A[0] : UNDEF))); }
/* top, circle-face.js:26 */
static V b20(V *E, V h_70) {
return (tru(get(h_70, W[74], &C[280])) ? get(get(E[0].o->v[0], W[136], &C[281]), W[74], &C[282]) : (tru(get(h_70, W[75], &C[283])) ? get(get(E[0].o->v[0], W[136], &C[284]), W[75], &C[285]) : get(get(E[0].o->v[0], W[136], &C[286]), W[76], &C[287])));
}
static V w20(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b20(E, (n > 0 ? A[0] : UNDEF))); }
/* bottom, circle-face.js:26 */
static V b21(V *E, V h_71) {
return (tru(get(h_71, W[77], &C[288])) ? get(get(E[0].o->v[0], W[137], &C[289]), W[77], &C[290]) : (tru(get(h_71, W[78], &C[291])) ? get(get(E[0].o->v[0], W[137], &C[292]), W[78], &C[293]) : get(get(E[0].o->v[0], W[137], &C[294]), W[76], &C[295])));
}
static V w21(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b21(E, (n > 0 ? A[0] : UNDEF))); }
/* light, circle-face.js:32 */
static float b24(V c_86) {
V v_87 = N(js_parseint(js_mcall(c_86, W[251], M_slice, 1, Vs({ N((float)(1)) })), (float)(16))); (void)v_87;
return ((((float)((int32_t)num(v_87) >> (int32_t)(float)(16)) * 0.3f) + ((float)((int32_t)(float)((int32_t)num(v_87) >> (int32_t)(float)(8)) & (int32_t)(float)(255)) * 0.59f)) + ((float)((int32_t)num(v_87) & (int32_t)(float)(255)) * 0.11f));
return 0;
}
static V w24(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b24((n > 0 ? A[0] : UNDEF))); }
/* a function, circle-face.js:35 */
static float b26(V *E, V m_94) {
return ((((num(idx(idx(E[0], 0), m_94)) * num(E[1])) * num(E[1])) + ((((float)(2) * num(idx(idx(E[0], 1), m_94))) * num(E[1])) * num(E[2]))) + ((num(idx(idx(E[0], 2), m_94)) * num(E[2])) * num(E[2])));
}
static V w26(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b26(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, circle-face.js:35 */
static V b25(V p_88, float n_89) {
V l_90 = js_arr(nullptr, 0); (void)l_90;
{ int i_91 = 0; (void)i_91; for (; (((float)(i_91) <= n_89)); i_91++) { float t_92 = ((float)(i_91) / n_89); (void)t_92;
float v_93 = ((float)(1) - t_92); (void)v_93;
(void)js_mcall(l_90, W[219], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[245], M_map, 1, Vs({ js_fn(w26, Vs({ p_88, val(v_93), val(t_92) }), 3) })) })); } }
return l_90;
return UNDEF;
}
static V w25(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b25((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* span, circle-face.js:86 */
static V b42(V *E, V q_197) {
return js_add(js_call(E[0].o->v[0], 1, Vs({ q_197 })), js_call(E[1].o->v[0], 1, Vs({ q_197 })));
}
static V w42(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b42(E, (n > 0 ? A[0] : UNDEF))); }
/* faceWide, circle-face.js:87 */
static float b43(V *E, float e_198, float k_199) {
return (tru(js_call(E[0].o->v[0], 0, nullptr)) ? (((num(get(E[1].o->v[0], W[126], &C[296])) - ((float)(2) * num(get(E[1].o->v[0], W[57], &C[297])))) / (float)(2)) * k_199) : (num(get(E[1].o->v[0], W[125], &C[298])) * e_198));
}
static V w43(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b43(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* meterHigh, circle-face.js:107 */
static float b49(V *E, float k_257) {
return (((num(js_add((num(js_add(js_add(js_add((num(get(E[0].o->v[0], W[121], &C[301])) / (float)(2)), get(E[0].o->v[0], W[57], &C[302])), get(E[0].o->v[0], W[127], &C[303])), get(E[0].o->v[0], W[79], &C[304]))) - num(get(E[0].o->v[0], W[192], &C[305]))), get(E[0].o->v[0], W[193], &C[306]))) * k_257) * (float)(390)) / (float)(360));
}
static V w49(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b49(E, (n > 0 ? num(A[0]) : NAN))); }
/* lips, circle-face.js:124 */
static V b55(V *E, V h_289, V p_290) {
return ((tru(get(h_289, W[77], &C[307])) && tru(p_290)) ? js_add(js_add(js_add((tru(get(h_289, W[78], &C[308])) ? get(get(E[0].o->v[0], W[77], &C[309]), W[95], &C[310]) : get(get(E[0].o->v[0], W[77], &C[311]), W[79], &C[312])), ((fabsf(num(get(p_290, W[101], &C[313]))) * num(get(get(E[0].o->v[0], W[77], &C[314]), W[96], &C[315]))) / (float)(2))), mx((float)(0), num(get(p_290, W[102], &C[316])))), (num(get(get(E[0].o->v[0], W[77], &C[317]), W[85], &C[318])) / (float)(2))) : N((float)(0)));
}
static V w55(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b55(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* dressed, circle-face.js:125 */
static V b56(V *E, V x_291, V cx_292, V ey_293, V e_294, V on_295, V ink_296, V dark_297, V back_298, V h_299, V p_300) {
return js_call(E[0].o->v[0], 12, Vs({ x_291, cx_292, js_add(ey_293, (mx(num(js_call(E[1], 1, Vs({ h_299 }))), num(js_add(js_call(E[2], 2, Vs({ h_299, p_300 })), get(E[3].o->v[0], W[183], &C[319])))) * num(e_294))), N(((num(get(E[3].o->v[0], W[107], &C[320])) * num(e_294)) / (float)(15))), on_295, ink_296, dark_297, back_298, ey_293, e_294, h_299, N(((tru(get(h_299, W[74], &C[321])) && tru(p_300)) ? ((num(js_add(get(p_300, W[98], &C[322]), get(p_300, W[99], &C[323]))) / (float)(2)) * num(get(get(E[4].o->v[0], W[74], &C[324]), W[86], &C[325]))) : (float)(0))) }));
}
static V w56(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b56(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* smallWide, circle-face.js:128 */
static float b58(V *E, float h_308) {
return ((((float)(2) * num(js_add(get(E[0].o->v[0], W[28], &C[326]), (float)(1)))) * h_308) * num(get(get(E[0].o->v[0], W[32], &C[327]), W[92], &C[328])));
}
static V w58(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b58(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, circle-face.js:5 */
static V b4(V api_1) {
Obj *F_2 = box(UNDEF); Obj *LID_3 = box(UNDEF); Obj *TAU_4 = box(UNDEF); Obj *mx_5 = box(UNDEF); Obj *cl_6 = box(UNDEF); Obj *REST_7 = box(UNDEF); Obj *BAR_9 = box(UNDEF); Obj *CL_10 = box(UNDEF); Obj *SELF_11 = box(UNDEF); Obj *by_12 = box(UNDEF); Obj *some_14 = box(UNDEF); Obj *off_16 = box(UNDEF); Obj *has_17 = box(UNDEF); Obj *wears_18 = box(UNDEF); Obj *seat_19 = box(UNDEF); Obj *up_20 = box(UNDEF); Obj *down_22 = box(UNDEF); Obj *out_23 = box(UNDEF); Obj *top_24 = box(UNDEF); Obj *bottom_25 = box(UNDEF); Obj *light_28 = box(UNDEF); Obj *curve_29 = box(UNDEF); Obj *lashes_30 = box(UNDEF); Obj *mouth_32 = box(UNDEF); Obj *draw_33 = box(UNDEF); Obj *span_34 = box(UNDEF); Obj *faceWide_35 = box(UNDEF); Obj *barFits_36 = box(UNDEF); Obj *MT_38 = box(UNDEF); Obj *ROOT_41 = box(UNDEF); Obj *dress_42 = box(UNDEF); Obj *NONE_45 = box(UNDEF); V self_15 = js_fn(w9, Vs({ O(has_17), O(by_12), O(SELF_11), O(some_14) }), 4); (void)self_15; V place_26 = js_fn(w22, Vs({ O(wears_18), O(up_20), O(down_22), O(F_2), O(CL_10) }), 5); (void)place_26; V between_27 = js_fn(w23, Vs({ O(wears_18), O(up_20), O(down_22), O(out_23) }), 4); (void)between_27; bset(lashes_30, js_fn(w27, Vs({ O(F_2), O(mx_5), O(curve_29), O(TAU_4) }), 4)); V smile_31 = js_fn(w30, nullptr, 0); (void)smile_31; bset(mouth_32, js_fn(w32, Vs({ O(F_2) }), 1)); bset(draw_33, js_fn(w35, Vs({ O(off_16), O(light_28), api_1, O(wears_18), O(mx_5), O(LID_3), O(F_2), O(TAU_4), O(cl_6), O(lashes_30), O(mouth_32) }), 11)); bset(barFits_36, js_fn(w44, Vs({ O(BAR_9), O(span_34), O(faceWide_35) }), 3)); V bar_37 = js_fn(w45, Vs({ O(barFits_36), O(mx_5), O(faceWide_35), O(span_34), O(cl_6), O(BAR_9), O(draw_33), O(bottom_25), O(top_24) }), 9); (void)bar_37; V meter_39 = js_fn(w47, Vs({ O(MT_38), O(span_34), O(cl_6), O(draw_33), O(bottom_25), O(top_24) }), 6); (void)meter_39; bset(dress_42, js_fn(w50, Vs({ O(seat_19), O(ROOT_41), O(CL_10) }), 3)); V small_46 = js_fn(w57, Vs({ O(F_2), O(draw_33), O(REST_7), O(NONE_45) }), 4); (void)small_46; 
bset(F_2, get(get(js_global("window"), W[200], &C[242]), W[195], &C[243]));
bset(LID_3, get(get(js_global("window"), W[200], &C[244]), W[196], &C[245]));
bset(TAU_4, val((3.14159265f * (float)(2))));
bset(mx_5, js_fn(w5, nullptr, 0));
bset(cl_6, js_fn(w6, nullptr, 0));
bset(REST_7, ({ V t_398 = js_objlit(nullptr, nullptr, 0); js_put(t_398, W[222], N((float)(0))); js_put(t_398, W[223], N((float)(0))); js_put(t_398, W[107], N((float)(0))); js_put(t_398, W[108], N((float)(0))); js_put(t_398, W[105], get(F_2->v[0], W[135], &C[246])); js_put(t_398, W[110], N((float)(0))); js_put(t_398, W[109], N((float)(0))); js_put(t_398, W[106], N((float)(0))); js_put(t_398, W[218], N((float)(0))); js_assign(t_398, get(F_2->v[0], W[138], &C[247])); t_398; }));
V MOODS_8 = get(F_2->v[0], W[141], &C[248]); (void)MOODS_8;
bset(BAR_9, get(F_2->v[0], W[145], &C[249]));
bset(CL_10, get(get(js_global("window"), W[200], &C[250]), W[197], &C[251]));
bset(SELF_11, get(F_2->v[0], W[142], &C[252]));
bset(by_12, js_objlit(KT[43], Vs({ N((float)((-1))), N((float)(0)), N((float)(0)) }), 3));
V mood_13 = js_fn(w7, Vs({ O(REST_7), MOODS_8, O(by_12), O(SELF_11) }), 4); (void)mood_13;
bset(some_14, js_fn(w8, nullptr, 0));

bset(off_16, js_fn(w10, Vs({ api_1 }), 1));
bset(has_17, js_fn(w11, Vs({ O(off_16), api_1 }), 2));
bset(wears_18, js_fn(w12, Vs({ O(off_16), O(CL_10), api_1 }), 3));
bset(seat_19, js_fn(w14, Vs({ O(CL_10) }), 1));
bset(up_20, js_fn(w15, Vs({ O(seat_19), O(CL_10), O(top_24) }), 3));
V neck_21 = js_fn(w16, Vs({ O(CL_10) }), 1); (void)neck_21;
bset(down_22, js_fn(w17, Vs({ neck_21, O(CL_10), O(bottom_25) }), 3));
bset(out_23, js_fn(w18, Vs({ O(F_2), O(CL_10) }), 2));
bset(top_24, js_fn(w20, Vs({ O(F_2) }), 1));
bset(bottom_25, js_fn(w21, Vs({ O(F_2) }), 1));


bset(light_28, js_fn(w24, nullptr, 0));
bset(curve_29, js_fn(w25, nullptr, 0));




bset(span_34, js_fn(w42, Vs({ O(top_24), O(bottom_25) }), 2));
bset(faceWide_35, js_fn(w43, Vs({ O(off_16), O(BAR_9) }), 2));


bset(MT_38, get(get(js_global("window"), W[200], &C[299]), W[199], &C[300]));

V meterHigh_40 = js_fn(w49, Vs({ O(MT_38) }), 1); (void)meterHigh_40;
bset(ROOT_41, val((-2.2f)));

V lips_43 = js_fn(w55, Vs({ O(F_2) }), 1); (void)lips_43;
V dressed_44 = js_fn(w56, Vs({ O(dress_42), neck_21, lips_43, O(CL_10), O(F_2) }), 5); (void)dressed_44;
bset(NONE_45, js_objlit(nullptr, nullptr, 0));

V smallWide_47 = js_fn(w58, Vs({ O(F_2) }), 1); (void)smallWide_47;
return js_objlit(KT[45], Vs({ off_16->v[0], draw_33->v[0], mouth_32->v[0], smile_31, seat_19->v[0], place_26, between_27, wears_18->v[0], dress_42->v[0], dressed_44, up_20->v[0], down_22->v[0], out_23->v[0], CL_10->v[0], bar_37, barFits_36->v[0], meter_39, meterHigh_40, self_15, get(SELF_11->v[0], W[120], &C[329]), mood_13, top_24->v[0], bottom_25->v[0], MOODS_8, BAR_9->v[0], has_17->v[0], small_46, smallWide_47, REST_7->v[0], get(F_2->v[0], W[139], &C[330]), get(F_2->v[0], W[143], &C[331]), get(F_2->v[0], W[144], &C[332]) }), 32);
return UNDEF;
}
static V w4(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b4((n > 0 ? A[0] : UNDEF))); }
/* the script circle-face.js */
static void s59(void) {
set(js_global("window"), W[274], js_fn(w4, nullptr, 0), &C[333]);

}
/* cl, his-hand.js:4 */
static float b62(V v_412) {
return mx((float)(0), mn((float)(1), num(v_412)));
}
static V w62(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b62((n > 0 ? A[0] : UNDEF))); }
/* at, his-hand.js:8 */
static V b66(V *E, V p_444) {
V u_432 = idx(p_444, 0); (void)u_432; V v_433 = idx(p_444, 1); (void)v_433; return js_arr(Vs({ js_add(get(E[0], W[275], &C[338]), ((((num(u_432) * num(get(E[0], W[66], &C[339]))) * num(E[1])) - (num(v_433) * num(E[2]))) * num(get(E[0], W[276], &C[340])))), js_add(get(E[0], W[79], &C[341]), ((((num(u_432) * num(get(E[0], W[66], &C[342]))) * num(E[2])) + (num(v_433) * num(E[1]))) * num(get(E[0], W[276], &C[343])))) }), 2);
}
static V w66(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b66(E, (n > 0 ? A[0] : UNDEF))); }
/* p, his-hand.js:5 */
static V b64(V *E, V i_416) {
return idx(E[0], mx((float)(0), mn((js_len(E[0]) - (float)(1)), num(i_416))));
}
static V w64(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b64(E, (n > 0 ? A[0] : UNDEF))); }
/* smooth, his-hand.js:5 */
static V b63(V x_413, V P_414) {
V p_415 = js_fn(w64, Vs({ P_414 }), 1); (void)p_415;
(void)js_mcall(x_413, W[205], M_beginPath, 0, nullptr);
(void)({ V t_447 = x_413; V t_448 = ({ V t_449 = js_arr(nullptr, 0); js_push_all(t_449, idx(P_414, 0)); t_449; }); js_mcall(t_447, W[206], M_moveTo, t_448.o->n, t_448.o->v); });
{ int i_417 = 0; (void)i_417; for (; (((float)((i_417 + 1)) < js_len(P_414))); i_417++) { V a_418 = js_call(p_415, 1, Vs({ N((float)((i_417 - 1))) })); (void)a_418; V b_419 = js_call(p_415, 1, Vs({ N((float)(i_417)) })); (void)b_419; V c_420 = js_call(p_415, 1, Vs({ N((float)((i_417 + 1))) })); (void)c_420; V d_421 = js_call(p_415, 1, Vs({ N((float)((i_417 + 2))) })); (void)d_421;
(void)({ V t_450 = x_413; V t_451 = ({ V t_452 = js_arr(nullptr, 0); js_push(t_452, js_add(idx(b_419, 0), ((num(idx(c_420, 0)) - num(idx(a_418, 0))) / (float)(6)))); js_push(t_452, js_add(idx(b_419, 1), ((num(idx(c_420, 1)) - num(idx(a_418, 1))) / (float)(6)))); js_push(t_452, N((num(idx(c_420, 0)) - ((num(idx(d_421, 0)) - num(idx(b_419, 0))) / (float)(6))))); js_push(t_452, N((num(idx(c_420, 1)) - ((num(idx(d_421, 1)) - num(idx(b_419, 1))) / (float)(6))))); js_push_all(t_452, c_420); t_452; }); js_mcall(t_450, W[277], M_bezierCurveTo, t_451.o->n, t_451.o->v); }); } }
return UNDEF;
}
static V w63(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b63((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b68(V *E, V k_436) {
return js_add(idx(E[0], k_436), ((num(js_add(idx(idx(get(PT_408, W[187], &C[353]), E[1]), k_436), ((num(idx(idx(get(PT_408, W[188], &C[354]), E[1]), k_436)) - num(idx(idx(get(PT_408, W[187], &C[355]), E[1]), k_436))) * num(E[2])))) - num(idx(E[0], k_436))) * num(E[3])));
}
static V w68(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b68(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, his-hand.js:10 */
static V b67(V *E, V o_434, V i_435) {
return js_call(E[0], 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[245], M_map, 1, Vs({ js_fn(w68, Vs({ o_434, i_435, val(num(E[1])), val(num(E[2])) }), 4) })) }));
}
static V w67(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b67(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, his-hand.js:11 */
static V b69(V *E, V k_439) {
return js_add(idx(E[0], k_439), ((num(idx(E[1], k_439)) - num(idx(E[0], k_439))) * num(E[2])));
}
static V w69(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b69(E, (n > 0 ? A[0] : UNDEF))); }
/* draw, his-hand.js:7 */
static V b65(V x_422, V H_423, V ink_424, V back_425) {
float co_426 = cosf(num(get(H_423, W[92], &C[334]))); (void)co_426;
float si_427 = sinf(num(get(H_423, W[92], &C[335]))); (void)si_427;
float c_428 = b62(get(H_423, W[187], &C[336])); (void)c_428;
float f_429 = b62(get(H_423, W[188], &C[337])); (void)f_429;
V at_430 = js_fn(w66, Vs({ H_423, val(co_426), val(si_427) }), 3); (void)at_430;
(void)js_mcall(x_422, W[208], M_save, 0, nullptr);
set(x_422, W[211], ({ auto t_445 = S(W[209]); set(x_422, W[210], t_445, &C[344]); t_445; }), &C[345]);
set(x_422, W[214], ink_424, &C[346]);
set(x_422, W[213], back_425, &C[347]);
set(x_422, W[212], val(((num(get(PT_408, W[94], &C[348])) * num(get(H_423, W[276], &C[349]))) * num(({ auto t_446 = get(H_423, W[94], &C[350]); tru(t_446) ? t_446 : N((float)(1)); })))), &C[351]);
(void)b63(x_422, js_mcall(get(PT_408, W[91], &C[352]), W[245], M_map, 1, Vs({ js_fn(w67, Vs({ at_430, val(f_429), val(c_428) }), 3) })));
(void)js_mcall(x_422, W[165], M_fill, 0, nullptr);
(void)js_mcall(x_422, W[216], M_stroke, 0, nullptr);
float fold_431 = b62(N((((float)(2) * c_428) - (float)(1)))); (void)fold_431;
if (((fold_431 > (float)(0)))) { { V l_453 = get(PT_408, W[189], &C[356]); if (l_453.t != T_OBJ || l_453.o->kind != K_ARR) js_bad("for of"); else for (int i_454 = 0; i_454 < l_453.o->n; i_454++) { V t_455 = l_453.o->v[i_454]; V a_437 = idx(t_455, 0); (void)a_437; V b_438 = idx(t_455, 1); (void)b_438; { (void)b63(x_422, js_arr(Vs({ js_call(at_430, 1, Vs({ a_437 })), js_call(at_430, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[245], M_map, 1, Vs({ js_fn(w69, Vs({ a_437, b_438, val(fold_431) }), 3) })) })) }), 2));
(void)js_mcall(x_422, W[216], M_stroke, 0, nullptr); } } } }
(void)js_mcall(x_422, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w65(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b65((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, his-hand.js:13 */
static V b70(V x_440, V H_441, V ink_442, V back_443) {
return b65(x_440, ({ V t_456 = js_objlit(nullptr, nullptr, 0); js_put(t_456, W[187], N((float)(1))); js_put(t_456, W[188], N((float)(1))); js_assign(t_456, H_441); t_456; }), ink_442, back_443);
}
static V w70(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b70((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* the script his-hand.js */
static void s71(void) {
draw_411 = js_fn(w65, nullptr, 0); 
PT_408 = get(get(js_global("window"), W[200], &C[357]), W[198], &C[358]);
cl_409 = js_fn(w62, nullptr, 0);
smooth_410 = js_fn(w63, nullptr, 0);

set(js_global("window"), W[279], js_objlit(KT[46], Vs({ draw_411, js_fn(w70, nullptr, 0), get(PT_408, W[24], &C[359]) }), 3), &C[360]);

}
/* a function, clock-faces.js:26 */
static V b80(V *E, V q_500, V i_501) {
if (!tru(i_501)) { (void)js_mcall(E[0], W[206], M_moveTo, 2, Vs({ idx(q_500, 0), idx(q_500, 1) })); } else { if (((js_len(q_500) == (float)(2)))) { (void)js_mcall(E[0], W[221], M_lineTo, 2, Vs({ idx(q_500, 0), idx(q_500, 1) })); } else { if (((js_len(q_500) == (float)(6)))) { (void)js_mcall(E[0], W[277], M_bezierCurveTo, 6, Vs({ idx(q_500, 0), idx(q_500, 1), idx(q_500, 2), idx(q_500, 3), idx(q_500, 4), idx(q_500, 5) })); } else { (void)js_mcall(E[0], W[215], M_closePath, 0, nullptr); } } }
return UNDEF;
}
static V w80(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b80(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* digit, clock-faces.js:24 */
static V b79(V g_489, V n_490, V x_491, V y_492, float h_493, float pen_494, V ink_495, V r_496, V sx_497, V rim_498) {
float k_499 = (h_493 / (float)(100)); (void)k_499;
(void)js_mcall(g_489, W[208], M_save, 0, nullptr);
(void)js_mcall(g_489, W[280], M_translate, 2, Vs({ x_491, y_492 }));
if (tru(r_496)) { (void)js_mcall(g_489, W[281], M_rotate, 1, Vs({ r_496 })); }
(void)js_mcall(g_489, W[282], M_scale, 2, Vs({ N((k_499 * mx(0.04f, num(sx_497)))), N(k_499) }));
(void)js_mcall(g_489, W[280], M_translate, 2, Vs({ N((float)((-30))), N((float)((-50))) }));
set(g_489, W[211], ({ auto t_673 = S(W[209]); set(g_489, W[210], t_673, &C[361]); t_673; }), &C[362]);
(void)js_mcall(g_489, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(idx(DIGITS_468, n_490), W[204], M_forEach, 1, Vs({ js_fn(w80, Vs({ g_489 }), 1) }));
if (tru(rim_498)) { set(g_489, W[214], DARK_458, &C[363]);
set(g_489, W[212], val(((pen_494 + (float)(9)) / k_499)), &C[364]);
(void)js_mcall(g_489, W[216], M_stroke, 0, nullptr); }
set(g_489, W[214], ink_495, &C[365]);
set(g_489, W[212], val((pen_494 / k_499)), &C[366]);
(void)js_mcall(g_489, W[216], M_stroke, 0, nullptr);
(void)js_mcall(g_489, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w79(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b79((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF), (n > 9 ? A[9] : UNDEF))); }
/* number, clock-faces.js:29 */
static V b81(V g_502, float v_503, V two_504, float x_505, V y_506, float h_507, V pen_508, V gap_509, V ink_510) {
V wide_511 = js_add((h_507 * 0.6f), gap_509); (void)wide_511;
V both_512 = ({ auto t_674 = two_504; tru(t_674) ? t_674 : B((v_503 > (float)(9))); }); (void)both_512;
if (tru(both_512)) { (void)b79(g_502, N(floorf((v_503 / (float)(10)))), N((x_505 - (num(wide_511) / (float)(2)))), y_506, h_507, num(pen_508), ink_510, N((float)(0)), N((float)(1)), B(false)); }
(void)b79(g_502, N(fmodf(v_503, (float)(10))), N((tru(both_512) ? (x_505 + (num(wide_511) / (float)(2))) : x_505)), y_506, h_507, num(pen_508), ink_510, N((float)(0)), N((float)(1)), B(false));
return UNDEF;
}
static V w81(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b81((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? num(A[5]) : NAN), (n > 6 ? A[6] : UNDEF), (n > 7 ? A[7] : UNDEF), (n > 8 ? A[8] : UNDEF))); }
/* disc, clock-faces.js:30 */
static V b82(V g_513, V x_514, V y_515, V r_516, V c_517) {
if (((num(r_516) <= (float)(0)))) { return UNDEF; }
set(g_513, W[213], c_517, &C[367]);
(void)js_mcall(g_513, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_513, W[207], M_arc, 5, Vs({ x_514, y_515, r_516, N((float)(0)), N(TAU_462) }));
(void)js_mcall(g_513, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w82(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b82((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* px, clock-faces.js:8 */
static float b77(V a_485, float r_486) {
return (sinf(num(a_485)) * r_486);
}
static V w77(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b77((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* py, clock-faces.js:8 */
static float b78(V a_487, float r_488) {
return ((-cosf(num(a_487))) * r_488);
}
static V w78(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b78((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* ball, clock-faces.js:36 */
static V b86(V g_534, V a_535, V r_536) {
if (((num(r_536) > (float)(0)))) { (void)({ auto a_675 = g_534; auto a_676 = N(b77(a_535, EDGE_475)); auto a_677 = N(b78(a_535, EDGE_475)); auto a_678 = js_add(r_536, 3.5f); auto a_679 = DARK_458; b82(a_675, a_676, a_677, a_678, a_679); });
(void)({ auto a_680 = g_534; auto a_681 = N(b77(a_535, EDGE_475)); auto a_682 = N(b78(a_535, EDGE_475)); auto a_683 = r_536; auto a_684 = LIGHT_459; b82(a_680, a_681, a_682, a_683, a_684); }); }
return UNDEF;
}
static V w86(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b86((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* cl, clock-faces.js:8 */
static float b74(V v_479) {
return mx((float)(0), mn((float)(1), num(v_479)));
}
static V w74(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b74((n > 0 ? A[0] : UNDEF))); }
/* ease, clock-faces.js:8 */
static float b76(V v_483) {
float k_484 = b74(v_483); (void)k_484;
return ((k_484 * k_484) * ((float)(3) - ((float)(2) * k_484)));
return 0;
}
static V w76(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b76((n > 0 ? A[0] : UNDEF))); }
/* mix, clock-faces.js:8 */
static float b75(float a_480, float b_481, float k_482) {
return (a_480 + ((b_481 - a_480) * k_482));
}
static V w75(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b75((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* part, clock-faces.js:33 */
static V b85(V g_530, float a_531, V f_532) {
V was_533 = get(g_530, W[225], &C[368]); (void)was_533;
set(g_530, W[225], val((num(was_533) * a_531)), &C[369]);
(void)js_call(f_532, 0, nullptr);
set(g_530, W[225], was_533, &C[370]);
return UNDEF;
}
static V w85(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b85((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* ring, clock-faces.js:32 */
static V b84(V g_524, V x_525, V y_526, V r_527, V w_528, V c_529) {
set(g_524, W[214], c_529, &C[371]);
set(g_524, W[212], w_528, &C[372]);
(void)js_mcall(g_524, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_524, W[207], M_arc, 5, Vs({ x_525, y_526, r_527, N((float)(0)), N(TAU_462) }));
(void)js_mcall(g_524, W[216], M_stroke, 0, nullptr);
return UNDEF;
}
static V w84(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b84((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, clock-faces.js:41 */
static V b88(V *E) {
return b84(E[0], N((float)(0)), N((float)(0)), N((float)(174)), N((float)(6)), LIGHT_459);
}
static V w88(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b88(E)); }
/* bar, clock-faces.js:31 */
static V b83(V g_518, V a_519, V r0_520, V r1_521, V pen_522, V c_523) {
set(g_518, W[214], c_523, &C[376]);
set(g_518, W[212], pen_522, &C[377]);
set(g_518, W[211], S(W[209]), &C[378]);
(void)js_mcall(g_518, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_518, W[206], M_moveTo, 2, Vs({ N(b77(a_519, num(r0_520))), N(b78(a_519, num(r0_520))) }));
(void)js_mcall(g_518, W[221], M_lineTo, 2, Vs({ N(b77(a_519, num(r1_521))), N(b78(a_519, num(r1_521))) }));
(void)js_mcall(g_518, W[216], M_stroke, 0, nullptr);
return UNDEF;
}
static V w83(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b83((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* seconds, clock-faces.js:37 */
static V b87(V g_537, V how_538, float s_539, V from_540) {
float n_541 = floorf(s_539); (void)n_541;
float f_542 = (s_539 - n_541); (void)f_542;
float a_543 = ((n_541 / (float)(60)) * TAU_462); (void)a_543;
if ((eq(how_538, N((float)(1))))) { if (((f_542 < 0.22f))) { (void)b86(g_537, N((a_543 - (TAU_462 / (float)(60)))), N((BALL_476 * ((float)(1) - b76(N((f_542 / 0.22f))))))); }
(void)b86(g_537, N(a_543), N((BALL_476 * (((f_542 < 0.22f)) ? (b76(N((f_542 / 0.22f))) * 1.15f) : b75(1.15f, (float)(1), b76(N(((f_542 - 0.22f) / 0.15f)))))))); }
if ((eq(how_538, N((float)(2))))) { (void)b86(g_537, N(((s_539 / (float)(60)) * TAU_462)), N(BALL_476)); }
if ((eq(how_538, N((float)(3))))) { (void)b85(g_537, 0.16f, js_fn(w88, Vs({ g_537 }), 1));
set(g_537, W[212], val(6), &C[373]);
set(g_537, W[211], S(W[209]), &C[374]);
set(g_537, W[214], LIGHT_459, &C[375]);
float top_544 = ((-TAU_462) / (float)(4)); (void)top_544;
if (((s_539 < 0.8f))) { (void)js_mcall(g_537, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_537, W[207], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(((b76(N((s_539 / 0.8f))) * TAU_462) + top_544)), N((TAU_462 + top_544)) }));
(void)js_mcall(g_537, W[216], M_stroke, 0, nullptr); }
(void)js_mcall(g_537, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_537, W[207], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N((float)(174)), N(top_544), N((mx(0.001f, ((s_539 / (float)(60)) * TAU_462)) + top_544)) }));
(void)js_mcall(g_537, W[216], M_stroke, 0, nullptr); }
if ((eq(how_538, N((float)(4))))) { float k_545 = (((f_542 < 0.14f)) ? (b76(N((f_542 / 0.14f))) * 1.12f) : ((float)(1) + ((0.12f * expf(((-(f_542 - 0.14f)) * (float)(22)))) * cosf(((f_542 - 0.14f) * (float)(40)))))); (void)k_545;
(void)b83(g_537, N(((((n_541 - (float)(1)) + k_545) / (float)(60)) * TAU_462)), from_540, N((float)(168)), N(2.6f), LIGHT_459); }
return UNDEF;
}
static V w87(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b87((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* H, clock-faces.js:53 */
static V b96(V *E, V w_588) {
return js_objlit(KT[47], Vs({ N(num(E[0])), N(num(E[1])), E[2], N((float)(num(E[3]))), E[4], N((float)(1)), N((float)(1)), w_588 }), 8);
}
static V w96(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b96(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, clock-faces.js:52 */
static V b95(V *E, V g_577, V a_578, float tip_579, V U_580, V full_581) {
int side_582 = (((sinf(num(a_578)) >= (-0.000001f))) ? 1 : (-1)); (void)side_582;
float off_583 = ((0.17f * num(U_580)) * (float)(side_582)); (void)off_583;
float line_584 = (tru(full_581) ? 1.9f : 1.1f); (void)line_584;
float x_585 = (b77(a_578, (tip_579 - (1.2f * num(U_580)))) + (off_583 * cosf(num(a_578)))); (void)x_585;
float y_586 = (b78(a_578, (tip_579 - (1.2f * num(U_580)))) + (off_583 * sinf(num(a_578)))); (void)y_586;
V H_587 = js_fn(w96, Vs({ val(x_585), val(y_586), a_578, val(side_582), U_580 }), 5); (void)H_587;
(void)js_call(E[0].o->v[0], 4, Vs({ g_577, js_call(H_587, 1, Vs({ N((line_584 + (69.6f / num(U_580)))) })), DARK_458, DARK_458 }));
(void)js_call(E[0].o->v[0], 4, Vs({ g_577, js_call(H_587, 1, Vs({ N(line_584) })), LIGHT_459, (tru(full_581) ? LIGHT_459 : DARK_458) }));
if (!tru(full_581)) { return UNDEF; }
(void)js_mcall(g_577, W[208], M_save, 0, nullptr);
(void)js_mcall(g_577, W[280], M_translate, 2, Vs({ N(x_585), N(y_586) }));
(void)js_mcall(g_577, W[281], M_rotate, 1, Vs({ a_578 }));
(void)js_mcall(g_577, W[282], M_scale, 2, Vs({ N(((float)(side_582) * num(U_580))), U_580 }));
set(g_577, W[214], DARK_458, &C[383]);
set(g_577, W[212], val(0.1f), &C[384]);
set(g_577, W[211], S(W[209]), &C[385]);
{ V l_685 = get(PT_461, W[189], &C[386]); if (l_685.t != T_OBJ || l_685.o->kind != K_ARR) js_bad("for of"); else for (int i_686 = 0; i_686 < l_685.o->n; i_686++) { V t_687 = l_685.o->v[i_686]; V p_589 = idx(t_687, 0); (void)p_589; V q_590 = idx(t_687, 1); (void)q_590; { (void)js_mcall(g_577, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_577, W[206], M_moveTo, 2, Vs({ idx(p_589, 0), idx(p_589, 1) }));
(void)js_mcall(g_577, W[221], M_lineTo, 2, Vs({ idx(q_590, 0), idx(q_590, 1) }));
(void)js_mcall(g_577, W[216], M_stroke, 0, nullptr); } } }
(void)js_mcall(g_577, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_577, W[206], M_moveTo, 2, Vs({ N((-0.29f)), N(0.06f) }));
(void)js_mcall(g_577, W[221], M_lineTo, 2, Vs({ N((-0.155f)), N(0.19f) }));
(void)js_mcall(g_577, W[216], M_stroke, 0, nullptr);
(void)js_mcall(g_577, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w95(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b95(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* hands, clock-faces.js:57 */
static V b97(V *E, V g_591, V s_592) {
V T_593 = js_call(E[0].o->v[0], 0, nullptr); (void)T_593;
V quiet_594 = get(E[1], W[285], &C[387]); (void)quiet_594;
if (((num(quiet_594) > (float)(2)))) { (void)b87(g_591, quiet_594, num(s_592), N((float)((tru(E[2].o->v[0]) ? 74 : 12)))); }
{ int i_595 = 0; (void)i_595; for (; ((i_595 < 12)); i_595++) { (void)({ auto a_688 = g_591; auto a_689 = N(b77(N((((float)(i_595) * TAU_462) / (float)(12))), 174.5f)); auto a_690 = N(b78(N((((float)(i_595) * TAU_462) / (float)(12))), 174.5f)); auto a_691 = N((tru((i_595 % 3)) ? 2.6f : (tru(quiet_594) ? ((eq(quiet_594, N((float)(3)))) ? 2.9f : (float)(4)) : (float)(5)))); auto a_692 = ((tru((i_595 % 3)) || tru(quiet_594)) ? HALF_460 : LIGHT_459); b82(a_688, a_689, a_690, a_691, a_692); }); } }
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[286], M_none, 5, Vs({ g_591, N((float)(0)), N((float)(5)), N(0.44f), js_objlit(KT[48], Vs({ N(b77(get(T_593, W[287], &C[388]), 0.8f)), N(b78(get(T_593, W[287], &C[389]), 0.8f)), N(0.8f), N(0.9f) }), 4) })); } else { (void)b82(g_591, N((float)(0)), N((float)(0)), N((float)(7)), LIGHT_459); }
(void)js_call(E[3].o->v[0], 5, Vs({ g_591, get(T_593, W[287], &C[390]), N((float)(165)), N(23.5f), B(false) }));
(void)js_call(E[3].o->v[0], 5, Vs({ g_591, get(T_593, W[288], &C[391]), N((float)(125)), N(29.5f), B(true) }));
if (((eq(quiet_594, N((float)(1)))) || (eq(quiet_594, N((float)(2)))))) { (void)b87(g_591, quiet_594, num(s_592), N((float)(0))); }
return UNDEF;
}
static V w97(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b97(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bars, clock-faces.js:63 */
static V b98(V *E, V g_596, V s_597) {
V T_598 = js_call(E[0].o->v[0], 0, nullptr); (void)T_598;
{ int i_599 = 0; (void)i_599; for (; ((i_599 < 60)); i_599++) { if (tru((i_599 % 5))) { (void)({ auto a_693 = g_596; auto a_694 = N(b77(N((((float)(i_599) * TAU_462) / (float)(60))), (float)(171))); auto a_695 = N(b78(N((((float)(i_599) * TAU_462) / (float)(60))), (float)(171))); auto a_696 = N(1.4f); auto a_697 = HALF_460; b82(a_693, a_694, a_695, a_696, a_697); }); } else { if (tru((i_599 % 15))) { (void)b83(g_596, N((((float)(i_599) * TAU_462) / (float)(60))), N((float)(147)), N((float)(160)), N((float)(6)), LIGHT_459); } else { (void)({ auto a_699 = g_596; auto a_700 = ({ auto t_698 = ((float)(i_599) / (float)(5)); tru(t_698) ? t_698 : (float)(12); }); auto a_701 = B(false); auto a_702 = b77(N((((float)(i_599) * TAU_462) / (float)(60))), (float)(149)); auto a_703 = N(b78(N((((float)(i_599) * TAU_462) / (float)(60))), (float)(149))); auto a_704 = (float)(27); auto a_705 = N(5.4f); auto a_706 = N((float)(5)); auto a_707 = LIGHT_459; b81(a_699, a_700, a_701, a_702, a_703, a_704, a_705, a_706, a_707); }); } } } }
(void)b87(g_596, get(E[1], W[285], &C[392]), num(s_597), N((float)(43)));
(void)b83(g_596, get(T_598, W[287], &C[393]), N((float)(43)), N((float)(121)), N((float)(17)), DARK_458);
(void)b83(g_596, get(T_598, W[287], &C[394]), N((float)(43)), N((float)(121)), N((float)(9)), LIGHT_459);
(void)b83(g_596, get(T_598, W[288], &C[395]), N((float)(43)), N((float)(82)), N((float)(27)), DARK_458);
(void)b83(g_596, get(T_598, W[288], &C[396]), N((float)(43)), N((float)(82)), N((float)(19)), LIGHT_459);
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[238], M_none, 5, Vs({ g_596, N((float)(40)), N((float)(15)), N(b77(get(T_598, W[287], &C[397]), (float)(1))), N(b78(get(T_598, W[287], &C[398]), (float)(1))) })); } else { (void)b82(g_596, N((float)(0)), N((float)(0)), N((float)(9)), LIGHT_459); }
return UNDEF;
}
static V w98(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b98(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:69 */
static V b100(V *E) {
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(72)), N((float)(3)), LIGHT_459);
(void)b84(E[0], N((float)(0)), N((float)(0)), N((float)(138)), N((float)(3)), LIGHT_459);
return UNDEF;
}
static V w100(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b100(E)); }
/* rolling, clock-faces.js:68 */
static V b99(V *E, V g_600, V s_601) {
V T_602 = js_call(E[0].o->v[0], 0, nullptr); (void)T_602;
(void)b85(g_600, 0.2f, js_fn(w100, Vs({ g_600 }), 1));
{ int i_607 = 0; (void)i_607; for (; ((i_607 < 12)); i_607++) { (void)({ auto a_708 = g_600; auto a_709 = N(b77(N((((float)(i_607) * TAU_462) / (float)(12))), (float)(138))); auto a_710 = N(b78(N((((float)(i_607) * TAU_462) / (float)(12))), (float)(138))); auto a_711 = N((tru((i_607 % 3)) ? (float)(3) : 5.5f)); auto a_712 = HALF_460; b82(a_708, a_709, a_710, a_711, a_712); }); } }
(void)b87(g_600, get(E[1], W[285], &C[399]), num(s_601), N((float)(43)));
float X_603 = b77(get(T_602, W[288], &C[400]), (float)(72)); (void)X_603;
float Y_604 = b78(get(T_602, W[288], &C[401]), (float)(72)); (void)Y_604;
float x_605 = b77(get(T_602, W[287], &C[402]), (float)(138)); (void)x_605;
float y_606 = b78(get(T_602, W[287], &C[403]), (float)(138)); (void)y_606;
(void)b82(g_600, N(X_603), N(Y_604), N((float)(40)), DARK_458);
(void)b82(g_600, N(X_603), N(Y_604), N((float)(36)), LIGHT_459);
(void)b81(g_600, num(js_call(E[2].o->v[0], 1, Vs({ E[3].o->v[0] }))), B(false), X_603, N(Y_604), (float)(34), N((float)(7)), N((float)(8)), DARK_458);
(void)b82(g_600, N(x_605), N(y_606), N((float)(34)), DARK_458);
(void)b84(g_600, N(x_605), N(y_606), N(28.3f), N(3.5f), LIGHT_459);
(void)b81(g_600, num(E[4].o->v[0]), B(true), x_605, N(y_606), (float)(25), N((float)(5)), N((float)(6)), LIGHT_459);
if (tru(E[5].o->v[0])) { (void)js_mcall(E[5].o->v[0], W[238], M_none, 5, Vs({ g_600, N((float)(32)), N(11.5f), N(b77(get(T_602, W[287], &C[404]), (float)(1))), N(b78(get(T_602, W[287], &C[405]), (float)(1))) })); }
return UNDEF;
}
static V w99(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b99(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:76 */
static V b102(V *E, V v_614, V i_615) {
if ((tru(E[0]) && !tru(i_615))) { return UNDEF; }
(void)b79(E[1], ((tru(E[2])) ? idx(E[3].o->v[0], i_615) : v_614), N((float)(((tru(E[0]) && (eq(i_615, N((float)(1))))) ? 0 : (tru(fmodf(num(i_615), (float)(2))) ? 46 : (-46))))), N((float)((((num(i_615) < (float)(2))) ? (-90) : 90))), (float)(88), (float)((((num(i_615) < (float)(2))) ? 19 : 10)), LIGHT_459, N((float)(0)), N(((eq(idx(E[3].o->v[0], i_615), v_614)) ? (float)(1) : num(E[4]))), B(false));
return UNDEF;
}
static V w102(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b102(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, clock-faces.js:74 */
static V b101(V *E, V g_608, V s_609) {
V now_610 = js_call(E[0].o->v[0], 0, nullptr); (void)now_610;
bool half_611 = (num(E[1].o->v[0]) < 0.5f); (void)half_611;
(void)b87(g_608, get(E[2], W[285], &C[406]), num(s_609), N((float)(148)));
float wide_612 = (((num(E[1].o->v[0]) < (float)(1))) ? fabsf(cosf((b76(E[1].o->v[0]) * 3.14159265f))) : (float)(1)); (void)wide_612;
V one_613 = ({ auto t_713 = ({ auto t_714 = get(E[2], W[178], &C[407]); tru(t_714) ? B(eq(idx(now_610, 0), N((float)(0)))) : t_714; }); tru(t_713) ? B((!(half_611) || (eq(idx(E[3].o->v[0], 0), N((float)(0)))))) : t_713; }); (void)one_613;
(void)js_mcall(now_610, W[204], M_forEach, 1, Vs({ js_fn(w102, Vs({ one_613, g_608, val(half_611), O(E[3].o), val(wide_612) }), 5) }));
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[238], M_none, 5, Vs({ g_608, N((float)(40)), N(23.5f), N(0.3f), N((-0.2f)) })); } else { (void)b82(g_608, N((float)((-16))), N((float)(0)), N((float)(8)), LIGHT_459);
(void)b82(g_608, N((float)(16)), N((float)(0)), N((float)(8)), LIGHT_459); }
return UNDEF;
}
static V w101(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b101(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* column, clock-faces.js:79 */
static V b103(V *E, float i_616, V target_617) {
V t_715 = E[0].o->v[0]; V T_618 = get(t_715, W[289], &C[408]); (void)T_618; V fly_619 = get(t_715, W[290], &C[409]); (void)fly_619;
V q_620 = idx(E[1].o->v[0], i_616); (void)q_620;
V n_621 = val(floorf(((num(E[2].o->v[0]) / num(T_618)) - num(idx(get(E[0].o->v[0], W[90], &C[410]), i_616))))); (void)n_621;
float u_622 = (((num(E[2].o->v[0]) / num(T_618)) - num(idx(get(E[0].o->v[0], W[90], &C[411]), i_616))) - num(n_621)); (void)u_622;
V y_623 = idx(get(E[0].o->v[0], W[291], &C[412]), i_616); (void)y_623;
float r_624 = (float)(0); (void)r_624;
float sx_625 = (float)(1); (void)sx_625;
if (((eq(n_621, js_add(E[3].o->v[0], (float)(1)))) && (((u_622 + (float)(1)) < num(js_add((float)(1), fly_619)))))) { n_621 = E[3].o->v[0];
u_622 += (float)(1); }
bool up_626 = eq(n_621, E[3].o->v[0]); (void)up_626;
float k_627 = (u_622 / num(((up_626) ? js_add((float)(1), fly_619) : fly_619))); (void)k_627;
bool air_628 = (((k_627 < (float)(1))) && ((num(n_621) >= (float)(0)))); (void)air_628;
if (((num(n_621) > num(get(q_620, W[292], &C[413]))))) { set(q_620, W[292], n_621, &C[414]);
set(q_620, W[294], get(q_620, W[293], &C[415]), &C[416]);
if (!((num(n_621) < num(E[3].o->v[0])))) { set(q_620, W[293], target_617, &C[417]); } }
V v_629 = get(q_620, W[293], &C[418]); (void)v_629;
if ((air_628)) { float p_630 = ((up_626) ? (((k_627 < 0.21f)) ? (k_627 / 0.42f) : (((k_627 > 0.79f)) ? (0.5f + ((k_627 - 0.79f) / 0.42f)) : 0.5f)) : k_627); (void)p_630;
float over_631 = ((up_626) ? b74(N(((((num(E[2].o->v[0]) / num(T_618)) - num(E[3].o->v[0])) - 1.12f) / 0.24f))) : b74(N(((k_627 - 0.36f) / 0.28f)))); (void)over_631;
y_623 = val((num(y_623) - (((num(get(E[0].o->v[0], W[260], &C[419])) * (float)(4)) * p_630) * ((float)(1) - p_630))));
r_624 = ((((float)((tru(fmodf(i_616, (float)(2))) ? 1 : (-1))) * 0.16f) * sinf((k_627 * TAU_462))) * ((up_626) ? 0.5f : (float)(1)));
if (((up_626) && ((p_630 == 0.5f)))) { y_623 = js_add(y_623, ((float)(3) * sinf(((num(E[2].o->v[0]) * (float)(9)) + i_616)))); }
if ((!eq(get(q_620, W[293], &C[420]), get(q_620, W[294], &C[421])))) { sx_625 = fabsf(cosf((over_631 * 3.14159265f)));
if (((over_631 < 0.5f))) { v_629 = get(q_620, W[294], &C[422]); } } } else { if (((num(n_621) >= (float)(0)))) { y_623 = js_add(y_623, ((float)(9) * sinf(((3.14159265f * (u_622 - num(fly_619))) / ((float)(1) - num(fly_619)))))); } }
return js_objlit(KT[49], Vs({ idx(get(E[0].o->v[0], W[295], &C[423]), i_616), y_623, N(r_624), N(sx_625), v_629, B(air_628), N(((air_628) ? ((float)(1) - (fabsf((num(y_623) - (num(idx(get(E[0].o->v[0], W[291], &C[424]), i_616)) - num(get(E[0].o->v[0], W[260], &C[425]))))) / num(get(E[0].o->v[0], W[260], &C[426])))) : (float)(0))) }), 7);
return UNDEF;
}
static V w103(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b103(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, clock-faces.js:89 */
static V b105(V *E, V v_645, V i_646) {
return js_call(E[0].o->v[0], 2, Vs({ i_646, v_645 }));
}
static V w105(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b105(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* Y, clock-faces.js:91 */
static V b107(V *E, V i_659) {
return (tru(get(idx(E[0], i_659), W[297], &C[434])) ? idx(get(E[1].o->v[0], W[291], &C[435]), i_659) : get(idx(E[0], i_659), W[79], &C[436]));
}
static V w107(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b107(E, (n > 0 ? A[0] : UNDEF))); }
/* way, clock-faces.js:91 */
static V b108(V *E, V i_660, V j_661, V k_662) {
return js_arr(Vs({ N(b75(num(get(idx(E[0], i_660), W[275], &C[437])), num(get(idx(E[0], j_661), W[275], &C[438])), b76(k_662))), N((({ auto a_724 = num(js_call(E[1], 1, Vs({ i_660 }))); auto a_725 = num(js_call(E[1], 1, Vs({ j_661 }))); auto a_726 = b76(k_662); b75(a_724, a_725, a_726); }) + ((float)(10) * sinf((3.14159265f * num(k_662)))))) }), 2);
}
static V w108(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b108(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, clock-faces.js:90 */
static V b106(V *E, V e_649) {
int a_650 = (((num(e_649) < (float)(0))) ? 0 : 3); (void)a_650;
int b_651 = (((num(e_649) < (float)(0))) ? 1 : 2); (void)b_651;
float n_652 = floorf(((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[90], &C[432]), a_650)))); (void)n_652;
float u_653 = (((num(E[0].o->v[0]) / num(E[1])) - num(idx(get(E[2].o->v[0], W[90], &C[433]), a_650))) - n_652); (void)u_653;
V Y_654 = js_fn(w107, Vs({ E[3], O(E[2].o) }), 2); (void)Y_654;
V way_655 = js_fn(w108, Vs({ E[3], Y_654 }), 2); (void)way_655;
V p_656 = (((u_653 < (0.5f - num(E[4])))) ? js_call(way_655, 3, Vs({ N((float)(a_650)), N((float)(b_651)), N((u_653 / (0.5f - num(E[4])))) })) : (((u_653 < 0.5f)) ? js_arr(Vs({ get(idx(E[3], b_651), W[275], &C[439]), js_call(Y_654, 1, Vs({ N((float)(b_651)) })) }), 2) : (((u_653 < num(E[5]))) ? js_call(way_655, 3, Vs({ N((float)(b_651)), N((float)(a_650)), N(((u_653 - 0.5f) / (num(E[5]) - 0.5f))) })) : js_arr(Vs({ get(idx(E[3], a_650), W[275], &C[440]), js_call(Y_654, 1, Vs({ N((float)(a_650)) })) }), 2)))); (void)p_656;
float free_657 = ((num(E[0].o->v[0]) / num(E[1])) - num(js_add(js_add(E[6].o->v[0], idx(get(E[2].o->v[0], W[90], &C[441]), a_650)), 0.5f))); (void)free_657;
float k_658 = (((num(E[6].o->v[0]) >= (float)(0))) ? b76(N(mn(b74(N((free_657 / 0.22f))), b74(N(((num(js_add(E[5], 0.5f)) - free_657) / 0.2f)))))) : (float)(0)); (void)k_658;
if (((num(e_649) < (float)(0)))) { bset(E[7].o, val(k_658)); }
return js_objlit(KT[50], Vs({ N(b75(num(idx(p_656, 0)), (num(e_649) * (float)(132)), k_658)), N(b75(num(js_add(idx(p_656, 1), (float)(51))), (float)(62), k_658)), N(((k_658 * num(e_649)) * (0.3f + (0.16f * sinf((num(E[0].o->v[0]) * (float)(14))))))), e_649, N((float)(27)), N((float)(0)), N((float)(0)) }), 7);
return UNDEF;
}
static V w106(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b106(E, (n > 0 ? A[0] : UNDEF))); }
/* juggles, clock-faces.js:88 */
static V b104(V *E, V g_632, V s_633) {
V t_718 = E[0].o->v[0]; V T_634 = get(t_718, W[289], &C[427]); (void)T_634; V fly_635 = get(t_718, W[290], &C[428]); (void)fly_635;
V now_636 = js_call(E[1].o->v[0], 0, nullptr); (void)now_636;
V D_637 = js_mcall(now_636, W[245], M_map, 1, Vs({ js_fn(w105, Vs({ O(E[2].o) }), 1) })); (void)D_637;
float hold_638 = ((float)(1) - num(fly_635)); (void)hold_638;
(void)b87(g_632, get(E[3], W[285], &C[429]), num(s_633), N((float)(148)));
float lx_639 = (float)(0); (void)lx_639;
float ly_640 = (float)(0); (void)ly_640;
float sum_641 = (float)(0); (void)sum_641;
Obj *wide_642 = box(val(0));
{ V l_721 = D_637; if (l_721.t != T_OBJ || l_721.o->kind != K_ARR) js_bad("for of"); else for (int i_722 = 0; i_722 < l_721.o->n; i_722++) { V d_647 = l_721.o->v[i_722]; (void)d_647; { float w_648 = powr(mx(0.05f, num(get(d_647, W[266], &C[430]))), (float)(3)); (void)w_648;
lx_639 += (num(get(d_647, W[275], &C[431])) * w_648);
ly_640 += w_648;
sum_641 += w_648; } } }
V H_643 = js_mcall(js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2), W[245], M_map, 1, Vs({ js_fn(w106, Vs({ O(E[4].o), T_634, O(E[0].o), D_637, val(hold_638), fly_635, O(E[5].o), O(wide_642) }), 8) })); (void)H_643;
float tap_644 = fmodf(((num(E[4].o->v[0]) / num(T_634)) * (float)(4)), (float)(1)); (void)tap_644;
(void)js_mcall(E[6].o->v[0], W[286], M_none, 5, Vs({ g_632, N((float)(0)), N((float)(92)), N(0.47f), js_objlit(KT[51], Vs({ N((mx((float)((-1)), mn((float)(1), ((lx_639 / sum_641) / (float)(85)))) * 0.75f)), N(((-0.85f) + (0.1f * num(wide_642->v[0])))), N(((0.045f * sinf((((num(E[4].o->v[0]) / num(T_634)) * TAU_462) * (float)(2)))) * ((float)(1) - num(wide_642->v[0])))), N((((float)(5) * expf(((-tap_644) * (float)(5)))) * ((float)(1) - num(wide_642->v[0])))), N(b75(0.35f, 0.95f, num(wide_642->v[0]))), N(b75(0.35f, 0.95f, num(wide_642->v[0]))), N(b75(0.85f, 0.75f, num(wide_642->v[0]))), N(b75(0.75f, 0.6f, num(wide_642->v[0]))), N((0.5f * num(wide_642->v[0]))) }), 9) }));
{ int i_663 = 0; (void)i_663; for (; ((i_663 < 2)); i_663++) { (void)b82(g_632, N((float)(0)), N(((float)(((-92) + (i_663 * 30))) - ((float)(5) * fabsf(sinf((((num(E[4].o->v[0]) / num(T_634)) + ((float)(i_663) * 0.25f)) * TAU_462)))))), N(6.5f), LIGHT_459); } }
{ V l_727 = H_643; if (l_727.t != T_OBJ || l_727.o->kind != K_ARR) js_bad("for of"); else for (int i_728 = 0; i_728 < l_727.o->n; i_728++) { V q_664 = l_727.o->v[i_728]; (void)q_664; { (void)js_call(E[7].o->v[0], 4, Vs({ g_632, q_664, LIGHT_459, DARK_458 })); } } }
{ V l_730 = D_637; if (l_730.t != T_OBJ || l_730.o->kind != K_ARR) js_bad("for of"); else for (int i_731 = 0; i_731 < l_730.o->n; i_731++) { V d_665 = l_730.o->v[i_731]; (void)d_665; { (void)b79(g_632, get(d_665, W[293], &C[442]), get(d_665, W[275], &C[443]), get(d_665, W[79], &C[444]), (float)(66), (float)(13), LIGHT_459, get(d_665, W[92], &C[445]), get(d_665, W[296], &C[446]), B(true)); } } }
return UNDEF;
}
static V w104(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b104(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hand, clock-faces.js:47 */
static V b90(V g_569, V H_570, V ink_571, V back_572) {
return js_mcall(get(js_global("window"), W[279], &C[448]), W[252], M_none, 4, Vs({ g_569, H_570, ink_571, back_572 }));
}
static V w90(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b90((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* shown, clock-faces.js:48 */
static float b91(V *E, float q_573) {
return (tru(get(E[0], W[178], &C[449])) ? ({ auto t_735 = fmodf(q_573, (float)(12)); tru(t_735) ? t_735 : (float)(12); }) : q_573);
}
static V w91(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b91(E, (n > 0 ? num(A[0]) : NAN))); }
/* four, clock-faces.js:48 */
static V b92(V *E) {
V H_574 = js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })); (void)H_574;
return js_arr(Vs({ N(floorf((num(H_574) / (float)(10)))), N(fmodf(num(H_574), (float)(10))), N(floorf((num(E[2].o->v[0]) / (float)(10)))), N(fmodf(num(E[2].o->v[0]), (float)(10))) }), 4);
return UNDEF;
}
static V w92(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b92(E)); }
/* a function, clock-faces.js:48 */
static V b93(V v_575) {
return js_objlit(KT[53], Vs({ N((float)((-1))), v_575, v_575 }), 3);
}
static V w93(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b93((n > 0 ? A[0] : UNDEF))); }
/* dial, clock-faces.js:49 */
static V b94(V *E) {
float M_576 = ((num(E[0].o->v[0]) - (float)(1)) + b76(E[1].o->v[0])); (void)M_576;
return js_objlit(KT[54], Vs({ N(((M_576 / (float)(60)) * TAU_462)), N((((fmodf(num(E[2].o->v[0]), (float)(12)) + (M_576 / (float)(60))) / (float)(12)) * TAU_462)) }), 2);
return UNDEF;
}
static V w94(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b94(E)); }
/* a function, clock-faces.js:99 */
static V b109(V *E, V dt_666) {
bset(E[0].o, js_add(E[0].o->v[0], dt_666));
bset(E[1].o, val(mn((float)(1), num(js_add(E[1].o->v[0], (num(dt_666) * (float)(2)))))));
V s_667 = js_mcall(E[2], W[302], M_none, 0, nullptr); (void)s_667;
if ((!eq(s_667, E[3].o->v[0]))) { bset(E[3].o, s_667);
bset(E[4].o, val(0)); } else { bset(E[4].o, val(mn(0.999f, num(js_add(E[4].o->v[0], dt_666))))); }
V H_668 = js_mcall(E[2], W[300], M_none, 0, nullptr); (void)H_668;
V M_669 = js_mcall(E[2], W[301], M_none, 0, nullptr); (void)M_669;
if (((!eq(H_668, E[5].o->v[0])) || (!eq(M_669, E[6].o->v[0])))) { bset(E[7].o, js_call(E[8].o->v[0], 0, nullptr));
bset(E[5].o, H_668);
bset(E[6].o, M_669);
bset(E[1].o, val(0));
if ((!tru(M_669) && (eq(get(E[2], W[195], &C[450]), N((float)(4)))))) { bset(E[9].o, val((floorf((num(E[0].o->v[0]) / num(get(E[10].o->v[0], W[289], &C[451])))) + (float)(1)))); } }
return UNDEF;
}
static V w109(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b109(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:103 */
static V b110(V *E, V g_670) {
V s_671 = js_add(E[0].o->v[0], E[1].o->v[0]); (void)s_671;
V f_672 = get(E[2], W[195], &C[452]); (void)f_672;
if ((eq(f_672, N((float)(0))))) { (void)js_call(E[3].o->v[0], 2, Vs({ g_670, s_671 })); } else { if ((eq(f_672, N((float)(1))))) { (void)js_call(E[4].o->v[0], 2, Vs({ g_670, s_671 })); } else { if ((eq(f_672, N((float)(2))))) { (void)js_call(E[5].o->v[0], 2, Vs({ g_670, s_671 })); } else { if (((eq(f_672, N((float)(3)))) || !tru(E[6].o->v[0]))) { (void)js_call(E[7].o->v[0], 2, Vs({ g_670, s_671 })); } else { (void)js_call(E[8].o->v[0], 2, Vs({ g_670, s_671 })); } } } }
return UNDEF;
}
static V w110(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b110(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, clock-faces.js:46 */
static V b89(V opt_546) {
Obj *who_547 = box(UNDEF); Obj *hand_548 = box(UNDEF); Obj *h_549 = box(UNDEF); Obj *m_550 = box(UNDEF); Obj *turn_553 = box(UNDEF); Obj *old_554 = box(UNDEF); Obj *t_555 = box(UNDEF); Obj *hour_556 = box(UNDEF); Obj *J_557 = box(UNDEF); Obj *shown_558 = box(UNDEF); Obj *four_559 = box(UNDEF); Obj *col_560 = box(UNDEF); Obj *dial_561 = box(UNDEF); Obj *arm_562 = box(UNDEF); Obj *hands_563 = box(UNDEF); Obj *bars_564 = box(UNDEF); Obj *rolling_565 = box(UNDEF); Obj *big_566 = box(UNDEF); Obj *column_567 = box(UNDEF); Obj *juggles_568 = box(UNDEF); bset(arm_562, js_fn(w95, Vs({ O(hand_548) }), 1)); bset(hands_563, js_fn(w97, Vs({ O(dial_561), opt_546, O(who_547), O(arm_562) }), 4)); bset(bars_564, js_fn(w98, Vs({ O(dial_561), opt_546, O(who_547) }), 3)); bset(rolling_565, js_fn(w99, Vs({ O(dial_561), opt_546, O(shown_558), O(h_549), O(m_550), O(who_547) }), 6)); bset(big_566, js_fn(w101, Vs({ O(four_559), O(turn_553), opt_546, O(old_554), O(who_547) }), 5)); bset(column_567, js_fn(w103, Vs({ O(J_557), O(col_560), O(t_555), O(hour_556) }), 4)); bset(juggles_568, js_fn(w104, Vs({ O(J_557), O(four_559), O(column_567), opt_546, O(t_555), O(hour_556), O(who_547), O(hand_548) }), 8)); V t_733 = opt_546; bset(who_547, get(t_733, W[40], &C[447]));
bset(hand_548, js_fn(w90, nullptr, 0));
bset(h_549, js_mcall(opt_546, W[300], M_none, 0, nullptr));
bset(m_550, js_mcall(opt_546, W[301], M_none, 0, nullptr));
Obj *whole_551 = box(js_mcall(opt_546, W[302], M_none, 0, nullptr));
Obj *frac_552 = box(val(0));
bset(turn_553, val(1));
bset(old_554, js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 4));
bset(t_555, val(0));
bset(hour_556, val((-9)));
bset(J_557, js_objlit(KT[52], Vs({ N(1.25f), N(0.74f), js_arr(Vs({ N((float)((-113))), N((float)((-41))), N((float)(41)), N((float)(113)) }), 4), js_arr(Vs({ N((float)(0)), N((float)((-45))), N((float)((-45))), N((float)(0)) }), 4), N((float)(74)), js_arr(Vs({ N((float)(0)), N(0.5f), N(0.75f), N(0.25f) }), 4) }), 6));
bset(shown_558, js_fn(w91, Vs({ opt_546 }), 1));
bset(four_559, js_fn(w92, Vs({ O(shown_558), O(h_549), O(m_550) }), 3));
bset(col_560, js_mcall(js_call(four_559->v[0], 0, nullptr), W[245], M_map, 1, Vs({ js_fn(w93, nullptr, 0) })));
bset(dial_561, js_fn(w94, Vs({ O(m_550), O(turn_553), O(h_549) }), 3));







return js_objlit(KT[55], Vs({ js_fn(w109, Vs({ O(t_555), O(turn_553), opt_546, O(whole_551), O(frac_552), O(h_549), O(m_550), O(old_554), O(four_559), O(hour_556), O(J_557) }), 11), js_fn(w110, Vs({ O(whole_551), O(frac_552), opt_546, O(hands_563), O(bars_564), O(rolling_565), O(who_547), O(big_566), O(juggles_568) }), 9) }), 2);
return UNDEF;
}
static V w89(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b89((n > 0 ? A[0] : UNDEF))); }
/* the script clock-faces.js */
static void s111(void) {
digit_469 = js_fn(w79, nullptr, 0); number_470 = js_fn(w81, nullptr, 0); seconds_478 = js_fn(w87, nullptr, 0); 
HOUSE_457 = get(js_global("window"), W[6], &C[379]);
DARK_458 = S(W[283]);
LIGHT_459 = get(HOUSE_457, W[4], &C[380]);
HALF_460 = S(W[284]);
PT_461 = get(get(js_global("window"), W[200], &C[381]), W[198], &C[382]);
TAU_462 = ((float)(2) * 3.14159265f);
cl_463 = js_fn(w74, nullptr, 0);
mix_464 = js_fn(w75, nullptr, 0);
ease_465 = js_fn(w76, nullptr, 0);
px_466 = js_fn(w77, nullptr, 0);
py_467 = js_fn(w78, nullptr, 0);
DIGITS_468 = js_arr(Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(52)), N((float)(0)), N((float)(60)), N((float)(22)), N((float)(60)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(78)), N((float)(52)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(8)), N((float)(100)), N((float)(0)), N((float)(78)), N((float)(0)), N((float)(50)) }), 6), js_arr(Vs({ N((float)(0)), N((float)(22)), N((float)(8)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(nullptr, 0) }), 6), js_arr(Vs({ js_arr(Vs({ N((float)(13)), N((float)(19)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(36)), N((float)(100)) }), 2) }), 3), js_arr(Vs({ js_arr(Vs({ N((float)(3)), N((float)(26)) }), 2), js_arr(Vs({ N((float)(5)), N((float)(9)), N((float)(16)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(46)), N((float)(0)), N((float)(57)), N((float)(11)), N((float)(57)), N((float)(27)) }), 6), js_arr(Vs({ N((float)(57)), N((float)(41)), N((float)(48)), N((float)(52)), N((float)(34)), N((float)(66)) }), 6), js_arr(Vs({ N((float)(2)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(60)), N((float)(100)) }), 2) }), 6), js_arr(Vs({ js_arr(Vs({ N((float)(4)), N((float)(16)) }), 2), js_arr(Vs({ N((float)(9)), N((float)(5)), N((float)(18)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(38)), N((float)(45)), N((float)(47)), N((float)(26)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(47)), N((float)(59)), N((float)(57)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(89)), N((float)(46)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(81)) }), 6) }), 7), js_arr(Vs({ js_arr(Vs({ N((float)(44)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(44)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(70)) }), 2), js_arr(Vs({ N((float)(62)), N((float)(70)) }), 2) }), 4), js_arr(Vs({ js_arr(Vs({ N((float)(54)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(11)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(7)), N((float)(45)) }), 2), js_arr(Vs({ N((float)(14)), N((float)(38)), N((float)(22)), N((float)(35)), N((float)(31)), N((float)(35)) }), 6), js_arr(Vs({ N((float)(48)), N((float)(35)), N((float)(60)), N((float)(48)), N((float)(60)), N((float)(67)) }), 6), js_arr(Vs({ N((float)(60)), N((float)(87)), N((float)(47)), N((float)(100)), N((float)(29)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(15)), N((float)(100)), N((float)(5)), N((float)(93)), N((float)(0)), N((float)(82)) }), 6) }), 7), js_arr(Vs({ js_arr(Vs({ N((float)(46)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(17)), N((float)(1)), N((float)(41)), N((float)(1)), N((float)(68)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(87)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(87)), N((float)(59)), N((float)(69)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(51)), N((float)(47)), N((float)(39)), N((float)(31)), N((float)(39)) }), 6), js_arr(Vs({ N((float)(18)), N((float)(39)), N((float)(6)), N((float)(47)), N((float)(2)), N((float)(61)) }), 6) }), 6), js_arr(Vs({ js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(59)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(22)), N((float)(100)) }), 2) }), 3), js_arr(Vs({ js_arr(Vs({ N((float)(30)), N((float)(47)) }), 2), js_arr(Vs({ N((float)(15)), N((float)(47)), N((float)(5)), N((float)(37)), N((float)(5)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(5)), N((float)(10)), N((float)(15)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(45)), N((float)(0)), N((float)(55)), N((float)(10)), N((float)(55)), N((float)(24)) }), 6), js_arr(Vs({ N((float)(55)), N((float)(37)), N((float)(45)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(47)), N((float)(1)), N((float)(57)), N((float)(1)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(89)), N((float)(13)), N((float)(100)), N((float)(30)), N((float)(100)) }), 6), js_arr(Vs({ N((float)(47)), N((float)(100)), N((float)(59)), N((float)(89)), N((float)(59)), N((float)(73)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(57)), N((float)(47)), N((float)(47)), N((float)(30)), N((float)(47)) }), 6), js_arr(nullptr, 0) }), 10), js_arr(Vs({ js_arr(Vs({ N((float)(14)), N((float)(100)) }), 2), js_arr(Vs({ N((float)(38)), N((float)(83)), N((float)(59)), N((float)(59)), N((float)(59)), N((float)(32)) }), 6), js_arr(Vs({ N((float)(59)), N((float)(13)), N((float)(47)), N((float)(0)), N((float)(30)), N((float)(0)) }), 6), js_arr(Vs({ N((float)(13)), N((float)(0)), N((float)(1)), N((float)(13)), N((float)(1)), N((float)(31)) }), 6), js_arr(Vs({ N((float)(1)), N((float)(49)), N((float)(13)), N((float)(61)), N((float)(29)), N((float)(61)) }), 6), js_arr(Vs({ N((float)(42)), N((float)(61)), N((float)(54)), N((float)(53)), N((float)(58)), N((float)(39)) }), 6) }), 6) }), 10);


disc_471 = js_fn(w82, nullptr, 0);
bar_472 = js_fn(w83, nullptr, 0);
ring_473 = js_fn(w84, nullptr, 0);
part_474 = js_fn(w85, nullptr, 0);
EDGE_475 = 172.5f;
BALL_476 = 5.5f;
ball_477 = js_fn(w86, nullptr, 0);

set(js_global("window"), W[304], js_fn(w89, nullptr, 0), &C[453]);

}
/* copy, avatar-parts.js:52 */
static V b125(V a_778) {
return js_copy(a_778);
}
static V w125(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b125((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:42 */
static bool b115(V *E, V p_764) {
return (eq(get(p_764, W[309], &C[458]), E[0]));
}
static V w115(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b115(E, (n > 0 ? A[0] : UNDEF))); }
/* part, avatar-parts.js:42 */
static V b114(V id_763) {
return js_mcall(PARTS_741, W[308], M_find, 1, Vs({ js_fn(w115, Vs({ id_763 }), 1) }));
}
static V w114(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b114((n > 0 ? A[0] : UNDEF))); }
/* of, avatar-parts.js:42 */
static V b116(V id_765, V name_766) {
return js_mcall(get(b114(id_765), W[310], &C[459]), W[311], M_indexOf, 1, Vs({ name_766 }));
}
static V w116(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b116((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:43 */
static bool b118(V a_768) {
return (((!eq(a_768, STYLE_738)) && (!eq(a_768, COLOR_739))) && (!eq(a_768, TRIM_740)));
}
static V w118(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b118((n > 0 ? A[0] : UNDEF))); }
/* sliders, avatar-parts.js:43 */
static V b117(V p_767) {
return js_mcall(get(p_767, W[45], &C[462]), W[250], M_filter, 1, Vs({ js_fn(w118, nullptr, 0) }));
}
static V w117(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b117((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:46 */
static V b122(V a_777) {
return js_arr(Vs({ a_777, N(0.5f) }), 2);
}
static V w122(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b122((n > 0 ? A[0] : UNDEF))); }
/* set, avatar-parts.js:46 */
static V b121(V id_773, V style_774, V c_775, V more_776) {
return ({ V t_842 = js_objlit(nullptr, nullptr, 0); js_put(t_842, W[305], N(mx((float)(0), num(b116(id_773, style_774))))); js_assign(t_842, (tru(get(b114(id_773), W[312], &C[460])) ? js_objlit(KT[56], Vs({ N(mx((float)(0), num(c_775))) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_842, (tru(js_mcall(get(b114(id_773), W[45], &C[461]), W[244], M_includes, 1, Vs({ TRIM_740 }))) ? js_objlit(KT[57], Vs({ N((float)(0)) }), 1) : js_objlit(nullptr, nullptr, 0))); js_assign(t_842, js_fromEntries(js_mcall(b117(b114(id_773)), W[245], M_map, 1, Vs({ js_fn(w122, nullptr, 0) })))); js_assign(t_842, more_776); t_842; });
}
static V w121(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b121((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* col, avatar-parts.js:46 */
static V b120(V pal_771, V hex_772) {
return js_mcall(idx(COLORS_736, pal_771), W[311], M_indexOf, 1, Vs({ hex_772 }));
}
static V w120(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b120((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* MAN, avatar-parts.js:47 */
static V b123() {
return js_objlit(KT[58], Vs({ b121(S(W[307]), S(W[313]), N((float)(2)), UNDEF), b121(S(W[195]), S(W[314]), UNDEF, UNDEF), b121(S(W[159]), S(W[315]), N((float)(0)), UNDEF), b121(S(W[316]), S(W[317]), N((float)(0)), UNDEF), b121(S(W[318]), S(W[319]), N((float)(0)), UNDEF), b121(S(W[78]), S(W[320]), UNDEF, UNDEF), b121(S(W[77]), S(W[321]), N((float)(0)), UNDEF), b121(S(W[322]), S(W[323]), N((float)(0)), UNDEF), b121(S(W[160]), S(W[314]), UNDEF, UNDEF), b121(S(W[324]), S(W[323]), N((float)(0)), UNDEF), b121(S(W[325]), S(W[326]), b120(S(W[327]), S(W[328])), UNDEF), b121(S(W[158]), S(W[323]), b120(S(W[327]), S(W[328])), UNDEF), b121(S(W[329]), S(W[330]), b120(S(W[327]), S(W[331])), UNDEF), b121(S(W[184]), S(W[332]), N((float)(0)), UNDEF), b121(S(W[333]), S(W[334]), b120(S(W[327]), S(W[335])), UNDEF), b121(S(W[336]), S(W[337]), b120(S(W[327]), S(W[328])), UNDEF), b121(S(W[338]), S(W[323]), b120(S(W[327]), S(W[339])), UNDEF), b121(S(W[340]), S(W[323]), b120(S(W[327]), S(W[328])), UNDEF), b121(S(W[341]), S(W[342]), N((float)(0)), UNDEF) }), 19);
}
static V w123(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b123()); }
/* WOMAN, avatar-parts.js:51 */
static V b124() {
return ({ V t_841 = js_objlit(nullptr, nullptr, 0); js_assign(t_841, b123()); js_put(t_841, W[307], b121(S(W[307]), S(W[343]), N((float)(2)), UNDEF)); js_put(t_841, W[195], b121(S(W[195]), S(W[344]), UNDEF, UNDEF)); js_put(t_841, W[159], b121(S(W[159]), S(W[345]), N((float)(0)), UNDEF)); js_put(t_841, W[316], b121(S(W[316]), S(W[346]), N((float)(0)), UNDEF)); js_put(t_841, W[318], b121(S(W[318]), S(W[347]), N((float)(0)), UNDEF)); js_put(t_841, W[77], b121(S(W[77]), S(W[321]), N((float)(1)), UNDEF)); t_841; });
}
static V w124(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b124()); }
/* change, avatar-parts.js:53 */
static V b126(V av_779, V id_780, V attr_781, V v_782) {
V a_783 = b125(av_779); (void)a_783;
if ((eq(attr_781, STYLE_738))) { attr_781 = S(W[305]); }
if ((eq(attr_781, COLOR_739))) { attr_781 = S(W[306]); }
if ((eq(attr_781, TRIM_740))) { attr_781 = S(W[201]); }
if ((((eq(id_780, S(W[307]))) && (eq(attr_781, S(W[305])))) && (!eq(v_782, get(get(a_783, W[307], &C[454]), W[305], &C[455]))))) { V was_784 = (tru(get(get(a_783, W[307], &C[456]), W[305], &C[457])) ? b124() : b123()); (void)was_784;
V now_785 = (tru(v_782) ? b124() : b123()); (void)now_785;
{ V l_843 = PARTS_741; if (l_843.t != T_OBJ || l_843.o->kind != K_ARR) js_bad("for of"); else for (int i_844 = 0; i_844 < l_843.o->n; i_844++) { V p_786 = l_843.o->v[i_844]; (void)p_786; { if (((!eq(get(p_786, W[309], &C[463]), S(W[307]))) && (eq(js_json(idx(a_783, get(p_786, W[309], &C[464]))), js_json(idx(was_784, get(p_786, W[309], &C[465]))))))) { setidx(a_783, get(p_786, W[309], &C[467]), idx(now_785, get(p_786, W[309], &C[466]))); } } } } }
if (((eq(id_780, S(W[159]))) && (eq(attr_781, S(W[306]))))) { { V l_846 = js_arr(Vs({ S(W[318]), S(W[322]) }), 2); if (l_846.t != T_OBJ || l_846.o->kind != K_ARR) js_bad("for of"); else for (int i_847 = 0; i_847 < l_846.o->n; i_847++) { V k_787 = l_846.o->v[i_847]; (void)k_787; { if ((eq(get(idx(a_783, k_787), W[306], &C[468]), get(get(a_783, W[159], &C[469]), W[306], &C[470])))) { set(idx(a_783, k_787), W[306], v_782, &C[471]); } } } } }
setidx(idx(a_783, id_780), attr_781, v_782);
return a_783;
return UNDEF;
}
static V w126(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b126((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-parts.js:61 */
static float b128(V *E) {
bset(E[0].o, val((float)((int32_t)num(js_add(E[0].o->v[0], 1831565813.f)) | (int32_t)(float)(0))));
float q_790 = (float)((int32_t)(float)((int32_t)num(E[0].o->v[0]) ^ (int32_t)(float)((uint32_t)(int32_t)num(E[0].o->v[0]) >> (int32_t)(float)(15))) * (int32_t)(float)((int32_t)(float)(1) | (int32_t)num(E[0].o->v[0]))); (void)q_790;
q_790 = (float)((int32_t)(q_790 + (float)((int32_t)(float)((int32_t)q_790 ^ (int32_t)(float)((uint32_t)(int32_t)q_790 >> (int32_t)(float)(7))) * (int32_t)(float)((int32_t)(float)(61) | (int32_t)q_790))) ^ (int32_t)q_790);
return ((float)((uint32_t)(int32_t)(float)((int32_t)q_790 ^ (int32_t)(float)((uint32_t)(int32_t)q_790 >> (int32_t)(float)(14))) >> (int32_t)(float)(0)) / 4294967296.f);
return 0;
}
static V w128(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b128(E)); }
/* dice, avatar-parts.js:61 */
static V b127(float seed_788) {
return js_dice(val(seed_788));
}
static V w127(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b127((n > 0 ? num(A[0]) : NAN))); }
/* any, avatar-parts.js:63 */
static float b130(V *E, float n_800) {
return floorf((num(js_call(E[0], 0, nullptr)) * n_800));
}
static V w130(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b130(E, (n > 0 ? num(A[0]) : NAN))); }
/* near, avatar-parts.js:63 */
static float b131(V *E, float w_801) {
return mx((float)(0), mn((float)(1), (0.5f + ((num(js_add(js_call(E[0], 0, nullptr), js_call(E[0], 0, nullptr))) - (float)(1)) * w_801))));
}
static V w131(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b131(E, (n > 0 && A[0].t != T_UNDEF ? num(A[0]) : 0.3f))); }
/* one, avatar-parts.js:63 */
static V b132(V *E, V l_802) {
return idx(l_802, js_call(E[0], 1, Vs({ N(js_len(l_802)) })));
}
static V w132(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b132(E, (n > 0 ? A[0] : UNDEF))); }
/* pick, avatar-parts.js:65 */
static V b133(V *E, V id_805, V p_856) {
V names_806 = p_856; (void)names_806; set(idx(E[0], id_805), W[305], b116(id_805, js_call(E[1], 1, Vs({ names_806 }))), &C[484]);
return UNDEF;
}
static V w133(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b133(E, (n > 0 ? A[0] : UNDEF), js_arr(n > 1 ? A + 1 : nullptr, n > 1 ? n - 1 : 0))); }
/* none, avatar-parts.js:65 */
static V b134(V *E, V id_807, float chance_808) {
if (((num(js_call(E[0], 0, nullptr)) < chance_808))) { set(idx(E[1], id_807), W[305], b116(id_807, S(W[323])), &C[485]); }
return UNDEF;
}
static V w134(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b134(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* random, avatar-parts.js:62 */
static V b129(V seed_791) {
V d_792 = b127(num(seed_791)); (void)d_792;
V av_793 = js_objlit(nullptr, nullptr, 0); (void)av_793;
V any_794 = js_fn(w130, Vs({ d_792 }), 1); (void)any_794;
V near_795 = js_fn(w131, Vs({ d_792 }), 1); (void)near_795;
V one_796 = js_fn(w132, Vs({ any_794 }), 1); (void)one_796;
bool woman_797 = (num(js_call(d_792, 0, nullptr)) < 0.5f); (void)woman_797;
{ V l_850 = PARTS_741; if (l_850.t != T_OBJ || l_850.o->kind != K_ARR) js_bad("for of"); else for (int i_851 = 0; i_851 < l_850.o->n; i_851++) { V p_803 = l_850.o->v[i_851]; (void)p_803; { if ((eq(get(p_803, W[348], &C[472]), N((float)(2))))) { continue; }
setidx(av_793, get(p_803, W[309], &C[474]), js_objlit(KT[59], Vs({ js_call(any_794, 1, Vs({ N(js_len(get(p_803, W[310], &C[473]))) })) }), 1));
if (tru(get(p_803, W[312], &C[475]))) { set(idx(av_793, get(p_803, W[309], &C[477])), W[306], js_call(any_794, 1, Vs({ N(js_len(idx(COLORS_736, get(p_803, W[312], &C[476])))) })), &C[478]); }
{ V l_853 = b117(p_803); if (l_853.t != T_OBJ || l_853.o->kind != K_ARR) js_bad("for of"); else for (int i_854 = 0; i_854 < l_853.o->n; i_854++) { V a_804 = l_853.o->v[i_854]; (void)a_804; { setidx(idx(av_793, get(p_803, W[309], &C[479])), a_804, js_call(near_795, 1, Vs({ N(0.45f) }))); } } }
if (tru(js_mcall(get(p_803, W[45], &C[480]), W[244], M_includes, 1, Vs({ TRIM_740 })))) { set(idx(av_793, get(p_803, W[309], &C[482])), W[201], (((num(js_call(d_792, 0, nullptr)) < 0.55f)) ? N((float)(0)) : js_add((float)(1), js_call(any_794, 1, Vs({ N(js_len(get(COLORS_736, W[327], &C[481]))) })))), &C[483]); } } } }
V pick_798 = js_fn(w133, Vs({ av_793, one_796 }), 2); (void)pick_798;
V none_799 = js_fn(w134, Vs({ d_792, av_793 }), 2); (void)none_799;
set(get(av_793, W[307], &C[486]), W[305], val(((woman_797) ? 1 : 0)), &C[487]);
set(get(av_793, W[307], &C[488]), W[25], js_call(near_795, 1, Vs({ N(0.5f) })), &C[489]);
set(get(av_793, W[307], &C[490]), W[306], (((num(js_call(d_792, 0, nullptr)) < 0.93f)) ? js_call(any_794, 1, Vs({ N((float)(9)) })) : js_add((float)(9), js_call(any_794, 1, Vs({ N((float)(6)) })))), &C[491]);
if (((num(js_call(d_792, 0, nullptr)) < 0.8f))) { if ((woman_797)) { (void)js_call(pick_798, 18, Vs({ S(W[159]), S(W[349]), S(W[350]), S(W[351]), S(W[345]), S(W[352]), S(W[353]), S(W[354]), S(W[355]), S(W[356]), S(W[357]), S(W[358]), S(W[359]), S(W[360]), S(W[361]), S(W[362]), S(W[363]), S(W[364]) })); } else { (void)js_call(pick_798, 18, Vs({ S(W[159]), S(W[315]), S(W[365]), S(W[366]), S(W[358]), S(W[367]), S(W[368]), S(W[356]), S(W[357]), S(W[369]), S(W[370]), S(W[359]), S(W[371]), S(W[372]), S(W[373]), S(W[374]), S(W[360]), S(W[364]) })); } }
set(get(av_793, W[159], &C[492]), W[306], (((num(js_call(d_792, 0, nullptr)) < 0.8f)) ? js_call(any_794, 1, Vs({ N((float)(12)) })) : js_add((float)(12), js_call(any_794, 1, Vs({ N((float)(5)) })))), &C[493]);
set(get(av_793, W[318], &C[498]), W[306], ({ auto t_857 = get(get(av_793, W[159], &C[494]), W[306], &C[495]); set(get(av_793, W[322], &C[496]), W[306], t_857, &C[497]); t_857; }), &C[499]);
(void)js_call(none_799, 2, Vs({ S(W[318]), N(0.02f) }));
if (((eq(get(get(av_793, W[318], &C[500]), W[305], &C[501]), b116(S(W[318]), S(W[323])))) && ((num(js_call(d_792, 0, nullptr)) < 0.8f)))) { (void)js_call(pick_798, 3, Vs({ S(W[318]), S(W[319]), S(W[375]) })); }
(void)js_call(none_799, 2, Vs({ S(W[322]), N(((woman_797) ? (float)(1) : 0.55f)) }));
if (!(woman_797)) { (void)js_call(pick_798, 4, Vs({ S(W[160]), S(W[314]), S(W[314]), S(W[376]) })); }
if (((eq(get(get(av_793, W[160], &C[502]), W[305], &C[503]), N((float)(1)))) && ((num(js_call(d_792, 0, nullptr)) < 0.7f)))) { set(get(av_793, W[160], &C[504]), W[305], val(0), &C[505]); }
if (((woman_797) && ((num(js_call(d_792, 0, nullptr)) < 0.6f)))) { (void)js_call(pick_798, 5, Vs({ S(W[316]), S(W[346]), S(W[377]), S(W[378]), S(W[379]) })); }
set(get(av_793, W[77], &C[506]), W[306], ((woman_797) ? js_call(any_794, 1, Vs({ N((float)(6)) })) : (((num(js_call(d_792, 0, nullptr)) < 0.85f)) ? N((float)(0)) : js_call(any_794, 1, Vs({ N((float)(4)) })))), &C[507]);
if (((num(js_call(d_792, 0, nullptr)) < 0.6f))) { (void)js_call(pick_798, 5, Vs({ S(W[77]), S(W[321]), S(W[380]), S(W[381]), S(W[382]) })); }
(void)js_call(none_799, 2, Vs({ S(W[78]), N(0.5f) }));
if ((eq(get(get(av_793, W[78], &C[508]), W[305], &C[509]), b116(S(W[78]), S(W[323]))))) { (void)js_call(pick_798, 4, Vs({ S(W[78]), S(W[320]), S(W[383]), S(W[384]) })); }
(void)js_call(none_799, 2, Vs({ S(W[324]), N(0.7f) }));
(void)js_call(none_799, 2, Vs({ S(W[338]), N(0.68f) }));
(void)js_call(none_799, 2, Vs({ S(W[340]), N(0.78f) }));
(void)js_call(none_799, 2, Vs({ S(W[325]), N(0.5f) }));
(void)js_call(none_799, 2, Vs({ S(W[158]), N(0.55f) }));
(void)js_call(none_799, 2, Vs({ S(W[184]), N(0.55f) }));
if (!(woman_797)) { if ((eq(get(get(av_793, W[329], &C[510]), W[305], &C[511]), b116(S(W[329]), S(W[385]))))) { (void)js_call(pick_798, 3, Vs({ S(W[329]), S(W[330]), S(W[386]) })); }
if ((js_retest("kirt|Tutu", idx(get(b114(S(W[333])), W[310], &C[512]), get(get(av_793, W[333], &C[513]), W[305], &C[514]))))) { (void)js_call(pick_798, 3, Vs({ S(W[333]), S(W[334]), S(W[387]) })); }
if ((eq(get(get(av_793, W[336], &C[515]), W[305], &C[516]), b116(S(W[336]), S(W[388]))))) { (void)js_call(pick_798, 3, Vs({ S(W[336]), S(W[337]), S(W[389]) })); } }
set(av_793, W[341], js_objlit(KT[60], Vs({ (((num(js_call(d_792, 0, nullptr)) < 0.5f)) ? b116(S(W[341]), js_call(one_796, 1, Vs({ js_arr(Vs({ S(W[342]), S(W[390]) }), 2) }))) : js_call(any_794, 1, Vs({ N(js_len(get(b114(S(W[341])), W[310], &C[517]))) }))), (((num(js_call(d_792, 0, nullptr)) < 0.8f)) ? N((float)(0)) : js_add((float)(1), js_call(any_794, 1, Vs({ N(js_len(get(COLORS_736, W[327], &C[518]))) })))), js_call(near_795, 1, Vs({ N(0.45f) })) }), 3), &C[519]);
if ((eq(get(get(av_793, W[333], &C[520]), W[306], &C[521]), get(get(av_793, W[329], &C[522]), W[306], &C[523])))) { set(get(av_793, W[333], &C[527]), W[306], val(fmodf(num(js_add(get(get(av_793, W[329], &C[524]), W[306], &C[525]), (float)(3))), js_len(get(COLORS_736, W[327], &C[526])))), &C[528]); }
return av_793;
return UNDEF;
}
static V w129(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b129((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b137(V *E, V a_811) {
return js_arr(Vs({ get(E[0], W[309], &C[532]), a_811 }), 2);
}
static V w137(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b137(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b136(V p_810) {
return ({ V t_859 = js_arr(nullptr, 0); js_push(t_859, js_arr(Vs({ get(p_810, W[309], &C[529]), S(W[305]) }), 2)); js_push_all(t_859, (tru(get(p_810, W[312], &C[530])) ? js_arr(Vs({ js_arr(Vs({ get(p_810, W[309], &C[531]), S(W[306]) }), 2) }), 1) : js_arr(nullptr, 0))); js_push_all(t_859, js_mcall(b117(p_810), W[245], M_map, 1, Vs({ js_fn(w137, Vs({ p_810 }), 1) }))); t_859; });
}
static V w136(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b136((n > 0 ? A[0] : UNDEF))); }
/* list, avatar-parts.js:81 */
static V b135(V l_809) {
return js_mcall(l_809, W[392], M_flatMap, 1, Vs({ js_fn(w136, nullptr, 0) }));
}
static V w135(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b135((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:85 */
static bool b147(V p_825) {
return !tru(get(p_825, W[348], &C[533]));
}
static V w147(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b147((n > 0 ? A[0] : UNDEF))); }
/* isSlider, avatar-parts.js:82 */
static bool b143(V k_817) {
return ((js_len(k_817) > (float)(1)));
}
static V w143(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b143((n > 0 ? A[0] : UNDEF))); }
/* read, avatar-parts.js:84 */
static V b146(V text_821) {
V t_822 = js_mcall(S(js_tostr(({ auto t_858 = text_821; tru(t_858) ? t_858 : S(W[391]); }))), W[31], M_trim, 0, nullptr); (void)t_822;
float least_823 = ((float)(1) + js_len(b135(js_mcall(PARTS_741, W[250], M_filter, 1, Vs({ js_fn(w147, nullptr, 0) }))))); (void)least_823;
if ((((!eq(idx(t_822, 0), S(W[393]))) || ((js_len(t_822) < least_823))) || ((js_len(t_822) > (js_len(fields_758) + (float)(1)))))) { return NUL_(); }
V av_824 = b123(); (void)av_824;
{ int i_826 = 0; (void)i_826; for (; (((float)(i_826) < (js_len(t_822) - (float)(1)))); i_826++) { V t_860 = idx(fields_758, i_826); V id_827 = idx(t_860, 0); (void)id_827; V k_828 = idx(t_860, 1); (void)k_828;
V n_829 = js_mcall(ABC_756, W[311], M_indexOf, 1, Vs({ idx(t_822, (i_826 + 1)) })); (void)n_829;
V p_830 = b114(id_827); (void)p_830;
if (((((((num(n_829) < (float)(0))) || ((eq(k_828, S(W[305]))) && ((num(n_829) >= js_len(get(p_830, W[310], &C[534])))))) || ((eq(k_828, S(W[306]))) && ((num(n_829) >= js_len(idx(COLORS_736, get(p_830, W[312], &C[535]))))))) || ((eq(k_828, S(W[201]))) && ((num(n_829) > js_len(get(COLORS_736, W[327], &C[536])))))) || ((b143(k_828)) && ((num(n_829) > (float)(50)))))) { return NUL_(); }
setidx(idx(av_824, id_827), k_828, ((b143(k_828)) ? N((num(n_829) / (float)(50))) : n_829)); } }
return av_824;
return UNDEF;
}
static V w146(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b146((n > 0 ? A[0] : UNDEF))); }
/* palette, avatar-parts.js:43 */
static V b119(V p_769, V attr_770) {
return ((eq(attr_770, TRIM_740)) ? ({ V t_862 = js_arr(nullptr, 0); js_push(t_862, S(W[391])); js_push_all(t_862, get(COLORS_736, W[327], &C[539])); t_862; }) : idx(COLORS_736, get(p_769, W[312], &C[540])));
}
static V w119(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b119((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b138(V p_812) {
return !tru(get(p_812, W[348], &C[541]));
}
static V w138(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b138((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b139(V p_813) {
return (eq(get(p_813, W[348], &C[542]), N((float)(1))));
}
static V w139(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b139((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b140(V p_814) {
return js_mcall(get(p_814, W[45], &C[543]), W[244], M_includes, 1, Vs({ TRIM_740 }));
}
static V w140(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b140((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static V b141(V p_815) {
return js_arr(Vs({ get(p_815, W[309], &C[544]), S(W[201]) }), 2);
}
static V w141(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b141((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:81 */
static bool b142(V p_816) {
return (eq(get(p_816, W[348], &C[545]), N((float)(2))));
}
static V w142(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b142((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:83 */
static V b145(V *E, V p_864) {
V id_819 = idx(p_864, 0); (void)id_819; V k_820 = idx(p_864, 1); (void)k_820; return idx(ABC_756, mx((float)(0), mn((js_len(ABC_756) - (float)(1)), num(((b143(k_820)) ? N(rnd((num(idx(idx(E[0], id_819), k_820)) * (float)(50)))) : idx(idx(E[0], id_819), k_820))))));
}
static V w145(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b145(E, (n > 0 ? A[0] : UNDEF))); }
/* code, avatar-parts.js:83 */
static V b144(V av_818) {
return js_add(S(W[393]), js_mcall(js_mcall(fields_758, W[245], M_map, 1, Vs({ js_fn(w145, Vs({ av_818 }), 1) })), W[622], M_join, 1, Vs({ S(W[391]) })));
}
static V w144(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b144((n > 0 ? A[0] : UNDEF))); }
/* hand, avatar-parts.js:89 */
static V b148(V av_831) {
return ({ auto t_865 = ({ auto t_866 = idx(get(COLORS_736, W[341], &C[546]), get(get(av_831, W[341], &C[547]), W[306], &C[548])); tru(t_866) ? t_866 : idx(GLOVES_737, idx(get(b114(S(W[341])), W[310], &C[549]), get(get(av_831, W[341], &C[550]), W[305], &C[551]))); }); tru(t_865) ? t_865 : idx(get(COLORS_736, W[447], &C[552]), get(get(av_831, W[307], &C[553]), W[306], &C[554])); });
}
static V w148(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b148((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b149(V av_832, V id_833, V attr_834) {
return ((eq(attr_834, TRIM_740)) ? js_mcall(get(js_global("window"), W[623], &C[555]), W[624], M_none, 1, Vs({ idx(idx(COLORS_736, get(b114(id_833), W[312], &C[556])), get(idx(av_832, id_833), W[306], &C[557])) })) : ((eq(id_833, S(W[341]))) ? b148(av_832) : idx(get(COLORS_736, W[447], &C[558]), get(get(av_832, W[307], &C[559]), W[306], &C[560]))));
}
static V w149(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b149((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b150(V av_835, V id_836) {
return (tru(get(idx(av_835, id_836), W[201], &C[561])) ? idx(get(COLORS_736, W[327], &C[562]), (num(get(idx(av_835, id_836), W[201], &C[563])) - (float)(1))) : NUL_());
}
static V w150(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b150((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b151(V av_837, V id_838) {
return idx(idx(COLORS_736, get(b114(id_838), W[312], &C[564])), get(idx(av_837, id_838), W[306], &C[565]));
}
static V w151(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b151((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-parts.js:90 */
static V b152(V av_839, V id_840) {
return idx(get(b114(id_840), W[310], &C[566]), get(idx(av_839, id_840), W[305], &C[567]));
}
static V w152(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b152((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* the script avatar-parts.js */
static void s153(void) {
change_753 = js_fn(w126, nullptr, 0); dice_754 = js_fn(w127, nullptr, 0); random_755 = js_fn(w129, nullptr, 0); read_761 = js_fn(w146, nullptr, 0); 
COLORS_736 = js_objlit(KT[61], Vs({ js_arr(Vs({ S(W[394]), S(W[395]), S(W[396]), S(W[397]), S(W[398]), S(W[399]), S(W[400]), S(W[401]), S(W[402]), S(W[403]), S(W[404]), S(W[405]), S(W[406]), S(W[407]), S(W[0]) }), 15), js_arr(Vs({ S(W[0]), S(W[408]), S(W[409]), S(W[410]), S(W[411]), S(W[412]), S(W[413]), S(W[414]), S(W[415]), S(W[416]), S(W[417]), S(W[418]), S(W[339]), S(W[419]), S(W[420]), S(W[421]), S(W[403]) }), 17), js_arr(Vs({ S(W[0]), S(W[422]), S(W[423]), S(W[424]), S(W[425]), S(W[426]), S(W[427]), S(W[428]), S(W[429]), S(W[430]), S(W[431]), S(W[432]) }), 12), js_arr(Vs({ S(W[391]), S(W[431]), S(W[433]), S(W[434]), S(W[435]), S(W[436]), S(W[419]), S(W[0]) }), 8), js_arr(Vs({ S(W[0]), S(W[403]), S(W[331]), S(W[437]), S(W[438]), S(W[335]), S(W[439]), S(W[421]), S(W[440]), S(W[441]), S(W[442]), S(W[443]), S(W[328]), S(W[435]), S(W[339]), S(W[444]), S(W[419]), S(W[445]), S(W[411]), S(W[446]) }), 20) }), 5);
set(COLORS_736, W[341], ({ V t_861 = js_arr(nullptr, 0); js_push(t_861, S(W[391])); js_push_all(t_861, get(COLORS_736, W[327], &C[537])); t_861; }), &C[538]);
GLOVES_737 = js_objlit(KT[62], Vs({ S(W[328]), S(W[331]), S(W[328]), S(W[438]), S(W[438]) }), 5);
STYLE_738 = S(W[23]);
COLOR_739 = S(W[30]);
TRIM_740 = S(W[31]);
PARTS_741 = js_arr(Vs({ js_objlit(KT[63], Vs({ S(W[307]), S(W[454]), js_arr(Vs({ S(W[455]) }), 1), S(W[447]), S(W[456]), js_arr(Vs({ STYLE_738, S(W[25]), S(W[26]), COLOR_739 }), 4), js_arr(Vs({ S(W[313]), S(W[343]) }), 2) }), 7), js_objlit(KT[64], Vs({ S(W[195]), S(W[460]), js_arr(Vs({ S(W[461]), N(1.75f) }), 2), js_arr(Vs({ STYLE_738, S(W[24]) }), 2), js_arr(Vs({ S(W[314]), S(W[344]), S(W[350]), S(W[462]), S(W[463]), S(W[376]), S(W[464]) }), 7) }), 5), js_objlit(KT[65], Vs({ S(W[159]), S(W[465]), js_arr(Vs({ S(W[159]), N(2.35f) }), 2), S(W[159]), js_arr(Vs({ STYLE_738, S(W[27]), S(W[24]), COLOR_739 }), 4), js_arr(Vs({ S(W[315]), S(W[365]), S(W[366]), S(W[358]), S(W[367]), S(W[368]), S(W[356]), S(W[357]), S(W[369]), S(W[370]), S(W[349]), S(W[350]), S(W[351]), S(W[345]), S(W[352]), S(W[353]), S(W[354]), S(W[359]), S(W[355]), S(W[371]), S(W[360]), S(W[372]), S(W[361]), S(W[362]), S(W[373]), S(W[374]), S(W[363]), S(W[364]) }), 28) }), 6), js_objlit(KT[65], Vs({ S(W[316]), S(W[466]), js_arr(Vs({ S(W[461]), N(1.45f) }), 2), S(W[316]), js_arr(Vs({ STYLE_738, S(W[24]), S(W[28]), COLOR_739 }), 4), js_arr(Vs({ S(W[317]), S(W[314]), S(W[378]), S(W[377]), S(W[346]), S(W[467]), S(W[468]), S(W[469]), S(W[379]), S(W[470]), S(W[471]), S(W[472]), S(W[473]), S(W[474]), S(W[475]) }), 15) }), 6), js_objlit(KT[65], Vs({ S(W[318]), S(W[476]), js_arr(Vs({ S(W[461]), N(1.45f) }), 2), S(W[159]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[319]), S(W[375]), S(W[347]), S(W[477]), S(W[478]), S(W[479]), S(W[480]), S(W[481]), S(W[323]) }), 9) }), 6), js_objlit(KT[64], Vs({ S(W[78]), S(W[482]), js_arr(Vs({ S(W[461]), N(1.45f) }), 2), js_arr(Vs({ STYLE_738, S(W[24]) }), 2), js_arr(Vs({ S(W[320]), S(W[383]), S(W[384]), S(W[350]), S(W[463]), S(W[483]), S(W[484]), S(W[485]), S(W[468]), S(W[323]), S(W[486]), S(W[379]) }), 12) }), 5), js_objlit(KT[65], Vs({ S(W[77]), S(W[487]), js_arr(Vs({ S(W[461]), N(1.45f) }), 2), S(W[448]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[321]), S(W[380]), S(W[381]), S(W[382]), S(W[375]), S(W[488]), S(W[489]), S(W[490]), S(W[491]), S(W[492]), S(W[493]), S(W[494]), S(W[495]), S(W[496]), S(W[497]) }), 15) }), 6), js_objlit(KT[65], Vs({ S(W[322]), S(W[498]), js_arr(Vs({ S(W[461]), N(1.6f) }), 2), S(W[159]), js_arr(Vs({ STYLE_738, S(W[27]), COLOR_739 }), 3), js_arr(Vs({ S(W[323]), S(W[499]), S(W[500]), S(W[501]), S(W[502]), S(W[503]), S(W[504]), S(W[505]), S(W[506]), S(W[507]) }), 10) }), 6), js_objlit(KT[66], Vs({ S(W[338]), S(W[508]), N((float)(1)), js_arr(Vs({ S(W[461]), N(1.45f) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[323]), S(W[509]), S(W[510]), S(W[511]), S(W[512]), S(W[513]), S(W[470]), S(W[514]), S(W[515]) }), 9) }), 7), js_objlit(KT[64], Vs({ S(W[160]), S(W[516]), js_arr(Vs({ S(W[461]), N(1.6f) }), 2), js_arr(Vs({ STYLE_738, S(W[24]) }), 2), js_arr(Vs({ S(W[314]), S(W[376]), S(W[517]), S(W[518]) }), 4) }), 5), js_objlit(KT[65], Vs({ S(W[324]), S(W[519]), js_arr(Vs({ S(W[461]), N(1.5f) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[323]), S(W[314]), S(W[462]), S(W[520]), S(W[521]), S(W[522]), S(W[523]), S(W[470]), S(W[524]), S(W[472]), S(W[525]), S(W[526]) }), 12) }), 6), js_objlit(KT[65], Vs({ S(W[325]), S(W[527]), js_arr(Vs({ S(W[461]), N(1.9f) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[323]), S(W[326]), S(W[462]), S(W[489]), S(W[528]), S(W[529]), S(W[530]), S(W[531]) }), 8) }), 6), js_objlit(KT[65], Vs({ S(W[158]), S(W[532]), js_arr(Vs({ S(W[158]), N(2.45f) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739, TRIM_740 }), 4), js_arr(Vs({ S(W[323]), S(W[533]), S(W[534]), S(W[535]), S(W[536]), S(W[537]), S(W[538]), S(W[539]), S(W[540]), S(W[541]), S(W[542]), S(W[543]), S(W[544]), S(W[545]), S(W[546]), S(W[547]), S(W[548]), S(W[549]), S(W[550]), S(W[551]), S(W[552]), S(W[553]), S(W[554]), S(W[555]) }), 24) }), 6), js_objlit(KT[65], Vs({ S(W[329]), S(W[556]), js_arr(Vs({ S(W[557]), N(2.2f) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), S(W[29]), COLOR_739, TRIM_740 }), 5), js_arr(Vs({ S(W[330]), S(W[558]), S(W[559]), S(W[386]), S(W[560]), S(W[561]), S(W[562]), S(W[385]), S(W[563]), S(W[564]), S(W[565]), S(W[566]), S(W[468]), S(W[567]), S(W[568]), S(W[569]), S(W[570]), S(W[571]) }), 18) }), 6), js_objlit(KT[65], Vs({ S(W[184]), S(W[572]), js_arr(Vs({ S(W[557]), N(1.6f) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[323]), S(W[332]), S(W[573]), S(W[574]), S(W[575]), S(W[576]), S(W[577]), S(W[578]), S(W[550]), S(W[579]) }), 10) }), 6), js_objlit(KT[66], Vs({ S(W[341]), S(W[580]), N((float)(2)), js_arr(Vs({ S(W[341]), N(2.05f) }), 2), S(W[341]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[342]), S(W[390]), S(W[581]), S(W[582]), S(W[583]), S(W[584]), S(W[554]), S(W[319]), S(W[449]), S(W[450]), S(W[451]), S(W[585]), S(W[586]), S(W[452]), S(W[453]) }), 15) }), 7), js_objlit(KT[65], Vs({ S(W[333]), S(W[587]), js_arr(Vs({ S(W[588]), N((float)(2)) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), S(W[27]), COLOR_739, TRIM_740 }), 5), js_arr(Vs({ S(W[334]), S(W[589]), S(W[463]), S(W[590]), S(W[387]), S(W[591]), S(W[592]), S(W[593]), S(W[594]), S(W[595]), S(W[596]), S(W[597]), S(W[598]), S(W[570]) }), 14) }), 6), js_objlit(KT[65], Vs({ S(W[336]), S(W[599]), js_arr(Vs({ S(W[600]), N(1.3f) }), 2), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739, TRIM_740 }), 4), js_arr(Vs({ S(W[337]), S(W[601]), S(W[389]), S(W[602]), S(W[603]), S(W[388]), S(W[604]), S(W[605]), S(W[606]), S(W[607]), S(W[608]), S(W[609]), S(W[610]), S(W[611]) }), 14) }), 6), js_objlit(KT[66], Vs({ S(W[340]), S(W[612]), N((float)(1)), js_arr(Vs({ S(W[455]) }), 1), S(W[327]), js_arr(Vs({ STYLE_738, S(W[24]), COLOR_739 }), 3), js_arr(Vs({ S(W[323]), S(W[613]), S(W[614]), S(W[615]), S(W[616]), S(W[617]), S(W[618]), S(W[619]), S(W[620]) }), 9) }), 7) }), 19);
ATTR_742 = js_objlit(KT[1], Vs({ S(W[14]), S(W[15]), S(W[16]), S(W[17]), S(W[18]), S(W[19]), S(W[20]), S(W[21]), S(W[22]) }), 9);
ENDS_743 = js_objlit(KT[2], Vs({ js_arr(Vs({ S(W[32]), S(W[33]) }), 2), js_arr(Vs({ S(W[34]), S(W[35]) }), 2), js_arr(Vs({ S(W[36]), S(W[37]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2), js_arr(Vs({ S(W[39]), S(W[28]) }), 2), js_arr(Vs({ S(W[34]), S(W[38]) }), 2) }), 6);
part_744 = js_fn(w114, nullptr, 0);
of_745 = js_fn(w116, nullptr, 0);
sliders_746 = js_fn(w117, nullptr, 0);
palette_747 = js_fn(w119, nullptr, 0);
col_748 = js_fn(w120, nullptr, 0);
set_749 = js_fn(w121, nullptr, 0);
MAN_750 = js_fn(w123, nullptr, 0);
WOMAN_751 = js_fn(w124, nullptr, 0);
copy_752 = js_fn(w125, nullptr, 0);



ABC_756 = S(W[621]);
list_757 = js_fn(w135, nullptr, 0);
fields_758 = ({ V t_863 = js_arr(nullptr, 0); js_push_all(t_863, b135(js_mcall(PARTS_741, W[250], M_filter, 1, Vs({ js_fn(w138, nullptr, 0) })))); js_push_all(t_863, b135(js_mcall(PARTS_741, W[250], M_filter, 1, Vs({ js_fn(w139, nullptr, 0) })))); js_push_all(t_863, js_mcall(js_mcall(PARTS_741, W[250], M_filter, 1, Vs({ js_fn(w140, nullptr, 0) })), W[245], M_map, 1, Vs({ js_fn(w141, nullptr, 0) }))); js_push_all(t_863, b135(js_mcall(PARTS_741, W[250], M_filter, 1, Vs({ js_fn(w142, nullptr, 0) })))); t_863; });
isSlider_759 = js_fn(w143, nullptr, 0);
code_760 = js_fn(w144, nullptr, 0);

hand_762 = js_fn(w148, nullptr, 0);
set(js_global("window"), W[639], js_objlit(KT[67], Vs({ PARTS_741, COLORS_736, ATTR_742, ENDS_743, part_744, of_745, sliders_746, palette_747, js_fn(w149, nullptr, 0), hand_762, js_fn(w150, nullptr, 0), MAN_750, WOMAN_751, copy_752, change_753, random_755, dice_754, code_760, read_761, js_fn(w151, nullptr, 0), js_fn(w152, nullptr, 0) }), 21), &C[568]);

}
/* from, avatar-moves.js:102 */
static float b164(V *E, float a_925, float b_926) {
return (a_925 + ((b_926 - a_925) * num(js_call(E[0], 0, nullptr))));
}
static V w164(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b164(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* hand, avatar-moves.js:103 */
static V b165(V *E) {
V a_927 = js_call(E[0], 2, Vs({ N((-1.2f)), N(1.65f) })); (void)a_927;
V l_928 = js_call(E[0], 2, Vs({ N(0.62f), N(0.98f) })); (void)l_928;
V f_929 = js_call(E[0], 2, Vs({ N((-0.15f)), N(0.5f) })); (void)f_929;
return js_arr(Vs({ N(((cosf(num(a_927)) * num(l_928)) * ((float)(1) - (fabsf(num(f_929)) * 0.3f)))), N((sinf(num(a_927)) * num(l_928))), f_929 }), 3);
return UNDEF;
}
static V w165(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b165(E)); }
/* foot, avatar-moves.js:104 */
static V b167(V *E, V m_936) {
return ((eq(N((float)(num(E[0]))), m_936)) ? js_arr(Vs({ js_call(E[1], 2, Vs({ N(0.05f), N(0.55f) })), js_call(E[1], 2, Vs({ N(0.1f), N(0.6f) })), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.45f) })) }), 3) : js_arr(Vs({ (tru(num(E[0])) ? js_call(E[1], 2, Vs({ N(0.02f), N(0.1f) })) : E[2]), N((float)(0)), N((float)(0)) }), 3));
}
static V w167(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b167(E, (n > 0 ? A[0] : UNDEF))); }
/* q, avatar-moves.js:10 */
static V b156(V p_948) {
V o_896 = p_948; (void)o_896; return ({ V t_950 = ({ V t_951 = js_arr(nullptr, 0); js_push(t_951, js_objlit(nullptr, nullptr, 0)); js_push(t_951, STAND_867); js_push_all(t_951, o_896); t_951; }); V t_949 = idx(t_950, 0); for (int i_ = 1; i_ < t_950.o->n; i_++) js_assign(t_949, t_950.o->v[i_]); t_949; });
}
static V w156(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b156(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* pose, avatar-moves.js:104 */
static V b166(V *E) {
bool low_930 = (num(js_call(E[0], 0, nullptr)) < 0.3f); (void)low_930;
int up_931 = (((num(js_call(E[0], 0, nullptr)) < 0.45f)) ? 0 : (((num(js_call(E[0], 0, nullptr)) < 0.5f)) ? 1 : 2)); (void)up_931;
V w_932 = js_call(E[1], 2, Vs({ N(0.12f), N(0.34f) })); (void)w_932;
V foot_933 = js_fn(w167, Vs({ val(up_931), E[1], w_932 }), 3); (void)foot_933;
V R_934 = js_call(E[2], 0, nullptr); (void)R_934;
V L_935 = (((num(js_call(E[0], 0, nullptr)) < 0.35f)) ? R_934 : js_call(E[2], 0, nullptr)); (void)L_935;
return b156(js_arr(Vs({ js_objlit(KT[68], Vs({ ((low_930) ? js_call(E[1], 2, Vs({ N(0.62f), N(0.78f) })) : js_call(E[1], 2, Vs({ N(0.86f), N(0.97f) }))), js_call(E[1], 2, Vs({ N((-0.1f)), N(0.1f) })), js_call(E[1], 2, Vs({ N((-0.24f)), N(0.24f) })), js_call(E[1], 2, Vs({ N((-0.12f)), N(0.25f) })), js_call(E[1], 2, Vs({ N((-0.5f)), N(0.5f) })), js_arr(Vs({ js_call(E[1], 2, Vs({ N((-0.15f)), N(0.15f) })), js_call(E[1], 2, Vs({ N((-0.3f)), N(0.3f) })), js_call(E[1], 2, Vs({ N((-0.4f)), N(0.4f) })) }), 3), L_935, R_934, js_call(foot_933, 1, Vs({ N((float)(1)) })), js_call(foot_933, 1, Vs({ N((float)(2)) })), js_call(E[1], 2, Vs({ N((float)(0)), N(1.2f) })), N((((num(js_call(E[0], 0, nullptr)) < 0.3f)) ? 0.4f : (float)(0))) }), 12) }), 1));
return UNDEF;
}
static V w166(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b166(E)); }
/* put, avatar-moves.js:105 */
static V b168(V *E, V P_937, V dt_938) {
P_937 = ({ V t_952 = js_objlit(nullptr, nullptr, 0); js_assign(t_952, P_937); js_put(t_952, W[79], js_add(get(P_937, W[79], &C[570]), E[0].o->v[0])); t_952; });
(void)js_mcall(E[1], W[219], M_push, 1, Vs({ ({ V t_953 = js_objlit(nullptr, nullptr, 0); js_put(t_953, W[201], E[2].o->v[0]); js_assign(t_953, P_937); t_953; }) }));
bset(E[2].o, js_add(E[2].o->v[0], dt_938));
return UNDEF;
}
static V w168(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b168(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* flip, avatar-moves.js:11 */
static V b157(V P_897) {
return ({ V t_954 = js_objlit(nullptr, nullptr, 0); js_assign(t_954, P_897); js_put(t_954, W[641], get(P_897, W[642], &C[571])); js_put(t_954, W[642], get(P_897, W[641], &C[572])); js_put(t_954, W[643], get(P_897, W[92], &C[573])); js_put(t_954, W[92], get(P_897, W[643], &C[574])); js_put(t_954, W[275], N((-num(get(P_897, W[275], &C[575]))))); js_put(t_954, W[305], N((-num(get(P_897, W[305], &C[576]))))); js_put(t_954, W[85], N((-num(get(P_897, W[85], &C[577]))))); js_put(t_954, W[292], js_arr(Vs({ idx(get(P_897, W[292], &C[578]), 0), N((-num(idx(get(P_897, W[292], &C[579]), 1)))), N((-num(idx(get(P_897, W[292], &C[580]), 2)))) }), 3)); js_put(t_954, W[79], N((-num(get(P_897, W[79], &C[581]))))); js_put(t_954, W[645], N((-num(get(P_897, W[645], &C[582]))))); js_put(t_954, W[295], N((-num(get(P_897, W[295], &C[583]))))); t_954; });
}
static V w157(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b157((n > 0 ? A[0] : UNDEF))); }
/* UPS, avatar-moves.js:118 */
static V b169() {
return b156(js_arr(Vs({ UP_874, js_objlit(KT[69], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.93f), N((float)(0)) }), 3), N(0.97f) }), 4) }), 2));
return UNDEF;
}
static V w169(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b169()); }
/* dance, avatar-moves.js:100 */
static V b163(V seed_914) {
if (tru(idx(made_893, seed_914))) { return idx(made_893, seed_914); }
V d_915 = js_mcall(get(js_global("window"), W[639], &C[569]), W[636], M_none, 1, Vs({ js_add(seed_914, (float)(7)) })); (void)d_915;
V from_916 = js_fn(w164, Vs({ d_915 }), 1); (void)from_916;
V keys_917 = js_arr(nullptr, 0); (void)keys_917;
float B_918 = 0.46f; (void)B_918;
Obj *t_919 = box(val(0));
Obj *turn_920 = box(val(0));
V hand_921 = js_fn(w165, Vs({ from_916 }), 1); (void)hand_921;
V pose_922 = js_fn(w166, Vs({ d_915, from_916, hand_921 }), 3); (void)pose_922;
V put_923 = js_fn(w168, Vs({ O(turn_920), keys_917, O(t_919) }), 3); (void)put_923;
{ int bar_939 = 0; (void)bar_939; for (; ((bar_939 < 8)); bar_939++) { V A_940 = js_call(pose_922, 0, nullptr); (void)A_940;
V C_941 = (((num(js_call(d_915, 0, nullptr)) < 0.6f)) ? b157(A_940) : js_call(pose_922, 0, nullptr)); (void)C_941;
V kind_942 = js_call(d_915, 0, nullptr); (void)kind_942;
if (((num(kind_942) < 0.16f))) { (void)js_call(put_923, 2, Vs({ ({ V t_955 = js_objlit(nullptr, nullptr, 0); js_assign(t_955, A_940); js_put(t_955, W[121], N(0.7f)); js_put(t_955, W[643], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_955, W[92], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_955; }), N((B_918 * 0.5f)) }));
(void)js_call(put_923, 2, Vs({ ({ V t_956 = js_objlit(nullptr, nullptr, 0); js_assign(t_956, A_940); js_put(t_956, W[121], N((float)(1))); js_put(t_956, W[297], N((float)(1))); t_956; }), N((B_918 * 0.55f)) }));
(void)js_call(put_923, 2, Vs({ ({ V t_957 = js_objlit(nullptr, nullptr, 0); js_assign(t_957, C_941); js_put(t_957, W[297], N((float)(1))); js_put(t_957, W[121], N(0.85f)); js_put(t_957, W[643], js_arr(Vs({ js_call(from_916, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_916, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_957, W[92], js_arr(Vs({ js_call(from_916, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_916, 2, Vs({ N(0.05f), N(0.3f) })), N((float)(0)) }), 3)); t_957; }), N((B_918 * 0.55f)) }));
(void)js_call(put_923, 2, Vs({ ({ V t_958 = js_objlit(nullptr, nullptr, 0); js_assign(t_958, C_941); js_put(t_958, W[121], N(0.9f)); js_put(t_958, W[643], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_958, W[92], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_958; }), N((B_918 * 0.4f)) }));
(void)js_call(put_923, 2, Vs({ ({ V t_959 = js_objlit(nullptr, nullptr, 0); js_assign(t_959, C_941); js_put(t_959, W[121], N(0.7f)); js_put(t_959, W[643], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_959, W[92], js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3)); t_959; }), N(B_918) })); } else { if (((num(kind_942) < 0.32f))) { int m_943 = (((num(js_call(d_915, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_943;
(void)js_call(put_923, 2, Vs({ A_940, N(B_918) }));
(void)js_call(put_923, 2, Vs({ ({ V t_960 = js_objlit(nullptr, nullptr, 0); js_assign(t_960, C_941); js_put(t_960, W[643], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_960, W[92], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); js_put(t_960, W[646], N((float)(1))); t_960; }), N((B_918 * 1.5f)) }));
bset(turn_920, js_add(turn_920->v[0], (float)((m_943 * (((num(js_call(d_915, 0, nullptr)) < 0.4f)) ? 2 : 1)))));
(void)js_call(put_923, 2, Vs({ ({ V t_961 = js_objlit(nullptr, nullptr, 0); js_assign(t_961, C_941); js_put(t_961, W[643], js_arr(Vs({ N(0.1f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_961, W[92], js_arr(Vs({ N(0.14f), N(0.1f), N((float)(0)) }), 3)); t_961; }), N((B_918 * 0.5f)) })); } else { if (((num(kind_942) < 0.42f))) { int m_944 = (((num(js_call(d_915, 0, nullptr)) < 0.5f)) ? 1 : (-1)); (void)m_944;
(void)js_call(put_923, 2, Vs({ ({ V t_962 = js_objlit(nullptr, nullptr, 0); js_assign(t_962, b169()); js_put(t_962, W[121], N(0.9f)); js_put(t_962, W[646], N((float)(1))); js_put(t_962, W[645], N((0.06f * (float)(m_944)))); t_962; }), N(B_918) }));
(void)js_call(put_923, 2, Vs({ ({ V t_963 = js_objlit(nullptr, nullptr, 0); js_assign(t_963, b169()); js_put(t_963, W[643], js_arr(Vs({ js_call(from_916, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_916, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_916, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_963, W[92], js_arr(Vs({ js_call(from_916, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_916, 2, Vs({ N((float)(0)), N(0.3f) })), js_call(from_916, 2, Vs({ N((-0.2f)), N(0.3f) })) }), 3)); js_put(t_963, W[645], N((0.5f * (float)(m_944)))); t_963; }), N(B_918) }));
(void)js_call(put_923, 2, Vs({ ({ V t_964 = js_objlit(nullptr, nullptr, 0); js_assign(t_964, b169()); js_put(t_964, W[643], js_arr(Vs({ js_call(from_916, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_916, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_964, W[92], js_arr(Vs({ js_call(from_916, 2, Vs({ N(0.1f), N(0.6f) })), js_call(from_916, 2, Vs({ N((float)(0)), N(0.3f) })), N((float)(0)) }), 3)); js_put(t_964, W[645], N((0.5f * (float)(m_944)))); t_964; }), N(B_918) }));
(void)js_call(put_923, 2, Vs({ ({ V t_965 = js_objlit(nullptr, nullptr, 0); js_assign(t_965, b169()); js_put(t_965, W[645], N((float)((1 * m_944)))); js_put(t_965, W[643], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_965, W[92], js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3)); t_965; }), N(B_918) }));
set(idx(keys_917, (js_len(keys_917) - (float)(1))), W[248], val(m_944), &C[584]); } else { (void)js_call(put_923, 2, Vs({ A_940, N(B_918) }));
(void)js_call(put_923, 2, Vs({ C_941, N(B_918) }));
if (((num(js_call(d_915, 0, nullptr)) < 0.5f))) { (void)js_call(put_923, 2, Vs({ A_940, N(B_918) }));
(void)js_call(put_923, 2, Vs({ C_941, N(B_918) })); } } } } } }
V over_924 = val(0); (void)over_924;
{ V l_966 = keys_917; if (l_966.t != T_OBJ || l_966.o->kind != K_ARR) js_bad("for of"); else for (int i_967 = 0; i_967 < l_966.o->n; i_967++) { V K_945 = l_966.o->v[i_967]; (void)K_945; { ({ V t_969 = K_945;  auto t_971 = js_add(get(t_969, W[645], &C[585]), over_924); set(t_969, W[645], t_971, &C[585]); (void)0; });
if (tru(get(K_945, W[248], &C[586]))) { over_924 = js_add(over_924, get(K_945, W[248], &C[587])); } } } }
(void)js_mcall(keys_917, W[219], M_push, 1, Vs({ ({ V t_972 = js_objlit(nullptr, nullptr, 0); js_assign(t_972, idx(keys_917, 0)); js_put(t_972, W[201], t_919->v[0]); js_put(t_972, W[79], js_add(get(idx(keys_917, 0), W[79], &C[588]), turn_920->v[0])); js_put(t_972, W[645], js_add(get(idx(keys_917, 0), W[645], &C[589]), over_924)); t_972; }) }));
return ({ auto t_973 = js_objlit(KT[70], Vs({ js_add(S(W[647]), seed_914), js_add(S(W[648]), seed_914), S(W[649]), keys_917, N((float)(1)) }), 5); setidx(made_893, seed_914, t_973); t_973; });
return UNDEF;
}
static V w163(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b163((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:12 */
static V b159(V p_975) {
V t_903 = idx(p_975, 0); (void)t_903; V o_904 = js_slice(p_975, 1); (void)o_904; return ({ V t_976 = js_objlit(nullptr, nullptr, 0); js_put(t_976, W[201], t_903); js_assign(t_976, ({ V t_977 = ({ V t_978 = js_arr(nullptr, 0); js_push_all(t_978, o_904); t_978; }); w156(nullptr, t_977.o->n, t_977.o->v); })); t_976; });
}
static V w159(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b159((n > 0 ? A[0] : UNDEF))); }
/* move, avatar-moves.js:12 */
static V b158(V id_898, V name_899, V group_900, V keys_901, V more_902) {
return js_mcall(M_869, W[219], M_push, 1, Vs({ ({ V t_974 = js_objlit(nullptr, nullptr, 0); js_put(t_974, W[309], id_898); js_put(t_974, W[457], name_899); js_put(t_974, W[650], group_900); js_put(t_974, W[651], js_mcall(keys_901, W[245], M_map, 1, Vs({ js_fn(w159, nullptr, 0) }))); js_put(t_974, W[652], N((float)(0))); js_assign(t_974, more_902); t_974; }) }));
}
static V w158(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b158((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-moves.js:14 */
static V b161(V *E, V p_980) {
V t_908 = idx(p_980, 0); (void)t_908; V o_909 = js_slice(p_980, 1); (void)o_909; V P_910 = b157(({ V t_981 = ({ V t_982 = js_arr(nullptr, 0); js_push_all(t_982, o_909); t_982; }); w156(nullptr, t_981.o->n, t_981.o->v); })); (void)P_910;
{ V l_983 = js_keys(E[0]); for (int i_984 = 0; i_984 < l_983.o->n; i_984++) { V n_911 = l_983.o->v[i_984]; (void)n_911; { ({ V t_985 = P_910; auto t_986 = n_911; auto t_987 = js_add(idx(t_985, t_986), idx(E[0], n_911)); setidx(t_985, t_986, t_987); (void)0; }); } } }
return js_arr(Vs({ js_add(t_908, E[1]), P_910 }), 2);
return UNDEF;
}
static V w161(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b161(E, (n > 0 ? A[0] : UNDEF))); }
/* both, avatar-moves.js:14 */
static V b160(V len_905, V keys_906, V on_907) {
if (on_907.t == T_UNDEF) on_907 = js_objlit(nullptr, nullptr, 0); return ({ V t_979 = js_arr(nullptr, 0); js_push_all(t_979, keys_906); js_push_all(t_979, js_mcall(keys_906, W[245], M_map, 1, Vs({ js_fn(w161, Vs({ on_907, len_905 }), 2) }))); t_979; });
}
static V w160(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b160((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-moves.js:69 */
static V b162(V p_993) {
V t_912 = idx(p_993, 0); (void)t_912; V o_913 = js_slice(p_993, 1); (void)o_913; return ({ V t_994 = js_arr(nullptr, 0); js_push(t_994, t_912); js_push_all(t_994, o_913); js_push(t_994, js_objlit(KT[114], Vs({ N(0.2f) }), 1)); t_994; });
}
static V w162(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b162((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static bool b171(V *E, V m_947) {
return (eq(get(m_947, W[309], &C[590]), E[0]));
}
static V w171(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b171(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-moves.js:119 */
static V b170(V id_946) {
return ({ auto t_1005 = js_mcall(M_869, W[308], M_find, 1, Vs({ js_fn(w171, Vs({ id_946 }), 1) })); tru(t_1005) ? t_1005 : idx(M_869, 0); });
}
static V w170(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b170((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-moves.js */
static void s172(void) {
dance_894 = js_fn(w163, nullptr, 0); UPS_895 = js_fn(w169, nullptr, 0); 
STAND_867 = js_objlit(KT[71], Vs({ N(0.975f), N((float)(0)), N((float)(0)), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.2f), N((-0.95f)), N(0.06f) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.16f), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)) }), 21);
q_868 = js_fn(w156, nullptr, 0);
M_869 = js_arr(nullptr, 0);
flip_870 = js_fn(w157, nullptr, 0);
move_871 = js_fn(w158, nullptr, 0);
both_872 = js_fn(w160, nullptr, 0);
GUARD_873 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((-0.18f)), N(0.42f) }), 3) }), 2);
UP_874 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3), js_arr(Vs({ N(0.28f), N(0.95f), N(0.05f) }), 3) }), 2);
FISTS_875 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.16f) }), 3) }), 2);
(void)b158(S(W[655]), S(W[656]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(1.1f), js_objlit(KT[73], Vs({ N(0.955f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.03f), N((float)(0)), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[74], Vs({ N(0.05f), N(0.03f), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 3) }), 2), js_arr(Vs({ N(3.3f), js_objlit(KT[75], Vs({ N(0.955f), N(0.05f), N(0.03f), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N(0.22f), N((-0.93f)), N(0.08f) }), 3), js_arr(Vs({ N((float)(0)), N(0.06f), N(0.15f) }), 3) }), 6) }), 2), js_arr(Vs({ N(4.4f), js_objlit(KT[74], Vs({ N((-0.05f)), N((-0.03f)), js_arr(Vs({ N((float)(0)), N((-0.06f)), N((-0.15f)) }), 3) }), 3) }), 2), js_arr(Vs({ N(5.5f), js_objlit(KT[76], Vs({ N(0.955f), N((-0.05f)), N((-0.03f)) }), 3) }), 2), js_arr(Vs({ N(6.6f) }), 1) }), 7), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[106]), S(W[658]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), js_objlit(KT[78], Vs({ js_arr(Vs({ N(0.42f), N(0.72f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.12f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.55f), js_objlit(KT[78], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[78], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3), N(0.3f) }), 4) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[79], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[79], Vs({ js_arr(Vs({ N(0.3f), N(0.78f), N(0.12f) }), 3), N((-0.05f)), js_arr(Vs({ N((float)(0)), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[79], Vs({ js_arr(Vs({ N(0.72f), N(0.55f), N(0.12f) }), 3), N((-0.06f)), js_arr(Vs({ N((float)(0)), N(0.14f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.8f) }), 1) }), 8), UNDEF);
(void)b158(S(W[659]), S(W[660]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.55f), js_objlit(KT[80], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.15f), js_objlit(KT[80], Vs({ N(0.95f), N(0.95f), N((-0.14f)), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.45f) }), 3), js_arr(Vs({ N(0.5f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.35f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(1.75f) }), 1) }), 4), UNDEF);
(void)b158(S(W[661]), S(W[662]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[81], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2), js_arr(Vs({ N(0.16f), js_objlit(KT[82], Vs({ js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.62f) }), 3), N(0.95f), N(0.4f) }), 4) }), 2), js_arr(Vs({ N(0.32f), js_objlit(KT[81], Vs({ js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N((-0.25f)), N(0.6f) }), 3), N(0.4f) }), 3) }), 2) }), 3), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[663]), S(W[664]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[83], Vs({ N(0.5f), N(0.5f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), N(0.05f) }), 6) }), 2), js_arr(Vs({ N(1.05f), js_objlit(KT[84], Vs({ N(0.05f), N(0.12f), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.3f)) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(1.35f), js_objlit(KT[84], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[85], Vs({ N(0.05f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f), js_arr(Vs({ N((float)(0)), N(0.14f), N((-0.3f)) }), 3) }), 9) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[84], Vs({ N(0.06f), N((-0.12f)), N((-0.4f)), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.38f) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N(0.16f) }), 3), js_arr(Vs({ N(0.42f), N((-0.86f)), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N((-0.35f)), N(0.55f) }), 3), N(0.1f) }), 8) }), 2) }), 6), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.6f), N((float)(4)) }), 2) }), 1));
(void)b158(S(W[666]), S(W[667]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[87], Vs({ N(0.5f), N(0.4f), N((-0.05f)), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.4f) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[88], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[89], Vs({ N(0.06f), N((-0.04f)), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(4.2f), js_objlit(KT[90], Vs({ N(0.05f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.02f), N(0.36f) }), 3), N((float)(3)), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), js_arr(Vs({ N(0.34f), N((-0.72f)), N(0.5f) }), 3), N((float)(1)) }), 7) }), 2) }), 5), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.6f), N(4.2f) }), 2) }), 1));
LIE_876 = js_objlit(KT[91], Vs({ N(0.98f), N(0.23f), N((-0.25f)), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N(0.35f), N((-0.9f)), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.55f)) }), 3) }), 6);
(void)b158(S(W[668]), S(W[669]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.5f), js_objlit(KT[92], Vs({ N(0.45f), N(0.4f), N(0.12f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 5) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[84], Vs({ N(0.06f), N((-0.1f)), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), N(0.2f) }), 8) }), 2), js_arr(Vs({ N(1.6f), LIE_876, js_objlit(KT[93], Vs({ js_arr(Vs({ N(0.16f), N((float)(0)), N(0.1f) }), 3), N(0.8f) }), 2) }), 3), js_arr(Vs({ N(2.4f), LIE_876, js_objlit(KT[94], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3), js_arr(Vs({ N(3.8f), LIE_876, js_objlit(KT[95], Vs({ js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.52f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((-0.7f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(5.2f), LIE_876, js_objlit(KT[94], Vs({ js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.6f), N(0.55f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.16f), N(0.05f) }), 3) }), 4) }), 3) }), 7), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.4f), N(5.2f) }), 2) }), 1));
(void)b158(S(W[670]), S(W[671]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[96], Vs({ N(0.5f), N(0.8f), js_arr(Vs({ N(0.5f), N(0.8f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[97], Vs({ N(0.45f), N(0.5f), N(0.12f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.3f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.4f), js_objlit(KT[98], Vs({ N(0.06f), N((-0.4f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.86f)), N((-0.4f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(2.1f), LIE_876, js_objlit(KT[99], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.7f), LIE_876, js_objlit(KT[100], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.45f)), N(0.5f) }), 3), N(0.35f), N((-0.05f)) }), 5) }), 3), js_arr(Vs({ N(5.3f), LIE_876, js_objlit(KT[99], Vs({ N((float)(1)), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.4f) }), 3) }), 3) }), 3) }), 6), js_objlit(KT[86], Vs({ js_arr(Vs({ N(2.1f), N(5.3f) }), 2) }), 1));
(void)b158(S(W[672]), S(W[673]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[101], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.12f)), N(0.15f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[102], Vs({ js_arr(Vs({ N(0.2f), N(0.2f), N(0.75f) }), 3), js_arr(Vs({ N((-0.2f)), N(0.3f), N(0.55f) }), 3), N((float)(1)), N((-0.25f)), N(0.3f), N(0.9f) }), 6) }), 2) }), 2), js_objlit(KT[103], Vs({ N((float)(1)) }), 1));
DOWN_877 = js_objlit(KT[104], Vs({ N(0.6f), N(0.55f), N((-0.12f)), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N((-0.7f)) }), 3), js_arr(Vs({ N((-0.3f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
LAND_878 = js_objlit(KT[104], Vs({ N(0.64f), N(0.45f), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N((-0.25f)), N((float)(0)), N((float)(0)) }), 3) }), 6);
(void)b158(S(W[675]), S(W[676]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_877 }), 2), js_arr(Vs({ N(0.44f), UP_874, js_objlit(KT[105], Vs({ N((float)(1)), N((float)(1)), N(0.6f) }), 3) }), 3), js_arr(Vs({ N(0.78f), UP_874, js_objlit(KT[106], Vs({ N(0.85f), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.24f), N(0.2f), N((-0.12f)) }), 3), N((float)(1)), N(0.6f) }), 5) }), 3), js_arr(Vs({ N(1.12f), js_objlit(KT[107], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N(0.1f) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.26f), LAND_878 }), 2), js_arr(Vs({ N(1.6f) }), 1) }), 7), UNDEF);
(void)b158(S(W[677]), S(W[678]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.18f), js_objlit(KT[108], Vs({ N(0.82f), N(0.15f) }), 2) }), 2), js_arr(Vs({ N(0.26f), js_objlit(KT[109], Vs({ N(0.98f), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.4f)), N((float)(0)) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.42f), js_objlit(KT[110], Vs({ N(0.93f), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.82f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.02f), N((float)(0)) }), 3), N((float)(1)), N(0.5f) }), 7) }), 2), js_arr(Vs({ N(0.56f), js_objlit(KT[111], Vs({ N(0.9f), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[111], Vs({ N(0.8f), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.84f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[112], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N((-0.2f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(1.02f) }), 1) }), 8), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
TUCK_879 = js_objlit(KT[113], Vs({ N(0.52f), N(0.75f), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.1f), N((-0.78f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.12f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)), N((float)(1)) }), 9);
(void)b158(S(W[679]), S(W[680]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[114], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_877, js_objlit(KT[114], Vs({ N(0.19f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_874, js_objlit(KT[115], Vs({ N((float)(1)), N(0.2f), N((-0.05f)), N((float)(1)), N((float)(1)), N((-0.15f)) }), 6) }), 3), js_arr(Vs({ N(0.7f), TUCK_879, js_objlit(KT[116], Vs({ N(0.2f), N((-0.36f)) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_879, js_objlit(KT[116], Vs({ N(0.2f), N((-0.76f)) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[117], Vs({ N(0.2f), N((-0.97f)), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_878, js_objlit(KT[116], Vs({ N(0.2f), N((float)((-1))) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_988 = js_objlit(nullptr, nullptr, 0); js_put(t_988, W[79], N(0.1f)); js_put(t_988, W[654], N((float)((-1)))); js_assign(t_988, UP_874); js_put(t_988, W[102], N(0.5f)); t_988; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[118], Vs({ N((float)((-1))) }), 1) }), 2) }), 9), UNDEF);
(void)b158(S(W[681]), S(W[682]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[114], Vs({ N(0.1f) }), 1) }), 2), js_arr(Vs({ N(0.34f), DOWN_877, js_objlit(KT[114], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(0.5f), UP_874, js_objlit(KT[119], Vs({ N((float)(1)), N(0.2f), N(0.06f), N((float)(1)), N((float)(1)) }), 5) }), 3), js_arr(Vs({ N(0.7f), TUCK_879, js_objlit(KT[116], Vs({ N(0.2f), N(0.36f) }), 2) }), 3), js_arr(Vs({ N(0.96f), TUCK_879, js_objlit(KT[116], Vs({ N(0.2f), N(0.76f) }), 2) }), 3), js_arr(Vs({ N(1.2f), js_objlit(KT[117], Vs({ N(0.2f), N(0.98f), N(0.88f), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.3f), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_878, js_objlit(KT[116], Vs({ N(0.2f), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_989 = js_objlit(nullptr, nullptr, 0); js_put(t_989, W[79], N(0.1f)); js_put(t_989, W[654], N((float)(1))); js_assign(t_989, UP_874); js_put(t_989, W[102], N(0.5f)); t_989; }) }), 2), js_arr(Vs({ N(2.2f), js_objlit(KT[118], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
WHEEL_880 = js_objlit(KT[120], Vs({ N((float)(1)), N(0.9f), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N(0.12f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b158(S(W[683]), S(W[684]), S(W[676]), b160(N(2.1f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[121], Vs({ N((-0.55f)) }), 1) }), 2), js_arr(Vs({ N(0.35f), UP_874, js_objlit(KT[122], Vs({ N((-0.6f)), js_arr(Vs({ N(0.3f), N(0.12f), N((float)(0)) }), 3), N((-0.08f)) }), 3) }), 3), js_arr(Vs({ N(0.55f), WHEEL_880, js_objlit(KT[123], Vs({ N((-0.42f)), N(0.1f) }), 2) }), 3), js_arr(Vs({ N(1.35f), WHEEL_880, js_objlit(KT[123], Vs({ N(0.42f), N(0.9f) }), 2) }), 3), js_arr(Vs({ N(1.6f), UP_874, js_objlit(KT[124], Vs({ N(0.55f), N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.05f), js_objlit(KT[123], Vs({ N(0.55f), N((float)(1)) }), 2) }), 2) }), 6), js_objlit(KT[125], Vs({ N((float)(1)) }), 1)), UNDEF);
HAND_881 = js_objlit(KT[126], Vs({ N((float)(1)), N(0.98f), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N(0.96f), N((float)(0)) }), 3), N(0.5f) }), 5);
(void)b158(S(W[198]), S(W[685]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.35f), UP_874, js_objlit(KT[127], Vs({ N(0.1f), js_arr(Vs({ N(0.3f), N(0.1f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.95f), HAND_881, js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.1f), N(0.2f) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.4f), HAND_881, js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.9f), HAND_881, js_objlit(KT[129], Vs({ js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), N(0.51f) }), 3) }), 3), js_arr(Vs({ N(2.4f), HAND_881, js_objlit(KT[129], Vs({ js_arr(Vs({ N(0.05f), N(0.02f), N(0.35f) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N((-0.35f)) }), 3), N(0.49f) }), 3) }), 3), js_arr(Vs({ N(2.9f), HAND_881, js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.5f), UP_874, js_objlit(KT[130], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.05f), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N((float)(4)), js_objlit(KT[125], Vs({ N((float)(1)) }), 1) }), 2) }), 9), UNDEF);
(void)b158(S(W[686]), S(W[687]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[131], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), UP_874, js_objlit(KT[132], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.55f), js_objlit(KT[110], Vs({ N(0.8f), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.6f), N(0.3f), N(0.1f) }), 3), N((float)(1)), N(0.7f) }), 7) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[107], Vs({ N(0.95f), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[131], Vs({ N(0.7f), N(0.2f), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 4) }), 2), js_arr(Vs({ N(1.24f), UP_874, js_objlit(KT[133], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(1.48f), TUCK_879, js_objlit(KT[118], Vs({ N((-0.35f)) }), 1) }), 3), js_arr(Vs({ N(1.86f), TUCK_879, js_objlit(KT[118], Vs({ N((-0.75f)) }), 1) }), 3), js_arr(Vs({ N(2.1f), js_objlit(KT[134], Vs({ N(0.95f), N((float)((-1))), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.7f), N(0.1f), N((float)(0)) }), 3) }), 4) }), 2), js_arr(Vs({ N(2.24f), js_objlit(KT[135], Vs({ N(0.7f), N(0.2f), N((float)((-1))), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N((-0.7f)), N(0.1f) }), 3) }), 5) }), 2) }), 10), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[219]), S(W[688]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[136], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.45f), js_objlit(KT[137], Vs({ N((float)(1)), N(0.97f), N(0.235f), N(0.22f), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.3f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 8) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[136], Vs({ N((float)(1)), N(0.97f), N(0.205f), N(0.22f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N((-0.5f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 3), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[689]), S(W[690]), S(W[691]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), js_objlit(KT[138], Vs({ N(0.88f), N((-0.6f)), js_arr(Vs({ N(0.8f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N((float)(0)), N(0.7f) }), 3), N(0.1f) }), 5) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.05f), N((float)(0)) }), 3), N(0.25f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(1.7f), js_objlit(KT[139], Vs({ js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N(0.1f), N((float)(0)) }), 3), N(2.75f), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[140], Vs({ js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.2f) }), 3), N((float)(3)), N(0.92f) }), 4) }), 2), js_arr(Vs({ N(2.5f), js_objlit(KT[114], Vs({ N((float)(3)) }), 1) }), 2) }), 6), UNDEF);
TOE_882 = js_objlit(KT[141], Vs({ N((float)(1)), js_arr(Vs({ N(0.3f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N(0.9f), N(0.15f) }), 3), N((float)(2)), js_arr(Vs({ N(0.02f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 7);
(void)b158(S(W[692]), S(W[693]), S(W[691]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[142], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.25f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.7f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), TOE_882, js_objlit(KT[114], Vs({ N(0.2f) }), 1) }), 3), js_arr(Vs({ N(2.3f), TOE_882, js_objlit(KT[114], Vs({ N((float)(4)) }), 1) }), 3), js_arr(Vs({ N(2.7f), js_objlit(KT[143], Vs({ N(0.9f), N((float)(4)), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N((-0.1f)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(3.2f), js_objlit(KT[114], Vs({ N((float)(4)) }), 1) }), 2) }), 6), UNDEF);
HORSE_883 = js_objlit(KT[144], Vs({ N(0.66f), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N((float)(0)), N((float)(0)) }), 3), N(1.6f) }), 4);
(void)b158(S(W[694]), S(W[695]), S(W[696]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FISTS_875 }), 2), js_arr(Vs({ N(0.4f), HORSE_883, FISTS_875 }), 3), js_arr(Vs({ N(0.6f), HORSE_883, js_objlit(KT[145], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.8f), HORSE_883, js_objlit(KT[146], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.35f), N(0.1f) }), 4) }), 3), js_arr(Vs({ N(0.95f), HORSE_883, js_objlit(KT[147], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(1.2f), HORSE_883, js_objlit(KT[148], Vs({ js_arr(Vs({ N(0.1f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N((-0.35f)), N((-0.1f)) }), 4) }), 3), js_arr(Vs({ N(1.55f), js_objlit(KT[142], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.42f), N(0.05f) }), 3), N(0.6f) }), 6) }), 2), js_arr(Vs({ N(2.1f), js_objlit(KT[149], Vs({ N(0.97f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.52f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.5f), N(0.05f) }), 3), js_arr(Vs({ N(0.8f), N(0.36f), N(0.05f) }), 3), N(0.6f), N(0.05f) }), 7) }), 2), js_arr(Vs({ N(2.25f), js_objlit(KT[92], Vs({ N(0.7f), N(0.25f), N(0.18f), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.6f), N((-0.5f)), N((-0.4f)) }), 3) }), 5) }), 2), js_arr(Vs({ N(2.37f), js_objlit(KT[150], Vs({ N((float)(1)), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.5f) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.56f), js_objlit(KT[151], Vs({ N(0.85f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.12f), N(0.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.08f), N(0.86f), N(0.8f) }), 3), js_arr(Vs({ N(0.5f), N(0.2f), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N((-0.4f)) }), 3), N((-0.2f)), N(0.8f) }), 9) }), 2), js_arr(Vs({ N(2.9f), ({ V t_990 = js_objlit(nullptr, nullptr, 0); js_put(t_990, W[121], N(0.85f)); js_put(t_990, W[79], N(0.15f)); js_put(t_990, W[643], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_put(t_990, W[92], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.25f) }), 3)); js_assign(t_990, GUARD_873); t_990; }) }), 2), js_arr(Vs({ N(3.1f), HORSE_883, GUARD_873, js_objlit(KT[114], Vs({ N(0.1f) }), 1) }), 4), js_arr(Vs({ N(3.7f), js_objlit(KT[72], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.2f)), N(0.55f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.2f)), N(0.55f) }), 3) }), 2) }), 2), js_arr(Vs({ N(4.1f), js_objlit(KT[152], Vs({ js_arr(Vs({ N((-0.2f)), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.18f)), N((-0.25f)), N(0.5f) }), 3), N(0.4f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(4.6f) }), 1) }), 16), UNDEF);
FRONT_884 = js_objlit(KT[153], Vs({ N(0.8f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.36f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((-0.3f)) }), 3), N(0.17f) }), 4);
(void)b158(S(W[697]), S(W[698]), S(W[696]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.4f), js_objlit(KT[154], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N(0.85f) }), 1), js_arr(Vs({ N(1.1f), FRONT_884, js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.12f), N((float)(0)), N(0.6f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 2) }), 3), js_arr(Vs({ N(1.35f), FRONT_884, js_objlit(KT[155], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)), N(0.6f) }), 4) }), 3), js_arr(Vs({ N(1.6f), FRONT_884, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), N((-0.4f)) }), 3) }), 3), js_arr(Vs({ N(1.75f), FRONT_884, js_objlit(KT[155], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f), N(0.6f) }), 4) }), 3), js_arr(Vs({ N((float)(2)), FRONT_884, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.05f), N((float)(0)), N(0.98f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.4f) }), 3) }), 3), js_arr(Vs({ N(2.25f), ({ V t_991 = js_objlit(nullptr, nullptr, 0); js_put(t_991, W[121], N(0.97f)); js_put(t_991, W[643], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_991, W[92], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_991, GUARD_873); js_put(t_991, W[79], N((float)(0))); t_991; }) }), 2), js_arr(Vs({ N(2.42f), js_objlit(KT[157], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.95f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3), N(0.8f) }), 8) }), 2), js_arr(Vs({ N(2.72f), js_objlit(KT[158], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.97f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((float)(0)) }), 3), N((-0.75f)), js_arr(Vs({ N((float)(0)), N(0.5f), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(2.95f), ({ V t_992 = js_objlit(nullptr, nullptr, 0); js_put(t_992, W[121], N(0.97f)); js_put(t_992, W[643], js_arr(Vs({ N(0.05f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_992, W[92], js_arr(Vs({ N(0.3f), N(0.5f), N(0.25f) }), 3)); js_assign(t_992, GUARD_873); t_992; }) }), 2), js_arr(Vs({ N(3.2f), HORSE_883, js_objlit(KT[159], Vs({ js_arr(Vs({ N(0.2f), N(0.85f), N(0.3f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3) }), 2) }), 3), js_arr(Vs({ N(3.4f), HORSE_883, js_objlit(KT[160], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3), N(0.8f) }), 5) }), 3), js_arr(Vs({ N(3.8f), HORSE_883, js_objlit(KT[161], Vs({ N(0.55f), N(0.45f), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.72f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(4.2f) }), 1), js_arr(Vs({ N(4.6f), js_objlit(KT[154], Vs({ N(0.5f), js_arr(Vs({ N(0.3f), N((float)(0)), N((float)(0)) }), 3), N((float)(1)) }), 3) }), 2), js_arr(Vs({ N((float)(5)) }), 1) }), 18), UNDEF);
(void)b158(S(W[699]), S(W[700]), S(W[696]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_873, js_objlit(KT[162], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.14f), GUARD_873, js_objlit(KT[163], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N(0.35f) }), 6) }), 3), js_arr(Vs({ N(0.32f), GUARD_873, js_objlit(KT[162], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.46f), GUARD_873, js_objlit(KT[164], Vs({ N(0.87f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.05f), N(0.02f), N(0.97f) }), 3), N((-0.5f)), N(0.4f) }), 7) }), 3), js_arr(Vs({ N(0.66f), GUARD_873, js_objlit(KT[165], Vs({ N(0.74f), N(0.1f), N((-0.12f)), N((-0.25f)), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(0.86f), GUARD_873, js_objlit(KT[165], Vs({ N(0.74f), N(0.1f), N(0.12f), N(0.25f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 6) }), 3), js_arr(Vs({ N(1.02f), GUARD_873, js_objlit(KT[164], Vs({ N(0.95f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.1f), N(0.8f), N(0.45f) }), 3), N((-0.5f)), N(0.5f) }), 7) }), 3), js_arr(Vs({ N(1.3f), GUARD_873, js_objlit(KT[162], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N(0.18f), N((float)(0)), N(0.2f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3) }), 8), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[701]), S(W[702]), S(W[649]), js_mcall(b160(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[166], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[167], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[168], Vs({ N((-0.06f)), js_arr(Vs({ N((-0.45f)), N((-0.7f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N((-0.12f)), N(0.94f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[167], Vs({ N(0.04f), js_arr(Vs({ N(0.2f), N(0.2f), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.2f) }), 3), N(0.88f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 4), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[166], Vs({ N(0.1f), js_arr(Vs({ N(0.55f), N(0.82f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.55f)), N(0.2f) }), 3), N(0.1f), N(0.95f), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), N(0.3f) }), 8) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[703]), S(W[704]), S(W[649]), js_mcall(b160(N(0.42f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[169], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.14f), js_objlit(KT[170], Vs({ N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.14f), N(0.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.17f), N(0.5f), N(0.36f) }), 3), js_arr(Vs({ N(0.3f), N((-0.15f)), N(0.52f) }), 3), js_arr(Vs({ N(0.36f), N((-0.7f)), N((-0.38f)) }), 3), N(0.05f), js_arr(Vs({ N((-0.06f)), N(0.08f), N((float)(0)) }), 3), N(0.35f) }), 9) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[169], Vs({ N(0.95f), js_arr(Vs({ N(0.16f), N(0.28f), N(0.3f) }), 3), js_arr(Vs({ N(0.28f), N((-0.4f)), N(0.42f) }), 3), js_arr(Vs({ N(0.32f), N((-0.78f)), N((-0.26f)) }), 3) }), 4) }), 2) }), 3), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.84f), js_objlit(KT[169], Vs({ N(0.93f), js_arr(Vs({ N(0.15f), N(0.1f), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N(0.12f) }), 3), js_arr(Vs({ N(0.26f), N((-0.78f)), N((-0.12f)) }), 3) }), 4) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[705]), S(W[706]), S(W[649]), js_mcall(b160(N(0.4f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[171], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2), js_arr(Vs({ N(0.2f), js_objlit(KT[172], Vs({ N(0.74f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), N(0.5f) }), 6) }), 2) }), 2), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), js_objlit(KT[171], Vs({ N(0.8f), N(0.7f), N((-0.06f)), N(0.06f), js_arr(Vs({ N(0.35f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.4f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.05f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.05f)) }), 3), N(0.5f) }), 9) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
RB_885 = js_objlit(KT[72], Vs({ js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), js_arr(Vs({ N(0.55f), N((-0.55f)), N(0.3f) }), 3) }), 2);
(void)b158(S(W[707]), S(W[452]), S(W[649]), js_mcall(b160(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), RB_885, js_objlit(KT[173], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3), js_arr(Vs({ N(0.12f), RB_885, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.5f), RB_885, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.9f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N((-0.05f)), N(0.5f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(0.6f), RB_885, js_objlit(KT[174], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3), js_arr(Vs({ N(0.95f), RB_885, js_objlit(KT[174], Vs({ js_arr(Vs({ N(0.62f), N(0.62f), N((float)(0)) }), 3), js_arr(Vs({ N(0.62f), N((-0.62f)), N((float)(0)) }), 3), N(0.16f), js_arr(Vs({ N((float)(0)), N((-0.3f)), N((float)(0)) }), 3) }), 4) }), 3) }), 5), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), RB_885, js_objlit(KT[173], Vs({ N(0.3f), js_arr(Vs({ N((float)(0)), N((float)(0)), N(0.5f) }), 3) }), 2) }), 3) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
G1_886 = js_objlit(KT[175], Vs({ N(0.22f), N(0.12f), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N((-0.05f)), N((float)(0)), N((float)(0)) }), 3), N(0.93f) }), 6);
(void)b158(S(W[708]), S(W[709]), S(W[649]), b160(N(3.6f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), G1_886, js_objlit(KT[176], Vs({ N(0.5f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(0.5f), G1_886, js_objlit(KT[177], Vs({ N(0.25f), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.55f), G1_886, js_objlit(KT[177], Vs({ N(0.24f), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.05f), G1_886, js_objlit(KT[176], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.1f), G1_886, js_objlit(KT[176], Vs({ N((float)(0)), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(1.6f), G1_886, js_objlit(KT[177], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(1.65f), G1_886, js_objlit(KT[177], Vs({ N((-0.25f)), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.25f)) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.28f) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.15f), N((-0.9f)), N(0.35f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.15f), G1_886, js_objlit(KT[176], Vs({ N((-0.5f)), js_arr(Vs({ N(0.1f), N(0.02f), N(0.28f) }), 3), js_arr(Vs({ N(0.1f), N((float)(0)), N((-0.2f)) }), 3) }), 3) }), 3), js_arr(Vs({ N(2.35f), js_objlit(KT[178], Vs({ N((-0.5f)), N(0.22f), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N(0.2f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(3.1f), js_objlit(KT[179], Vs({ N((-0.5f)), N((-1.2f)), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N((-0.5f)), N(0.3f) }), 3) }), 4) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[180], Vs({ N((-0.5f)), N((-1.22f)), js_arr(Vs({ N((-0.05f)), N((float)(1)), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.05f), N((float)(0)) }), 3) }), 5) }), 2) }), 11), js_objlit(KT[114], Vs({ N((float)((-1))) }), 1)), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[710]), S(W[711]), S(W[649]), js_mcall(b160(N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[107], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[169], Vs({ N(0.98f), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[107], Vs({ N(0.9f), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3), js_arr(Vs({ N(0.8f), N(0.1f), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[181], Vs({ N(0.99f), js_arr(Vs({ N(0.12f), N(0.98f), N(0.72f) }), 3), N((-0.16f)), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N(0.1f) }), 3), N(0.6f) }), 6) }), 2) }), 4), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(2)), js_objlit(KT[107], Vs({ N(0.9f), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3), js_arr(Vs({ N(0.72f), N((-0.3f)), N(0.2f) }), 3) }), 3) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[712]), S(W[713]), S(W[649]), js_mcall(b160(N(0.5f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[182], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[183], Vs({ N((float)(0)), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N((-0.3f)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2) }), 2), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((float)(1)), js_objlit(KT[182], Vs({ N(0.13f), N((-0.12f)), N(0.93f), js_arr(Vs({ N(0.6f), N((-0.5f)), N(0.2f) }), 3), js_arr(Vs({ N((-0.35f)), N((-0.72f)), N(0.4f) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[714]), S(W[715]), S(W[649]), js_mcall(js_mcall(b160(N(0.27f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[184], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[184], Vs({ N(0.2f), N(0.2f), N((float)(1)), js_arr(Vs({ N(0.08f), N(0.02f), N((-0.12f)) }), 3), js_arr(Vs({ N(0.08f), N(0.42f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.1f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.1f) }), 3) }), 7) }), 2) }), 2), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.54f), js_objlit(KT[184], Vs({ N(0.2f), N(0.2f), N(0.92f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.32f) }), 3), js_arr(Vs({ N(0.08f), N(0.34f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.55f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.35f)), N(0.6f) }), 3) }), 7) }), 2) }), 1) })), W[245], M_map, 1, Vs({ js_fn(w162, nullptr, 0) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
CRAB_887 = js_objlit(KT[185], Vs({ N((float)(1)), N(0.32f), N((-0.12f)), N((-0.1f)), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), js_arr(Vs({ N(0.4f), N((-0.9f)), N((-0.25f)) }), 3), N((float)(1)) }), 7);
HEADS_888 = js_objlit(KT[186], Vs({ N(0.5f), N(0.5f), N(0.97f), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), js_arr(Vs({ N(0.62f), N(0.55f), N(0.3f) }), 3), N((float)(1)) }), 6);
(void)b158(S(W[716]), S(W[717]), S(W[649]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[107], Vs({ N(0.85f), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.4f)), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.25f), js_objlit(KT[187], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N(0.3f) }), 6) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[107], Vs({ N(0.92f), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.2f), N(0.3f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.75f), js_objlit(KT[188], Vs({ N(0.86f), js_arr(Vs({ N(0.2f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N(0.25f) }), 3), js_arr(Vs({ N(0.8f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), N((-0.3f)) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[189], Vs({ N(0.6f), N(0.6f), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), js_arr(Vs({ N(0.3f), N((-0.8f)), N(0.3f) }), 3), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(1.25f), CRAB_887, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(0)) }), 3) }), 3), js_arr(Vs({ N(1.6f), CRAB_887, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(0.5f) }), 3) }), 3), js_arr(Vs({ N(1.95f), CRAB_887, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), N((float)(1)) }), 3) }), 3), js_arr(Vs({ N(2.3f), CRAB_887, js_objlit(KT[190], Vs({ js_arr(Vs({ N(0.15f), N(0.1f), N(0.9f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3), N(1.5f) }), 3) }), 3), js_arr(Vs({ N(2.6f), js_objlit(KT[191], Vs({ N(0.4f), N(0.1f), N(1.8f), N(0.4f), js_arr(Vs({ N(0.4f), N(0.3f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.4f), N(0.2f), N(0.2f) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), HEADS_888, js_objlit(KT[192], Vs({ N((float)(2)), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(3.5f), HEADS_888, js_objlit(KT[193], Vs({ N(3.2f), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), js_arr(Vs({ N(0.3f), N(0.3f), N(0.1f) }), 3), N((float)(2)) }), 4) }), 3), js_arr(Vs({ N(4.2f), HEADS_888, js_objlit(KT[192], Vs({ N((float)(5)), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(0.15f), N((float)(0)) }), 3) }), 3) }), 3), js_arr(Vs({ N(4.5f), HEADS_888, js_objlit(KT[194], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.1f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.2f), HEADS_888, js_objlit(KT[194], Vs({ N((float)(5)), N(0.44f), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.1f) }), 3), js_arr(Vs({ N(0.1f), N(0.5f), N(0.3f) }), 3), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(5.6f), js_objlit(KT[195], Vs({ N(0.5f), N(0.4f), N((float)(0)), N((float)(5)), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N((float)(6)), js_objlit(KT[196], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(6.8f), js_objlit(KT[196], Vs({ N((float)(5)), js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3), N((-0.14f)), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.26f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(7.2f), js_objlit(KT[114], Vs({ N((float)(5)) }), 1) }), 2) }), 19), UNDEF);
W2_889 = js_objlit(KT[128], Vs({ js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.24f), N((float)(0)), N((float)(0)) }), 3) }), 2);
(void)b158(S(W[718]), S(W[719]), S(W[696]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GUARD_873, js_objlit(KT[197], Vs({ N(0.9f), N(0.08f) }), 2) }), 3), js_arr(Vs({ N(0.3f), GUARD_873, js_objlit(KT[198], Vs({ N(0.8f), N(0.1f), N((-0.5f)), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.5f), js_objlit(KT[199], Vs({ N(0.98f), N(0.22f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.3f), N(0.5f), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N(0.1f), N(0.5f) }), 3), js_arr(Vs({ N(0.5f), N((-0.2f)), N((-0.3f)) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(0.68f), js_objlit(KT[200], Vs({ N(0.99f), N(0.5f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.75f), N(0.98f), N(0.15f) }), 3), N((-0.6f)), js_arr(Vs({ N(0.4f), N(0.2f), N(0.6f) }), 3), js_arr(Vs({ N(0.7f), N((-0.4f)), N((-0.3f)) }), 3), N(0.9f), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.9f), js_objlit(KT[201], Vs({ N(0.98f), N(0.95f), js_arr(Vs({ N(0.04f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.6f), N(0.5f), N(0.1f) }), 3), N((-0.2f)), js_arr(Vs({ N(0.5f), N((float)(0)), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N((-0.3f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.15f), GUARD_873, js_objlit(KT[162], Vs({ N(0.82f), N(1.08f), js_arr(Vs({ N(0.2f), N((float)(0)), N(0.15f) }), 3), js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.2f)) }), 3) }), 4) }), 3), js_arr(Vs({ N(1.7f), GUARD_873, js_objlit(KT[197], Vs({ N(0.9f), N(1.08f) }), 2) }), 3) }), 7), UNDEF);
(void)b158(S(W[290]), S(W[720]), S(W[696]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[202], Vs({ N((-0.5f)), N(0.2f) }), 2) }), 2), js_arr(Vs({ N(0.18f), js_objlit(KT[203], Vs({ N((-0.42f)), N(0.2f), N(0.2f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.35f) }), 3), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[204], Vs({ N((-0.28f)), N(0.2f), N(0.2f), N(0.86f), js_arr(Vs({ N(0.08f), N(0.3f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.3f)), N(0.6f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N((-0.5f)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[205], Vs({ N((-0.18f)), N(0.2f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.2f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N(0.5f), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(0.76f), js_objlit(KT[206], Vs({ N(0.12f), N(0.2f), N(0.8f), N((float)(1)), N((-0.35f)), js_arr(Vs({ N(0.1f), N(0.35f), N((-0.15f)) }), 3), js_arr(Vs({ N(0.06f), N(0.72f), N(0.92f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N((-0.4f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.1f)), N(0.6f) }), 3), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(1.08f), ({ V t_995 = js_objlit(nullptr, nullptr, 0); js_put(t_995, W[295], N(0.42f)); js_put(t_995, W[79], N(0.2f)); js_put(t_995, W[121], N(0.82f)); js_put(t_995, W[643], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.2f) }), 3)); js_put(t_995, W[92], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.15f)) }), 3)); js_assign(t_995, GUARD_873); t_995; }) }), 2), js_arr(Vs({ N(1.3f), ({ V t_996 = js_objlit(nullptr, nullptr, 0); js_put(t_996, W[295], N(0.45f)); js_put(t_996, W[79], N(0.2f)); js_put(t_996, W[121], N(0.7f)); js_put(t_996, W[643], js_arr(Vs({ N(0.2f), N((float)(0)), N(0.3f) }), 3)); js_put(t_996, W[92], js_arr(Vs({ N(0.2f), N((float)(0)), N((-0.3f)) }), 3)); js_assign(t_996, GUARD_873); t_996; }) }), 2), js_arr(Vs({ N(1.9f), js_objlit(KT[202], Vs({ N(0.45f), N(0.1f) }), 2) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[202], Vs({ N((-0.5f)), N((-0.1f)) }), 2) }), 2) }), 9), UNDEF);
(void)b158(S(W[721]), S(W[722]), S(W[696]), js_mcall(b160(N(1.2f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), HORSE_883, FISTS_875 }), 3), js_arr(Vs({ N(0.2f), HORSE_883, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.45f), HORSE_883, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.3f), N(0.55f), N(0.5f) }), 3), js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), N(0.3f) }), 3) }), 3), js_arr(Vs({ N(0.6f), HORSE_883, js_objlit(KT[155], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.7f), N((-0.05f)), N(0.55f) }), 3), N((-0.5f)), N(0.5f) }), 4) }), 3), js_arr(Vs({ N(0.8f), HORSE_883, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3), js_arr(Vs({ N(1.05f), HORSE_883, js_objlit(KT[156], Vs({ js_arr(Vs({ N(0.16f), N((-0.42f)), N(0.1f) }), 3), js_arr(Vs({ N(0.98f), N(0.05f), N(0.1f) }), 3), N((-0.2f)) }), 3) }), 3) }), 6), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(2.4f), HORSE_883, FISTS_875 }), 3) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[723]), S(W[724]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.3f), DOWN_877, js_objlit(KT[207], Vs({ N(0.3f) }), 1) }), 3), js_arr(Vs({ N(0.45f), UP_874, js_objlit(KT[208], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N(0.03f), N((float)(0)) }), 5) }), 3), js_arr(Vs({ N(0.68f), js_objlit(KT[209], Vs({ N(0.55f), N(0.36f), N(0.15f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(0.96f), js_objlit(KT[209], Vs({ N(0.55f), N(0.78f), N(0.32f), N((float)(1)), N((float)(1)), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3), js_arr(Vs({ N(0.2f), N(0.12f), N(0.1f) }), 3) }), 9) }), 2), js_arr(Vs({ N(1.2f), js_objlit(KT[210], Vs({ N(0.9f), N(0.98f), N(0.45f), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3), js_arr(Vs({ N(0.8f), N(0.2f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.34f), LAND_878, js_objlit(KT[211], Vs({ N((float)(1)), N(0.45f) }), 2) }), 3), js_arr(Vs({ N(1.7f), ({ V t_997 = js_objlit(nullptr, nullptr, 0); js_put(t_997, W[645], N((float)(1))); js_put(t_997, W[295], N(0.45f)); js_assign(t_997, UP_874); js_put(t_997, W[102], N(0.5f)); t_997; }) }), 2), js_arr(Vs({ N(2.3f), js_objlit(KT[211], Vs({ N((float)(1)), N(0.45f) }), 2) }), 2), js_arr(Vs({ N(2.9f), js_objlit(KT[211], Vs({ N((float)(1)), N((float)(0)) }), 2) }), 2) }), 10), UNDEF);
(void)b158(S(W[725]), S(W[726]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[107], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.08f), js_objlit(KT[109], Vs({ N(0.99f), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N(0.3f) }), 3), N((float)(1)) }), 4) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[112], Vs({ N(0.97f), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.5f), N((-0.72f)), N(0.1f) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), js_arr(Vs({ N(0.12f), N(0.04f), N((float)(0)) }), 3), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[107], Vs({ N(0.95f), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((float)(0)) }), 3) }), 3) }), 2), js_arr(Vs({ N(0.48f), js_objlit(KT[107], Vs({ N(0.88f), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3), js_arr(Vs({ N(0.45f), N((-0.65f)), N(0.2f) }), 3) }), 3) }), 2) }), 5), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[727]), S(W[728]), S(W[676]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.28f), DOWN_877 }), 2), js_arr(Vs({ N(0.42f), UP_874, js_objlit(KT[132], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 3), js_arr(Vs({ N(0.72f), UP_874, js_objlit(KT[212], Vs({ N(0.7f), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.85f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 7) }), 3), js_arr(Vs({ N(1.02f), js_objlit(KT[213], Vs({ N(0.3f), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.1f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N(0.3f), N((float)(0)) }), 3) }), 5) }), 2), js_arr(Vs({ N(1.2f), ({ V t_998 = js_objlit(nullptr, nullptr, 0); js_put(t_998, W[121], N(0.04f)); js_put(t_998, W[643], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_998, W[92], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_998, UP_874); js_put(t_998, W[102], N(0.5f)); t_998; }) }), 2), js_arr(Vs({ N((float)(2)), ({ V t_999 = js_objlit(nullptr, nullptr, 0); js_put(t_999, W[121], N(0.04f)); js_put(t_999, W[643], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_put(t_999, W[92], js_arr(Vs({ N(0.98f), N((float)(0)), N((float)(0)) }), 3)); js_assign(t_999, UP_874); js_put(t_999, W[102], N(0.5f)); t_999; }) }), 2), js_arr(Vs({ N(2.6f), js_objlit(KT[214], Vs({ N(0.6f), N(0.5f), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.6f)), N(0.4f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)) }), 1) }), 9), UNDEF);
(void)b158(S(W[729]), S(W[730]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.7f), js_objlit(KT[88], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3), js_arr(Vs({ N((-0.27f)), N((-0.2f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[90], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)) }), 7) }), 2), js_arr(Vs({ N(2.8f), js_objlit(KT[215], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N(0.05f) }), 8) }), 2), js_arr(Vs({ N((float)(4)), js_objlit(KT[215], Vs({ N(0.98f), js_arr(Vs({ N(0.02f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.02f), N(0.42f), N(0.04f) }), 3), N((float)(3)), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), js_arr(Vs({ N((-0.18f)), N((float)(1)), N(0.05f) }), 3), N((float)(1)), N((-0.05f)) }), 8) }), 2) }), 5), js_objlit(KT[86], Vs({ js_arr(Vs({ N(1.6f), N((float)(4)) }), 2) }), 1));
(void)b158(S(W[731]), S(W[732]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)) }), 1), js_arr(Vs({ N(0.6f), js_objlit(KT[216], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), N(0.1f), js_arr(Vs({ N(0.1f), N((-0.5f)), N(0.5f) }), 3), js_arr(Vs({ N(0.2f), N((-0.8f)), N((float)(0)) }), 3) }), 7) }), 2), js_arr(Vs({ N(1.6f), js_objlit(KT[217], Vs({ N(0.56f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.1f), N(0.1f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), N(0.3f), js_arr(Vs({ N((-0.1f)), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[218], Vs({ N(0.57f), js_arr(Vs({ N(0.16f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.14f), N(0.02f), N((-0.42f)) }), 3), N(0.1f), js_arr(Vs({ N(0.12f), N(0.14f), N(0.85f) }), 3), js_arr(Vs({ N((-0.1f)), N((-0.6f)), N(0.4f) }), 3), js_arr(Vs({ N((-0.1f)), N(0.1f), N((float)(0)) }), 3) }), 7) }), 2) }), 4), js_objlit(KT[86], Vs({ js_arr(Vs({ N(1.6f), N((float)(3)) }), 2) }), 1));
(void)b158(S(W[733]), S(W[734]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), ({ V t_1000 = js_objlit(nullptr, nullptr, 0); js_put(t_1000, W[121], N(0.84f)); js_assign(t_1000, W2_889); js_put(t_1000, W[641], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1000, W[642], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); t_1000; }) }), 2), js_arr(Vs({ N(0.1f), js_objlit(KT[219], Vs({ N((float)(1)), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), js_arr(Vs({ N(0.4f), N(0.9f), N((float)(0)) }), 3), N((float)(1)), N(0.8f) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[220], Vs({ N(0.96f), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.5f), N(0.85f), N((float)(0)) }), 3), N(0.8f) }), 4) }), 2), js_arr(Vs({ N(0.5f), ({ V t_1001 = js_objlit(nullptr, nullptr, 0); js_put(t_1001, W[121], N(0.84f)); js_assign(t_1001, W2_889); js_put(t_1001, W[641], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1001, W[642], js_arr(Vs({ N(0.35f), N(0.1f), N(0.4f) }), 3)); js_put(t_1001, W[102], N(0.5f)); t_1001; }) }), 2) }), 4), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[735]), S(W[381]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[221], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.12f), js_objlit(KT[222], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.24f), js_objlit(KT[221], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2), js_arr(Vs({ N(0.36f), js_objlit(KT[222], Vs({ N(0.2f), N(0.93f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N(0.8f), N((float)(1)) }), 6) }), 2), js_arr(Vs({ N(0.7f), js_objlit(KT[223], Vs({ N((-0.22f)), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(1)), js_objlit(KT[221], Vs({ N(0.1f), js_arr(Vs({ N((-0.05f)), N((-0.62f)), N(0.35f) }), 3), js_arr(Vs({ N((-0.05f)), N((-0.55f)), N(0.4f) }), 3), N((float)(1)), N((float)(1)) }), 5) }), 2) }), 6), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[736]), S(W[737]), S(W[657]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[203], Vs({ N((-0.3f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.35f), js_objlit(KT[224], Vs({ N((-0.1f)), N(0.2f), N(0.1f), js_arr(Vs({ N(0.08f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.08f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N((-0.4f)) }), 3), js_arr(Vs({ N(0.2f), N((-0.6f)), N(0.4f) }), 3) }), 7) }), 2), js_arr(Vs({ N(0.5f), js_objlit(KT[225], Vs({ N((float)(0)), N(0.2f), N((-0.06f)), js_arr(Vs({ N(0.1f), N(0.3f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), js_arr(Vs({ N(0.5f), N(0.6f), N(0.4f) }), 3), N((float)(1)) }), 8) }), 2), js_arr(Vs({ N(0.72f), js_objlit(KT[226], Vs({ N(0.05f), N(0.2f), N((-0.17f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.5f), N(0.8f) }), 3), js_arr(Vs({ N(0.1f), N(0.4f), N(0.6f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)), N((float)(1)) }), 10) }), 2), js_arr(Vs({ N(0.95f), js_objlit(KT[227], Vs({ N(0.05f), N(0.2f), N((-0.24f)), N(0.9f), js_arr(Vs({ N(0.1f), N(0.4f), N(0.7f) }), 3), js_arr(Vs({ N(0.1f), N(0.3f), N(0.5f) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.6f), N(0.6f), N((-0.3f)) }), 3), N((float)(1)) }), 9) }), 2) }), 5), js_objlit(KT[103], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[461]), S(W[738]), S(W[649]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), W2_889, js_objlit(KT[228], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3), js_arr(Vs({ N(0.18f), W2_889, js_objlit(KT[229], Vs({ N(0.84f), N(0.6f), js_arr(Vs({ N(0.6f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), js_arr(Vs({ N(0.2f), N((-0.5f)), N(0.3f) }), 3), N((float)(1)) }), 6) }), 3), js_arr(Vs({ N(0.42f), W2_889, js_objlit(KT[228], Vs({ N(0.9f), N(0.1f), js_arr(Vs({ N((-0.35f)), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3), js_arr(Vs({ N(0.2f), N((-0.45f)), N(0.4f) }), 3) }), 5) }), 3) }), 3), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
GTR_890 = ({ V t_1002 = js_objlit(nullptr, nullptr, 0); js_put(t_1002, W[641], js_arr(Vs({ N(0.62f), N((-0.02f)), N(0.45f) }), 3)); js_assign(t_1002, W2_889); js_put(t_1002, W[92], js_arr(Vs({ N(0.3f), N((float)(0)), N(0.1f) }), 3)); t_1002; });
(void)b158(S(W[739]), S(W[740]), S(W[649]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), GTR_890, js_objlit(KT[230], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.12f), GTR_890, js_objlit(KT[230], Vs({ N(0.84f), N((-0.05f)), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3), js_arr(Vs({ N(0.24f), GTR_890, js_objlit(KT[231], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.36f), GTR_890, js_objlit(KT[231], Vs({ N(0.8f), N(0.15f), js_arr(Vs({ N((-0.02f)), N((-0.66f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N(0.6f), GTR_890, js_objlit(KT[232], Vs({ N(0.78f), N((-0.4f)), js_arr(Vs({ N(0.5f), N(0.75f), N(0.2f) }), 3), N(0.1f), N((float)(1)), N((float)(1)), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3) }), 7) }), 3), js_arr(Vs({ N(0.84f), GTR_890, js_objlit(KT[231], Vs({ N(0.8f), N(0.2f), js_arr(Vs({ N((-0.02f)), N((-0.7f)), N(0.45f) }), 3), N(0.2f) }), 4) }), 3), js_arr(Vs({ N((float)(1)), GTR_890, js_objlit(KT[230], Vs({ N(0.86f), N((-0.1f)), js_arr(Vs({ N((-0.05f)), N((-0.42f)), N(0.5f) }), 3), N(0.2f), N(0.5f) }), 5) }), 3) }), 7), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[741]), S(W[742]), S(W[649]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[233], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2), js_arr(Vs({ N(0.22f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.44f), js_objlit(KT[235], Vs({ js_arr(Vs({ N(0.95f), N((-0.15f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(0.66f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(0.88f), js_objlit(KT[233], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.9f), N((-0.25f)), N((float)(0)) }), 3), N(0.05f) }), 3) }), 2), js_arr(Vs({ N(1.1f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), N((-0.06f)), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.32f), js_objlit(KT[235], Vs({ js_arr(Vs({ N(0.95f), N((-0.12f)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.1f)), N((float)(0)) }), 3), N(0.92f) }), 3) }), 2), js_arr(Vs({ N(1.54f), js_objlit(KT[234], Vs({ js_arr(Vs({ N(0.88f), N(0.35f), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((-0.05f)), N((float)(0)) }), 3), N(0.06f), N(0.95f) }), 4) }), 2), js_arr(Vs({ N(1.76f), js_objlit(KT[233], Vs({ js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.95f), N((float)(0)), N((float)(0)) }), 3), N((-0.05f)) }), 3) }), 2) }), 9), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
(void)b158(S(W[743]), S(W[744]), S(W[649]), js_mcall(b160(N(0.9f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[236], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.3f), js_objlit(KT[236], Vs({ N((-0.08f)), N(0.1f), N((-0.2f)), N(0.9f), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N(0.03f), N((float)(0)) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.6f), js_objlit(KT[236], Vs({ N(0.06f), N((-0.06f)), N(0.1f), N(0.93f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N((float)(0)) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 3), UNDEF), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(1.8f), js_objlit(KT[236], Vs({ N(0.1f), N((-0.1f)), N(0.25f), N(0.92f), js_arr(Vs({ N(0.35f), N((-0.25f)), N(0.5f) }), 3), js_arr(Vs({ N(0.35f), N((-0.35f)), N(0.4f) }), 3), js_arr(Vs({ N(0.12f), N((float)(0)), N(0.22f) }), 3), js_arr(Vs({ N(0.14f), N((float)(0)), N((float)(0)) }), 3) }), 8) }), 2) }), 1) })), js_objlit(KT[77], Vs({ N((float)(1)) }), 1));
FLAT_891 = js_objlit(KT[237], Vs({ N(0.23f), N(0.97f), N((float)(1)) }), 3);
(void)b158(S(W[745]), S(W[746]), S(W[649]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), FLAT_891, js_objlit(KT[238], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((-0.4f)) }), 6) }), 3), js_arr(Vs({ N(0.25f), FLAT_891, js_objlit(KT[239], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N((-0.2f)), N((float)(0)), N((float)(0)) }), 3), N((-0.3f)) }), 7) }), 3), js_arr(Vs({ N(0.5f), FLAT_891, js_objlit(KT[240], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N((-0.2f)) }), 8) }), 3), js_arr(Vs({ N(0.75f), FLAT_891, js_objlit(KT[241], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.35f)) }), 3), N((-0.1f)) }), 7) }), 3), js_arr(Vs({ N((float)(1)), FLAT_891, js_objlit(KT[238], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N((float)(0)) }), 6) }), 3), js_arr(Vs({ N(1.25f), FLAT_891, js_objlit(KT[242], Vs({ N(0.24f), N(0.1f), N(0.85f), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), js_arr(Vs({ N(0.3f), N((-0.35f)), N(0.45f) }), 3), N(0.1f) }), 6) }), 3), js_arr(Vs({ N(1.5f), FLAT_891, js_objlit(KT[240], Vs({ N(0.3f), N(0.45f), N(0.9f), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.3f), N((-0.3f)), N(0.4f) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), js_arr(Vs({ N(0.1f), N(0.1f), N((-0.3f)) }), 3), N(0.2f) }), 8) }), 3), js_arr(Vs({ N(1.75f), FLAT_891, js_objlit(KT[243], Vs({ N(0.29f), N((-0.1f)), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), js_arr(Vs({ N(0.25f), N((-0.2f)), N(0.6f) }), 3), N(0.3f) }), 5) }), 3), js_arr(Vs({ N((float)(2)), FLAT_891, js_objlit(KT[238], Vs({ N(0.26f), N((-0.45f)), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N(0.25f), N((-0.1f)), N(0.75f) }), 3), js_arr(Vs({ N((-0.4f)), N((float)(0)), N((float)(0)) }), 3), N(0.4f) }), 6) }), 3), js_arr(Vs({ N(2.5f), js_objlit(KT[244], Vs({ N(0.4f), N(0.6f), N(0.15f), N(0.4f), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3), js_arr(Vs({ N(0.3f), N((-0.6f)), N(0.5f) }), 3) }), 6) }), 2), js_arr(Vs({ N((float)(3)), js_objlit(KT[121], Vs({ N(0.3f) }), 1) }), 2), js_arr(Vs({ N(3.6f), js_objlit(KT[121], Vs({ N((-0.4f)) }), 1) }), 2) }), 12), UNDEF);
BACK_892 = js_objlit(KT[245], Vs({ N((-0.23f)), N(0.45f), N((float)(0)), N((float)(1)), js_arr(Vs({ N(0.5f), N((float)(0)), N((float)(0)) }), 3) }), 5);
(void)b158(S(W[747]), S(W[748]), S(W[649]), js_arr(Vs({ js_arr(Vs({ N((float)(0)), js_objlit(KT[131], Vs({ N(0.7f), N(0.4f), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.5f)), N(0.4f) }), 3) }), 4) }), 2), js_arr(Vs({ N(0.4f), js_objlit(KT[246], Vs({ N(0.3f), N(0.4f), N(0.1f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3) }), 8) }), 2), js_arr(Vs({ N(0.7f), BACK_892, js_objlit(KT[247], Vs({ N(0.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N(2.6f), BACK_892, js_objlit(KT[247], Vs({ N(3.25f), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.6f), N(0.1f), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3), js_arr(Vs({ N(0.4f), N((-0.3f)), N(0.5f) }), 3) }), 5) }), 3), js_arr(Vs({ N((float)(3)), js_objlit(KT[248], Vs({ N(0.3f), N(0.4f), N(3.15f), N((-0.08f)), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.5f), N((-0.6f)), N((-0.2f)) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), js_arr(Vs({ N(0.4f), N((float)(0)), N(0.3f) }), 3), N((float)(1)) }), 9) }), 2), js_arr(Vs({ N(3.4f), js_objlit(KT[92], Vs({ N(0.7f), N(0.3f), N((float)(3)), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3), js_arr(Vs({ N(0.4f), N((-0.4f)), N(0.4f) }), 3) }), 5) }), 2), js_arr(Vs({ N(3.7f), ({ V t_1003 = js_objlit(nullptr, nullptr, 0); js_put(t_1003, W[79], N((float)(3))); js_put(t_1003, W[641], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1003, W[642], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1003, W[640], N((-0.14f))); js_assign(t_1003, W2_889); t_1003; }) }), 2), js_arr(Vs({ N(4.4f), ({ V t_1004 = js_objlit(nullptr, nullptr, 0); js_put(t_1004, W[79], N((float)(3))); js_put(t_1004, W[641], js_arr(Vs({ N((-0.3f)), N((-0.2f)), N(0.5f) }), 3)); js_put(t_1004, W[642], js_arr(Vs({ N((-0.32f)), N((-0.24f)), N(0.55f) }), 3)); js_put(t_1004, W[640], N((-0.14f))); js_assign(t_1004, W2_889); t_1004; }) }), 2), js_arr(Vs({ N(4.8f), js_objlit(KT[114], Vs({ N((float)(3)) }), 1) }), 2) }), 9), UNDEF);
made_893 = js_objlit(nullptr, nullptr, 0);


set(js_global("window"), W[754], js_objlit(KT[249], Vs({ STAND_867, M_869, js_fn(w170, nullptr, 0), dance_894, flip_870 }), 5), &C[591]);

}
/* mix, avatar-body.js:6 */
static float b176(float a_1070, float b_1071, float k_1072) {
return (a_1070 + ((b_1071 - a_1070) * k_1072));
}
static V w176(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b176((n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* sizes, avatar-body.js:12 */
static V b185(V av_1089) {
V b_1090 = get(av_1089, W[307], &C[592]); (void)b_1090;
V tall_1091 = get(b_1090, W[25], &C[593]); (void)tall_1091;
bool woman_1092 = eq(get(b_1090, W[305], &C[594]), N((float)(1))); (void)woman_1092;
float broad_1093 = b176(0.72f, 1.34f, num(get(b_1090, W[26], &C[595]))); (void)broad_1093;
float leg_1094 = ((float)(3) * b176(0.5f, 1.42f, num(tall_1091))); (void)leg_1094;
float torso_1095 = ((float)(2) * b176(0.74f, 1.24f, num(tall_1091))); (void)torso_1095;
float head_1096 = b176(1.08f, 1.5f, num(get(get(av_1089, W[195], &C[596]), W[24], &C[597]))); (void)head_1096;
return js_objlit(KT[250], Vs({ B(woman_1092), N(broad_1093), N(leg_1094), N(torso_1095), N(head_1096), N(mx((2.62f * b176(0.72f, 1.26f, num(tall_1091))), ((head_1096 * (float)(2)) + 0.75f))), N(0.16f), N((((woman_1092) ? 0.68f : 0.84f) * broad_1093)), N((((woman_1092) ? 0.4f : 0.34f) * broad_1093)), N(0.24f), ((woman_1092) ? js_arr(Vs({ N(0.74f), N(0.56f), N(0.66f), N(0.7f) }), 4) : js_arr(Vs({ N(0.62f), N(0.62f), N(0.78f), N(0.86f) }), 4)), N(broad_1093), N(b176(0.86f, 1.16f, num(get(b_1090, W[26], &C[598])))) }), 13);
return UNDEF;
}
static V w185(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b185((n > 0 ? A[0] : UNDEF))); }
/* sub, avatar-body.js:7 */
static V b179(V a_1077, V b_1078) {
return js_arr(Vs({ N((num(idx(a_1077, 0)) - num(idx(b_1078, 0)))), N((num(idx(a_1077, 1)) - num(idx(b_1078, 1)))), N((num(idx(a_1077, 2)) - num(idx(b_1078, 2)))) }), 3);
}
static V w179(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b179((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* len, avatar-body.js:7 */
static float b181(V a_1081) {
return hyp(num(idx(a_1081, 0)), num(idx(a_1081, 1)), num(idx(a_1081, 2)));
}
static V w181(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b181((n > 0 ? A[0] : UNDEF))); }
/* unit, avatar-body.js:8 */
static V b182(V a_1082, V or_1083) {
if (or_1083.t == T_UNDEF) or_1083 = js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3); float l_1084 = b181(a_1082); (void)l_1084;
return (((l_1084 < 0.00001f)) ? or_1083 : js_arr(Vs({ N((num(idx(a_1082, 0)) / l_1084)), N((num(idx(a_1082, 1)) / l_1084)), N((num(idx(a_1082, 2)) / l_1084)) }), 3));
return UNDEF;
}
static V w182(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b182((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* add, avatar-body.js:7 */
static V b178(V a_1074, V b_1075, float k_1076) {
return js_arr(Vs({ js_add(idx(a_1074, 0), (num(idx(b_1075, 0)) * k_1076)), js_add(idx(a_1074, 1), (num(idx(b_1075, 1)) * k_1076)), js_add(idx(a_1074, 2), (num(idx(b_1075, 2)) * k_1076)) }), 3);
}
static V w178(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b178((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* dot, avatar-body.js:7 */
static float b180(V a_1079, V b_1080) {
return (((num(idx(a_1079, 0)) * num(idx(b_1080, 0))) + (num(idx(a_1079, 1)) * num(idx(b_1080, 1)))) + (num(idx(a_1079, 2)) * num(idx(b_1080, 2))));
}
static V w180(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b180((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cross, avatar-body.js:8 */
static V b183(V a_1085, V b_1086) {
return js_arr(Vs({ N(((num(idx(a_1085, 1)) * num(idx(b_1086, 2))) - (num(idx(a_1085, 2)) * num(idx(b_1086, 1))))), N(((num(idx(a_1085, 2)) * num(idx(b_1086, 0))) - (num(idx(a_1085, 0)) * num(idx(b_1086, 2))))), N(((num(idx(a_1085, 0)) * num(idx(b_1086, 1))) - (num(idx(a_1085, 1)) * num(idx(b_1086, 0))))) }), 3);
}
static V w183(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b183((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* bend, avatar-body.js:21 */
static V b187(V a_1098, V t_1099, float l_1100, V pole_1101) {
V v_1102 = b179(t_1099, a_1098); (void)v_1102;
float d_1103 = b181(v_1102); (void)d_1103;
if (((d_1103 > (1.995f * l_1100)))) { v_1102 = b182(v_1102, UNDEF);
t_1099 = b178(a_1098, v_1102, (1.995f * l_1100));
d_1103 = (1.995f * l_1100); }
v_1102 = b182(v_1102, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3));
V p_1104 = b178(pole_1101, v_1102, (-b180(pole_1101, v_1102))); (void)p_1104;
p_1104 = b182(p_1104, b182(b183(v_1102, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3)), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)));
return js_arr(Vs({ b178(b178(a_1098, v_1102, (d_1103 / (float)(2))), p_1104, sqrtf(mx((float)(0), ((l_1100 * l_1100) - ((d_1103 * d_1103) / (float)(4)))))), t_1099 }), 2);
return UNDEF;
}
static V w187(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b187((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* cl, avatar-body.js:6 */
static float b175(float v_1067, float a_1068, float b_1069) {
return (((v_1067 < a_1068)) ? a_1068 : (((v_1067 > b_1069)) ? b_1069 : v_1067));
}
static V w175(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b175((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(0)), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* rest, avatar-body.js:44 */
static V b189(V i_1151, V D_1152) {
return ((eq(i_1151, HEAD_1022)) ? N((num(get(D_1152, W[461], &C[642])) * 1.02f)) : ((eq(i_1151, HIP_1020)) ? N(0.42f) : ((eq(i_1151, CHEST_1021)) ? N(0.5f) : (((eq(i_1151, HL_1027)) || (eq(i_1151, HR_1028))) ? N(0.24f) : (((eq(i_1151, FL_1033)) || (eq(i_1151, FR_1034))) ? get(D_1152, W[761], &C[643]) : N((((eq(i_1151, SL_1023)) || (eq(i_1151, SR_1024))) ? 0.32f : 0.2f)))))));
}
static V w189(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b189((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* place, avatar-body.js:25 */
static V b188(V P_1105, V D_1106) {
V hip_1107 = js_arr(Vs({ N((num(get(P_1105, W[275], &C[599])) * num(get(D_1106, W[756], &C[600])))), js_add((num(get(P_1105, W[121], &C[601])) * num(get(D_1106, W[756], &C[602]))), get(D_1106, W[761], &C[603])), N((num(get(P_1105, W[653], &C[604])) * num(get(D_1106, W[756], &C[605])))) }), 3); (void)hip_1107;
float cb_1108 = cosf(num(get(P_1105, W[640], &C[606]))); (void)cb_1108;
float sb_1109 = sinf(num(get(P_1105, W[640], &C[607]))); (void)sb_1109;
float cs_1110 = cosf(num(get(P_1105, W[305], &C[608]))); (void)cs_1110;
float ss_1111 = sinf(num(get(P_1105, W[305], &C[609]))); (void)ss_1111;
V up_1112 = js_arr(Vs({ N(ss_1111), N((cs_1110 * cb_1108)), N((cs_1110 * sb_1109)) }), 3); (void)up_1112;
V r_1113 = js_arr(Vs({ N(cosf(num(get(P_1105, W[85], &C[610])))), N((float)(0)), N((-sinf(num(get(P_1105, W[85], &C[611]))))) }), 3); (void)r_1113;
r_1113 = b182(b178(r_1113, up_1112, (-b180(r_1113, up_1112))), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3));
V f_1114 = b183(r_1113, up_1112); (void)f_1114;
V chest_1115 = b178(hip_1107, up_1112, num(get(D_1106, W[757], &C[612]))); (void)chest_1115;
V q_1116 = js_newarr(N((float)(16))); (void)q_1116;
V t_1413 = get(P_1105, W[292], &C[613]); V nod_1117 = idx(t_1413, 0); (void)nod_1117; V tilt_1118 = idx(t_1413, 1); (void)tilt_1118; V turn_1119 = idx(t_1413, 2); (void)turn_1119;
V hu_1120 = ({ auto a_1414 = b178(up_1112, f_1114, tanf(b175(num(nod_1117), (-1.2f), 1.2f))); auto a_1415 = r_1113; auto a_1416 = tanf(b175(num(tilt_1118), (-1.2f), 1.2f)); b178(a_1414, a_1415, a_1416); }); (void)hu_1120;
hu_1120 = b182(hu_1120, UNDEF);
V hf_1121 = b178(f_1114, r_1113, tanf(b175(num(turn_1119), (-1.3f), 1.3f))); (void)hf_1121;
hf_1121 = b182(b178(hf_1121, hu_1120, (-b180(hf_1121, hu_1120))), f_1114);
setidx(q_1116, HIP_1020, hip_1107);
setidx(q_1116, CHEST_1021, chest_1115);
setidx(q_1116, HEAD_1022, b178(chest_1115, hu_1120, num(js_add(get(D_1106, W[184], &C[614]), get(D_1106, W[461], &C[615])))));
setidx(q_1116, NOSE_1035, b178(idx(q_1116, HEAD_1022), hf_1121, num(get(D_1106, W[461], &C[616]))));
{ V l_1417 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_1417.t != T_OBJ || l_1417.o->kind != K_ARR) js_bad("for of"); else for (int i_1418 = 0; i_1418 < l_1417.o->n; i_1418++) { V m_1134 = l_1417.o->v[i_1418]; (void)m_1134; { int s_1135 = (tru(m_1134) ? 1 : (-1)); (void)s_1135;
V a_1136 = (tru(m_1134) ? get(P_1105, W[642], &C[617]) : get(P_1105, W[641], &C[618])); (void)a_1136;
V g_1137 = (tru(m_1134) ? get(P_1105, W[92], &C[619]) : get(P_1105, W[643], &C[620])); (void)g_1137;
V sh_1138 = b178(b178(chest_1115, up_1112, (-0.24f)), r_1113, ((float)(s_1135) * num(get(D_1106, W[759], &C[621])))); (void)sh_1138;
V hj_1139 = b178(hip_1107, js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3), ((float)(s_1135) * num(get(D_1106, W[760], &C[622])))); (void)hj_1139;
V pole_1140 = b178(b178(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1114, (-0.7f)), r_1113, ((float)(s_1135) * 0.7f)); (void)pole_1140;
({ V t_1420 = pole_1140; auto t_1421 = 1; auto t_1422 = (num(idx(t_1420, t_1421)) - 0.25f); setidx(t_1420, t_1421, val(t_1422)); (void)0; });
V t_1423 = b187(sh_1138, b178(b178(b178(sh_1138, r_1113, (((float)(s_1135) * num(idx(a_1136, 0))) * num(get(D_1106, W[758], &C[623])))), up_1112, (num(idx(a_1136, 1)) * num(get(D_1106, W[758], &C[624])))), f_1114, (num(idx(a_1136, 2)) * num(get(D_1106, W[758], &C[625])))), (num(get(D_1106, W[758], &C[626])) / (float)(2)), pole_1140); V e_1141 = idx(t_1423, 0); (void)e_1141; V h_1142 = idx(t_1423, 1); (void)h_1142;
V t_1424 = b187(hj_1139, js_arr(Vs({ N(((float)(s_1135) * ((num(idx(g_1137, 0)) * num(get(D_1106, W[756], &C[627]))) + (float)((((num(idx(g_1137, 0)) > (float)(0))) ? 0 : 0))))), js_add((num(idx(g_1137, 1)) * num(get(D_1106, W[756], &C[628]))), get(D_1106, W[761], &C[629])), N((num(idx(g_1137, 2)) * num(get(D_1106, W[756], &C[630])))) }), 3), (num(get(D_1106, W[756], &C[631])) / (float)(2)), js_arr(Vs({ N(((float)(s_1135) * num(js_add(0.22f, get(P_1105, W[644], &C[632]))))), N((float)(0)), N((float)(1)) }), 3)); V k_1143 = idx(t_1424, 0); (void)k_1143; V a2_1144 = idx(t_1424, 1); (void)a2_1144;
setidx(q_1116, js_add(SL_1023, m_1134), sh_1138);
setidx(q_1116, js_add(EL_1025, m_1134), e_1141);
setidx(q_1116, js_add(HL_1027, m_1134), h_1142);
setidx(q_1116, js_add(PL_1029, m_1134), hj_1139);
setidx(q_1116, js_add(KL_1031, m_1134), k_1143);
setidx(q_1116, js_add(FL_1033, m_1134), a2_1144); } } }
V c_1122 = js_arr(Vs({ N((float)(0)), js_add(js_add(get(D_1106, W[761], &C[633]), (num(get(D_1106, W[756], &C[634])) * num(get(P_1105, W[121], &C[635])))), (0.3f * num(get(D_1106, W[757], &C[636])))), N((float)(0)) }), 3); (void)c_1122;
float ap_1123 = (num(get(P_1105, W[654], &C[637])) * TAU_1007); (void)ap_1123;
float ao_1124 = (num(get(P_1105, W[645], &C[638])) * TAU_1007); (void)ao_1124;
float ay_1125 = (num(get(P_1105, W[79], &C[639])) * TAU_1007); (void)ay_1125;
float cp_1126 = cosf(ap_1123); (void)cp_1126;
float sp_1127 = sinf(ap_1123); (void)sp_1127;
float co_1128 = cosf(ao_1124); (void)co_1128;
float so_1129 = sinf(ao_1124); (void)so_1129;
float cy_1130 = cosf(ay_1125); (void)cy_1130;
float sy_1131 = sinf(ay_1125); (void)sy_1131;
float low_1132 = 1000000000.f; (void)low_1132;
float reach_1133 = 1000000000.f; (void)reach_1133;
{ int i_1145 = 0; (void)i_1145; for (; ((i_1145 < 16)); i_1145++) { V t_1425 = idx(q_1116, i_1145); V x_1146 = idx(t_1425, 0); (void)x_1146; V y_1147 = idx(t_1425, 1); (void)y_1147; V z_1148 = idx(t_1425, 2); (void)z_1148;
y_1147 = val((num(y_1147) - num(idx(c_1122, 1))));
{ auto t_1426 = ((num(y_1147) * cp_1126) - (num(z_1148) * sp_1127)); auto t_1427 = ((num(y_1147) * sp_1127) + (num(z_1148) * cp_1126)); y_1147 = val(t_1426); z_1148 = val(t_1427); }
{ auto t_1428 = ((num(x_1146) * co_1128) + (num(y_1147) * so_1129)); auto t_1429 = (((-num(x_1146)) * so_1129) + (num(y_1147) * co_1128)); x_1146 = val(t_1428); y_1147 = val(t_1429); }
{ auto t_1430 = ((num(x_1146) * cy_1130) + (num(z_1148) * sy_1131)); auto t_1431 = (((-num(x_1146)) * sy_1131) + (num(z_1148) * cy_1130)); x_1146 = val(t_1430); z_1148 = val(t_1431); }
setidx(q_1116, i_1145, js_arr(Vs({ js_add(x_1146, ((num(get(P_1105, W[295], &C[640])) * num(get(D_1106, W[756], &C[641]))) * 1.2f)), js_add(y_1147, idx(c_1122, 1)), z_1148 }), 3));
if (((((eq(N((float)(i_1145)), HL_1027)) || (eq(N((float)(i_1145)), HR_1028))) || (eq(N((float)(i_1145)), EL_1025))) || (eq(N((float)(i_1145)), ER_1026)))) { reach_1133 = mn(reach_1133, (num(idx(idx(q_1116, i_1145), 1)) - num(b189(N((float)(i_1145)), D_1106)))); } else { if ((!eq(N((float)(i_1145)), NOSE_1035))) { low_1132 = mn(low_1132, (num(idx(idx(q_1116, i_1145), 1)) - num(b189(N((float)(i_1145)), D_1106)))); } } } }
low_1132 = mn(low_1132, b176(low_1132, reach_1133, num(get(P_1105, W[260], &C[644]))));
{ V l_1432 = js_arr(Vs({ EL_1025, ER_1026, HL_1027, HR_1028 }), 4); if (l_1432.t != T_OBJ || l_1432.o->kind != K_ARR) js_bad("for of"); else for (int i_1433 = 0; i_1433 < l_1432.o->n; i_1433++) { V i_1149 = l_1432.o->v[i_1433]; (void)i_1149; { setidx(idx(q_1116, i_1149), 1, val(mx(num(idx(idx(q_1116, i_1149), 1)), num(js_add(low_1132, b189(i_1149, D_1106)))))); } } }
{ V l_1435 = q_1116; if (l_1435.t != T_OBJ || l_1435.o->kind != K_ARR) js_bad("for of"); else for (int i_1436 = 0; i_1436 < l_1435.o->n; i_1436++) { V v_1150 = l_1435.o->v[i_1436]; (void)v_1150; { ({ V t_1438 = v_1150; auto t_1439 = 1; auto t_1440 = (num(idx(t_1438, t_1439)) - low_1132); setidx(t_1438, t_1439, val(t_1440)); (void)0; }); } } }
return q_1116;
return UNDEF;
}
static V w188(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b188((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:48 */
static float b192(V *E, V v_1159, V i_1160) {
return b176(num(idx(idx(E[0], E[1]), i_1160)), num(v_1159), num(E[2]));
}
static V w192(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b192(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* between, avatar-body.js:48 */
static V b191(V a_1154, V b_1155, V k_1156) {
V o_1157 = js_objlit(nullptr, nullptr, 0); (void)o_1157;
{ V l_1441 = js_keys(b_1155); for (int i_1442 = 0; i_1442 < l_1441.o->n; i_1442++) { V n_1158 = l_1441.o->v[i_1442]; (void)n_1158; { setidx(o_1157, n_1158, ((eq(S(js_typeof(idx(b_1155, n_1158))), S(W[647]))) ? N(b176(num(idx(a_1154, n_1158)), num(idx(b_1155, n_1158)), num(k_1156))) : ((({ V t_1443 = idx(b_1155, n_1158); t_1443.t == T_OBJ && t_1443.o->kind == K_ARR; })) ? js_mcall(idx(b_1155, n_1158), W[245], M_map, 1, Vs({ js_fn(w192, Vs({ a_1154, n_1158, k_1156 }), 3) })) : idx(b_1155, n_1158)))); } } }
return o_1157;
return UNDEF;
}
static V w191(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b191((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* soft, avatar-body.js:6 */
static float b177(float k_1073) {
return ((k_1073 * k_1073) * ((float)(3) - ((float)(2) * k_1073)));
}
static V w177(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b177((n > 0 ? num(A[0]) : NAN))); }
/* heart, avatar-body.js:45 */
static float b190(V q_1153) {
return (num(js_add(idx(idx(q_1153, HIP_1020), 1), idx(idx(q_1153, CHEST_1021), 1))) / (float)(2));
}
static V w190(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b190((n > 0 ? A[0] : UNDEF))); }
/* at, avatar-body.js:49 */
static V b193(V M_1161, float t_1162, V D_1163, V carry_1164) {
V K_1165 = get(M_1161, W[651], &C[645]); (void)K_1165;
V end_1166 = get(idx(K_1165, (js_len(K_1165) - (float)(1))), W[201], &C[646]); (void)end_1166;
int i_1167 = 0; (void)i_1167;
while (((((float)(i_1167) < (js_len(K_1165) - (float)(2)))) && ((num(get(idx(K_1165, (i_1167 + 1)), W[201], &C[647])) <= t_1162)))) { (void)i_1167++; }
V a_1168 = idx(K_1165, i_1167); (void)a_1168;
V b_1169 = ({ auto t_1444 = idx(K_1165, (i_1167 + 1)); tru(t_1444) ? t_1444 : a_1168; }); (void)b_1169;
float k_1170 = b175(((t_1162 - num(get(a_1168, W[201], &C[648]))) / mx(0.0001f, (num(get(b_1169, W[201], &C[649])) - num(get(a_1168, W[201], &C[650]))))), (float)(0), (float)(1)); (void)k_1170;
V P_1171 = b191(a_1168, b_1169, N((tru(get(a_1168, W[646], &C[651])) ? k_1170 : b177(k_1170)))); (void)P_1171;
if ((tru(carry_1164) && (eq(get(M_1161, W[309], &C[652]), S(W[655]))))) { set(P_1171, W[642], js_arr(Vs({ js_add(idx(get(P_1171, W[642], &C[653]), 0), 0.24f), js_add(idx(get(P_1171, W[642], &C[654]), 1), 0.6f), js_add(idx(get(P_1171, W[642], &C[655]), 2), 0.42f) }), 3), &C[656]);
if (((num(carry_1164) > (float)(1)))) { set(P_1171, W[642], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[657]);
set(P_1171, W[641], js_arr(Vs({ N(0.34f), N(0.16f), N(0.4f) }), 3), &C[658]); } }
V q_1172 = b188(P_1171, D_1163); (void)q_1172;
if (tru(get(a_1168, W[297], &C[659]))) { int i0_1173 = i_1167; (void)i0_1173;
int i1_1174 = (i_1167 + 1); (void)i1_1174;
while ((((i0_1173 > 0)) && tru(get(idx(K_1165, (i0_1173 - 1)), W[297], &C[660])))) { (void)i0_1173--; }
while (((((float)(i1_1174) < (js_len(K_1165) - (float)(1)))) && tru(get(idx(K_1165, i1_1174), W[297], &C[661])))) { (void)i1_1174++; }
V t0_1175 = get(idx(K_1165, i0_1173), W[201], &C[662]); (void)t0_1175;
V t1_1176 = get(idx(K_1165, i1_1174), W[201], &C[663]); (void)t1_1176;
float u_1177 = ((t_1162 - num(t0_1175)) / (num(t1_1176) - num(t0_1175))); (void)u_1177;
float y0_1178 = b190(b188(idx(K_1165, i0_1173), D_1163)); (void)y0_1178;
float y1_1179 = b190(b188(idx(K_1165, i1_1174), D_1163)); (void)y1_1179;
float y_1180 = ((b176(y0_1178, y1_1179, u_1177) + ((((float)(G_1008) / (float)(2)) * (t_1162 - num(t0_1175))) * (num(t1_1176) - t_1162))) - b190(q_1172)); (void)y_1180;
{ V l_1445 = q_1172; if (l_1445.t != T_OBJ || l_1445.o->kind != K_ARR) js_bad("for of"); else for (int i_1446 = 0; i_1446 < l_1445.o->n; i_1446++) { V v_1181 = l_1445.o->v[i_1446]; (void)v_1181; { ({ V t_1448 = v_1181; auto t_1449 = 1; auto t_1450 = js_add(idx(t_1448, t_1449), y_1180); setidx(t_1448, t_1449, t_1450); (void)0; }); } } } }
return js_objlit(KT[251], Vs({ q_1172, P_1171, B((t_1162 >= num(end_1166))) }), 3);
return UNDEF;
}
static V w193(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b193((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* BONES, avatar-body.js:60 */
static V b194(V D_1182) {
return js_arr(Vs({ js_arr(Vs({ HIP_1020, CHEST_1021, get(D_1182, W[757], &C[669]) }), 3), js_arr(Vs({ CHEST_1021, HEAD_1022, js_add(get(D_1182, W[184], &C[670]), get(D_1182, W[461], &C[671])) }), 3), js_arr(Vs({ HEAD_1022, NOSE_1035, get(D_1182, W[461], &C[672]) }), 3), js_arr(Vs({ SL_1023, SR_1024, N(((float)(2) * num(get(D_1182, W[759], &C[673])))) }), 3), js_arr(Vs({ CHEST_1021, SL_1023, N(hyp(0.24f, num(get(D_1182, W[759], &C[674])))) }), 3), js_arr(Vs({ CHEST_1021, SR_1024, N(hyp(0.24f, num(get(D_1182, W[759], &C[675])))) }), 3), js_arr(Vs({ PL_1029, PR_1030, N(((float)(2) * num(get(D_1182, W[760], &C[676])))) }), 3), js_arr(Vs({ HIP_1020, PL_1029, get(D_1182, W[760], &C[677]) }), 3), js_arr(Vs({ HIP_1020, PR_1030, get(D_1182, W[760], &C[678]) }), 3), js_arr(Vs({ CHEST_1021, PL_1029, N(hyp(num(get(D_1182, W[757], &C[679])), num(get(D_1182, W[760], &C[680])))) }), 3), js_arr(Vs({ CHEST_1021, PR_1030, N(hyp(num(get(D_1182, W[757], &C[681])), num(get(D_1182, W[760], &C[682])))) }), 3), js_arr(Vs({ HIP_1020, SL_1023, N(hyp((num(get(D_1182, W[757], &C[683])) - 0.24f), num(get(D_1182, W[759], &C[684])))) }), 3), js_arr(Vs({ HIP_1020, SR_1024, N(hyp((num(get(D_1182, W[757], &C[685])) - 0.24f), num(get(D_1182, W[759], &C[686])))) }), 3), js_arr(Vs({ SL_1023, EL_1025, N((num(get(D_1182, W[758], &C[687])) / (float)(2))) }), 3), js_arr(Vs({ SR_1024, ER_1026, N((num(get(D_1182, W[758], &C[688])) / (float)(2))) }), 3), js_arr(Vs({ EL_1025, HL_1027, N((num(get(D_1182, W[758], &C[689])) / (float)(2))) }), 3), js_arr(Vs({ ER_1026, HR_1028, N((num(get(D_1182, W[758], &C[690])) / (float)(2))) }), 3), js_arr(Vs({ PL_1029, KL_1031, N((num(get(D_1182, W[756], &C[691])) / (float)(2))) }), 3), js_arr(Vs({ PR_1030, KR_1032, N((num(get(D_1182, W[756], &C[692])) / (float)(2))) }), 3), js_arr(Vs({ KL_1031, FL_1033, N((num(get(D_1182, W[756], &C[693])) / (float)(2))) }), 3), js_arr(Vs({ KR_1032, FR_1034, N((num(get(D_1182, W[756], &C[694])) / (float)(2))) }), 3), js_arr(Vs({ SL_1023, HEAD_1022, N(hyp(num(js_add(js_add(get(D_1182, W[184], &C[695]), get(D_1182, W[461], &C[696])), 0.24f)), num(get(D_1182, W[759], &C[697])))) }), 3), js_arr(Vs({ SR_1024, HEAD_1022, N(hyp(num(js_add(js_add(get(D_1182, W[184], &C[698]), get(D_1182, W[461], &C[699])), 0.24f)), num(get(D_1182, W[759], &C[700])))) }), 3), js_arr(Vs({ CHEST_1021, NOSE_1035, N(hyp(num(js_add(get(D_1182, W[184], &C[701]), get(D_1182, W[461], &C[702]))), num(get(D_1182, W[461], &C[703])))) }), 3) }), 24);
}
static V w194(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b194((n > 0 ? A[0] : UNDEF))); }
/* APART, avatar-body.js:61 */
static V b195(V D_1183) {
return js_arr(Vs({ js_arr(Vs({ HL_1027, SL_1023, N(0.5f) }), 3), js_arr(Vs({ HR_1028, SR_1024, N(0.5f) }), 3), js_arr(Vs({ FL_1033, PL_1029, N((num(get(D_1183, W[756], &C[706])) * 0.8f)) }), 3), js_arr(Vs({ FR_1034, PR_1030, N((num(get(D_1183, W[756], &C[707])) * 0.8f)) }), 3), js_arr(Vs({ KL_1031, KR_1032, N(0.3f) }), 3), js_arr(Vs({ HEAD_1022, HIP_1020, N(((num(get(D_1183, W[757], &C[708])) * 0.9f) + (num(get(D_1183, W[461], &C[709])) * 0.5f))) }), 3), js_arr(Vs({ KL_1031, CHEST_1021, N((num(get(D_1183, W[757], &C[710])) * 1.1f)) }), 3), js_arr(Vs({ KR_1032, CHEST_1021, N((num(get(D_1183, W[757], &C[711])) * 1.1f)) }), 3), js_arr(Vs({ HL_1027, HEAD_1022, js_add(get(D_1183, W[461], &C[712]), 0.2f) }), 3), js_arr(Vs({ HR_1028, HEAD_1022, js_add(get(D_1183, W[461], &C[713]), 0.2f) }), 3), js_arr(Vs({ NOSE_1035, HIP_1020, N((num(get(D_1183, W[757], &C[714])) * 0.7f)) }), 3) }), 11);
}
static V w195(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b195((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:66 */
static V b197(V *E, V a_1186) {
V D_1187 = get(E[0], W[768], &C[664]); (void)D_1187;
set(E[0], W[767], a_1186, &C[665]);
set(E[0], W[768], b185(a_1186), &C[666]);
if ((tru(get(E[0], W[764], &C[667])) && (!eq(js_json(D_1187), js_json(get(E[0], W[768], &C[668])))))) { set(E[0], W[778], b194(get(E[0], W[768], &C[704])), &C[705]);
set(E[0], W[28], b195(get(E[0], W[768], &C[715])), &C[716]); }
(void)js_mcall(E[0], W[779], M_none, 0, nullptr);
return UNDEF;
}
static V w197(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b197(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b199(V v_1190) {
return ({ V t_1451 = js_arr(nullptr, 0); js_push_all(t_1451, v_1190); t_1451; });
}
static V w199(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b199((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:67 */
static V b198(V *E, V M_1188, V then_1189) {
set(E[0], W[294], (tru(get(E[0], W[764], &C[718])) ? js_mcall(get(E[0], W[764], &C[719]), W[245], M_map, 1, Vs({ js_fn(w199, nullptr, 0) })) : NUL_()), &C[720]);
set(E[0], W[770], val((tru(get(E[0], W[294], &C[721])) ? 0 : 1)), &C[722]);
set(E[0], W[43], M_1188, &C[723]);
set(E[0], W[201], val(0), &C[724]);
set(E[0], W[774], ({ auto t_1452 = then_1189; tru(t_1452) ? t_1452 : NUL_(); }), &C[725]);
if ((tru(get(E[0], W[674], &C[726])) && !tru(get(E[0], W[769], &C[727])))) { set(E[0], W[679], ({ auto t_1453 = get(E[0], W[679], &C[728]); tru(t_1453) ? t_1453 : N(0.001f); }), &C[729]); }
return UNDEF;
}
static V w198(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b198(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b201(V *E, V s_1194, V i_1195) {
V o_1196 = idx(E[0], i_1195); (void)o_1196;
V keep_1197 = ({ auto t_1454 = ({ auto t_1455 = o_1196; tru(t_1455) ? B(eq(get(o_1196, W[292], &C[737]), get(s_1194, W[292], &C[738]))) : t_1455; }); tru(t_1454) ? B(eq(get(o_1196, W[170], &C[739]), get(s_1194, W[170], &C[740]))) : t_1454; }); (void)keep_1197;
return ({ V t_1456 = js_objlit(nullptr, nullptr, 0); js_assign(t_1456, s_1194); js_put(t_1456, W[654], (tru(keep_1197) ? get(o_1196, W[654], &C[741]) : NUL_())); js_put(t_1456, W[783], (tru(keep_1197) ? get(o_1196, W[783], &C[742]) : NUL_())); t_1456; });
return UNDEF;
}
static V w201(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b201(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:68 */
static bool b202(V s_1198) {
return !tru(get(s_1198, W[654], &C[752]));
}
static V w202(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b202((n > 0 ? A[0] : UNDEF))); }
/* fr, avatar-body.js:107 */
static V b215(V r_1261, V u_1262, V or_1263) {
u_1262 = b182(u_1262, UNDEF);
r_1261 = b182(b178(r_1261, u_1262, (-b180(r_1261, u_1262))), or_1263);
return js_objlit(KT[255], Vs({ r_1261, u_1262, b183(r_1261, u_1262) }), 3);
return UNDEF;
}
static V w215(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b215((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* frames, avatar-body.js:106 */
static V b214(V q_1256, V D_1257) {
V fr_1258 = js_fn(w215, nullptr, 0); (void)fr_1258;
V hu_1259 = b182(b179(idx(q_1256, HEAD_1022), idx(q_1256, CHEST_1021)), UNDEF); (void)hu_1259;
V hf_1260 = b182(({ auto a_1460 = b179(idx(q_1256, NOSE_1035), idx(q_1256, HEAD_1022)); auto a_1461 = hu_1259; auto a_1462 = (-b180(b179(idx(q_1256, NOSE_1035), idx(q_1256, HEAD_1022)), hu_1259)); b178(a_1460, a_1461, a_1462); }), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3)); (void)hf_1260;
return js_objlit(KT[257], Vs({ js_objlit(KT[256], Vs({ b183(hu_1259, hf_1260), hu_1259, hf_1260, idx(q_1256, HEAD_1022) }), 4), ({ V t_1463 = js_objlit(nullptr, nullptr, 0); js_assign(t_1463, js_call(fr_1258, 3, Vs({ b179(idx(q_1256, SR_1024), idx(q_1256, SL_1023)), b179(idx(q_1256, CHEST_1021), idx(q_1256, HIP_1020)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1463, W[306], idx(q_1256, CHEST_1021)); t_1463; }), ({ V t_1464 = js_objlit(nullptr, nullptr, 0); js_assign(t_1464, js_call(fr_1258, 3, Vs({ b179(idx(q_1256, SR_1024), idx(q_1256, SL_1023)), b179(idx(q_1256, CHEST_1021), idx(q_1256, HIP_1020)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1464, W[306], idx(q_1256, HR_1028)); t_1464; }), ({ V t_1465 = js_objlit(nullptr, nullptr, 0); js_assign(t_1465, js_call(fr_1258, 3, Vs({ b179(idx(q_1256, PR_1030), idx(q_1256, PL_1029)), b179(idx(q_1256, CHEST_1021), idx(q_1256, HIP_1020)), js_arr(Vs({ N((float)(1)), N((float)(0)), N((float)(0)) }), 3) }))); js_put(t_1465, W[306], idx(q_1256, HIP_1020)); t_1465; }) }), 4);
return UNDEF;
}
static V w214(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b214((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-body.js:115 */
static V b218(V a_1270, V F_1271, float x_1272, float y_1273, float z_1274, float k_1275) {
V c_1276 = get(F_1271, W[306], &C[766]); (void)c_1276;
V r_1277 = get(F_1271, W[92], &C[767]); (void)r_1277;
V u_1278 = get(F_1271, W[783], &C[768]); (void)u_1278;
V f_1279 = get(F_1271, W[785], &C[769]); (void)f_1279;
{ int j_1280 = 0; (void)j_1280; for (; ((j_1280 < 3)); j_1280++) { setidx(a_1270, j_1280, js_add(idx(c_1276, j_1280), ((((num(idx(r_1277, j_1280)) * x_1272) + (num(idx(u_1278, j_1280)) * y_1273)) + (num(idx(f_1279, j_1280)) * z_1274)) * k_1275))); } }
return a_1270;
return UNDEF;
}
static V w218(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b218((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? num(A[5]) : NAN))); }
/* out, avatar-body.js:110 */
static V b216(V F_1264, V v_1265, float k_1266) {
return js_arr(Vs({ js_add(idx(get(F_1264, W[306], &C[775]), 0), ((((num(idx(get(F_1264, W[92], &C[776]), 0)) * num(idx(v_1265, 0))) + (num(idx(get(F_1264, W[783], &C[777]), 0)) * num(idx(v_1265, 1)))) + (num(idx(get(F_1264, W[785], &C[778]), 0)) * num(idx(v_1265, 2)))) * k_1266)), js_add(idx(get(F_1264, W[306], &C[779]), 1), ((((num(idx(get(F_1264, W[92], &C[780]), 1)) * num(idx(v_1265, 0))) + (num(idx(get(F_1264, W[783], &C[781]), 1)) * num(idx(v_1265, 1)))) + (num(idx(get(F_1264, W[785], &C[782]), 1)) * num(idx(v_1265, 2)))) * k_1266)), js_add(idx(get(F_1264, W[306], &C[783]), 2), ((((num(idx(get(F_1264, W[92], &C[784]), 2)) * num(idx(v_1265, 0))) + (num(idx(get(F_1264, W[783], &C[785]), 2)) * num(idx(v_1265, 1)))) + (num(idx(get(F_1264, W[785], &C[786]), 2)) * num(idx(v_1265, 2)))) * k_1266)) }), 3);
}
static V w216(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b216((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(1)))); }
/* copy, avatar-body.js:115 */
static V b219(V a_1281, V b_1282) {
{ int j_1283 = 0; (void)j_1283; for (; ((j_1283 < 3)); j_1283++) { setidx(a_1281, j_1283, idx(b_1282, j_1283)); } }
return UNDEF;
}
static V w219(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b219((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* speeds, avatar-body.js:116 */
static V b220(V u_1284, V a_1285, V was_1286, V most_1287) {
{ int j_1288 = 0; (void)j_1288; for (; ((j_1288 < 3)); j_1288++) { setidx(u_1284, j_1288, val(b175(((num(idx(a_1285, j_1288)) - num(idx(was_1286, j_1288))) / DT_1009), (-num(most_1287)), num(most_1287)))); } }
return UNDEF;
}
static V w220(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b220((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* balloon, avatar-body.js:117 */
static V b221(V s_1289) {
V e_1290 = idx(get(s_1289, W[654], &C[795]), get(s_1289, W[292], &C[796])); (void)e_1290;
V u_1291 = idx(get(s_1289, W[783], &C[797]), get(s_1289, W[292], &C[798])); (void)u_1291;
float most_1292 = (num(get(s_1289, W[292], &C[799])) * num(get(s_1289, W[161], &C[800]))); (void)most_1292;
(void)b219(WAS_1058, e_1290);
({ V t_1471 = u_1291; auto t_1472 = 1; auto t_1473 = js_add(idx(t_1471, t_1472), (((float)(G_1008) * num(get(s_1289, W[260], &C[801]))) * DT_1009)); setidx(t_1471, t_1472, t_1473); (void)0; });
{ int j_1295 = 0; (void)j_1295; for (; ((j_1295 < 3)); j_1295++) { ({ V t_1474 = u_1291; auto t_1475 = j_1295; auto t_1476 = (num(idx(t_1474, t_1475)) * ((float)(1) - (num(get(s_1289, W[787], &C[802])) * DT_1009))); setidx(t_1474, t_1475, val(t_1476)); (void)0; });
({ V t_1477 = e_1290; auto t_1478 = j_1295; auto t_1479 = js_add(idx(t_1477, t_1478), (num(idx(u_1291, j_1295)) * DT_1009)); setidx(t_1477, t_1478, t_1479); (void)0; }); } }
float l_1293 = ({ auto t_1480 = hyp((num(idx(e_1290, 0)) - num(idx(ROOT_1055, 0))), (num(idx(e_1290, 1)) - num(idx(ROOT_1055, 1))), (num(idx(e_1290, 2)) - num(idx(ROOT_1055, 2)))); tru(t_1480) ? t_1480 : 0.00001f; }); (void)l_1293;
if (((l_1293 > most_1292))) { { int j_1296 = 0; (void)j_1296; for (; ((j_1296 < 3)); j_1296++) { setidx(e_1290, j_1296, js_add(idx(ROOT_1055, j_1296), (((num(idx(e_1290, j_1296)) - num(idx(ROOT_1055, j_1296))) / l_1293) * most_1292))); } } }
if (((num(idx(e_1290, 1)) < (float)(1)))) { setidx(e_1290, 1, val(1)); }
(void)b220(u_1291, e_1290, WAS_1058, N((float)(14)));
float slack_1294 = (mx((float)(0), (most_1292 - l_1293)) * 0.5f); (void)slack_1294;
(void)b219(idx(get(s_1289, W[654], &C[803]), 0), ROOT_1055);
{ int i_1297 = 1; (void)i_1297; for (; (((float)(i_1297) < num(get(s_1289, W[292], &C[804])))); i_1297++) { float k_1298 = ((float)(i_1297) / num(get(s_1289, W[292], &C[805]))); (void)k_1298;
V a_1299 = idx(get(s_1289, W[654], &C[806]), i_1297); (void)a_1299;
{ int j_1300 = 0; (void)j_1300; for (; ((j_1300 < 3)); j_1300++) { setidx(a_1299, j_1300, val(b176(num(idx(ROOT_1055, j_1300)), num(idx(e_1290, j_1300)), k_1298))); } }
({ V t_1481 = a_1299; auto t_1482 = 1; auto t_1483 = (num(idx(t_1481, t_1482)) - ((((slack_1294 * (float)(4)) * k_1298) * ((float)(1) - k_1298)) * 0.6f)); setidx(t_1481, t_1482, val(t_1483)); (void)0; }); } }
return UNDEF;
}
static V w221(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b221((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:123 */
static V b223() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w223(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b223()); }
/* string, avatar-body.js:122 */
static V b222(V s_1301, V f_1302, V F_1303, V D_1304) {
V p_1305 = get(s_1301, W[654], &C[807]); (void)p_1305;
V n_1306 = get(s_1301, W[292], &C[808]); (void)n_1306;
V step_1307 = get(s_1301, W[161], &C[809]); (void)step_1307;
float slow_1308 = ((float)(1) - (num(get(s_1301, W[787], &C[810])) * DT_1009)); (void)slow_1308;
V stiff_1309 = ({ auto t_1484 = get(s_1301, W[788], &C[811]); tru(t_1484) ? t_1484 : N((float)(0)); }); (void)stiff_1309;
int front_1310 = (tru(get(s_1301, W[681], &C[812])) ? 1 : 0); (void)front_1310;
if (!tru(get(s_1301, W[789], &C[813]))) { set(s_1301, W[789], js_mcall(p_1305, W[245], M_map, 1, Vs({ js_fn(w223, nullptr, 0) })), &C[814]); }
V old_1311 = get(s_1301, W[789], &C[815]); (void)old_1311;
{ int i_1324 = 0; (void)i_1324; for (; (((float)(i_1324) <= num(n_1306))); i_1324++) { (void)b219(idx(old_1311, i_1324), idx(p_1305, i_1324)); } }
(void)b219(idx(p_1305, 0), ROOT_1055);
if (tru(stiff_1309)) { V w_1325 = get(s_1301, W[786], &C[816]); (void)w_1325;
V c_1326 = get(f_1302, W[306], &C[817]); (void)c_1326;
(void)b218(WAY_1056, f_1302, num(idx(w_1325, 0)), num(idx(w_1325, 1)), num(idx(w_1325, 2)), (float)(1));
{ int j_1327 = 0; (void)j_1327; for (; ((j_1327 < 3)); j_1327++) { ({ V t_1485 = WAY_1056; auto t_1486 = j_1327; auto t_1487 = (num(idx(t_1485, t_1486)) - num(idx(c_1326, j_1327))); setidx(t_1485, t_1486, val(t_1487)); (void)0; }); } } }
{ int i_1328 = 1; (void)i_1328; for (; (((float)(i_1328) <= num(n_1306))); i_1328++) { V a_1329 = idx(p_1305, i_1328); (void)a_1329;
V b_1330 = idx(p_1305, (i_1328 - 1)); (void)b_1330;
V u_1331 = idx(get(s_1301, W[783], &C[818]), i_1328); (void)u_1331;
({ V t_1488 = u_1331; auto t_1489 = 1; auto t_1490 = (num(idx(t_1488, t_1489)) - (((float)(G_1008) * 0.8f) * DT_1009)); setidx(t_1488, t_1489, val(t_1490)); (void)0; });
{ int j_1332 = 0; (void)j_1332; for (; ((j_1332 < 3)); j_1332++) { ({ V t_1491 = u_1331; auto t_1492 = j_1332; auto t_1493 = (num(idx(t_1491, t_1492)) * slow_1308); setidx(t_1491, t_1492, val(t_1493)); (void)0; });
({ V t_1494 = a_1329; auto t_1495 = j_1332; auto t_1496 = js_add(idx(t_1494, t_1495), (num(idx(u_1331, j_1332)) * DT_1009)); setidx(t_1494, t_1495, t_1496); (void)0; }); } }
if (tru(stiff_1309)) { V x_1333 = idx(WAY_1056, 0); (void)x_1333;
V y_1334 = idx(WAY_1056, 1); (void)y_1334;
V z_1335 = idx(WAY_1056, 2); (void)z_1335;
if (((i_1328 > 1))) { V c_1337 = idx(p_1305, (i_1328 - 2)); (void)c_1337;
x_1333 = val(((num(idx(b_1330, 0)) - num(idx(c_1337, 0))) + (num(x_1333) * 0.3f)));
y_1334 = val(((num(idx(b_1330, 1)) - num(idx(c_1337, 1))) + (num(y_1334) * 0.3f)));
z_1335 = val(((num(idx(b_1330, 2)) - num(idx(c_1337, 2))) + (num(z_1335) * 0.3f))); }
float l_1336 = hyp(num(x_1333), num(y_1334), num(z_1335)); (void)l_1336;
if (((l_1336 < 0.00001f))) { x_1333 = val(0);
y_1334 = val(1);
z_1335 = val(0); } else { x_1333 = val((num(x_1333) / l_1336));
y_1334 = val((num(y_1334) / l_1336));
z_1335 = val((num(z_1335) / l_1336)); }
({ V t_1497 = a_1329; auto t_1498 = 0; auto t_1499 = js_add(idx(t_1497, t_1498), ((num(js_add(idx(b_1330, 0), (num(x_1333) * num(step_1307)))) - num(idx(a_1329, 0))) * num(stiff_1309))); setidx(t_1497, t_1498, t_1499); (void)0; });
({ V t_1500 = a_1329; auto t_1501 = 1; auto t_1502 = js_add(idx(t_1500, t_1501), ((num(js_add(idx(b_1330, 1), (num(y_1334) * num(step_1307)))) - num(idx(a_1329, 1))) * num(stiff_1309))); setidx(t_1500, t_1501, t_1502); (void)0; });
({ V t_1503 = a_1329; auto t_1504 = 2; auto t_1505 = js_add(idx(t_1503, t_1504), ((num(js_add(idx(b_1330, 2), (num(z_1335) * num(step_1307)))) - num(idx(a_1329, 2))) * num(stiff_1309))); setidx(t_1503, t_1504, t_1505); (void)0; }); } } }
V hc_1312 = get(get(F_1303, W[461], &C[819]), W[306], &C[820]); (void)hc_1312;
V cc_1313 = get(get(F_1303, W[557], &C[821]), W[306], &C[822]); (void)cc_1313;
V cu_1314 = get(get(F_1303, W[557], &C[823]), W[783], &C[824]); (void)cu_1314;
V cf_1315 = get(get(F_1303, W[557], &C[825]), W[785], &C[826]); (void)cf_1315;
V cr_1316 = get(get(F_1303, W[557], &C[827]), W[92], &C[828]); (void)cr_1316;
float hx_1317 = (num(idx(hc_1312, 0)) * (float)(1)); (void)hx_1317;
float hy_1318 = (num(idx(hc_1312, 1)) * (float)(1)); (void)hy_1318;
float hz_1319 = (num(idx(hc_1312, 2)) * (float)(1)); (void)hz_1319;
float r_1320 = (num(get(D_1304, W[461], &C[829])) * (tru(front_1310) ? 0.98f : 1.04f)); (void)r_1320;
V wide_1321 = js_add(get(D_1304, W[759], &C[830]), 0.15f); (void)wide_1321;
float deep0_1322 = (0.55f * num(get(D_1304, W[762], &C[831]))); (void)deep0_1322;
float foot_1323 = ((-num(get(D_1304, W[757], &C[832]))) - 0.4f); (void)foot_1323;
{ int m_1338 = 2; (void)m_1338; for (; tru(m_1338--); ) { { int i_1339 = 1; (void)i_1339; for (; (((float)(i_1339) <= num(n_1306))); i_1339++) { V a_1340 = idx(p_1305, i_1339); (void)a_1340;
V b_1341 = idx(p_1305, (i_1339 - 1)); (void)b_1341;
float bx_1342 = (num(idx(b_1341, 0)) * (float)(1)); (void)bx_1342;
float by_1343 = (num(idx(b_1341, 1)) * (float)(1)); (void)by_1343;
float bz_1344 = (num(idx(b_1341, 2)) * (float)(1)); (void)bz_1344;
float x_1345 = (num(idx(a_1340, 0)) - bx_1342); (void)x_1345;
float y_1346 = (num(idx(a_1340, 1)) - by_1343); (void)y_1346;
float z_1347 = (num(idx(a_1340, 2)) - bz_1344); (void)z_1347;
float k_1348 = (num(step_1307) / ({ auto t_1506 = hyp(x_1345, y_1346, z_1347); tru(t_1506) ? t_1506 : 0.00001f; })); (void)k_1348;
x_1345 = (bx_1342 + (x_1345 * k_1348));
y_1346 = (by_1343 + (y_1346 * k_1348));
z_1347 = (bz_1344 + (z_1347 * k_1348));
float dx_1349 = (x_1345 - hx_1317); (void)dx_1349;
float dy_1350 = (y_1346 - hy_1318); (void)dy_1350;
float dz_1351 = (z_1347 - hz_1319); (void)dz_1351;
float l_1352 = hyp(dx_1349, dy_1350, dz_1351); (void)l_1352;
if (((l_1352 < r_1320))) { k_1348 = (r_1320 / ({ auto t_1507 = l_1352; tru(t_1507) ? t_1507 : 0.00001f; }));
x_1345 = (hx_1317 + (dx_1349 * k_1348));
y_1346 = (hy_1318 + (dy_1350 * k_1348));
z_1347 = (hz_1319 + (dz_1351 * k_1348)); }
float ex_1353 = (x_1345 - num(idx(cc_1313, 0))); (void)ex_1353;
float ey_1354 = (y_1346 - num(idx(cc_1313, 1))); (void)ey_1354;
float ez_1355 = (z_1347 - num(idx(cc_1313, 2))); (void)ez_1355;
float up_1356 = (((ex_1353 * num(idx(cu_1314, 0))) + (ey_1354 * num(idx(cu_1314, 1)))) + (ez_1355 * num(idx(cu_1314, 2)))); (void)up_1356;
if ((((up_1356 < 0.1f)) && ((up_1356 > foot_1323)))) { float o_1357 = (((ex_1353 * num(idx(cf_1315, 0))) + (ey_1354 * num(idx(cf_1315, 1)))) + (ez_1355 * num(idx(cf_1315, 2)))); (void)o_1357;
float t_1358 = ((((ex_1353 * num(idx(cr_1316, 0))) + (ey_1354 * num(idx(cr_1316, 1)))) + (ez_1355 * num(idx(cr_1316, 2)))) / num(wide_1321)); (void)t_1358;
float d_1359 = (deep0_1322 * sqrtf(mx((float)(0), ((float)(1) - (t_1358 * t_1358))))); (void)d_1359;
float g_1360 = (tru(front_1310) ? mx((float)(0), (d_1359 - o_1357)) : mn((float)(0), ((-d_1359) - o_1357))); (void)g_1360;
x_1345 += (num(idx(cf_1315, 0)) * g_1360);
y_1346 += (num(idx(cf_1315, 1)) * g_1360);
z_1347 += (num(idx(cf_1315, 2)) * g_1360); }
setidx(a_1340, 0, val(x_1345));
setidx(a_1340, 1, val((((y_1346 < 0.08f)) ? 0.08f : y_1346)));
setidx(a_1340, 2, val(z_1347)); } } } }
{ int i_1361 = 1; (void)i_1361; for (; (((float)(i_1361) <= num(n_1306))); i_1361++) { (void)b220(idx(get(s_1301, W[783], &C[833]), i_1361), idx(p_1305, i_1361), idx(old_1311, i_1361), N((float)(40))); } }
return UNDEF;
}
static V w222(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b222((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* skirt, avatar-body.js:143 */
static V b224(V H_1362, V f_1363, V q_1364) {
int N_1365 = 8; (void)N_1365;
V c_1366 = get(f_1363, W[306], &C[835]); (void)c_1366;
float l_1367 = hyp((num(get(H_1362, W[234], &C[836])) - num(get(H_1362, W[790], &C[837]))), num(js_add(get(H_1362, W[38], &C[838]), get(H_1362, W[162], &C[839])))); (void)l_1367;
if (!tru(get(H_1362, W[654], &C[840]))) { set(H_1362, W[654], js_arr(nullptr, 0), &C[841]);
set(H_1362, W[783], js_arr(nullptr, 0), &C[842]);
{ int i_1368 = 0; (void)i_1368; for (; ((i_1368 < N_1365)); i_1368++) { float a_1369 = (((float)(i_1368) / (float)(N_1365)) * TAU_1007); (void)a_1369;
(void)js_mcall(get(H_1362, W[654], &C[843]), W[219], M_push, 1, Vs({ b218(js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), f_1363, (cosf(a_1369) * num(get(H_1362, W[234], &C[844]))), (-num(get(H_1362, W[38], &C[845]))), (sinf(a_1369) * num(get(H_1362, W[234], &C[846]))), (float)(1)) }));
(void)js_mcall(get(H_1362, W[783], &C[847]), W[219], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (!tru(get(H_1362, W[266], &C[848]))) { set(H_1362, W[266], js_arr(nullptr, 0), &C[849]);
{ int i_1370 = 0; (void)i_1370; for (; ((i_1370 < N_1365)); i_1370++) { (void)js_mcall(get(H_1362, W[266], &C[850]), W[219], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
{ int i_1371 = 0; (void)i_1371; for (; ((i_1371 < N_1365)); i_1371++) { float ca_1372 = cosf((((float)(i_1371) / (float)(N_1365)) * TAU_1007)); (void)ca_1372;
float sa_1373 = sinf((((float)(i_1371) / (float)(N_1365)) * TAU_1007)); (void)sa_1373;
V w_1374 = b218(idx(get(H_1362, W[266], &C[851]), i_1371), f_1363, (ca_1372 * num(get(H_1362, W[790], &C[852]))), num(get(H_1362, W[162], &C[853])), ((sa_1373 * num(get(H_1362, W[790], &C[854]))) * 0.8f), (float)(1)); (void)w_1374;
V p_1375 = idx(get(H_1362, W[654], &C[855]), i_1371); (void)p_1375;
V u_1376 = idx(get(H_1362, W[783], &C[856]), i_1371); (void)u_1376;
(void)b218(IDEAL_1057, f_1363, (ca_1372 * num(get(H_1362, W[234], &C[857]))), (-num(get(H_1362, W[38], &C[858]))), ((sa_1373 * num(get(H_1362, W[234], &C[859]))) * 0.85f), (float)(1));
(void)b219(WAS_1058, p_1375);
({ V t_1508 = u_1376; auto t_1509 = 1; auto t_1510 = (num(idx(t_1508, t_1509)) - (((float)(G_1008) * 0.5f) * DT_1009)); setidx(t_1508, t_1509, val(t_1510)); (void)0; });
{ int j_1379 = 0; (void)j_1379; for (; ((j_1379 < 3)); j_1379++) { ({ V t_1511 = u_1376; auto t_1512 = j_1379; auto t_1513 = js_add(idx(t_1511, t_1512), (((num(idx(IDEAL_1057, j_1379)) - num(idx(p_1375, j_1379))) * (float)(110)) * DT_1009)); setidx(t_1511, t_1512, t_1513); (void)0; });
({ V t_1514 = u_1376; auto t_1515 = j_1379; auto t_1516 = (num(idx(t_1514, t_1515)) * ((float)(1) - ((float)(7) * DT_1009))); setidx(t_1514, t_1515, val(t_1516)); (void)0; });
({ V t_1517 = p_1375; auto t_1518 = j_1379; auto t_1519 = js_add(idx(t_1517, t_1518), (num(idx(u_1376, j_1379)) * DT_1009)); setidx(t_1517, t_1518, t_1519); (void)0; }); } }
{ int m_1380 = 0; (void)m_1380; for (; ((m_1380 < 4)); m_1380++) { V a_1381 = idx(q_1364, (((m_1380 < 2)) ? KL_1031 : KR_1032)); (void)a_1381;
V b_1382 = idx(q_1364, (((m_1380 < 2)) ? FL_1033 : FR_1034)); (void)b_1382;
{ int j_1387 = 0; (void)j_1387; for (; ((j_1387 < 3)); j_1387++) { setidx(SPOT_1059, j_1387, val((tru((m_1380 % 2)) ? (num(js_add(idx(a_1381, j_1387), idx(b_1382, j_1387))) / (float)(2)) : (num(idx(a_1381, j_1387)) * (float)(1))))); } }
float x_1383 = (num(idx(p_1375, 0)) - num(idx(SPOT_1059, 0))); (void)x_1383;
float y_1384 = (num(idx(p_1375, 1)) - num(idx(SPOT_1059, 1))); (void)y_1384;
float z_1385 = (num(idx(p_1375, 2)) - num(idx(SPOT_1059, 2))); (void)z_1385;
float d_1386 = hyp(x_1383, y_1384, z_1385); (void)d_1386;
if (((d_1386 < 0.5f))) { if (((d_1386 < 0.00001f))) { setidx(p_1375, 1, js_add(idx(SPOT_1059, 1), 0.5f)); } else { setidx(p_1375, 0, js_add(idx(SPOT_1059, 0), ((x_1383 / d_1386) * 0.5f)));
setidx(p_1375, 1, js_add(idx(SPOT_1059, 1), ((y_1384 / d_1386) * 0.5f)));
setidx(p_1375, 2, js_add(idx(SPOT_1059, 2), ((z_1385 / d_1386) * 0.5f))); } } } }
float e_1377 = ({ auto t_1520 = hyp((num(idx(p_1375, 0)) - num(idx(w_1374, 0))), (num(idx(p_1375, 1)) - num(idx(w_1374, 1))), (num(idx(p_1375, 2)) - num(idx(w_1374, 2)))); tru(t_1520) ? t_1520 : 0.00001f; }); (void)e_1377;
float k_1378 = (b175(e_1377, (l_1367 * 0.8f), (l_1367 * 1.02f)) / e_1377); (void)k_1378;
{ int j_1388 = 0; (void)j_1388; for (; ((j_1388 < 3)); j_1388++) { setidx(p_1375, j_1388, js_add(idx(w_1374, j_1388), ((num(idx(p_1375, j_1388)) - num(idx(w_1374, j_1388))) * k_1378))); } }
if (((num(idx(p_1375, 1)) < 0.1f))) { setidx(p_1375, 1, val(0.1f)); }
(void)b220(u_1376, p_1375, WAS_1058, N((float)(40))); } }
return UNDEF;
}
static V w224(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b224((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hangs, avatar-body.js:156 */
static V b225(V B_1389, V G0_1390) {
if ((!tru(js_len(get(B_1389, W[771], &C[758]))) && !tru(get(B_1389, W[772], &C[759])))) { return UNDEF; }
V F_1391 = ({ auto t_1466 = G0_1390; tru(t_1466) ? t_1466 : b214(get(B_1389, W[764], &C[760]), get(B_1389, W[768], &C[761])); }); (void)F_1391;
V D_1392 = get(B_1389, W[768], &C[762]); (void)D_1392;
{ V l_1467 = get(B_1389, W[771], &C[763]); if (l_1467.t != T_OBJ || l_1467.o->kind != K_ARR) js_bad("for of"); else for (int i_1468 = 0; i_1468 < l_1467.o->n; i_1468++) { V s_1393 = l_1467.o->v[i_1468]; (void)s_1393; { V f_1394 = idx(F_1391, get(s_1393, W[249], &C[764])); (void)f_1394;
V v_1395 = get(s_1393, W[90], &C[765]); (void)v_1395;
(void)b218(ROOT_1055, f_1394, num(idx(v_1395, 0)), num(idx(v_1395, 1)), num(idx(v_1395, 2)), num(((eq(get(s_1393, W[249], &C[770]), S(W[461]))) ? get(D_1392, W[461], &C[771]) : N((float)(1)))));
if (!tru(get(s_1393, W[654], &C[772]))) { V way_1396 = ({ auto t_1470 = get(s_1393, W[786], &C[773]); tru(t_1470) ? t_1470 : (tru(get(s_1393, W[260], &C[774])) ? js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(0)) }), 3) : NUL_()); }); (void)way_1396;
V to_1397 = (tru(way_1396) ? b182(b179(b216(f_1394, way_1396, (float)(1)), get(f_1394, W[306], &C[787])), UNDEF) : js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3)); (void)to_1397;
set(s_1393, W[654], js_arr(nullptr, 0), &C[788]);
set(s_1393, W[783], js_arr(nullptr, 0), &C[789]);
{ int i_1398 = 0; (void)i_1398; for (; (((float)(i_1398) <= num(get(s_1393, W[292], &C[790])))); i_1398++) { (void)js_mcall(get(s_1393, W[654], &C[791]), W[219], M_push, 1, Vs({ b178(ROOT_1055, to_1397, ((float)(i_1398) * num(get(s_1393, W[161], &C[792])))) }));
(void)js_mcall(get(s_1393, W[783], &C[793]), W[219], M_push, 1, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3) })); } } }
if (tru(get(s_1393, W[260], &C[794]))) { (void)b221(s_1393); } else { (void)b222(s_1393, f_1394, F_1391, D_1392); } } } }
if (tru(get(B_1389, W[772], &C[834]))) { (void)b224(get(B_1389, W[772], &C[860]), get(F_1391, W[760], &C[861]), get(B_1389, W[764], &C[862])); }
return UNDEF;
}
static V w225(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b225((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* settle, avatar-body.js:112 */
static V b217(V B_1267) {
V F_1268 = b214(get(B_1267, W[764], &C[756]), get(B_1267, W[768], &C[757])); (void)F_1268;
{ int i_1269 = 0; (void)i_1269; for (; ((i_1269 < 60)); i_1269++) { (void)b225(B_1267, F_1268); } }
return UNDEF;
}
static V w217(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b217((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:68 */
static V b200(V *E) {
V H_1191 = (tru(get(js_global("window"), W[623], &C[731])) ? js_mcall(get(js_global("window"), W[623], &C[732]), W[782], M_none, 2, Vs({ get(E[0], W[767], &C[733]), get(E[0], W[768], &C[734]) })) : js_objlit(KT[254], Vs({ js_arr(nullptr, 0), NUL_() }), 2)); (void)H_1191;
V old_1192 = get(E[0], W[771], &C[735]); (void)old_1192;
set(E[0], W[771], js_mcall(get(H_1191, W[771], &C[736]), W[245], M_map, 1, Vs({ js_fn(w201, Vs({ old_1192 }), 1) })), &C[743]);
V h_1193 = get(E[0], W[772], &C[744]); (void)h_1193;
set(E[0], W[772], (tru(get(H_1191, W[772], &C[745])) ? ({ V t_1457 = js_objlit(nullptr, nullptr, 0); js_assign(t_1457, get(H_1191, W[772], &C[746])); js_put(t_1457, W[654], ({ auto t_1458 = h_1193; tru(t_1458) ? get(h_1193, W[654], &C[747]) : t_1458; })); js_put(t_1457, W[783], ({ auto t_1459 = h_1193; tru(t_1459) ? get(h_1193, W[783], &C[748]) : t_1459; })); t_1457; }) : NUL_()), &C[749]);
if ((tru(get(E[0], W[764], &C[750])) && (tru(js_mcall(get(E[0], W[771], &C[751]), W[784], M_some, 1, Vs({ js_fn(w202, nullptr, 0) }))) || (tru(get(E[0], W[772], &C[753])) && !tru(get(get(E[0], W[772], &C[754]), W[654], &C[755])))))) { (void)b217(E[0]); }
return UNDEF;
}
static V w200(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b200(E)); }
/* a function, avatar-body.js:70 */
static V b203(V *E, V p_1199) {
V best_1200 = val(0); (void)best_1200;
float d_1201 = 1000000000.f; (void)d_1201;
{ V l_1521 = js_arr(Vs({ HIP_1020, CHEST_1021, HEAD_1022, HL_1027, HR_1028, FL_1033, FR_1034 }), 7); if (l_1521.t != T_OBJ || l_1521.o->kind != K_ARR) js_bad("for of"); else for (int i_1522 = 0; i_1522 < l_1521.o->n; i_1522++) { V i_1202 = l_1521.o->v[i_1522]; (void)i_1202; { V v_1203 = idx(get(E[0], W[764], &C[868]), i_1202); (void)v_1203;
float l_1204 = hyp((num(idx(v_1203, 0)) - num(idx(p_1199, 0))), (num(idx(v_1203, 1)) - num(idx(p_1199, 1)))); (void)l_1204;
if (((l_1204 < d_1201))) { d_1201 = l_1204;
best_1200 = i_1202; } } } }
set(E[0], W[769], js_objlit(KT[258], Vs({ best_1200, js_arr(Vs({ idx(p_1199, 0), N(mx(0.2f, num(idx(p_1199, 1)))), idx(idx(get(E[0], W[764], &C[869]), best_1200), 2) }), 3) }), 2), &C[870]);
set(E[0], W[674], val(1), &C[871]);
set(E[0], W[679], val(0), &C[872]);
return UNDEF;
}
static V w203(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b203(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:71 */
static V b204(V *E, V p_1205) {
if (tru(get(E[0], W[769], &C[874]))) { setidx(get(get(E[0], W[769], &C[875]), W[654], &C[876]), 0, idx(p_1205, 0));
setidx(get(get(E[0], W[769], &C[877]), W[654], &C[878]), 1, val(mx(0.2f, num(idx(p_1205, 1))))); }
return UNDEF;
}
static V w204(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b204(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:72 */
static V b205(V *E) {
if (tru(get(E[0], W[769], &C[880]))) { set(E[0], W[769], NUL_(), &C[881]);
set(E[0], W[776], val(0), &C[882]); }
return UNDEF;
}
static V w205(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b205(E)); }
/* a function, avatar-body.js:85 */
static V b210(V *E, V v_1231, V i_1232) {
return js_arr(Vs({ N(b176(num(idx(idx(get(E[0], W[294], &C[947]), i_1232), 0)), num(idx(v_1231, 0)), num(E[1]))), N(b176(num(idx(idx(get(E[0], W[294], &C[948]), i_1232), 1)), num(idx(v_1231, 1)), num(E[1]))), N(b176(num(idx(idx(get(E[0], W[294], &C[949]), i_1232), 2)), num(idx(v_1231, 2)), num(E[1]))) }), 3);
}
static V w210(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b210(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b211(V v_1233) {
return ({ V t_1539 = js_arr(nullptr, 0); js_push_all(t_1539, v_1233); t_1539; });
}
static V w211(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b211((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:86 */
static V b212() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w212(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b212()); }
/* a function, avatar-body.js:87 */
static V b213(V a_1234) {
return ({ V t_1541 = js_arr(nullptr, 0); js_push_all(t_1541, a_1234); t_1541; });
}
static V w213(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b213((n > 0 ? A[0] : UNDEF))); }
/* pull, avatar-body.js:77 */
static V b208(V a_1207, V b_1208, float l_1209, V both_1210) {
float x_1211 = (num(idx(b_1208, 0)) - num(idx(a_1207, 0))); (void)x_1211;
float y_1212 = (num(idx(b_1208, 1)) - num(idx(a_1207, 1))); (void)y_1212;
float z_1213 = (num(idx(b_1208, 2)) - num(idx(a_1207, 2))); (void)z_1213;
float e_1214 = ({ auto t_1569 = hyp(x_1211, y_1212, z_1213); tru(t_1569) ? t_1569 : 0.00001f; }); (void)e_1214;
if ((!tru(both_1210) && ((e_1214 >= l_1209)))) { return UNDEF; }
float f_1215 = (((e_1214 - l_1209) / e_1214) / (float)(2)); (void)f_1215;
({ V t_1570 = a_1207; auto t_1571 = 0; auto t_1572 = js_add(idx(t_1570, t_1571), (x_1211 * f_1215)); setidx(t_1570, t_1571, t_1572); (void)0; });
({ V t_1573 = a_1207; auto t_1574 = 1; auto t_1575 = js_add(idx(t_1573, t_1574), (y_1212 * f_1215)); setidx(t_1573, t_1574, t_1575); (void)0; });
({ V t_1576 = a_1207; auto t_1577 = 2; auto t_1578 = js_add(idx(t_1576, t_1577), (z_1213 * f_1215)); setidx(t_1576, t_1577, t_1578); (void)0; });
({ V t_1579 = b_1208; auto t_1580 = 0; auto t_1581 = (num(idx(t_1579, t_1580)) - (x_1211 * f_1215)); setidx(t_1579, t_1580, val(t_1581)); (void)0; });
({ V t_1582 = b_1208; auto t_1583 = 1; auto t_1584 = (num(idx(t_1582, t_1583)) - (y_1212 * f_1215)); setidx(t_1582, t_1583, val(t_1584)); (void)0; });
({ V t_1585 = b_1208; auto t_1586 = 2; auto t_1587 = (num(idx(t_1585, t_1586)) - (z_1213 * f_1215)); setidx(t_1585, t_1586, val(t_1587)); (void)0; });
return UNDEF;
}
static V w208(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b208((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* tick, avatar-body.js:80 */
static V b209(V B_1216) {
V D_1217 = get(B_1216, W[768], &C[888]); (void)D_1217;
V M_1218 = get(B_1216, W[43], &C[889]); (void)M_1218;
({ V t_1527 = B_1216;  auto t_1529 = js_add(get(t_1527, W[201], &C[890]), (DT_1009 * num(get(B_1216, W[130], &C[891])))); set(t_1527, W[201], t_1529, &C[890]); (void)0; });
V t_1219 = get(B_1216, W[201], &C[892]); (void)t_1219;
V end_1220 = get(idx(get(M_1218, W[651], &C[893]), (js_len(get(M_1218, W[651], &C[894])) - (float)(1))), W[201], &C[895]); (void)end_1220;
if ((tru(get(M_1218, W[665], &C[896])) && ((num(t_1219) > num(end_1220))))) { t_1219 = js_add(idx(get(M_1218, W[665], &C[897]), 0), fmodf((num(t_1219) - num(idx(get(M_1218, W[665], &C[898]), 0))), (num(idx(get(M_1218, W[665], &C[899]), 1)) - num(idx(get(M_1218, W[665], &C[900]), 0))))); } else { if (tru(get(M_1218, W[652], &C[901]))) { if (((num(t_1219) > num(end_1220)))) { set(B_1216, W[201], val(({ auto t_1530 = fmodf(num(t_1219), num(end_1220)); t_1219 = val(t_1530); t_1530; })), &C[902]);
set(B_1216, W[795], val(1), &C[903]); } } else { if (((num(t_1219) > num(end_1220)))) { if ((tru(get(M_1218, W[674], &C[904])) && !tru(get(B_1216, W[674], &C[905])))) { set(B_1216, W[674], val(1), &C[906]);
set(B_1216, W[776], val(0), &C[907]);
set(B_1216, W[679], val(0), &C[908]); } else { if (!tru(get(B_1216, W[674], &C[909]))) { V N_1228 = get(B_1216, W[774], &C[910]); (void)N_1228;
if (tru(N_1228)) { V n_1229 = ((eq(S(js_typeof(N_1228)), S(W[796]))) ? js_call(N_1228, 0, nullptr) : N_1228); (void)n_1229;
set(B_1216, W[294], NUL_(), &C[911]);
set(B_1216, W[43], ({ auto t_1531 = get(n_1229, W[43], &C[912]); tru(t_1531) ? t_1531 : n_1229; }), &C[913]);
set(B_1216, W[774], (tru(get(n_1229, W[43], &C[914])) ? get(n_1229, W[797], &C[915]) : NUL_()), &C[916]);
set(B_1216, W[201], val(({ auto t_1532 = 0; t_1219 = val(t_1532); t_1532; })), &C[917]);
set(B_1216, W[770], val(1), &C[918]);
set(B_1216, W[799], get(B_1216, W[798], &C[919]), &C[920]);
set(B_1216, W[770], val(0), &C[921]);
set(B_1216, W[294], get(B_1216, W[798], &C[922]), &C[923]); } else { t_1219 = end_1220; } } } } } }
V A_1221 = b193(get(B_1216, W[43], &C[924]), num(t_1219), D_1217, N((float)((tru(get(B_1216, W[800], &C[925])) ? 2 : (tru(get(get(get(B_1216, W[767], &C[926]), W[340], &C[927]), W[305], &C[928])) ? 1 : 0))))); (void)A_1221;
V q_1222 = get(A_1221, W[764], &C[929]); (void)q_1222;
({ V t_1533 = get(B_1216, W[195], &C[935]);  auto t_1535 = js_add(get(t_1533, W[202], &C[930]), ((num(get(get(A_1221, W[765], &C[931]), W[202], &C[932])) - num(get(get(B_1216, W[195], &C[933]), W[202], &C[934]))) * 0.12f)); set(t_1533, W[202], t_1535, &C[930]); (void)0; });
({ V t_1536 = get(B_1216, W[195], &C[941]);  auto t_1538 = js_add(get(t_1536, W[102], &C[936]), ((num(get(get(A_1221, W[765], &C[937]), W[102], &C[938])) - num(get(get(B_1216, W[195], &C[939]), W[102], &C[940]))) * 0.16f)); set(t_1536, W[102], t_1538, &C[936]); (void)0; });
if ((((num(get(B_1216, W[770], &C[942])) < (float)(1))) && tru(get(B_1216, W[294], &C[943])))) { set(B_1216, W[770], val(mn((float)(1), num(js_add(get(B_1216, W[770], &C[944]), (DT_1009 / 0.28f))))), &C[945]);
float k_1230 = b177(num(get(B_1216, W[770], &C[946]))); (void)k_1230;
q_1222 = js_mcall(q_1222, W[245], M_map, 1, Vs({ js_fn(w210, Vs({ B_1216, val(k_1230) }), 2) })); }
if (!tru(get(B_1216, W[764], &C[950]))) { set(B_1216, W[764], js_mcall(q_1222, W[245], M_map, 1, Vs({ js_fn(w211, nullptr, 0) })), &C[951]);
set(B_1216, W[293], js_mcall(q_1222, W[245], M_map, 1, Vs({ js_fn(w212, nullptr, 0) })), &C[952]);
(void)b217(B_1216); }
V goal_1223 = ({ auto t_1540 = get(B_1216, W[798], &C[953]); tru(t_1540) ? t_1540 : q_1222; }); (void)goal_1223;
V p_1224 = get(B_1216, W[764], &C[954]); (void)p_1224;
V v_1225 = get(B_1216, W[293], &C[955]); (void)v_1225;
V old_1226 = js_mcall(p_1224, W[245], M_map, 1, Vs({ js_fn(w213, nullptr, 0) })); (void)old_1226;
float m_1227 = (float)(1); (void)m_1227;
if (tru(get(B_1216, W[674], &C[956]))) { m_1227 = (float)(0);
if (!tru(get(B_1216, W[769], &C[957]))) { ({ V t_1542 = B_1216;  auto t_1544 = js_add(get(t_1542, W[776], &C[958]), DT_1009); set(t_1542, W[776], t_1544, &C[958]); (void)0; });
if ((((num(get(B_1216, W[776], &C[959])) > 1.7f)) && !tru(get(B_1216, W[679], &C[960])))) { set(B_1216, W[679], val(0.001f), &C[961]); } }
if (tru(get(B_1216, W[679], &C[962]))) { if (tru(get(get(B_1216, W[43], &C[963]), W[674], &C[964]))) { set(B_1216, W[43], js_mcall(get(js_global("window"), W[754], &C[965]), W[751], M_none, 1, Vs({ S(W[655]) })), &C[966]);
set(B_1216, W[201], val(0), &C[967]); }
({ V t_1545 = B_1216;  auto t_1547 = js_add(get(t_1545, W[679], &C[968]), (DT_1009 / 1.1f)); set(t_1545, W[679], t_1547, &C[968]); (void)0; });
m_1227 = b177(b175(num(get(B_1216, W[679], &C[969])), (float)(0), (float)(1)));
m_1227 *= m_1227;
if (((num(get(B_1216, W[679], &C[970])) >= (float)(1)))) { set(B_1216, W[674], val(0), &C[971]);
set(B_1216, W[679], val(0), &C[972]);
m_1227 = (float)(1); }
({ V t_1548 = get(B_1216, W[195], &C[974]);  auto t_1550 = (num(get(t_1548, W[202], &C[973])) * 0.97f); set(t_1548, W[202], val(t_1550), &C[973]); (void)0; }); } else { ({ V t_1551 = get(B_1216, W[195], &C[979]);  auto t_1553 = js_add(get(t_1551, W[202], &C[975]), (((float)((tru(get(B_1216, W[769], &C[976])) ? 0 : 1)) - num(get(get(B_1216, W[195], &C[977]), W[202], &C[978]))) * 0.05f)); set(t_1551, W[202], t_1553, &C[975]); (void)0; }); }
if (tru(get(B_1216, W[769], &C[980]))) { ({ V t_1554 = get(B_1216, W[195], &C[984]);  auto t_1556 = js_add(get(t_1554, W[102], &C[981]), ((0.7f - num(get(get(B_1216, W[195], &C[982]), W[102], &C[983]))) * 0.1f)); set(t_1554, W[102], t_1556, &C[981]); (void)0; }); } }
{ int i_1235 = 0; (void)i_1235; for (; ((i_1235 < 16)); i_1235++) { float k_1236 = (num(idx(FIRM_1046, i_1235)) * m_1227); (void)k_1236;
float c_1237 = ((((float)(2) * 0.62f) * sqrtf(k_1236)) + (((float)(1) - m_1227) * 0.6f)); (void)c_1237;
{ int j_1238 = 0; (void)j_1238; for (; ((j_1238 < 3)); j_1238++) { float gv_1239 = (tru(get(B_1216, W[798], &C[985])) ? b175(((num(idx(idx(q_1222, i_1235), j_1238)) - num(idx(idx(goal_1223, i_1235), j_1238))) / DT_1009), (float)((-60)), (float)(60)) : (float)(0)); (void)gv_1239;
({ V t_1557 = idx(v_1225, i_1235); auto t_1558 = j_1238; auto t_1559 = js_add(idx(t_1557, t_1558), (((((num(idx(idx(q_1222, i_1235), j_1238)) - num(idx(idx(p_1224, i_1235), j_1238))) * k_1236) + ((((gv_1239 * 0.85f) * m_1227) - num(idx(idx(v_1225, i_1235), j_1238))) * c_1237)) - ((((float)(j_1238) == (float)(1))) ? ((float)(G_1008) * ((float)(1) - m_1227)) : (float)(0))) * DT_1009)); setidx(t_1557, t_1558, t_1559); (void)0; });
({ V t_1560 = idx(p_1224, i_1235); auto t_1561 = j_1238; auto t_1562 = js_add(idx(t_1560, t_1561), (num(idx(idx(v_1225, i_1235), j_1238)) * DT_1009)); setidx(t_1560, t_1561, t_1562); (void)0; }); } } } }
if (tru(get(B_1216, W[769], &C[986]))) { V h_1240 = get(B_1216, W[769], &C[987]); (void)h_1240;
V a_1241 = idx(p_1224, get(h_1240, W[791], &C[988])); (void)a_1241;
{ int j_1242 = 0; (void)j_1242; for (; ((j_1242 < 3)); j_1242++) { ({ V t_1563 = a_1241; auto t_1564 = j_1242; auto t_1565 = js_add(idx(t_1563, t_1564), ((num(idx(get(h_1240, W[654], &C[989]), j_1242)) - num(idx(a_1241, j_1242))) * 0.35f)); setidx(t_1563, t_1564, t_1565); (void)0; }); } } }
{ int n_1243 = (tru(get(B_1216, W[674], &C[990])) ? 8 : 3); (void)n_1243; for (; tru(n_1243--); ) { { V l_1566 = get(B_1216, W[778], &C[991]); if (l_1566.t != T_OBJ || l_1566.o->kind != K_ARR) js_bad("for of"); else for (int i_1567 = 0; i_1567 < l_1566.o->n; i_1567++) { V t_1568 = l_1566.o->v[i_1567]; V a_1244 = idx(t_1568, 0); (void)a_1244; V b_1245 = idx(t_1568, 1); (void)b_1245; V l_1246 = idx(t_1568, 2); (void)l_1246; { (void)b208(idx(p_1224, a_1244), idx(p_1224, b_1245), num(l_1246), N((float)(1))); } } }
if (tru(get(B_1216, W[674], &C[992]))) { { V l_1588 = get(B_1216, W[28], &C[993]); if (l_1588.t != T_OBJ || l_1588.o->kind != K_ARR) js_bad("for of"); else for (int i_1589 = 0; i_1589 < l_1588.o->n; i_1589++) { V t_1590 = l_1588.o->v[i_1589]; V a_1247 = idx(t_1590, 0); (void)a_1247; V b_1248 = idx(t_1590, 1); (void)b_1248; V l_1249 = idx(t_1590, 2); (void)l_1249; { (void)b208(idx(p_1224, a_1247), idx(p_1224, b_1248), num(l_1249), N((float)(0))); } } } }
{ int i_1250 = 0; (void)i_1250; for (; ((i_1250 < 15)); i_1250++) { float r_1251 = (num(b189(N((float)(i_1250)), D_1217)) * (tru(get(B_1216, W[674], &C[994])) ? (float)(1) : 0.96f)); (void)r_1251;
if (((num(idx(idx(p_1224, i_1250), 1)) < r_1251))) { setidx(idx(p_1224, i_1250), 1, val(r_1251)); } } }
if (tru(get(B_1216, W[674], &C[995]))) { { int i_1252 = 0; (void)i_1252; for (; ((i_1252 < 16)); i_1252++) { setidx(idx(p_1224, i_1252), 0, val(b175(num(idx(idx(p_1224, i_1252), 0)), (-3.4f), 3.4f)));
setidx(idx(p_1224, i_1252), 2, val(b175(num(idx(idx(p_1224, i_1252), 2)), (-1.6f), 1.6f))); } } } } }
{ int i_1253 = 0; (void)i_1253; for (; ((i_1253 < 16)); i_1253++) { bool down_1254 = (num(idx(idx(p_1224, i_1253), 1)) <= (num(b189(N((float)(i_1253)), D_1217)) * 1.01f)); (void)down_1254;
{ int j_1255 = 0; (void)j_1255; for (; ((j_1255 < 3)); j_1255++) { setidx(idx(v_1225, i_1253), j_1255, val((((num(idx(idx(p_1224, i_1253), j_1255)) - num(idx(idx(old_1226, i_1253), j_1255))) / DT_1009) * (((tru(get(B_1216, W[674], &C[996])) && (down_1254)) && (((float)(j_1255) != (float)(1)))) ? 0.9f : (float)(1))))); } } } }
set(B_1216, W[798], q_1222, &C[997]);
(void)b225(B_1216, UNDEF);
return UNDEF;
}
static V w209(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b209((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:73 */
static V b206(V *E, V dt_1206) {
set(E[0], W[236], val(mn(0.05f, num(js_add(get(E[0], W[236], &C[884]), dt_1206)))), &C[885]);
while (((num(get(E[0], W[236], &C[886])) >= DT_1009))) { ({ V t_1524 = E[0];  auto t_1526 = (num(get(t_1524, W[236], &C[887])) - DT_1009); set(t_1524, W[236], val(t_1526), &C[887]); (void)0; });
(void)b209(E[0]); }
return UNDEF;
}
static V w206(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b206(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:74 */
static V b207(V *E) {
return b214(get(E[0], W[764], &C[999]), get(E[0], W[768], &C[1000]));
}
static V w207(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b207(E)); }
/* make, avatar-body.js:64 */
static V b196(V av_1184) {
V B_1185 = js_objlit(KT[253], Vs({ av_1184, b185(av_1184), NUL_(), NUL_(), NUL_(), N((float)(0)), N((float)(1)), N((float)(0)), NUL_(), NUL_(), N((float)(1)), js_objlit(KT[252], Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(nullptr, 0), NUL_(), N((float)(0)), NUL_(), NUL_(), N((float)(0)), N((float)(0)), N((float)(0)), NUL_() }), 21); (void)B_1185;
set(B_1185, W[780], js_fn(w197, Vs({ B_1185 }), 1), &C[717]);
set(B_1185, W[781], js_fn(w198, Vs({ B_1185 }), 1), &C[730]);
set(B_1185, W[779], js_fn(w200, Vs({ B_1185 }), 1), &C[863]);
set(B_1185, W[778], b194(get(B_1185, W[768], &C[864])), &C[865]);
set(B_1185, W[28], b195(get(B_1185, W[768], &C[866])), &C[867]);
set(B_1185, W[792], js_fn(w203, Vs({ B_1185 }), 1), &C[873]);
set(B_1185, W[793], js_fn(w204, Vs({ B_1185 }), 1), &C[879]);
set(B_1185, W[794], js_fn(w205, Vs({ B_1185 }), 1), &C[883]);
set(B_1185, W[161], js_fn(w206, Vs({ B_1185 }), 1), &C[998]);
set(B_1185, W[801], js_fn(w207, Vs({ B_1185 }), 1), &C[1001]);
(void)js_mcall(B_1185, W[779], M_none, 0, nullptr);
return B_1185;
return UNDEF;
}
static V w196(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b196((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-body.js:166 */
static V b227(V *E) {
V F_1405 = b214(get(E[0], W[764], &C[1010]), get(E[0], W[768], &C[1011])); (void)F_1405;
(void)b225(E[1], F_1405);
(void)b225(E[1], F_1405);
return UNDEF;
}
static V w227(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b227(E)); }
/* a function, avatar-body.js:166 */
static V b228(V *E) {
return b214(get(E[0], W[764], &C[1013]), get(E[0], W[768], &C[1014]));
}
static V w228(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b228(E)); }
/* twin, avatar-body.js:166 */
static V b226(V B_1399, V av_1400) {
V T_1401 = ({ V t_1591 = js_objlit(nullptr, nullptr, 0); js_assign(t_1591, B_1399); js_put(t_1591, W[767], av_1400); js_put(t_1591, W[768], ({ V t_1592 = js_objlit(nullptr, nullptr, 0); js_assign(t_1592, get(B_1399, W[768], &C[1002])); t_1592; })); js_put(t_1591, W[771], js_arr(nullptr, 0)); js_put(t_1591, W[772], NUL_()); t_1591; }); (void)T_1401;
V H_1402 = js_mcall(get(js_global("window"), W[623], &C[1003]), W[782], M_none, 2, Vs({ av_1400, b185(av_1400) })); (void)H_1402;
set(T_1401, W[771], get(H_1402, W[771], &C[1004]), &C[1005]);
set(T_1401, W[772], get(H_1402, W[772], &C[1006]), &C[1007]);
V F0_1403 = b214(get(B_1399, W[764], &C[1008]), get(B_1399, W[768], &C[1009])); (void)F0_1403;
{ int i_1404 = 0; (void)i_1404; for (; ((i_1404 < 50)); i_1404++) { (void)b225(T_1401, F0_1403); } }
set(T_1401, W[161], js_fn(w227, Vs({ B_1399, T_1401 }), 2), &C[1012]);
set(T_1401, W[801], js_fn(w228, Vs({ B_1399 }), 1), &C[1015]);
return T_1401;
return UNDEF;
}
static V w226(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b226((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-body.js:167 */
static V b230() {
return js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
}
static V w230(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b230()); }
/* still, avatar-body.js:167 */
static V b229(V av_1406, V move_1407, float t_1408, V show_1409) {
if (move_1407.t == T_UNDEF) move_1407 = S(W[655]); if (show_1409.t == T_UNDEF) show_1409 = B(false); V B_1410 = b196(av_1406); (void)B_1410;
set(B_1410, W[43], js_mcall(get(js_global("window"), W[754], &C[1016]), W[751], M_none, 1, Vs({ move_1407 })), &C[1017]);
set(B_1410, W[764], get(b193(get(B_1410, W[43], &C[1018]), t_1408, get(B_1410, W[768], &C[1019]), N((float)((tru(show_1409) ? 2 : (tru(get(get(av_1406, W[340], &C[1020]), W[305], &C[1021])) ? 1 : 0))))), W[764], &C[1022]), &C[1023]);
set(B_1410, W[293], js_mcall(get(B_1410, W[764], &C[1024]), W[245], M_map, 1, Vs({ js_fn(w230, nullptr, 0) })), &C[1025]);
V F_1411 = b214(get(B_1410, W[764], &C[1026]), get(B_1410, W[768], &C[1027])); (void)F_1411;
{ int i_1412 = 0; (void)i_1412; for (; ((i_1412 < 90)); i_1412++) { (void)b225(B_1410, F_1411); } }
return B_1410;
return UNDEF;
}
static V w229(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b229((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : (float)(0)), (n > 3 ? A[3] : UNDEF))); }
/* mid, avatar-body.js:8 */
static V b184(V a_1087, V b_1088) {
return js_arr(Vs({ N((num(js_add(idx(a_1087, 0), idx(b_1088, 0))) / (float)(2))), N((num(js_add(idx(a_1087, 1), idx(b_1088, 1))) / (float)(2))), N((num(js_add(idx(a_1087, 2), idx(b_1088, 2))) / (float)(2))) }), 3);
}
static V w184(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b184((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* total, avatar-body.js:18 */
static V b186(V D_1097) {
return js_add(js_add(js_add(js_add(get(D_1097, W[761], &C[1028]), get(D_1097, W[756], &C[1029])), get(D_1097, W[757], &C[1030])), get(D_1097, W[184], &C[1031])), ((float)(2) * num(get(D_1097, W[461], &C[1032]))));
}
static V w186(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b186((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-body.js */
static void s231(void) {
sizes_1036 = js_fn(w185, nullptr, 0); bend_1038 = js_fn(w187, nullptr, 0); place_1039 = js_fn(w188, nullptr, 0); between_1042 = js_fn(w191, nullptr, 0); at_1043 = js_fn(w193, nullptr, 0); make_1047 = js_fn(w196, nullptr, 0); pull_1048 = js_fn(w208, nullptr, 0); tick_1049 = js_fn(w209, nullptr, 0); frames_1050 = js_fn(w214, nullptr, 0); speeds_1060 = js_fn(w220, nullptr, 0); balloon_1061 = js_fn(w221, nullptr, 0); string_1062 = js_fn(w222, nullptr, 0); skirt_1063 = js_fn(w224, nullptr, 0); hangs_1064 = js_fn(w225, nullptr, 0); twin_1065 = js_fn(w226, nullptr, 0); still_1066 = js_fn(w229, nullptr, 0); 
PI_1006 = 3.14159265f;
TAU_1007 = ((float)(2) * PI_1006);
G_1008 = 36;
DT_1009 = ((float)(1) / (float)(120));
cl_1010 = js_fn(w175, nullptr, 0);
mix_1011 = js_fn(w176, nullptr, 0);
soft_1012 = js_fn(w177, nullptr, 0);
add_1013 = js_fn(w178, nullptr, 0);
sub_1014 = js_fn(w179, nullptr, 0);
dot_1015 = js_fn(w180, nullptr, 0);
len_1016 = js_fn(w181, nullptr, 0);
unit_1017 = js_fn(w182, nullptr, 0);
cross_1018 = js_fn(w183, nullptr, 0);
mid_1019 = js_fn(w184, nullptr, 0);
V t_1593 = js_mcall(js_newarr(N((float)(16))), W[651], M_keys, 0, nullptr); HIP_1020 = idx(t_1593, 0); CHEST_1021 = idx(t_1593, 1); HEAD_1022 = idx(t_1593, 2); SL_1023 = idx(t_1593, 3); SR_1024 = idx(t_1593, 4); EL_1025 = idx(t_1593, 5); ER_1026 = idx(t_1593, 6); HL_1027 = idx(t_1593, 7); HR_1028 = idx(t_1593, 8); PL_1029 = idx(t_1593, 9); PR_1030 = idx(t_1593, 10); KL_1031 = idx(t_1593, 11); KR_1032 = idx(t_1593, 12); FL_1033 = idx(t_1593, 13); FR_1034 = idx(t_1593, 14); NOSE_1035 = idx(t_1593, 15);

total_1037 = js_fn(w186, nullptr, 0);


rest_1040 = js_fn(w189, nullptr, 0);
heart_1041 = js_fn(w190, nullptr, 0);


BONES_1044 = js_fn(w194, nullptr, 0);
APART_1045 = js_fn(w195, nullptr, 0);
FIRM_1046 = js_arr(Vs({ N((float)(1100)), N((float)(1100)), N((float)(1000)), N((float)(1000)), N((float)(1000)), N((float)(760)), N((float)(760)), N((float)(620)), N((float)(620)), N((float)(1200)), N((float)(1200)), N((float)(1100)), N((float)(1100)), N((float)(1500)), N((float)(1500)), N((float)(1000)) }), 16);




out_1051 = js_fn(w216, nullptr, 0);
settle_1052 = js_fn(w217, nullptr, 0);
put_1053 = js_fn(w218, nullptr, 0);
copy_1054 = js_fn(w219, nullptr, 0);
ROOT_1055 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAY_1056 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
IDEAL_1057 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
WAS_1058 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);
SPOT_1059 = js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3);







set(js_global("window"), W[831], js_objlit(KT[260], Vs({ make_1047, twin_1065, still_1066, place_1039, at_1043, sizes_1036, total_1037, frames_1050, out_1051, add_1013, sub_1014, dot_1015, unit_1017, len_1016, mid_1019, mix_1011, cl_1010, soft_1012, cross_1018, js_objlit(KT[259], Vs({ HIP_1020, CHEST_1021, HEAD_1022, SL_1023, SR_1024, EL_1025, ER_1026, HL_1027, HR_1028, PL_1029, PR_1030, KL_1031, KR_1032, FL_1033, FR_1034, NOSE_1035 }), 16) }), 20), &C[1033]);

}
/* line, avatar-draw.js:12 */
static V b243(V p_1709, V w_1710, V c_1711, V close_1712) {
if (((js_len(p_1709) < (float)(1)))) { return UNDEF; }
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ idx(idx(p_1709, 0), 0), idx(idx(p_1709, 0), 1) }));
if (((js_len(p_1709) == (float)(1)))) { (void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ js_add(idx(idx(p_1709, 0), 0), 0.01f), idx(idx(p_1709, 0), 1) })); }
{ int i_1713 = 1; (void)i_1713; for (; (((float)(i_1713) < js_len(p_1709))); i_1713++) { (void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ idx(idx(p_1709, i_1713), 0), idx(idx(p_1709, i_1713), 1) })); } }
if (tru(close_1712)) { (void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr); }
set(g_1618, W[212], w_1710, &C[1034]);
set(g_1618, W[214], c_1711, &C[1035]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr);
return UNDEF;
}
static V w243(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b243((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* area, avatar-draw.js:13 */
static V b244(V p_1714, V c_1715, V round_1716) {
if (round_1716.t == T_UNDEF) round_1716 = N((float)(0)); if (((js_len(p_1714) < (float)(3)))) { return UNDEF; }
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ idx(idx(p_1714, 0), 0), idx(idx(p_1714, 0), 1) }));
{ int i_1717 = 1; (void)i_1717; for (; (((float)(i_1717) < js_len(p_1714))); i_1717++) { (void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ idx(idx(p_1714, i_1717), 0), idx(idx(p_1714, i_1717), 1) })); } }
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], c_1715, &C[1036]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
if (tru(round_1716)) { set(g_1618, W[212], round_1716, &C[1037]);
set(g_1618, W[214], c_1715, &C[1038]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w244(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b244((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ball, avatar-draw.js:14 */
static V b245(V x_1718, V y_1719, V r_1720, V c_1721) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[207], M_arc, 5, Vs({ x_1718, y_1719, N(mx((float)(0), num(r_1720))), N((float)(0)), N(TAU_1606) }));
set(g_1618, W[213], c_1721, &C[1039]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w245(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b245((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* oval, avatar-draw.js:15 */
static V b246(V x_1722, V y_1723, V a_1724, V b_1725, V turn_1726, V c_1727) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[832], M_ellipse, 7, Vs({ x_1722, y_1723, N(mx((float)(0), num(a_1724))), N(mx((float)(0), num(b_1725))), turn_1726, N((float)(0)), N(TAU_1606) }));
set(g_1618, W[213], c_1727, &C[1040]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w246(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b246((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* turn, avatar-draw.js:22 */
static V b254(V *E, V v_1788) {
return js_arr(Vs({ N(((num(idx(v_1788, 0)) * num(E[0])) - (num(idx(v_1788, 1)) * num(E[1])))), N(((num(idx(v_1788, 0)) * num(E[1])) + (num(idx(v_1788, 1)) * num(E[0])))), idx(v_1788, 2) }), 3);
}
static V w254(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b254(E, (n > 0 ? A[0] : UNDEF))); }
/* at, avatar-draw.js:11 */
static V b242(V p_1708) {
return js_arr(Vs({ js_add(ox_1620, (num(idx(p_1708, 0)) * num(S_1619))), N((num(oy_1621) - ((num(idx(p_1708, 1)) - (num(idx(p_1708, 2)) * 0.16f)) * num(S_1619)))) }), 2);
}
static V w242(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b242((n > 0 ? A[0] : UNDEF))); }
/* put, avatar-draw.js:24 */
static V b255(V *E, float x_1789, float y_1790) {
x_1789 *= (num(E[0]) * (((y_1790 < (float)(0))) ? ((float)(1) - (((num(E[1]) * y_1790) * y_1790) * (((num(E[1]) < (float)(0))) ? (mx((float)(0), (1.15f + y_1790)) * (float)(2)) : (float)(1)))) : (float)(1)));
y_1790 *= num(E[2]);
return js_arr(Vs({ js_add(idx(E[3], 0), (((x_1789 * num(E[4])) + (y_1790 * num(E[5]))) * num(E[6]))), N((num(idx(E[3], 1)) - ((((-x_1789) * num(E[5])) + (y_1790 * num(E[4]))) * num(E[6])))) }), 2);
return UNDEF;
}
static V w255(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b255(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* see, avatar-draw.js:25 */
static V b256(V *E, float x_1791, float y_1792, float z_1793) {
return js_arr(Vs({ N((((num(idx(E[0], 0)) * x_1791) + (num(idx(E[1], 0)) * y_1792)) + (num(idx(E[2], 0)) * z_1793))), N((((num(idx(E[0], 1)) * x_1791) + (num(idx(E[1], 1)) * y_1792)) + (num(idx(E[2], 1)) * z_1793))), N((((num(idx(E[0], 2)) * x_1791) + (num(idx(E[1], 2)) * y_1792)) + (num(idx(E[2], 2)) * z_1793))) }), 3);
}
static V w256(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b256(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN))); }
/* pt, avatar-draw.js:25 */
static V b257(V *E, V x_1794, V y_1795, V z_1796) {
V q_1797 = js_call(E[0], 3, Vs({ x_1794, y_1795, z_1796 })); (void)q_1797;
V o_1798 = js_call(E[1], 2, Vs({ idx(q_1797, 0), idx(q_1797, 1) })); (void)o_1798;
(void)js_mcall(o_1798, W[219], M_push, 1, Vs({ idx(q_1797, 2) }));
return o_1798;
return UNDEF;
}
static V w257(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b257(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* headOf, avatar-draw.js:21 */
static V b253(V B_1767) {
V F_1768 = get(js_mcall(B_1767, W[801], M_none, 0, nullptr), W[461], &C[1041]); (void)F_1768;
float up_1769 = hyp(num(idx(get(F_1768, W[783], &C[1042]), 0)), num(idx(get(F_1768, W[783], &C[1043]), 1))); (void)up_1769;
int s_1770 = ((((num(idx(get(F_1768, W[785], &C[1044]), 2)) < (float)(0))) && ((up_1769 < 0.35f))) ? (-1) : 1); (void)s_1770;
float a_1771 = (((up_1769 > 0.35f)) ? atan2f(num(idx(get(F_1768, W[783], &C[1045]), 0)), num(idx(get(F_1768, W[783], &C[1046]), 1))) : atan2f(((-num(idx(get(F_1768, W[92], &C[1047]), 1))) * (float)(s_1770)), (num(idx(get(F_1768, W[92], &C[1048]), 0)) * (float)(s_1770)))); (void)a_1771;
float ca_1772 = cosf(a_1771); (void)ca_1772;
float sa_1773 = sinf(a_1771); (void)sa_1773;
V turn_1774 = js_fn(w254, Vs({ val(ca_1772), val(sa_1773) }), 2); (void)turn_1774;
V r_1775 = js_call(turn_1774, 1, Vs({ get(F_1768, W[92], &C[1049]) })); (void)r_1775;
V u_1776 = js_call(turn_1774, 1, Vs({ get(F_1768, W[783], &C[1050]) })); (void)u_1776;
V f_1777 = js_call(turn_1774, 1, Vs({ get(F_1768, W[785], &C[1051]) })); (void)f_1777;
V c_1778 = b242(get(F_1768, W[306], &C[1052])); (void)c_1778;
float K_1779 = (num(S_1619) * num(get(get(B_1767, W[768], &C[1053]), W[461], &C[1054]))); (void)K_1779;
V t_2880 = idx(TALL_1617, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_1767, W[767], &C[1055]), S(W[195]) }))); V W_1780 = idx(t_2880, 0); (void)W_1780; V T_1781 = idx(t_2880, 1); (void)T_1781; V J_1782 = idx(t_2880, 2); (void)J_1782;
V wide_1783 = js_call(mix_1603, 3, Vs({ N((float)(1)), W_1780, N(fabsf(num(idx(r_1775, 0)))) })); (void)wide_1783;
V tall_1784 = js_call(mix_1603, 3, Vs({ N((float)(1)), T_1781, N(mx((float)(0), num(idx(u_1776, 1)))) })); (void)tall_1784;
V put_1785 = js_fn(w255, Vs({ wide_1783, J_1782, tall_1784, c_1778, val(ca_1772), val(sa_1773), val(K_1779) }), 7); (void)put_1785;
V see_1786 = js_fn(w256, Vs({ r_1775, u_1776, f_1777 }), 3); (void)see_1786;
V pt_1787 = js_fn(w257, Vs({ see_1786, put_1785 }), 2); (void)pt_1787;
return js_objlit(KT[261], Vs({ N(a_1771), r_1775, u_1776, f_1777, c_1778, N(K_1779), put_1785, see_1786, pt_1787, wide_1783, get(B_1767, W[768], &C[1056]), B((num(idx(f_1777, 2)) < (-0.12f))) }), 12);
return UNDEF;
}
static V w253(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b253((n > 0 ? A[0] : UNDEF))); }
/* on, avatar-draw.js:29 */
static V b258(V H_1799, V x_1800, V y_1801, float size_1802, V fn_1803, V z_1804) {
V w_1805 = ((eq(z_1804, UNDEF)) ? N(sqrtf((((float)(1) - ((0.36f * num(x_1800)) * num(x_1800))) - ((0.36f * num(y_1801)) * num(y_1801))))) : z_1804); (void)w_1805;
V n_1806 = idx(js_mcall(H_1799, W[836], M_none, 3, Vs({ N((num(x_1800) * 0.85f)), N((num(y_1801) * 0.5f)), N(0.75f) })), 2); (void)n_1806;
if (((num(n_1806) < 0.1f))) { return UNDEF; }
V c_1807 = js_mcall(H_1799, W[837], M_none, 3, Vs({ x_1800, y_1801, w_1805 })); (void)c_1807;
V sx_1808 = js_call(cl_1604, 3, Vs({ N((num(idx(get(H_1799, W[92], &C[1057]), 0)) - ((0.45f * num(x_1800)) * num(idx(get(H_1799, W[785], &C[1058]), 0))))), N(0.12f), N(1.05f) })); (void)sx_1808;
V sy_1809 = js_call(cl_1604, 3, Vs({ idx(get(H_1799, W[783], &C[1059]), 1), N(0.25f), N((float)(1)) })); (void)sy_1809;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(c_1807, 0), idx(c_1807, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ get(H_1799, W[833], &C[1060]) }));
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ N(((num(sx_1808) * size_1802) * num(get(H_1799, W[834], &C[1061])))), N(((num(sy_1809) * size_1802) * num(get(H_1799, W[834], &C[1062])))) }));
(void)js_call(fn_1803, 0, nullptr);
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w258(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b258((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-draw.js:36 */
static V b260(V *E, V q_1834) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ N((num(idx(q_1834, 0)) * 1.01f)), N((num(idx(q_1834, 1)) * 1.01f)) }));
}
static V w260(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b260(E, (n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:38 */
static V b261(V q_1836) {
float l_1837 = ({ auto t_2881 = hyp(num(idx(q_1836, 0)), num(idx(q_1836, 1))); tru(t_2881) ? t_2881 : (float)(1); }); (void)l_1837;
return js_arr(Vs({ N((num(idx(q_1836, 0)) / l_1837)), N((num(idx(q_1836, 1)) / l_1837)) }), 2);
return UNDEF;
}
static V w261(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b261((n > 0 ? A[0] : UNDEF))); }
/* norm, avatar-draw.js:39 */
static float b262(V *E, float a_1838) {
a_1838 -= num(E[0]);
while (((a_1838 > PI_1605))) { a_1838 -= TAU_1606; }
while (((a_1838 <= (-PI_1605)))) { a_1838 += TAU_1606; }
return a_1838;
return 0;
}
static V w262(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b262(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:39 */
static V b263(V *E, V q_1839) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ N((num(idx(q_1839, 0)) * 1.01f)), N((num(idx(q_1839, 1)) * 1.01f)) }));
}
static V w263(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b263(E, (n > 0 ? A[0] : UNDEF))); }
/* cap, avatar-draw.js:34 */
static V b259(V H_1810, V height_1811, float fat_1812, V c_1813, V under_1814) {
int N_1815 = 48; (void)N_1815;
V p_1816 = js_arr(nullptr, 0); (void)p_1816;
int hid_1817 = 0; (void)hid_1817;
{ int i_1829 = 0; (void)i_1829; for (; ((i_1829 < N_1815)); i_1829++) { float a_1830 = (((float)(i_1829) / (float)(N_1815)) * TAU_1606); (void)a_1830;
V y_1831 = js_call(height_1811, 1, Vs({ N((((a_1830 > PI_1605)) ? (a_1830 - TAU_1606) : a_1830)) })); (void)y_1831;
float k_1832 = sqrtf(mx((float)(0), ((float)(1) - (num(y_1831) * num(y_1831))))); (void)k_1832;
V q_1833 = js_mcall(H_1810, W[836], M_none, 3, Vs({ N((sinf(a_1830) * k_1832)), y_1831, N((cosf(a_1830) * k_1832)) })); (void)q_1833;
if (((fabsf(num(y_1831)) > 0.985f))) { setidx(q_1833, 2, val((-1))); }
(void)js_mcall(p_1816, W[219], M_push, 1, Vs({ q_1833 }));
if (((fabsf(num(idx(q_1833, 2))) < 1e-9f))) { setidx(q_1833, 2, val(0)); }
if (((num(idx(q_1833, 2)) < (float)(0)))) { (void)hid_1817++; } } }
if ((((float)(hid_1817) == (float)(N_1815)))) { return UNDEF; }
if (!tru(hid_1817)) { return b244(js_mcall(p_1816, W[245], M_map, 1, Vs({ js_fn(w260, Vs({ H_1810 }), 1) })), c_1813, UNDEF); }
int i0_1818 = 0; (void)i0_1818;
while (!(((num(idx(idx(p_1816, (((i0_1818 + N_1815) - 1) % N_1815)), 2)) < (float)(0))) && ((num(idx(idx(p_1816, i0_1818), 2)) >= (float)(0))))) { (void)i0_1818++; }
V seen_1819 = js_arr(nullptr, 0); (void)seen_1819;
{ int i_1835 = 0; (void)i_1835; for (; (((i_1835 < N_1815)) && ((num(idx(idx(p_1816, ((i0_1818 + i_1835) % N_1815)), 2)) >= (float)(0)))); i_1835++) { (void)js_mcall(seen_1819, W[219], M_push, 1, Vs({ idx(p_1816, ((i0_1818 + i_1835) % N_1815)) })); } }
V rim_1820 = js_fn(w261, nullptr, 0); (void)rim_1820;
V A_1821 = js_call(rim_1820, 1, Vs({ idx(seen_1819, 0) })); (void)A_1821;
V Z_1822 = js_call(rim_1820, 1, Vs({ idx(seen_1819, (js_len(seen_1819) - (float)(1))) })); (void)Z_1822;
float way_1823 = (tru(under_1814) ? ((-PI_1605) / (float)(2)) : (PI_1605 / (float)(2))); (void)way_1823;
V a0_1824 = val(atan2f(num(idx(Z_1822, 1)), num(idx(Z_1822, 0)))); (void)a0_1824;
V a1_1825 = val(atan2f(num(idx(A_1821, 1)), num(idx(A_1821, 0)))); (void)a1_1825;
V norm_1826 = js_fn(w262, Vs({ val(way_1823) }), 1); (void)norm_1826;
a0_1824 = js_call(norm_1826, 1, Vs({ a0_1824 }));
a1_1825 = js_call(norm_1826, 1, Vs({ a1_1825 }));
V o_1827 = js_mcall(seen_1819, W[245], M_map, 1, Vs({ js_fn(w263, Vs({ H_1810 }), 1) })); (void)o_1827;
int n_1828 = 26; (void)n_1828;
{ int i_1840 = 0; (void)i_1840; for (; ((i_1840 <= n_1828)); i_1840++) { float t_1841 = ((float)(i_1840) / (float)(n_1828)); (void)t_1841;
V a_1842 = js_add(js_call(mix_1603, 3, Vs({ a0_1824, a1_1825, N(t_1841) })), way_1823); (void)a_1842;
float k_1843 = (1.01f + ((fat_1812 - (float)(1)) * mn(mn((float)(1), ((float)(5) * t_1841)), ((float)(5) * ((float)(1) - t_1841))))); (void)k_1843;
(void)js_mcall(o_1827, W[219], M_push, 1, Vs({ js_mcall(H_1810, W[835], M_none, 2, Vs({ N((cosf(num(a_1842)) * k_1843)), N((sinf(num(a_1842)) * k_1843)) })) })); } }
(void)b244(o_1827, c_1813, UNDEF);
return UNDEF;
}
static V w259(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b259((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b265(V *E, V p_2882) {
V y_1850 = idx(p_2882, 0); (void)y_1850; V r_1851 = idx(p_2882, 1); (void)r_1851; return js_objlit(KT[262], Vs({ N((float)(0)), N((num(idx(get(E[0], W[783], &C[1063]), 1)) * num(y_1850))), r_1851, N((num(r_1851) * fabsf(num(idx(get(E[0], W[783], &C[1064]), 2))))) }), 4);
}
static V w265(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b265(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:44 */
static V b266(V __1852, V i_1853) {
return i_1853;
}
static V w266(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b266((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* el, avatar-draw.js:45 */
static V b267(V *E, V e_1854) {
V o_1855 = js_arr(nullptr, 0); (void)o_1855;
{ int i_1856 = 0; (void)i_1856; for (; ((i_1856 < 24)); i_1856++) { float a_1857 = (((float)(i_1856) / (float)(24)) * TAU_1606); (void)a_1857;
(void)js_mcall(o_1855, W[219], M_push, 1, Vs({ js_mcall(E[0], W[835], M_none, 2, Vs({ js_add(get(e_1854, W[275], &C[1066]), (cosf(a_1857) * num(get(e_1854, W[833], &C[1067])))), N((mx((-0.4f), num(get(e_1854, W[79], &C[1068]))) + (sinf(a_1857) * num(get(e_1854, W[640], &C[1069]))))) })) })); } }
return o_1855;
return UNDEF;
}
static V w267(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b267(E, (n > 0 ? A[0] : UNDEF))); }
/* rings, avatar-draw.js:43 */
static V b264(V H_1844, V list_1845, V c_1846) {
V E_1847 = js_mcall(list_1845, W[245], M_map, 1, Vs({ js_fn(w265, Vs({ H_1844 }), 1) })); (void)E_1847;
V order_1848 = js_mcall(E_1847, W[245], M_map, 1, Vs({ js_fn(w266, nullptr, 0) })); (void)order_1848;
if (((num(idx(get(H_1844, W[783], &C[1065]), 2)) < (float)(0)))) { (void)js_mcall(order_1848, W[247], M_reverse, 0, nullptr); }
V el_1849 = js_fn(w267, Vs({ H_1844 }), 1); (void)el_1849;
{ int j_1858 = 0; (void)j_1858; for (; (((float)(j_1858) < js_len(order_1848))); j_1858++) { V e_1859 = idx(E_1847, idx(order_1848, j_1858)); (void)e_1859;
(void)b244(js_call(el_1849, 1, Vs({ e_1859 })), c_1846, N((float)(1)));
if (tru(j_1858)) { V d_1860 = idx(E_1847, idx(order_1848, (j_1858 - 1))); (void)d_1860;
(void)b244(js_arr(Vs({ js_mcall(H_1844, W[835], M_none, 2, Vs({ N((-num(get(d_1860, W[833], &C[1070])))), get(d_1860, W[79], &C[1071]) })), js_mcall(H_1844, W[835], M_none, 2, Vs({ get(d_1860, W[833], &C[1072]), get(d_1860, W[79], &C[1073]) })), js_mcall(H_1844, W[835], M_none, 2, Vs({ get(e_1859, W[833], &C[1074]), get(e_1859, W[79], &C[1075]) })), js_mcall(H_1844, W[835], M_none, 2, Vs({ N((-num(get(e_1859, W[833], &C[1076])))), get(e_1859, W[79], &C[1077]) })) }), 4), c_1846, N((float)(1))); } } }
return UNDEF;
}
static V w264(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b264((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* long, avatar-draw.js:65 */
static V b277(float v_1890) {
return (((v_1890 < 0.5f)) ? js_call(mix_1603, 3, Vs({ N(0.45f), N((float)(1)), N((v_1890 * (float)(2))) })) : js_call(mix_1603, 3, Vs({ N((float)(1)), N((float)(2)), N(((v_1890 * (float)(2)) - (float)(1))) })));
}
static V w277(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b277((n > 0 ? num(A[0]) : NAN))); }
/* big, avatar-draw.js:65 */
static V b278(float v_1891) {
return (((v_1891 < 0.5f)) ? js_call(mix_1603, 3, Vs({ N(0.6f), N((float)(1)), N((v_1891 * (float)(2))) })) : js_call(mix_1603, 3, Vs({ N((float)(1)), N(1.6f), N(((v_1891 * (float)(2)) - (float)(1))) })));
}
static V w278(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b278((n > 0 ? num(A[0]) : NAN))); }
/* lock, avatar-draw.js:69 */
static V b280(V *E, V at_1905, V n_1906, float step_1907, float w_1908, V more_1909) {
return js_mcall(E[0], W[219], M_push, 1, Vs({ ({ V t_2883 = js_objlit(nullptr, nullptr, 0); js_put(t_2883, W[249], S(W[461])); js_put(t_2883, W[90], at_1905); js_put(t_2883, W[292], n_1906); js_put(t_2883, W[161], N((step_1907 * num(E[1])))); js_put(t_2883, W[787], N(2.4f)); js_put(t_2883, W[85], N((w_1908 * num(E[1])))); js_put(t_2883, W[169], S(W[159])); js_assign(t_2883, more_1909); t_2883; }) }));
}
static V w280(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b280(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* around, avatar-draw.js:70 */
static V b281(V a_1910, V y_1911, float r_1912) {
if (y_1911.t == T_UNDEF) y_1911 = N(0.05f); return js_arr(Vs({ N((sinf(num(a_1910)) * r_1912)), y_1911, N((cosf(num(a_1910)) * r_1912)) }), 3);
}
static V w281(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b281((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 && A[2].t != T_UNDEF ? num(A[2]) : 1.02f))); }
/* hangs, avatar-draw.js:68 */
static V b279(V av_1892, V D_1893) {
V strings_1894 = js_arr(nullptr, 0); (void)strings_1894;
V h_1895 = idx(HAIR_1640, js_mcall(P_1594, W[23], M_none, 2, Vs({ av_1892, S(W[159]) }))); (void)h_1895;
V L_1896 = b277(num(get(get(av_1892, W[159], &C[1078]), W[27], &C[1079]))); (void)L_1896;
V W_1897 = b278(num(get(get(av_1892, W[159], &C[1080]), W[24], &C[1081]))); (void)W_1897;
V T_1898 = get(D_1893, W[461], &C[1082]); (void)T_1898;
V lock_1899 = js_fn(w280, Vs({ strings_1894, T_1898 }), 2); (void)lock_1899;
V around_1900 = js_fn(w281, nullptr, 0); (void)around_1900;
if ((eq(get(h_1895, W[839], &C[1083]), S(W[840])))) { { int i_1913 = 0; (void)i_1913; for (; ((i_1913 < 9)); i_1913++) { V a_1914 = js_call(mix_1603, 3, Vs({ N(1.25f), N((TAU_1606 - 1.25f)), N(((float)(i_1913) / (float)(8))) })); (void)a_1914;
(void)js_call(lock_1899, 5, Vs({ js_call(around_1900, 2, Vs({ a_1914, N(0.12f) })), N((float)(2)), N((0.46f * num(L_1896))), N((0.52f * num(W_1897))), js_objlit(KT[263], Vs({ N(0.1f), js_arr(Vs({ N((sinf(num(a_1914)) * 0.25f)), N((float)((-1))), N((cosf(num(a_1914)) * 0.25f)) }), 3), S(W[841]) }), 3) })); } } }
if ((eq(get(h_1895, W[839], &C[1084]), S(W[842])))) { { int i_1915 = 0; (void)i_1915; for (; ((i_1915 < 9)); i_1915++) { V a_1916 = js_call(mix_1603, 3, Vs({ N(1.3f), N((TAU_1606 - 1.3f)), N(((float)(i_1915) / (float)(8))) })); (void)a_1916;
(void)js_call(lock_1899, 5, Vs({ js_call(around_1900, 2, Vs({ a_1916, N(0.15f) })), N((float)(3)), N((0.32f * num(L_1896))), N((0.46f * num(W_1897))), js_objlit(KT[264], Vs({ S(W[106]) }), 1) })); } } }
if ((eq(get(h_1895, W[839], &C[1085]), S(W[843])))) { { int i_1917 = 0; (void)i_1917; for (; ((i_1917 < 6)); i_1917++) { V a_1918 = js_call(mix_1603, 3, Vs({ N(2.1f), N((TAU_1606 - 2.1f)), N(((float)(i_1917) / (float)(5))) })); (void)a_1918;
(void)js_call(lock_1899, 5, Vs({ js_call(around_1900, 2, Vs({ a_1918, N((-0.15f)) })), N((float)(3)), N((0.36f * num(L_1896))), N((0.46f * num(W_1897))), js_objlit(KT[264], Vs({ S(W[841]) }), 1) })); } } }
if ((eq(get(h_1895, W[839], &C[1086]), S(W[66])))) { (void)js_call(lock_1899, 5, Vs({ js_arr(Vs({ N(0.88f), N((-0.05f)), N(0.1f) }), 3), N((float)(5)), N((0.4f * num(L_1896))), N((0.46f * num(W_1897))), js_objlit(KT[265], Vs({ S(W[844]), js_arr(Vs({ N((float)(1)), N(0.1f), N(0.1f) }), 3), N((float)(1)) }), 3) })); }
if (((eq(get(h_1895, W[839], &C[1087]), S(W[38]))) || (eq(get(h_1895, W[839], &C[1088]), S(W[845]))))) { bool wave_1919 = eq(get(h_1895, W[839], &C[1089]), S(W[845])); (void)wave_1919;
{ int i_1920 = 0; (void)i_1920; for (; ((i_1920 < 7)); i_1920++) { V a_1921 = js_call(mix_1603, 3, Vs({ N(1.75f), N((TAU_1606 - 1.75f)), N(((float)(i_1920) / (float)(6))) })); (void)a_1921;
(void)js_call(lock_1899, 5, Vs({ js_call(around_1900, 2, Vs({ a_1921, N(0.1f) })), N((float)(5)), N((0.5f * num(L_1896))), N((0.56f * num(W_1897))), js_objlit(KT[264], Vs({ ((wave_1919) ? S(W[106]) : S(W[841])) }), 1) })); } }
{ V l_2884 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2884.t != T_OBJ || l_2884.o->kind != K_ARR) js_bad("for of"); else for (int i_2885 = 0; i_2885 < l_2884.o->n; i_2885++) { V m_1922 = l_2884.o->v[i_2885]; (void)m_1922; { (void)js_call(lock_1899, 5, Vs({ js_call(around_1900, 3, Vs({ N((num(m_1922) * 1.36f)), N(0.2f), N(0.98f) })), N((float)(4)), N((0.5f * num(L_1896))), N((0.36f * num(W_1897))), js_objlit(KT[266], Vs({ ((wave_1919) ? S(W[106]) : S(W[841])), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1895, W[839], &C[1090]), S(W[844])))) { (void)js_call(lock_1899, 5, Vs({ js_arr(Vs({ N((float)(0)), N(0.62f), N((-0.86f)) }), 3), N((float)(6)), N((0.38f * num(L_1896))), N((0.52f * num(W_1897))), js_objlit(KT[267], Vs({ S(W[844]), js_arr(Vs({ N((float)(0)), N(0.45f), N((float)((-1))) }), 3) }), 2) })); }
if ((eq(get(h_1895, W[839], &C[1091]), S(W[846])))) { { V l_2887 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2887.t != T_OBJ || l_2887.o->kind != K_ARR) js_bad("for of"); else for (int i_2888 = 0; i_2888 < l_2887.o->n; i_2888++) { V m_1923 = l_2887.o->v[i_2888]; (void)m_1923; { (void)js_call(lock_1899, 5, Vs({ js_arr(Vs({ N((num(m_1923) * 0.93f)), N(0.3f), N((-0.3f)) }), 3), N((float)(4)), N((0.38f * num(L_1896))), N((0.46f * num(W_1897))), js_objlit(KT[267], Vs({ S(W[844]), js_arr(Vs({ m_1923, N(0.15f), N((-0.3f)) }), 3) }), 2) })); } } } }
if ((eq(get(h_1895, W[839], &C[1092]), S(W[847])))) { { V l_2890 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2890.t != T_OBJ || l_2890.o->kind != K_ARR) js_bad("for of"); else for (int i_2891 = 0; i_2891 < l_2890.o->n; i_2891++) { V m_1924 = l_2890.o->v[i_2891]; (void)m_1924; { (void)js_call(lock_1899, 5, Vs({ js_arr(Vs({ N((num(m_1924) * 0.9f)), N((-0.2f)), N((-0.3f)) }), 3), N((float)(5)), N((0.4f * num(L_1896))), N((0.34f * num(W_1897))), js_objlit(KT[266], Vs({ S(W[847]), N((float)(1)) }), 2) })); } } } }
if ((eq(get(h_1895, W[839], &C[1093]), S(W[848])))) { { int i_1925 = 0; (void)i_1925; for (; ((i_1925 < 13)); i_1925++) { V a_1926 = js_call(mix_1603, 3, Vs({ N(1.62f), N((TAU_1606 - 1.62f)), N(((float)(i_1925) / (float)(12))) })); (void)a_1926;
(void)js_call(lock_1899, 5, Vs({ js_call(around_1900, 2, Vs({ a_1926, N((0.02f - (0.25f * (float)((i_1925 % 2))))) })), N((float)(4)), N((0.42f * num(L_1896))), N((0.2f * num(W_1897))), js_objlit(KT[264], Vs({ S(W[848]) }), 1) })); } }
{ V l_2893 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2893.t != T_OBJ || l_2893.o->kind != K_ARR) js_bad("for of"); else for (int i_2894 = 0; i_2894 < l_2893.o->n; i_2894++) { V m_1927 = l_2893.o->v[i_2894]; (void)m_1927; { { V l_2896 = js_arr(Vs({ js_arr(Vs({ N(1.1f), N(0.34f) }), 2), js_arr(Vs({ N(1.36f), N(0.4f) }), 2) }), 2); if (l_2896.t != T_OBJ || l_2896.o->kind != K_ARR) js_bad("for of"); else for (int i_2897 = 0; i_2897 < l_2896.o->n; i_2897++) { V t_2898 = l_2896.o->v[i_2897]; V a_1928 = idx(t_2898, 0); (void)a_1928; V l_1929 = idx(t_2898, 1); (void)l_1929; { (void)js_call(lock_1899, 5, Vs({ js_call(around_1900, 3, Vs({ N((num(m_1927) * num(a_1928))), N(0.3f), N((float)(1)) })), N((float)(4)), N((num(l_1929) * num(L_1896))), N((0.19f * num(W_1897))), js_objlit(KT[266], Vs({ S(W[848]), N((float)(1)) }), 2) })); } } } } } } }
if ((eq(js_mcall(P_1594, W[23], M_none, 2, Vs({ av_1892, S(W[184]) })), S(W[574])))) { { V l_2899 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_2899.t != T_OBJ || l_2899.o->kind != K_ARR) js_bad("for of"); else for (int i_2900 = 0; i_2900 < l_2899.o->n; i_2900++) { V m_1930 = l_2899.o->v[i_2900]; (void)m_1930; { (void)js_mcall(strings_1894, W[219], M_push, 1, Vs({ js_objlit(KT[268], Vs({ S(W[557]), js_arr(Vs({ N((0.3f + (num(m_1930) * 0.1f))), N((-0.05f)), N((0.5f * num(get(D_1893, W[762], &C[1094])))) }), 3), N((float)(4)), N((0.36f * num(b278(num(get(get(av_1892, W[184], &C[1095]), W[24], &C[1096])))))), N(2.2f), N((0.36f * num(b278(num(get(get(av_1892, W[184], &C[1097]), W[24], &C[1098])))))), S(W[184]), S(W[849]), N((float)(1)) }), 9) })); } } } }
if ((eq(js_mcall(P_1594, W[23], M_none, 2, Vs({ av_1892, S(W[184]) })), S(W[578])))) { { int i_1931 = 0; (void)i_1931; for (; ((i_1931 < 6)); i_1931++) { V x_1932 = js_call(mix_1603, 3, Vs({ N((float)((-1))), N((float)(1)), N(((float)(i_1931) / (float)(5))) })); (void)x_1932;
(void)js_mcall(strings_1894, W[219], M_push, 1, Vs({ js_objlit(KT[269], Vs({ S(W[557]), js_arr(Vs({ N(((num(x_1932) * num(get(D_1893, W[759], &C[1099]))) * 0.95f)), N((-0.02f)), N(((-0.42f) * num(get(D_1893, W[762], &C[1100])))) }), 3), N((float)(6)), N(((0.16f * num(js_add(get(D_1893, W[757], &C[1101]), get(D_1893, W[756], &C[1102])))) * num(js_call(mix_1603, 3, Vs({ N(0.7f), N(1.15f), get(get(av_1892, W[184], &C[1103]), W[24], &C[1104]) }))))), N(3.2f), N(0.2f), S(W[184]), S(W[850]), N(0.05f), js_arr(Vs({ N((num(x_1932) * 0.5f)), N((float)((-1))), N((-0.35f)) }), 3) }), 10) })); } } }
if ((eq(js_mcall(P_1594, W[23], M_none, 2, Vs({ av_1892, S(W[340]) })), S(W[613])))) { (void)js_mcall(strings_1894, W[219], M_push, 1, Vs({ js_objlit(KT[270], Vs({ S(W[198]), js_arr(Vs({ N((float)(0)), N(0.1f), N(0.1f) }), 3), N((float)(6)), N(0.62f), N((float)(5)), N(0.9f), N(0.05f), S(W[340]), S(W[851]) }), 9) })); }
if ((eq(js_mcall(P_1594, W[23], M_none, 2, Vs({ av_1892, S(W[325]) })), S(W[529])))) { { V l_2902 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2902.t != T_OBJ || l_2902.o->kind != K_ARR) js_bad("for of"); else for (int i_2903 = 0; i_2903 < l_2902.o->n; i_2903++) { V m_1933 = l_2902.o->v[i_2903]; (void)m_1933; { (void)js_mcall(strings_1894, W[219], M_push, 1, Vs({ js_objlit(KT[268], Vs({ S(W[461]), js_arr(Vs({ N((num(m_1933) * 1.02f)), N((-0.12f)), N(0.1f) }), 3), N((float)(5)), N(0.42f), N((float)(2)), N(0.07f), S(W[325]), S(W[851]), N((float)(1)) }), 9) })); } } } }
V pants_1901 = js_mcall(P_1594, W[23], M_none, 2, Vs({ av_1892, S(W[333]) })); (void)pants_1901;
bool dress_1902 = eq(js_mcall(P_1594, W[23], M_none, 2, Vs({ av_1892, S(W[329]) })), S(W[385])); (void)dress_1902;
bool skirt_1903 = js_retest("kirt|Kilt|Tutu", pants_1901); (void)skirt_1903;
V hem_1904 = NUL_(); (void)hem_1904;
if (((dress_1902) || (skirt_1903))) { V s_1934 = ((dress_1902) ? get(av_1892, W[329], &C[1105]) : get(av_1892, W[333], &C[1106])); (void)s_1934;
V l_1935 = ((dress_1902) ? js_call(mix_1603, 3, Vs({ N(0.3f), N(0.62f), get(s_1934, W[24], &C[1107]) })) : ((eq(pants_1901, S(W[593]))) ? js_call(mix_1603, 3, Vs({ N(0.6f), N(0.95f), get(s_1934, W[27], &C[1108]) })) : ((eq(pants_1901, S(W[598]))) ? js_call(mix_1603, 3, Vs({ N(0.12f), N(0.3f), get(s_1934, W[27], &C[1109]) })) : ((eq(pants_1901, S(W[597]))) ? js_call(mix_1603, 3, Vs({ N(0.3f), N(0.6f), get(s_1934, W[27], &C[1110]) })) : js_call(mix_1603, 3, Vs({ N(0.22f), N(0.55f), get(s_1934, W[27], &C[1111]) })))))); (void)l_1935;
hem_1904 = js_objlit(KT[271], Vs({ N(((num(idx(get(D_1893, W[178], &C[1112]), 0)) * num(get(D_1893, W[762], &C[1113]))) * 0.9f)), N((((num(idx(get(D_1893, W[178], &C[1114]), 0)) * num(get(D_1893, W[762], &C[1115]))) * ((dress_1902) ? 1.5f : (((eq(pants_1901, S(W[598]))) ? 1.9f : ((eq(pants_1901, S(W[597]))) ? 1.05f : 1.2f)) + (0.8f * num(get(s_1934, W[24], &C[1116])))))) + 0.15f)), N(((dress_1902) ? 0.55f : 0.4f)), N((num(l_1935) * num(get(D_1893, W[756], &C[1117])))), ((dress_1902) ? S(W[329]) : S(W[333])) }), 5); }
return js_objlit(KT[254], Vs({ strings_1894, hem_1904 }), 2);
return UNDEF;
}
static V w279(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b279((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:89 */
static float b283(V *E, V j_1951) {
return (0.5f * (((((float)(2) * num(idx(E[0], j_1951))) + ((num(idx(E[1], j_1951)) - num(idx(E[2], j_1951))) * num(E[3]))) + ((((((float)(2) * num(idx(E[2], j_1951))) - ((float)(5) * num(idx(E[0], j_1951)))) + ((float)(4) * num(idx(E[1], j_1951)))) - num(idx(E[4], j_1951))) * num(E[5]))) + (num(js_add(((((float)(3) * num(idx(E[0], j_1951))) - num(idx(E[2], j_1951))) - ((float)(3) * num(idx(E[1], j_1951)))), idx(E[4], j_1951))) * num(E[6]))));
}
static V w283(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b283(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b235(V *E, V i_1690) {
return N(js_parseint(js_mcall(E[0], W[251], M_slice, 2, Vs({ i_1690, js_add(i_1690, (float)(2)) })), (float)(16)));
}
static V w235(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b235(E, (n > 0 ? A[0] : UNDEF))); }
/* rgb, avatar-draw.js:6 */
static V b234(V h_1689) {
return js_mcall(js_arr(Vs({ N((float)(1)), N((float)(3)), N((float)(5)) }), 3), W[245], M_map, 1, Vs({ js_fn(w235, Vs({ h_1689 }), 1) }));
}
static V w234(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b234((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:6 */
static V b237(V *E, V v_1696, V i_1697) {
return js_mcall(js_mcall(N(rnd(num(js_call(mix_1603, 3, Vs({ v_1696, idx(E[0], i_1697), E[1] }))))), W[853], M_toString, 1, Vs({ N((float)(16)) })), W[854], M_padStart, 2, Vs({ N((float)(2)), S(W[855]) }));
}
static V w237(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b237(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* tint, avatar-draw.js:6 */
static V b236(V a_1691, V b_1692, V k_1693) {
return js_tint(val(a_1691), val(b_1692), val(k_1693));
}
static V w236(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b236((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* lum, avatar-draw.js:7 */
static float b238(V h_1698) {
return num(js_lum(val(h_1698)));
}
static V w238(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b238((n > 0 ? A[0] : UNDEF))); }
/* down, avatar-draw.js:7 */
static V b239(V h_1702, V k_1703) {
if (k_1703.t == T_UNDEF) k_1703 = N(0.14f); return b236(h_1702, (((b238(h_1702) < 0.16f)) ? S(W[856]) : S(W[857])), k_1703);
}
static V w239(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b239((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* strand, avatar-draw.js:88 */
static V b282(V s_1936, V c_1937) {
V p_1938 = js_mcall(get(s_1936, W[654], &C[1118]), W[245], M_map, 1, Vs({ at_1622 })); (void)p_1938;
float n_1939 = js_len(p_1938); (void)n_1939;
float w_1940 = (num(get(s_1936, W[85], &C[1119])) * num(S_1619)); (void)w_1940;
if (((n_1939 < (float)(2)))) { return UNDEF; }
V q_1941 = js_arr(nullptr, 0); (void)q_1941;
{ int i_1942 = 0; (void)i_1942; for (; (((float)(i_1942) < (n_1939 - (float)(1)))); i_1942++) { V a_1943 = idx(p_1938, mx((float)(0), (float)((i_1942 - 1)))); (void)a_1943;
V b_1944 = idx(p_1938, i_1942); (void)b_1944;
V d_1945 = idx(p_1938, (i_1942 + 1)); (void)d_1945;
V e_1946 = idx(p_1938, mn((n_1939 - (float)(1)), (float)((i_1942 + 2)))); (void)e_1946;
{ int k_1947 = 0; (void)k_1947; for (; ((k_1947 < 4)); k_1947++) { float t_1948 = ((float)(k_1947) / (float)(4)); (void)t_1948;
float u_1949 = (t_1948 * t_1948); (void)u_1949;
float v_1950 = (u_1949 * t_1948); (void)v_1950;
(void)js_mcall(q_1941, W[219], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[245], M_map, 1, Vs({ js_fn(w283, Vs({ b_1944, d_1945, a_1943, val(t_1948), e_1946, val(u_1949), val(v_1950) }), 7) })) })); } } } }
(void)js_mcall(q_1941, W[219], M_push, 1, Vs({ idx(p_1938, (n_1939 - (float)(1))) }));
if ((eq(get(s_1936, W[103], &C[1120]), S(W[106])))) { { int i_1952 = 1; (void)i_1952; for (; (((float)(i_1952) < js_len(q_1941))); i_1952++) { V d_1953 = js_arr(Vs({ N((num(idx(idx(q_1941, i_1952), 0)) - num(idx(idx(q_1941, (i_1952 - 1)), 0)))), N((num(idx(idx(q_1941, i_1952), 1)) - num(idx(idx(q_1941, (i_1952 - 1)), 1)))) }), 2); (void)d_1953;
float l_1954 = ({ auto t_2905 = ({ V t_2906 = ({ V t_2907 = js_arr(nullptr, 0); js_push_all(t_2907, d_1953); t_2907; }); js_hypot(t_2906.o->n, t_2906.o->v); }); tru(t_2905) ? t_2905 : (float)(1); }); (void)l_1954;
float k_1955 = ((sinf(((float)(i_1952) * 1.05f)) * w_1940) * 0.3f); (void)k_1955;
setidx(q_1941, i_1952, js_arr(Vs({ N((num(idx(idx(q_1941, i_1952), 0)) - ((num(idx(d_1953, 1)) / l_1954) * k_1955))), js_add(idx(idx(q_1941, i_1952), 1), ((num(idx(d_1953, 0)) / l_1954) * k_1955)) }), 2)); } } }
if ((eq(get(s_1936, W[103], &C[1121]), S(W[844])))) { { int i_1956 = 1; (void)i_1956; for (; (((float)(i_1956) < js_len(q_1941))); i_1956++) { (void)b243(js_arr(Vs({ idx(q_1941, (i_1956 - 1)), idx(q_1941, i_1956) }), 2), N(((w_1940 * (0.55f + (0.9f * sinf((PI_1605 * mn((float)(1), ((((float)(i_1956) / js_len(q_1941)) * 0.78f) + 0.12f))))))) * ((((float)(i_1956) > (js_len(q_1941) - (float)(5)))) ? 0.72f : (float)(1)))), c_1937, UNDEF); } }
return UNDEF; }
if ((eq(get(s_1936, W[103], &C[1122]), S(W[847])))) { { int i_1957 = 0; (void)i_1957; for (; (((float)(i_1957) < js_len(q_1941))); ({ auto t_2908 = (i_1957 + 2); i_1957 = t_2908; t_2908; })) { (void)b245(idx(idx(q_1941, i_1957), 0), idx(idx(q_1941, i_1957), 1), N((w_1940 * 0.56f)), (tru((i_1957 % 4)) ? c_1937 : b239(c_1937, N(0.12f)))); } }
(void)b245(idx(idx(p_1938, (n_1939 - (float)(1))), 0), idx(idx(p_1938, (n_1939 - (float)(1))), 1), N((w_1940 * 0.36f)), b239(c_1937, N(0.3f)));
return UNDEF; }
(void)b243(q_1941, N(w_1940), c_1937, UNDEF);
return UNDEF;
}
static V w282(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b282((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b285(V *E, V j_1971) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1971))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1971)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1971))));
}
static V w285(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b285(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:96 */
static float b286(V *E, V j_1975) {
return ((((num(E[0]) * num(E[0])) * num(idx(E[1], j_1975))) + ((((float)(2) * num(E[0])) * num(E[2])) * num(idx(E[3], j_1975)))) + ((num(E[2]) * num(E[2])) * num(idx(E[4], j_1975))));
}
static V w286(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b286(E, (n > 0 ? A[0] : UNDEF))); }
/* tufts, avatar-draw.js:96 */
static V b284(V tips_1958, V base_1959, float bend_1960) {
V o_1961 = js_arr(nullptr, 0); (void)o_1961;
{ int i_1962 = 0; (void)i_1962; for (; (((float)(i_1962) < js_len(tips_1958))); i_1962++) { V t_1963 = idx(tips_1958, i_1962); (void)t_1963;
V a_1964 = idx(base_1959, i_1962); (void)a_1964;
V b_1965 = idx(base_1959, (i_1962 + 1)); (void)b_1965;
V m_1966 = js_arr(Vs({ N(((num(js_add(idx(a_1964, 0), idx(t_1963, 0))) / (float)(2)) + ((bend_1960 * (num(idx(t_1963, 1)) - num(idx(a_1964, 1)))) * 0.25f))), N(((num(js_add(idx(a_1964, 1), idx(t_1963, 1))) / (float)(2)) - ((bend_1960 * (num(idx(t_1963, 0)) - num(idx(a_1964, 0)))) * 0.25f))) }), 2); (void)m_1966;
V n_1967 = js_arr(Vs({ N(((num(js_add(idx(b_1965, 0), idx(t_1963, 0))) / (float)(2)) + ((bend_1960 * (num(idx(t_1963, 1)) - num(idx(b_1965, 1)))) * 0.3f))), N(((num(js_add(idx(b_1965, 1), idx(t_1963, 1))) / (float)(2)) - ((bend_1960 * (num(idx(t_1963, 0)) - num(idx(b_1965, 0)))) * 0.3f))) }), 2); (void)n_1967;
{ int k_1968 = 0; (void)k_1968; for (; ((k_1968 <= 6)); k_1968++) { float s_1969 = ((float)(k_1968) / (float)(6)); (void)s_1969;
float u_1970 = ((float)(1) - s_1969); (void)u_1970;
(void)js_mcall(o_1961, W[219], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[245], M_map, 1, Vs({ js_fn(w285, Vs({ val(u_1970), a_1964, val(s_1969), m_1966, t_1963 }), 5) })) })); } }
{ int k_1972 = 1; (void)k_1972; for (; ((k_1972 <= 6)); k_1972++) { float s_1973 = ((float)(k_1972) / (float)(6)); (void)s_1973;
float u_1974 = ((float)(1) - s_1973); (void)u_1974;
(void)js_mcall(o_1961, W[219], M_push, 1, Vs({ js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2), W[245], M_map, 1, Vs({ js_fn(w286, Vs({ val(u_1974), t_1963, val(s_1973), n_1967, b_1965 }), 5) })) })); } } } }
return o_1961;
return UNDEF;
}
static V w284(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b284((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN))); }
/* F, avatar-draw.js:100 */
static V b288(V *E, V v_1988) {
return ((tru(E[0])) ? N(mn(num(v_1988), 0.5f)) : v_1988);
}
static V w288(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b288(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b289(V *E, V t_2043) {
return js_arr(Vs({ N((num(idx(t_2043, 0)) * ((float)(1) + (0.08f * (num(E[0]) - (float)(1)))))), N((num(idx(t_2043, 1)) * ((float)(1) + (0.25f * (num(E[0]) - (float)(1)))))) }), 2);
}
static V w289(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b289(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:110 */
static V b290(V *E, V t_2044) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ N(((num(idx(t_2044, 0)) * num(E[1])) / 1.1f)), idx(t_2044, 1) }));
}
static V w290(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b290(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b291(V *E, V t_2047, V i_2048) {
V b_2049 = js_arr(Vs({ N((num(js_add(idx(idx(BASE_1647, i_2048), 0), idx(idx(BASE_1647, js_add(i_2048, (float)(1))), 0))) / (float)(2))), N((num(js_add(idx(idx(BASE_1647, i_2048), 1), idx(idx(BASE_1647, js_add(i_2048, (float)(1))), 1))) / (float)(2))) }), 2); (void)b_2049;
return js_arr(Vs({ js_add(idx(b_2049, 0), ((num(idx(t_2047, 0)) - num(idx(b_2049, 0))) * num(E[0]))), js_add(idx(b_2049, 1), ((num(idx(t_2047, 1)) - num(idx(b_2049, 1))) * num(E[0]))) }), 2);
return UNDEF;
}
static V w291(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b291(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:112 */
static V b292(V *E, V t_2050) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ N((((num(idx(t_2050, 0)) * (float)(num(E[1]))) * num(E[2])) / 1.02f)), N(((num(idx(t_2050, 1)) * num(E[2])) / 1.02f)) }));
}
static V w292(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b292(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b293(V *E, V t_2051, V i_2052) {
return js_arr(Vs({ idx(t_2051, 0), js_call(mix_1603, 3, Vs({ idx(idx(FRONT_1649, i_2052), 1), idx(t_2051, 1), js_call(cl_1604, 3, Vs({ N((0.4f + (0.6f * num(E[0])))), N((float)(0)), N(1.5f) })) })) }), 2);
}
static V w293(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b293(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:113 */
static V b294(V *E, V t_2053) {
V q_2054 = js_mcall(E[0], W[836], M_none, 3, Vs({ idx(t_2053, 0), idx(t_2053, 1), N(sqrtf(mx((float)(0), (((float)(1) - (num(idx(t_2053, 0)) * num(idx(t_2053, 0)))) - (num(idx(t_2053, 1)) * num(idx(t_2053, 1))))))) })); (void)q_2054;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2054, 0), idx(q_2054, 1) }));
return UNDEF;
}
static V w294(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b294(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:115 */
static V b295(V *E, V t_2057) {
V q_2058 = js_mcall(E[0], W[836], M_none, 3, Vs({ idx(t_2057, 0), idx(t_2057, 1), idx(t_2057, 2) })); (void)q_2058;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2058, 0), idx(q_2058, 1) }));
return UNDEF;
}
static V w295(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b295(E, (n > 0 ? A[0] : UNDEF))); }
/* mid2, avatar-draw.js:48 */
static V b269(V a_1874, V b_1875) {
return js_arr(Vs({ N((num(js_add(idx(a_1874, 0), idx(b_1875, 0))) / (float)(2))), N((num(js_add(idx(a_1874, 1), idx(b_1875, 1))) / (float)(2))) }), 2);
}
static V w269(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b269((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* smooth, avatar-draw.js:48 */
static V b268(V p_1861, float n_1862) {
V o_1863 = js_arr(nullptr, 0); (void)o_1863;
float N_1864 = js_len(p_1861); (void)N_1864;
{ int i_1865 = 0; (void)i_1865; for (; (((float)(i_1865) < N_1864)); i_1865++) { V a_1866 = idx(p_1861, fmodf((((float)(i_1865) + N_1864) - (float)(1)), N_1864)); (void)a_1866;
V b_1867 = idx(p_1861, i_1865); (void)b_1867;
V c_1868 = idx(p_1861, fmodf((float)((i_1865 + 1)), N_1864)); (void)c_1868;
V m_1869 = b269(a_1866, b_1867); (void)m_1869;
V e_1870 = b269(b_1867, c_1868); (void)e_1870;
{ int k_1871 = 0; (void)k_1871; for (; (((float)(k_1871) < n_1862)); k_1871++) { float t_1872 = ((float)(k_1871) / n_1862); (void)t_1872;
float u_1873 = ((float)(1) - t_1872); (void)u_1873;
(void)js_mcall(o_1863, W[219], M_push, 1, Vs({ js_arr(Vs({ N(((((u_1873 * u_1873) * num(idx(m_1869, 0))) + ((((float)(2) * u_1873) * t_1872) * num(idx(b_1867, 0)))) + ((t_1872 * t_1872) * num(idx(e_1870, 0))))), N(((((u_1873 * u_1873) * num(idx(m_1869, 1))) + ((((float)(2) * u_1873) * t_1872) * num(idx(b_1867, 1)))) + ((t_1872 * t_1872) * num(idx(e_1870, 1))))) }), 2) })); } } } }
return o_1863;
return UNDEF;
}
static V w268(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b268((n > 0 ? A[0] : UNDEF), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : (float)(4)))); }
/* hairTop, avatar-draw.js:99 */
static V b287(V B_1976, V H_1977, V back_1978) {
V h_1979 = idx(HAIR_1640, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_1976, W[767], &C[1123]), S(W[159]) }))); (void)h_1979;
V c_1980 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_1976, W[767], &C[1124]), S(W[159]) })); (void)c_1980;
V hat_1981 = idx(HATS_1641, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_1976, W[767], &C[1125]), S(W[158]) }))); (void)hat_1981;
V L_1982 = b277(num(get(get(get(B_1976, W[767], &C[1126]), W[159], &C[1127]), W[27], &C[1128]))); (void)L_1982;
V W_1983 = b278(num(get(get(get(B_1976, W[767], &C[1129]), W[159], &C[1130]), W[24], &C[1131]))); (void)W_1983;
bool low_1984 = eq(hat_1981, N((float)(1))); (void)low_1984;
float fat_1985 = ((float)(1) + ((num(({ auto t_2910 = get(h_1979, W[858], &C[1132]); tru(t_2910) ? t_2910 : N((float)(1)); })) - (float)(1)) * num(W_1983))); (void)fat_1985;
V F_1986 = js_fn(w288, Vs({ val(low_1984) }), 1); (void)F_1986;
bool front_1987 = (num(idx(get(H_1977, W[785], &C[1133]), 2)) >= (float)(0)); (void)front_1987;
if (tru(get(h_1979, W[859], &C[1134]))) { float R_1989 = ((1.18f + (0.42f * num(L_1982))) * ((low_1984) ? 0.92f : (float)(1))); (void)R_1989;
V q_1990 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N((float)(0)), N(((low_1984) ? 0.1f : 0.3f)), N((-0.18f)) })); (void)q_1990;
V o_1991 = js_mcall(H_1977, W[835], M_none, 2, Vs({ idx(q_1990, 0), idx(q_1990, 1) })); (void)o_1991;
if ((eq(back_1978, B(front_1987)))) { (void)b245(idx(o_1991, 0), idx(o_1991, 1), N(((R_1989 * (0.8f + (0.2f * num(W_1983)))) * num(get(H_1977, W[834], &C[1135])))), c_1980); } }
{ V l_2911 = ({ auto t_2914 = get(h_1979, W[860], &C[1136]); tru(t_2914) ? t_2914 : js_arr(nullptr, 0); }); if (l_2911.t != T_OBJ || l_2911.o->kind != K_ARR) js_bad("for of"); else for (int i_2912 = 0; i_2912 < l_2911.o->n; i_2912++) { V t_2913 = l_2911.o->v[i_2912]; V x_1992 = idx(t_2913, 0); (void)x_1992; V y_1993 = idx(t_2913, 1); (void)y_1993; V z_1994 = idx(t_2913, 2); (void)z_1994; V r_1995 = idx(t_2913, 3); (void)r_1995; { if (((low_1984) && ((num(y_1993) > 0.5f)))) { continue; }
float k_1996 = (num(r_1995) * num(W_1983)); (void)k_1996;
V q_1997 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N((num(x_1992) * ((float)(1) + (0.25f * (num(W_1983) - (float)(1)))))), js_add(y_1993, ((num(W_1983) - (float)(1)) * 0.3f)), z_1994 })); (void)q_1997;
V o_1998 = js_mcall(H_1977, W[835], M_none, 2, Vs({ idx(q_1997, 0), idx(q_1997, 1) })); (void)o_1998;
if ((eq(B((num(idx(q_1997, 2)) < (float)(0))), back_1978))) { (void)b245(idx(o_1998, 0), idx(o_1998, 1), N((k_1996 * num(get(H_1977, W[834], &C[1137])))), b239(c_1980, N(0.06f))); } } } }
if (tru(get(h_1979, W[861], &C[1138]))) { float R_1999 = (0.27f * num(W_1983)); (void)R_1999;
float far_2000 = ((float)(1) + (0.1f * num(L_1982))); (void)far_2000;
{ int k_2001 = 0; (void)k_2001; for (; ((k_2001 < 3)); k_2001++) { V y_2002 = idx(js_arr(Vs({ N(0.5f), N(0.86f), N(1.f) }), 3), k_2001); (void)y_2002;
V n_2003 = idx(js_arr(Vs({ N((float)(13)), N((float)(8)), N((float)(1)) }), 3), k_2001); (void)n_2003;
if (((low_1984) && tru(k_2001))) { break; }
{ int i_2004 = 0; (void)i_2004; for (; (((float)(i_2004) < num(n_2003))); i_2004++) { float a_2005 = ((((float)(i_2004) / num(n_2003)) * TAU_1606) + ((float)(k_2001) * 0.3f)); (void)a_2005;
float r_2006 = ((sqrtf(mx((float)(0), ((float)(1) - (num(y_2002) * num(y_2002))))) * far_2000) + ((((float)(k_2001) == (float)(1))) ? 0.1f : (float)(0))); (void)r_2006;
float lower_2007 = ((((fabsf((((a_2005 > PI_1605)) ? (a_2005 - TAU_1606) : a_2005)) > 1.2f)) && (((float)(k_2001) == (float)(0)))) ? 0.32f : (float)(0)); (void)lower_2007;
V q_2008 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N((sinf(a_2005) * (r_2006 + (lower_2007 * 0.4f)))), N(((num(y_2002) - lower_2007) + ((((float)(k_2001) == (float)(2))) ? (0.12f * num(L_1982)) : (float)(0)))), N((cosf(a_2005) * (r_2006 + (lower_2007 * 0.4f)))) })); (void)q_2008;
if ((eq(B((num(idx(q_2008, 2)) < (float)(0))), back_1978))) { V o_2009 = js_mcall(H_1977, W[835], M_none, 2, Vs({ idx(q_2008, 0), idx(q_2008, 1) })); (void)o_2009;
(void)b245(idx(o_2009, 0), idx(o_2009, 1), N((((R_1999 * ((((float)(k_2001) == (float)(2))) ? 1.3f : (float)(1))) * num(js_call(mix_1603, 3, Vs({ N(0.8f), N(1.25f), get(get(get(B_1976, W[767], &C[1139]), W[159], &C[1140]), W[27], &C[1141]) })))) * num(get(H_1977, W[834], &C[1142])))), c_1980); } } } } } }
if ((tru(get(h_1979, W[862], &C[1143])) && !(low_1984))) { float d_2010 = ((num(L_1982) * 0.5f) * (0.7f + (0.3f * num(W_1983)))); (void)d_2010;
{ V l_2915 = js_arr(Vs({ js_arr(Vs({ N(0.45f), N((float)(12)) }), 2), js_arr(Vs({ N(0.78f), N((float)(8)) }), 2), js_arr(Vs({ N(0.98f), N((float)(1)) }), 2) }), 3); if (l_2915.t != T_OBJ || l_2915.o->kind != K_ARR) js_bad("for of"); else for (int i_2916 = 0; i_2916 < l_2915.o->n; i_2916++) { V t_2917 = l_2915.o->v[i_2916]; V y_2011 = idx(t_2917, 0); (void)y_2011; V n_2012 = idx(t_2917, 1); (void)n_2012; { { int i_2013 = 0; (void)i_2013; for (; (((float)(i_2013) < num(n_2012))); i_2013++) { V a_2014 = js_add((((float)(i_2013) / num(n_2012)) * TAU_1606), y_2011); (void)a_2014;
float k_2015 = sqrtf(((float)(1) - (num(y_2011) * num(y_2011)))); (void)k_2015;
float ff_2016 = (cosf(num(a_2014)) * k_2015); (void)ff_2016;
V q_2017 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N((sinf(num(a_2014)) * k_2015)), y_2011, N(ff_2016) })); (void)q_2017;
if (((!eq(B((num(idx(q_2017, 2)) < (float)(0))), back_1978)) || (((num(y_2011) < 0.5f)) && ((ff_2016 > 0.3f))))) { continue; }
float t_2018 = ((float)(1) + d_2010); (void)t_2018;
V tip_2019 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N(((sinf(num(a_2014)) * k_2015) * t_2018)), N(((num(y_2011) * t_2018) + (0.1f * d_2010))), N((ff_2016 * t_2018)) })); (void)tip_2019;
V p_2020 = js_mcall(H_1977, W[835], M_none, 2, Vs({ idx(tip_2019, 0), idx(tip_2019, 1) })); (void)p_2020;
V m_2021 = js_mcall(H_1977, W[835], M_none, 2, Vs({ N((num(idx(q_2017, 0)) * 0.96f)), N((num(idx(q_2017, 1)) * 0.96f)) })); (void)m_2021;
V v_2022 = js_arr(Vs({ N((num(idx(p_2020, 0)) - num(idx(m_2021, 0)))), N((num(idx(p_2020, 1)) - num(idx(m_2021, 1)))) }), 2); (void)v_2022;
float l_2023 = ({ auto t_2918 = ({ V t_2919 = ({ V t_2920 = js_arr(nullptr, 0); js_push_all(t_2920, v_2022); t_2920; }); js_hypot(t_2919.o->n, t_2919.o->v); }); tru(t_2918) ? t_2918 : (float)(1); }); (void)l_2023;
float w_2024 = ((0.24f * num(W_1983)) * num(get(H_1977, W[834], &C[1144]))); (void)w_2024;
V e_2025 = js_arr(Vs({ N((((-num(idx(v_2022, 1))) / l_2023) * w_2024)), N(((num(idx(v_2022, 0)) / l_2023) * w_2024)) }), 2); (void)e_2025;
(void)b244(js_arr(Vs({ js_arr(Vs({ js_add(idx(m_2021, 0), idx(e_2025, 0)), js_add(idx(m_2021, 1), idx(e_2025, 1)) }), 2), p_2020, js_arr(Vs({ N((num(idx(m_2021, 0)) - num(idx(e_2025, 0)))), N((num(idx(m_2021, 1)) - num(idx(e_2025, 1)))) }), 2) }), 3), c_1980, N((0.06f * num(get(H_1977, W[834], &C[1145]))))); } } } } } }
if ((tru(get(h_1979, W[863], &C[1146])) && !(low_1984))) { V o_2026 = js_arr(nullptr, 0); (void)o_2026;
{ int i_2027 = 0; (void)i_2027; for (; ((i_2027 <= 10)); i_2027++) { V a_2028 = js_call(mix_1603, 3, Vs({ N((-0.95f)), N(1.9f), N(((float)(i_2027) / (float)(10))) })); (void)a_2028;
float y_2029 = cosf(num(a_2028)); (void)y_2029;
float z_2030 = (-sinf(num(a_2028))); (void)z_2030;
float t_2031 = ((float)(1) + ((0.55f * num(L_1982)) * (0.75f + (0.25f * (float)((i_2027 % 2)))))); (void)t_2031;
V q_2032 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N((float)(0)), N((y_2029 * 0.97f)), N((z_2030 * 0.97f)) })); (void)q_2032;
V s_2033 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N((float)(0)), N((y_2029 * t_2031)), N((z_2030 * t_2031)) })); (void)s_2033;
(void)js_mcall(o_2026, W[219], M_push, 1, Vs({ js_arr(Vs({ js_mcall(H_1977, W[835], M_none, 2, Vs({ idx(q_2032, 0), idx(q_2032, 1) })), js_mcall(H_1977, W[835], M_none, 2, Vs({ idx(s_2033, 0), idx(s_2033, 1) })), idx(q_2032, 2) }), 3) })); } }
{ int i_2034 = 0; (void)i_2034; for (; (((float)(i_2034) < js_len(o_2026))); i_2034++) { if ((eq(B((num(idx(idx(o_2026, i_2034), 2)) < (float)(0))), back_1978))) { (void)b243(js_arr(Vs({ idx(idx(o_2026, i_2034), 0), idx(idx(o_2026, i_2034), 1) }), 2), N(((0.27f * num(W_1983)) * num(get(H_1977, W[834], &C[1147])))), c_1980, UNDEF); } } }
if (!tru(back_1978)) { { int i_2035 = 1; (void)i_2035; for (; (((float)(i_2035) < js_len(o_2026))); i_2035++) { if ((((num(idx(idx(o_2026, i_2035), 2)) >= (-0.1f))) && ((num(idx(idx(o_2026, (i_2035 - 1)), 2)) >= (-0.1f))))) { (void)b243(js_arr(Vs({ idx(idx(o_2026, (i_2035 - 1)), 0), idx(idx(o_2026, i_2035), 0) }), 2), N(((0.3f * num(W_1983)) * num(get(H_1977, W[834], &C[1148])))), c_1980, UNDEF); } } } } }
if (tru(back_1978)) { return UNDEF; }
if ((tru(get(h_1979, W[94], &C[1149])) && (!eq(get(h_1979, W[94], &C[1150]), S(W[864]))))) { (void)b259(H_1977, idx(LINE_1639, get(h_1979, W[94], &C[1151])), fat_1985, (tru(get(h_1979, W[865], &C[1152])) ? b236(({ auto t_2921 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_1976, W[767], &C[1153]), S(W[307]) })); tru(t_2921) ? c_1980 : t_2921; }), idx(get(get(P_1594, W[626], &C[1154]), W[447], &C[1155]), get(get(get(B_1976, W[767], &C[1156]), W[307], &C[1157]), W[306], &C[1158])), N(0.35f)) : c_1980), UNDEF); }
if (tru(get(h_1979, W[866], &C[1159]))) { (void)b259(H_1977, get(LINE_1639, W[867], &C[1160]), 1.015f, b236(c_1980, idx(get(get(P_1594, W[626], &C[1161]), W[447], &C[1162]), get(get(get(B_1976, W[767], &C[1163]), W[307], &C[1164]), W[306], &C[1165])), N(0.55f)), UNDEF);
(void)b259(H_1977, get(LINE_1639, W[266], &C[1166]), fat_1985, c_1980, UNDEF); }
if (tru(get(h_1979, W[868], &C[1167]))) { { int k_2036 = (-4); (void)k_2036; for (; ((k_2036 <= 4)); k_2036++) { V o_2037 = js_arr(nullptr, 0); (void)o_2037;
{ int i_2038 = 0; (void)i_2038; for (; ((i_2038 <= 10)); i_2038++) { V a_2039 = js_call(mix_1603, 3, Vs({ N(0.62f), N((-0.9f)), N(((float)(i_2038) / (float)(10))) })); (void)a_2039;
float x_2040 = ((float)(k_2036) * 0.2f); (void)x_2040;
float e_2041 = sqrtf(mx((float)(0), ((float)(1) - (x_2040 * x_2040)))); (void)e_2041;
V q_2042 = js_mcall(H_1977, W[836], M_none, 3, Vs({ N((x_2040 * 1.02f)), N(((cosf(num(a_2039)) * e_2041) * 1.03f)), N(((sinf(num(a_2039)) * e_2041) * 1.03f)) })); (void)q_2042;
if (((num(idx(q_2042, 2)) > (float)(0)))) { (void)js_mcall(o_2037, W[219], M_push, 1, Vs({ js_mcall(H_1977, W[835], M_none, 2, Vs({ idx(q_2042, 0), idx(q_2042, 1) })) })); } } }
(void)b243(o_2037, N(((0.05f * num(W_1983)) * num(get(H_1977, W[834], &C[1168])))), b236(c_1980, idx(get(get(P_1594, W[626], &C[1169]), W[447], &C[1170]), get(get(get(B_1976, W[767], &C[1171]), W[307], &C[1172]), W[306], &C[1173])), N(0.5f)), UNDEF); } } }
if ((tru(get(h_1979, W[869], &C[1174])) && !(low_1984))) { (void)b244(js_mcall(b284(js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.86f)), N(0.98f) }), 2), js_arr(Vs({ N((-0.5f)), N(1.22f) }), 2), js_arr(Vs({ N((-0.05f)), N(1.3f) }), 2), js_arr(Vs({ N(0.4f), N(1.24f) }), 2), js_arr(Vs({ N(0.8f), N(1.f) }), 2) }), 5), W[245], M_map, 1, Vs({ js_fn(w289, Vs({ L_1982 }), 1) })), js_arr(Vs({ js_arr(Vs({ N((-0.98f)), N(0.5f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.36f)), N(1.02f) }), 2), js_arr(Vs({ N(0.1f), N(1.08f) }), 2), js_arr(Vs({ N(0.55f), N(0.97f) }), 2), js_arr(Vs({ N(0.94f), N(0.55f) }), 2) }), 6), (float)((-1))), W[245], M_map, 1, Vs({ js_fn(w290, Vs({ H_1977, val(fat_1985) }), 2) })), c_1980, UNDEF); }
if (tru(get(h_1979, W[870], &C[1175]))) { int m_2045 = (tru(get(H_1977, W[838], &C[1176])) ? (-1) : 1); (void)m_2045;
if (!(low_1984)) { V T_2046 = js_mcall(TIPS_1648, W[245], M_map, 1, Vs({ js_fn(w291, Vs({ L_1982 }), 1) })); (void)T_2046;
(void)b244(js_mcall(js_mcall(b284(T_2046, BASE_1647, (float)((-1))), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N(0.8f), N(0.62f) }), 2), js_arr(Vs({ N((-0.8f)), N(0.62f) }), 2) }), 2) })), W[245], M_map, 1, Vs({ js_fn(w292, Vs({ H_1977, val(m_2045), val(fat_1985) }), 3) })), c_1980, UNDEF); }
if (((num(idx(get(H_1977, W[785], &C[1177]), 2)) > 0.1f))) { (void)b244(js_mcall(js_mcall(b284(js_mcall(DROP_1650, W[245], M_map, 1, Vs({ js_fn(w293, Vs({ L_1982 }), 1) })), FRONT_1649, (-0.6f)), W[246], M_concat, 1, Vs({ js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N(0.8f) }), 2), js_arr(Vs({ N(0.6f), N(0.8f) }), 2) }), 2) })), W[245], M_map, 1, Vs({ js_fn(w294, Vs({ H_1977 }), 1) })), c_1980, UNDEF); } }
if (((tru(get(h_1979, W[871], &C[1178])) && !(low_1984)) && ((num(idx(get(H_1977, W[785], &C[1179]), 2)) > (-0.4f))))) { float k_2055 = (num(L_1982) * 0.9f); (void)k_2055;
V o_2056 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.62f), N(0.4f) }), 3), js_arr(Vs({ N((-0.86f)), N(0.95f), N(0.5f) }), 3), js_arr(Vs({ N((-0.55f)), N((1.f + (0.38f * k_2055))), N(0.55f) }), 3), js_arr(Vs({ N(0.1f), N((1.02f + (0.62f * k_2055))), N(0.6f) }), 3), js_arr(Vs({ N(0.78f), N((0.98f + (0.48f * k_2055))), N(0.6f) }), 3), js_arr(Vs({ N(0.98f), N(0.98f), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N(0.74f), N(0.45f) }), 3), js_arr(Vs({ N(0.2f), N(0.66f), N(0.72f) }), 3), js_arr(Vs({ N((-0.3f)), N(0.6f), N(0.75f) }), 3) }), 9), W[245], M_map, 1, Vs({ js_fn(w295, Vs({ H_1977 }), 1) })); (void)o_2056;
(void)b244(b268(o_2056, (float)(4)), c_1980, UNDEF); }
return UNDEF;
}
static V w287(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b287((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* seg, avatar-draw.js:120 */
static V b298(V c_2064, V w_2065, V p_2922) {
V p_2066 = p_2922; (void)p_2066; (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ idx(p_2066, 0), idx(p_2066, 1) }));
if (((js_len(p_2066) == (float)(6)))) { (void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ idx(p_2066, 2), idx(p_2066, 3), idx(p_2066, 4), idx(p_2066, 5) })); } else { if (((js_len(p_2066) == (float)(8)))) { (void)({ V t_2923 = g_1618; V t_2924 = ({ V t_2925 = js_arr(nullptr, 0); js_push_all(t_2925, js_mcall(p_2066, W[251], M_slice, 1, Vs({ N((float)(2)) }))); t_2925; }); js_mcall(t_2923, W[277], M_bezierCurveTo, t_2924.o->n, t_2924.o->v); }); } else { { int i_2067 = 2; (void)i_2067; for (; (((float)(i_2067) < js_len(p_2066))); ({ auto t_2926 = (i_2067 + 2); i_2067 = t_2926; t_2926; })) { (void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ idx(p_2066, i_2067), idx(p_2066, (i_2067 + 1)) })); } } } }
set(g_1618, W[212], w_2065, &C[1180]);
set(g_1618, W[214], c_2064, &C[1181]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr);
return UNDEF;
}
static V w298(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b298((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), js_arr(n > 2 ? A + 2 : nullptr, n > 2 ? n - 2 : 0))); }
/* heart, avatar-draw.js:122 */
static V b300(float r_2073) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((float)(0)), N((r_2073 * 0.9f)) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N(((-r_2073) * 1.5f)), N(((-r_2073) * 0.1f)), N(((-r_2073) * 0.8f)), N(((-r_2073) * 1.15f)), N((float)(0)), N(((-r_2073) * 0.42f)) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N((r_2073 * 0.8f)), N(((-r_2073) * 1.15f)), N((r_2073 * 1.5f)), N(((-r_2073) * 0.1f)), N((float)(0)), N((r_2073 * 0.9f)) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
return UNDEF;
}
static V w300(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b300((n > 0 ? num(A[0]) : NAN))); }
/* other, avatar-draw.js:7 */
static V b240(V h_1704) {
return (((b238(h_1704) < 0.45f)) ? PALE_1610 : DARK_1608);
}
static V w240(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b240((n > 0 ? A[0] : UNDEF))); }
/* star, avatar-draw.js:121 */
static V b299(float r_2068, float k_2069) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
{ int i_2070 = 0; (void)i_2070; for (; ((i_2070 < 10)); i_2070++) { float a_2071 = ((((float)(i_2070) / (float)(10)) * TAU_1606) - (PI_1605 / (float)(2))); (void)a_2071;
float q_2072 = (tru((i_2070 % 2)) ? (r_2068 * k_2069) : r_2068); (void)q_2072;
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((cosf(a_2071) * q_2072)), N((sinf(a_2071) * q_2072)) })); } }
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
return UNDEF;
}
static V w299(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b299((n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 0.45f))); }
/* eye, avatar-draw.js:123 */
static V b301(V kind_2074, V m_2075, V c_2076, V skin_2077, float shut_2078, V look_2079) {
V lid_2080 = b239(skin_2077, N(0.5f)); (void)lid_2080;
V ink_2081 = (((b238(skin_2077) < 0.3f)) ? PALE_1610 : DARK_1608); (void)ink_2081;
if ((eq(kind_2074, S(W[471])))) { if (((num(m_2075) > (float)(0)))) { shut_2078 = (float)(1); }
kind_2074 = S(W[314]); }
if ((eq(kind_2074, S(W[469])))) { (void)b298(ink_2081, N(0.3f), js_arr(Vs({ N((-0.9f)), N(0.35f), N((float)(0)), N((-1.15f)), N(0.9f), N(0.35f) }), 6));
return UNDEF; }
if (((shut_2078 > 0.75f))) { (void)b298(ink_2081, N(0.24f), js_arr(Vs({ N((-0.9f)), N((float)(0)), N((float)(0)), N(0.75f), N(0.9f), N((float)(0)) }), 6));
return UNDEF; }
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ N((float)(1)), N(((float)(1) - (shut_2078 * 0.9f))) }));
V x_2082 = val((num(idx(look_2079, 0)) * 0.28f)); (void)x_2082; V y_2083 = val((num(idx(look_2079, 1)) * 0.28f)); (void)y_2083;
if ((eq(kind_2074, S(W[317])))) { if (((fabsf((b238(c_2076) - b238(skin_2077))) < 0.22f))) { (void)b245(N((float)(0)), N((float)(0)), N(1.16f), (((b238(c_2076) < 0.5f)) ? PALE_1610 : DARK_1608)); }
(void)b245(N((float)(0)), N((float)(0)), N((float)(1)), c_2076);
(void)b245(x_2082, y_2083, N(0.44f), (((b238(c_2076) < 0.6f)) ? PALE_1610 : DARK_1608)); } else { if ((eq(kind_2074, S(W[468])))) { if (((fabsf((b238(c_2076) - b238(skin_2077))) < 0.15f))) { (void)b245(N((float)(0)), N((float)(0)), N(0.72f), PALE_1610); }
(void)b245(x_2082, y_2083, N(0.55f), c_2076); } else { if ((eq(kind_2074, S(W[472])))) { (void)b300(1.25f);
set(g_1618, W[213], c_2076, &C[1182]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); } else { if ((eq(kind_2074, S(W[473])))) { (void)b245(N((float)(0)), N((float)(0)), N((float)(1)), PALE_1610);
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
{ int i_2084 = 0; (void)i_2084; for (; ((i_2084 <= 40)); i_2084++) { float a_2085 = ((((float)(i_2084) / (float)(40)) * 4.6f) * PI_1605); (void)a_2085;
float q_2086 = ((0.85f * (float)(i_2084)) / (float)(40)); (void)q_2086;
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((cosf(a_2085) * q_2086)), N((sinf(a_2085) * q_2086)) })); } }
set(g_1618, W[212], val(0.17f), &C[1183]);
set(g_1618, W[214], c_2076, &C[1184]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); } else { if ((eq(kind_2074, S(W[474])))) { (void)b245(N((float)(0)), N((float)(0)), N((float)(1)), c_2076);
{ V l_2927 = js_arr(Vs({ js_arr(Vs({ N((-0.28f)), N((-0.28f)) }), 2), js_arr(Vs({ N(0.28f), N((-0.28f)) }), 2), js_arr(Vs({ N((-0.28f)), N(0.28f) }), 2), js_arr(Vs({ N(0.28f), N(0.28f) }), 2) }), 4); if (l_2927.t != T_OBJ || l_2927.o->kind != K_ARR) js_bad("for of"); else for (int i_2928 = 0; i_2928 < l_2927.o->n; i_2928++) { V t_2929 = l_2927.o->v[i_2928]; V a_2087 = idx(t_2929, 0); (void)a_2087; V b_2088 = idx(t_2929, 1); (void)b_2088; { (void)b245(a_2087, b_2088, N(0.16f), b240(c_2076)); } } } } else { if ((eq(kind_2074, S(W[470])))) { (void)b299(1.3f, 0.45f);
set(g_1618, W[212], val(0.2f), &C[1185]);
set(g_1618, W[213], ({ auto t_2930 = c_2076; set(g_1618, W[214], t_2930, &C[1186]); t_2930; }), &C[1187]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); } else { bool almond_2089 = ((eq(kind_2074, S(W[377]))) || (eq(kind_2074, S(W[379])))); (void)almond_2089;
float R_2090 = ((eq(kind_2074, S(W[378]))) ? 1.28f : (float)(1)); (void)R_2090;
if ((almond_2089)) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-1.15f)), N((num(m_2075) * 0.22f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((-0.1f)), N((-1.25f)), N(1.15f), N(((-num(m_2075)) * 0.22f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(0.1f), N(1.1f), N((-1.15f)), N((num(m_2075) * 0.22f)) }));
set(g_1618, W[213], PALE_1610, &C[1188]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[224], M_clip, 0, nullptr); } else { (void)b245(N((float)(0)), N((float)(0)), N(R_2090), PALE_1610); }
if ((eq(kind_2074, S(W[379])))) { (void)b245(x_2082, y_2083, N(0.8f), c_2076);
(void)b246(x_2082, y_2083, N(0.2f), N(0.66f), N((float)(0)), DARK_1608); } else { (void)b245(x_2082, y_2083, N(((eq(kind_2074, S(W[378]))) ? 0.92f : 0.62f)), c_2076);
(void)b245(x_2082, y_2083, N(((eq(kind_2074, S(W[378]))) ? 0.5f : 0.32f)), (((b238(c_2076) < 0.2f)) ? S(W[872]) : DARK_1608));
(void)b245(N((num(x_2082) - (0.22f * R_2090))), N((num(y_2083) - (0.26f * R_2090))), N((0.17f * R_2090)), PALE_1610); } } } } } } }
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
if ((eq(kind_2074, S(W[346])))) { { V l_2931 = js_arr(Vs({ js_arr(Vs({ N((-0.45f)), N(0.42f) }), 2), js_arr(Vs({ N((-0.85f)), N(0.46f) }), 2), js_arr(Vs({ N((-1.25f)), N(0.4f) }), 2) }), 3); if (l_2931.t != T_OBJ || l_2931.o->kind != K_ARR) js_bad("for of"); else for (int i_2932 = 0; i_2932 < l_2931.o->n; i_2932++) { V t_2933 = l_2931.o->v[i_2932]; V a_2091 = idx(t_2933, 0); (void)a_2091; V l_2092 = idx(t_2933, 1); (void)l_2092; { V q_2093 = (((num(m_2075) > (float)(0))) ? a_2091 : N((PI_1605 - num(a_2091)))); (void)q_2093;
(void)b298(ink_2081, N(0.17f), js_arr(Vs({ N((cosf(num(q_2093)) * 1.02f)), N((sinf(num(q_2093)) * 1.02f)), N((cosf(num(q_2093)) * num(js_add(1.02f, l_2092)))), N(((sinf(num(q_2093)) * num(js_add(1.02f, l_2092))) - 0.06f)) }), 4)); } } } }
if (((eq(kind_2074, S(W[377]))) || (eq(kind_2074, S(W[346]))))) { (void)b298(ink_2081, N(0.16f), js_arr(Vs({ N((-1.12f)), N(((eq(kind_2074, S(W[377]))) ? (num(m_2075) * 0.2f) : (-0.05f))), N((-0.05f)), N(((eq(kind_2074, S(W[377]))) ? (-1.22f) : (-1.95f))), N(1.12f), N(((eq(kind_2074, S(W[377]))) ? ((-num(m_2075)) * 0.2f) : (-0.05f))) }), 6)); }
if ((eq(kind_2074, S(W[475])))) { (void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ m_2075, N((float)(1)) }));
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-1.15f)), N((-0.2f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((-1.15f)), N((-1.2f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(1.15f), N((-1.2f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(1.15f), N((-0.75f)) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], skin_2077, &C[1189]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)b298(ink_2081, N(0.17f), js_arr(Vs({ N((-1.1f)), N((-0.15f)), N(1.1f), N((-0.72f)) }), 4));
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr); }
if ((eq(kind_2074, S(W[467])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[207], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(1.06f), N(PI_1605), N(TAU_1606) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], b239(skin_2077, N(0.16f)), &C[1190]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)b298(lid_2080, N(0.15f), js_arr(Vs({ N((-1.05f)), N((float)(0)), N(1.05f), N((float)(0)) }), 4)); }
return UNDEF;
}
static V w301(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b301((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF))); }
/* brow, avatar-draw.js:142 */
static V b302(V kind_2094, V m_2095, V c_2096) {
V b_2097 = idx(js_objlit(KT[272], Vs({ js_arr(Vs({ N(0.2f), N((-0.55f)), N(0.1f), N((float)(0)), N((-0.42f)), N(0.98f), N(0.16f) }), 7), js_arr(Vs({ N(0.22f), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(0)), N((float)(1)), N((float)(0)) }), 7), js_arr(Vs({ N(0.17f), N((-0.2f)), N((-0.1f)), N(0.3f), N((-0.85f)), N(1.05f), N(0.2f) }), 7), js_arr(Vs({ N(0.4f), N((-0.15f)), N((float)(0)), N(0.1f), N((-0.4f)), N((float)(1)), N(0.14f) }), 7), js_arr(Vs({ N(0.1f), N((-0.2f)), N((float)(0)), N(0.2f), N((-0.6f)), N(1.05f), N(0.1f) }), 7), js_arr(Vs({ N(0.24f), N((-0.05f)), N(0.34f), N(0.4f), N((float)(0)), N((float)(1)), N((-0.28f)) }), 7), js_arr(Vs({ N(0.2f), N((-0.05f)), N((-0.34f)), N(0.4f), N((-0.2f)), N((float)(1)), N(0.28f) }), 7), js_arr(Vs({ N(0.3f), N((-1.6f)), N(0.02f), N((float)(0)), N((-0.3f)), N((float)(1)), N(0.1f) }), 7) }), 8), kind_2094); (void)b_2097;
if (!tru(b_2097)) { return UNDEF; }
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ m_2095, N((float)(1)) }));
if ((eq(kind_2094, S(W[319])))) { (void)b298(c_2096, idx(b_2097, 0), js_arr(Vs({ N((-0.95f)), N(0.1f), N((-0.1f)), N((-0.62f)), N(0.95f), N(0.14f) }), 6)); } else { (void)b298(c_2096, idx(b_2097, 0), js_arr(Vs({ N(((eq(kind_2094, S(W[481]))) ? (-1.35f) : (-0.95f))), js_add(idx(b_2097, 2), ((eq(kind_2094, S(W[481]))) ? 0.06f : (float)(0))), idx(b_2097, 3), idx(b_2097, 4), idx(b_2097, 5), idx(b_2097, 6) }), 6)); }
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w302(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b302((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* nose, avatar-draw.js:143 */
static V b303(V kind_2098, V c_2099, V dark_2100) {
if ((eq(kind_2098, S(W[320])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.09f), c_2099); }
if ((eq(kind_2098, S(W[383])))) { (void)b298(c_2099, N(0.07f), js_arr(Vs({ N(0.02f), N((-0.2f)), N(0.2f), N(0.1f), N((-0.05f)), N(0.1f) }), 6)); }
if ((eq(kind_2098, S(W[384])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((float)(0)), N((-0.12f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.13f), N(0.1f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((-0.13f)), N(0.1f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], ({ auto t_2934 = c_2099; set(g_1618, W[214], t_2934, &C[1191]); t_2934; }), &C[1192]);
set(g_1618, W[212], val(0.06f), &C[1193]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); }
if ((eq(kind_2098, S(W[350])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.06f)), N((-0.26f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.06f), N((-0.26f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(0.2f), N(0.2f), N((float)(0)), N(0.2f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((-0.2f)), N(0.2f), N((-0.06f)), N((-0.26f)) }));
set(g_1618, W[213], c_2099, &C[1194]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); }
if ((eq(kind_2098, S(W[463])))) { (void)b246(N((float)(0)), N(0.03f), N(0.22f), N(0.11f), N((float)(0)), c_2099);
(void)b245(N((-0.1f)), N(0.06f), N(0.035f), dark_2100);
(void)b245(N(0.1f), N(0.06f), N(0.035f), dark_2100); }
if ((eq(kind_2098, S(W[486])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.2f), S(W[328]));
(void)b245(N((-0.06f)), N((-0.07f)), N(0.05f), S(W[434])); }
if ((eq(kind_2098, S(W[379])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.11f)), N((-0.06f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.11f), N((-0.06f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((float)(0)), N(0.07f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], ({ auto t_2935 = S(W[873]); set(g_1618, W[214], t_2935, &C[1195]); t_2935; }), &C[1196]);
set(g_1618, W[212], val(0.05f), &C[1197]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr);
(void)b298(dark_2100, N(0.035f), js_arr(Vs({ N((float)(0)), N(0.08f), N((float)(0)), N(0.18f) }), 4)); }
if ((eq(kind_2098, S(W[483])))) { (void)b245(N((float)(0)), N(0.02f), N(0.21f), c_2099); }
if ((eq(kind_2098, S(W[484])))) { (void)b298(c_2099, N(0.08f), js_arr(Vs({ N((-0.04f)), N((-0.26f)), N(0.3f), N((float)(0)), N(0.16f), N(0.22f), N((-0.04f)), N(0.12f) }), 8)); }
if ((eq(kind_2098, S(W[485])))) { (void)b298(c_2099, N(0.07f), js_arr(Vs({ N((-0.12f)), N(0.04f), N((float)(0)), N((-0.14f)), N(0.12f), N(0.04f) }), 6));
(void)b245(N((-0.06f)), N(0.06f), N(0.03f), dark_2100);
(void)b245(N(0.06f), N(0.06f), N(0.03f), dark_2100); }
if ((eq(kind_2098, S(W[468])))) { (void)b245(N((-0.07f)), N(0.04f), N(0.038f), c_2099);
(void)b245(N(0.07f), N(0.04f), N(0.038f), c_2099); }
return UNDEF;
}
static V w303(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b303((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hole, avatar-draw.js:150 */
static V b305(V *E, V w_2108, float h_2109, V y_2110, V teeth_2111) {
if (y_2110.t == T_UNDEF) y_2110 = N((float)(0)); (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-num(w_2108))), y_2110 }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((num(y_2110) - (h_2109 * 0.25f))), w_2108, y_2110 }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ w_2108, js_add(y_2110, (h_2109 * 1.25f)), N((-num(w_2108))), js_add(y_2110, (h_2109 * 1.25f)), N((-num(w_2108))), y_2110 }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], E[0], &C[1198]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[224], M_clip, 0, nullptr);
(void)b246(N((float)(0)), js_add(y_2110, (h_2109 * 1.02f)), N((num(w_2108) * 0.6f)), N((h_2109 * 0.4f)), N((float)(0)), E[1]);
if (tru(teeth_2111)) { set(g_1618, W[213], PALE_1610, &C[1199]);
(void)js_mcall(g_1618, W[226], M_fillRect, 4, Vs({ N((-num(w_2108))), N((num(y_2110) - (h_2109 * 0.3f))), N(((float)(2) * num(w_2108))), N((h_2109 * 0.46f)) })); }
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
if ((!eq(E[2], E[3]))) { set(g_1618, W[212], val(0.14f), &C[1200]);
set(g_1618, W[214], E[2], &C[1201]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); }
return UNDEF;
}
static V w305(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b305(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* mouth, avatar-draw.js:149 */
static V b304(V kind_2101, V c_2102, V ink_2103, float open_2104) {
V IN_2105 = S(W[874]); (void)IN_2105;
V TONGUE_2106 = S(W[875]); (void)TONGUE_2106;
V hole_2107 = js_fn(w305, Vs({ IN_2105, TONGUE_2106, c_2102, ink_2103 }), 4); (void)hole_2107;
if ((((open_2104 > 0.15f)) && !tru(js_mcall(js_arr(Vs({ S(W[381]), S(W[491]), S(W[380]), S(W[490]) }), 4), W[244], M_includes, 1, Vs({ kind_2101 }))))) { (void)js_call(hole_2107, 3, Vs({ N((0.55f + (0.25f * open_2104))), N((0.5f + open_2104)), N((-0.1f)) }));
return UNDEF; }
if ((eq(kind_2101, S(W[321])))) { (void)b298(c_2102, N(0.17f), js_arr(Vs({ N((-0.85f)), N((-0.12f)), N((float)(0)), N(0.85f), N(0.85f), N((-0.12f)) }), 6)); }
if ((eq(kind_2101, S(W[382])))) { (void)b298(c_2102, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.18f), N(0.25f), N(0.5f), N(0.8f), N((-0.22f)) }), 6)); }
if ((eq(kind_2101, S(W[375])))) { (void)b298(c_2102, N(0.17f), js_arr(Vs({ N((-0.6f)), N(0.08f), N(0.6f), N(0.08f) }), 4)); }
if ((eq(kind_2101, S(W[492])))) { (void)b298(c_2102, N(0.17f), js_arr(Vs({ N((-0.7f)), N(0.32f), N((float)(0)), N((-0.35f)), N(0.7f), N(0.32f) }), 6)); }
if ((eq(kind_2101, S(W[489])))) { (void)b298(c_2102, N(0.17f), js_arr(Vs({ N((-0.26f)), N(0.04f), N((float)(0)), N(0.3f), N(0.26f), N(0.04f) }), 6)); }
if ((eq(kind_2101, S(W[494])))) { (void)b245(N((float)(0)), N(0.05f), N(0.26f), c_2102);
(void)b245(N((float)(0)), N(0.05f), N(0.11f), IN_2105); }
if ((eq(kind_2101, S(W[495])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.75f)), N(0.1f) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N((-0.5f)), N((-0.25f)), N((-0.3f)), N((-0.25f)), N((-0.1f)), N(0.08f) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N(0.1f), N(0.4f), N(0.3f), N(0.35f), N(0.75f), N((-0.05f)) }));
set(g_1618, W[212], val(0.17f), &C[1202]);
set(g_1618, W[214], c_2102, &C[1203]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); }
if (((eq(kind_2101, S(W[496]))) || (eq(kind_2101, S(W[497]))))) { set(g_1618, W[213], PALE_1610, &C[1204]);
if ((eq(kind_2101, S(W[496])))) { (void)js_mcall(g_1618, W[226], M_fillRect, 4, Vs({ N((-0.24f)), N((float)(0)), N(0.23f), N(0.42f) }));
(void)js_mcall(g_1618, W[226], M_fillRect, 4, Vs({ N(0.01f), N((float)(0)), N(0.23f), N(0.42f) })); } else { { V l_2936 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2936.t != T_OBJ || l_2936.o->kind != K_ARR) js_bad("for of"); else for (int i_2937 = 0; i_2937 < l_2936.o->n; i_2937++) { V m_2112 = l_2936.o->v[i_2937]; (void)m_2112; { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((num(m_2112) * 0.52f)), N(0.1f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((num(m_2112) * 0.26f)), N(0.22f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((num(m_2112) * 0.36f)), N(0.62f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); } } } }
(void)b298(c_2102, N(0.16f), js_arr(Vs({ N((-0.8f)), N((-0.1f)), N((float)(0)), N(((eq(kind_2101, S(W[497]))) ? 0.5f : 0.22f)), N(0.8f), N((-0.1f)) }), 6)); }
if ((eq(kind_2101, S(W[381])))) { (void)js_call(hole_2107, 4, Vs({ N(0.9f), N((0.95f + (0.4f * open_2104))), N((-0.15f)), N((float)(1)) })); }
if ((eq(kind_2101, S(W[491])))) { (void)b246(N((float)(0)), N(0.15f), N(0.32f), N((0.42f + (0.15f * open_2104))), N((float)(0)), IN_2105);
(void)b246(N((float)(0)), N(0.38f), N(0.2f), N(0.14f), N((float)(0)), TONGUE_2106); }
if (((eq(kind_2101, S(W[380]))) || (eq(kind_2101, S(W[493]))))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.05f), N(0.95f), N((-0.2f)) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N(0.8f), N(0.85f), N((-0.8f)), N(0.85f), N((-0.95f)), N((-0.2f)) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], PALE_1610, &C[1205]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
if ((eq(kind_2101, S(W[493])))) { (void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[224], M_clip, 0, nullptr);
set(g_1618, W[213], IN_2105, &C[1206]);
(void)js_mcall(g_1618, W[226], M_fillRect, 4, Vs({ N((-0.09f)), N((-0.3f)), N(0.2f), N(0.7f) }));
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr); }
set(g_1618, W[212], val(0.13f), &C[1207]);
set(g_1618, W[214], c_2102, &C[1208]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); }
if ((eq(kind_2101, S(W[488])))) { V q_2113 = ((eq(c_2102, ink_2103)) ? b236(c_2102, S(W[433]), N(0.45f)) : c_2102); (void)q_2113;
set(g_1618, W[213], q_2113, &C[1209]);
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((-0.3f)), N((-0.42f)), N((float)(0)), N((-0.18f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(0.3f), N((-0.42f)), N(0.72f), N(0.06f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.78f), N((-0.72f)), N(0.06f) }));
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)b298(b239(q_2113, N(0.4f)), N(0.08f), js_arr(Vs({ N((-0.6f)), N(0.07f), N((float)(0)), N(0.2f), N(0.6f), N(0.07f) }), 6)); }
if ((eq(kind_2101, S(W[490])))) { (void)b298(c_2102, N(0.17f), js_arr(Vs({ N((-0.8f)), N((-0.05f)), N((float)(0)), N(0.7f), N(0.8f), N((-0.05f)) }), 6));
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.05f)), N(0.3f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.5f), N(0.2f) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N(0.6f), N(0.95f), N(0.05f), N(1.05f), N((-0.05f)), N(0.3f) }));
set(g_1618, W[213], TONGUE_2106, &C[1210]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); }
return UNDEF;
}
static V w304(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b304((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN))); }
/* step, avatar-draw.js:51 */
static V b270(float a_1876, V l_1877) {
a_1876 = fabsf(a_1876);
{ int i_1878 = 1; (void)i_1878; for (; (((float)(i_1878) < js_len(l_1877))); i_1878++) { if (((a_1876 <= num(idx(idx(l_1877, i_1878), 0))))) { V t_2939 = idx(l_1877, (i_1878 - 1)); V x0_1879 = idx(t_2939, 0); (void)x0_1879; V y0_1880 = idx(t_2939, 1); (void)y0_1880;
V t_2940 = idx(l_1877, i_1878); V x1_1881 = idx(t_2940, 0); (void)x1_1881; V y1_1882 = idx(t_2940, 1); (void)y1_1882;
float k_1883 = ((a_1876 - num(x0_1879)) / (num(x1_1881) - num(x0_1879))); (void)k_1883;
return js_call(mix_1603, 3, Vs({ y0_1880, y1_1882, N(((k_1883 * k_1883) * ((float)(3) - ((float)(2) * k_1883)))) })); } } }
return idx(idx(l_1877, (js_len(l_1877) - (float)(1))), 1);
return UNDEF;
}
static V w270(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b270((n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:161 */
static V b308(V *E, V a_2123) {
return b270(num(a_2123), js_arr(Vs({ js_arr(Vs({ N((float)(0)), E[0] }), 2), js_arr(Vs({ N(0.42f), js_add(E[0], 0.06f) }), 2), js_arr(Vs({ N(0.75f), E[1] }), 2), js_arr(Vs({ N(1.3f), N(0.05f) }), 2), js_arr(Vs({ N(1.6f), N(0.1f) }), 2), js_arr(Vs({ N(1.62f), N((float)((-1))) }), 2), js_arr(Vs({ N(3.2f), N((float)((-1))) }), 2) }), 7));
}
static V w308(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b308(E, (n > 0 ? A[0] : UNDEF))); }
/* chin, avatar-draw.js:161 */
static V b307(V top_2121, V side_2122) {
return js_fn(w308, Vs({ top_2121, side_2122 }), 2);
}
static V w307(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b307((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:163 */
static V b309(V *E) {
return b246(N((float)(0)), N((float)(0)), N((0.07f * num(E[0]))), N((0.1f * num(E[0]))), N((float)(0)), E[1]);
}
static V w309(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b309(E)); }
/* a function, avatar-draw.js:164 */
static V b310(V *E, V t_2127) {
V q_2128 = ({ V t_2946 = E[0]; V t_2947 = ({ V t_2948 = js_arr(nullptr, 0); js_push_all(t_2948, t_2127); t_2948; }); js_mcall(t_2946, W[836], M_none, t_2947.o->n, t_2947.o->v); }); (void)q_2128;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2128, 0), idx(q_2128, 1) }));
return UNDEF;
}
static V w310(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b310(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:165 */
static V b311(V *E) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.2f)), N((-0.1f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N((-0.18f)), N(0.2f), N((-0.1f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(0.16f), N((0.32f * num(E[0]))), N((float)(0)), N((0.42f * num(E[0]))) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((-0.16f)), N((0.32f * num(E[0]))), N((-0.2f)), N((-0.1f)) }));
set(g_1618, W[213], E[1], &C[1222]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w311(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b311(E)); }
/* a function, avatar-draw.js:166 */
static V b312(V *E) {
{ V l_2949 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2949.t != T_OBJ || l_2949.o->kind != K_ARR) js_bad("for of"); else for (int i_2950 = 0; i_2950 < l_2949.o->n; i_2950++) { V m_2129 = l_2949.o->v[i_2950]; (void)m_2129; { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((float)(0)), N((-0.09f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((num(m_2129) * 0.24f)), N((-0.16f)), N(((num(m_2129) * 0.4f) * sqrtf(num(E[0])))), N(0.09f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((num(m_2129) * 0.16f)), N(0.1f), N((float)(0)), N(0.05f) }));
set(g_1618, W[213], E[1], &C[1223]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); } } }
return UNDEF;
}
static V w312(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b312(E)); }
/* a function, avatar-draw.js:167 */
static V b313(V *E) {
{ V l_2952 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2952.t != T_OBJ || l_2952.o->kind != K_ARR) js_bad("for of"); else for (int i_2953 = 0; i_2953 < l_2952.o->n; i_2953++) { V m_2130 = l_2952.o->v[i_2953]; (void)m_2130; { (void)b298(E[0], N(0.1f), js_arr(Vs({ N((float)(0)), N((float)(0)), N((num(m_2130) * 0.2f)), N(0.1f), N(((num(m_2130) * 0.42f) * num(E[1]))), N(0.12f), N(((num(m_2130) * 0.44f) * num(E[1]))), N((-0.12f)) }), 8)); } } }
return UNDEF;
}
static V w313(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b313(E)); }
/* a function, avatar-draw.js:168 */
static V b314(V *E, V p_2958) {
V x_2133 = idx(p_2958, 0); (void)x_2133; V y_2134 = idx(p_2958, 1); (void)y_2134; V q_2135 = js_mcall(E[0], W[836], M_none, 3, Vs({ N(((num(E[1]) * num(x_2133)) * sqrtf(((float)(1) - ((num(y_2134) * num(y_2134)) * 0.8f))))), y_2134, N((((num(x_2133) > 0.9f)) ? 0.05f : 0.5f)) })); (void)q_2135;
return q_2135;
return UNDEF;
}
static V w314(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b314(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:168 */
static V b315(V *E, V q_2136) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2136, 0), idx(q_2136, 1) }));
}
static V w315(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b315(E, (n > 0 ? A[0] : UNDEF))); }
/* beard, avatar-draw.js:160 */
static V b306(V B_2114, V H_2115, V L_2116) {
V kind_2117 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2114, W[767], &C[1211]), S(W[322]) })); (void)kind_2117;
V c_2118 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2114, W[767], &C[1212]), S(W[322]) })); (void)c_2118;
V l_2119 = b277(num(get(get(get(B_2114, W[767], &C[1213]), W[322], &C[1214]), W[27], &C[1215]))); (void)l_2119;
if ((eq(kind_2117, S(W[323])))) { return UNDEF; }
V chin_2120 = js_fn(w307, nullptr, 0); (void)chin_2120;
if ((eq(kind_2117, S(W[499])))) { (void)({ auto a_2941 = H_2115; auto a_2942 = js_call(chin_2120, 2, Vs({ N((-0.42f)), N((-0.3f)) })); auto a_2943 = 1.005f; auto a_2944 = b236(c_2118, idx(get(get(P_1594, W[626], &C[1216]), W[447], &C[1217]), get(get(get(B_2114, W[767], &C[1218]), W[307], &C[1219]), W[306], &C[1220])), N(0.68f)); auto a_2945 = N((float)(1)); b259(a_2941, a_2942, a_2943, a_2944, a_2945); }); }
if ((eq(kind_2117, S(W[506])))) { (void)b259(H_2115, js_call(chin_2120, 2, Vs({ N((-0.84f)), N((-0.62f)) })), (1.02f + (0.05f * num(l_2119))), c_2118, N((float)(1))); }
if ((eq(kind_2117, S(W[507])))) { (void)b258(H_2115, N((float)(0)), N((-0.79f)), (float)(1), js_fn(w309, Vs({ l_2119, c_2118 }), 2), UNDEF); }
if (((eq(kind_2117, S(W[503]))) || (eq(kind_2117, S(W[504]))))) { (void)b259(H_2115, js_call(chin_2120, 2, Vs({ N((-0.36f)), N((-0.22f)) })), ((float)(1) + (0.1f * num(l_2119))), c_2118, N((float)(1)));
if (((eq(kind_2117, S(W[504]))) && ((num(idx(get(H_2115, W[785], &C[1221]), 2)) > (-0.2f))))) { float w_2124 = 0.62f; (void)w_2124;
float d_2125 = ((0.75f * num(l_2119)) + 0.1f); (void)d_2125;
V o_2126 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-w_2124)), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N(w_2124), N((-0.6f)), N(0.62f) }), 3), js_arr(Vs({ N((w_2124 * 0.8f)), N(((float)((-1)) - (d_2125 * 0.5f))), N(0.85f) }), 3), js_arr(Vs({ N((float)(0)), N(((-1.05f) - d_2125)), N(0.95f) }), 3), js_arr(Vs({ N(((-w_2124) * 0.8f)), N(((float)((-1)) - (d_2125 * 0.5f))), N(0.85f) }), 3) }), 5), W[245], M_map, 1, Vs({ js_fn(w310, Vs({ H_2115 }), 1) })); (void)o_2126;
(void)b244(b268(o_2126, (float)(4)), c_2118, UNDEF); } }
if ((eq(kind_2117, S(W[502])))) { (void)b258(H_2115, N((float)(0)), N((-0.9f)), (float)(1), js_fn(w311, Vs({ l_2119, c_2118 }), 2), UNDEF); }
if ((((eq(kind_2117, S(W[500]))) || (eq(kind_2117, S(W[503])))) || (eq(kind_2117, S(W[504]))))) { (void)b258(H_2115, N((float)(0)), N((-0.37f)), (float)(1), js_fn(w312, Vs({ l_2119, c_2118 }), 2), UNDEF); }
if ((eq(kind_2117, S(W[501])))) { (void)b258(H_2115, N((float)(0)), N((-0.36f)), (float)(1), js_fn(w313, Vs({ c_2118, l_2119 }), 2), UNDEF); }
if ((eq(kind_2117, S(W[505])))) { { V l_2955 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2955.t != T_OBJ || l_2955.o->kind != K_ARR) js_bad("for of"); else for (int i_2956 = 0; i_2956 < l_2955.o->n; i_2956++) { V m_2131 = l_2955.o->v[i_2956]; (void)m_2131; { V o_2132 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.99f), N(0.15f) }), 2), js_arr(Vs({ N(0.99f), N(((-0.1f) - (0.3f * num(l_2119)))) }), 2), js_arr(Vs({ N(0.86f), N(((-0.12f) - (0.3f * num(l_2119)))) }), 2), js_arr(Vs({ N(0.83f), N(0.1f) }), 2) }), 4), W[245], M_map, 1, Vs({ js_fn(w314, Vs({ H_2115, m_2131 }), 2) })); (void)o_2132;
if (((num(idx(idx(o_2132, 0), 2)) > (-0.25f)))) { (void)b244(js_mcall(o_2132, W[245], M_map, 1, Vs({ js_fn(w315, Vs({ H_2115 }), 1) })), c_2118, N((0.05f * num(get(H_2115, W[834], &C[1224]))))); } } } } }
return UNDEF;
}
static V w306(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b306((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ear, avatar-draw.js:170 */
static V b316(V B_2137, V H_2138, float m_2139, V near_2140) {
V q_2141 = js_mcall(H_2138, W[836], M_none, 3, Vs({ N((m_2139 * 1.03f)), N((-0.03f)), N((-0.04f)) })); (void)q_2141;
V kind_2142 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2137, W[767], &C[1225]), S(W[160]) })); (void)kind_2142;
if ((!eq(B((num(idx(q_2141, 2)) >= 0.15f)), near_2140))) { return UNDEF; }
float s_2143 = (num(b278(num(get(get(get(B_2137, W[767], &C[1226]), W[160], &C[1227]), W[24], &C[1228])))) * 0.22f); (void)s_2143;
V c_2144 = b239(idx(get(get(P_1594, W[626], &C[1229]), W[447], &C[1230]), get(get(get(B_2137, W[767], &C[1231]), W[307], &C[1232]), W[306], &C[1233])), N((tru(near_2140) ? 0.1f : 0.05f))); (void)c_2144;
V o_2145 = js_mcall(H_2138, W[835], M_none, 2, Vs({ idx(q_2141, 0), idx(q_2141, 1) })); (void)o_2145;
V w_2146 = js_call(mix_1603, 3, Vs({ N(0.72f), N((float)(1)), N(fabsf(num(idx(get(H_2138, W[785], &C[1234]), 0)))) })); (void)w_2146;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(o_2145, 0), idx(o_2145, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ get(H_2138, W[833], &C[1235]) }));
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ N((s_2143 * num(get(H_2138, W[834], &C[1236])))), N((s_2143 * num(get(H_2138, W[834], &C[1237])))) }));
if ((eq(kind_2142, S(W[376])))) { int d_2147 = (((num(idx(q_2141, 0)) >= (float)(0))) ? 1 : (-1)); (void)d_2147;
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N(((float)((-d_2147)) * 0.5f)), N(0.8f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2147) * 1.2f)), N(0.6f), N(((float)(d_2147) * 1.7f)), N((-1.7f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(((float)(d_2147) * 0.1f)), N((-1.1f)), N(((float)((-d_2147)) * 0.6f)), N((-0.6f)) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], c_2144, &C[1238]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); } else { (void)b246(N((float)(0)), N((float)(0)), w_2146, N(1.12f), N((float)(0)), c_2144); }
if (tru(near_2140)) { (void)b246(N((float)(0)), N((float)(0)), N((num(w_2146) * 0.5f)), N(0.6f), N((float)(0)), b239(c_2144, N(0.18f))); }
if ((eq(kind_2142, S(W[517])))) { (void)b245(N((float)(0)), N(1.25f), N(0.34f), S(W[876])); }
if ((eq(kind_2142, S(W[518])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[207], M_arc, 5, Vs({ N((float)(0)), N(1.9f), N(0.8f), N((float)(0)), N(TAU_1606) }));
set(g_1618, W[212], val(0.24f), &C[1239]);
set(g_1618, W[214], S(W[876]), &C[1240]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); }
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w316(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b316((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:174 */
static V b318(V *E) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.95f)), N((-0.55f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.95f), N((-0.55f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(0.95f), N(0.95f), N((float)(0)), N(0.95f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((-0.95f)), N(0.95f), N((-0.95f)), N((-0.55f)) }));
set(g_1618, W[213], E[0], &C[1249]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w318(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b318(E)); }
/* a function, avatar-draw.js:175 */
static V b319(V *E, V p_2959) {
V a_2164 = idx(p_2959, 0); (void)a_2164; V y_2165 = idx(p_2959, 1); (void)y_2165; return js_mcall(E[0], W[836], M_none, 3, Vs({ N((sinf(num(a_2164)) * 1.04f)), y_2165, N((cosf(num(a_2164)) * 1.04f)) }));
}
static V w319(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b319(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static bool b320(V q_2166) {
return ((num(idx(q_2166, 2)) > (-0.05f)));
}
static V w320(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b320((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:175 */
static V b321(V *E, V q_2167) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2167, 0), idx(q_2167, 1) }));
}
static V w321(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b321(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:176 */
static V b322(V *E) {
bool dark_2169 = (((eq(E[0], S(W[520]))) || (eq(E[0], S(W[470])))) || (eq(E[0], S(W[472])))); (void)dark_2169;
if ((eq(E[0], S(W[462])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[235], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.8f)), N(1.9f), N(1.6f), N(0.3f) })); } else { if ((eq(E[0], S(W[521])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N(((-num(E[1])) * 0.9f)), N((-0.35f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 0.2f)), N((-0.85f)), N((num(E[1]) * 1.35f)), N((-1.05f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((num(E[1]) * 1.1f)), N(0.75f), N((float)(0)), N(0.8f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(((-num(E[1])) * 0.95f)), N(0.75f), N(((-num(E[1])) * 0.9f)), N((-0.35f)) })); } else { if ((eq(E[0], S(W[522])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[207], M_arc, 5, Vs({ N((float)(0)), N(0.05f), N(0.92f), N((float)(0)), N(PI_1605) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr); } else { if ((eq(E[0], S(W[520])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((float)((-1))), N((-0.6f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((float)(1)), N((-0.6f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(1.1f), N(0.85f), N((float)(0)), N(0.85f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((-1.1f)), N(0.85f), N((float)((-1))), N((-0.6f)) })); } else { if ((eq(E[0], S(W[470])))) { (void)b299(1.35f, 0.55f); } else { if ((eq(E[0], S(W[472])))) { (void)b300(1.25f); } else { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[207], M_arc, 5, Vs({ N((float)(0)), N((float)(0)), N(0.95f), N((float)(0)), N(TAU_1606) })); } } } } } }
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], ((dark_2169) ? E[2] : E[3]), &C[1254]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
set(g_1618, W[212], val(0.17f), &C[1255]);
set(g_1618, W[214], E[2], &C[1256]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr);
if ((dark_2169)) { (void)b298(S(W[878]), N(0.12f), js_arr(Vs({ N((-0.5f)), N(0.1f), N((-0.1f)), N((-0.35f)) }), 4)); }
return UNDEF;
}
static V w322(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b322(E)); }
/* glasses, avatar-draw.js:173 */
static V b317(V B_2148, V H_2149) {
V kind_2150 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2148, W[767], &C[1241]), S(W[324]) })); (void)kind_2150;
if ((eq(kind_2150, S(W[323])))) { return UNDEF; }
V c_2151 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2148, W[767], &C[1242]), S(W[324]) })); (void)c_2151;
V s_2152 = js_call(mix_1603, 3, Vs({ N(0.78f), N(1.25f), get(get(get(B_2148, W[767], &C[1243]), W[324], &C[1244]), W[24], &C[1245]) })); (void)s_2152;
float X_2153 = (0.4f * num(js_call(mix_1603, 3, Vs({ N(0.86f), N(1.16f), get(get(get(B_2148, W[767], &C[1246]), W[316], &C[1247]), W[28], &C[1248]) })))); (void)X_2153;
V glass_2154 = S(W[877]); (void)glass_2154;
if ((eq(kind_2150, S(W[526])))) { (void)b258(H_2149, N((-X_2153)), N(0.06f), (0.4f * num(s_2152)), js_fn(w318, Vs({ c_2151 }), 1), UNDEF);
V o_2155 = js_arr(nullptr, 0); (void)o_2155;
{ int i_2156 = 0; (void)i_2156; for (; ((i_2156 <= 14)); i_2156++) { V a_2157 = js_call(mix_1603, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2156) / (float)(14))) })); (void)a_2157;
V q_2158 = js_mcall(H_2149, W[836], M_none, 3, Vs({ N((sinf(num(a_2157)) * 1.02f)), N((0.22f + ((0.22f * num(a_2157)) / 1.5f))), N((cosf(num(a_2157)) * 1.f)) })); (void)q_2158;
if (((num(idx(q_2158, 2)) > (float)(0)))) { (void)js_mcall(o_2155, W[219], M_push, 1, Vs({ js_mcall(H_2149, W[835], M_none, 2, Vs({ idx(q_2158, 0), idx(q_2158, 1) })) })); } } }
(void)b243(o_2155, N((0.06f * num(get(H_2149, W[834], &C[1250])))), c_2151, UNDEF);
return UNDEF; }
if (((eq(kind_2150, S(W[524]))) || (eq(kind_2150, S(W[525]))))) { V o_2159 = js_arr(nullptr, 0); (void)o_2159;
{ int i_2161 = 0; (void)i_2161; for (; ((i_2161 <= 10)); i_2161++) { V a_2162 = js_call(mix_1603, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2161) / (float)(10))) })); (void)a_2162;
(void)js_mcall(o_2159, W[219], M_push, 1, Vs({ js_arr(Vs({ a_2162, N(((0.3f * num(s_2152)) + 0.06f)) }), 2) })); } }
{ int i_2163 = 10; (void)i_2163; for (; ((i_2163 >= 0)); i_2163--) { (void)js_mcall(o_2159, W[219], M_push, 1, Vs({ js_arr(Vs({ js_call(mix_1603, 3, Vs({ N((-1.25f)), N(1.25f), N(((float)(i_2163) / (float)(10))) })), N(((((-0.24f) * num(s_2152)) + 0.06f) + (0.1f * expf(((-powr((float)((i_2163 - 5)), (float)(2))) / (float)(2)))))) }), 2) })); } }
V p_2160 = js_mcall(js_mcall(js_mcall(o_2159, W[245], M_map, 1, Vs({ js_fn(w319, Vs({ H_2149 }), 1) })), W[250], M_filter, 1, Vs({ js_fn(w320, nullptr, 0) })), W[245], M_map, 1, Vs({ js_fn(w321, Vs({ H_2149 }), 1) })); (void)p_2160;
if ((eq(kind_2150, S(W[525])))) { (void)b244(p_2160, c_2151, N((0.16f * num(get(H_2149, W[834], &C[1251])))));
(void)b244(p_2160, b236(c_2151, S(W[404]), N(0.75f)), N((0.01f * num(get(H_2149, W[834], &C[1252]))))); } else { (void)b244(p_2160, c_2151, N((0.04f * num(get(H_2149, W[834], &C[1253]))))); }
return UNDEF; }
{ V l_2960 = ((eq(kind_2150, S(W[523]))) ? js_arr(Vs({ N((float)(1)) }), 1) : js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2)); if (l_2960.t != T_OBJ || l_2960.o->kind != K_ARR) js_bad("for of"); else for (int i_2961 = 0; i_2961 < l_2960.o->n; i_2961++) { V m_2168 = l_2960.o->v[i_2961]; (void)m_2168; { (void)b258(H_2149, N((num(m_2168) * X_2153)), N(0.06f), (0.4f * num(s_2152)), js_fn(w322, Vs({ kind_2150, m_2168, c_2151, glass_2154 }), 4), UNDEF); } } }
if ((eq(kind_2150, S(W[523])))) { V p_2170 = js_arr(Vs({ js_mcall(H_2149, W[837], M_none, 3, Vs({ N((X_2153 + (0.36f * num(s_2152)))), N((-0.05f)), N(0.85f) })), js_mcall(H_2149, W[837], M_none, 3, Vs({ N((X_2153 + 0.5f)), N((-0.5f)), N(0.7f) })), js_mcall(H_2149, W[837], M_none, 3, Vs({ N((X_2153 + 0.45f)), N((-1.05f)), N(0.5f) })) }), 3); (void)p_2170;
if (((num(idx(get(H_2149, W[785], &C[1257]), 2)) > 0.1f))) { (void)b243(p_2170, N((0.035f * num(get(H_2149, W[834], &C[1258])))), c_2151, UNDEF); }
return UNDEF; }
if (((num(idx(get(H_2149, W[785], &C[1259]), 2)) > 0.1f))) { (void)b243(js_arr(Vs({ js_mcall(H_2149, W[837], M_none, 3, Vs({ N(((-X_2153) + (0.37f * num(s_2152)))), N(0.1f), N(0.96f) })), js_mcall(H_2149, W[837], M_none, 3, Vs({ N((float)(0)), N(0.15f), N(1.02f) })), js_mcall(H_2149, W[837], M_none, 3, Vs({ N((X_2153 - (0.37f * num(s_2152)))), N(0.1f), N(0.96f) })) }), 3), N((0.075f * num(get(H_2149, W[834], &C[1260])))), c_2151, UNDEF); }
{ V l_2963 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2963.t != T_OBJ || l_2963.o->kind != K_ARR) js_bad("for of"); else for (int i_2964 = 0; i_2964 < l_2963.o->n; i_2964++) { V m_2171 = l_2963.o->v[i_2964]; (void)m_2171; { V a_2172 = js_mcall(H_2149, W[836], M_none, 3, Vs({ N((num(m_2171) * (X_2153 + (0.37f * num(s_2152))))), N(0.12f), N(0.8f) })); (void)a_2172;
V b_2173 = js_mcall(H_2149, W[836], M_none, 3, Vs({ N((num(m_2171) * 1.02f)), N(0.06f), N((float)(0)) })); (void)b_2173;
if ((((num(idx(a_2172, 2)) > 0.1f)) || ((num(idx(b_2173, 2)) > 0.2f)))) { V p_2174 = js_mcall(H_2149, W[835], M_none, 2, Vs({ idx(a_2172, 0), idx(a_2172, 1) })); (void)p_2174;
V q_2175 = js_mcall(H_2149, W[835], M_none, 2, Vs({ idx(b_2173, 0), idx(b_2173, 1) })); (void)q_2175;
if (((num(idx(a_2172, 2)) > (-0.2f)))) { (void)b243(js_arr(Vs({ p_2174, q_2175 }), 2), N((0.07f * num(get(H_2149, W[834], &C[1261])))), c_2151, UNDEF); } } } } }
return UNDEF;
}
static V w317(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b317((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:185 */
static V b324(V *E) {
if ((eq(E[0], S(W[509])))) { (void)b246(N((float)(0)), N((float)(0)), N(0.95f), N(0.62f), N((float)(0)), b236(E[1], E[2], N(0.5f))); }
if ((eq(E[0], S(W[510])))) { { V l_2969 = js_arr(Vs({ js_arr(Vs({ N((-0.6f)), N((-0.2f)) }), 2), js_arr(Vs({ N((-0.1f)), N((-0.35f)) }), 2), js_arr(Vs({ N(0.4f), N((-0.1f)) }), 2), js_arr(Vs({ N((-0.3f)), N(0.25f) }), 2), js_arr(Vs({ N(0.2f), N(0.35f) }), 2) }), 5); if (l_2969.t != T_OBJ || l_2969.o->kind != K_ARR) js_bad("for of"); else for (int i_2970 = 0; i_2970 < l_2969.o->n; i_2970++) { V t_2971 = l_2969.o->v[i_2970]; V x_2184 = idx(t_2971, 0); (void)x_2184; V y_2185 = idx(t_2971, 1); (void)y_2185; { (void)b245(N((num(E[3]) * num(x_2184))), y_2185, N(0.12f), E[4]); } } } }
if ((eq(E[0], S(W[512])))) { (void)b298(E[2], N(0.34f), js_arr(Vs({ N((-0.9f)), N((-0.2f)), N(0.9f), N((-0.2f)) }), 4));
(void)b298(E[2], N(0.34f), js_arr(Vs({ N((-0.8f)), N(0.4f), N(0.8f), N(0.4f) }), 4)); }
if ((eq(E[0], S(W[470])))) { (void)b299((float)(1), 0.45f);
set(g_1618, W[213], E[2], &C[1267]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); }
if ((eq(E[0], S(W[514])))) { { V l_2972 = js_arr(Vs({ N((-0.4f)), N(0.1f), N(0.6f) }), 3); if (l_2972.t != T_OBJ || l_2972.o->kind != K_ARR) js_bad("for of"); else for (int i_2973 = 0; i_2973 < l_2972.o->n; i_2973++) { V y_2186 = l_2972.o->v[i_2973]; (void)y_2186; { (void)b298(E[4], N(0.13f), js_arr(Vs({ N(((-num(E[3])) * 0.3f)), N((0.1f + (num(y_2186) * 0.3f))), N((num(E[3]) * 1.4f)), y_2186 }), 4)); } } } }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[511]))))) { (void)b245(N((-0.5f)), N(0.75f), N(0.2f), E[4]); }
if ((((num(E[3]) > (float)(0))) && (eq(E[0], S(W[513]))))) { (void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ N((-0.5f)) }));
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[235], M_roundRect, 5, Vs({ N((-0.95f)), N((-0.34f)), N(1.9f), N(0.68f), N(0.34f) }));
set(g_1618, W[213], S(W[881]), &C[1268]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
set(g_1618, W[213], E[2], &C[1269]);
(void)js_mcall(g_1618, W[226], M_fillRect, 4, Vs({ N((-0.32f)), N((-0.34f)), N(0.64f), N(0.68f) }));
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr); }
if ((((num(E[3]) < (float)(0))) && (eq(E[0], S(W[515]))))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N(0.3f), N((-0.6f)) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N((float)(1)), N(0.4f), N(0.7f), N(0.8f), N(0.3f), N(0.8f) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N((-0.1f)), N(0.8f), N((-0.4f)), N(0.4f), N(0.3f), N((-0.6f)) }));
set(g_1618, W[213], S(W[439]), &C[1270]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); }
return UNDEF;
}
static V w324(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b324(E)); }
/* marks, avatar-draw.js:183 */
static V b323(V B_2176, V H_2177, V skin_2178) {
V kind_2179 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2176, W[767], &C[1262]), S(W[338]) })); (void)kind_2179;
if ((eq(kind_2179, S(W[323])))) { return UNDEF; }
V c_2180 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2176, W[767], &C[1263]), S(W[338]) })); (void)c_2180;
V s_2181 = b278(num(get(get(get(B_2176, W[767], &C[1264]), W[338], &C[1265]), W[24], &C[1266]))); (void)s_2181;
V ink_2182 = (((b238(skin_2178) < 0.3f)) ? b236(skin_2178, S(W[879]), N(0.6f)) : b236(skin_2178, S(W[880]), N(0.55f))); (void)ink_2182;
{ V l_2966 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2966.t != T_OBJ || l_2966.o->kind != K_ARR) js_bad("for of"); else for (int i_2967 = 0; i_2967 < l_2966.o->n; i_2967++) { V m_2183 = l_2966.o->v[i_2967]; (void)m_2183; { (void)b258(H_2177, N((num(m_2183) * 0.58f)), N((-0.24f)), (0.2f * num(s_2181)), js_fn(w324, Vs({ kind_2179, skin_2178, c_2180, m_2183, ink_2182 }), 5), UNDEF); } } }
return UNDEF;
}
static V w323(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b323((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b326(V *E, V b_2193) {
return b323(b_2193, E[0], E[1]);
}
static V w326(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b326(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:192 */
static V b327(V *E, V b_2194) {
return b306(b_2194, E[0], UNDEF);
}
static V w327(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b327(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:193 */
static V b329(V *E) {
return b304(js_mcall(P_1594, W[23], M_none, 2, Vs({ get(E[0], W[767], &C[1282]), S(W[77]) })), E[1], E[2], num(get(get(E[3], W[195], &C[1283]), W[102], &C[1284])));
}
static V w329(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b329(E)); }
/* a function, avatar-draw.js:193 */
static V b328(V *E, V b_2195) {
V c_2196 = ({ auto t_2975 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2195, W[767], &C[1278]), S(W[77]) })); tru(t_2975) ? t_2975 : E[0]; }); (void)c_2196;
(void)b258(E[1], N((float)(0)), N((-0.56f)), (0.36f * num(js_call(mix_1603, 3, Vs({ N(0.66f), N(1.4f), get(get(get(b_2195, W[767], &C[1279]), W[77], &C[1280]), W[24], &C[1281]) })))), js_fn(w329, Vs({ b_2195, c_2196, E[0], E[2] }), 4), UNDEF);
return UNDEF;
}
static V w328(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b328(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:194 */
static V b331(V *E) {
return ({ auto a_2981 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(E[0], W[767], &C[1291]), S(W[316]) })); auto a_2982 = E[1]; auto a_2983 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(E[0], W[767], &C[1292]), S(W[316]) })); auto a_2984 = E[2]; auto a_2985 = mx(num(get(get(E[3], W[195], &C[1293]), W[202], &C[1294])), num(({ auto t_2979 = get(E[3], W[882], &C[1295]); tru(t_2979) ? t_2979 : N((float)(0)); }))); auto a_2986 = ({ auto t_2980 = get(E[3], W[103], &C[1296]); tru(t_2980) ? t_2980 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); b301(a_2981, a_2982, a_2983, a_2984, a_2985, a_2986); });
}
static V w331(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b331(E)); }
/* a function, avatar-draw.js:194 */
static V b330(V *E, V b_2197) {
float X_2198 = (0.4f * num(js_call(mix_1603, 3, Vs({ N(0.78f), N(1.24f), get(get(get(b_2197, W[767], &C[1285]), W[316], &C[1286]), W[28], &C[1287]) })))); (void)X_2198;
float s_2199 = (0.285f * num(js_call(mix_1603, 3, Vs({ N(0.68f), N(1.36f), get(get(get(b_2197, W[767], &C[1288]), W[316], &C[1289]), W[24], &C[1290]) })))); (void)s_2199;
{ V l_2976 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2976.t != T_OBJ || l_2976.o->kind != K_ARR) js_bad("for of"); else for (int i_2977 = 0; i_2977 < l_2976.o->n; i_2977++) { V m_2200 = l_2976.o->v[i_2977]; (void)m_2200; { (void)b258(E[0], N((num(m_2200) * X_2198)), N(0.06f), s_2199, js_fn(w331, Vs({ b_2197, m_2200, E[1], E[2] }), 4), UNDEF); } } }
return UNDEF;
}
static V w330(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b330(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:195 */
static V b333(V *E) {
return b302(E[0], E[1], E[2].o->v[0]);
}
static V w333(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b333(E)); }
/* a function, avatar-draw.js:195 */
static V b332(V *E, V b_2201) {
V kind_2202 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2201, W[767], &C[1297]), S(W[318]) })); (void)kind_2202;
Obj *c_2203 = box(js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2201, W[767], &C[1298]), S(W[318]) })));
if (((fabsf((b238(c_2203->v[0]) - b238(E[0]))) < 0.1f))) { bset(c_2203, b236(c_2203->v[0], ((tru(E[1])) ? PALE_1610 : DARK_1608), N(0.4f))); }
float up_2204 = ((0.44f + (0.1f * (num(get(get(get(b_2201, W[767], &C[1299]), W[316], &C[1300]), W[24], &C[1301])) - 0.5f))) + (0.1f * num(get(get(E[2], W[195], &C[1302]), W[102], &C[1303])))); (void)up_2204;
float X_2205 = (0.42f * num(js_call(mix_1603, 3, Vs({ N(0.86f), N(1.16f), get(get(get(b_2201, W[767], &C[1304]), W[316], &C[1305]), W[28], &C[1306]) })))); (void)X_2205;
{ V l_2987 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2987.t != T_OBJ || l_2987.o->kind != K_ARR) js_bad("for of"); else for (int i_2988 = 0; i_2988 < l_2987.o->n; i_2988++) { V m_2206 = l_2987.o->v[i_2988]; (void)m_2206; { (void)b258(E[3], N((num(m_2206) * X_2205)), N(up_2204), (0.27f * num(js_call(mix_1603, 3, Vs({ N(0.7f), N(1.35f), get(get(get(b_2201, W[767], &C[1307]), W[318], &C[1308]), W[24], &C[1309]) })))), js_fn(w333, Vs({ kind_2202, m_2206, O(c_2203) }), 3), UNDEF); } } }
return UNDEF;
}
static V w332(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b332(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:196 */
static V b335(V *E) {
return ({ auto a_2990 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(E[0], W[767], &C[1313]), S(W[78]) })); auto a_2991 = E[1]; auto a_2992 = b239(E[1], N(0.45f)); b303(a_2990, a_2991, a_2992); });
}
static V w335(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b335(E)); }
/* a function, avatar-draw.js:196 */
static V b334(V *E, V b_2207) {
V c_2208 = ((tru(E[0])) ? b236(E[1], S(W[879]), N(0.4f)) : b239(E[1], N(0.3f))); (void)c_2208;
(void)b258(E[2], N((float)(0)), N((-0.22f)), num(b278(num(get(get(get(b_2207, W[767], &C[1310]), W[78], &C[1311]), W[24], &C[1312])))), js_fn(w335, Vs({ b_2207, c_2208 }), 2), N(1.06f));
return UNDEF;
}
static V w334(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b334(E, (n > 0 ? A[0] : UNDEF))); }
/* face, avatar-draw.js:190 */
static V b325(V B_2187, V L_2188) {
V H_2189 = get(B_2187, W[461], &C[1271]); (void)H_2189;
V skin_2190 = idx(get(get(P_1594, W[626], &C[1272]), W[447], &C[1273]), get(get(get(B_2187, W[767], &C[1274]), W[307], &C[1275]), W[306], &C[1276])); (void)skin_2190;
bool dark_2191 = (b238(skin_2190) < 0.3f); (void)dark_2191;
V ink_2192 = ((dark_2191) ? b236(skin_2190, S(W[879]), N(0.62f)) : b236(skin_2190, S(W[880]), N(0.62f))); (void)ink_2192;
if (((num(idx(get(H_2189, W[785], &C[1277]), 2)) < (-0.45f)))) { return UNDEF; }
(void)js_call(L_2188, 2, Vs({ S(W[338]), js_fn(w326, Vs({ H_2189, skin_2190 }), 2) }));
(void)js_call(L_2188, 2, Vs({ S(W[322]), js_fn(w327, Vs({ H_2189 }), 1) }));
(void)js_call(L_2188, 2, Vs({ S(W[77]), js_fn(w328, Vs({ ink_2192, H_2189, B_2187 }), 3) }));
(void)js_call(L_2188, 2, Vs({ S(W[316]), js_fn(w330, Vs({ H_2189, skin_2190, B_2187 }), 3) }));
(void)js_call(L_2188, 2, Vs({ S(W[318]), js_fn(w332, Vs({ skin_2190, val(dark_2191), B_2187, H_2189 }), 4) }));
(void)js_call(L_2188, 2, Vs({ S(W[78]), js_fn(w334, Vs({ val(dark_2191), skin_2190, H_2189 }), 3) }));
return UNDEF;
}
static V w325(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b325((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* cup, avatar-draw.js:202 */
static V b337(V *E, float m_2220, float x_2221, float w_2222, float h_2223, float d_2224, V col_2225, float round_2226) {
V q_2227 = js_mcall(E[0], W[836], M_none, 3, Vs({ N((m_2220 * x_2221)), N((-0.04f)), N((float)(0)) })); (void)q_2227;
V o_2228 = js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2227, 0), idx(q_2227, 1) })); (void)o_2228;
float W_2229 = (((w_2222 * fabsf(num(idx(get(E[0], W[92], &C[1322]), 0)))) + (d_2224 * fabsf(num(idx(get(E[0], W[785], &C[1323]), 0))))) * num(get(E[0], W[834], &C[1324]))); (void)W_2229;
float T_2230 = (h_2223 * num(get(E[0], W[834], &C[1325]))); (void)T_2230;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(o_2228, 0), idx(o_2228, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ get(E[0], W[833], &C[1326]) }));
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[235], M_roundRect, 5, Vs({ N(((-W_2229) / (float)(2))), N(((-T_2230) / (float)(2))), N(W_2229), N(T_2230), N(((mn(W_2229, T_2230) / (float)(2)) * round_2226)) }));
set(g_1618, W[213], col_2225, &C[1327]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w337(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b337(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? num(A[4]) : NAN), (n > 5 ? A[5] : UNDEF), (n > 6 ? num(A[6]) : NAN))); }
/* a function, avatar-draw.js:205 */
static V b338(V *E, V p_2999) {
V x_2246 = idx(p_2999, 0); (void)x_2246; V y_2247 = idx(p_2999, 1); (void)y_2247; V q_2248 = js_mcall(E[0], W[836], M_none, 3, Vs({ N((num(E[1]) * num(x_2246))), y_2247, N((float)(0)) })); (void)q_2248;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2248, 0), idx(q_2248, 1) }));
return UNDEF;
}
static V w338(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b338(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:205 */
static V b339(V *E, V p_3000) {
V x_2249 = idx(p_3000, 0); (void)x_2249; V y_2250 = idx(p_3000, 1); (void)y_2250; V q_2251 = js_mcall(E[0], W[836], M_none, 3, Vs({ N((num(E[1]) * num(x_2249))), y_2250, N(0.05f) })); (void)q_2251;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2251, 0), idx(q_2251, 1) }));
return UNDEF;
}
static V w339(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b339(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b340(V *E, V t_2257) {
return ({ V t_3004 = E[0]; V t_3005 = ({ V t_3006 = js_arr(nullptr, 0); js_push_all(t_3006, t_2257); t_3006; }); js_mcall(t_3004, W[836], M_none, t_3005.o->n, t_3005.o->v); });
}
static V w340(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b340(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:208 */
static V b341(V *E, V t_2259) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(t_2259, 0), idx(t_2259, 1) }));
}
static V w341(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b341(E, (n > 0 ? A[0] : UNDEF))); }
/* phones, avatar-draw.js:200 */
static V b336(V B_2209, V H_2210, V back_2211) {
V kind_2212 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2209, W[767], &C[1314]), S(W[325]) })); (void)kind_2212;
if ((eq(kind_2212, S(W[323])))) { return UNDEF; }
V c_2213 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2209, W[767], &C[1315]), S(W[325]) })); (void)c_2213;
V s_2214 = b278(num(get(get(get(B_2209, W[767], &C[1316]), W[325], &C[1317]), W[24], &C[1318]))); (void)s_2214;
V hat_2215 = idx(HATS_1641, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2209, W[767], &C[1319]), S(W[158]) }))); (void)hat_2215;
V hair_2216 = idx(HAIR_1640, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2209, W[767], &C[1320]), S(W[159]) }))); (void)hair_2216;
float R_2217 = (tru(get(hair_2216, W[859], &C[1321])) ? 1.3f : 1.17f); (void)R_2217;
V soft_2218 = b239(c_2213, N(0.3f)); (void)soft_2218;
V cup_2219 = js_fn(w337, Vs({ H_2210 }), 1); (void)cup_2219;
if (((eq(kind_2212, S(W[528]))) || (eq(kind_2212, S(W[529]))))) { { V l_2993 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2993.t != T_OBJ || l_2993.o->kind != K_ARR) js_bad("for of"); else for (int i_2994 = 0; i_2994 < l_2993.o->n; i_2994++) { V m_2231 = l_2993.o->v[i_2994]; (void)m_2231; { V q_2232 = js_mcall(H_2210, W[836], M_none, 3, Vs({ N((num(m_2231) * 1.02f)), N((-0.06f)), N(0.06f) })); (void)q_2232;
if ((!eq(B((num(idx(q_2232, 2)) < (-0.12f))), back_2211))) { continue; }
V o_2233 = js_mcall(H_2210, W[835], M_none, 2, Vs({ idx(q_2232, 0), idx(q_2232, 1) })); (void)o_2233;
V e_2234 = js_mcall(H_2210, W[835], M_none, 2, Vs({ idx(q_2232, 0), N((num(idx(q_2232, 1)) - (0.3f * num(s_2214)))) })); (void)e_2234;
if ((eq(kind_2212, S(W[528])))) { (void)b243(js_arr(Vs({ o_2233, e_2234 }), 2), N(((0.11f * num(s_2214)) * num(get(H_2210, W[834], &C[1328])))), c_2213, UNDEF); }
(void)b245(idx(o_2233, 0), idx(o_2233, 1), N(((0.12f * num(s_2214)) * num(get(H_2210, W[834], &C[1329])))), c_2213); } } }
return UNDEF; }
if ((!tru(back_2211) && (!eq(kind_2212, S(W[864]))))) { V o_2235 = js_arr(nullptr, 0); (void)o_2235;
float sq_2236 = ((eq(kind_2212, S(W[462]))) ? 0.55f : (float)(1)); (void)sq_2236;
float w_2237 = ((((eq(kind_2212, S(W[489]))) ? 0.07f : ((eq(kind_2212, S(W[462]))) ? 0.1f : 0.13f)) * sqrtf(num(s_2214))) * num(get(H_2210, W[834], &C[1330]))); (void)w_2237;
{ int i_2238 = 0; (void)i_2238; for (; ((i_2238 <= 28)); i_2238++) { float a_2239 = (((float)(i_2238) / (float)(28)) * PI_1605); (void)a_2239;
float ca_2240 = cosf(a_2239); (void)ca_2240;
float sa_2241 = sinf(a_2239); (void)sa_2241;
V q_2242 = js_mcall(H_2210, W[836], M_none, 3, Vs({ N(((sgn(ca_2240) * powr(fabsf(ca_2240), sq_2236)) * R_2217)), N((powr(sa_2241, sq_2236) * (R_2217 + 0.02f))), N((float)(0)) })); (void)q_2242;
if (((eq(hat_2215, N((float)(1)))) && ((sa_2241 > 0.5f)))) { if (tru(js_len(o_2235))) { (void)b243(o_2235, N(w_2237), c_2213, UNDEF); }
js_set(o_2235, W[883], val(0), &C[1331]);
continue; }
(void)js_mcall(o_2235, W[219], M_push, 1, Vs({ js_mcall(H_2210, W[835], M_none, 2, Vs({ idx(q_2242, 0), idx(q_2242, 1) })) })); } }
(void)b243(o_2235, N(w_2237), c_2213, UNDEF);
if (((eq(kind_2212, S(W[531]))) && (!eq(hat_2215, N((float)(1)))))) { { V l_2996 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_2996.t != T_OBJ || l_2996.o->kind != K_ARR) js_bad("for of"); else for (int i_2997 = 0; i_2997 < l_2996.o->n; i_2997++) { V m_2243 = l_2996.o->v[i_2997]; (void)m_2243; { V a_2244 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.28f), N(1.1f) }), 2), js_arr(Vs({ N(0.88f), N(0.78f) }), 2), js_arr(Vs({ N(0.86f), N(1.55f) }), 2) }), 3), W[245], M_map, 1, Vs({ js_fn(w338, Vs({ H_2210, m_2243 }), 2) })); (void)a_2244;
(void)b244(a_2244, c_2213, N((0.1f * num(get(H_2210, W[834], &C[1332])))));
V z_2245 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.45f), N(1.12f) }), 2), js_arr(Vs({ N(0.76f), N(0.96f) }), 2), js_arr(Vs({ N(0.76f), N(1.34f) }), 2) }), 3), W[245], M_map, 1, Vs({ js_fn(w339, Vs({ H_2210, m_2243 }), 2) })); (void)z_2245;
if (((num(idx(get(H_2210, W[785], &C[1333]), 2)) > (float)(0)))) { (void)b244(z_2245, b236(c_2213, S(W[444]), N(0.7f)), N((0.03f * num(get(H_2210, W[834], &C[1334]))))); } } } } } }
{ V l_3001 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3001.t != T_OBJ || l_3001.o->kind != K_ARR) js_bad("for of"); else for (int i_3002 = 0; i_3002 < l_3001.o->n; i_3002++) { V m_2252 = l_3001.o->v[i_3002]; (void)m_2252; { V z_2253 = idx(js_mcall(H_2210, W[836], M_none, 3, Vs({ N((num(m_2252) * 1.2f)), N((float)(0)), N((float)(0)) })), 2); (void)z_2253;
if ((!eq(B((num(z_2253) < (-0.25f))), back_2211))) { continue; }
if ((eq(kind_2212, S(W[489])))) { (void)js_call(cup_2219, 7, Vs({ m_2252, N(1.12f), N((0.2f * num(s_2214))), N((0.56f * num(s_2214))), N((0.56f * num(s_2214))), c_2213, N((float)(1)) }));
continue; }
float h_2254 = (0.92f * num(s_2214)); (void)h_2254;
bool sq_2255 = eq(kind_2212, S(W[462])); (void)sq_2255;
(void)js_call(cup_2219, 7, Vs({ m_2252, N(1.03f), N((0.13f * num(s_2214))), N((h_2254 * 0.84f)), N((0.66f * num(s_2214))), soft_2218, N((float)(1)) }));
(void)js_call(cup_2219, 7, Vs({ m_2252, N((1.24f + (0.05f * (num(s_2214) - (float)(1))))), N((0.3f * num(s_2214))), N(h_2254), N((0.78f * num(s_2214))), c_2213, N(((sq_2255) ? 0.5f : 0.95f)) }));
if (((num(z_2253) > 0.3f))) { (void)js_call(cup_2219, 7, Vs({ m_2252, N(1.24f), N(0.1f), N((h_2254 * 0.46f)), N((0.4f * num(s_2214))), soft_2218, N((float)(1)) })); } } } }
if (((eq(kind_2212, S(W[530]))) && !tru(back_2211))) { V p_2256 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.2f), N((-0.25f)), N(0.1f) }), 3), js_arr(Vs({ N(1.12f), N((-0.62f)), N(0.5f) }), 3), js_arr(Vs({ N(0.72f), N((-0.7f)), N(0.92f) }), 3) }), 3), W[245], M_map, 1, Vs({ js_fn(w340, Vs({ H_2210 }), 1) })); (void)p_2256;
if (((num(idx(idx(p_2256, 1), 2)) > (float)(0)))) { V q_2258 = js_mcall(p_2256, W[245], M_map, 1, Vs({ js_fn(w341, Vs({ H_2210 }), 1) })); (void)q_2258;
(void)b243(q_2258, N((0.07f * num(get(H_2210, W[834], &C[1335])))), c_2213, UNDEF);
(void)b245(idx(idx(q_2258, 2), 0), idx(idx(q_2258, 2), 1), N((0.12f * num(get(H_2210, W[834], &C[1336])))), c_2213); } }
return UNDEF;
}
static V w336(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b336((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* trim, avatar-draw.js:7 */
static V b241(V av_1705, V id_1706, V c_1707) {
return ({ auto t_3007 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ av_1705, id_1706 })); tru(t_3007) ? t_3007 : b240(c_1707); });
}
static V w241(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b241((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* Rr, avatar-draw.js:213 */
static V b343(V *E, float k_2277, V y_2278) {
return js_arr(Vs({ y_2278, N((k_2277 * num(E[0]))) }), 2);
}
static V w343(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b343(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b345(V *E) {
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ N((float)(1)), js_call(cl_1604, 3, Vs({ N(((float)(1) - (1.1f * num(idx(get(E[0], W[785], &C[1347]), 1))))), N(0.4f), N((float)(1)) })) }));
(void)b245(N((float)(0)), N((float)(0)), N((float)(1)), E[1]);
if (tru(E[2])) { (void)b245(N((float)(0)), N((float)(0)), N(0.9f), E[2]);
(void)b245(N((float)(0)), N((float)(0)), N(0.79f), E[1]);
(void)b244(HOME_1666, E[2], UNDEF); }
return UNDEF;
}
static V w345(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b345(E)); }
/* badge, avatar-draw.js:214 */
static V b344(V *E, V y_2279, V r_2280, V z0_2281, V col_2282, V hole_2283) {
return b258(E[0], N((float)(0)), y_2279, num(r_2280), js_fn(w345, Vs({ E[0], col_2282, hole_2283 }), 3), z0_2281);
}
static V w344(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b344(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:214 */
static V b347(V *E, V p_3009) {
V a_2294 = idx(p_3009, 0); (void)a_2294; V r_2295 = idx(p_3009, 1); (void)r_2295; V y_2296 = idx(p_3009, 2); (void)y_2296; V q_2297 = js_mcall(E[0], W[836], M_none, 3, Vs({ N((sinf(num(a_2294)) * num(r_2295))), y_2296, N(((num(E[1]) * cosf(num(a_2294))) * num(r_2295))) })); (void)q_2297;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2297, 0), idx(q_2297, 1) }));
return UNDEF;
}
static V w347(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b347(E, (n > 0 ? A[0] : UNDEF))); }
/* peak, avatar-draw.js:214 */
static V b346(V *E, float m_2284, V col_2285) {
V o_2286 = js_arr(nullptr, 0); (void)o_2286;
int N_2287 = 14; (void)N_2287;
float a0_2288 = 1.12f; (void)a0_2288;
{ int i_2290 = 0; (void)i_2290; for (; ((i_2290 <= N_2287)); i_2290++) { V a_2291 = js_call(mix_1603, 3, Vs({ N((-a0_2288)), N(a0_2288), N(((float)(i_2290) / (float)(N_2287))) })); (void)a_2291;
(void)js_mcall(o_2286, W[219], M_push, 1, Vs({ js_arr(Vs({ a_2291, N((1.08f * num(E[0]))), N(((num(E[1]) + 0.06f) - (0.2f * powr((num(a_2291) / a0_2288), (float)(2))))) }), 3) })); } }
{ int i_2292 = N_2287; (void)i_2292; for (; ((i_2292 >= 0)); i_2292--) { V a_2293 = js_call(mix_1603, 3, Vs({ N((-a0_2288)), N(a0_2288), N(((float)(i_2292) / (float)(N_2287))) })); (void)a_2293;
(void)js_mcall(o_2286, W[219], M_push, 1, Vs({ js_arr(Vs({ a_2293, N(((1.1f + (0.8f * powr(cosf((((num(a_2293) / a0_2288) * PI_1605) / (float)(2))), 0.8f))) * num(E[0]))), N((((num(E[1]) + 0.02f) - (0.2f * powr((num(a_2293) / a0_2288), (float)(2)))) - (0.2f * cosf((((num(a_2293) / a0_2288) * PI_1605) / (float)(2)))))) }), 3) })); } }
V p_2289 = js_mcall(o_2286, W[245], M_map, 1, Vs({ js_fn(w347, Vs({ E[2], val(m_2284) }), 2) })); (void)p_2289;
(void)b244(p_2289, col_2285, N((0.07f * num(get(E[2], W[834], &C[1348])))));
return UNDEF;
}
static V w346(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b346(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* brim, avatar-draw.js:215 */
static V b348(V *E, V r_2298, V y_2299, V col_2300, float w_2301) {
V o_2302 = js_arr(nullptr, 0); (void)o_2302;
{ int i_2303 = 0; (void)i_2303; for (; ((i_2303 < 40)); i_2303++) { float a_2304 = (((float)(i_2303) / (float)(40)) * TAU_1606); (void)a_2304;
V q_2305 = js_mcall(E[0], W[836], M_none, 3, Vs({ N((sinf(a_2304) * num(js_call(r_2298, 1, Vs({ N(a_2304) }))))), js_call(y_2299, 1, Vs({ N(a_2304) })), N((cosf(a_2304) * num(js_call(r_2298, 1, Vs({ N(a_2304) }))))) })); (void)q_2305;
(void)js_mcall(o_2302, W[219], M_push, 1, Vs({ js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2305, 0), idx(q_2305, 1) })) })); } }
(void)b244(o_2302, col_2300, N((w_2301 * num(get(E[0], W[834], &C[1349])))));
return UNDEF;
}
static V w348(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b348(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : 0.1f))); }
/* dome, avatar-draw.js:216 */
static V b349(V *E, float h_2306, float r_2307) {
V o_2308 = js_arr(nullptr, 0); (void)o_2308;
{ int i_2309 = 0; (void)i_2309; for (; ((i_2309 <= 8)); i_2309++) { float a_2310 = ((((float)(i_2309) / (float)(8)) * PI_1605) / (float)(2)); (void)a_2310;
(void)js_mcall(o_2308, W[219], M_push, 1, Vs({ js_arr(Vs({ N((num(E[0]) + (sinf(a_2310) * h_2306))), N(((r_2307 * num(E[1])) * mx(0.04f, powr(cosf(a_2310), 0.75f)))) }), 2) })); } }
(void)b264(E[2], o_2308, E[3]);
return UNDEF;
}
static V w349(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b349(E, (n > 0 ? num(A[0]) : NAN), (n > 1 && A[1].t != T_UNDEF ? num(A[1]) : 1.1f))); }
/* a function, avatar-draw.js:217 */
static V b350(V *E, V x_2315, V i_2316) {
V t_2317 = js_mcall(E[0], W[836], M_none, 3, Vs({ x_2315, js_add((num(E[1]) + 0.02f), idx(js_arr(Vs({ N((float)(0)), N(0.24f), N(0.32f), N(0.24f), N((float)(0)) }), 5), i_2316)), N((1.05f * num(E[2]))) })); (void)t_2317;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(t_2317, 0), idx(t_2317, 1) }));
return UNDEF;
}
static V w350(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b350(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:221 */
static float b351(V *E) {
return (1.62f * num(E[0]));
}
static V w351(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b351(E)); }
/* a function, avatar-draw.js:221 */
static float b352(V *E, float a_2320) {
return ((num(E[0]) + 0.02f) + (0.07f * cosf(((float)(2) * a_2320))));
}
static V w352(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b352(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b353(V *E, float a_2321) {
return ((1.72f + (0.1f * cosf(((float)(2) * a_2321)))) * num(E[0]));
}
static V w353(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b353(E, (n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-draw.js:222 */
static float b354(V *E, V a_2322) {
return ((num(E[0]) - 0.06f) + (0.42f * powr(sinf(num(a_2322)), (float)(2))));
}
static V w354(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b354(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:225 */
static V b355(V *E, V t_2326) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ N(((num(idx(t_2326, 0)) * num(E[1])) * (float)((tru(get(E[0], W[838], &C[1359])) ? (-1) : 1)))), N(((num(idx(t_2326, 1)) * num(E[1])) + 0.02f)) }));
}
static V w355(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b355(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b356(V *E, V t_2340) {
return ({ V t_3013 = E[0]; V t_3014 = ({ V t_3015 = js_arr(nullptr, 0); js_push_all(t_3015, t_2340); t_3015; }); js_mcall(t_3013, W[836], M_none, t_3014.o->n, t_3014.o->v); });
}
static V w356(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b356(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b357(V q_2341, V t_2342) {
return js_add(q_2341, idx(t_2342, 2));
}
static V w357(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b357((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static float b358(V a_2343, V b_2344) {
return (num(idx(a_2343, 0)) - num(idx(b_2344, 0)));
}
static V w358(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b358((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b360(V *E, V q_2347) {
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(q_2347, 0), idx(q_2347, 1) }));
}
static V w360(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b360(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:226 */
static V b359(V *E, V p_3016) {
V front_2345 = idx(p_3016, 0); (void)front_2345; V f_2346 = idx(p_3016, 1); (void)f_2346; return b244(js_mcall(f_2346, W[245], M_map, 1, Vs({ js_fn(w360, Vs({ E[0] }), 1) })), (tru(front_2345) ? E[1] : E[2]), N((0.05f * num(get(E[0], W[834], &C[1361])))));
}
static V w359(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b359(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:227 */
static V b361(V *E) {
if ((tru(E[0]))) { (void)b299(1.3f, 0.45f);
set(g_1618, W[213], E[1], &C[1363]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); } else { (void)b245(N((float)(0)), N((float)(0)), N(0.9f), E[1]); }
return UNDEF;
}
static V w361(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b361(E)); }
/* a function, avatar-draw.js:231 */
static V b362(V *E, V t_2362) {
V p_2363 = js_mcall(E[0], W[836], M_none, 3, Vs({ N((num(E[1]) * num(idx(t_2362, 0)))), idx(t_2362, 1), idx(t_2362, 2) })); (void)p_2363;
return js_mcall(E[0], W[835], M_none, 2, Vs({ idx(p_2363, 0), idx(p_2363, 1) }));
return UNDEF;
}
static V w362(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b362(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:235 */
static V b363(V *E, V t_2382) {
return ({ V t_3039 = E[0]; V t_3040 = ({ V t_3041 = js_arr(nullptr, 0); js_push_all(t_3041, t_2382); t_3041; }); js_mcall(t_3039, W[835], M_none, t_3040.o->n, t_3040.o->v); });
}
static V w363(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b363(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:236 */
static V b364(V *E, V t_2386) {
return js_mcall(E[0], W[837], M_none, 3, Vs({ N(((num(E[1]) * num(idx(t_2386, 0))) * num(E[2]))), idx(t_2386, 1), idx(t_2386, 2) }));
}
static V w364(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b364(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:17 */
static V b249(V *E, V j_1748) {
return js_add(idx(E[0], j_1748), ((num(idx(E[0], j_1748)) - (num(js_add(idx(E[1], j_1748), idx(E[2], j_1748))) / (float)(2))) * num(E[3])));
}
static V w249(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b249(E, (n > 0 ? A[0] : UNDEF))); }
/* curve, avatar-draw.js:17 */
static V b248(V a_1741, V e_1742, V b_1743, float n_1744, float k_1745) {
V c_1746 = js_mcall(js_arr(Vs({ N((float)(0)), N((float)(1)), N((float)(2)) }), 3), W[245], M_map, 1, Vs({ js_fn(w249, Vs({ e_1742, a_1741, b_1743, val(k_1745) }), 4) })); (void)c_1746;
V o_1747 = js_arr(nullptr, 0); (void)o_1747;
{ int i_1749 = 0; (void)i_1749; for (; (((float)(i_1749) <= n_1744)); i_1749++) { float t_1750 = ((float)(i_1749) / n_1744); (void)t_1750;
float u_1751 = ((float)(1) - t_1750); (void)u_1751;
float k0_1752 = (u_1751 * u_1751); (void)k0_1752;
float k1_1753 = (((float)(2) * u_1751) * t_1750); (void)k1_1753;
float k2_1754 = (t_1750 * t_1750); (void)k2_1754;
(void)js_mcall(o_1747, W[219], M_push, 1, Vs({ js_arr(Vs({ N((((k0_1752 * num(idx(a_1741, 0))) + (k1_1753 * num(idx(c_1746, 0)))) + (k2_1754 * num(idx(b_1743, 0))))), N((((k0_1752 * num(idx(a_1741, 1))) + (k1_1753 * num(idx(c_1746, 1)))) + (k2_1754 * num(idx(b_1743, 1))))), N((((k0_1752 * num(idx(a_1741, 2))) + (k1_1753 * num(idx(c_1746, 2)))) + (k2_1754 * num(idx(b_1743, 2))))) }), 3) })); } }
return o_1747;
return UNDEF;
}
static V w248(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b248((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 && A[3].t != T_UNDEF ? num(A[3]) : (float)(10)), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : 0.8f))); }
/* a function, avatar-draw.js:237 */
static V b365(V a_2388) {
return b270(num(a_2388), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.42f) }), 2), js_arr(Vs({ N(0.75f), N(0.4f) }), 2), js_arr(Vs({ N(1.f), N((-0.35f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.6f)) }), 2) }), 4));
}
static V w365(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b365((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:238 */
static V b366(V *E, V p_3056) {
V x_2395 = idx(p_3056, 0); (void)x_2395; V y_2396 = idx(p_3056, 1); (void)y_2396; V w_2397 = idx(p_3056, 2); (void)w_2397; return js_mcall(E[0], W[836], M_none, 3, Vs({ N((num(x_2395) * num(E[1]))), N(((num(y_2396) * (0.6f + (0.4f * num(E[2])))) + 0.12f)), N((num(w_2397) * num(E[1]))) }));
}
static V w366(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b366(E, (n > 0 ? A[0] : UNDEF))); }
/* hat, avatar-draw.js:212 */
static V b342(V B_2260, V H_2261, V back_2262) {
V kind_2263 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2260, W[767], &C[1337]), S(W[158]) })); (void)kind_2263;
if ((eq(kind_2263, S(W[323])))) { return UNDEF; }
V c_2264 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2260, W[767], &C[1338]), S(W[158]) })); (void)c_2264;
V z_2265 = b241(get(B_2260, W[767], &C[1339]), S(W[158]), c_2264); (void)z_2265;
V s_2266 = js_call(mix_1603, 3, Vs({ N(0.9f), N(1.22f), get(get(get(B_2260, W[767], &C[1340]), W[158], &C[1341]), W[24], &C[1342]) })); (void)s_2266;
V tall_2267 = js_call(mix_1603, 3, Vs({ N(0.7f), N(1.45f), get(get(get(B_2260, W[767], &C[1343]), W[158], &C[1344]), W[24], &C[1345]) })); (void)tall_2267;
V band_2268 = ({ auto t_3008 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ get(B_2260, W[767], &C[1346]), S(W[158]) })); tru(t_3008) ? t_3008 : b239(c_2264, N(0.3f)); }); (void)band_2268;
float y0_2269 = 0.44f; (void)y0_2269;
V Rr_2270 = js_fn(w343, Vs({ s_2266 }), 1); (void)Rr_2270;
V badge_2271 = js_fn(w344, Vs({ H_2261 }), 1); (void)badge_2271;
V peak_2272 = js_fn(w346, Vs({ s_2266, val(y0_2269), H_2261 }), 3); (void)peak_2272;
V brim_2273 = js_fn(w348, Vs({ H_2261 }), 1); (void)brim_2273;
V dome_2274 = js_fn(w349, Vs({ val(y0_2269), s_2266, H_2261, c_2264 }), 4); (void)dome_2274;
int m_2275 = ((eq(kind_2263, S(W[534]))) ? (-1) : 1); (void)m_2275;
bool peakBack_2276 = (((float)(m_2275) * num(idx(get(H_2261, W[785], &C[1350]), 2))) < (-0.05f)); (void)peakBack_2276;
if (((js_retest("ap", kind_2263)) && (js_retest("Baseball|backwards", kind_2263)))) { V p_2311 = b236(c_2264, z_2265, N(0.28f)); (void)p_2311;
if (tru(back_2262)) { if ((peakBack_2276)) { (void)js_call(peak_2272, 2, Vs({ N((float)(m_2275)), p_2311 })); }
return UNDEF; }
(void)js_call(dome_2274, 1, Vs({ N(0.82f) }));
V top_2312 = js_mcall(H_2261, W[836], M_none, 3, Vs({ N((float)(0)), N((y0_2269 + 0.84f)), N((float)(0)) })); (void)top_2312;
V o_2313 = js_mcall(H_2261, W[835], M_none, 2, Vs({ idx(top_2312, 0), idx(top_2312, 1) })); (void)o_2313;
(void)b245(idx(o_2313, 0), idx(o_2313, 1), N((0.07f * num(get(H_2261, W[834], &C[1351])))), p_2311);
if (((m_2275 > 0))) { (void)js_call(badge_2271, 5, Vs({ N((y0_2269 + 0.445f)), N((0.23f * num(s_2266))), N(0.8f), z_2265, c_2264 })); } else { if (((num(idx(get(H_2261, W[785], &C[1352]), 2)) > (float)(0)))) { V q_2314 = js_mcall(js_arr(Vs({ N((-0.32f)), N((-0.2f)), N((float)(0)), N(0.2f), N(0.32f) }), 5), W[245], M_map, 1, Vs({ js_fn(w350, Vs({ H_2261, val(y0_2269), s_2266 }), 3) })); (void)q_2314;
(void)b244(q_2314, idx(get(get(P_1594, W[626], &C[1353]), W[447], &C[1354]), get(get(get(B_2260, W[767], &C[1355]), W[307], &C[1356]), W[306], &C[1357])), UNDEF); } }
if (!(peakBack_2276)) { (void)js_call(peak_2272, 2, Vs({ N((float)(m_2275)), p_2311 })); }
return UNDEF; }
if (tru(back_2262)) { if (((eq(kind_2263, S(W[544]))) || (eq(kind_2263, S(W[543]))))) { return UNDEF; }
return UNDEF; }
if ((eq(kind_2263, S(W[535])))) { (void)js_call(dome_2274, 2, Vs({ N((0.88f * num(tall_2267))), N(1.13f) }));
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.1f)), N((1.16f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.22f)), N((1.17f * num(s_2266))) }), 2) }), 2), band_2268);
V q_2318 = js_mcall(H_2261, W[836], M_none, 3, Vs({ N((float)(0)), N((y0_2269 + (0.98f * num(tall_2267)))), N((float)(0)) })); (void)q_2318;
V o_2319 = js_mcall(H_2261, W[835], M_none, 2, Vs({ idx(q_2318, 0), idx(q_2318, 1) })); (void)o_2319;
(void)b245(idx(o_2319, 0), idx(o_2319, 1), N(((0.22f * num(s_2266)) * num(get(H_2261, W[834], &C[1358])))), z_2265); }
if ((eq(kind_2263, S(W[536])))) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.02f)), N((1.62f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.05f)), N((1.62f * num(s_2266))) }), 2) }), 2), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(y0_2269), N((1.04f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + (1.15f * num(tall_2267)))), N((1.12f * num(s_2266))) }), 2) }), 2), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 + 0.06f)), N((1.05f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.3f)), N((1.06f * num(s_2266))) }), 2) }), 2), z_2265); }
if ((eq(kind_2263, S(W[537])))) { (void)js_call(brim_2273, 3, Vs({ js_fn(w351, Vs({ s_2266 }), 1), js_fn(w352, Vs({ val(y0_2269) }), 1), c_2264 }));
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(y0_2269), N((1.08f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + (0.6f * num(tall_2267)))), N((0.92f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + (0.76f * num(tall_2267)))), N((0.7f * num(s_2266))) }), 2) }), 3), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 + 0.05f)), N((1.08f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.26f)), N((1.03f * num(s_2266))) }), 2) }), 2), band_2268); }
if ((eq(kind_2263, S(W[538])))) { (void)js_call(brim_2273, 3, Vs({ js_fn(w353, Vs({ s_2266 }), 1), js_fn(w354, Vs({ val(y0_2269) }), 1), c_2264 }));
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(y0_2269), N((1.06f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + (0.62f * num(tall_2267)))), N((0.9f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + (0.8f * num(tall_2267)))), N((0.6f * num(s_2266))) }), 2) }), 3), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 + 0.04f)), N((1.07f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.2f)), N((1.03f * num(s_2266))) }), 2) }), 2), band_2268); }
if ((eq(kind_2263, S(W[539])))) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(y0_2269), N((1.72f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.06f)), N((1.72f * num(s_2266))) }), 2) }), 2), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(y0_2269), N((1.04f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + (0.55f * num(tall_2267)))), N((1.02f * num(s_2266))) }), 2) }), 2), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 + 0.07f)), N((1.05f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.28f)), N((1.05f * num(s_2266))) }), 2) }), 2), z_2265); }
if ((eq(kind_2263, S(W[540])))) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 + 0.1f)), N((1.1f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + (0.72f * num(tall_2267)))), N((0.94f * num(s_2266))) }), 2) }), 2), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.2f)), N((1.42f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.16f)), N((1.1f * num(s_2266))) }), 2) }), 2), b236(c_2264, z_2265, N(0.14f))); }
if ((eq(kind_2263, S(W[541])))) { V q_2323 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-1.02f)), N(y0_2269) }), 2), js_arr(Vs({ N((-1.35f)), N((y0_2269 + 0.3f)) }), 2), js_arr(Vs({ N((-1.f)), N((y0_2269 + 0.72f)) }), 2), js_arr(Vs({ N((float)(0)), N((y0_2269 + 0.84f)) }), 2), js_arr(Vs({ N(1.1f), N((y0_2269 + 0.74f)) }), 2), js_arr(Vs({ N(1.62f), N((y0_2269 + 0.34f)) }), 2), js_arr(Vs({ N(1.45f), N((y0_2269 + 0.05f)) }), 2), js_arr(Vs({ N(0.9f), N((y0_2269 + 0.02f)) }), 2) }), 8), W[245], M_map, 1, Vs({ js_fn(w355, Vs({ H_2261, s_2266 }), 2) })); (void)q_2323;
(void)b244(b268(q_2323, (float)(4)), c_2264, UNDEF);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.06f)), N((1.07f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.08f)), N((1.07f * num(s_2266))) }), 2) }), 2), band_2268);
V a_2324 = js_mcall(H_2261, W[835], M_none, 2, Vs({ N(0.08f), N((y0_2269 + (0.84f * num(s_2266)))) })); (void)a_2324;
V b_2325 = js_mcall(H_2261, W[835], M_none, 2, Vs({ N(0.14f), N((y0_2269 + (1.f * num(s_2266)))) })); (void)b_2325;
(void)b243(js_arr(Vs({ a_2324, b_2325 }), 2), N((0.09f * num(get(H_2261, W[834], &C[1360])))), c_2264, UNDEF); }
if ((eq(kind_2263, S(W[542])))) { float r_2327 = (0.86f * num(s_2266)); (void)r_2327;
int N_2328 = 10; (void)N_2328;
float lo_2329 = (y0_2269 + 0.22f); (void)lo_2329;
V o_2330 = js_arr(nullptr, 0); (void)o_2330;
{ V l_3010 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3010.t != T_OBJ || l_3010.o->kind != K_ARR) js_bad("for of"); else for (int i_3011 = 0; i_3011 < l_3010.o->n; i_3011++) { V w_2331 = l_3010.o->v[i_3011]; (void)w_2331; { V p_2332 = js_arr(nullptr, 0); (void)p_2332;
{ int i_2335 = 0; (void)i_2335; for (; ((i_2335 <= N_2328)); i_2335++) { float a_2336 = ((((float)(i_2335) / (float)(N_2328)) * PI_1605) + (tru(w_2331) ? (float)(0) : PI_1605)); (void)a_2336;
float aa_2337 = (a_2336 - (PI_1605 / (float)(2))); (void)aa_2337;
(void)js_mcall(p_2332, W[219], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2337) * r_2327)), N(((lo_2329 + (0.32f * num(tall_2267))) + (tru((i_2335 % 2)) ? (0.34f * num(tall_2267)) : (float)(0)))), N((cosf(aa_2337) * r_2327)) }), 3) })); } }
{ int i_2338 = N_2328; (void)i_2338; for (; ((i_2338 >= 0)); i_2338--) { float aa_2339 = (((((float)(i_2338) / (float)(N_2328)) * PI_1605) + (tru(w_2331) ? (float)(0) : PI_1605)) - (PI_1605 / (float)(2))); (void)aa_2339;
(void)js_mcall(p_2332, W[219], M_push, 1, Vs({ js_arr(Vs({ N((sinf(aa_2339) * r_2327)), N(lo_2329), N((cosf(aa_2339) * r_2327)) }), 3) })); } }
V f_2333 = js_mcall(p_2332, W[245], M_map, 1, Vs({ js_fn(w356, Vs({ H_2261 }), 1) })); (void)f_2333;
bool front_2334 = (num(js_mcall(f_2333, W[884], M_reduce, 2, Vs({ js_fn(w357, nullptr, 0), N((float)(0)) }))) > (float)(0)); (void)front_2334;
(void)js_mcall(o_2330, W[219], M_push, 1, Vs({ js_arr(Vs({ B(front_2334), f_2333 }), 2) })); } } }
(void)js_mcall(js_mcall(o_2330, W[885], M_sort, 1, Vs({ js_fn(w358, nullptr, 0) })), W[204], M_forEach, 1, Vs({ js_fn(w359, Vs({ H_2261, c_2264, band_2268 }), 3) }));
{ V l_3017 = js_arr(Vs({ N((-0.95f)), N((float)(0)), N(0.95f) }), 3); if (l_3017.t != T_OBJ || l_3017.o->kind != K_ARR) js_bad("for of"); else for (int i_3018 = 0; i_3018 < l_3017.o->n; i_3018++) { V a_2348 = l_3017.o->v[i_3018]; (void)a_2348; { V q_2349 = js_mcall(H_2261, W[836], M_none, 3, Vs({ N((sinf(num(a_2348)) * r_2327)), N((lo_2329 + 0.16f)), N(((cosf(num(a_2348)) * r_2327) * 1.02f)) })); (void)q_2349;
if (((num(idx(q_2349, 2)) > 0.1f))) { V p_2350 = js_mcall(H_2261, W[835], M_none, 2, Vs({ idx(q_2349, 0), idx(q_2349, 1) })); (void)p_2350;
(void)b245(idx(p_2350, 0), idx(p_2350, 1), N((0.075f * num(get(H_2261, W[834], &C[1362])))), (tru(a_2348) ? S(W[328]) : S(W[439]))); } } } } }
if (((eq(kind_2263, S(W[543]))) || (eq(kind_2263, S(W[544]))))) { bool wz_2351 = eq(kind_2263, S(W[544])); (void)wz_2351;
float h_2352 = (((wz_2351) ? 1.75f : 1.15f) * num(tall_2267)); (void)h_2352;
float r_2353 = ((wz_2351) ? 1.06f : 0.66f); (void)r_2353;
float lo_2354 = ((wz_2351) ? y0_2269 : 0.78f); (void)lo_2354;
if ((wz_2351)) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.04f)), N((1.7f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.03f)), N((1.7f * num(s_2266))) }), 2) }), 2), c_2264); }
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(lo_2354), N((r_2353 * num(s_2266))) }), 2), js_arr(Vs({ N((lo_2354 + (h_2352 * 0.5f))), N(((r_2353 * num(s_2266)) * 0.5f)) }), 2), js_arr(Vs({ N((lo_2354 + h_2352)), N(0.03f) }), 2) }), 3), c_2264);
if ((wz_2351)) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((lo_2354 + 0.04f)), N((1.06f * num(s_2266))) }), 2), js_arr(Vs({ N((lo_2354 + 0.24f)), N((0.95f * num(s_2266))) }), 2) }), 2), z_2265); }
{ V l_3020 = ((wz_2351) ? js_arr(Vs({ js_arr(Vs({ N((-0.3f)), N(0.75f) }), 2), js_arr(Vs({ N(0.25f), N(0.95f) }), 2), js_arr(Vs({ N(0.02f), N(0.5f) }), 2) }), 3) : js_arr(Vs({ js_arr(Vs({ N((-0.22f)), N(0.3f) }), 2), js_arr(Vs({ N(0.2f), N(0.38f) }), 2), js_arr(Vs({ N((float)(0)), N(0.66f) }), 2) }), 3)); if (l_3020.t != T_OBJ || l_3020.o->kind != K_ARR) js_bad("for of"); else for (int i_3021 = 0; i_3021 < l_3020.o->n; i_3021++) { V t_3022 = l_3020.o->v[i_3021]; V x_2355 = idx(t_3022, 0); (void)x_2355; V y_2356 = idx(t_3022, 1); (void)y_2356; { (void)b258(H_2261, N((num(x_2355) * r_2353)), N((lo_2354 + ((num(y_2356) * h_2352) * 0.75f))), 0.1f, js_fn(w361, Vs({ val(wz_2351), z_2265 }), 2), N(0.55f)); } } }
if (!(wz_2351)) { V q_2357 = js_mcall(H_2261, W[836], M_none, 3, Vs({ N((float)(0)), N((lo_2354 + h_2352)), N((float)(0)) })); (void)q_2357;
V o_2358 = js_mcall(H_2261, W[835], M_none, 2, Vs({ idx(q_2357, 0), idx(q_2357, 1) })); (void)o_2358;
(void)b245(idx(o_2358, 0), idx(o_2358, 1), N((0.16f * num(get(H_2261, W[834], &C[1364])))), z_2265); } }
if ((eq(kind_2263, S(W[545])))) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(0.5f), N((1.f * powr(num(s_2266), 0.3f))) }), 2), js_arr(Vs({ N((0.5f + (0.24f * num(s_2266)))), N((0.97f * powr(num(s_2266), 0.3f))) }), 2) }), 2), c_2264); }
if ((eq(kind_2263, S(W[546])))) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.02f)), N((1.34f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.06f)), N((1.3f * num(s_2266))) }), 2) }), 2), c_2264);
(void)js_call(dome_2274, 2, Vs({ N(0.86f), N(1.14f) }));
{ V l_3023 = js_arr(Vs({ N((-0.32f)), N((float)(0)), N(0.32f) }), 3); if (l_3023.t != T_OBJ || l_3023.o->kind != K_ARR) js_bad("for of"); else for (int i_3024 = 0; i_3024 < l_3023.o->n; i_3024++) { V x_2359 = l_3023.o->v[i_3024]; (void)x_2359; { if (((num(idx(get(H_2261, W[785], &C[1365]), 2)) > 0.1f))) { (void)({ auto a_3026 = js_arr(Vs({ js_mcall(H_2261, W[837], M_none, 3, Vs({ x_2359, N((y0_2269 + 0.2f)), N(1.05f) })), js_mcall(H_2261, W[837], M_none, 3, Vs({ N((num(x_2359) * 0.9f)), N(((y0_2269 + 0.86f) - (fabsf(num(x_2359)) * 0.3f))), N(0.45f) })) }), 2); auto a_3027 = N((0.12f * num(get(H_2261, W[834], &C[1366])))); auto a_3028 = b236(c_2264, z_2265, N(0.25f)); auto a_3029 = UNDEF; b243(a_3026, a_3027, a_3028, a_3029); }); } } } } }
if ((eq(kind_2263, S(W[548])))) { (void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 + 0.28f)), N((1.06f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.52f)), N(((1.38f * num(s_2266)) * (0.8f + (0.2f * num(tall_2267))))) }), 2), js_arr(Vs({ N((y0_2269 + 0.7f)), N((1.2f * num(s_2266))) }), 2) }), 3), c_2264);
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(y0_2269), N((1.08f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.3f)), N((1.08f * num(s_2266))) }), 2) }), 2), band_2268);
(void)js_call(badge_2271, 4, Vs({ N((y0_2269 + 0.5f)), N((0.17f * num(s_2266))), N(1.1f), z_2265 }));
if (!(peakBack_2276)) { (void)js_call(peak_2272, 2, Vs({ N((float)(1)), DARK_1608 })); } }
if ((eq(kind_2263, S(W[549])))) { { V l_3030 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3030.t != T_OBJ || l_3030.o->kind != K_ARR) js_bad("for of"); else for (int i_3031 = 0; i_3031 < l_3030.o->n; i_3031++) { V m_2360 = l_3030.o->v[i_3031]; (void)m_2360; { V q_2361 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(0.34f), N(0.85f), N((float)(0)) }), 3), js_arr(Vs({ N(0.42f), N(1.35f), N((-0.05f)) }), 3), js_arr(Vs({ N(0.56f), N((1.35f + (0.75f * num(tall_2267)))), N((-0.1f)) }), 3) }), 3), W[245], M_map, 1, Vs({ js_fn(w362, Vs({ H_2261, m_2360 }), 2) })); (void)q_2361;
(void)b243(q_2361, N(((0.36f * num(s_2266)) * num(get(H_2261, W[834], &C[1367])))), c_2264, UNDEF);
if (((num(idx(get(H_2261, W[785], &C[1368]), 2)) > (float)(0)))) { (void)b243(js_arr(Vs({ idx(q_2361, 1), idx(q_2361, 2) }), 2), N(((0.15f * num(s_2266)) * num(get(H_2261, W[834], &C[1369])))), (((eq(z_2265, DARK_1608)) || (eq(z_2265, PALE_1610))) ? S(W[444]) : z_2265), UNDEF); } } } } }
if ((eq(kind_2263, S(W[550])))) { { int i_2364 = 0; (void)i_2364; for (; ((i_2364 < 12)); i_2364++) { float a_2365 = (((float)(i_2364) / (float)(12)) * TAU_1606); (void)a_2365;
V q_2366 = js_mcall(H_2261, W[836], M_none, 3, Vs({ N((sinf(a_2365) * 0.92f)), N(0.55f), N((cosf(a_2365) * 0.92f)) })); (void)q_2366;
if (((num(idx(q_2366, 2)) < (-0.1f)))) { continue; }
V o_2367 = js_mcall(H_2261, W[835], M_none, 2, Vs({ idx(q_2366, 0), idx(q_2366, 1) })); (void)o_2367;
float k_2368 = (((tru((i_2364 % 2)) ? 0.2f : 0.15f) * num(s_2266)) * num(get(H_2261, W[834], &C[1370]))); (void)k_2368;
V col_2369 = (tru((i_2364 % 2)) ? c_2264 : b236(c_2264, PALE_1610, N(0.55f))); (void)col_2369;
{ int j_2370 = 0; (void)j_2370; for (; ((j_2370 < 5)); j_2370++) { (void)b245(js_add(idx(o_2367, 0), ((cosf(((float)(j_2370) * 1.257f)) * k_2368) * 0.7f)), js_add(idx(o_2367, 1), ((sinf(((float)(j_2370) * 1.257f)) * k_2368) * 0.7f)), N((k_2368 * 0.55f)), col_2369); } }
(void)b245(idx(o_2367, 0), idx(o_2367, 1), N((k_2368 * 0.45f)), ((eq(z_2265, DARK_1608)) ? S(W[442]) : z_2265)); } } }
if ((eq(kind_2263, S(W[551])))) { (void)js_call(dome_2274, 1, Vs({ N(0.8f) }));
(void)js_call(peak_2272, 2, Vs({ N((float)(1)), z_2265 }));
float a_2371 = ((num(({ auto t_3033 = get(B_2260, W[201], &C[1371]); tru(t_3033) ? t_3033 : N((float)(0)); })) * (float)(9)) + (num(({ auto t_3034 = idx(idx(get(B_2260, W[764], &C[1372]), get(I_1596, W[804], &C[1373])), 1); tru(t_3034) ? t_3034 : N((float)(0)); })) * (float)(3))); (void)a_2371;
V t_2372 = js_arr(Vs({ N(((cosf(a_2371) * 0.62f) * num(s_2266))), N((y0_2269 + 1.02f)), N(((sinf(a_2371) * 0.62f) * num(s_2266))) }), 3); (void)t_2372;
V n_2373 = js_mcall(H_2261, W[837], M_none, 3, Vs({ N((float)(0)), N((y0_2269 + 0.8f)), N((float)(0)) })); (void)n_2373;
V k_2374 = js_mcall(H_2261, W[837], M_none, 3, Vs({ N((float)(0)), N((y0_2269 + 1.02f)), N((float)(0)) })); (void)k_2374;
(void)b243(js_arr(Vs({ n_2373, k_2374 }), 2), N((0.07f * num(get(H_2261, W[834], &C[1374])))), DARK_1608, UNDEF);
(void)b243(js_arr(Vs({ js_mcall(H_2261, W[837], M_none, 3, Vs({ N((-num(idx(t_2372, 0)))), idx(t_2372, 1), N((-num(idx(t_2372, 2)))) })), ({ V t_3035 = H_2261; V t_3036 = ({ V t_3037 = js_arr(nullptr, 0); js_push_all(t_3037, t_2372); t_3037; }); js_mcall(t_3035, W[837], M_none, t_3036.o->n, t_3036.o->v); }) }), 2), N((0.15f * num(get(H_2261, W[834], &C[1375])))), z_2265, UNDEF); }
if ((eq(kind_2263, S(W[552])))) { V o_2375 = js_arr(nullptr, 0); (void)o_2375;
{ int i_2376 = 0; (void)i_2376; for (; ((i_2376 < 28)); i_2376++) { float a_2377 = (((float)(i_2376) / (float)(28)) * TAU_1606); (void)a_2377;
(void)js_mcall(o_2375, W[219], M_push, 1, Vs({ js_mcall(H_2261, W[837], M_none, 3, Vs({ N(((sinf(a_2377) * 0.8f) * num(s_2266))), N(((1.45f + (0.06f * sinf((num(({ auto t_3038 = get(B_2260, W[201], &C[1376]); tru(t_3038) ? t_3038 : N((float)(0)); })) * (float)(3))))) + (cosf(a_2377) * 0.16f))), N(((cosf(a_2377) * 0.8f) * num(s_2266))) })) })); } }
(void)b243(o_2375, N((0.13f * num(get(H_2261, W[834], &C[1377])))), c_2264, N((float)(1))); }
if ((eq(kind_2263, S(W[553])))) { float h_2378 = (1.05f * num(tall_2267)); (void)h_2378;
float sw_2379 = (mx((-0.7f), mn(0.7f, (tru(get(B_2260, W[293], &C[1378])) ? ((-num(idx(idx(get(B_2260, W[293], &C[1379]), get(I_1596, W[804], &C[1380])), 0))) * 0.06f) : (float)(0)))) + 0.5f); (void)sw_2379;
V o_2380 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(((-1.08f) * num(s_2266))), N((y0_2269 + 0.1f)) }), 2), js_arr(Vs({ N(((-0.7f) * num(s_2266))), N((y0_2269 + (0.62f * h_2378))) }), 2), js_arr(Vs({ N((sw_2379 * 0.5f)), N((y0_2269 + (h_2378 * 1.1f))) }), 2), js_arr(Vs({ N((sw_2379 * 1.6f)), N((y0_2269 + (h_2378 * 0.72f))) }), 2), js_arr(Vs({ N((0.95f * num(s_2266))), N((y0_2269 + (0.5f * h_2378))) }), 2), js_arr(Vs({ N((1.08f * num(s_2266))), N((y0_2269 + 0.1f)) }), 2) }), 6), W[245], M_map, 1, Vs({ js_fn(w363, Vs({ H_2261 }), 1) })); (void)o_2380;
(void)b244(b268(o_2380, (float)(4)), c_2264, N((0.06f * num(get(H_2261, W[834], &C[1381])))));
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.08f)), N((1.14f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.2f)), N((1.14f * num(s_2266))) }), 2) }), 2), ((eq(z_2265, DARK_1608)) ? PALE_1610 : z_2265));
V p_2381 = js_mcall(H_2261, W[835], M_none, 2, Vs({ N((sw_2379 * 1.7f)), N((y0_2269 + (h_2378 * 0.62f))) })); (void)p_2381;
(void)b245(idx(p_2381, 0), idx(p_2381, 1), N(((0.2f * num(s_2266)) * num(get(H_2261, W[834], &C[1382])))), ((eq(z_2265, DARK_1608)) ? PALE_1610 : z_2265)); }
if ((eq(kind_2263, S(W[554])))) { { V l_3042 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3042.t != T_OBJ || l_3042.o->kind != K_ARR) js_bad("for of"); else for (int i_3043 = 0; i_3043 < l_3042.o->n; i_3043++) { V m_2383 = l_3042.o->v[i_3043]; (void)m_2383; { V q_2384 = js_mcall(js_arr(Vs({ js_arr(Vs({ N(1.02f), N((y0_2269 + 0.25f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.5f), N((y0_2269 + 0.35f)), N((float)(0)) }), 3), js_arr(Vs({ N(1.72f), N(((y0_2269 + 0.6f) + (0.45f * num(tall_2267)))), N((float)(0)) }), 3) }), 3), W[245], M_map, 1, Vs({ js_fn(w364, Vs({ H_2261, m_2383, s_2266 }), 3) })); (void)q_2384;
V e_2385 = ({ auto a_3048 = ({ V t_3045 = js_arr(nullptr, 0); js_push_all(t_3045, js_mcall(idx(q_2384, 0), W[251], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3045, N((float)(0))); t_3045; }); auto a_3049 = ({ V t_3046 = js_arr(nullptr, 0); js_push_all(t_3046, js_mcall(idx(q_2384, 1), W[251], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3046, N((float)(0))); t_3046; }); auto a_3050 = ({ V t_3047 = js_arr(nullptr, 0); js_push_all(t_3047, js_mcall(idx(q_2384, 2), W[251], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) }))); js_push(t_3047, N((float)(0))); t_3047; }); auto a_3051 = (float)(8); auto a_3052 = 0.6f; b248(a_3048, a_3049, a_3050, a_3051, a_3052); }); (void)e_2385;
{ int i_2387 = 1; (void)i_2387; for (; (((float)(i_2387) < js_len(e_2385))); i_2387++) { (void)b243(js_arr(Vs({ idx(e_2385, (i_2387 - 1)), idx(e_2385, i_2387) }), 2), N(((0.34f * num(get(H_2261, W[834], &C[1383]))) * ((float)(1) - (((float)(i_2387) / js_len(e_2385)) * 0.75f)))), ((eq(z_2265, DARK_1608)) ? PALE_1610 : z_2265), UNDEF); } } } } }
(void)js_call(dome_2274, 2, Vs({ N(0.86f), N(1.12f) }));
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N((y0_2269 - 0.03f)), N((1.13f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.16f)), N((1.13f * num(s_2266))) }), 2) }), 2), b239(c_2264, N(0.3f))); }
if ((eq(kind_2263, S(W[555])))) { (void)js_call(dome_2274, 2, Vs({ N(0.86f), N(1.2f) }));
(void)b259(H_2261, js_fn(w365, nullptr, 0), (1.17f * powr(num(s_2266), 0.5f)), c_2264, UNDEF);
{ V l_3053 = js_arr(Vs({ N((-0.13f)), N(0.13f) }), 2); if (l_3053.t != T_OBJ || l_3053.o->kind != K_ARR) js_bad("for of"); else for (int i_3054 = 0; i_3054 < l_3053.o->n; i_3054++) { V x_2389 = l_3053.o->v[i_3054]; (void)x_2389; { V o_2390 = js_arr(nullptr, 0); (void)o_2390;
{ int i_2391 = 0; (void)i_2391; for (; ((i_2391 <= 10)); i_2391++) { V a_2392 = js_call(mix_1603, 3, Vs({ N(1.05f), N((-0.9f)), N(((float)(i_2391) / (float)(10))) })); (void)a_2392;
V q_2393 = js_mcall(H_2261, W[836], M_none, 3, Vs({ x_2389, N((cosf(num(a_2392)) * 1.22f)), N((sinf(num(a_2392)) * 1.22f)) })); (void)q_2393;
if (((num(idx(q_2393, 2)) > (float)(0)))) { (void)js_mcall(o_2390, W[219], M_push, 1, Vs({ js_mcall(H_2261, W[835], M_none, 2, Vs({ idx(q_2393, 0), idx(q_2393, 1) })) })); } } }
(void)b243(o_2390, N((0.1f * num(get(H_2261, W[834], &C[1384])))), z_2265, UNDEF); } } } }
if ((eq(kind_2263, S(W[547])))) { V q_2394 = js_mcall(js_arr(Vs({ js_arr(Vs({ N((-0.55f)), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N(0.55f), N(1.05f), N((float)(0)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N((-0.5f)) }), 3), js_arr(Vs({ N((float)(0)), N(1.05f), N(0.5f) }), 3), js_arr(Vs({ N((float)(0)), N(1.35f), N((float)(0)) }), 3) }), 5), W[245], M_map, 1, Vs({ js_fn(w366, Vs({ H_2261, s_2266, tall_2267 }), 3) })); (void)q_2394;
{ V l_3057 = q_2394; if (l_3057.t != T_OBJ || l_3057.o->kind != K_ARR) js_bad("for of"); else for (int i_3058 = 0; i_3058 < l_3057.o->n; i_3058++) { V t_2398 = l_3057.o->v[i_3058]; (void)t_2398; { V o_2399 = js_mcall(H_2261, W[835], M_none, 2, Vs({ idx(t_2398, 0), idx(t_2398, 1) })); (void)o_2399;
(void)b245(idx(o_2399, 0), idx(o_2399, 1), N(((0.56f * num(s_2266)) * num(get(H_2261, W[834], &C[1385])))), c_2264); } } }
(void)b264(H_2261, js_arr(Vs({ js_arr(Vs({ N(y0_2269), N((1.02f * num(s_2266))) }), 2), js_arr(Vs({ N((y0_2269 + 0.55f)), N((1.05f * num(s_2266))) }), 2) }), 2), b236(c_2264, z_2265, N(0.1f))); }
return UNDEF;
}
static V w342(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b342((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:243 */
static float b368(V *E, float v_2415) {
return (v_2415 * num(get(E[0], W[762], &C[1395])));
}
static V w368(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b368(E, (n > 0 ? num(A[0]) : NAN))); }
/* C, avatar-draw.js:244 */
static V b369(V *E, V v_2416) {
return js_call(add_1597, 3, Vs({ idx(E[0], get(I_1596, W[802], &C[1396])), js_call(sub_1598, 2, Vs({ idx(E[0], get(I_1596, W[803], &C[1397])), idx(E[0], get(I_1596, W[802], &C[1398])) })), v_2416 }));
}
static V w369(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b369(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-draw.js:244 */
static V b370(V *E, V v_2417) {
V k_2418 = js_arr(Vs({ N((float)(0)), N(0.38f), N(0.74f), N((float)(1)) }), 4); (void)k_2418;
V x_2419 = js_call(cl_1604, 3, Vs({ v_2417, N((float)(0)), N((float)(1)) })); (void)x_2419;
int i_2420 = 0; (void)i_2420;
while ((((i_2420 < 2)) && ((num(idx(k_2418, (i_2420 + 1))) < num(x_2419))))) { (void)i_2420++; }
float t_2421 = ((num(x_2419) - num(idx(k_2418, i_2420))) / (num(idx(k_2418, (i_2420 + 1))) - num(idx(k_2418, i_2420)))); (void)t_2421;
return js_call(mix_1603, 3, Vs({ idx(E[0], i_2420), idx(E[0], (i_2420 + 1)), N(((t_2421 * t_2421) * ((float)(3) - ((float)(2) * t_2421)))) }));
return UNDEF;
}
static V w370(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b370(E, (n > 0 ? A[0] : UNDEF))); }
/* turn, avatar-draw.js:245 */
static V b371(V *E, float v_2422) {
return js_call(unit_1600, 2, Vs({ js_call(add_1597, 3, Vs({ js_arr(Vs({ N((num(idx(E[0], 0)) * v_2422)), N((num(idx(E[0], 1)) * v_2422)), N((num(idx(E[0], 2)) * v_2422)) }), 3), E[1], N(((float)(1) - v_2422)) })), E[0] }));
}
static V w371(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b371(E, (n > 0 ? num(A[0]) : NAN))); }
/* skin, avatar-draw.js:246 */
static V b372(V *E, V v_2423, V a_2424, V more_2425) {
if (more_2425.t == T_UNDEF) more_2425 = N((float)(0)); V R_2426 = js_call(E[0], 1, Vs({ js_call(cl_1604, 1, Vs({ v_2423 })) })); (void)R_2426;
V w_2427 = js_add(js_call(E[1], 1, Vs({ v_2423 })), more_2425); (void)w_2427;
float x_2428 = (sinf(num(a_2424)) * num(w_2427)); (void)x_2428;
float z_2429 = ((cosf(num(a_2424)) * num(w_2427)) * num(E[2])); (void)z_2429;
V c_2430 = js_call(E[3], 1, Vs({ v_2423 })); (void)c_2430;
return js_arr(Vs({ js_add(js_add(idx(c_2430, 0), (num(idx(R_2426, 0)) * x_2428)), (((num(idx(R_2426, 1)) * num(idx(E[4], 2))) - (num(idx(R_2426, 2)) * num(idx(E[4], 1)))) * z_2429)), js_add(js_add(idx(c_2430, 1), (num(idx(R_2426, 1)) * x_2428)), (((num(idx(R_2426, 2)) * num(idx(E[4], 0))) - (num(idx(R_2426, 0)) * num(idx(E[4], 2)))) * z_2429)), js_add(js_add(idx(c_2430, 2), (num(idx(R_2426, 2)) * x_2428)), (((num(idx(R_2426, 0)) * num(idx(E[4], 1))) - (num(idx(R_2426, 1)) * num(idx(E[4], 0)))) * z_2429)) }), 3);
return UNDEF;
}
static V w372(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b372(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* ring, avatar-draw.js:247 */
static V b373(V *E, V v_2431, float n_2432, V more_2433) {
V R_2434 = js_call(E[0], 1, Vs({ js_call(cl_1604, 1, Vs({ v_2431 })) })); (void)R_2434;
V w_2435 = js_add(js_call(E[1], 1, Vs({ v_2431 })), more_2433); (void)w_2435;
V c_2436 = js_call(E[2], 1, Vs({ v_2431 })); (void)c_2436;
float Zx_2437 = ((num(idx(R_2434, 1)) * num(idx(E[3], 2))) - (num(idx(R_2434, 2)) * num(idx(E[3], 1)))); (void)Zx_2437;
float Zy_2438 = ((num(idx(R_2434, 2)) * num(idx(E[3], 0))) - (num(idx(R_2434, 0)) * num(idx(E[3], 2)))); (void)Zy_2438;
float Zz_2439 = ((num(idx(R_2434, 0)) * num(idx(E[3], 1))) - (num(idx(R_2434, 1)) * num(idx(E[3], 0)))); (void)Zz_2439;
V l_2440 = js_arr(nullptr, 0); (void)l_2440;
{ int k_2441 = 0; (void)k_2441; for (; (((float)(k_2441) < n_2432)); k_2441++) { float a_2442 = (((float)(k_2441) / n_2432) * TAU_1606); (void)a_2442;
float x_2443 = (sinf(a_2442) * num(w_2435)); (void)x_2443;
float z_2444 = ((cosf(a_2442) * num(w_2435)) * num(E[4])); (void)z_2444;
(void)js_mcall(l_2440, W[219], M_push, 1, Vs({ js_arr(Vs({ js_add(ox_1620, (num(js_add(js_add(idx(c_2436, 0), (num(idx(R_2434, 0)) * x_2443)), (Zx_2437 * z_2444))) * num(S_1619))), N((num(oy_1621) - ((num(js_add(js_add(idx(c_2436, 1), (num(idx(R_2434, 1)) * x_2443)), (Zy_2438 * z_2444))) - (num(js_add(js_add(idx(c_2436, 2), (num(idx(R_2434, 2)) * x_2443)), (Zz_2439 * z_2444))) * 0.16f)) * num(S_1619)))) }), 2) })); } }
return l_2440;
return UNDEF;
}
static V w373(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b373(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* torsoOf, avatar-draw.js:242 */
static V b367(V B_2400) {
V F_2401 = js_mcall(B_2400, W[801], M_none, 0, nullptr); (void)F_2401;
V D_2402 = get(B_2400, W[768], &C[1386]); (void)D_2402;
V q_2403 = get(B_2400, W[764], &C[1387]); (void)q_2403;
V r_2404 = get(get(F_2401, W[557], &C[1388]), W[92], &C[1389]); (void)r_2404;
V f_2405 = get(get(F_2401, W[557], &C[1390]), W[785], &C[1391]); (void)f_2405;
V u_2406 = get(get(F_2401, W[557], &C[1392]), W[783], &C[1393]); (void)u_2406;
V H_2407 = js_mcall(get(D_2402, W[178], &C[1394]), W[245], M_map, 1, Vs({ js_fn(w368, Vs({ D_2402 }), 1) })); (void)H_2407;
float deep_2408 = 0.62f; (void)deep_2408;
V C_2409 = js_fn(w369, Vs({ q_2403 }), 1); (void)C_2409;
V half_2410 = js_fn(w370, Vs({ H_2407 }), 1); (void)half_2410;
V hr_2411 = get(get(F_2401, W[760], &C[1399]), W[92], &C[1400]); (void)hr_2411;
V turn_2412 = js_fn(w371, Vs({ r_2404, hr_2411 }), 2); (void)turn_2412;
V skin_2413 = js_fn(w372, Vs({ turn_2412, half_2410, val(deep_2408), C_2409, u_2406 }), 5); (void)skin_2413;
V ring_2414 = js_fn(w373, Vs({ turn_2412, half_2410, C_2409, u_2406, val(deep_2408) }), 5); (void)ring_2414;
return js_objlit(KT[273], Vs({ F_2401, D_2402, C_2409, half_2410, skin_2413, ring_2414, f_2405, B((num(idx(f_2405, 2)) > 0.06f)), N(fabsf(num(idx(f_2405, 0)))) }), 9);
return UNDEF;
}
static V w367(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b367((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:251 */
static float b376(V a_2449, V b_2450) {
return ({ auto t_3060 = (num(idx(a_2449, 0)) - num(idx(b_2450, 0))); tru(t_3060) ? t_3060 : (num(idx(a_2449, 1)) - num(idx(b_2450, 1))); });
}
static V w376(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b376((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* c, avatar-draw.js:251 */
static float b377(V o_2451, V a_2452, V b_2453) {
return (((num(idx(a_2452, 0)) - num(idx(o_2451, 0))) * (num(idx(b_2453, 1)) - num(idx(o_2451, 1)))) - ((num(idx(a_2452, 1)) - num(idx(o_2451, 1))) * (num(idx(b_2453, 0)) - num(idx(o_2451, 0)))));
}
static V w377(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b377((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hull, avatar-draw.js:251 */
static V b375(V p_2446) {
p_2446 = js_mcall(js_mcall(p_2446, W[251], M_slice, 0, nullptr), W[885], M_sort, 1, Vs({ js_fn(w376, nullptr, 0) }));
V c_2447 = js_fn(w377, nullptr, 0); (void)c_2447;
V h_2448 = js_arr(nullptr, 0); (void)h_2448;
{ V l_3061 = js_arr(Vs({ p_2446, js_mcall(js_mcall(p_2446, W[251], M_slice, 0, nullptr), W[247], M_reverse, 0, nullptr) }), 2); if (l_3061.t != T_OBJ || l_3061.o->kind != K_ARR) js_bad("for of"); else for (int i_3062 = 0; i_3062 < l_3061.o->n; i_3062++) { V l_2454 = l_3061.o->v[i_3062]; (void)l_2454; { float s_2455 = js_len(h_2448); (void)s_2455;
{ V l_3064 = l_2454; if (l_3064.t != T_OBJ || l_3064.o->kind != K_ARR) js_bad("for of"); else for (int i_3065 = 0; i_3065 < l_3064.o->n; i_3065++) { V q_2456 = l_3064.o->v[i_3065]; (void)q_2456; { while ((((js_len(h_2448) > (s_2455 + (float)(1)))) && ((num(js_call(c_2447, 3, Vs({ idx(h_2448, (js_len(h_2448) - (float)(2))), idx(h_2448, (js_len(h_2448) - (float)(1))), q_2456 }))) <= (float)(0))))) { (void)js_mcall(h_2448, W[888], M_pop, 0, nullptr); }
(void)js_mcall(h_2448, W[219], M_push, 1, Vs({ q_2456 })); } } }
(void)js_mcall(h_2448, W[888], M_pop, 0, nullptr); } } }
return h_2448;
return UNDEF;
}
static V w375(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b375((n > 0 ? A[0] : UNDEF))); }
/* rim, avatar-draw.js:253 */
static V b379(V *E, V v_2468) {
return js_mcall(E[0], W[128], M_none, 3, Vs({ v_2468, N((float)(12)), N((num(E[1]) - (num(E[2]) / (float)(2)))) }));
}
static V w379(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b379(E, (n > 0 ? A[0] : UNDEF))); }
/* trunk, avatar-draw.js:252 */
static V b378(V T_2457, V v0_2458, V v1_2459, float more_2460, V c_2461, float round_2462) {
V a_2463 = b242(js_mcall(T_2457, W[887], M_none, 1, Vs({ v0_2458 }))); (void)a_2463;
V b_2464 = b242(js_mcall(T_2457, W[887], M_none, 1, Vs({ v1_2459 }))); (void)b_2464;
float d_2465 = hyp((num(idx(b_2464, 0)) - num(idx(a_2463, 0))), (num(idx(b_2464, 1)) - num(idx(a_2463, 1)))); (void)d_2465;
V rim_2466 = js_fn(w379, Vs({ T_2457, val(more_2460), val(round_2462) }), 3); (void)rim_2466;
if (((d_2465 > (((0.55f * fabsf((num(v1_2459) - num(v0_2458)))) * num(get(get(T_2457, W[768], &C[1401]), W[757], &C[1402]))) * num(S_1619))))) { V n_2469 = js_arr(Vs({ N(((-(num(idx(b_2464, 1)) - num(idx(a_2463, 1)))) / d_2465)), N(((num(idx(b_2464, 0)) - num(idx(a_2463, 0))) / d_2465)) }), 2); (void)n_2469;
V l_2470 = js_arr(nullptr, 0); (void)l_2470;
V r_2471 = js_arr(nullptr, 0); (void)r_2471;
float M_2472 = mx((float)(2), rnd(((num(v1_2459) - num(v0_2458)) * (float)(12)))); (void)M_2472;
{ int i_2473 = 0; (void)i_2473; for (; (((float)(i_2473) <= M_2472)); i_2473++) { V p_2474 = js_call(rim_2466, 1, Vs({ js_call(mix_1603, 3, Vs({ v0_2458, v1_2459, N(((float)(i_2473) / M_2472)) })) })); (void)p_2474;
V lo_2475 = idx(p_2474, 0); (void)lo_2475;
V hi_2476 = idx(p_2474, 0); (void)hi_2476;
float least_2477 = 1000000000.f; (void)least_2477;
float most_2478 = (-1000000000.f); (void)most_2478;
{ V l_3067 = p_2474; if (l_3067.t != T_OBJ || l_3067.o->kind != K_ARR) js_bad("for of"); else for (int i_3068 = 0; i_3068 < l_3067.o->n; i_3068++) { V q_2479 = l_3067.o->v[i_3068]; (void)q_2479; { float k_2480 = ((num(idx(q_2479, 0)) * num(idx(n_2469, 0))) + (num(idx(q_2479, 1)) * num(idx(n_2469, 1)))); (void)k_2480;
if (((k_2480 < least_2477))) { least_2477 = k_2480;
lo_2475 = q_2479; }
if (((k_2480 > most_2478))) { most_2478 = k_2480;
hi_2476 = q_2479; } } } }
(void)js_mcall(l_2470, W[219], M_push, 1, Vs({ lo_2475 }));
(void)js_mcall(r_2471, W[219], M_push, 1, Vs({ hi_2476 })); } }
(void)b244(js_mcall(l_2470, W[246], M_concat, 1, Vs({ js_mcall(r_2471, W[247], M_reverse, 0, nullptr) })), c_2461, N((round_2462 * num(S_1619))));
(void)b244(b375(js_call(rim_2466, 1, Vs({ v0_2458 }))), c_2461, N((round_2462 * num(S_1619))));
(void)b244(b375(js_call(rim_2466, 1, Vs({ v1_2459 }))), c_2461, N((round_2462 * num(S_1619))));
return UNDEF; }
V p_2467 = js_arr(nullptr, 0); (void)p_2467;
{ int i_2481 = 0; (void)i_2481; for (; ((i_2481 <= 6)); i_2481++) { (void)js_mcall(p_2467, W[219], M_push, 1, Vs({ js_mcall(T_2457, W[128], M_none, 3, Vs({ js_call(mix_1603, 3, Vs({ v0_2458, v1_2459, N(((float)(i_2481) / (float)(6))) })), N((float)(8)), N((more_2460 - (round_2462 / (float)(2)))) })) })); } }
{ int i_2482 = 0; (void)i_2482; for (; ((i_2482 < 6)); i_2482++) { (void)b244(b375(js_mcall(idx(p_2467, i_2482), W[246], M_concat, 1, Vs({ idx(p_2467, (i_2482 + 1)) }))), c_2461, N((round_2462 * num(S_1619)))); } }
return UNDEF;
}
static V w378(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b378((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : 0.16f))); }
/* dim, avatar-draw.js:267 */
static V b381(V *E, V c_2493) {
return (tru(E[0]) ? b239(c_2493, N(0.12f)) : c_2493);
}
static V w381(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b381(E, (n > 0 ? A[0] : UNDEF))); }
/* dim, avatar-draw.js:277 */
static V b386(V *E, V c_2540) {
return (tru(E[0]) ? b239(c_2540, N(0.12f)) : c_2540);
}
static V w386(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b386(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:18 */
static V b252(V *E, V v_1764, V j_1765) {
return js_call(mix_1603, 3, Vs({ v_1764, idx(idx(E[0], (num(E[1]) + (float)(1))), j_1765), N(num(E[2])) }));
}
static V w252(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b252(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* put, avatar-draw.js:18 */
static V b251(V *E, float t_1761) {
float i_1762 = mn((num(E[0]) - (float)(1)), floorf((t_1761 * num(E[0])))); (void)i_1762;
float k_1763 = ((t_1761 * num(E[0])) - i_1762); (void)k_1763;
(void)js_mcall(E[1], W[219], M_push, 1, Vs({ js_mcall(idx(E[2], i_1762), W[245], M_map, 1, Vs({ js_fn(w252, Vs({ E[2], val(i_1762), val(k_1763) }), 3) })) }));
return UNDEF;
}
static V w251(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b251(E, (n > 0 ? num(A[0]) : NAN))); }
/* some, avatar-draw.js:18 */
static V b250(V p_1755, V a_1756, V b_1757) {
float n_1758 = (js_len(p_1755) - (float)(1)); (void)n_1758;
V o_1759 = js_arr(nullptr, 0); (void)o_1759;
V put_1760 = js_fn(w251, Vs({ val(n_1758), o_1759, p_1755 }), 3); (void)put_1760;
(void)js_call(put_1760, 1, Vs({ a_1756 }));
{ int i_1766 = 0; (void)i_1766; for (; (((float)(i_1766) <= n_1758)); i_1766++) { if ((((((float)(i_1766) / n_1758) > num(a_1756))) && ((((float)(i_1766) / n_1758) < num(b_1757))))) { (void)js_mcall(o_1759, W[219], M_push, 1, Vs({ idx(p_1755, i_1766) })); } } }
(void)js_call(put_1760, 1, Vs({ b_1757 }));
return o_1759;
return UNDEF;
}
static V w250(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b250((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* sh, avatar-draw.js:280 */
static V b387(V p_2545) {
return b242(js_call(add_1597, 3, Vs({ p_2545, js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3), N(0.1f) })));
}
static V w387(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b387((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:277 */
static V b385(V *E, V b_2528) {
V k_2529 = idx(SHOE_1674, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2528, W[767], &C[1429]), S(W[336]) }))); (void)k_2529;
V s_2530 = js_call(mix_1603, 3, Vs({ N(0.8f), N(1.45f), get(get(get(b_2528, W[767], &C[1430]), W[336], &C[1431]), W[24], &C[1432]) })); (void)s_2530;
V dim_2531 = js_fn(w386, Vs({ E[0] }), 1); (void)dim_2531;
V c_2532 = js_call(dim_2531, 1, Vs({ js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2528, W[767], &C[1433]), S(W[336]) })) })); (void)c_2532;
V low_2533 = js_call(add_1597, 3, Vs({ E[1], E[2], N(0.02f) })); (void)low_2533;
float len_2534 = (((tru(get(k_2529, W[38], &C[1434])) ? 1.35f : 0.62f) * num(s_2530)) * (tru(get(k_2529, W[36], &C[1435])) ? 1.08f : (float)(1))); (void)len_2534;
float w_2535 = (((tru(get(k_2529, W[889], &C[1436])) ? 0.4f : (tru(get(k_2529, W[36], &C[1437])) ? 0.38f : (tru(get(k_2529, W[858], &C[1438])) ? 0.58f : 0.5f))) * num(js_call(mix_1603, 3, Vs({ N(0.9f), N(1.25f), get(get(get(b_2528, W[767], &C[1439]), W[336], &C[1440]), W[24], &C[1441]) })))) * num(S_1619)); (void)w_2535;
float lift_2536 = (tru(get(k_2529, W[890], &C[1442])) ? 0.16f : (float)(0)); (void)lift_2536;
V heel_2537 = js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N((-0.1f)) })), E[2], N((-lift_2536)) })); (void)heel_2537;
V toe_2538 = js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N(len_2534) })); (void)toe_2538;
if (tru(E[4])) { if (((num(get(k_2529, W[891], &C[1443])) > 0.5f))) { V p_2541 = js_mcall(b250(b248(idx(E[5], js_add(get(I_1596, W[811], &C[1444]), E[6])), idx(E[5], js_add(get(I_1596, W[813], &C[1445]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2529, W[891], &C[1446])) * 0.5f))), N((float)(1))), W[245], M_map, 1, Vs({ at_1622 })); (void)p_2541;
set(g_1618, W[211], S(W[227]), &C[1447]);
(void)b243(p_2541, N(((0.6f * num(get(E[7], W[763], &C[1448]))) * num(S_1619))), c_2532, UNDEF);
set(g_1618, W[211], S(W[209]), &C[1449]);
(void)({ auto a_3074 = js_mcall(p_2541, W[251], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3075 = N((0.2f * num(S_1619))); auto a_3076 = js_call(dim_2531, 1, Vs({ b239(js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2528, W[767], &C[1450]), S(W[336]) })), N(0.22f)) })); auto a_3077 = UNDEF; b243(a_3074, a_3075, a_3076, a_3077); }); }
return UNDEF; }
if (tru(get(k_2529, W[892], &C[1451]))) { { V l_3078 = js_arr(Vs({ N((-0.12f)), N((len_2534 - 0.02f)) }), 2); if (l_3078.t != T_OBJ || l_3078.o->kind != K_ARR) js_bad("for of"); else for (int i_3079 = 0; i_3079 < l_3078.o->n; i_3079++) { V t_2542 = l_3078.o->v[i_3079]; (void)t_2542; { V p_2543 = b242(js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], t_2542 })), E[2], N(0.3f) }))); (void)p_2543;
(void)b245(idx(p_2543, 0), idx(p_2543, 1), N((0.13f * num(S_1619))), js_call(dim_2531, 1, Vs({ DARK_1608 }))); } } } }
if (tru(get(k_2529, W[890], &C[1452]))) { (void)b243(js_arr(Vs({ b242(js_call(add_1597, 3, Vs({ heel_2537, E[3].o->v[0], N((-0.02f)) }))), b242(js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ heel_2537, E[3].o->v[0], N((-0.04f)) })), E[2], N(0.34f) }))) }), 2), N((0.1f * num(S_1619))), c_2532, UNDEF); }
if (tru(get(k_2529, W[893], &C[1453]))) { V sh_2544 = js_fn(w387, nullptr, 0); (void)sh_2544;
(void)({ auto a_3081 = js_arr(Vs({ js_call(sh_2544, 1, Vs({ heel_2537 })), js_call(sh_2544, 1, Vs({ toe_2538 })) }), 2); auto a_3082 = N(w_2535); auto a_3083 = js_call(dim_2531, 1, Vs({ (tru(get(k_2529, W[894], &C[1454])) ? S(W[437]) : PALE_1610) })); auto a_3084 = UNDEF; b243(a_3081, a_3082, a_3083, a_3084); }); }
if ((tru(get(k_2529, W[891], &C[1455])) && ((num(get(k_2529, W[891], &C[1456])) < 0.5f)))) { (void)b243(js_mcall(b250(b248(idx(E[5], js_add(get(I_1596, W[811], &C[1457]), E[6])), idx(E[5], js_add(get(I_1596, W[813], &C[1458]), E[6])), E[1], (float)(12), 0.55f), N(((float)(1) - (num(get(k_2529, W[891], &C[1459])) * 0.5f))), N((float)(1))), W[245], M_map, 1, Vs({ at_1622 })), N(((0.56f * num(get(E[7], W[763], &C[1460]))) * num(S_1619))), c_2532, UNDEF); }
V body_2539 = (tru(get(k_2529, W[889], &C[1461])) ? js_call(dim_2531, 1, Vs({ E[8] })) : c_2532); (void)body_2539;
(void)b243(js_arr(Vs({ b242(heel_2537), b242(js_call(add_1597, 3, Vs({ heel_2537, E[3].o->v[0], N((len_2534 * 0.5f)) }))), b242(toe_2538) }), 3), N(w_2535), body_2539, UNDEF);
if ((tru(get(k_2529, W[36], &C[1462])) && !tru(get(k_2529, W[889], &C[1463])))) { (void)b243(js_arr(Vs({ b242(js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N((len_2534 * 0.7f)) }))), b242(js_call(add_1597, 3, Vs({ toe_2538, E[3].o->v[0], N(0.1f) }))) }), 2), N((w_2535 * 0.62f)), body_2539, UNDEF); }
if (tru(get(k_2529, W[895], &C[1464]))) { V p_2546 = js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N((len_2534 * 0.55f)) })); (void)p_2546;
(void)b243(js_arr(Vs({ b242(js_call(add_1597, 3, Vs({ p_2546, E[2], N((-0.2f)) }))), b242(js_call(add_1597, 3, Vs({ p_2546, E[2], N(0.1f) }))) }), 2), N((0.13f * num(S_1619))), c_2532, UNDEF);
(void)b243(js_arr(Vs({ b242(js_call(add_1597, 3, Vs({ heel_2537, E[2], N((-0.2f)) }))), b242(js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N(0.12f) }))) }), 2), N((0.12f * num(S_1619))), c_2532, UNDEF); }
if (tru(get(k_2529, W[896], &C[1465]))) { { V l_3085 = js_arr(Vs({ N(0.3f), N(0.55f) }), 2); if (l_3085.t != T_OBJ || l_3085.o->kind != K_ARR) js_bad("for of"); else for (int i_3086 = 0; i_3086 < l_3085.o->n; i_3086++) { V t_2547 = l_3085.o->v[i_3086]; (void)t_2547; { V p_2548 = js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N((len_2534 * num(t_2547))) })), E[2], N((((-w_2535) / num(S_1619)) * 0.3f)) })); (void)p_2548;
V e_2549 = js_call(add_1597, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(E[9], W[92], &C[1466]), N(0.1f) })); (void)e_2549;
(void)({ auto a_3088 = js_arr(Vs({ b242(js_call(sub_1598, 2, Vs({ p_2548, e_2549 }))), b242(js_call(add_1597, 2, Vs({ p_2548, e_2549 }))) }), 2); auto a_3089 = N((0.06f * num(S_1619))); auto a_3090 = js_call(dim_2531, 1, Vs({ b241(get(b_2528, W[767], &C[1467]), S(W[336]), js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2528, W[767], &C[1468]), S(W[336]) }))) })); auto a_3091 = UNDEF; b243(a_3088, a_3089, a_3090, a_3091); }); } } } }
if (tru(get(k_2529, W[38], &C[1469]))) { V p_2550 = b242(toe_2538); (void)p_2550;
(void)b245(idx(p_2550, 0), idx(p_2550, 1), N((w_2535 * 0.85f)), c_2532); }
if (tru(get(k_2529, W[897], &C[1470]))) { { V l_3092 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3092.t != T_OBJ || l_3092.o->kind != K_ARR) js_bad("for of"); else for (int i_3093 = 0; i_3093 < l_3092.o->n; i_3093++) { V t_2552 = l_3092.o->v[i_3093]; (void)t_2552; { V p_2553 = js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N((len_2534 * 0.55f)) })), get(E[9], W[92], &C[1471]), N((num(t_2552) * 0.1f)) })); (void)p_2553;
(void)b243(js_arr(Vs({ b242(p_2553), b242(js_call(add_1597, 3, Vs({ js_call(add_1597, 2, Vs({ p_2553, js_arr(Vs({ N((float)(0)), N(0.38f), N((float)(0)) }), 3) })), get(E[9], W[92], &C[1472]), N((num(t_2552) * 0.06f)) }))) }), 2), N((0.13f * num(S_1619))), c_2532, UNDEF); } } }
V n_2551 = b242(js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N((len_2534 * 1.25f)) }))); (void)n_2551;
(void)b245(idx(n_2551, 0), idx(n_2551, 1), N((0.06f * num(S_1619))), js_call(dim_2531, 1, Vs({ b241(get(b_2528, W[767], &C[1473]), S(W[336]), js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2528, W[767], &C[1474]), S(W[336]) }))) }))); }
if (tru(get(k_2529, W[898], &C[1475]))) { V p_2554 = b242(js_call(add_1597, 3, Vs({ low_2533, E[3].o->v[0], N(0.06f) }))); (void)p_2554;
(void)b245(idx(p_2554, 0), N((num(idx(p_2554, 1)) - (0.06f * num(S_1619)))), N((0.27f * num(S_1619))), js_call(dim_2531, 1, Vs({ PALE_1610 }))); }
return UNDEF;
}
static V w385(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b385(E, (n > 0 ? A[0] : UNDEF))); }
/* shoe, avatar-draw.js:275 */
static V b384(V B_2513, V m_2514, V L_2515, V far_2516, V over_2517) {
V q_2518 = get(B_2513, W[764], &C[1414]); (void)q_2518;
V D_2519 = get(B_2513, W[768], &C[1415]); (void)D_2519;
V F_2520 = get(js_mcall(B_2513, W[801], M_none, 0, nullptr), W[760], &C[1416]); (void)F_2520;
V a_2521 = idx(q_2518, js_add(get(I_1596, W[815], &C[1417]), m_2514)); (void)a_2521;
V sh_2522 = js_call(unit_1600, 1, Vs({ js_call(sub_1598, 2, Vs({ a_2521, idx(q_2518, js_add(get(I_1596, W[813], &C[1418]), m_2514)) })) })); (void)sh_2522;
int o_2523 = (tru(m_2514) ? 1 : (-1)); (void)o_2523;
Obj *v_2524 = box(js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2520, W[785], &C[1419]), N((float)(1)) })), get(F_2520, W[92], &C[1420]), N(((float)(o_2523) * 0.62f)) })));
bset(v_2524, js_call(add_1597, 3, Vs({ v_2524->v[0], get(F_2520, W[783], &C[1421]), N(0.38f) })));
bset(v_2524, js_call(add_1597, 3, Vs({ v_2524->v[0], sh_2522, N((-num(js_call(dot_1599, 2, Vs({ v_2524->v[0], sh_2522 }))))) })));
float flat_2525 = (num(js_call(cl_1604, 1, Vs({ N(((float)(1) - ((num(idx(a_2521, 1)) - num(get(D_2519, W[761], &C[1422]))) / 0.5f))) }))) * num(js_call(cl_1604, 1, Vs({ N(((num(idx(get(F_2520, W[783], &C[1423]), 1)) - 0.3f) * (float)(2))) })))); (void)flat_2525;
bset(v_2524, js_call(unit_1600, 2, Vs({ v_2524->v[0], js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
bset(v_2524, js_call(unit_1600, 2, Vs({ js_arr(Vs({ idx(v_2524->v[0], 0), N((num(idx(v_2524->v[0], 1)) * ((float)(1) - flat_2525))), idx(v_2524->v[0], 2) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(1)) }), 3) })));
V dn_2526 = js_call(unit_1600, 2, Vs({ js_call(add_1597, 3, Vs({ sh_2522, v_2524->v[0], N((-num(js_call(dot_1599, 2, Vs({ sh_2522, v_2524->v[0] }))))) })), js_arr(Vs({ N((float)(0)), N((float)((-1))), N((float)(0)) }), 3) })); (void)dn_2526;
V skin_2527 = idx(get(get(P_1594, W[626], &C[1424]), W[447], &C[1425]), get(get(get(B_2513, W[767], &C[1426]), W[307], &C[1427]), W[306], &C[1428])); (void)skin_2527;
(void)js_call(L_2515, 2, Vs({ S(W[336]), js_fn(w385, Vs({ far_2516, a_2521, dn_2526, O(v_2524), over_2517, q_2518, m_2514, D_2519, skin_2527, F_2520 }), 10) }));
return UNDEF;
}
static V w384(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b384((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:271 */
static V b383(V *E, V v_2509) {
return js_arr(Vs({ js_add(idx(v_2509, 0), num(E[0])), idx(v_2509, 1) }), 2);
}
static V w383(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b383(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:269 */
static V b382(V *E, V b_2494) {
V kind_2495 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2494, W[767], &C[1476]), S(W[333]) })); (void)kind_2495;
V t_3095 = idx(PANTS_1675, kind_2495); V l_2496 = idx(t_3095, 0); (void)l_2496; V fat_2497 = idx(t_3095, 1); (void)fat_2497; V more_2498 = idx(t_3095, 2); (void)more_2498;
V c_2499 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2494, W[767], &C[1477]), S(W[333]) })); (void)c_2499;
V A_2500 = get(get(b_2494, W[767], &C[1478]), W[333], &C[1479]); (void)A_2500;
if (!tru(l_2496)) { return UNDEF; }
V e_2501 = js_call(cl_1604, 3, Vs({ N((num(l_2496) * num(((eq(kind_2495, S(W[387]))) ? js_call(mix_1603, 3, Vs({ N(0.5f), N(1.7f), get(A_2500, W[27], &C[1480]) })) : js_call(mix_1603, 3, Vs({ N(0.7f), N((float)(1)), N(mn((float)(1), (num(get(A_2500, W[27], &C[1481])) * (float)(2)))) })))))), N(0.1f), N((float)(1)) })); (void)e_2501;
float W_2502 = (num(E[0]) + (((num(fat_2497) * num(js_call(mix_1603, 3, Vs({ N(0.3f), N(1.9f), get(A_2500, W[24], &C[1482]) })))) + 0.05f) * num(S_1619))); (void)W_2502;
V t_2503 = js_mcall(b250(E[1], N((float)(0)), e_2501), W[245], M_map, 1, Vs({ at_1622 })); (void)t_2503;
set(g_1618, W[211], S(W[227]), &C[1483]);
(void)b243(t_2503, N(W_2502), js_call(E[2], 1, Vs({ c_2499 })), UNDEF);
set(g_1618, W[211], S(W[209]), &C[1484]);
(void)b245(idx(idx(t_2503, 0), 0), idx(idx(t_2503, 0), 1), N((W_2502 / (float)(2))), js_call(E[2], 1, Vs({ c_2499 })));
if ((eq(more_2498, S(W[899])))) { V k_2504 = js_mcall(b250(E[1], N((num(e_2501) * 0.55f)), e_2501), W[245], M_map, 1, Vs({ at_1622 })); (void)k_2504;
{ int i_2505 = 1; (void)i_2505; for (; (((float)(i_2505) < js_len(k_2504))); i_2505++) { set(g_1618, W[211], ((((float)(i_2505) == (js_len(k_2504) - (float)(1)))) ? S(W[227]) : S(W[209])), &C[1485]);
(void)b243(js_arr(Vs({ idx(k_2504, (i_2505 - 1)), idx(k_2504, i_2505) }), 2), N((W_2502 * ((float)(1) + (0.75f * powr(((float)(i_2505) / (js_len(k_2504) - (float)(1))), 1.5f))))), js_call(E[2], 1, Vs({ c_2499 })), UNDEF); } }
set(g_1618, W[211], S(W[209]), &C[1486]); }
if ((eq(more_2498, S(W[900])))) { set(g_1618, W[211], S(W[227]), &C[1487]);
(void)({ auto a_3096 = js_mcall(b250(E[1], N((num(e_2501) - 0.06f)), e_2501), W[245], M_map, 1, Vs({ at_1622 })); auto a_3097 = N((W_2502 * 0.9f)); auto a_3098 = js_call(E[2], 1, Vs({ b239(c_2499, N(0.28f)) })); auto a_3099 = UNDEF; b243(a_3096, a_3097, a_3098, a_3099); });
set(g_1618, W[211], S(W[209]), &C[1488]); }
if ((eq(more_2498, S(W[901])))) { V s_2506 = get(js_mcall(E[3], W[801], M_none, 0, nullptr), W[760], &C[1489]); (void)s_2506;
int o_2507 = (tru(E[4]) ? 1 : (-1)); (void)o_2507;
float k_2508 = (((fabsf(num(idx(get(s_2506, W[92], &C[1490]), 2))) < 0.75f)) ? (((float)((o_2507 * (((num(idx(get(s_2506, W[92], &C[1491]), 0)) > (float)(0))) ? 1 : (-1)))) * W_2502) * 0.33f) : (float)(0)); (void)k_2508;
(void)({ auto a_3100 = js_mcall(js_mcall(b250(E[1], N(0.06f), e_2501), W[245], M_map, 1, Vs({ at_1622 })), W[245], M_map, 1, Vs({ js_fn(w383, Vs({ val(k_2508) }), 1) })); auto a_3101 = N((0.09f * num(S_1619))); auto a_3102 = js_call(E[2], 1, Vs({ b241(get(b_2494, W[767], &C[1492]), S(W[333]), c_2499) })); auto a_3103 = UNDEF; b243(a_3100, a_3101, a_3102, a_3103); }); }
if ((eq(more_2498, S(W[902])))) { V k_2510 = js_mcall(b250(E[1], N(0.34f), N(0.5f)), W[245], M_map, 1, Vs({ at_1622 })); (void)k_2510;
set(g_1618, W[211], S(W[227]), &C[1493]);
(void)b243(k_2510, N((W_2502 * 1.16f)), js_call(E[2], 1, Vs({ b239(c_2499, N(0.16f)) })), UNDEF);
(void)({ auto a_3105 = js_mcall(k_2510, W[251], M_slice, 2, Vs({ N((float)(0)), N((float)(2)) })); auto a_3106 = N((W_2502 * 1.18f)); auto a_3107 = js_call(E[2], 1, Vs({ ({ auto t_3104 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ get(b_2494, W[767], &C[1494]), S(W[333]) })); tru(t_3104) ? t_3104 : b239(c_2499, N(0.32f)); }) })); auto a_3108 = UNDEF; b243(a_3105, a_3106, a_3107, a_3108); });
set(g_1618, W[211], S(W[209]), &C[1495]); }
if ((eq(more_2498, S(W[903])))) { set(g_1618, W[211], S(W[227]), &C[1496]);
{ V l_3109 = js_arr(Vs({ N(0.47f), N(0.53f), N(0.3f) }), 3); if (l_3109.t != T_OBJ || l_3109.o->kind != K_ARR) js_bad("for of"); else for (int i_3110 = 0; i_3110 < l_3109.o->n; i_3110++) { V v_2511 = l_3109.o->v[i_3110]; (void)v_2511; { (void)({ auto a_3112 = js_mcall(b250(E[1], v_2511, js_add(v_2511, 0.03f)), W[245], M_map, 1, Vs({ at_1622 })); auto a_3113 = N((W_2502 * 0.72f)); auto a_3114 = js_call(E[2], 1, Vs({ E[5] })); auto a_3115 = UNDEF; b243(a_3112, a_3113, a_3114, a_3115); }); } } }
set(g_1618, W[211], S(W[209]), &C[1497]); }
if ((eq(more_2498, S(W[904])))) { set(g_1618, W[211], S(W[227]), &C[1498]);
{ float v_2512 = 0.1f; (void)v_2512; for (; ((v_2512 < num(e_2501))); ({ auto t_3116 = (v_2512 + 0.14f); v_2512 = t_3116; t_3116; })) { (void)({ auto a_3118 = js_mcall(b250(E[1], N(v_2512), N((v_2512 + 0.03f))), W[245], M_map, 1, Vs({ at_1622 })); auto a_3119 = N(W_2502); auto a_3120 = js_call(E[2], 1, Vs({ ({ auto t_3117 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ get(b_2494, W[767], &C[1499]), S(W[333]) })); tru(t_3117) ? t_3117 : b239(c_2499, N(0.3f)); }) })); auto a_3121 = UNDEF; b243(a_3118, a_3119, a_3120, a_3121); }); } }
set(g_1618, W[211], S(W[209]), &C[1500]);
(void)({ auto a_3123 = js_mcall(b250(E[1], N(0.03f), N((num(e_2501) - 0.01f))), W[245], M_map, 1, Vs({ at_1622 })); auto a_3124 = N((0.07f * num(S_1619))); auto a_3125 = js_call(E[2], 1, Vs({ ({ auto t_3122 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ get(b_2494, W[767], &C[1501]), S(W[333]) })); tru(t_3122) ? t_3122 : b239(c_2499, N(0.3f)); }) })); auto a_3126 = UNDEF; b243(a_3123, a_3124, a_3125, a_3126); }); }
return UNDEF;
}
static V w382(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b382(E, (n > 0 ? A[0] : UNDEF))); }
/* leg, avatar-draw.js:266 */
static V b380(V B_2483, V m_2484, V L_2485, V far_2486) {
V q_2487 = get(B_2483, W[764], &C[1403]); (void)q_2487;
V D_2488 = get(B_2483, W[768], &C[1404]); (void)D_2488;
V skin_2489 = idx(get(get(P_1594, W[626], &C[1405]), W[447], &C[1406]), get(get(get(B_2483, W[767], &C[1407]), W[307], &C[1408]), W[306], &C[1409])); (void)skin_2489;
V p_2490 = b248(idx(q_2487, js_add(get(I_1596, W[811], &C[1410]), m_2484)), idx(q_2487, js_add(get(I_1596, W[813], &C[1411]), m_2484)), idx(q_2487, js_add(get(I_1596, W[815], &C[1412]), m_2484)), (float)(12), 0.55f); (void)p_2490;
float w_2491 = ((0.44f * num(get(D_2488, W[763], &C[1413]))) * num(S_1619)); (void)w_2491;
V dim_2492 = js_fn(w381, Vs({ far_2486 }), 1); (void)dim_2492;
(void)({ auto a_3070 = js_mcall(p_2490, W[245], M_map, 1, Vs({ at_1622 })); auto a_3071 = N(w_2491); auto a_3072 = js_call(dim_2492, 1, Vs({ skin_2489 })); auto a_3073 = UNDEF; b243(a_3070, a_3071, a_3072, a_3073); });
(void)b384(B_2483, m_2484, L_2485, far_2486, N((float)(0)));
(void)js_call(L_2485, 2, Vs({ S(W[333]), js_fn(w382, Vs({ val(w_2491), p_2490, dim_2492, B_2483, m_2484, skin_2489 }), 6) }));
(void)b384(B_2483, m_2484, L_2485, far_2486, N((float)(1)));
return UNDEF;
}
static V w380(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b380((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* f, avatar-draw.js:292 */
static V b389(V *E, V x0_2580, V y0_2581, V x1_2582, V y1_2583, V w_2584, V col_2585) {
if (w_2584.t == T_UNDEF) w_2584 = N(0.52f); if (col_2585.t == T_UNDEF) col_2585 = E[0]; return b298(col_2585, w_2584, js_arr(Vs({ x0_2580, y0_2581, x1_2582, y1_2583 }), 4));
}
static V w389(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b389(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* cuff, avatar-draw.js:292 */
static V b390(V *E, V x_2586, V w_2587, V col_2588) {
return js_call(E[0], 6, Vs({ x_2586, N((-num(w_2587))), x_2586, w_2587, N(0.5f), col_2588 }));
}
static V w390(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b390(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* hands, avatar-draw.js:286 */
static V b388(V B_2555, V m_2556, V far_2557) {
V q_2558 = get(B_2555, W[764], &C[1502]); (void)q_2558;
V F_2559 = get(js_mcall(B_2555, W[801], M_none, 0, nullptr), W[557], &C[1503]); (void)F_2559;
V h_2560 = idx(q_2558, js_add(get(I_1596, W[809], &C[1504]), m_2556)); (void)h_2560;
V e_2561 = js_call(unit_1600, 1, Vs({ js_call(sub_1598, 2, Vs({ h_2560, idx(q_2558, js_add(get(I_1596, W[807], &C[1505]), m_2556)) })) })); (void)e_2561;
V a_2562 = b242(h_2560); (void)a_2562;
V b_2563 = b242(js_call(add_1597, 3, Vs({ h_2560, e_2561, N(0.5f) }))); (void)b_2563;
V th_2564 = js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2559, W[785], &C[1506]), N(0.5f) })), get(F_2559, W[92], &C[1507]), N((tru(m_2556) ? (-0.5f) : 0.5f)) })); (void)th_2564;
V t_2565 = js_call(unit_1600, 1, Vs({ js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ th_2564, e_2561, N((-num(js_call(dot_1599, 2, Vs({ th_2564, e_2561 }))))) })), get(F_2559, W[783], &C[1508]), N(1.1f) })) })); (void)t_2565;
V n_2566 = b242(js_call(add_1597, 3, Vs({ h_2560, t_2565, N(0.5f) }))); (void)n_2566;
V kind_2567 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2555, W[767], &C[1509]), S(W[341]) })); (void)kind_2567;
if (((tru(m_2556) && tru(get(get(get(B_2555, W[767], &C[1510]), W[340], &C[1511]), W[305], &C[1512]))) && tru(idx(GRIP_1678, kind_2567)))) { kind_2567 = S(W[582]); }
V own_2568 = js_mcall(P_1594, W[198], M_none, 1, Vs({ get(B_2555, W[767], &C[1513]) })); (void)own_2568;
V c_2569 = b239(own_2568, N((tru(far_2557) ? 0.16f : 0.06f))); (void)c_2569;
V ink_2570 = b239(c_2569, N(0.34f)); (void)ink_2570;
float k_2571 = ((((0.27f * num(get(get(B_2555, W[768], &C[1514]), W[763], &C[1515]))) * num(b278(num(get(get(get(B_2555, W[767], &C[1516]), W[341], &C[1517]), W[24], &C[1518]))))) * ((float)(1) + (num(idx(h_2560, 2)) * 0.05f))) * num(S_1619)); (void)k_2571;
if ((eq(kind_2567, S(W[342])))) { (void)b245(idx(a_2562, 0), idx(a_2562, 1), N(k_2571), c_2569);
V p_2579 = js_call(unit_1600, 1, Vs({ js_call(add_1597, 3, Vs({ t_2565, e_2561, N(0.55f) })) })); (void)p_2579;
(void)b243(js_arr(Vs({ a_2562, b242(js_call(add_1597, 3, Vs({ h_2560, p_2579, N(((0.3f * num(get(get(B_2555, W[768], &C[1519]), W[763], &C[1520]))) * num(b278(num(get(get(get(B_2555, W[767], &C[1521]), W[341], &C[1522]), W[24], &C[1523])))))) }))) }), 2), N(((0.15f / 0.27f) * k_2571)), c_2569, UNDEF);
return UNDEF; }
float X_2572 = (num(idx(b_2563, 0)) - num(idx(a_2562, 0))); (void)X_2572;
float Y1_2573 = (num(idx(b_2563, 1)) - num(idx(a_2562, 1))); (void)Y1_2573;
float long_2574 = (hyp(X_2572, Y1_2573) / (0.5f * num(S_1619))); (void)long_2574;
float side_2575 = (((X_2572 * (num(idx(n_2566, 1)) - num(idx(a_2562, 1)))) - (Y1_2573 * (num(idx(n_2566, 0)) - num(idx(a_2562, 0))))) / (num(S_1619) * num(S_1619))); (void)side_2575;
V keep_2576 = ({ auto t_3127 = ({ auto t_3128 = get(B_2555, W[905], &C[1524]); tru(t_3128) ? t_3128 : js_arr(Vs({ N((float)(1)), N((float)((-1))) }), 2); }); set(B_2555, W[905], t_3127, &C[1525]); t_3127; }); (void)keep_2576;
if (((fabsf(side_2575) > 0.02f))) { setidx(keep_2576, m_2556, val((((side_2575 < (float)(0))) ? 1 : (-1)))); }
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(a_2562, 0), idx(a_2562, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ N(atan2f(Y1_2573, X_2572)) }));
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ N(((k_2571 * 1.32f) * num(js_call(mix_1603, 3, Vs({ N(0.72f), N((float)(1)), js_call(cl_1604, 1, Vs({ N(long_2574) })) }))))), N(((k_2571 * 1.32f) * num(idx(keep_2576, m_2556)))) }));
V f_2577 = js_fn(w389, Vs({ c_2569 }), 1); (void)f_2577;
V cuff_2578 = js_fn(w390, Vs({ f_2577 }), 1); (void)cuff_2578;
if ((eq(kind_2567, S(W[390])))) { (void)b245(N((float)(0)), N(0.12f), N(1.08f), c_2569);
(void)js_call(f_2577, 5, Vs({ N(0.2f), N((-0.42f)), N(2.25f), N((-0.36f)), N(0.6f) }));
(void)js_call(f_2577, 5, Vs({ N((-0.45f)), N((-0.55f)), N(0.55f), N((-1.02f)), N(0.6f) }));
(void)b298(ink_2570, N(0.16f), js_arr(Vs({ N(0.72f), N((-0.72f)), N(0.12f), N((-0.12f)) }), 4));
(void)b298(ink_2570, N(0.16f), js_arr(Vs({ N(0.22f), N(0.3f), N(0.6f), N(0.38f) }), 4));
(void)b298(ink_2570, N(0.16f), js_arr(Vs({ N(0.22f), N(0.72f), N(0.56f), N(0.72f) }), 4)); }
if ((eq(kind_2567, S(W[582])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[235], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.95f)), N(1.95f), N(1.95f), N(0.75f) }));
set(g_1618, W[213], c_2569, &C[1526]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_call(f_2577, 5, Vs({ N((-0.3f)), N((-0.72f)), N(0.6f), N((-0.62f)), N(0.56f) }));
{ V l_3129 = js_arr(Vs({ N((-0.12f)), N(0.3f), N(0.7f) }), 3); if (l_3129.t != T_OBJ || l_3129.o->kind != K_ARR) js_bad("for of"); else for (int i_3130 = 0; i_3130 < l_3129.o->n; i_3130++) { V y_2589 = l_3129.o->v[i_3130]; (void)y_2589; { (void)b298(ink_2570, N(0.13f), js_arr(Vs({ N(0.62f), y_2589, N(1.02f), y_2589 }), 4)); } } }
(void)b298(ink_2570, N(0.13f), js_arr(Vs({ N((-0.25f)), N((-0.38f)), N(0.72f), N((-0.3f)) }), 4)); }
if ((eq(kind_2567, S(W[581])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.95f), c_2569);
{ V l_3132 = js_arr(Vs({ js_arr(Vs({ N(1.62f), N((-0.92f)) }), 2), js_arr(Vs({ N(2.f), N((-0.3f)) }), 2), js_arr(Vs({ N(1.95f), N(0.35f) }), 2), js_arr(Vs({ N(1.55f), N(0.92f) }), 2) }), 4); if (l_3132.t != T_OBJ || l_3132.o->kind != K_ARR) js_bad("for of"); else for (int i_3133 = 0; i_3133 < l_3132.o->n; i_3133++) { V t_3134 = l_3132.o->v[i_3133]; V x_2590 = idx(t_3134, 0); (void)x_2590; V y_2591 = idx(t_3134, 1); (void)y_2591; { (void)js_call(f_2577, 5, Vs({ N(0.3f), N((num(y_2591) * 0.55f)), x_2590, y_2591, N(0.5f) })); } } }
(void)js_call(f_2577, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.4f)), N(0.54f) })); }
if ((eq(kind_2567, S(W[319])))) { (void)b245(N((float)(0)), N((float)(0)), N(0.9f), c_2569);
{ V l_3135 = js_arr(Vs({ js_arr(Vs({ N(2.f), N((-0.22f)) }), 2), js_arr(Vs({ N(1.9f), N(0.2f) }), 2), js_arr(Vs({ N(1.55f), N(0.55f) }), 2) }), 3); if (l_3135.t != T_OBJ || l_3135.o->kind != K_ARR) js_bad("for of"); else for (int i_3136 = 0; i_3136 < l_3135.o->n; i_3136++) { V t_3137 = l_3135.o->v[i_3136]; V x_2592 = idx(t_3137, 0); (void)x_2592; V y_2593 = idx(t_3137, 1); (void)y_2593; { (void)js_call(f_2577, 5, Vs({ N(0.1f), N((num(y_2593) * 0.8f)), x_2592, y_2593, N(0.62f) })); } } }
(void)js_call(f_2577, 5, Vs({ N((-0.1f)), N((-0.3f)), N(1.f), N((-0.92f)), N(0.5f) }));
(void)b298(ink_2570, N(0.12f), js_arr(Vs({ N(0.95f), N(0.02f), N(1.7f), N(0.02f) }), 4));
(void)b298(ink_2570, N(0.12f), js_arr(Vs({ N(0.85f), N(0.42f), N(1.45f), N(0.4f) }), 4)); }
if ((eq(kind_2567, S(W[583])))) { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[235], M_roundRect, 5, Vs({ N((-0.85f)), N((-0.75f)), N(1.9f), N(1.75f), N(0.7f) }));
set(g_1618, W[213], c_2569, &C[1527]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_call(f_2577, 5, Vs({ N((-0.05f)), N((-0.4f)), N(0.02f), N((-1.75f)), N(0.66f) }));
{ V l_3138 = js_arr(Vs({ N((-0.2f)), N(0.2f), N(0.6f) }), 3); if (l_3138.t != T_OBJ || l_3138.o->kind != K_ARR) js_bad("for of"); else for (int i_3139 = 0; i_3139 < l_3138.o->n; i_3139++) { V y_2594 = l_3138.o->v[i_3139]; (void)y_2594; { (void)b298(ink_2570, N(0.13f), js_arr(Vs({ N(0.45f), y_2594, N(0.95f), y_2594 }), 4)); } } } }
if (((eq(kind_2567, S(W[584]))) || (eq(kind_2567, S(W[554]))))) { (void)b245(N((float)(0)), N(0.05f), N((float)(1)), c_2569);
bool p_2595 = eq(kind_2567, S(W[584])); (void)p_2595;
(void)js_call(f_2577, 5, Vs({ N(0.2f), N((-0.5f)), N(((p_2595) ? 2.1f : 2.f)), N(((p_2595) ? (-0.95f) : (-0.72f))), N(0.5f) }));
(void)js_call(f_2577, 5, Vs({ N(0.2f), N(((p_2595) ? 0.05f : 0.55f)), N(((p_2595) ? 2.2f : 1.8f)), N(((p_2595) ? 0.15f : 0.75f)), N(((p_2595) ? 0.5f : 0.46f)) }));
(void)js_call(f_2577, 6, Vs({ N((-0.2f)), N((-0.5f)), N(((p_2595) ? 0.85f : 0.55f)), N(((p_2595) ? 0.5f : (-0.02f))), N(0.48f), b239(c_2569, N(0.08f)) }));
if ((p_2595)) { (void)b298(ink_2570, N(0.13f), js_arr(Vs({ N(0.5f), N(0.78f), N(0.8f), N(0.7f) }), 4)); } else { { V l_3141 = js_arr(Vs({ N((float)(0)), N(0.32f) }), 2); if (l_3141.t != T_OBJ || l_3141.o->kind != K_ARR) js_bad("for of"); else for (int i_3142 = 0; i_3142 < l_3141.o->n; i_3142++) { V y_2596 = l_3141.o->v[i_3142]; (void)y_2596; { (void)b298(ink_2570, N(0.13f), js_arr(Vs({ N(0.7f), y_2596, N((float)(1)), y_2596 }), 4)); } } } } }
if ((eq(kind_2567, S(W[449])))) { (void)b246(N(0.35f), N(0.05f), N(1.35f), N(0.98f), N((float)(0)), c_2569);
(void)js_call(f_2577, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.75f), N((-1.15f)), N(0.7f) }));
(void)js_call(cuff_2578, 3, Vs({ N((-0.95f)), N(0.72f), b239(c_2569, N(0.28f)) })); }
if ((eq(kind_2567, S(W[450])))) { (void)b245(N(0.05f), N((float)(0)), N(1.f), c_2569);
{ V l_3144 = js_arr(Vs({ N((-0.55f)), N((float)(0)), N(0.55f) }), 3); if (l_3144.t != T_OBJ || l_3144.o->kind != K_ARR) js_bad("for of"); else for (int i_3145 = 0; i_3145 < l_3144.o->n; i_3145++) { V y_2597 = l_3144.o->v[i_3145]; (void)y_2597; { (void)js_call(f_2577, 5, Vs({ N(0.3f), y_2597, N((1.6f - (fabsf(num(y_2597)) * 0.4f))), N((num(y_2597) * 1.25f)), N(0.62f) })); } } }
(void)js_call(f_2577, 5, Vs({ N((-0.1f)), N((-0.4f)), N(0.5f), N((-1.25f)), N(0.6f) }));
{ V l_3147 = js_arr(Vs({ N((-0.3f)), N((float)(0)), N(0.3f) }), 3); if (l_3147.t != T_OBJ || l_3147.o->kind != K_ARR) js_bad("for of"); else for (int i_3148 = 0; i_3148 < l_3147.o->n; i_3148++) { V y_2598 = l_3147.o->v[i_3148]; (void)y_2598; { (void)b298(ink_2570, N(0.11f), js_arr(Vs({ N((-0.35f)), y_2598, N(0.25f), y_2598 }), 4)); } } }
(void)js_call(cuff_2578, 3, Vs({ N((-1.f)), N(0.7f), b239(c_2569, N(0.14f)) })); }
if ((eq(kind_2567, S(W[451])))) { (void)b246(N(0.45f), N(0.1f), N(1.5f), N(1.28f), N((float)(0)), c_2569);
(void)js_call(f_2577, 6, Vs({ N((-0.1f)), N((-0.65f)), N(0.85f), N((-1.f)), N(0.85f), b239(c_2569, N(0.1f)) }));
(void)b246(N(0.75f), N((-0.35f)), N(0.3f), N(0.18f), N((float)(0)), b236(c_2569, PALE_1610, N(0.35f)));
(void)js_call(f_2577, 6, Vs({ N((-1.1f)), N((-0.7f)), N((-1.1f)), N(0.7f), N(0.7f), PALE_1610 })); }
if ((eq(kind_2567, S(W[585])))) { (void)b246(N(0.2f), N((float)(0)), N(1.25f), N(1.08f), N((float)(0)), c_2569);
{ V l_3150 = js_arr(Vs({ N((-0.72f)), N((float)(0)), N(0.72f) }), 3); if (l_3150.t != T_OBJ || l_3150.o->kind != K_ARR) js_bad("for of"); else for (int i_3151 = 0; i_3151 < l_3150.o->n; i_3151++) { V y_2600 = l_3150.o->v[i_3151]; (void)y_2600; { (void)b245(N((1.2f - (fabsf(num(y_2600)) * 0.25f))), y_2600, N(0.44f), c_2569); } } }
V pad_2599 = (((b238(own_2568) < 0.3f)) ? S(W[434]) : S(W[906])); (void)pad_2599;
(void)b246(N(0.1f), N((float)(0)), N(0.42f), N(0.5f), N((float)(0)), pad_2599);
{ V l_3153 = js_arr(Vs({ N((-0.66f)), N((float)(0)), N(0.66f) }), 3); if (l_3153.t != T_OBJ || l_3153.o->kind != K_ARR) js_bad("for of"); else for (int i_3154 = 0; i_3154 < l_3153.o->n; i_3154++) { V y_2601 = l_3153.o->v[i_3154]; (void)y_2601; { (void)b245(N((1.05f - (fabsf(num(y_2601)) * 0.22f))), y_2601, N(0.19f), pad_2599); } } } }
if ((eq(kind_2567, S(W[586])))) { (void)b245(N((float)(0)), N((float)(0)), N((float)(1)), c_2569);
{ V l_3156 = js_arr(Vs({ N((-0.85f)), N((-0.28f)), N(0.28f), N(0.85f) }), 4); if (l_3156.t != T_OBJ || l_3156.o->kind != K_ARR) js_bad("for of"); else for (int i_3157 = 0; i_3157 < l_3156.o->n; i_3157++) { V y_2602 = l_3156.o->v[i_3157]; (void)y_2602; { float x_2603 = (1.35f - (fabsf(num(y_2602)) * 0.4f)); (void)x_2603;
(void)js_call(f_2577, 5, Vs({ N(0.2f), N((num(y_2602) * 0.7f)), N(x_2603), y_2602, N(0.44f) }));
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N(x_2603), N((num(y_2602) - 0.24f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((x_2603 + 0.75f)), N((num(y_2602) - 0.12f)), N((x_2603 + 0.95f)), js_add(y_2602, 0.28f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((x_2603 + 0.4f)), js_add(y_2602, 0.22f), N(x_2603), js_add(y_2602, 0.24f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], PALE_1610, &C[1528]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); } } } }
if ((eq(kind_2567, S(W[452])))) { (void)js_call(f_2577, 5, Vs({ N((-0.5f)), N((float)(0)), N(0.1f), N((float)(0)), N(0.8f) }));
(void)b245(N(0.25f), N((float)(0)), N(0.62f), b239(c_2569, N(0.2f)));
{ V l_3159 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3159.t != T_OBJ || l_3159.o->kind != K_ARR) js_bad("for of"); else for (int i_3160 = 0; i_3160 < l_3159.o->n; i_3160++) { V s_2604 = l_3159.o->v[i_3160]; (void)s_2604; { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N(0.3f), N((num(s_2604) * 0.3f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(0.75f), N((num(s_2604) * 1.35f)), N(1.7f), N((num(s_2604) * 0.5f)) }));
set(g_1618, W[212], val(0.42f), &C[1529]);
set(g_1618, W[214], c_2569, &C[1530]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); } } }
(void)b245(N(0.25f), N((float)(0)), N(0.22f), b240(own_2568)); }
if ((eq(kind_2567, S(W[453])))) { (void)js_call(f_2577, 6, Vs({ N((-0.45f)), N((-0.45f)), N((-0.45f)), N(0.45f), N(0.9f), S(W[437]) }));
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N(0.1f), N((float)(0)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.65f), N((float)(0)) }));
(void)js_mcall(g_1618, W[207], M_arc, 5, Vs({ N(1.05f), N(0.55f), N(0.7f), N(((-PI_1605) * 0.62f)), N((PI_1605 * 0.72f)) }));
set(g_1618, W[212], val(0.32f), &C[1531]);
set(g_1618, W[214], c_2569, &C[1532]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); }
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w388(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b388((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* dim, avatar-draw.js:309 */
static V b392(V *E, V c_2616) {
return b239(c_2616, N((tru(E[0]) ? 0.16f : 0.06f)));
}
static V w392(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b392(E, (n > 0 ? A[0] : UNDEF))); }
/* plain, avatar-draw.js:310 */
static V b393(V *E, V b_2617) {
return ({ auto t_3166 = B(eq(js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2617, W[767], &C[1544]), S(W[341]) })), S(W[342]))); tru(t_3166) ? t_3166 : ({ auto t_3167 = E[0]; tru(t_3167) ? get(get(get(b_2617, W[767], &C[1545]), W[340], &C[1546]), W[305], &C[1547]) : t_3167; }); });
}
static V w393(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b393(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:310 */
static V b394(V *E, V b_2618) {
if (tru(js_call(E[0], 1, Vs({ b_2618 })))) { (void)b388(b_2618, E[1], E[2]); }
return UNDEF;
}
static V w394(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b394(E, (n > 0 ? A[0] : UNDEF))); }
/* under, avatar-draw.js:250 */
static V b374(V c_2445) {
return (((b238(c_2445) > 0.8f)) ? S(W[404]) : PALE_1610);
}
static V w374(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b374((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:311 */
static V b395(V *E, V b_2619) {
V s_2620 = idx(SHIRT_1673, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2619, W[767], &C[1548]), S(W[329]) }))); (void)s_2620;
V A_2621 = get(get(b_2619, W[767], &C[1549]), W[329], &C[1550]); (void)A_2621;
if (!tru(get(s_2620, W[29], &C[1551]))) { return UNDEF; }
V l_2622 = js_call(cl_1604, 3, Vs({ N((num(get(s_2620, W[29], &C[1552])) * num((((num(get(s_2620, W[29], &C[1553])) > 0.7f)) ? js_call(mix_1603, 3, Vs({ N(0.45f), N(1.02f), N(mn((float)(1), (num(get(A_2621, W[29], &C[1554])) * (float)(2)))) })) : js_call(mix_1603, 3, Vs({ N(0.4f), N(1.9f), get(A_2621, W[29], &C[1555]) })))))), N(0.1f), N(0.97f) })); (void)l_2622;
V c0_2623 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2619, W[767], &C[1556]), S(W[329]) })); (void)c0_2623;
V z1_2624 = b241(get(b_2619, W[767], &C[1557]), S(W[329]), c0_2623); (void)z1_2624;
V c_2625 = (tru(get(s_2620, W[907], &C[1558])) ? b374(c0_2623) : (tru(get(s_2620, W[908], &C[1559])) ? ((eq(z1_2624, DARK_1608)) ? PALE_1610 : z1_2624) : c0_2623)); (void)c_2625;
float W_2626 = (num(E[0]) + (num(js_add(js_add(({ auto t_3168 = get(s_2620, W[858], &C[1560]); tru(t_3168) ? t_3168 : N((float)(0)); }), 0.06f), (0.16f * num(get(A_2621, W[24], &C[1561]))))) * num(S_1619))); (void)W_2626;
V o_2627 = js_mcall(b250(E[1], N((float)(0)), l_2622), W[245], M_map, 1, Vs({ at_1622 })); (void)o_2627;
(void)b243(o_2627, N(W_2626), js_call(E[2], 1, Vs({ c_2625 })), UNDEF);
if (tru(get(s_2620, W[909], &C[1562]))) { set(g_1618, W[211], S(W[227]), &C[1563]);
(void)({ auto a_3169 = js_mcall(b250(E[1], N((num(l_2622) * 0.55f)), l_2622), W[245], M_map, 1, Vs({ at_1622 })); auto a_3170 = N((W_2626 * 1.35f)); auto a_3171 = js_call(E[2], 1, Vs({ c_2625 })); auto a_3172 = UNDEF; b243(a_3169, a_3170, a_3171, a_3172); });
set(g_1618, W[211], S(W[209]), &C[1564]); }
if (tru(get(s_2620, W[910], &C[1565]))) { V q_2628 = RAINBOW_1672; (void)q_2628;
set(g_1618, W[211], S(W[227]), &C[1566]);
{ int i_2629 = 0; (void)i_2629; for (; ((i_2629 < 5)); i_2629++) { (void)({ auto a_3173 = js_mcall(b250(E[1], N(((num(l_2622) * (float)(i_2629)) / (float)(5))), N(((num(l_2622) * (float)((i_2629 + 1))) / (float)(5)))), W[245], M_map, 1, Vs({ at_1622 })); auto a_3174 = N(W_2626); auto a_3175 = js_call(E[2], 1, Vs({ idx(q_2628, i_2629) })); auto a_3176 = UNDEF; b243(a_3173, a_3174, a_3175, a_3176); }); } }
set(g_1618, W[211], S(W[209]), &C[1567]); }
if (tru(get(s_2620, W[911], &C[1568]))) { set(g_1618, W[211], S(W[227]), &C[1569]);
{ float v_2630 = 0.12f; (void)v_2630; for (; ((v_2630 < num(l_2622))); ({ auto t_3177 = (v_2630 + 0.16f); v_2630 = t_3177; t_3177; })) { (void)({ auto a_3179 = js_mcall(b250(E[1], N(v_2630), N((v_2630 + 0.035f))), W[245], M_map, 1, Vs({ at_1622 })); auto a_3180 = N(W_2626); auto a_3181 = js_call(E[2], 1, Vs({ ({ auto t_3178 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ get(b_2619, W[767], &C[1570]), S(W[329]) })); tru(t_3178) ? t_3178 : b239(c_2625, N(0.3f)); }) })); auto a_3182 = UNDEF; b243(a_3179, a_3180, a_3181, a_3182); }); } }
set(g_1618, W[211], S(W[209]), &C[1571]); }
if (tru(get(s_2620, W[912], &C[1572]))) { { V l_3183 = js_arr(Vs({ N(0.3f), N(0.72f) }), 2); if (l_3183.t != T_OBJ || l_3183.o->kind != K_ARR) js_bad("for of"); else for (int i_3184 = 0; i_3184 < l_3183.o->n; i_3184++) { V v_2631 = l_3183.o->v[i_3184]; (void)v_2631; { V k_2632 = b242(idx(b250(E[1], N((num(l_2622) * num(v_2631))), N(((num(l_2622) * num(v_2631)) + 0.01f))), 0)); (void)k_2632;
(void)b245(idx(k_2632, 0), idx(k_2632, 1), N((0.09f * num(S_1619))), js_call(E[2], 1, Vs({ z1_2624 }))); } } } }
if (tru(get(s_2620, W[913], &C[1573]))) { { int i_2633 = 1; (void)i_2633; for (; ((i_2633 < 4)); i_2633++) { V z_2634 = js_mcall(b250(E[1], N(((num(l_2622) * (float)(i_2633)) / (float)(4))), N((((num(l_2622) * (float)(i_2633)) / (float)(4)) + 0.05f))), W[245], M_map, 1, Vs({ at_1622 })); (void)z_2634;
set(g_1618, W[211], S(W[227]), &C[1574]);
(void)b243(z_2634, N(W_2626), js_call(E[2], 1, Vs({ z1_2624 })), UNDEF);
set(g_1618, W[211], S(W[209]), &C[1575]); } } }
if (tru(get(s_2620, W[914], &C[1576]))) { (void)({ auto a_3186 = js_mcall(b250(E[1], N((num(l_2622) - 0.05f)), l_2622), W[245], M_map, 1, Vs({ at_1622 })); auto a_3187 = N((W_2626 * 0.95f)); auto a_3188 = js_call(E[2], 1, Vs({ b239(c_2625, N(0.22f)) })); auto a_3189 = UNDEF; b243(a_3186, a_3187, a_3188, a_3189); }); }
if ((tru(get(s_2620, W[915], &C[1577])) && !tru(get(s_2620, W[908], &C[1578])))) { (void)({ auto a_3190 = js_mcall(b250(E[1], l_2622, N(mn((float)(1), num(js_add(l_2622, 0.03f))))), W[245], M_map, 1, Vs({ at_1622 })); auto a_3191 = N((W_2626 * 0.86f)); auto a_3192 = js_call(E[2], 1, Vs({ PALE_1610 })); auto a_3193 = UNDEF; b243(a_3190, a_3191, a_3192, a_3193); }); }
if (tru(get(s_2620, W[916], &C[1579]))) { (void)({ auto a_3194 = js_mcall(b250(E[1], N((num(l_2622) - 0.03f)), l_2622), W[245], M_map, 1, Vs({ at_1622 })); auto a_3195 = N((W_2626 * 0.98f)); auto a_3196 = js_call(E[2], 1, Vs({ z1_2624 })); auto a_3197 = UNDEF; b243(a_3194, a_3195, a_3196, a_3197); }); }
return UNDEF;
}
static V w395(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b395(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:314 */
static V b396(V *E, V b_2635) {
if (!tru(js_call(E[0], 1, Vs({ b_2635 })))) { (void)b388(b_2635, E[1], E[2]); }
return UNDEF;
}
static V w396(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b396(E, (n > 0 ? A[0] : UNDEF))); }
/* arm, avatar-draw.js:308 */
static V b391(V B_2605, V m_2606, V L_2607, V far_2608) {
V q_2609 = get(B_2605, W[764], &C[1533]); (void)q_2609;
V D_2610 = get(B_2605, W[768], &C[1534]); (void)D_2610;
V skin_2611 = idx(get(get(P_1594, W[626], &C[1535]), W[447], &C[1536]), get(get(get(B_2605, W[767], &C[1537]), W[307], &C[1538]), W[306], &C[1539])); (void)skin_2611;
V p_2612 = b248(idx(q_2609, js_add(get(I_1596, W[805], &C[1540]), m_2606)), idx(q_2609, js_add(get(I_1596, W[807], &C[1541]), m_2606)), idx(q_2609, js_add(get(I_1596, W[809], &C[1542]), m_2606)), (float)(12), 0.7f); (void)p_2612;
float w_2613 = ((0.36f * num(get(D_2610, W[763], &C[1543]))) * num(S_1619)); (void)w_2613;
V dim_2614 = js_fn(w392, Vs({ far_2608 }), 1); (void)dim_2614;
(void)({ auto a_3162 = js_mcall(p_2612, W[245], M_map, 1, Vs({ at_1622 })); auto a_3163 = N(w_2613); auto a_3164 = js_call(dim_2614, 1, Vs({ skin_2611 })); auto a_3165 = UNDEF; b243(a_3162, a_3163, a_3164, a_3165); });
V plain_2615 = js_fn(w393, Vs({ m_2606 }), 1); (void)plain_2615;
(void)js_call(L_2607, 2, Vs({ S(W[341]), js_fn(w394, Vs({ plain_2615, m_2606, far_2608 }), 3) }));
(void)js_call(L_2607, 2, Vs({ S(W[329]), js_fn(w395, Vs({ val(w_2613), p_2612, dim_2614 }), 3) }));
(void)js_call(L_2607, 2, Vs({ S(W[341]), js_fn(w396, Vs({ plain_2615, m_2606, far_2608 }), 3) }));
return UNDEF;
}
static V w391(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b391((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-draw.js:319 */
static V b398(V *E, V b_2642) {
if ((tru(get(b_2642, W[772], &C[1594])) && (eq(get(get(b_2642, W[772], &C[1595]), W[169], &C[1596]), S(W[329]))))) { return UNDEF; }
V c_2643 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2642, W[767], &C[1597]), S(W[333]) })); (void)c_2643;
(void)b378(E[0], N((-0.12f)), N(0.16f), (0.03f + (0.06f * num(get(get(get(b_2642, W[767], &C[1598]), W[333], &C[1599]), W[24], &C[1600])))), c_2643, 0.3f);
return UNDEF;
}
static V w398(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b398(E, (n > 0 ? A[0] : UNDEF))); }
/* on1, avatar-draw.js:322 */
static V b400(V *E, V v_2656, V a_2657, V k_2658) {
if (k_2658.t == T_UNDEF) k_2658 = N((float)(0)); return b242(js_mcall(E[0], W[447], M_none, 3, Vs({ v_2656, a_2657, js_add(E[1], k_2658) })));
}
static V w400(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b400(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* around, avatar-draw.js:326 */
static V b401(V *E, V v_2660, float w_2661, V col_2662) {
V p_2663 = js_arr(nullptr, 0); (void)p_2663;
{ int k_2664 = (-5); (void)k_2664; for (; ((k_2664 <= 5)); k_2664++) { float a_2665 = ((((float)(k_2664) / (float)(5)) * PI_1605) / (float)(2)); (void)a_2665;
V F_2666 = get(get(E[0], W[886], &C[1624]), W[557], &C[1625]); (void)F_2666;
(void)js_mcall(p_2663, W[219], M_push, 1, Vs({ js_call(E[1], 2, Vs({ v_2660, N((a_2665 - atan2f(num(idx(get(F_2666, W[785], &C[1626]), 0)), num(idx(get(F_2666, W[785], &C[1627]), 2))))) })) })); } }
(void)b243(p_2663, N((w_2661 * num(S_1619))), col_2662, UNDEF);
return UNDEF;
}
static V w401(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b401(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? A[2] : UNDEF))); }
/* seen, avatar-draw.js:326 */
static V b402(V *E, V v_2667, V a_2668) {
V p_2669 = js_mcall(E[0], W[447], M_none, 3, Vs({ v_2667, a_2668, E[1] })); (void)p_2669;
return (((num(idx(js_call(sub_1598, 2, Vs({ p_2669, js_mcall(E[0], W[887], M_none, 1, Vs({ v_2667 })) })), 2)) > 0.06f)) ? b242(p_2669) : NUL_());
return UNDEF;
}
static V w402(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b402(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:327 */
static V b403(V *E, V v_2676) {
return js_call(E[0], 2, Vs({ v_2676, N(num(E[1])) }));
}
static V w403(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b403(E, (n > 0 ? A[0] : UNDEF))); }
/* neck, avatar-draw.js:331 */
static V b404(V *E, float d_2686, V w_2687, V col_2688) {
return b244(js_arr(Vs({ js_call(E[0], 2, Vs({ N(1.02f), N((-num(w_2687))) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2686 * 0.7f))), N(((-num(w_2687)) * 0.6f)) })), js_call(E[0], 2, Vs({ N((1.02f - d_2686)), N((float)(0)) })), js_call(E[0], 2, Vs({ N((1.02f - (d_2686 * 0.7f))), N((num(w_2687) * 0.6f)) })), js_call(E[0], 2, Vs({ N(1.02f), w_2687 })) }), 5), col_2688, N((0.05f * num(S_1619))));
}
static V w404(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b404(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:321 */
static V b399(V *E, V b_2644) {
V s_2645 = idx(SHIRT_1673, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2644, W[767], &C[1603]), S(W[329]) }))); (void)s_2645;
V A_2646 = get(get(b_2644, W[767], &C[1604]), W[329], &C[1605]); (void)A_2646;
V c_2647 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2644, W[767], &C[1606]), S(W[329]) })); (void)c_2647;
V z_2648 = b241(get(b_2644, W[767], &C[1607]), S(W[329]), c_2647); (void)z_2648;
V more_2649 = js_add(js_add(({ auto t_3202 = get(s_2645, W[858], &C[1608]); tru(t_3202) ? t_3202 : N((float)(0)); }), 0.02f), (0.2f * (num(get(A_2646, W[24], &C[1609])) - 0.3f))); (void)more_2649;
V base_2650 = (tru(get(s_2645, W[907], &C[1610])) ? b374(c_2647) : c_2647); (void)base_2650;
V front_2651 = get(E[0], W[681], &C[1611]); (void)front_2651;
V on1_2652 = js_fn(w400, Vs({ E[0], more_2649 }), 2); (void)on1_2652;
V sh_2653 = js_mcall(js_arr(Vs({ idx(E[1], get(I_1596, W[805], &C[1612])), idx(E[1], get(I_1596, W[806], &C[1613])) }), 2), W[245], M_map, 1, Vs({ at_1622 })); (void)sh_2653;
if (tru(get(s_2645, W[918], &C[1614]))) { (void)b378(E[0], N((float)(0)), N(0.1f), 0.02f, E[2], 0.16f);
(void)b378(E[0], N(0.5f), N(0.98f), (-0.02f), E[2], 0.16f);
(void)b243(sh_2653, N(((0.42f * num(get(E[3], W[763], &C[1615]))) * num(S_1619))), E[2], UNDEF); }
if (tru(get(s_2645, W[919], &C[1616]))) { V p_2659 = b242(js_call(add_1597, 3, Vs({ js_mcall(E[0], W[887], M_none, 1, Vs({ N(0.98f) })), get(E[0], W[785], &C[1617]), N((-0.35f)) }))); (void)p_2659;
(void)b245(idx(p_2659, 0), idx(p_2659, 1), N((0.62f * num(S_1619))), b239(c_2647, N(0.14f))); }
(void)b378(E[0], N((num(get(s_2645, W[920], &C[1618])) - (0.1f * (num(get(A_2646, W[24], &C[1619])) - 0.5f)))), N((tru(get(s_2645, W[918], &C[1620])) ? 0.78f : 0.96f)), num(more_2649), base_2650, 0.22f);
if (!tru(get(s_2645, W[918], &C[1621]))) { (void)b243(js_arr(Vs({ idx(sh_2653, 0), b242(js_mcall(E[0], W[887], M_none, 1, Vs({ N(0.98f) }))), idx(sh_2653, 1) }), 3), N((num(js_add((0.46f * num(get(E[3], W[763], &C[1622]))), more_2649)) * num(S_1619))), (tru(get(s_2645, W[910], &C[1623])) ? idx(RAINBOW_1672, 0) : base_2650), UNDEF); }
V around_2654 = js_fn(w401, Vs({ E[0], on1_2652 }), 2); (void)around_2654;
V seen_2655 = js_fn(w402, Vs({ E[0], more_2649 }), 2); (void)seen_2655;
if (tru(get(s_2645, W[910], &C[1628]))) { { int i_2670 = 4; (void)i_2670; for (; ((i_2670 >= 0)); i_2670--) { (void)b378(E[0], js_add(get(s_2645, W[920], &C[1629]), 0.02f), js_call(mix_1603, 3, Vs({ get(s_2645, W[920], &C[1630]), N(0.9f), N(((float)((5 - i_2670)) / (float)(5))) })), num(js_add(more_2649, (0.004f * (float)((4 - i_2670))))), idx(RAINBOW_1672, i_2670), 0.06f); } } }
if (tru(get(s_2645, W[911], &C[1631]))) { V col_2671 = ({ auto t_3203 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ get(b_2644, W[767], &C[1632]), S(W[329]) })); tru(t_3203) ? t_3203 : b239(c_2647, N(0.3f)); }); (void)col_2671;
{ int i_2672 = 0; (void)i_2672; for (; ((i_2672 < 5)); i_2672++) { (void)js_call(around_2654, 3, Vs({ N((0.02f + ((float)(i_2672) * 0.2f))), N(0.07f), col_2671 })); } }
{ int k_2673 = 0; (void)k_2673; for (; ((k_2673 < 10)); k_2673++) { float a_2674 = (((float)(k_2673) / (float)(10)) * TAU_1606); (void)a_2674;
V p_2675 = js_mcall(js_mcall(js_arr(Vs({ N((float)(0)), N(0.3f), N(0.6f), N(0.9f) }), 4), W[245], M_map, 1, Vs({ js_fn(w403, Vs({ seen_2655, val(a_2674) }), 2) })), W[250], M_filter, 1, Vs({ js_global("Boolean") })); (void)p_2675;
if (((js_len(p_2675) > (float)(1)))) { (void)b243(p_2675, N((0.07f * num(S_1619))), col_2671, UNDEF); } } } }
if (tru(get(s_2645, W[912], &C[1633]))) { { int i_2677 = 0; (void)i_2677; for (; ((i_2677 < 4)); i_2677++) { { int k_2678 = 0; (void)k_2678; for (; ((k_2678 < 9)); k_2678++) { V p_2679 = js_call(seen_2655, 2, Vs({ N((0.05f + ((float)(i_2677) * 0.25f))), N(((((float)(k_2678) + ((float)((i_2677 % 2)) / (float)(2))) / (float)(9)) * TAU_1606)) })); (void)p_2679;
if (tru(p_2679)) { (void)b245(idx(p_2679, 0), idx(p_2679, 1), N((0.085f * num(S_1619))), z_2648); } } } } } }
if (tru(get(s_2645, W[918], &C[1634]))) { { V l_3204 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3204.t != T_OBJ || l_3204.o->kind != K_ARR) js_bad("for of"); else for (int i_3205 = 0; i_3205 < l_3204.o->n; i_3205++) { V m_2680 = l_3204.o->v[i_3205]; (void)m_2680; { { V l_3207 = js_arr(Vs({ N((float)(0)), N(PI_1605) }), 2); if (l_3207.t != T_OBJ || l_3207.o->kind != K_ARR) js_bad("for of"); else for (int i_3208 = 0; i_3208 < l_3207.o->n; i_3208++) { V z0_2681 = l_3207.o->v[i_3208]; (void)z0_2681; { V a_2682 = js_add(z0_2681, (num(m_2680) * (tru(z0_2681) ? (-0.6f) : 0.6f))); (void)a_2682;
V F_2683 = js_mcall(E[0], W[447], M_none, 3, Vs({ N(0.74f), a_2682, more_2649 })); (void)F_2683;
V G2_2684 = js_mcall(E[0], W[447], M_none, 3, Vs({ N(1.02f), a_2682, N((-0.12f)) })); (void)G2_2684;
if (((num(idx(js_call(sub_1598, 2, Vs({ F_2683, js_mcall(E[0], W[887], M_none, 1, Vs({ N(0.74f) })) })), 2)) > (-0.05f)))) { (void)b243(js_arr(Vs({ b242(F_2683), b242(G2_2684) }), 2), N((0.24f * num(S_1619))), base_2650, UNDEF); } } } } } } } }
if (tru(front_2651)) { V neck_2685 = js_fn(w404, Vs({ on1_2652 }), 1); (void)neck_2685;
if (((((!tru(get(s_2645, W[921], &C[1635])) && !tru(get(s_2645, W[915], &C[1636]))) && !tru(get(s_2645, W[919], &C[1637]))) && !tru(get(s_2645, W[922], &C[1638]))) && !tru(get(s_2645, W[918], &C[1639])))) { (void)js_call(neck_2685, 3, Vs({ N(0.13f), N(0.5f), b239(E[2], N(0.06f)) })); }
if (tru(get(s_2645, W[918], &C[1640]))) { (void)js_call(neck_2685, 3, Vs({ N(0.28f), N(0.6f), E[2] })); }
if (tru(get(s_2645, W[922], &C[1641]))) { (void)({ auto a_3210 = js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(0.96f), N((float)(0)) })), js_call(on1_2652, 2, Vs({ N((-0.06f)), N((float)(0)) })) }), 2); auto a_3211 = N((0.05f * num(S_1619))); auto a_3212 = b239(c_2647, N(0.2f)); auto a_3213 = UNDEF; b243(a_3210, a_3211, a_3212, a_3213); });
{ V l_3214 = js_arr(Vs({ N(0.74f), N(0.5f), N(0.26f), N(0.04f) }), 4); if (l_3214.t != T_OBJ || l_3214.o->kind != K_ARR) js_bad("for of"); else for (int i_3215 = 0; i_3215 < l_3214.o->n; i_3215++) { V v_2689 = l_3214.o->v[i_3215]; (void)v_2689; { V p_2690 = js_call(on1_2652, 2, Vs({ v_2689, N((float)(0)) })); (void)p_2690;
(void)b245(idx(p_2690, 0), idx(p_2690, 1), N((0.055f * num(S_1619))), z_2648); } } } }
if (tru(get(s_2645, W[923], &C[1642]))) { (void)js_call(neck_2685, 3, Vs({ N(0.16f), N(0.4f), E[2] }));
{ V l_3217 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3217.t != T_OBJ || l_3217.o->kind != K_ARR) js_bad("for of"); else for (int i_3218 = 0; i_3218 < l_3217.o->n; i_3218++) { V m_2691 = l_3217.o->v[i_3218]; (void)m_2691; { (void)({ auto a_3220 = js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(1.04f), N((num(m_2691) * 0.62f)) })), js_call(on1_2652, 2, Vs({ N(0.8f), N((num(m_2691) * 0.34f)) })), js_call(on1_2652, 2, Vs({ N(0.92f), N((num(m_2691) * 0.04f)) })) }), 3); auto a_3221 = b239(c_2647, N(0.1f)); auto a_3222 = N((0.05f * num(S_1619))); b244(a_3220, a_3221, a_3222); }); } } } }
if (tru(get(s_2645, W[915], &C[1643]))) { (void)b244(js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(1.03f), N((-0.55f)) })), js_call(on1_2652, 2, Vs({ N(0.45f), N((float)(0)) })), js_call(on1_2652, 2, Vs({ N(1.03f), N(0.55f) })) }), 3), ((tru(get(s_2645, W[908], &C[1644])) && (!eq(z_2648, DARK_1608))) ? z_2648 : PALE_1610), N((0.05f * num(S_1619))));
{ V l_3223 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3223.t != T_OBJ || l_3223.o->kind != K_ARR) js_bad("for of"); else for (int i_3224 = 0; i_3224 < l_3223.o->n; i_3224++) { V m_2692 = l_3223.o->v[i_3224]; (void)m_2692; { (void)({ auto a_3226 = js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(1.03f), N((num(m_2692) * 0.5f)) })), js_call(on1_2652, 2, Vs({ N(0.42f), N((num(m_2692) * 0.02f)) })), js_call(on1_2652, 2, Vs({ N(0.7f), N((num(m_2692) * 0.75f)) })), js_call(on1_2652, 2, Vs({ N(0.95f), N((num(m_2692) * 0.85f)) })) }), 4); auto a_3227 = b239(c_2647, N(0.22f)); auto a_3228 = N((0.05f * num(S_1619))); b244(a_3226, a_3227, a_3228); }); } } }
{ V l_3229 = js_arr(Vs({ N(0.3f), N(0.1f) }), 2); if (l_3229.t != T_OBJ || l_3229.o->kind != K_ARR) js_bad("for of"); else for (int i_3230 = 0; i_3230 < l_3229.o->n; i_3230++) { V v_2693 = l_3229.o->v[i_3230]; (void)v_2693; { V p_2694 = js_call(on1_2652, 2, Vs({ v_2693, N(0.06f) })); (void)p_2694;
(void)b245(idx(p_2694, 0), idx(p_2694, 1), N((0.06f * num(S_1619))), z_2648); } } }
(void)({ auto a_3232 = js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(0.42f), N(0.02f) })), js_call(on1_2652, 2, Vs({ N((-0.18f)), N((float)(0)) })) }), 2); auto a_3233 = N((0.045f * num(S_1619))); auto a_3234 = b239(c_2647, N(0.3f)); auto a_3235 = UNDEF; b243(a_3232, a_3233, a_3234, a_3235); }); }
if (tru(get(s_2645, W[921], &C[1645]))) { (void)js_call(neck_2685, 3, Vs({ N(0.34f), N(0.42f), E[2] }));
(void)({ auto a_3236 = js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(1.02f), N(0.55f) })), js_call(on1_2652, 2, Vs({ N(0.62f), N(0.02f) })), js_call(on1_2652, 2, Vs({ N(0.2f), N((-0.7f)) })) }), 3); auto a_3237 = N((0.17f * num(S_1619))); auto a_3238 = b239(c_2647, N(0.16f)); auto a_3239 = UNDEF; b243(a_3236, a_3237, a_3238, a_3239); });
(void)({ auto a_3240 = js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(1.02f), N((-0.55f)) })), js_call(on1_2652, 2, Vs({ N(0.66f), N((-0.05f)) })) }), 2); auto a_3241 = N((0.17f * num(S_1619))); auto a_3242 = b239(c_2647, N(0.16f)); auto a_3243 = UNDEF; b243(a_3240, a_3241, a_3242, a_3243); }); }
if (tru(get(s_2645, W[919], &C[1646]))) { (void)js_call(neck_2685, 3, Vs({ N(0.12f), N(0.5f), b239(E[2], N(0.06f)) }));
{ V l_3244 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3244.t != T_OBJ || l_3244.o->kind != K_ARR) js_bad("for of"); else for (int i_3245 = 0; i_3245 < l_3244.o->n; i_3245++) { V m_2695 = l_3244.o->v[i_3245]; (void)m_2695; { (void)b243(js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(0.9f), N((num(m_2695) * 0.3f)) })), js_call(on1_2652, 2, Vs({ N(0.66f), N((num(m_2695) * 0.3f)) })) }), 2), N((0.06f * num(S_1619))), z_2648, UNDEF); } } }
(void)({ auto a_3247 = js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(0.3f), N((-0.5f)) })), js_call(on1_2652, 2, Vs({ N(0.3f), N(0.5f) })), js_call(on1_2652, 2, Vs({ N(0.06f), N(0.85f) })), js_call(on1_2652, 2, Vs({ N(0.06f), N((-0.85f)) })) }), 4); auto a_3248 = b239(c_2647, N(0.12f)); auto a_3249 = N((0.08f * num(S_1619))); b244(a_3247, a_3248, a_3249); }); }
if (tru(get(s_2645, W[924], &C[1647]))) { V p_2696 = js_call(on1_2652, 2, Vs({ N(0.55f), N((float)(0)) })); (void)p_2696;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(p_2696, 0), idx(p_2696, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ N(atan2f(num(idx(get(get(get(E[0], W[886], &C[1648]), W[557], &C[1649]), W[783], &C[1650]), 0)), num(idx(get(get(get(E[0], W[886], &C[1651]), W[557], &C[1652]), W[783], &C[1653]), 1)))) }));
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ js_call(cl_1604, 3, Vs({ idx(get(get(get(E[0], W[886], &C[1654]), W[557], &C[1655]), W[92], &C[1656]), 0), N(0.12f), N((float)(1)) })), N((float)(1)) }));
if ((eq(get(s_2645, W[924], &C[1657]), S(W[925])))) { (void)b300((0.3f * num(S_1619))); } else { (void)b299((0.36f * num(S_1619)), 0.45f); }
set(g_1618, W[213], z_2648, &C[1658]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr); }
if (tru(get(s_2645, W[916], &C[1659]))) { V p_2697 = js_call(on1_2652, 2, Vs({ N(0.56f), N((float)(0)) })); (void)p_2697;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
set(g_1618, W[212], val((0.1f * num(S_1619))), &C[1660]);
set(g_1618, W[214], z_2648, &C[1661]);
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[832], M_ellipse, 7, Vs({ idx(p_2697, 0), idx(p_2697, 1), N(((0.27f * num(S_1619)) * mx(0.1f, num(idx(get(get(get(E[0], W[886], &C[1662]), W[557], &C[1663]), W[92], &C[1664]), 0))))), N((0.27f * num(S_1619))), N((float)(0)), N((float)(0)), N(TAU_1606) }));
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr);
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr); } }
if (tru(get(s_2645, W[913], &C[1665]))) { { int i_2698 = 0; (void)i_2698; for (; ((i_2698 < 5)); i_2698++) { float v_2699 = (0.02f + ((float)(i_2698) * 0.19f)); (void)v_2699;
V p_2700 = js_arr(nullptr, 0); (void)p_2700;
{ int k_2701 = (-5); (void)k_2701; for (; ((k_2701 <= 5)); k_2701++) { float a_2702 = ((((float)(k_2701) / (float)(5)) * PI_1605) / (float)(2)); (void)a_2702;
V F_2703 = get(get(E[0], W[886], &C[1666]), W[557], &C[1667]); (void)F_2703;
float y_2704 = atan2f(num(idx(get(F_2703, W[785], &C[1668]), 0)), num(idx(get(F_2703, W[785], &C[1669]), 2))); (void)y_2704;
(void)js_mcall(p_2700, W[219], M_push, 1, Vs({ js_call(on1_2652, 2, Vs({ N(v_2699), N((a_2702 - y_2704)) })) })); } }
(void)b243(p_2700, N((0.13f * num(S_1619))), z_2648, UNDEF); } } }
if (tru(get(s_2645, W[914], &C[1670]))) { (void)b378(E[0], N((num(get(s_2645, W[920], &C[1671])) - 0.02f)), js_add(get(s_2645, W[920], &C[1672]), 0.06f), num(more_2649), b239(c_2647, N(0.22f)), 0.2f); }
if (tru(get(s_2645, W[921], &C[1673]))) { (void)b378(E[0], N(0.13f), N(0.2f), num(js_add(more_2649, 0.02f)), DARK_1608, 0.1f);
if (tru(front_2651)) { { V l_3250 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3250.t != T_OBJ || l_3250.o->kind != K_ARR) js_bad("for of"); else for (int i_3251 = 0; i_3251 < l_3250.o->n; i_3251++) { V m_2705 = l_3250.o->v[i_3251]; (void)m_2705; { (void)b243(js_arr(Vs({ js_call(on1_2652, 3, Vs({ N(0.16f), N((num(m_2705) * 0.06f)), N(0.04f) })), js_call(on1_2652, 3, Vs({ N((-0.12f)), N((num(m_2705) * 0.22f)), N(0.06f) })) }), 2), N((0.12f * num(S_1619))), DARK_1608, UNDEF); } } } } }
if (tru(get(s_2645, W[258], &C[1674]))) { (void)b378(E[0], N(0.3f), N(0.35f), num(more_2649), b239(c_2647, N(0.22f)), 0.1f); }
if (tru(get(s_2645, W[907], &C[1675]))) { (void)b378(E[0], N((-0.06f)), N(0.3f), num(js_add(more_2649, 0.03f)), c_2647, 0.2f);
{ V l_3253 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3253.t != T_OBJ || l_3253.o->kind != K_ARR) js_bad("for of"); else for (int i_3254 = 0; i_3254 < l_3253.o->n; i_3254++) { V m_2706 = l_3253.o->v[i_3254]; (void)m_2706; { { V l_3256 = js_arr(Vs({ N((float)(0)), N(PI_1605) }), 2); if (l_3256.t != T_OBJ || l_3256.o->kind != K_ARR) js_bad("for of"); else for (int i_3257 = 0; i_3257 < l_3256.o->n; i_3257++) { V z0_2707 = l_3256.o->v[i_3257]; (void)z0_2707; { V a_2708 = js_add(z0_2707, (num((tru(z0_2707) ? N((-num(m_2706))) : m_2706)) * 0.55f)); (void)a_2708;
V p_2709 = js_mcall(E[0], W[447], M_none, 3, Vs({ N(0.72f), a_2708, js_add(more_2649, 0.02f) })); (void)p_2709;
if (((num(idx(js_call(sub_1598, 2, Vs({ p_2709, js_mcall(E[0], W[887], M_none, 1, Vs({ N(0.72f) })) })), 2)) > (-0.02f)))) { (void)b243(js_arr(Vs({ b242(p_2709), b242(js_mcall(E[0], W[447], M_none, 3, Vs({ N(1.02f), a_2708, N(0.04f) }))) }), 2), N((0.16f * num(S_1619))), c_2647, UNDEF); } } } } } } }
if (((num(idx(get(get(get(E[0], W[886], &C[1676]), W[557], &C[1677]), W[785], &C[1678]), 2)) > 0.06f))) { (void)b244(js_arr(Vs({ js_call(on1_2652, 2, Vs({ N(0.3f), N((-0.75f)) })), js_call(on1_2652, 2, Vs({ N(0.74f), N((-0.6f)) })), js_call(on1_2652, 2, Vs({ N(0.74f), N(0.6f) })), js_call(on1_2652, 2, Vs({ N(0.3f), N(0.75f) })) }), 4), c_2647, N((0.08f * num(S_1619))));
{ V l_3259 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3259.t != T_OBJ || l_3259.o->kind != K_ARR) js_bad("for of"); else for (int i_3260 = 0; i_3260 < l_3259.o->n; i_3260++) { V m_2710 = l_3259.o->v[i_3260]; (void)m_2710; { V p_2711 = js_call(on1_2652, 2, Vs({ N(0.72f), N((num(m_2710) * 0.55f)) })); (void)p_2711;
(void)b245(idx(p_2711, 0), idx(p_2711, 1), N((0.065f * num(S_1619))), z_2648); } } } } }
return UNDEF;
}
static V w399(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b399(E, (n > 0 ? A[0] : UNDEF))); }
/* body, avatar-draw.js:316 */
static V b397(V B_2636, V L_2637, V T_2638) {
V D_2639 = get(B_2636, W[768], &C[1580]); (void)D_2639;
V skin_2640 = idx(get(get(P_1594, W[626], &C[1581]), W[447], &C[1582]), get(get(get(B_2636, W[767], &C[1583]), W[307], &C[1584]), W[306], &C[1585])); (void)skin_2640;
V q_2641 = get(B_2636, W[764], &C[1586]); (void)q_2641;
if ((((eq(get(B_2636, W[917], &C[1587]), S(W[329]))) || (eq(get(B_2636, W[917], &C[1588]), S(W[333])))) || (tru(get(B_2636, W[777], &C[1589])) && (tru(get(get(B_2636, W[777], &C[1590]), W[329], &C[1591])) || tru(get(get(B_2636, W[777], &C[1592]), W[333], &C[1593])))))) { (void)b378(T_2638, N((float)(0)), N(0.95f), (-0.03f), S(W[856]), 0.16f); }
(void)js_call(L_2637, 2, Vs({ S(W[333]), js_fn(w398, Vs({ T_2638 }), 1) }));
(void)({ auto a_3198 = js_arr(Vs({ b242(js_mcall(T_2638, W[887], M_none, 1, Vs({ N(0.98f) }))), b242(idx(q_2641, get(I_1596, W[804], &C[1601]))) }), 2); auto a_3199 = N(((0.5f * num(get(D_2639, W[763], &C[1602]))) * num(S_1619))); auto a_3200 = b239(skin_2640, N(0.12f)); auto a_3201 = UNDEF; b243(a_3198, a_3199, a_3200, a_3201); });
(void)js_call(L_2637, 2, Vs({ S(W[329]), js_fn(w399, Vs({ T_2638, q_2641, skin_2640, D_2639 }), 4) }));
return UNDEF;
}
static V w397(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b397((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b406(V s_2720, V p_2721) {
return js_add(s_2720, idx(p_2721, 1));
}
static V w406(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b406((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:345 */
static V b407(V s_2722, V p_2723) {
return js_add(s_2722, idx(p_2723, 1));
}
static V w407(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b407((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* hem, avatar-draw.js:345 */
static V b405(V B_2712) {
V h_2713 = get(B_2712, W[772], &C[1679]); (void)h_2713;
if (((!tru(h_2713) || !tru(get(h_2713, W[654], &C[1680]))) || !tru(get(h_2713, W[266], &C[1681])))) { return UNDEF; }
V c_2714 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2712, W[767], &C[1682]), get(h_2713, W[169], &C[1683]) })); (void)c_2714;
V top_2715 = js_mcall(get(h_2713, W[266], &C[1684]), W[245], M_map, 1, Vs({ at_1622 })); (void)top_2715;
V bot_2716 = js_mcall(get(h_2713, W[654], &C[1685]), W[245], M_map, 1, Vs({ at_1622 })); (void)bot_2716;
(void)b244(b375(js_mcall(top_2715, W[246], M_concat, 1, Vs({ bot_2716 }))), c_2714, N((0.14f * num(S_1619))));
float inside_2717 = ((num(js_mcall(get(h_2713, W[654], &C[1686]), W[884], M_reduce, 2, Vs({ js_fn(w406, nullptr, 0), N((float)(0)) }))) / (float)(8)) - (num(js_mcall(get(h_2713, W[266], &C[1687]), W[884], M_reduce, 2, Vs({ js_fn(w407, nullptr, 0), N((float)(0)) }))) / (float)(8))); (void)inside_2717;
V low_2718 = b375(bot_2716); (void)low_2718;
(void)b244(low_2718, b239(c_2714, N((((inside_2717 < (float)(0))) ? 0.1f : 0.25f))), N((0.06f * num(S_1619))));
V kind_2719 = ((eq(get(h_2713, W[169], &C[1688]), S(W[333]))) ? js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2712, W[767], &C[1689]), S(W[333]) })) : S(W[391])); (void)kind_2719;
if (((eq(kind_2719, S(W[597]))) || (eq(kind_2719, S(W[598]))))) { V col_2724 = ({ auto t_3262 = js_mcall(P_1594, W[31], M_trim, 2, Vs({ get(B_2712, W[767], &C[1690]), S(W[333]) })); tru(t_3262) ? t_3262 : b239(c_2714, N(0.24f)); }); (void)col_2724;
{ int i_2725 = 0; (void)i_2725; for (; ((i_2725 < 8)); i_2725++) { if ((((num(idx(idx(get(h_2713, W[654], &C[1691]), i_2725), 2)) - num(idx(idx(get(B_2712, W[764], &C[1692]), get(I_1596, W[802], &C[1693])), 2))) > (-0.1f)))) { (void)b243(js_arr(Vs({ idx(top_2715, i_2725), idx(bot_2716, i_2725) }), 2), N((((eq(kind_2719, S(W[597]))) ? 0.08f : 0.05f) * num(S_1619))), col_2724, UNDEF); } } } }
return UNDEF;
}
static V w405(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b405((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:347 */
static bool b410(V s_2732) {
return (eq(get(s_2732, W[103], &C[1695]), S(W[850])));
}
static V w410(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b410((n > 0 ? A[0] : UNDEF))); }
/* cape, avatar-draw.js:347 */
static V b409(V B_2728) {
V l_2729 = js_mcall(get(B_2728, W[771], &C[1694]), W[250], M_filter, 1, Vs({ js_fn(w410, nullptr, 0) })); (void)l_2729;
if (!tru(js_len(l_2729))) { return UNDEF; }
V c_2730 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2728, W[767], &C[1696]), S(W[184]) })); (void)c_2730;
V n_2731 = get(idx(l_2729, 0), W[292], &C[1697]); (void)n_2731;
{ int i_2733 = 0; (void)i_2733; for (; (((float)(i_2733) < (js_len(l_2729) - (float)(1)))); i_2733++) { V a_2734 = js_mcall(get(idx(l_2729, i_2733), W[654], &C[1698]), W[245], M_map, 1, Vs({ at_1622 })); (void)a_2734;
V b_2735 = js_mcall(get(idx(l_2729, (i_2733 + 1)), W[654], &C[1699]), W[245], M_map, 1, Vs({ at_1622 })); (void)b_2735;
{ int k_2736 = 0; (void)k_2736; for (; (((float)(k_2736) < num(n_2731))); k_2736++) { (void)b244(js_arr(Vs({ idx(a_2734, k_2736), idx(b_2735, k_2736), idx(b_2735, (k_2736 + 1)), idx(a_2734, (k_2736 + 1)) }), 4), (tru((i_2733 % 2)) ? b239(c_2730, N(0.07f)) : c_2730), N((0.06f * num(S_1619)))); } } } }
return UNDEF;
}
static V w409(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b409((n > 0 ? A[0] : UNDEF))); }
/* q0, avatar-draw.js:346 */
static V b408(V b_2726, V i_2727) {
return idx(get(b_2726, W[764], &C[1703]), i_2727);
}
static V w408(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b408((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* p, avatar-draw.js:351 */
static V b413(V *E, V v_2751) {
return js_mcall(E[0], W[447], M_none, 3, Vs({ v_2751, N((float)(0)), E[1] }));
}
static V w413(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b413(E, (n > 0 ? A[0] : UNDEF))); }
/* flat, avatar-draw.js:351 */
static V b414(V *E, V v_2752, V fn_2753) {
if (((num(idx(get(E[0], W[785], &C[1715]), 2)) < 0.05f))) { return UNDEF; }
V o_2754 = b242(js_call(E[1], 1, Vs({ v_2752 }))); (void)o_2754;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(o_2754, 0), idx(o_2754, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ N(atan2f(num(idx(get(E[0], W[783], &C[1716]), 0)), num(idx(get(E[0], W[783], &C[1717]), 1)))) }));
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ N(((num(S_1619) * num(E[2])) * num(js_call(cl_1604, 3, Vs({ idx(get(E[0], W[92], &C[1718]), 0), N(0.15f), N((float)(1)) }))))), N((num(S_1619) * num(E[2]))) }));
(void)js_call(fn_2753, 0, nullptr);
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w414(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b414(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:352 */
static V b415(V *E) {
{ V l_3266 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3266.t != T_OBJ || l_3266.o->kind != K_ARR) js_bad("for of"); else for (int i_3267 = 0; i_3267 < l_3266.o->n; i_3267++) { V m_2755 = l_3266.o->v[i_3267]; (void)m_2755; { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((num(m_2755) * 0.06f)), N((-0.09f)) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N((num(m_2755) * 0.3f)), N((-0.28f)), N((num(m_2755) * 0.56f)), N((-0.36f)), N((num(m_2755) * 0.54f)), N((-0.08f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((num(m_2755) * 0.5f)), N(0.02f), N((num(m_2755) * 0.54f)), N(0.12f) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N((num(m_2755) * 0.56f)), N(0.38f), N((num(m_2755) * 0.3f)), N(0.28f), N((num(m_2755) * 0.06f)), N(0.09f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], E[0], &C[1719]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); } } }
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[235], M_roundRect, 5, Vs({ N((-0.12f)), N((-0.12f)), N(0.24f), N(0.24f), N(0.08f) }));
set(g_1618, W[213], b239(E[0], N(0.3f)), &C[1720]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w415(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b415(E)); }
/* a function, avatar-draw.js:353 */
static V b416(V *E) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.06f)), N(0.05f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.06f), N(0.05f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.17f), N(0.95f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((float)(0)), N(1.15f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((-0.17f)), N(0.95f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], E[0], &C[1721]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.14f)), N((-0.12f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.14f), N((-0.12f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.07f), N(0.1f) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((-0.07f)), N(0.1f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], b239(E[0], N(0.25f)), &C[1722]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w416(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b416(E)); }
/* loop, avatar-draw.js:354 */
static V b417(V *E, V v0_2756, V v1_2757, float n_2758, float w_2759, V col_2760) {
V o_2761 = js_arr(nullptr, 0); (void)o_2761;
{ int i_2762 = 0; (void)i_2762; for (; (((float)(i_2762) <= n_2758)); i_2762++) { V a_2763 = js_call(mix_1603, 3, Vs({ N((-1.5f)), N(1.5f), N(((float)(i_2762) / n_2758)) })); (void)a_2763;
V v_2764 = js_call(mix_1603, 3, Vs({ v0_2756, v1_2757, N(cosf(((num(a_2763) * PI_1605) / (float)(3)))) })); (void)v_2764;
V q_2765 = js_mcall(E[0], W[447], M_none, 3, Vs({ v_2764, N((num(a_2763) * 0.8f)), E[1] })); (void)q_2765;
if (((num(idx(js_call(sub_1598, 2, Vs({ q_2765, js_mcall(E[0], W[887], M_none, 1, Vs({ v_2764 })) })), 2)) > (-0.08f)))) { (void)js_mcall(o_2761, W[219], M_push, 1, Vs({ b242(q_2765) })); } } }
(void)b243(o_2761, N((w_2759 * num(S_1619))), col_2760, UNDEF);
return UNDEF;
}
static V w417(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b417(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-draw.js:355 */
static V b418(V *E) {
(void)b245(N((float)(0)), N((float)(0)), N(((eq(E[0], S(W[576]))) ? 0.24f : 0.11f)), ((eq(E[0], S(W[576]))) ? S(W[876]) : E[1]));
if ((eq(E[0], S(W[576])))) { (void)b299(0.14f, 0.45f);
set(g_1618, W[213], S(W[926]), &C[1723]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr); }
return UNDEF;
}
static V w418(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b418(E)); }
/* a function, avatar-draw.js:357 */
static V b419(V *E, V q_2773, float i_2774) {
if (((eq(get(q_2773, W[169], &C[1725]), S(W[184]))) && ((num(idx(get(get(get(E[0], W[886], &C[1726]), W[557], &C[1727]), W[785], &C[1728]), 2)) > (-0.2f))))) { (void)b282(q_2773, b239(E[1], N((tru(fmodf(i_2774, (float)(2))) ? 0.12f : (float)(0))))); }
return UNDEF;
}
static V w419(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b419(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* a function, avatar-draw.js:358 */
static V b420(V *E) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.5f)), N((-0.16f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.02f), N(0.5f), N((-0.16f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.06f), N(0.5f) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((float)(0)), N(0.58f), N((-0.06f)), N(0.5f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], E[0], &C[1731]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
{ V l_3269 = js_arr(Vs({ js_arr(Vs({ N((-0.2f)), N(0.05f) }), 2), js_arr(Vs({ N(0.2f), N(0.05f) }), 2), js_arr(Vs({ N((float)(0)), N(0.28f) }), 2) }), 3); if (l_3269.t != T_OBJ || l_3269.o->kind != K_ARR) js_bad("for of"); else for (int i_3270 = 0; i_3270 < l_3269.o->n; i_3270++) { V t_3271 = l_3269.o->v[i_3270]; V x_2775 = idx(t_3271, 0); (void)x_2775; V y_2776 = idx(t_3271, 1); (void)y_2776; { (void)b245(x_2775, y_2776, N(0.05f), b240(E[0])); } } }
return UNDEF;
}
static V w420(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b420(E)); }
/* a function, avatar-draw.js:349 */
static V b412(V *E, V b_2740) {
if ((eq(js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2740, W[767], &C[1700]), S(W[184]) })), S(W[578])))) { if (tru(get(E[0], W[681], &C[1701]))) { V c_2749 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2740, W[767], &C[1702]), S(W[184]) })); (void)c_2749;
V l_2750 = js_mcall(js_arr(Vs({ b408(b_2740, get(I_1596, W[805], &C[1704])), js_mcall(E[0], W[887], M_none, 1, Vs({ N(0.94f) })), b408(b_2740, get(I_1596, W[806], &C[1705])) }), 3), W[245], M_map, 1, Vs({ at_1622 })); (void)l_2750;
(void)b243(b248(({ V t_3263 = js_arr(nullptr, 0); js_push_all(t_3263, idx(l_2750, 0)); js_push(t_3263, N((float)(0))); t_3263; }), js_arr(Vs({ idx(idx(l_2750, 1), 0), js_add(idx(idx(l_2750, 1), 1), (0.12f * num(S_1619))), N((float)(0)) }), 3), ({ V t_3264 = js_arr(nullptr, 0); js_push_all(t_3264, idx(l_2750, 2)); js_push(t_3264, N((float)(0))); t_3264; }), (float)(8), 0.4f), N((0.16f * num(S_1619))), c_2749, UNDEF);
(void)b245(idx(idx(l_2750, 1), 0), js_add(idx(idx(l_2750, 1), 1), (0.06f * num(S_1619))), N((0.12f * num(S_1619))), S(W[876])); }
return UNDEF; }
V kind_2741 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2740, W[767], &C[1706]), S(W[184]) })); (void)kind_2741;
V c_2742 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(b_2740, W[767], &C[1707]), S(W[184]) })); (void)c_2742;
V s_2743 = b278(num(get(get(get(b_2740, W[767], &C[1708]), W[184], &C[1709]), W[24], &C[1710]))); (void)s_2743;
V F_2744 = get(get(E[0], W[886], &C[1711]), W[557], &C[1712]); (void)F_2744;
if ((eq(kind_2741, S(W[323])))) { return UNDEF; }
V fat_2745 = js_add(({ auto t_3265 = get(idx(SHIRT_1673, js_mcall(P_1594, W[23], M_none, 2, Vs({ get(b_2740, W[767], &C[1713]), S(W[329]) }))), W[858], &C[1714]); tru(t_3265) ? t_3265 : N((float)(0)); }), 0.06f); (void)fat_2745;
V p_2746 = js_fn(w413, Vs({ E[0], fat_2745 }), 2); (void)p_2746;
V flat_2747 = js_fn(w414, Vs({ F_2744, p_2746, s_2743 }), 3); (void)flat_2747;
if ((eq(kind_2741, S(W[332])))) { (void)js_call(flat_2747, 2, Vs({ N(0.93f), js_fn(w415, Vs({ c_2742 }), 1) })); }
if ((eq(kind_2741, S(W[573])))) { (void)js_call(flat_2747, 2, Vs({ N(0.93f), js_fn(w416, Vs({ c_2742 }), 1) })); }
V loop_2748 = js_fn(w417, Vs({ E[0], fat_2745 }), 2); (void)loop_2748;
if (((eq(kind_2741, S(W[575]))) || (eq(kind_2741, S(W[576]))))) { (void)js_call(loop_2748, 5, Vs({ N(1.04f), N(((eq(kind_2741, S(W[576]))) ? 0.52f : 0.78f)), N((float)(12)), N(((eq(kind_2741, S(W[576]))) ? 0.1f : 0.06f)), ((eq(kind_2741, S(W[576]))) ? c_2742 : S(W[876])) }));
(void)js_call(flat_2747, 2, Vs({ N(((eq(kind_2741, S(W[576]))) ? 0.48f : 0.74f)), js_fn(w418, Vs({ kind_2741, c_2742 }), 2) })); }
if (((eq(kind_2741, S(W[550]))) || (eq(kind_2741, S(W[579]))))) { { int i_2766 = 0; (void)i_2766; for (; ((i_2766 < 13)); i_2766++) { V a_2767 = js_call(mix_1603, 3, Vs({ N((-1.7f)), N(1.7f), N(((float)(i_2766) / (float)(12))) })); (void)a_2767;
V q_2768 = js_mcall(E[0], W[447], M_none, 3, Vs({ js_call(mix_1603, 3, Vs({ N(1.04f), N(0.56f), N(powr(cosf((((num(a_2767) / 1.7f) * PI_1605) / (float)(2))), 0.8f)) })), N((num(a_2767) * 0.75f)), fat_2745 })); (void)q_2768;
V o_2769 = b242(q_2768); (void)o_2769;
if (((num(idx(js_call(sub_1598, 2, Vs({ q_2768, js_mcall(E[0], W[887], M_none, 1, Vs({ N(0.8f) })) })), 2)) < (-0.1f)))) { continue; }
if ((eq(kind_2741, S(W[579])))) { (void)b245(idx(o_2769, 0), idx(o_2769, 1), N(((0.085f * num(s_2743)) * num(S_1619))), c_2742); } else { float k_2770 = ((0.13f * num(s_2743)) * num(S_1619)); (void)k_2770;
{ int j_2771 = 0; (void)j_2771; for (; ((j_2771 < 5)); j_2771++) { (void)b245(js_add(idx(o_2769, 0), ((cosf(((float)(j_2771) * 1.257f)) * k_2770) * 0.75f)), js_add(idx(o_2769, 1), ((sinf(((float)(j_2771) * 1.257f)) * k_2770) * 0.75f)), N((k_2770 * 0.6f)), (tru((i_2766 % 2)) ? c_2742 : b236(c_2742, PALE_1610, N(0.5f)))); } }
(void)b245(idx(o_2769, 0), idx(o_2769, 1), N((k_2770 * 0.5f)), S(W[442])); } } } }
if ((eq(kind_2741, S(W[574])))) { (void)js_mcall(get(b_2740, W[771], &C[1724]), W[204], M_forEach, 1, Vs({ js_fn(w419, Vs({ E[0], c_2742 }), 2) }));
V y_2772 = b242(js_mcall(E[0], W[887], M_none, 1, Vs({ N(1.f) }))); (void)y_2772;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(y_2772, 0), idx(y_2772, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ N(atan2f(num(idx(get(F_2744, W[783], &C[1729]), 0)), num(idx(get(F_2744, W[783], &C[1730]), 1)))) }));
(void)b246(N((float)(0)), N(((-0.06f) * num(S_1619))), N(((0.6f * powr(num(s_2743), 0.5f)) * num(S_1619))), N(((0.27f * powr(num(s_2743), 0.5f)) * num(S_1619))), N((float)(0)), c_2742);
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr); }
if ((eq(kind_2741, S(W[577])))) { (void)js_call(flat_2747, 2, Vs({ N(0.94f), js_fn(w420, Vs({ c_2742 }), 1) })); }
return UNDEF;
}
static V w412(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b412(E, (n > 0 ? A[0] : UNDEF))); }
/* tie, avatar-draw.js:348 */
static V b411(V B_2737, V L_2738, V T_2739) {
(void)js_call(L_2738, 2, Vs({ S(W[184]), js_fn(w412, Vs({ T_2739 }), 1) }));
return UNDEF;
}
static V w411(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b411((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* P1, avatar-draw.js:363 */
static V b422(V *E, float k_2791) {
return b242(js_call(add_1597, 3, Vs({ E[0], E[1], N((k_2791 * num(E[2]))) })));
}
static V w422(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b422(E, (n > 0 ? num(A[0]) : NAN))); }
/* turned, avatar-draw.js:363 */
static V b423(V *E, V k_2792, V fn_2793) {
V o_2794 = js_call(E[0], 1, Vs({ k_2792 })); (void)o_2794;
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(o_2794, 0), idx(o_2794, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ N(num(E[1])) }));
(void)js_mcall(g_1618, W[282], M_scale, 2, Vs({ N(num(E[2])), N(num(E[2])) }));
(void)js_call(fn_2793, 0, nullptr);
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w423(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b423(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:364 */
static bool b424(V v_2799) {
return (eq(get(v_2799, W[169], &C[1743]), S(W[340])));
}
static V w424(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b424((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:365 */
static V b425(V *E) {
(void)b299(0.34f, 0.45f);
set(g_1618, W[213], E[0], &C[1747]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w425(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b425(E)); }
/* a function, avatar-draw.js:366 */
static V b426(V *E) {
{ int i_2802 = 0; (void)i_2802; for (; ((i_2802 < 6)); i_2802++) { (void)b245(N((cosf(((float)(i_2802) * 1.047f)) * 0.22f)), N((sinf(((float)(i_2802) * 1.047f)) * 0.22f)), N(0.16f), E[0]); } }
(void)b245(N((float)(0)), N((float)(0)), N(0.15f), S(W[442]));
return UNDEF;
}
static V w426(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b426(E)); }
/* a function, avatar-draw.js:366 */
static V b427(V *E) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((-0.22f)), N((-0.3f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(0.22f), N((-0.3f)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((float)(0)), N(0.35f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], S(W[927]), &C[1748]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)b245(N((float)(0)), N((-0.42f)), N(0.28f), E[0]);
(void)b245(N((float)(0)), N((-0.72f)), N(0.2f), b236(E[0], PALE_1610, N(0.55f)));
return UNDEF;
}
static V w427(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b427(E)); }
/* a function, avatar-draw.js:367 */
static V b428(V *E) {
float w_2803 = (sinf((num(({ auto t_3272 = get(E[0], W[201], &C[1749]); tru(t_3272) ? t_3272 : N((float)(0)); })) * (float)(7))) * 0.08f); (void)w_2803;
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((float)(0)), N((float)(0)) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N(0.4f), N(((-0.16f) + w_2803)), N(0.7f), N((0.16f - w_2803)), N(1.1f), N(w_2803) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(1.1f), N((0.68f + w_2803)) }));
(void)js_mcall(g_1618, W[277], M_bezierCurveTo, 6, Vs({ N(0.7f), N((0.84f - w_2803)), N(0.4f), N((0.52f + w_2803)), N((float)(0)), N(0.68f) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], E[1], &C[1750]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
return UNDEF;
}
static V w428(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b428(E)); }
/* a function, avatar-draw.js:368 */
static V b429(V *E) {
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[207], M_arc, 5, Vs({ N((float)(0)), N(0.55f), N(1.25f), N(PI_1605), N(TAU_1606) }));
{ int i_2804 = 0; (void)i_2804; for (; ((i_2804 < 4)); i_2804++) { (void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N(((1.25f - 0.3125f) - ((float)(i_2804) * 0.625f))), N(0.32f), N((0.625f - ((float)(i_2804) * 0.625f))), N(0.55f) })); } }
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], E[0], &C[1751]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
{ V l_3273 = js_arr(Vs({ N((-0.31f)), N(0.31f) }), 2); if (l_3273.t != T_OBJ || l_3273.o->kind != K_ARR) js_bad("for of"); else for (int i_3274 = 0; i_3274 < l_3273.o->n; i_3274++) { V x_2805 = l_3273.o->v[i_3274]; (void)x_2805; { (void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((float)(0)), N((-0.7f)) }));
(void)js_mcall(g_1618, W[229], M_quadraticCurveTo, 4, Vs({ N((num(x_2805) * 1.9f)), N((-0.3f)), N((num(x_2805) * (float)(2))), N(0.52f) }));
set(g_1618, W[212], val(0.04f), &C[1752]);
set(g_1618, W[214], b239(E[0], N(0.25f)), &C[1753]);
(void)js_mcall(g_1618, W[216], M_stroke, 0, nullptr); } } }
return UNDEF;
}
static V w429(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b429(E)); }
/* hold, avatar-draw.js:362 */
static V b421(V B_2777) {
V kind_2778 = js_mcall(P_1594, W[23], M_none, 2, Vs({ get(B_2777, W[767], &C[1732]), S(W[340]) })); (void)kind_2778;
if ((eq(kind_2778, S(W[323])))) { return UNDEF; }
V c_2779 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2777, W[767], &C[1733]), S(W[340]) })); (void)c_2779;
float s_2780 = (1.25f * num(b278(num(get(get(get(B_2777, W[767], &C[1734]), W[340], &C[1735]), W[24], &C[1736]))))); (void)s_2780;
V q_2781 = get(B_2777, W[764], &C[1737]); (void)q_2781;
V F_2782 = get(js_mcall(B_2777, W[801], M_none, 0, nullptr), W[557], &C[1738]); (void)F_2782;
V h_2783 = idx(q_2781, get(I_1596, W[810], &C[1739])); (void)h_2783;
V e_2784 = js_call(unit_1600, 1, Vs({ js_call(sub_1598, 2, Vs({ h_2783, idx(q_2781, get(I_1596, W[808], &C[1740])) })) })); (void)e_2784;
V up_2785 = js_call(unit_1600, 1, Vs({ js_call(add_1597, 3, Vs({ js_call(add_1597, 3, Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)), N((float)(0)) }), 3), get(F_2782, W[783], &C[1741]), N(0.9f) })), e_2784, N(0.35f) })) })); (void)up_2785;
V P1_2786 = js_fn(w422, Vs({ h_2783, up_2785, val(s_2780) }), 3); (void)P1_2786;
V a_2787 = js_call(P1_2786, 1, Vs({ N((float)(0)) })); (void)a_2787;
float z_2788 = atan2f((num(idx(js_call(P1_2786, 1, Vs({ N((float)(1)) })), 0)) - num(idx(a_2787, 0))), (num(idx(a_2787, 1)) - num(idx(js_call(P1_2786, 1, Vs({ N((float)(1)) })), 1)))); (void)z_2788;
float K_2789 = (num(S_1619) * s_2780); (void)K_2789;
V turned_2790 = js_fn(w423, Vs({ P1_2786, val(z_2788), val(K_2789) }), 3); (void)turned_2790;
if ((eq(kind_2778, S(W[613])))) { V t_2795 = js_mcall(get(B_2777, W[771], &C[1742]), W[308], M_find, 1, Vs({ js_fn(w424, nullptr, 0) })); (void)t_2795;
if ((!tru(t_2795) || !tru(get(t_2795, W[654], &C[1744])))) { return UNDEF; }
V p_2796 = js_mcall(get(t_2795, W[654], &C[1745]), W[245], M_map, 1, Vs({ at_1622 })); (void)p_2796;
V o_2797 = idx(p_2796, (js_len(p_2796) - (float)(1))); (void)o_2797;
V d_2798 = idx(p_2796, (js_len(p_2796) - (float)(2))); (void)d_2798;
(void)b243(p_2796, N((0.045f * num(S_1619))), DARK_1608, UNDEF);
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ idx(o_2797, 0), idx(o_2797, 1) }));
(void)js_mcall(g_1618, W[281], M_rotate, 1, Vs({ N(atan2f((num(idx(o_2797, 0)) - num(idx(d_2798, 0))), (num(idx(d_2798, 1)) - num(idx(o_2797, 1))))) }));
(void)b246(N((float)(0)), N(((-0.75f) * K_2789)), N((0.68f * K_2789)), N((0.82f * K_2789)), N((float)(0)), c_2779);
(void)js_mcall(g_1618, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_1618, W[206], M_moveTo, 2, Vs({ N((float)(0)), N(((-0.02f) * K_2789)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N(((-0.12f) * K_2789)), N((0.12f * K_2789)) }));
(void)js_mcall(g_1618, W[221], M_lineTo, 2, Vs({ N((0.12f * K_2789)), N((0.12f * K_2789)) }));
(void)js_mcall(g_1618, W[215], M_closePath, 0, nullptr);
set(g_1618, W[213], c_2779, &C[1746]);
(void)js_mcall(g_1618, W[165], M_fill, 0, nullptr);
(void)b246(N(((-0.26f) * K_2789)), N(((-1.02f) * K_2789)), N((0.11f * K_2789)), N((0.2f * K_2789)), N(0.5f), b236(c_2779, PALE_1610, N(0.6f)));
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF; }
if ((eq(kind_2778, S(W[614])))) { (void)b243(js_arr(Vs({ js_call(P1_2786, 1, Vs({ N((-0.15f)) })), js_call(P1_2786, 1, Vs({ N(0.6f) })) }), 2), N((0.17f * K_2789)), DARK_1608, UNDEF);
V o_2800 = js_call(P1_2786, 1, Vs({ N(0.8f) })); (void)o_2800;
(void)b245(idx(o_2800, 0), idx(o_2800, 1), N((0.23f * K_2789)), c_2779); }
if ((eq(kind_2778, S(W[617])))) { (void)b243(js_arr(Vs({ js_call(P1_2786, 1, Vs({ N((-0.2f)) })), js_call(P1_2786, 1, Vs({ N(0.95f) })) }), 2), N((0.1f * K_2789)), DARK_1608, UNDEF);
(void)js_call(turned_2790, 2, Vs({ N(1.15f), js_fn(w425, Vs({ c_2779 }), 1) })); }
if ((eq(kind_2778, S(W[616])))) { V o_2801 = js_call(P1_2786, 1, Vs({ N(0.5f) })); (void)o_2801;
(void)b245(idx(o_2801, 0), idx(o_2801, 1), N((0.38f * K_2789)), c_2779);
(void)b245(N((num(idx(o_2801, 0)) - (0.12f * K_2789))), N((num(idx(o_2801, 1)) - (0.13f * K_2789))), N((0.09f * K_2789)), b236(c_2779, PALE_1610, N(0.6f))); }
if ((eq(kind_2778, S(W[615])))) { (void)b243(js_arr(Vs({ js_call(P1_2786, 1, Vs({ N((-0.35f)) })), js_call(P1_2786, 1, Vs({ N(0.75f) })) }), 2), N((0.08f * K_2789)), S(W[440]), UNDEF);
(void)js_call(turned_2790, 2, Vs({ N(0.9f), js_fn(w426, Vs({ c_2779 }), 1) })); }
if ((eq(kind_2778, S(W[620])))) { (void)js_call(turned_2790, 2, Vs({ N(0.42f), js_fn(w427, Vs({ c_2779 }), 1) })); }
if ((eq(kind_2778, S(W[618])))) { (void)b243(js_arr(Vs({ js_call(P1_2786, 1, Vs({ N((-0.3f)) })), js_call(P1_2786, 1, Vs({ N(1.7f) })) }), 2), N((0.08f * K_2789)), DARK_1608, UNDEF);
(void)js_call(turned_2790, 2, Vs({ N(1.68f), js_fn(w428, Vs({ B_2777, c_2779 }), 2) })); }
if ((eq(kind_2778, S(W[619])))) { (void)b243(js_arr(Vs({ js_call(P1_2786, 1, Vs({ N((-0.25f)) })), js_call(P1_2786, 1, Vs({ N(1.75f) })) }), 2), N((0.08f * K_2789)), DARK_1608, UNDEF);
(void)js_call(turned_2790, 2, Vs({ N(1.75f), js_fn(w429, Vs({ c_2779 }), 1) })); }
return UNDEF;
}
static V w421(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b421((n > 0 ? A[0] : UNDEF))); }
/* L, avatar-draw.js:375 */
static V b431(V *E, V part_2829, V fn_2830) {
if ((tru(get(E[0], W[777], &C[1770])) && tru(idx(get(E[0], W[777], &C[1771]), part_2829)))) { return UNDEF; }
if ((!tru(E[1]) || (!eq(get(E[2], W[169], &C[1772]), part_2829)))) { return js_call(fn_2830, 1, Vs({ E[0] })); }
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ N((float)(0)), get(E[2], W[930], &C[1773]) }));
(void)js_call(fn_2830, 1, Vs({ E[0] }));
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
(void)js_mcall(g_1618, W[280], M_translate, 2, Vs({ N((float)(0)), N((num(get(E[2], W[930], &C[1774])) - (sgn(num(({ auto t_3278 = get(E[2], W[930], &C[1775]); tru(t_3278) ? t_3278 : N((float)(1)); }))) * num(get(E[2], W[234], &C[1776]))))) }));
(void)js_call(fn_2830, 1, Vs({ get(E[2], W[929], &C[1777]) }));
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w431(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b431(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* front, avatar-draw.js:376 */
static bool b432(V *E, V m_2831) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1596, W[809], &C[1784]), m_2831)), 2), idx(idx(E[0], js_add(get(I_1596, W[807], &C[1785]), m_2831)), 2))) / (float)(2)) > (num(js_call(mix_1603, 3, Vs({ E[1], E[2], N(0.4f) }))) - 0.12f)));
}
static V w432(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b432(E, (n > 0 ? A[0] : UNDEF))); }
/* high, avatar-draw.js:376 */
static bool b433(V *E, V m_2832) {
return ((num(idx(idx(E[0], js_add(get(I_1596, W[809], &C[1786]), m_2832)), 2)) > num(js_add(idx(idx(E[0], get(I_1596, W[804], &C[1787])), 2), (0.35f * num(get(get(E[1], W[768], &C[1788]), W[461], &C[1789])))))));
}
static V w433(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b433(E, (n > 0 ? A[0] : UNDEF))); }
/* fore, avatar-draw.js:376 */
static bool b434(V *E, V m_2833) {
return (((num(js_add(idx(idx(E[0], js_add(get(I_1596, W[813], &C[1790]), m_2833)), 2), idx(idx(E[0], js_add(get(I_1596, W[815], &C[1791]), m_2833)), 2))) / (float)(2)) > num(js_add(E[1], 0.75f))));
}
static V w434(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b434(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:117 */
static V b297(V *E, V s_2062, float i_2063) {
if (((eq(get(s_2062, W[169], &C[1803]), S(W[159]))) && (eq(B((!!tru(get(s_2062, W[681], &C[1804])))), E[0])))) { (void)b282(s_2062, (((eq(get(s_2062, W[103], &C[1805]), S(W[848]))) && tru(fmodf(i_2063, (float)(2)))) ? b239(E[1], N(0.1f)) : E[1])); }
return UNDEF;
}
static V w297(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b297(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* locks, avatar-draw.js:117 */
static V b296(V B_2059, V front_2060) {
V c_2061 = js_mcall(P_1594, W[30], M_none, 2, Vs({ get(B_2059, W[767], &C[1801]), S(W[159]) })); (void)c_2061;
(void)js_mcall(get(B_2059, W[771], &C[1802]), W[204], M_forEach, 1, Vs({ js_fn(w297, Vs({ front_2060, c_2061 }), 2) }));
return UNDEF;
}
static V w296(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b296((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b436(V b_2836) {
(void)b296(b_2836, B(false));
return UNDEF;
}
static V w436(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b436((n > 0 ? A[0] : UNDEF))); }
/* hangBack, avatar-draw.js:378 */
static V b435(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[159]), js_fn(w436, nullptr, 0) }));
return UNDEF;
}
static V w435(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b435(E)); }
/* a function, avatar-draw.js:378 */
static V b439(V *E, V s_2838) {
if ((eq(get(s_2838, W[169], &C[1807]), S(W[325])))) { (void)b282(s_2838, js_mcall(P_1594, W[30], M_none, 2, Vs({ get(E[0], W[767], &C[1808]), S(W[325]) }))); }
return UNDEF;
}
static V w439(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b439(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:378 */
static V b438(V b_2837) {
return js_mcall(get(b_2837, W[771], &C[1806]), W[204], M_forEach, 1, Vs({ js_fn(w439, Vs({ b_2837 }), 1) }));
}
static V w438(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b438((n > 0 ? A[0] : UNDEF))); }
/* wires, avatar-draw.js:378 */
static V b437(V *E) {
return js_call(E[0], 2, Vs({ S(W[325]), js_fn(w438, nullptr, 0) }));
}
static V w437(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b437(E)); }
/* a function, avatar-draw.js:380 */
static V b441(V *E, V b_2840) {
return b342(b_2840, E[0], B(true));
}
static V w441(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b441(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b442(V *E, V b_2841) {
return b287(b_2841, E[0], B(true));
}
static V w442(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b442(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b443(V *E, V b_2842) {
return b336(b_2842, E[0], B(true));
}
static V w443(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b443(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:380 */
static V b444(V *E, V b_2844) {
return b316(b_2844, E[0], num(E[1]), B(false));
}
static V w444(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b444(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b445(V *E, V b_2847) {
return b287(b_2847, E[0], B(false));
}
static V w445(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b445(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b446(V *E, V b_2849) {
return b316(b_2849, E[0], num(E[1]), B(true));
}
static V w446(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b446(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b447(V *E, V b_2850) {
return b317(b_2850, E[0]);
}
static V w447(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b447(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b448(V b_2851) {
return b296(b_2851, B(true));
}
static V w448(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b448((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b449(V b_2852) {

return UNDEF;
}
static V w449(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b449((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b450(V *E, V b_2853) {
return b336(b_2853, E[0], B(false));
}
static V w450(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b450(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:382 */
static V b451(V *E, V b_2854) {
return b342(b_2854, E[0], B(false));
}
static V w451(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b451(E, (n > 0 ? A[0] : UNDEF))); }
/* head, avatar-draw.js:379 */
static V b440(V *E) {
(void)js_call(E[0], 2, Vs({ S(W[158]), js_fn(w441, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[159]), js_fn(w442, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[325]), js_fn(w443, Vs({ E[1] }), 1) }));
{ V l_3279 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3279.t != T_OBJ || l_3279.o->kind != K_ARR) js_bad("for of"); else for (int i_3280 = 0; i_3280 < l_3279.o->n; i_3280++) { V m_2843 = l_3279.o->v[i_3280]; (void)m_2843; { (void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w444, Vs({ E[1], m_2843 }), 2) })); } } }
V o_2839 = js_arr(nullptr, 0); (void)o_2839;
{ int i_2845 = 0; (void)i_2845; for (; ((i_2845 < 40)); i_2845++) { float a_2846 = (((float)(i_2845) / (float)(40)) * TAU_1606); (void)a_2846;
(void)js_mcall(o_2839, W[219], M_push, 1, Vs({ js_mcall(E[1], W[835], M_none, 2, Vs({ N(cosf(a_2846)), N(sinf(a_2846)) })) })); } }
(void)b244(o_2839, idx(get(get(P_1594, W[626], &C[1809]), W[447], &C[1810]), get(get(get(E[2], W[767], &C[1811]), W[307], &C[1812]), W[306], &C[1813])), UNDEF);
if (((tru(E[3])) || ((num(idx(get(E[1], W[785], &C[1814]), 2)) > (-0.45f))))) { (void)b325(E[2], E[0]); }
(void)js_call(E[0], 2, Vs({ S(W[159]), js_fn(w445, Vs({ E[1] }), 1) }));
{ V l_3282 = js_arr(Vs({ N((float)((-1))), N((float)(1)) }), 2); if (l_3282.t != T_OBJ || l_3282.o->kind != K_ARR) js_bad("for of"); else for (int i_3283 = 0; i_3283 < l_3282.o->n; i_3283++) { V m_2848 = l_3282.o->v[i_3283]; (void)m_2848; { (void)js_call(E[0], 2, Vs({ S(W[160]), js_fn(w446, Vs({ E[1], m_2848 }), 2) })); } } }
(void)js_call(E[0], 2, Vs({ S(W[324]), js_fn(w447, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[159]), js_fn(w448, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[158]), js_fn(w449, nullptr, 0) }));
(void)js_call(E[0], 2, Vs({ S(W[325]), js_fn(w450, Vs({ E[1] }), 1) }));
(void)js_call(E[0], 2, Vs({ S(W[158]), js_fn(w451, Vs({ E[1] }), 1) }));
return UNDEF;
}
static V w440(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b440(E)); }
/* a function, avatar-draw.js:386 */
static V b452(V b_2857) {
if ((tru(get(b_2857, W[772], &C[1825])) && (eq(get(get(b_2857, W[772], &C[1826]), W[169], &C[1827]), S(W[329]))))) { (void)b405(b_2857); }
return UNDEF;
}
static V w452(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b452((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:386 */
static V b453(V b_2858) {
if ((tru(get(b_2858, W[772], &C[1828])) && (eq(get(get(b_2858, W[772], &C[1829]), W[169], &C[1830]), S(W[333]))))) { (void)b405(b_2858); }
return UNDEF;
}
static V w453(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b453((n > 0 ? A[0] : UNDEF))); }
/* draw, avatar-draw.js:373 */
static V b430(V ctx_2806, V B_2807, V cam_2808, V slide_2809) {
g_1618 = ctx_2806;
S_1619 = get(cam_2808, W[928], &C[1754]);
ox_1620 = get(cam_2808, W[275], &C[1755]);
oy_1621 = get(cam_2808, W[79], &C[1756]);
(void)js_mcall(g_1618, W[208], M_save, 0, nullptr);
set(g_1618, W[211], ({ auto t_3276 = S(W[209]); set(g_1618, W[210], t_3276, &C[1757]); t_3276; }), &C[1758]);
V q_2810 = get(B_2807, W[764], &C[1759]); (void)q_2810;
V two_2811 = ({ auto t_3277 = slide_2809; tru(t_3277) ? get(slide_2809, W[929], &C[1760]) : t_3277; }); (void)two_2811;
set(B_2807, W[461], b253(B_2807), &C[1761]);
if (tru(two_2811)) { set(get(slide_2809, W[929], &C[1763]), W[764], get(B_2807, W[764], &C[1762]), &C[1764]);
set(get(slide_2809, W[929], &C[1766]), W[461], get(B_2807, W[461], &C[1765]), &C[1767]); }
set(B_2807, W[917], (tru(two_2811) ? get(slide_2809, W[169], &C[1768]) : NUL_()), &C[1769]);
V L_2812 = js_fn(w431, Vs({ B_2807, two_2811, slide_2809 }), 3); (void)L_2812;
V H_2813 = get(B_2807, W[461], &C[1778]); (void)H_2813;
V T_2814 = b367(B_2807); (void)T_2814;
V F_2815 = get(T_2814, W[886], &C[1779]); (void)F_2815;
bool facing_2816 = (num(idx(get(get(F_2815, W[461], &C[1780]), W[785], &C[1781]), 2)) >= (-0.08f)); (void)facing_2816;
V chestZ_2817 = idx(idx(q_2810, get(I_1596, W[803], &C[1782])), 2); (void)chestZ_2817;
V hipZ_2818 = idx(idx(q_2810, get(I_1596, W[802], &C[1783])), 2); (void)hipZ_2818;
V front_2819 = js_fn(w432, Vs({ q_2810, chestZ_2817, hipZ_2818 }), 3); (void)front_2819;
V high_2820 = js_fn(w433, Vs({ q_2810, B_2807 }), 2); (void)high_2820;
V fore_2821 = js_fn(w434, Vs({ q_2810, hipZ_2818 }), 2); (void)fore_2821;
if ((!eq(get(cam_2808, W[931], &C[1792]), N((float)(0))))) { V x_2834 = js_add(ox_1620, ((num(js_add(idx(idx(q_2810, get(I_1596, W[802], &C[1793])), 0), (num(js_add(idx(idx(q_2810, get(I_1596, W[815], &C[1794])), 0), idx(idx(q_2810, get(I_1596, W[816], &C[1795])), 0))) / (float)(2)))) / (float)(2)) * num(S_1619))); (void)x_2834;
V h_2835 = js_call(cl_1604, 3, Vs({ N(((float)(1) - (mn(mn(num(idx(idx(q_2810, get(I_1596, W[815], &C[1796])), 1)), num(idx(idx(q_2810, get(I_1596, W[816], &C[1797])), 1))), num(idx(idx(q_2810, get(I_1596, W[802], &C[1798])), 1))) / (float)(5)))), N(0.25f), N((float)(1)) })); (void)h_2835;
set(g_1618, W[225], val(0.16f), &C[1799]);
(void)b246(x_2834, js_add(oy_1621, (0.06f * num(S_1619))), N(((1.7f * num(h_2835)) * num(S_1619))), N(((0.34f * num(h_2835)) * num(S_1619))), N((float)(0)), DARK_1608);
set(g_1618, W[225], val(1), &C[1800]); }
V hangBack_2822 = js_fn(w435, Vs({ L_2812 }), 1); (void)hangBack_2822;
V wires_2823 = js_fn(w437, Vs({ L_2812 }), 1); (void)wires_2823;
V head_2824 = js_fn(w440, Vs({ L_2812, H_2813, B_2807, val(facing_2816) }), 4); (void)head_2824;
bool body0_2825 = (num(idx(get(get(F_2815, W[557], &C[1815]), W[785], &C[1816]), 2)) >= (float)(0)); (void)body0_2825;
if ((body0_2825)) { (void)js_call(L_2812, 2, Vs({ S(W[184]), cape_1684 })); }
if ((facing_2816)) { (void)js_call(hangBack_2822, 0, nullptr); }
bool low_2826 = (num(idx(idx(q_2810, get(I_1596, W[804], &C[1817])), 2)) < (num(chestZ_2817) - 0.5f)); (void)low_2826;
V order_2827 = (((num(js_add(idx(idx(q_2810, get(I_1596, W[813], &C[1818])), 2), idx(idx(q_2810, get(I_1596, W[815], &C[1819])), 2))) < num(js_add(idx(idx(q_2810, get(I_1596, W[814], &C[1820])), 2), idx(idx(q_2810, get(I_1596, W[816], &C[1821])), 2))))) ? js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2) : js_arr(Vs({ N((float)(1)), N((float)(0)) }), 2)); (void)order_2827;
if ((low_2826)) { (void)js_call(head_2824, 0, nullptr); }
{ V l_3285 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3285.t != T_OBJ || l_3285.o->kind != K_ARR) js_bad("for of"); else for (int i_3286 = 0; i_3286 < l_3285.o->n; i_3286++) { V m_2855 = l_3285.o->v[i_3286]; (void)m_2855; { if (!tru(js_call(front_2819, 1, Vs({ m_2855 })))) { if (tru(m_2855)) { (void)js_call(L_2812, 2, Vs({ S(W[340]), hold_1686 })); }
(void)b391(B_2807, m_2855, L_2812, B(true)); } } } }
V farLeg_2828 = (((fabsf(num(idx(get(get(F_2815, W[760], &C[1822]), W[92], &C[1823]), 0))) < 0.8f)) ? idx(order_2827, 0) : N((float)((-1)))); (void)farLeg_2828;
{ V l_3288 = order_2827; if (l_3288.t != T_OBJ || l_3288.o->kind != K_ARR) js_bad("for of"); else for (int i_3289 = 0; i_3289 < l_3288.o->n; i_3289++) { V m_2856 = l_3288.o->v[i_3289]; (void)m_2856; { if (!tru(js_call(fore_2821, 1, Vs({ m_2856 })))) { (void)b380(B_2807, m_2856, L_2812, B(eq(m_2856, farLeg_2828))); } } } }
if ((!eq(idx(idx(q_2810, get(I_1596, W[802], &C[1824])), 1), UNDEF))) { (void)js_call(L_2812, 2, Vs({ S(W[329]), js_fn(w452, nullptr, 0) })); }
(void)js_call(L_2812, 2, Vs({ S(W[333]), js_fn(w453, nullptr, 0) }));
(void)b397(B_2807, L_2812, T_2814);
{ V l_3291 = order_2827; if (l_3291.t != T_OBJ || l_3291.o->kind != K_ARR) js_bad("for of"); else for (int i_3292 = 0; i_3292 < l_3291.o->n; i_3292++) { V m_2859 = l_3291.o->v[i_3292]; (void)m_2859; { if (tru(js_call(fore_2821, 1, Vs({ m_2859 })))) { (void)b380(B_2807, m_2859, L_2812, B(eq(m_2859, farLeg_2828))); } } } }
(void)b411(B_2807, L_2812, T_2814);
(void)js_call(wires_2823, 0, nullptr);
if (!(body0_2825)) { (void)js_call(L_2812, 2, Vs({ S(W[184]), cape_1684 })); }
{ V l_3294 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3294.t != T_OBJ || l_3294.o->kind != K_ARR) js_bad("for of"); else for (int i_3295 = 0; i_3295 < l_3294.o->n; i_3295++) { V m_2860 = l_3294.o->v[i_3295]; (void)m_2860; { if ((tru(js_call(front_2819, 1, Vs({ m_2860 }))) && !tru(js_call(high_2820, 1, Vs({ m_2860 }))))) { if (tru(m_2860)) { (void)js_call(L_2812, 2, Vs({ S(W[340]), hold_1686 })); }
(void)b391(B_2807, m_2860, L_2812, B(false)); } } } }
if (!(low_2826)) { (void)js_call(head_2824, 0, nullptr); }
if (!(facing_2816)) { (void)js_call(hangBack_2822, 0, nullptr); }
{ V l_3297 = js_arr(Vs({ N((float)(0)), N((float)(1)) }), 2); if (l_3297.t != T_OBJ || l_3297.o->kind != K_ARR) js_bad("for of"); else for (int i_3298 = 0; i_3298 < l_3297.o->n; i_3298++) { V m_2861 = l_3297.o->v[i_3298]; (void)m_2861; { if ((tru(js_call(front_2819, 1, Vs({ m_2861 }))) && tru(js_call(high_2820, 1, Vs({ m_2861 }))))) { if (tru(m_2861)) { (void)js_call(L_2812, 2, Vs({ S(W[340]), hold_1686 })); }
(void)b391(B_2807, m_2861, L_2812, B(false)); } } } }
(void)js_mcall(g_1618, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w430(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b430((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* camera, avatar-draw.js:390 */
static V b454(V B_2862, V view_2863, float R_2864, float cx_2865, V cy_2866, float follow_2867) {
V D_2868 = get(B_2862, W[768], &C[1831]); (void)D_2868;
V q_2869 = get(B_2862, W[764], &C[1832]); (void)q_2869;
V all_2870 = js_mcall(Y_1595, W[822], M_none, 1, Vs({ D_2868 })); (void)all_2870;
V t_3300 = view_2863; V what_2871 = idx(t_3300, 0); (void)what_2871; V r_2872 = idx(t_3300, 1); (void)r_2872;
V k_2873 = get(D_2868, W[461], &C[1833]); (void)k_2873;
V y_2874 = UNDEF; (void)y_2874;
V x_2875 = val(0); (void)x_2875;
V S0_2876 = UNDEF; (void)S0_2876;
V hd_2877 = (tru(q_2869) ? idx(q_2869, get(I_1596, W[804], &C[1834])) : js_arr(Vs({ N((float)(0)), N((num(all_2870) - num(k_2873))), N((float)(0)) }), 3)); (void)hd_2877;
if ((eq(what_2871, S(W[455])))) { float h_2878 = (mx(6.4f, num(js_call(mix_1603, 3, Vs({ N(7.4f), all_2870, N(0.62f) })))) + 0.5f); (void)h_2878;
S0_2876 = val(((((float)(2) * R_2864) * 0.8f) / h_2878));
return js_objlit(KT[274], Vs({ S0_2876, N((cx_2865 - (((num(idx(idx(q_2869, get(I_1596, W[802], &C[1835])), 0)) * 0.35f) * follow_2867) * num(S0_2876)))), js_add(cy_2866, (R_2864 * 0.8f)) }), 3); }
if ((((eq(what_2871, S(W[461]))) || (eq(what_2871, S(W[159])))) || (eq(what_2871, S(W[158]))))) { S0_2876 = val(((R_2864 * 0.72f) / (num(r_2872) * num(k_2873))));
y_2874 = js_add(idx(hd_2877, 1), (((eq(what_2871, S(W[158]))) ? 0.55f : ((eq(what_2871, S(W[159]))) ? 0.18f : (float)(0))) * num(k_2873)));
x_2875 = idx(hd_2877, 0);
V z_2879 = idx(hd_2877, 2); (void)z_2879;
return js_objlit(KT[274], Vs({ S0_2876, N((cx_2865 - (num(x_2875) * num(S0_2876)))), js_add(cy_2866, ((num(y_2874) - (num(z_2879) * 0.16f)) * num(S0_2876))) }), 3); }
if ((eq(what_2871, S(W[341])))) { S0_2876 = val(((R_2864 * 0.7f) / num(r_2872)));
y_2874 = val((num(js_add(idx(idx(q_2869, get(I_1596, W[809], &C[1836])), 1), idx(idx(q_2869, get(I_1596, W[810], &C[1837])), 1))) / (float)(2)));
x_2875 = val((num(js_add(idx(idx(q_2869, get(I_1596, W[809], &C[1838])), 0), idx(idx(q_2869, get(I_1596, W[810], &C[1839])), 0))) / (float)(2)));
return js_objlit(KT[274], Vs({ S0_2876, N((cx_2865 - (num(x_2875) * num(S0_2876)))), js_add(cy_2866, ((num(y_2874) - (num(js_add(idx(idx(q_2869, get(I_1596, W[809], &C[1840])), 2), idx(idx(q_2869, get(I_1596, W[810], &C[1841])), 2))) * 0.08f)) * num(S0_2876))) }), 3); }
if ((eq(what_2871, S(W[557])))) { S0_2876 = val(((R_2864 * 0.64f) / num(r_2872)));
y_2874 = val((num(idx(idx(q_2869, get(I_1596, W[803], &C[1842])), 1)) - 0.55f));
x_2875 = idx(idx(q_2869, get(I_1596, W[803], &C[1843])), 0); }
if ((eq(what_2871, S(W[588])))) { S0_2876 = val(((R_2864 * 0.6f) / ((num(get(D_2868, W[756], &C[1844])) * 0.5f) + 0.55f)));
y_2874 = val(((num(idx(idx(q_2869, get(I_1596, W[802], &C[1845])), 1)) * 0.5f) + 0.2f));
x_2875 = idx(idx(q_2869, get(I_1596, W[802], &C[1846])), 0); }
if ((eq(what_2871, S(W[600])))) { S0_2876 = val(((R_2864 * 0.6f) / num(r_2872)));
y_2874 = val((mn(num(idx(idx(q_2869, get(I_1596, W[815], &C[1847])), 1)), num(idx(idx(q_2869, get(I_1596, W[816], &C[1848])), 1))) + 0.4f));
x_2875 = val((num(js_add(idx(idx(q_2869, get(I_1596, W[815], &C[1849])), 0), idx(idx(q_2869, get(I_1596, W[816], &C[1850])), 0))) / (float)(2))); }
return js_objlit(KT[274], Vs({ S0_2876, N((cx_2865 - (num(x_2875) * num(S0_2876)))), js_add(cy_2866, (num(y_2874) * num(S0_2876))) }), 3);
return UNDEF;
}
static V w454(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b454((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF), (n > 5 && A[5].t != T_UNDEF ? num(A[5]) : (float)(0)))); }
/* bez, avatar-draw.js:16 */
static V b247(V a_1728, V b_1729, V c_1730, V d_1731, float n_1732) {
V o_1733 = js_arr(nullptr, 0); (void)o_1733;
{ int i_1734 = 0; (void)i_1734; for (; (((float)(i_1734) <= n_1732)); i_1734++) { float t_1735 = ((float)(i_1734) / n_1732); (void)t_1735;
float u_1736 = ((float)(1) - t_1735); (void)u_1736;
float k0_1737 = ((u_1736 * u_1736) * u_1736); (void)k0_1737;
float k1_1738 = ((((float)(3) * u_1736) * u_1736) * t_1735); (void)k1_1738;
float k2_1739 = ((((float)(3) * u_1736) * t_1735) * t_1735); (void)k2_1739;
float k3_1740 = ((t_1735 * t_1735) * t_1735); (void)k3_1740;
(void)js_mcall(o_1733, W[219], M_push, 1, Vs({ js_arr(Vs({ N(((((k0_1737 * num(idx(a_1728, 0))) + (k1_1738 * num(idx(b_1729, 0)))) + (k2_1739 * num(idx(c_1730, 0)))) + (k3_1740 * num(idx(d_1731, 0))))), N(((((k0_1737 * num(idx(a_1728, 1))) + (k1_1738 * num(idx(b_1729, 1)))) + (k2_1739 * num(idx(c_1730, 1)))) + (k3_1740 * num(idx(d_1731, 1))))) }), 2) })); } }
return o_1733;
return UNDEF;
}
static V w247(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b247((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 && A[4].t != T_UNDEF ? num(A[4]) : (float)(10)))); }
/* a function, avatar-draw.js:52 */
static V b272(V *E, V a_1885) {
return b270(num(a_1885), ({ V t_3315 = js_arr(nullptr, 0); js_push_all(t_3315, E[0]); js_push_all(t_3315, SIDE_1637); t_3315; }));
}
static V w272(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b272(E, (n > 0 ? A[0] : UNDEF))); }
/* edge, avatar-draw.js:52 */
static V b271(V p_3314) {
V front_1884 = p_3314; (void)front_1884; return js_fn(w272, Vs({ front_1884 }), 1);
}
static V w271(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b271(js_arr(n > 0 ? A + 0 : nullptr, n > 0 ? n - 0 : 0))); }
/* a function, avatar-draw.js:55 */
static V b273(V a_1886) {
return ((((num(a_1886) > (-0.45f))) && ((num(a_1886) < 1.1f))) ? b270((1.1f - num(a_1886)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.1f) }), 2), js_arr(Vs({ N(0.55f), N(0.34f) }), 2), js_arr(Vs({ N(1.2f), N(0.5f) }), 2), js_arr(Vs({ N(1.55f), N(0.74f) }), 2) }), 4)) : js_call(b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.74f) }), 2), js_arr(Vs({ N(0.45f), N(0.74f) }), 2), js_arr(Vs({ N(0.8f), N(0.4f) }), 2) }), 3)), 1, Vs({ a_1886 })));
}
static V w273(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b273((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b274(V a_1887) {
return b270(num(a_1887), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.36f) }), 2), js_arr(Vs({ N(0.9f), N(0.34f) }), 2), js_arr(Vs({ N(1.3f), N(0.16f) }), 2), js_arr(Vs({ N(3.2f), N(0.02f) }), 2) }), 4));
}
static V w274(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b274((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b275(V a_1888) {
return b270(num(a_1888), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.58f) }), 2), js_arr(Vs({ N(0.45f), N(0.6f) }), 2), js_arr(Vs({ N(0.95f), N(0.8f) }), 2), js_arr(Vs({ N(3.2f), N(0.74f) }), 2) }), 4));
}
static V w275(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b275((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-draw.js:55 */
static V b276(V a_1889) {
return b270(num(a_1889), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2), js_arr(Vs({ N(1.2f), N((-0.1f)) }), 2), js_arr(Vs({ N(1.6f), N((-0.5f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.7f)) }), 2) }), 5));
}
static V w276(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b276((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-draw.js */
static void s455(void) {
line_1623 = js_fn(w243, nullptr, 0); area_1624 = js_fn(w244, nullptr, 0); ball_1625 = js_fn(w245, nullptr, 0); oval_1626 = js_fn(w246, nullptr, 0); headOf_1630 = js_fn(w253, nullptr, 0); on_1631 = js_fn(w258, nullptr, 0); cap_1632 = js_fn(w259, nullptr, 0); rings_1633 = js_fn(w264, nullptr, 0); hangs_1644 = js_fn(w279, nullptr, 0); strand_1645 = js_fn(w282, nullptr, 0); tufts_1646 = js_fn(w284, nullptr, 0); hairTop_1651 = js_fn(w287, nullptr, 0); eye_1656 = js_fn(w301, nullptr, 0); brow_1657 = js_fn(w302, nullptr, 0); nose_1658 = js_fn(w303, nullptr, 0); mouth_1659 = js_fn(w304, nullptr, 0); beard_1660 = js_fn(w306, nullptr, 0); ear_1661 = js_fn(w316, nullptr, 0); glasses_1662 = js_fn(w317, nullptr, 0); marks_1663 = js_fn(w323, nullptr, 0); face_1664 = js_fn(w325, nullptr, 0); phones_1665 = js_fn(w336, nullptr, 0); hat_1667 = js_fn(w342, nullptr, 0); torsoOf_1668 = js_fn(w367, nullptr, 0); hull_1670 = js_fn(w375, nullptr, 0); trunk_1671 = js_fn(w378, nullptr, 0); leg_1676 = js_fn(w380, nullptr, 0); shoe_1677 = js_fn(w384, nullptr, 0); hands_1679 = js_fn(w388, nullptr, 0); arm_1680 = js_fn(w391, nullptr, 0); body_1681 = js_fn(w397, nullptr, 0); hem_1682 = js_fn(w405, nullptr, 0); cape_1684 = js_fn(w409, nullptr, 0); tie_1685 = js_fn(w411, nullptr, 0); hold_1686 = js_fn(w421, nullptr, 0); draw_1687 = js_fn(w430, nullptr, 0); camera_1688 = js_fn(w454, nullptr, 0); 
P_1594 = get(js_global("window"), W[639], &C[1851]);
Y_1595 = get(js_global("window"), W[831], &C[1852]);
V t_3301 = Y_1595; I_1596 = get(t_3301, W[830], &C[1853]); add_1597 = get(t_3301, W[823], &C[1854]); sub_1598 = get(t_3301, W[824], &C[1855]); dot_1599 = get(t_3301, W[67], &C[1856]); unit_1600 = get(t_3301, W[825], &C[1857]); len_1601 = get(t_3301, W[27], &C[1858]); mid_1602 = get(t_3301, W[826], &C[1859]); mix_1603 = get(t_3301, W[827], &C[1860]); cl_1604 = get(t_3301, W[828], &C[1861]);
PI_1605 = 3.14159265f;
TAU_1606 = ((float)(2) * PI_1605);
HOUSE_1607 = ({ auto t_3311 = get(js_global("window"), W[6], &C[1862]); tru(t_3311) ? t_3311 : js_objlit(nullptr, nullptr, 0); });
DARK_1608 = ({ auto t_3312 = get(HOUSE_1607, W[3], &C[1863]); tru(t_3312) ? t_3312 : S(W[0]); });
LIGHT_1609 = ({ auto t_3313 = get(HOUSE_1607, W[4], &C[1864]); tru(t_3313) ? t_3313 : S(W[1]); });
PALE_1610 = S(W[331]);
rgb_1611 = js_fn(w234, nullptr, 0);
tint_1612 = js_fn(w236, nullptr, 0);
lum_1613 = js_fn(w238, nullptr, 0);
down_1614 = js_fn(w239, nullptr, 0);
other_1615 = js_fn(w240, nullptr, 0);
trim_1616 = js_fn(w241, nullptr, 0);
TALL_1617 = js_objlit(KT[275], Vs({ js_arr(Vs({ N((float)(1)), N((float)(1)), N((float)(0)) }), 3), js_arr(Vs({ N(0.93f), N(1.1f), N(0.1f) }), 3), js_arr(Vs({ N(0.86f), N(1.2f), N(0.06f) }), 3), js_arr(Vs({ N(0.95f), N(1.05f), N((-0.55f)) }), 3), js_arr(Vs({ N(1.12f), N(0.96f), N((-0.1f)) }), 3), js_arr(Vs({ N(0.98f), N(1.1f), N(0.42f) }), 3), js_arr(Vs({ N(1.06f), N(1.04f), N((-0.34f)) }), 3) }), 7);

S_1619 = val(40);
ox_1620 = val(0);
oy_1621 = val(0);
at_1622 = js_fn(w242, nullptr, 0);




bez_1627 = js_fn(w247, nullptr, 0);
curve_1628 = js_fn(w248, nullptr, 0);
some_1629 = js_fn(w250, nullptr, 0);




smooth_1634 = js_fn(w268, nullptr, 0);
mid2_1635 = js_fn(w269, nullptr, 0);
step_1636 = js_fn(w270, nullptr, 0);
SIDE_1637 = js_arr(Vs({ js_arr(Vs({ N(1.12f), N(0.05f) }), 2), js_arr(Vs({ N(1.35f), N((-0.12f)) }), 2), js_arr(Vs({ N(1.55f), N(0.1f) }), 2), js_arr(Vs({ N(1.95f), N(0.1f) }), 2), js_arr(Vs({ N(2.2f), N((-0.45f)) }), 2), js_arr(Vs({ N(3.2f), N((-0.55f)) }), 2) }), 6);
edge_1638 = js_fn(w271, nullptr, 0);
LINE_1639 = js_objlit(KT[276], Vs({ b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.56f) }), 2), js_arr(Vs({ N(0.7f), N(0.52f) }), 2) }), 2)), b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.4f) }), 2), js_arr(Vs({ N(0.85f), N(0.36f) }), 2) }), 2)), b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.68f) }), 2), js_arr(Vs({ N(0.7f), N(0.6f) }), 2) }), 2)), b271(js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(0.72f) }), 2), js_arr(Vs({ N(0.5f), N(0.46f) }), 2), js_arr(Vs({ N(0.9f), N(0.2f) }), 2) }), 3)), js_fn(w273, nullptr, 0), js_fn(w274, nullptr, 0), js_fn(w275, nullptr, 0), js_fn(w276, nullptr, 0) }), 8);
HAIR_1640 = js_objlit(KT[293], Vs({ js_objlit(KT[277], Vs({ S(W[867]), N(1.06f), N((float)(1)) }), 3), js_objlit(KT[278], Vs({ S(W[867]), N(1.1f), N((float)(1)) }), 3), js_objlit(KT[279], Vs({ S(W[867]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[280], Vs({ S(W[66]), N(1.16f) }), 2), js_objlit(KT[281], Vs({ S(W[162]), N(1.07f), N((float)(1)) }), 3), js_objlit(KT[282], Vs({ S(W[867]), N(1.05f), N((float)(1)) }), 3), js_objlit(KT[283], Vs({ S(W[867]), N(1.12f), N((float)(1)) }), 3), js_objlit(KT[284], Vs({ S(W[920]), N(1.2f), N((float)(1)) }), 3), js_objlit(KT[285], Vs({ S(W[864]), N((float)(1)) }), 2), js_objlit(KT[280], Vs({ S(W[933]), N(1.13f) }), 2), js_objlit(KT[286], Vs({ S(W[920]), N(1.12f), S(W[840]) }), 3), js_objlit(KT[286], Vs({ S(W[932]), N(1.08f), S(W[38]) }), 3), js_objlit(KT[286], Vs({ S(W[66]), N(1.13f), S(W[845]) }), 3), js_objlit(KT[286], Vs({ S(W[162]), N(1.05f), S(W[844]) }), 3), js_objlit(KT[287], Vs({ S(W[162]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.18f), N((-0.25f)), N(0.5f) }), 4) }), 1) }), 3), js_objlit(KT[286], Vs({ S(W[932]), N(1.05f), S(W[846]) }), 3), js_objlit(KT[286], Vs({ S(W[932]), N(1.05f), S(W[847]) }), 3), js_objlit(KT[286], Vs({ S(W[867]), N(1.12f), S(W[848]) }), 3), js_objlit(KT[287], Vs({ S(W[932]), N(1.05f), js_arr(Vs({ js_arr(Vs({ N((-0.72f)), N(0.92f), N((-0.1f)), N(0.42f) }), 4), js_arr(Vs({ N(0.72f), N(0.92f), N((-0.1f)), N(0.42f) }), 4) }), 2) }), 3), js_objlit(nullptr, nullptr, 0), js_objlit(KT[288], Vs({ S(W[162]), N(1.03f), N((float)(1)), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.12f), N((-0.05f)), N(0.36f) }), 4) }), 1) }), 4), js_objlit(KT[289], Vs({ S(W[867]), N(1.09f), N((float)(1)), S(W[843]) }), 4), js_objlit(KT[286], Vs({ S(W[66]), N(1.07f), S(W[66]) }), 3), js_objlit(KT[290], Vs({ S(W[162]), N(1.06f), js_arr(Vs({ js_arr(Vs({ N((float)(0)), N(1.14f), N((-0.2f)), N(0.34f) }), 4) }), 1), S(W[38]) }), 4), js_objlit(KT[291], Vs({ S(W[266]), N(1.1f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[292], Vs({ S(W[867]), N(1.02f), N((float)(1)) }), 3), js_objlit(KT[286], Vs({ S(W[920]), N(1.1f), S(W[38]) }), 3), js_objlit(KT[286], Vs({ S(W[66]), N(1.12f), S(W[842]) }), 3) }), 28);
HATS_1641 = js_objlit(KT[294], Vs({ N((float)(0)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(2)), N((float)(2)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(3)), N((float)(3)), N((float)(1)), N((float)(3)), N((float)(1)), N((float)(1)), N((float)(1)) }), 24);
long_1642 = js_fn(w277, nullptr, 0);
big_1643 = js_fn(w278, nullptr, 0);



BASE_1647 = js_arr(Vs({ js_arr(Vs({ N((-0.99f)), N(0.1f) }), 2), js_arr(Vs({ N((-0.98f)), N(0.4f) }), 2), js_arr(Vs({ N((-0.88f)), N(0.65f) }), 2), js_arr(Vs({ N((-0.68f)), N(0.84f) }), 2), js_arr(Vs({ N((-0.42f)), N(0.97f) }), 2), js_arr(Vs({ N((-0.12f)), N(1.04f) }), 2), js_arr(Vs({ N(0.18f), N(1.03f) }), 2), js_arr(Vs({ N(0.47f), N(0.94f) }), 2), js_arr(Vs({ N(0.72f), N(0.76f) }), 2), js_arr(Vs({ N(0.9f), N(0.5f) }), 2), js_arr(Vs({ N(0.98f), N(0.16f) }), 2) }), 11);
TIPS_1648 = js_arr(Vs({ js_arr(Vs({ N((-1.2f)), N(0.33f) }), 2), js_arr(Vs({ N((-1.22f)), N(0.72f) }), 2), js_arr(Vs({ N((-1.05f)), N(1.08f) }), 2), js_arr(Vs({ N((-0.72f)), N(1.36f) }), 2), js_arr(Vs({ N((-0.28f)), N(1.54f) }), 2), js_arr(Vs({ N(0.24f), N(1.58f) }), 2), js_arr(Vs({ N(0.7f), N(1.45f) }), 2), js_arr(Vs({ N(1.02f), N(1.12f) }), 2), js_arr(Vs({ N(1.18f), N(0.74f) }), 2), js_arr(Vs({ N(1.16f), N(0.34f) }), 2) }), 10);
FRONT_1649 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.3f) }), 2), js_arr(Vs({ N(0.8f), N(0.52f) }), 2), js_arr(Vs({ N(0.6f), N(0.62f) }), 2), js_arr(Vs({ N(0.38f), N(0.66f) }), 2), js_arr(Vs({ N(0.14f), N(0.63f) }), 2), js_arr(Vs({ N((-0.08f)), N(0.68f) }), 2), js_arr(Vs({ N((-0.3f)), N(0.66f) }), 2), js_arr(Vs({ N((-0.52f)), N(0.63f) }), 2), js_arr(Vs({ N((-0.74f)), N(0.52f) }), 2), js_arr(Vs({ N((-0.93f)), N(0.28f) }), 2) }), 10);
DROP_1650 = js_arr(Vs({ js_arr(Vs({ N(0.93f), N(0.1f) }), 2), js_arr(Vs({ N(0.76f), N(0.37f) }), 2), js_arr(Vs({ N(0.56f), N(0.45f) }), 2), js_arr(Vs({ N(0.28f), N(0.42f) }), 2), js_arr(Vs({ N(0.06f), N(0.47f) }), 2), js_arr(Vs({ N((-0.18f)), N(0.43f) }), 2), js_arr(Vs({ N((-0.4f)), N(0.47f) }), 2), js_arr(Vs({ N((-0.6f)), N(0.41f) }), 2), js_arr(Vs({ N((-0.86f)), N(0.06f) }), 2) }), 9);

locks_1652 = js_fn(w296, nullptr, 0);
seg_1653 = js_fn(w298, nullptr, 0);
star_1654 = js_fn(w299, nullptr, 0);
heart_1655 = js_fn(w300, nullptr, 0);










HOME_1666 = js_arr(Vs({ js_arr(Vs({ N((-0.561f)), N(0.55f) }), 2), js_arr(Vs({ N((-0.465f)), N(0.473f) }), 2), js_arr(Vs({ N((-0.358f)), N(0.412f) }), 2), js_arr(Vs({ N((-0.243f)), N(0.367f) }), 2), js_arr(Vs({ N((-0.123f)), N(0.339f) }), 2), js_arr(Vs({ N(0.f), N(0.33f) }), 2), js_arr(Vs({ N(0.123f), N(0.339f) }), 2), js_arr(Vs({ N(0.243f), N(0.367f) }), 2), js_arr(Vs({ N(0.358f), N(0.412f) }), 2), js_arr(Vs({ N(0.465f), N(0.473f) }), 2), js_arr(Vs({ N(0.561f), N(0.55f) }), 2), js_arr(Vs({ N(0.495f), N(0.61f) }), 2), js_arr(Vs({ N(0.423f), N(0.663f) }), 2), js_arr(Vs({ N(0.345f), N(0.706f) }), 2), js_arr(Vs({ N(0.263f), N(0.741f) }), 2), js_arr(Vs({ N(0.177f), N(0.766f) }), 2), js_arr(Vs({ N(0.089f), N(0.781f) }), 2), js_arr(Vs({ N((-0.f)), N(0.786f) }), 2), js_arr(Vs({ N((-0.089f)), N(0.781f) }), 2), js_arr(Vs({ N((-0.177f)), N(0.766f) }), 2), js_arr(Vs({ N((-0.263f)), N(0.741f) }), 2), js_arr(Vs({ N((-0.345f)), N(0.706f) }), 2), js_arr(Vs({ N((-0.423f)), N(0.663f) }), 2), js_arr(Vs({ N((-0.495f)), N(0.61f) }), 2) }), 24);


under_1669 = js_fn(w374, nullptr, 0);


RAINBOW_1672 = js_arr(Vs({ S(W[328]), S(W[443]), S(W[442]), S(W[440]), S(W[335]) }), 5);
SHIRT_1673 = js_objlit(KT[311], Vs({ js_objlit(KT[295], Vs({ N(0.38f), N((-0.1f)) }), 2), js_objlit(KT[295], Vs({ N(0.93f), N((-0.1f)) }), 2), js_objlit(KT[296], Vs({ N(0.93f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[297], Vs({ N(0.93f), N((-0.2f)), N((float)(1)), N(0.06f) }), 4), js_objlit(KT[298], Vs({ N(0.93f), N((-0.1f)), N((float)(1)), N(0.1f) }), 4), js_objlit(KT[299], Vs({ N((float)(0)), N((-0.08f)), N((float)(1)) }), 3), js_objlit(KT[300], Vs({ N(0.5f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[301], Vs({ N(0.24f), N((-0.16f)), N((float)(1)) }), 3), js_objlit(KT[302], Vs({ N(0.8f), N((-0.24f)), N((float)(1)), N(0.1f), N((float)(1)) }), 5), js_objlit(KT[303], Vs({ N(0.95f), N((-0.1f)), N((float)(1)), N(0.09f) }), 4), js_objlit(KT[304], Vs({ N(0.42f), N((-0.12f)), N((float)(1)), N(0.04f) }), 4), js_objlit(KT[305], Vs({ N(0.38f), N((float)(0)), N((float)(1)) }), 3), js_objlit(KT[306], Vs({ N(0.4f), N((-0.1f)), N((float)(1)) }), 3), js_objlit(KT[307], Vs({ N(0.4f), N((-0.1f)), S(W[925]) }), 3), js_objlit(KT[307], Vs({ N(0.93f), N((-0.1f)), S(W[677]) }), 3), js_objlit(KT[308], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[309], Vs({ N(0.9f), N((-0.12f)), N((float)(1)), N((float)(1)), N((float)(1)) }), 5), js_objlit(KT[310], Vs({ N(0.9f), N((-0.1f)), N((float)(1)) }), 3) }), 18);
SHOE_1674 = js_objlit(KT[325], Vs({ js_objlit(KT[312], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[313], Vs({ N((float)(1)), N((float)(1)), N(0.2f) }), 3), js_objlit(KT[314], Vs({ N((float)(1)), N((float)(1)), N(0.32f) }), 3), js_objlit(KT[314], Vs({ N((float)(1)), N((float)(1)), N(0.85f) }), 3), js_objlit(KT[315], Vs({ N((float)(1)), N((float)(1)), N((float)(1)) }), 3), js_objlit(KT[316], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[317], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[318], Vs({ N(0.28f), N((float)(1)), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[319], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[320], Vs({ N((float)(1)) }), 1), js_objlit(KT[321], Vs({ N((float)(1)), N(0.55f), N((float)(1)), N((float)(1)) }), 4), js_objlit(KT[322], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[323], Vs({ N((float)(1)), N((float)(1)) }), 2), js_objlit(KT[324], Vs({ N((float)(1)), N((float)(1)) }), 2) }), 14);
PANTS_1675 = js_objlit(KT[326], Vs({ js_arr(Vs({ N(0.97f), N(0.1f) }), 2), js_arr(Vs({ N(0.9f), N(0.16f), S(W[900]) }), 3), js_arr(Vs({ N(0.98f), N(0.26f) }), 2), js_arr(Vs({ N(0.98f), N(0.06f), S(W[899]) }), 3), js_arr(Vs({ N(0.46f), N(0.18f) }), 2), js_arr(Vs({ N((float)(1)), N(0.01f) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.96f), N(0.12f), S(W[901]) }), 3), js_arr(Vs({ N(0.97f), N(0.2f), S(W[902]) }), 3), js_arr(Vs({ N(0.97f), N(0.1f), S(W[903]) }), 3), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), js_arr(Vs({ N(0.97f), N(0.12f), S(W[904]) }), 3) }), 14);


GRIP_1678 = js_objlit(KT[327], Vs({ N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)), N((float)(1)) }), 6);




q0_1683 = js_fn(w408, nullptr, 0);





set(js_global("window"), W[623], js_objlit(KT[328], Vs({ draw_1687, hangs_1644, camera_1688, tint_1612, lum_1613, down_1614, other_1615, DARK_1608, LIGHT_1609, PALE_1610 }), 10), &C[1865]);

}
/* a function, avatar-stage.js:11 */
static V b464(V *E, V B_3347, V dt_3348, V at_3349) {
bset(E[0].o, js_add(E[0].o->v[0], dt_3348));
bset(E[1].o, val((num(E[1].o->v[0]) - num(dt_3348))));
if (((num(E[1].o->v[0]) < (-0.13f)))) { bset(E[1].o, val((1.6f + (js_random() * (float)(3))))); }
set(B_3347, W[882], val((((num(E[1].o->v[0]) < (float)(0))) ? 1 : 0)), &C[1866]);
V to_3350 = ({ auto t_3450 = at_3349; tru(t_3450) ? t_3450 : js_arr(Vs({ N((sinf((num(E[0].o->v[0]) / 1.9f)) * 0.7f)), N((sinf((num(E[0].o->v[0]) / 2.7f)) * 0.3f)) }), 2); }); (void)to_3350;
V was_3351 = ({ auto t_3451 = get(B_3347, W[103], &C[1867]); tru(t_3451) ? t_3451 : js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2); }); (void)was_3351;
set(B_3347, W[103], js_arr(Vs({ js_call(mix_3321, 3, Vs({ idx(was_3351, 0), idx(to_3350, 0), N(0.12f) })), js_call(mix_3321, 3, Vs({ idx(was_3351, 1), idx(to_3350, 1), N(0.12f) })) }), 2), &C[1868]);
return UNDEF;
}
static V w464(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b464(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* alive, avatar-stage.js:10 */
static V b463() {
Obj *blink_3345 = box(val(2));
Obj *clock_3346 = box(val(0));
return js_objlit(KT[329], Vs({ js_fn(w464, Vs({ O(clock_3346), O(blink_3345) }), 2) }), 1);
return UNDEF;
}
static V w463(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b463()); }
/* less, avatar-stage.js:17 */
static V b465(V av_3352, V on_3353) {
V a_3354 = js_mcall(P_3316, W[634], M_none, 1, Vs({ av_3352 })); (void)a_3354;
V hide_3355 = js_objlit(nullptr, nullptr, 0); (void)hide_3355;
V left_3356 = on_3353; (void)left_3356;
{ V l_3452 = BOXES_3328; if (l_3452.t != T_OBJ || l_3452.o->kind != K_ARR) js_bad("for of"); else for (int i_3453 = 0; i_3453 < l_3452.o->n; i_3453++) { V id_3357 = l_3452.o->v[i_3453]; (void)id_3357; { float yes_3358 = fmodf(num(left_3356), (float)(2)); (void)yes_3358;
left_3356 = val(floorf((num(left_3356) / (float)(2))));
if (tru(yes_3358)) { continue; }
V s_3359 = js_mcall(P_3316, W[13], M_none, 2, Vs({ id_3357, ({ auto t_3455 = idx(NOTHING_3329, id_3357); tru(t_3455) ? t_3455 : S(W[323]); }) })); (void)s_3359;
if (((num(s_3359) >= (float)(0)))) { set(idx(a_3354, id_3357), W[305], s_3359, &C[1869]); } else { setidx(hide_3355, id_3357, val(1)); } } } }
return js_objlit(KT[330], Vs({ a_3354, hide_3355 }), 2);
return UNDEF;
}
static V w465(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b465((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* eyes, avatar-stage.js:28 */
static V b468(V *E, V g_3368, V x_3369, V y_3370, V r_3371, V lx_3372, V ly_3373) {
return js_mcall(E[0], W[252], M_none, 9, Vs({ g_3368, x_3369, y_3370, r_3371, ({ V t_3456 = js_objlit(nullptr, nullptr, 0); js_assign(t_3456, get(E[0], W[272], &C[1870])); js_put(t_3456, W[107], lx_3372); js_put(t_3456, W[108], ly_3373); js_put(t_3456, W[222], get(E[1], W[882], &C[1871])); js_put(t_3456, W[223], get(E[1], W[882], &C[1872])); t_3456; }), js_objlit(nullptr, nullptr, 0), idx(LINES_3332, 0), idx(LINES_3332, 1), PAGE_3333 }));
}
static V w468(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b468(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF))); }
/* a function, avatar-stage.js:30 */
static V b469(V *E, V dt_3374) {
(void)js_mcall(E[0], W[161], M_none, 3, Vs({ E[1], dt_3374, NUL_() }));
return UNDEF;
}
static V w469(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b469(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:30 */
static V b470(V *E, V g_3375, V r_3376, V eye_3377, V lx_3378, V ly_3379) {
(void)js_call(E[0], 6, Vs({ g_3375, N((float)(0)), N((float)(0)), eye_3377, lx_3378, ly_3379 }));
return UNDEF;
}
static V w470(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b470(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:31 */
static V b471(V *E, V g_3380, V x_3381, V y_3382, float k_3383, V p_3384) {
float e_3385 = ((float)(E_3331) * k_3383); (void)e_3385;
V on_3386 = js_mcall(E[0], W[257], M_none, 0, nullptr); (void)on_3386;
V has_3387 = js_mcall(E[0], W[270], M_none, 0, nullptr); (void)has_3387;
V q_3388 = ({ V t_3457 = js_objlit(nullptr, nullptr, 0); js_assign(t_3457, get(E[0], W[272], &C[1873])); js_assign(t_3457, p_3384); js_put(t_3457, W[222], get(E[1], W[882], &C[1874])); js_put(t_3457, W[223], get(E[1], W[882], &C[1875])); t_3457; }); (void)q_3388;
(void)js_mcall(g_3380, W[208], M_save, 0, nullptr);
(void)js_mcall(g_3380, W[280], M_translate, 2, Vs({ x_3381, js_add(y_3382, ({ auto t_3458 = get(p_3384, W[299], &C[1876]); tru(t_3458) ? t_3458 : N((float)(0)); })) }));
if (tru(get(p_3384, W[298], &C[1877]))) { (void)js_mcall(g_3380, W[281], M_rotate, 1, Vs({ get(p_3384, W[298], &C[1878]) })); }
if (tru(js_len(on_3386))) { (void)js_mcall(E[0], W[259], M_none, 10, Vs({ g_3380, N((float)(0)), N((float)(0)), N(e_3385), on_3386, idx(LINES_3332, 0), idx(LINES_3332, 1), PAGE_3333, has_3387, q_3388 })); }
(void)js_mcall(E[0], W[252], M_none, 9, Vs({ g_3380, N((float)(0)), N((float)(0)), N(e_3385), q_3388, has_3387, idx(LINES_3332, 0), idx(LINES_3332, 1), PAGE_3333 }));
(void)js_mcall(g_3380, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w471(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b471(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* jonemo, avatar-stage.js:27 */
static V b467(V FACE_3364) {
V life_3365 = b463(); (void)life_3365;
V B_3366 = js_objlit(KT[331], Vs({ js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2), N((float)(0)) }), 2); (void)B_3366;
V eyes_3367 = js_fn(w468, Vs({ FACE_3364, B_3366 }), 2); (void)eyes_3367;
return js_objlit(KT[332], Vs({ js_fn(w469, Vs({ life_3365, B_3366 }), 2), js_fn(w470, Vs({ eyes_3367 }), 1), js_fn(w471, Vs({ FACE_3364, B_3366 }), 2) }), 3);
return UNDEF;
}
static V w467(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b467((n > 0 ? A[0] : UNDEF))); }
/* head, avatar-stage.js:38 */
static V b473(V *E, V g_3393, V x_3394, V y_3395, V r_3396) {
(void)js_mcall(g_3393, W[208], M_save, 0, nullptr);
(void)js_mcall(g_3393, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_3393, W[207], M_arc, 5, Vs({ x_3394, y_3395, r_3396, N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3393, W[224], M_clip, 0, nullptr);
(void)js_mcall(V_3318, W[252], M_none, 4, Vs({ g_3393, E[0], js_mcall(V_3318, W[935], M_none, 5, Vs({ E[0], js_arr(Vs({ S(W[461]), N(1.22f) }), 2), r_3396, x_3394, y_3395 })), NUL_() }));
(void)js_mcall(g_3393, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w473(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b473(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF))); }
/* a function, avatar-stage.js:39 */
static V b474(V *E, V dt_3397) {
(void)js_mcall(E[0], W[161], M_none, 1, Vs({ dt_3397 }));
(void)js_mcall(E[1], W[161], M_none, 3, Vs({ E[0], dt_3397, E[2].o->v[0] }));
return UNDEF;
}
static V w474(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b474(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:39 */
static V b475(V *E, V g_3398, V r_3399, V eye_3400, V lx_3401, V ly_3402) {
bset(E[0].o, js_arr(Vs({ lx_3401, ly_3402 }), 2));
(void)js_call(E[1], 4, Vs({ g_3398, N((float)(0)), N((float)(0)), r_3399 }));
return UNDEF;
}
static V w475(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b475(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF))); }
/* a function, avatar-stage.js:39 */
static V b476(V *E, V g_3403, V x_3404, V y_3405, float k_3406, V p_3407) {
bset(E[0].o, js_arr(Vs({ get(p_3407, W[107], &C[1879]), get(p_3407, W[108], &C[1880]) }), 2));
(void)js_call(E[1], 4, Vs({ g_3403, x_3404, js_add(y_3405, ({ auto t_3459 = get(p_3407, W[299], &C[1881]); tru(t_3459) ? t_3459 : N((float)(0)); })), N((k_3406 * (float)(150))) }));
return UNDEF;
}
static V w476(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b476(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? num(A[3]) : NAN), (n > 4 ? A[4] : UNDEF))); }
/* other, avatar-stage.js:37 */
static V b472(V B_3389) {
V life_3390 = b463(); (void)life_3390;
Obj *at_3391 = box(NUL_());
V head_3392 = js_fn(w473, Vs({ B_3389 }), 1); (void)head_3392;
return js_objlit(KT[332], Vs({ js_fn(w474, Vs({ B_3389, life_3390, O(at_3391) }), 3), js_fn(w475, Vs({ O(at_3391), head_3392 }), 2), js_fn(w476, Vs({ O(at_3391), head_3392 }), 2) }), 3);
return UNDEF;
}
static V w472(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b472((n > 0 ? A[0] : UNDEF))); }
/* any, avatar-stage.js:6 */
static float b458(float n_3341) {
return floorf((js_random() * n_3341));
}
static V w458(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b458((n > 0 ? num(A[0]) : NAN))); }
/* a function, avatar-stage.js:8 */
static V b461(V *E) {
return js_objlit(KT[333], Vs({ E[0], b459(E[0]) }), 2);
}
static V w461(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b461(E)); }
/* a function, avatar-stage.js:8 */
static V b460(V *E) {
return js_objlit(KT[333], Vs({ rest_3324, js_fn(w461, Vs({ E[0] }), 1) }), 2);
}
static V w460(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b460(E)); }
/* again, avatar-stage.js:8 */
static V b459(V m_3342) {
return js_fn(w460, Vs({ m_3342 }), 1);
}
static V w459(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b459((n > 0 ? A[0] : UNDEF))); }
/* start, avatar-stage.js:9 */
static V b462(V B_3343, V m_3344) {
(void)js_mcall(B_3343, W[781], M_none, 2, Vs({ m_3344, ((tru(get(m_3344, W[652], &C[1889])) || tru(get(m_3344, W[665], &C[1890]))) ? NUL_() : b459(m_3344)) }));
return UNDEF;
}
static V w462(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b462((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-stage.js:23 */
static int b466(V av_3360) {
int n_3361 = 0; (void)n_3361;
int bit_3362 = 1; (void)bit_3362;
{ V l_3464 = BOXES_3328; if (l_3464.t != T_OBJ || l_3464.o->kind != K_ARR) js_bad("for of"); else for (int i_3465 = 0; i_3465 < l_3464.o->n; i_3465++) { V id_3363 = l_3464.o->v[i_3465]; (void)id_3363; { if ((!eq(get(idx(av_3360, id_3363), W[305], &C[1892]), js_mcall(P_3316, W[13], M_none, 2, Vs({ id_3363, ({ auto t_3467 = idx(NOTHING_3329, id_3363); tru(t_3467) ? t_3467 : S(W[323]); }) }))))) { n_3361 += bit_3362; }
bit_3362 *= 2; } } }
return n_3361;
return 0;
}
static V w466(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b466((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:46 */
static bool b477(V minute_3408, float second_3409) {
return (((eq(minute_3408, N((float)(59)))) && ((second_3409 >= (float)(46)))) || ((eq(minute_3408, N((float)(0)))) && ((second_3409 < (float)(7)))));
}
static V w477(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b477((n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN))); }
/* put, avatar-stage.js:49 */
static V b481(V *E, V av_3433) {
V l_3434 = b465(av_3433, get(E[0], W[179], &C[1897])); (void)l_3434;
if (tru(E[1].o->v[0])) { (void)js_mcall(E[1].o->v[0], W[780], M_none, 1, Vs({ get(l_3434, W[767], &C[1898]) })); } else { bset(E[1].o, js_mcall(Y_3317, W[818], M_none, 1, Vs({ get(l_3434, W[767], &C[1899]) }))); }
set(E[1].o->v[0], W[777], get(l_3434, W[777], &C[1900]), &C[1901]);
return UNDEF;
}
static V w481(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b481(E, (n > 0 ? A[0] : UNDEF))); }
/* next, avatar-stage.js:50 */
static V b482(V *E) {
if (tru(get(E[0], W[461], &C[1902]))) { bset(E[1].o, val(4));
if (((eq(get(E[0], W[40], &C[1903]), N((float)(2)))) && tru(E[2].o->v[0]))) { (void)js_call(E[3].o->v[0], 1, Vs({ js_mcall(P_3316, W[44], M_none, 1, Vs({ N(((float)(1) + b458((float)(999999)))) })) })); }
(void)({ float t_3469 = num(E[2].o->v[0]); bset(E[2].o, val((t_3469 + 1))); t_3469; });
return UNDEF; }
float k_3435 = fmodf(num(E[2].o->v[0]), (float)(3)); (void)k_3435;
V l_3436 = (tru(k_3435) ? E[4].o->v[0] : E[5].o->v[0]); (void)l_3436;
(void)({ float t_3470 = num(E[2].o->v[0]); bset(E[2].o, val((t_3470 + 1))); t_3470; });
bset(E[1].o, val((((k_3435 == (float)(1))) ? 6 : 8)));
(void)b462(E[6].o->v[0], (((k_3435 == (float)(1))) ? js_mcall(M_3319, W[751], M_none, 1, Vs({ S(W[703]) })) : idx(l_3436, b458(js_len(l_3436)))));
return UNDEF;
}
static V w482(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b482(E)); }
/* tell, avatar-stage.js:54 */
static V b483(V *E) {
(void)({ float t_3471 = num(E[0].o->v[0]); bset(E[0].o, val((t_3471 + 1))); t_3471; });
V near_3437 = js_call(HOUR_NEAR_3340, 2, Vs({ js_mcall(E[1], W[301], M_none, 0, nullptr), js_mcall(E[1], W[302], M_none, 0, nullptr) })); (void)near_3437;
bool digits_3438 = ((eq(get(E[1], W[946], &C[1904]), N((float)(2)))) || ((eq(get(E[1], W[946], &C[1905]), N((float)(3)))) && ((fmodf(num(E[0].o->v[0]), (float)(5)) > (float)(2))))); (void)digits_3438;
float face_3439 = ((tru(near_3437) && tru(E[2].o->v[0])) ? (float)(4) : ((digits_3438) ? (float)((((((eq(get(E[1], W[946], &C[1906]), N((float)(2)))) ? ((fmodf(num(E[0].o->v[0]), (float)(3)) == (float)(2))) : ((fmodf(num(E[0].o->v[0]), (float)(5)) == (float)(4))))) && tru(E[2].o->v[0])) ? 4 : 3)) : fmodf(num(E[0].o->v[0]), (float)(((eq(get(E[1], W[946], &C[1907]), N((float)(3)))) ? 5 : 3))))); (void)face_3439;
bset(E[3].o, js_mcall(js_global("window"), W[304], M_none, 1, Vs({ js_objlit(KT[336], Vs({ N(face_3439), get(E[1], W[285], &C[1908]), get(E[1], W[178], &C[1909]), get(E[1], W[300], &C[1910]), get(E[1], W[301], &C[1911]), get(E[1], W[302], &C[1912]), E[2].o->v[0] }), 7) })));
bset(E[4].o, val(0));
bset(E[5].o, val((face_3439 == (float)(4))));
return UNDEF;
}
static V w483(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b483(E)); }
/* change, avatar-stage.js:58 */
static V b484(V *E) {
bset(E[0].o, E[1].o->v[0]);
(void)js_call(E[2].o->v[0], 0, nullptr);
bset(E[3].o, val(0));
return UNDEF;
}
static V w484(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b484(E)); }
/* a function, avatar-stage.js:48 */
static bool b479(V m_3431) {
return ((eq(get(m_3431, W[650], &C[1916]), S(W[649]))) && (!eq(get(m_3431, W[309], &C[1917]), S(W[703]))));
}
static V w479(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b479((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:48 */
static bool b480(V m_3432) {
return (eq(get(m_3432, W[650], &C[1919]), S(W[676])));
}
static V w480(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b480((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:63 */
static V b485(V *E, V dt_3440) {
dt_3440 = val(mn(0.05f, num(dt_3440)));
bset(E[0].o, js_add(E[0].o->v[0], dt_3440));
bset(E[1].o, val(mn((float)(1), num(js_add(E[1].o->v[0], (num(dt_3440) / OPENS_S_3339))))));
if (((num(E[1].o->v[0]) >= (float)(1)))) { bset(E[2].o, NUL_()); }
V hour_3441 = ({ auto t_3472 = B((((num(get(E[3], W[946], &C[1928])) > (float)(0))) && !tru(get(E[3], W[461], &C[1929])))); tru(t_3472) ? js_call(HOUR_NEAR_3340, 2, Vs({ js_mcall(E[3], W[301], M_none, 0, nullptr), js_mcall(E[3], W[302], M_none, 0, nullptr) })) : t_3472; }); (void)hour_3441;
if ((tru(E[4].o->v[0]) && !tru(E[2].o->v[0]))) { if ((((tru(hour_3441) && tru(E[5].o->v[0])) && !tru(E[6].o->v[0])) || ((((num(get(E[3], W[40], &C[1930])) < (float)(0))) && (!eq(get(E[3], W[946], &C[1931]), N((float)(2))))) && ((num(E[0].o->v[0]) > (float)(ALONE_S_3338)))))) { (void)js_call(E[7].o->v[0], 0, nullptr); } }
if (((tru(E[8])) && tru(get(E[3], W[946], &C[1932])))) { if ((!tru(E[4].o->v[0]) && (((num(E[0].o->v[0]) > (float)(MOVES_S_3336))) || tru(hour_3441)))) { (void)js_mcall(E[9].o->v[0], W[781], M_none, 1, Vs({ idle_3323 }));
(void)js_call(E[10].o->v[0], 0, nullptr); }
if (((tru(E[4].o->v[0]) && ((num(E[0].o->v[0]) > (float)(CLOCK_S_3337)))) && !tru(hour_3441))) { bset(E[11].o, val((num(E[11].o->v[0]) - (num(dt_3440) / OPENS_S_3339))));
if (((num(E[11].o->v[0]) <= (float)(0)))) { bset(E[11].o, val(0));
bset(E[4].o, NUL_());
bset(E[0].o, val(({ auto t_3473 = 0; bset(E[12].o, val(t_3473)); t_3473; }))); } } else { if (tru(E[4].o->v[0])) { bset(E[11].o, val(mn((float)(1), num(js_add(E[11].o->v[0], (num(dt_3440) / OPENS_S_3339)))))); } } }
if (tru(E[4].o->v[0])) { (void)js_mcall(E[4].o->v[0], W[161], M_none, 1, Vs({ dt_3440 }));
if (tru(E[2].o->v[0])) { (void)js_mcall(E[2].o->v[0], W[161], M_none, 1, Vs({ dt_3440 })); }
if (tru(E[5].o->v[0])) { (void)js_mcall(E[5].o->v[0], W[161], M_none, 1, Vs({ dt_3440 })); } }
if ((((num(get(E[3], W[40], &C[1933])) <= (float)(0))) || tru(E[4].o->v[0]))) { return UNDEF; }
bset(E[12].o, val((num(E[12].o->v[0]) - num(dt_3440))));
if (((num(E[12].o->v[0]) < (float)(0)))) { (void)js_call(E[13].o->v[0], 0, nullptr); }
(void)js_mcall(E[9].o->v[0], W[161], M_none, 1, Vs({ dt_3440 }));
(void)js_mcall(E[14], W[161], M_none, 3, Vs({ E[9].o->v[0], dt_3440, NUL_() }));
V to_3442 = (tru(get(E[3], W[461], &C[1934])) ? js_mcall(V_3318, W[935], M_none, 5, Vs({ E[9].o->v[0], js_arr(Vs({ S(W[158]), N(1.75f) }), 2), N((float)(R_3320)), N((float)(R_3320)), N(((float)(R_3320) + (0.06f * (float)(R_3320)))) })) : js_mcall(V_3318, W[935], M_none, 6, Vs({ E[9].o->v[0], js_arr(Vs({ S(W[455]) }), 1), N((0.86f * (float)(R_3320))), N((float)(R_3320)), N((0.95f * (float)(R_3320))), N((float)(1)) }))); (void)to_3442;
float k_3443 = mn((float)(1), (num(dt_3440) * (float)(5))); (void)k_3443;
if (!tru(E[15].o->v[0])) { bset(E[15].o, ({ V t_3474 = js_objlit(nullptr, nullptr, 0); js_assign(t_3474, to_3442); t_3474; })); } else { set(E[15].o->v[0], W[928], js_call(mix_3321, 3, Vs({ get(E[15].o->v[0], W[928], &C[1935]), get(to_3442, W[928], &C[1936]), N(k_3443) })), &C[1937]);
set(E[15].o->v[0], W[275], js_call(mix_3321, 3, Vs({ get(E[15].o->v[0], W[275], &C[1938]), get(to_3442, W[275], &C[1939]), N(k_3443) })), &C[1940]);
set(E[15].o->v[0], W[79], js_call(mix_3321, 3, Vs({ get(E[15].o->v[0], W[79], &C[1941]), get(to_3442, W[79], &C[1942]), N(k_3443) })), &C[1943]); }
return UNDEF;
}
static V w485(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b485(E, (n > 0 ? A[0] : UNDEF))); }
/* it, avatar-stage.js:74 */
static V b487(V *E, V c_3449) {
(void)js_mcall(E[0], W[208], M_save, 0, nullptr);
(void)js_mcall(E[0], W[280], M_translate, 2, Vs({ N((float)(R_3320)), js_add((float)(R_3320), E[1]) }));
(void)js_mcall(E[0], W[282], M_scale, 2, Vs({ E[2], E[2] }));
(void)js_mcall(c_3449, W[303], M_none, 1, Vs({ E[0] }));
(void)js_mcall(E[0], W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w487(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b487(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-stage.js:71 */
static V b486(V *E, V g_3444, V y_3445, V k_3446) {
float o_3447 = ((num(E[0].o->v[0]) * num(E[0].o->v[0])) * ((float)(3) - ((float)(2) * num(E[0].o->v[0])))); (void)o_3447;
(void)js_mcall(g_3444, W[208], M_save, 0, nullptr);
(void)js_mcall(g_3444, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_3444, W[207], M_arc, 5, Vs({ N((float)(R_3320)), N((float)(R_3320)), N((float)(R_3320)), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3444, W[224], M_clip, 0, nullptr);
if ((((o_3447 < (float)(1))) && tru(E[1].o->v[0]))) { set(g_3444, W[213], get(V_3318, W[939], &C[1944]), &C[1945]);
(void)js_mcall(g_3444, W[226], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3320))), N((float)((2 * R_3320))) }));
(void)js_mcall(g_3444, W[208], M_save, 0, nullptr);
(void)js_mcall(g_3444, W[280], M_translate, 2, Vs({ N((float)(R_3320)), js_add((float)(R_3320), y_3445) }));
(void)js_mcall(g_3444, W[282], M_scale, 2, Vs({ k_3446, k_3446 }));
(void)js_mcall(g_3444, W[280], M_translate, 2, Vs({ N((float)((-R_3320))), N((float)((-R_3320))) }));
(void)js_mcall(V_3318, W[252], M_none, 4, Vs({ g_3444, E[2].o->v[0], E[1].o->v[0], NUL_() }));
(void)js_mcall(g_3444, W[217], M_restore, 0, nullptr); }
if (tru(E[3].o->v[0])) { if (((o_3447 < (float)(1)))) { (void)js_mcall(g_3444, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_3444, W[207], M_arc, 5, Vs({ N((float)(R_3320)), N((float)(R_3320)), N(mx((float)(1), ((float)(R_3320) * o_3447))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3444, W[224], M_clip, 0, nullptr); }
set(g_3444, W[213], PAGE_3333, &C[1946]);
(void)js_mcall(g_3444, W[226], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3320))), N((float)((2 * R_3320))) }));
V it_3448 = js_fn(w487, Vs({ g_3444, y_3445, k_3446 }), 3); (void)it_3448;
if (tru(E[4].o->v[0])) { (void)js_call(it_3448, 1, Vs({ E[4].o->v[0] }));
(void)js_mcall(g_3444, W[205], M_beginPath, 0, nullptr);
(void)js_mcall(g_3444, W[207], M_arc, 5, Vs({ N((float)(R_3320)), N((float)(R_3320)), N(mx((float)(1), ((((float)(R_3320) * num(E[5].o->v[0])) * num(E[5].o->v[0])) * ((float)(3) - ((float)(2) * num(E[5].o->v[0])))))), N((float)(0)), N((float)(7)) }));
(void)js_mcall(g_3444, W[224], M_clip, 0, nullptr);
(void)js_mcall(g_3444, W[226], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N((float)((2 * R_3320))), N((float)((2 * R_3320))) })); }
(void)js_call(it_3448, 1, Vs({ E[3].o->v[0] }));
if (tru(get(E[6], W[948], &C[1947]))) { (void)js_mcall(E[6], W[948], M_none, 1, Vs({ g_3444 })); } }
(void)js_mcall(g_3444, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w486(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b486(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* a function, avatar-stage.js:77 */
static bool b488(V *E) {
return ((num(E[0].o->v[0]) > 0.5f));
}
static V w488(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b488(E)); }
/* a function, avatar-stage.js:47 */
static V b478(V opt_3410) {
Obj *B_3411 = box(UNDEF); Obj *turn_3413 = box(UNDEF); Obj *left_3414 = box(UNDEF); Obj *clock_3415 = box(UNDEF); Obj *stands_3416 = box(UNDEF); Obj *held_3418 = box(UNDEF); Obj *was_3419 = box(UNDEF); Obj *over_3420 = box(UNDEF); Obj *juggled_3421 = box(UNDEF); Obj *no_3422 = box(UNDEF); Obj *DANCES_3425 = box(UNDEF); Obj *JUMPS_3426 = box(UNDEF); Obj *put_3427 = box(UNDEF); Obj *next_3428 = box(UNDEF); Obj *tell_3429 = box(UNDEF); Obj *change_3430 = box(UNDEF); bset(put_3427, js_fn(w481, Vs({ opt_3410, O(B_3411) }), 2)); bset(next_3428, js_fn(w482, Vs({ opt_3410, O(left_3414), O(turn_3413), O(put_3427), O(JUMPS_3426), O(DANCES_3425), O(B_3411) }), 7)); bset(tell_3429, js_fn(w483, Vs({ O(no_3422), opt_3410, O(stands_3416), O(clock_3415), O(held_3418), O(juggled_3421) }), 6)); bset(change_3430, js_fn(w484, Vs({ O(was_3419), O(clock_3415), O(tell_3429), O(over_3420) }), 4)); bset(B_3411, NUL_());
Obj *cam_3412 = box(NUL_());
bset(turn_3413, val(0));
bset(left_3414, val(0));
bset(clock_3415, NUL_());
bset(stands_3416, NUL_());
Obj *open_3417 = box(val(0));
bset(held_3418, val(0));
bset(was_3419, NUL_());
bset(over_3420, val(1));
bset(juggled_3421, val(false));
bset(no_3422, val(b458((float)(3))));
V life_3423 = b463(); (void)life_3423;
bool moves_3424 = (((num(get(opt_3410, W[40], &C[1913])) > (float)(0))) && !tru(get(opt_3410, W[461], &C[1914]))); (void)moves_3424;
bset(DANCES_3425, js_mcall(get(M_3319, W[750], &C[1915]), W[250], M_filter, 1, Vs({ js_fn(w479, nullptr, 0) })));
bset(JUMPS_3426, js_mcall(get(M_3319, W[750], &C[1918]), W[250], M_filter, 1, Vs({ js_fn(w480, nullptr, 0) })));




if (((num(get(opt_3410, W[40], &C[1920])) > (float)(0)))) { (void)js_call(put_3427->v[0], 1, Vs({ ((eq(get(opt_3410, W[40], &C[1921]), N((float)(2)))) ? js_mcall(P_3316, W[44], M_none, 1, Vs({ N(((float)(1) + b458((float)(999999)))) })) : get(opt_3410, W[50], &C[1922])) }));
(void)js_mcall(B_3411->v[0], W[781], M_none, 1, Vs({ idle_3323 }));
(void)js_mcall(B_3411->v[0], W[161], M_none, 1, Vs({ N(0.05f) }));
if (!tru(get(opt_3410, W[461], &C[1923]))) { bset(left_3414, val(1.2f)); } }
if (tru(get(opt_3410, W[946], &C[1924]))) { bset(stands_3416, (((num(get(opt_3410, W[40], &C[1925])) < (float)(0))) ? NUL_() : (tru(get(opt_3410, W[40], &C[1926])) ? b472(B_3411->v[0]) : b467(get(opt_3410, W[947], &C[1927])))));
if (!(moves_3424)) { (void)js_call(tell_3429->v[0], 0, nullptr);
bset(open_3417, val(1)); } }
return js_objlit(KT[337], Vs({ js_fn(w485, Vs({ O(held_3418), O(over_3420), O(was_3419), opt_3410, O(clock_3415), O(stands_3416), O(juggled_3421), O(change_3430), val(moves_3424), O(B_3411), O(tell_3429), O(open_3417), O(left_3414), O(next_3428), life_3423, O(cam_3412) }), 16), js_fn(w486, Vs({ O(open_3417), O(cam_3412), O(B_3411), O(clock_3415), O(was_3419), O(over_3420), opt_3410 }), 7), js_fn(w488, Vs({ O(open_3417) }), 1) }), 3);
return UNDEF;
}
static V w478(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b478((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-stage.js */
static void s489(void) {
alive_3327 = js_fn(w463, nullptr, 0); less_3330 = js_fn(w465, nullptr, 0); jonemo_3334 = js_fn(w467, nullptr, 0); other_3335 = js_fn(w472, nullptr, 0); 
P_3316 = get(js_global("window"), W[639], &C[1882]);
Y_3317 = get(js_global("window"), W[831], &C[1883]);
V_3318 = get(js_global("window"), W[623], &C[1884]);
M_3319 = get(js_global("window"), W[754], &C[1885]);
R_3320 = 180;
V t_3460 = Y_3317; mix_3321 = get(t_3460, W[827], &C[1886]);
any_3322 = js_fn(w458, nullptr, 0);
idle_3323 = js_mcall(M_3319, W[751], M_none, 1, Vs({ S(W[655]) }));
rest_3324 = ({ V t_3462 = js_objlit(nullptr, nullptr, 0); js_assign(t_3462, idle_3323); js_put(t_3462, W[652], N((float)(0))); js_put(t_3462, W[651], js_arr(Vs({ idx(get(idle_3323, W[651], &C[1887]), 0), ({ V t_3463 = js_objlit(nullptr, nullptr, 0); js_assign(t_3463, idx(get(idle_3323, W[651], &C[1888]), 1)); js_put(t_3463, W[201], N(0.5f)); t_3463; }) }), 2)); t_3462; });
again_3325 = js_fn(w459, nullptr, 0);
start_3326 = js_fn(w462, nullptr, 0);

set(js_global("window"), W[943], js_objlit(KT[334], Vs({ start_3326, alive_3327 }), 2), &C[1891]);
BOXES_3328 = js_arr(Vs({ S(W[159]), S(W[318]), S(W[78]), S(W[77]), S(W[322]), S(W[338]), S(W[160]), S(W[324]), S(W[325]), S(W[158]), S(W[329]), S(W[184]), S(W[341]), S(W[333]), S(W[336]), S(W[340]) }), 16);
NOTHING_3329 = js_objlit(KT[335], Vs({ S(W[371]), S(W[607]) }), 2);

set(js_global("window"), W[944], js_fn(w466, nullptr, 0), &C[1893]);
E_3331 = 30;
LINES_3332 = js_arr(Vs({ get(V_3318, W[939], &C[1894]), get(V_3318, W[938], &C[1895]) }), 2);
PAGE_3333 = S(W[283]);


MOVES_S_3336 = 23;
CLOCK_S_3337 = 20;
ALONE_S_3338 = 60;
OPENS_S_3339 = 0.7f;
HOUR_NEAR_3340 = ({ auto t_3468 = js_fn(w477, nullptr, 0); set(js_global("window"), W[945], t_3468, &C[1896]); t_3468; });
set(js_global("window"), W[949], js_fn(w478, nullptr, 0), &C[1948]);

}
/* beside, avatar-round.js:17 */
static V b501(V *E, V way_3563) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[1949]), S(W[40])))) { if (!tru(E[1].o->v[0])) { setidx(E[2].o->v[0], 0, get(E[3].o->v[0], W[767], &C[1950])); }
return (((num(js_add(E[1].o->v[0], way_3563)) < (float)(0))) ? NUL_() : js_call(E[4].o->v[0], 1, Vs({ js_add(E[1].o->v[0], way_3563) }))); }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[1951]), S(W[43])))) { return get(E[3].o->v[0], W[767], &C[1952]); }
float n_3564 = js_len(get(js_call(E[5].o->v[0], 0, nullptr), W[310], &C[1953])); (void)n_3564;
return js_mcall(E[6].o->v[0], W[635], M_none, 4, Vs({ get(E[3].o->v[0], W[767], &C[1954]), get(js_call(E[5].o->v[0], 0, nullptr), W[309], &C[1955]), S(W[23]), N(fmodf(num(js_add(js_add(get(idx(get(E[3].o->v[0], W[767], &C[1956]), get(js_call(E[5].o->v[0], 0, nullptr), W[309], &C[1957])), W[305], &C[1958]), way_3563), n_3564)), n_3564)) }));
return UNDEF;
}
static V w501(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b501(E, (n > 0 ? A[0] : UNDEF))); }
/* wear, avatar-round.js:21 */
static V b502(V *E, V av_3565) {
(void)js_mcall(E[0].o->v[0], W[780], M_none, 1, Vs({ av_3565 }));
return UNDEF;
}
static V w502(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b502(E, (n > 0 ? A[0] : UNDEF))); }
/* take, avatar-round.js:22 */
static V b503(V *E, V way_3566) {
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[1959]), S(W[43])))) { (void)js_call(E[1].o->v[0], 1, Vs({ js_add(E[2].o->v[0], way_3566) }));
return UNDEF; }
V av_3567 = js_call(E[3].o->v[0], 1, Vs({ way_3566 })); (void)av_3567;
if (!tru(av_3567)) { return UNDEF; }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[1960]), S(W[40])))) { bset(E[4].o, js_add(E[4].o->v[0], way_3566)); }
(void)js_call(E[5].o->v[0], 1, Vs({ av_3567 }));
bset(E[6].o, val(0));
(void)js_call(E[7].o->v[0], 0, nullptr);
return UNDEF;
}
static V w503(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b503(E, (n > 0 ? A[0] : UNDEF))); }
/* play, avatar-round.js:25 */
static V b504(V *E, V i_3568) {
bset(E[0].o, js_call(E[1].o->v[0], 1, Vs({ i_3568 })));
V m_3569 = js_call(E[2].o->v[0], 1, Vs({ E[0].o->v[0] })); (void)m_3569;
(void)js_call(E[3].o->v[0], 1, Vs({ m_3569 }));
bset(E[4].o, val(0));
(void)js_call(E[5].o->v[0], 0, nullptr);
return UNDEF;
}
static V w504(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b504(E, (n > 0 ? A[0] : UNDEF))); }
/* go, avatar-round.js:27 */
static V b506(V *E, V i_3571, V a_3572) {
V was_3573 = get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[1961]); (void)was_3573;
bset(E[1].o, js_call(E[2].o->v[0], 3, Vs({ i_3571, N((float)(0)), N((js_len(E[3].o->v[0]) - (float)(1))) })));
bset(E[4].o, ((tru(a_3572) && tru(js_mcall(get(js_call(E[0].o->v[0], 0, nullptr), W[45], &C[1962]), W[244], M_includes, 1, Vs({ a_3572 })))) ? a_3572 : S(W[23])));
bset(E[5].o, val(0));
bset(E[6].o, val(0));
bset(E[7].o, NUL_());
bset(E[8].o, NUL_());
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[1963]), S(W[43])))) { if ((!eq(was_3573, S(W[43])))) { (void)js_call(E[9].o->v[0], 1, Vs({ js_call(E[10].o->v[0], 1, Vs({ E[11].o->v[0] })) })); } } else { if ((eq(was_3573, S(W[43])))) { (void)js_mcall(E[12].o->v[0], W[781], M_none, 1, Vs({ E[13].o->v[0] })); } }
if ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[1964]), S(W[40])))) { bset(E[14].o, js_arr(Vs({ get(E[12].o->v[0], W[767], &C[1965]) }), 1));
bset(E[15].o, val(0)); }
(void)js_call(E[16].o->v[0], 0, nullptr);
return UNDEF;
}
static V w506(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b506(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:32 */
static bool b508(V p_3575) {
return (eq(get(p_3575, W[309], &C[1967]), S(W[195])));
}
static V w508(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b508((n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:32 */
static V b509(V *E) {
return js_objlit(KT[338], Vs({ E[0].o->v[0] }), 1);
}
static V w509(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b509(E)); }
/* anyone, avatar-round.js:31 */
static V b507(V *E) {
(void)js_call(E[0].o->v[0], 0, nullptr);
V av_3574 = js_mcall(E[1].o->v[0], W[44], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })); (void)av_3574;
bset(E[2].o, js_add((float)(1), js_mcall(get(E[1].o->v[0], W[625], &C[1966]), W[950], M_findIndex, 1, Vs({ js_fn(w508, nullptr, 0) }))));
bset(E[3].o, S(W[23]));
bset(E[4].o, E[2].o->v[0]);
bset(E[5].o, val(0));
bset(E[6].o, NUL_());
bset(E[7].o, val(0));
bset(E[8].o, js_arr(Vs({ av_3574 }), 1));
bset(E[9].o, val(0));
(void)js_call(E[10].o->v[0], 1, Vs({ av_3574 }));
bset(E[11].o, get(E[12].o->v[0], W[73], &C[1968]));
bset(E[13].o, val(1));
(void)js_mcall(E[14].o->v[0], W[781], M_none, 2, Vs({ js_mcall(E[15].o->v[0], W[751], M_none, 1, Vs({ S(W[106]) })), js_fn(w509, Vs({ O(E[16].o) }), 1) }));
(void)js_call(E[17].o->v[0], 0, nullptr);
return UNDEF;
}
static V w507(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b507(E)); }
/* to, avatar-round.js:37 */
static V b510(V *E, V i_3576) {
bset(E[0].o, js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(i_3576))), N((float)(0)), E[2].o->v[0] })));
return UNDEF;
}
static V w510(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b510(E, (n > 0 ? A[0] : UNDEF))); }
/* roll, avatar-round.js:38 */
static V b511(V *E, V p_3577) {
bset(E[0].o, p_3577);
V i_3578 = js_call(E[1].o->v[0], 3, Vs({ N(rnd(num(p_3577))), N((float)(0)), E[2].o->v[0] })); (void)i_3578;
if ((!eq(i_3578, E[3].o->v[0]))) { (void)js_call(E[4].o->v[0], 1, Vs({ i_3578 })); }
return UNDEF;
}
static V w511(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b511(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:39 */
static float b513(V *E, V s_3580) {
return (num(get(js_mcall(E[0].o->v[0], W[232], M_measureText, 1, Vs({ get(s_3580, W[457], &C[1971]) })), W[233], &C[1972])) / num(E[1]));
}
static V w513(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b513(E, (n > 0 ? A[0] : UNDEF))); }
/* widths, avatar-round.js:39 */
static V b512(V *E) {
float px_3579 = (num(get(E[0].o->v[0], W[54], &C[1969])) * num(E[1].o->v[0])); (void)px_3579;
set(E[2].o->v[0], W[231], js_add(js_add(js_add(S(W[951]), px_3579), S(W[952])), E[3].o->v[0]), &C[1970]);
bset(E[4].o, js_mcall(E[5].o->v[0], W[245], M_map, 1, Vs({ js_fn(w513, Vs({ O(E[2].o), val(px_3579) }), 2) })));
return UNDEF;
}
static V w512(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b512(E)); }
/* settle, avatar-round.js:45 */
static V b521(V *E) {
if (tru(E[0].o->v[0])) { V w_3583 = get(E[0].o->v[0], W[786], &C[1973]); (void)w_3583;
bset(E[0].o, NUL_());
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
if (tru(w_3583)) { (void)js_call(E[3].o->v[0], 1, Vs({ w_3583 })); } }
return UNDEF;
}
static V w521(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b521(E)); }
/* press, avatar-round.js:46 */
static V b522(V *E, V p_3584) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, val(0));
bset(E[2].o, NUL_());
bset(E[3].o, js_objlit(KT[339], Vs({ p_3584, p_3584, E[4].o->v[0], E[5].o->v[0], NUL_(), js_arr(Vs({ ({ V t_3711 = js_arr(nullptr, 0); js_push(t_3711, E[4].o->v[0]); js_push_all(t_3711, p_3584); t_3711; }) }), 1), (((tru(js_call(E[6].o->v[0], 0, nullptr)) && (!eq(E[7].o->v[0], S(W[23])))) && !tru(js_call(E[8].o->v[0], 0, nullptr))) ? idx(idx(get(E[9].o->v[0], W[767], &C[1974]), get(js_call(E[10].o->v[0], 0, nullptr), W[309], &C[1975])), E[7].o->v[0]) : N((float)(0))), ((tru(js_call(E[6].o->v[0], 0, nullptr)) && tru(js_call(E[8].o->v[0], 0, nullptr))) ? idx(idx(get(E[9].o->v[0], W[767], &C[1976]), get(js_call(E[10].o->v[0], 0, nullptr), W[309], &C[1977])), js_call(E[11].o->v[0], 0, nullptr)) : N((float)(0))), B(false) }), 9));
(void)js_call(E[12].o->v[0], 1, Vs({ p_3584 }));
return UNDEF;
}
static V w522(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b522(E, (n > 0 ? A[0] : UNDEF))); }
/* drag, avatar-round.js:47 */
static V b523(V *E, V p_3585) {
(void)js_call(E[0].o->v[0], 1, Vs({ p_3585 }));
if (!tru(E[1].o->v[0])) { return UNDEF; }
V d_3586 = E[1].o->v[0]; (void)d_3586;
float dx_3587 = (num(idx(p_3585, 0)) - num(idx(get(d_3586, W[654], &C[1978]), 0))); (void)dx_3587;
float dy_3588 = (num(idx(p_3585, 1)) - num(idx(get(d_3586, W[654], &C[1979]), 1))); (void)dy_3588;
set(d_3586, W[953], p_3585, &C[1980]);
(void)js_mcall(get(d_3586, W[956], &C[1981]), W[219], M_push, 1, Vs({ ({ V t_3712 = js_arr(nullptr, 0); js_push(t_3712, E[2].o->v[0]); js_push_all(t_3712, p_3585); t_3712; }) }));
if (((js_len(get(d_3586, W[956], &C[1982])) > (float)(6)))) { (void)js_mcall(get(d_3586, W[956], &C[1983]), W[959], M_shift, 0, nullptr); }
if (tru(get(d_3586, W[769], &C[1984]))) { (void)js_mcall(E[3].o->v[0], W[793], M_none, 1, Vs({ js_call(E[4].o->v[0], 1, Vs({ p_3585 })) }));
return UNDEF; }
if (!tru(get(d_3586, W[955], &C[1985]))) { if (((hyp(dx_3587, dy_3588) < (float)(9)))) { return UNDEF; }
set(d_3586, W[955], (((fabsf(dx_3587) > fabsf(dy_3588))) ? S(W[275]) : S(W[79])), &C[1986]); }
if ((eq(get(d_3586, W[955], &C[1987]), S(W[275])))) { if (!tru(E[5].o->v[0])) { return UNDEF; }
float n_3589 = (num(get(d_3586, W[954], &C[1988])) - (dx_3587 / num(js_call(E[6].o->v[0], 1, Vs({ js_call(E[7].o->v[0], 3, Vs({ N(floorf(num(js_add(get(d_3586, W[954], &C[1989]), (((dx_3587 < (float)(0))) ? (float)(0) : (-0.01f)))))), N((float)(0)), N((num(E[8].o->v[0]) - (float)(1))) })) }))))); (void)n_3589;
(void)js_call(E[9].o->v[0], 1, Vs({ (((n_3589 < (float)(0))) ? N((n_3589 * 0.3f)) : (((n_3589 > num(E[8].o->v[0]))) ? js_add(E[8].o->v[0], ((n_3589 - num(E[8].o->v[0])) * 0.3f)) : N(n_3589))) }));
return UNDEF; }
{ if ((eq(E[10].o->v[0], S(W[23])))) { int w_3590 = (((dy_3588 < (float)(0))) ? 1 : (-1)); (void)w_3590;
V ok_3591 = js_call(E[11].o->v[0], 1, Vs({ N((float)(w_3590)) })); (void)ok_3591;
bset(E[12].o, val((tru(ok_3591) ? dy_3588 : (dy_3588 * 0.25f))));
if (((((!eq(get(js_call(E[13].o->v[0], 0, nullptr), W[309], &C[1990]), S(W[43]))) && tru(ok_3591)) && !tru(js_call(E[14].o->v[0], 0, nullptr))) && (!tru(E[15].o->v[0]) || (!eq(get(E[15].o->v[0], W[85], &C[1991]), N((float)(w_3590))))))) { bset(E[15].o, js_objlit(KT[340], Vs({ N((float)(w_3590)), js_mcall(E[16].o->v[0], W[819], M_none, 2, Vs({ E[3].o->v[0], ok_3591 })) }), 2)); }
if (((tru(js_call(E[14].o->v[0], 0, nullptr)) && tru(ok_3591)) && (!tru(E[15].o->v[0]) || (!eq(get(E[15].o->v[0], W[85], &C[1992]), N((float)(w_3590))))))) { bset(E[15].o, js_objlit(KT[340], Vs({ N((float)(w_3590)), js_mcall(E[16].o->v[0], W[819], M_none, 2, Vs({ E[3].o->v[0], ok_3591 })) }), 2)); }
if (!tru(ok_3591)) { bset(E[15].o, NUL_()); } } else { if (tru(js_call(E[17].o->v[0], 0, nullptr))) { float n_3592 = js_len(js_call(E[18].o->v[0], 0, nullptr)); (void)n_3592;
V f_3593 = js_call(E[7].o->v[0], 3, Vs({ N((num(get(d_3586, W[958], &C[1993])) - (dy_3588 / num(E[19].o->v[0])))), N((float)(0)), N((n_3592 - (float)(1))) })); (void)f_3593;
float i_3594 = rnd(num(f_3593)); (void)i_3594;
bset(E[20].o, val((num(f_3593) - i_3594)));
if ((!eq(N(i_3594), idx(idx(get(E[3].o->v[0], W[767], &C[1994]), get(js_call(E[21].o->v[0], 0, nullptr), W[309], &C[1995])), js_call(E[22].o->v[0], 0, nullptr))))) { (void)js_call(E[23].o->v[0], 1, Vs({ js_mcall(E[24].o->v[0], W[635], M_none, 4, Vs({ get(E[3].o->v[0], W[767], &C[1996]), get(js_call(E[21].o->v[0], 0, nullptr), W[309], &C[1997]), E[10].o->v[0], N(i_3594) })) }));
(void)js_call(E[25].o->v[0], 0, nullptr); } } else { V v_3595 = js_call(E[7].o->v[0], 1, Vs({ N((num(get(d_3586, W[957], &C[1998])) - (dy_3588 / num(E[26].o->v[0])))) })); (void)v_3595;
(void)js_call(E[23].o->v[0], 1, Vs({ js_mcall(E[24].o->v[0], W[635], M_none, 4, Vs({ get(E[3].o->v[0], W[767], &C[1999]), get(js_call(E[21].o->v[0], 0, nullptr), W[309], &C[2000]), E[10].o->v[0], N((rnd((num(v_3595) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[25].o->v[0], 0, nullptr); } } }
return UNDEF;
}
static V w523(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b523(E, (n > 0 ? A[0] : UNDEF))); }
/* end, avatar-round.js:55 */
static V b524(V *E) {
if (!tru(E[0].o->v[0])) { return UNDEF; }
V d_3596 = E[0].o->v[0]; (void)d_3596;
V p_3597 = get(d_3596, W[953], &C[2001]); (void)p_3597;
V a_3598 = idx(get(d_3596, W[956], &C[2002]), 0); (void)a_3598;
V z_3599 = idx(get(d_3596, W[956], &C[2003]), (js_len(get(d_3596, W[956], &C[2004])) - (float)(1))); (void)z_3599;
float dt_3600 = mx((float)(16), (num(idx(z_3599, 0)) - num(idx(a_3598, 0)))); (void)dt_3600;
float vx_3601 = ((num(idx(z_3599, 1)) - num(idx(a_3598, 1))) / dt_3600); (void)vx_3601;
float vy_3602 = ((num(idx(z_3599, 2)) - num(idx(a_3598, 2))) / dt_3600); (void)vy_3602;
float dx_3603 = (num(idx(p_3597, 0)) - num(idx(get(d_3596, W[654], &C[2005]), 0))); (void)dx_3603;
float dy_3604 = (num(idx(p_3597, 1)) - num(idx(get(d_3596, W[654], &C[2006]), 1))); (void)dy_3604;
bset(E[0].o, NUL_());
if (tru(get(d_3596, W[769], &C[2007]))) { { V l_3713 = get(E[1].o->v[0], W[293], &C[2008]); if (l_3713.t != T_OBJ || l_3713.o->kind != K_ARR) js_bad("for of"); else for (int i_3714 = 0; i_3714 < l_3713.o->n; i_3714++) { V v_3607 = l_3713.o->v[i_3714]; (void)v_3607; { ({ V t_3716 = v_3607; auto t_3717 = 0; auto t_3718 = js_add(idx(t_3716, t_3717), (num(js_call(E[2].o->v[0], 3, Vs({ N(((vx_3601 * (float)(1000)) / num(get(E[3].o->v[0], W[928], &C[2009])))), N((float)((-22))), N((float)(22)) }))) * 0.8f)); setidx(t_3716, t_3717, t_3718); (void)0; });
({ V t_3719 = v_3607; auto t_3720 = 1; auto t_3721 = js_add(idx(t_3719, t_3720), (num(js_call(E[2].o->v[0], 3, Vs({ N((((-vy_3602) * (float)(1000)) / num(get(E[3].o->v[0], W[928], &C[2010])))), N((float)((-22))), N((float)(26)) }))) * 0.8f)); setidx(t_3719, t_3720, t_3721); (void)0; }); } } }
(void)js_mcall(E[1].o->v[0], W[794], M_none, 0, nullptr);
return UNDEF; }
if (!tru(get(d_3596, W[955], &C[2011]))) { return js_call(E[4].o->v[0], 1, Vs({ p_3597 })); }
if ((eq(get(d_3596, W[955], &C[2012]), S(W[275])))) { V n_3608 = (((fabsf(vx_3601) > 0.3f)) ? N((num(E[5].o->v[0]) - ((vx_3601 * (float)(160)) / num(js_call(E[6].o->v[0], 1, Vs({ js_call(E[2].o->v[0], 3, Vs({ E[7].o->v[0], N((float)(0)), N((num(E[8].o->v[0]) - (float)(1))) })) })))))) : E[5].o->v[0]); (void)n_3608;
(void)js_call(E[9].o->v[0], 1, Vs({ ((((rnd(num(n_3608)) == rnd(num(get(d_3596, W[954], &C[2013]))))) && ((fabsf(vx_3601) > 0.3f))) ? N((num(get(d_3596, W[954], &C[2014])) - sgn(vx_3601))) : n_3608) }));
return UNDEF; }
if ((!eq(E[10].o->v[0], S(W[23])))) { bset(E[11].o, val(0));
return UNDEF; }
int w_3605 = (((num(E[12].o->v[0]) < (float)(0))) ? 1 : (-1)); (void)w_3605;
V yes_3606 = ({ auto t_3722 = B(((((fabsf(dy_3604) > (0.3f * num(E[13].o->v[0])))) || ((fabsf(vy_3602) > 0.4f))) && ((sgn(({ auto t_3723 = vy_3602; tru(t_3723) ? t_3723 : dy_3604; })) == sgn(dy_3604))))); tru(t_3722) ? js_call(E[14].o->v[0], 1, Vs({ N((float)(w_3605)) })) : t_3722; }); (void)yes_3606;
bset(E[15].o, js_objlit(KT[341], Vs({ N((float)((tru(yes_3606) ? w_3605 : 0))), N((tru(yes_3606) ? ((float)((-w_3605)) * num(js_call(E[16].o->v[0], 0, nullptr))) : (float)(0))) }), 2));
return UNDEF;
}
static V w524(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b524(E)); }
/* a function, avatar-round.js:70 */
static V b527(V *E) {
return js_objlit(KT[338], Vs({ E[0].o->v[0] }), 1);
}
static V w527(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b527(E)); }
/* tap, avatar-round.js:62 */
static V b526(V *E, V p_3611) {
if ((((fabsf((num(idx(p_3611, 0)) - (num(idx(get(E[0].o->v[0], W[44], &C[2015]), 0)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[72], &C[2016])) * num(E[1].o->v[0])))) && ((fabsf((num(idx(p_3611, 1)) - (num(js_add(idx(get(E[0].o->v[0], W[44], &C[2017]), 1), 0.05f)) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[72], &C[2018])) * num(E[1].o->v[0])))))) { return js_call(E[2].o->v[0], 0, nullptr); }
{ V l_3724 = E[3].o->v[0]; if (l_3724.t != T_OBJ || l_3724.o->kind != K_ARR) js_bad("for of"); else for (int i_3725 = 0; i_3725 < l_3724.o->n; i_3725++) { V w_3613 = l_3724.o->v[i_3725]; (void)w_3613; { if ((((fabsf((num(idx(p_3611, 0)) - num(get(w_3613, W[275], &C[2019])))) < ((num(get(w_3613, W[85], &C[2020])) / (float)(2)) + (float)(6)))) && ((fabsf((num(idx(p_3611, 1)) - num(get(w_3613, W[79], &C[2021])))) < (float)(22))))) { bset(E[4].o, get(w_3613, W[833], &C[2022]));
bset(E[5].o, val(0));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; } } } }
if (((hyp(num(idx(p_3611, 0)), (num(idx(p_3611, 1)) - (num(get(E[0].o->v[0], W[61], &C[2023])) * num(E[1].o->v[0])))) < (num(get(E[0].o->v[0], W[60], &C[2024])) * num(E[1].o->v[0]))))) { if (tru(E[7].o->v[0])) { V x_3614 = idx(p_3611, 0); (void)x_3614;
V i_3615 = E[8].o->v[0]; (void)i_3615;
while ((((num(x_3614) > ((((num(idx(E[7].o->v[0], i_3615)) / (float)(2)) * num(get(E[0].o->v[0], W[54], &C[2025]))) + (num(get(E[0].o->v[0], W[57], &C[2026])) / (float)(2))) * num(E[1].o->v[0])))) && ((num(i_3615) < num(E[9].o->v[0]))))) { x_3614 = val((num(x_3614) - num(js_call(E[10].o->v[0], 1, Vs({ i_3615 })))));
(void)({ float t_3727 = num(i_3615); i_3615 = val((t_3727 + 1)); t_3727; }); }
while ((((num(x_3614) < ((-(((num(idx(E[7].o->v[0], i_3615)) / (float)(2)) * num(get(E[0].o->v[0], W[54], &C[2027]))) + (num(get(E[0].o->v[0], W[57], &C[2028])) / (float)(2)))) * num(E[1].o->v[0])))) && ((num(i_3615) > (float)(0))))) { (void)({ float t_3728 = num(i_3615); i_3615 = val((t_3728 + -1)); t_3728; });
x_3614 = js_add(x_3614, js_call(E[10].o->v[0], 1, Vs({ i_3615 }))); }
(void)js_call(E[11].o->v[0], 1, Vs({ i_3615 })); }
return UNDEF; }
if (((((tru(js_call(E[12].o->v[0], 0, nullptr)) && (!eq(E[4].o->v[0], S(W[23])))) && ((fabsf((num(idx(p_3611, 0)) - (num(get(E[0].o->v[0], W[65], &C[2029])) * num(E[1].o->v[0])))) < (0.16f * num(E[1].o->v[0]))))) && ((num(idx(p_3611, 1)) > ((num(idx(get(E[0].o->v[0], W[66], &C[2030]), 0)) - 0.12f) * num(E[1].o->v[0]))))) && ((num(idx(p_3611, 1)) < (num(js_add(idx(get(E[0].o->v[0], W[66], &C[2031]), 1), 0.12f)) * num(E[1].o->v[0])))))) { if (!tru(js_call(E[13].o->v[0], 0, nullptr))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[635], M_none, 4, Vs({ get(E[16].o->v[0], W[767], &C[2032]), get(js_call(E[17].o->v[0], 0, nullptr), W[309], &C[2033]), E[4].o->v[0], N((rnd((num(js_call(E[18].o->v[0], 1, Vs({ N((((num(idx(get(E[0].o->v[0], W[66], &C[2034]), 1)) * num(E[1].o->v[0])) - num(idx(p_3611, 1))) / num(E[19].o->v[0]))) }))) * (float)(50))) / (float)(50))) })) }));
(void)js_call(E[6].o->v[0], 0, nullptr);
return UNDEF; }
V i_3616 = js_add(idx(idx(get(E[16].o->v[0], W[767], &C[2035]), get(js_call(E[17].o->v[0], 0, nullptr), W[309], &C[2036])), js_call(E[20].o->v[0], 0, nullptr)), rnd(((num(idx(p_3611, 1)) - ((num(js_add(idx(get(E[0].o->v[0], W[66], &C[2037]), 0), idx(get(E[0].o->v[0], W[66], &C[2038]), 1))) / (float)(2)) * num(E[1].o->v[0]))) / num(E[21].o->v[0])))); (void)i_3616;
if ((((num(i_3616) >= (float)(0))) && ((num(i_3616) < js_len(js_call(E[22].o->v[0], 0, nullptr)))))) { (void)js_call(E[14].o->v[0], 1, Vs({ js_mcall(E[15].o->v[0], W[635], M_none, 4, Vs({ get(E[16].o->v[0], W[767], &C[2039]), get(js_call(E[17].o->v[0], 0, nullptr), W[309], &C[2040]), E[4].o->v[0], i_3616 })) }));
(void)js_call(E[6].o->v[0], 0, nullptr); }
return UNDEF; }
if ((eq(get(js_call(E[23].o->v[0], 0, nullptr), W[309], &C[2041]), S(W[43])))) { (void)js_call(E[24].o->v[0], 1, Vs({ js_call(E[25].o->v[0], 1, Vs({ E[26].o->v[0] })) }));
return UNDEF; }
V m_3612 = idx(js_arr(Vs({ S(W[675]), S(W[106]), S(W[689]) }), 3), floorf((js_random() * (float)(3)))); (void)m_3612;
(void)js_mcall(E[16].o->v[0], W[781], M_none, 2, Vs({ js_mcall(E[27].o->v[0], W[751], M_none, 1, Vs({ m_3612 })), js_fn(w527, Vs({ O(E[28].o) }), 1) }));
return UNDEF;
}
static V w526(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b526(E, (n > 0 ? A[0] : UNDEF))); }
/* key, avatar-round.js:72 */
static V b528(V *E, V k_3617) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if (((eq(k_3617, S(W[961]))) || (eq(k_3617, S(W[962]))))) { return js_call(E[1].o->v[0], 1, Vs({ js_add(((eq(E[2].o->v[0], NUL_())) ? E[3].o->v[0] : E[2].o->v[0]), (float)(((eq(k_3617, S(W[962]))) ? 1 : (-1)))) })); }
int w_3618 = ((eq(k_3617, S(W[963]))) ? 1 : (-1)); (void)w_3618;
if ((eq(E[4].o->v[0], S(W[23])))) { V ok_3619 = js_call(E[5].o->v[0], 1, Vs({ N((float)(w_3618)) })); (void)ok_3619;
if (!tru(ok_3619)) { return UNDEF; }
if ((eq(get(js_call(E[6].o->v[0], 0, nullptr), W[309], &C[2042]), S(W[43])))) { return js_call(E[7].o->v[0], 1, Vs({ N((float)(w_3618)) })); }
bset(E[8].o, js_objlit(KT[340], Vs({ N((float)(w_3618)), js_mcall(E[9].o->v[0], W[819], M_none, 2, Vs({ E[10].o->v[0], ok_3619 })) }), 2));
bset(E[11].o, val((-w_3618)));
bset(E[12].o, js_objlit(KT[341], Vs({ N((float)(w_3618)), N(((float)((-w_3618)) * num(js_call(E[13].o->v[0], 0, nullptr)))) }), 2)); } else { if (tru(js_call(E[14].o->v[0], 0, nullptr))) { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[635], M_none, 4, Vs({ get(E[10].o->v[0], W[767], &C[2043]), get(js_call(E[17].o->v[0], 0, nullptr), W[309], &C[2044]), E[4].o->v[0], js_call(E[18].o->v[0], 3, Vs({ js_add(idx(idx(get(E[10].o->v[0], W[767], &C[2045]), get(js_call(E[17].o->v[0], 0, nullptr), W[309], &C[2046])), js_call(E[19].o->v[0], 0, nullptr)), (float)(w_3618)), N((float)(0)), N((js_len(js_call(E[20].o->v[0], 0, nullptr)) - (float)(1))) })) })) })); } else { (void)js_call(E[15].o->v[0], 1, Vs({ js_mcall(E[16].o->v[0], W[635], M_none, 4, Vs({ get(E[10].o->v[0], W[767], &C[2047]), get(js_call(E[17].o->v[0], 0, nullptr), W[309], &C[2048]), E[4].o->v[0], js_call(E[18].o->v[0], 1, Vs({ N((num(idx(idx(get(E[10].o->v[0], W[767], &C[2049]), get(js_call(E[17].o->v[0], 0, nullptr), W[309], &C[2050])), E[4].o->v[0])) - ((float)(w_3618) * 0.06f))) })) })) })); } }
(void)js_call(E[21].o->v[0], 0, nullptr);
return UNDEF;
}
static V w528(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b528(E, (n > 0 ? A[0] : UNDEF))); }
/* text, avatar-round.js:75 */
static V b529(V *E, V t_3620, V x_3621, V y_3622, V px_3623, V weight_3624, V c_3625, V a_3626) {
if (a_3626.t == T_UNDEF) a_3626 = N((float)(1)); set(E[0].o->v[0], W[225], a_3626, &C[2051]);
set(E[0].o->v[0], W[231], js_add(js_add(js_add(js_add(weight_3624, S(W[964])), px_3623), S(W[952])), E[1].o->v[0]), &C[2052]);
set(E[0].o->v[0], W[237], S(W[243]), &C[2053]);
set(E[0].o->v[0], W[239], S(W[238]), &C[2054]);
set(E[0].o->v[0], W[213], c_3625, &C[2055]);
(void)js_mcall(E[0].o->v[0], W[240], M_fillText, 3, Vs({ t_3620, x_3621, y_3622 }));
set(E[0].o->v[0], W[225], val(1), &C[2056]);
return UNDEF;
}
static V w529(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b529(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF), (n > 3 ? A[3] : UNDEF), (n > 4 ? A[4] : UNDEF), (n > 5 ? A[5] : UNDEF), (n > 6 ? A[6] : UNDEF))); }
/* where, avatar-round.js:77 */
static V b532(V *E) {
V held_3630 = ({ auto t_3729 = ({ auto t_3730 = E[0].o->v[0]; tru(t_3730) ? get(E[0].o->v[0], W[769], &C[2057]) : t_3730; }); tru(t_3729) ? t_3729 : get(E[1].o->v[0], W[674], &C[2058]); }); (void)held_3630;
V all_3631 = ({ auto t_3731 = ({ auto t_3732 = held_3630; tru(t_3732) ? t_3732 : B((num(E[2].o->v[0]) > (float)(0))); }); tru(t_3731) ? t_3731 : B(eq(idx(get(js_call(E[3].o->v[0], 0, nullptr), W[458], &C[2059]), 0), S(W[455]))); }); (void)all_3631;
if (tru(all_3631)) { V tools_3633 = ({ auto t_3733 = ({ auto t_3734 = js_call(E[4].o->v[0], 0, nullptr); tru(t_3734) ? B((!tru(held_3630))) : t_3734; }); tru(t_3733) ? B((!((num(E[2].o->v[0]) > (float)(0))))) : t_3733; }); (void)tools_3633;
bool who_3634 = ((eq(get(js_call(E[3].o->v[0], 0, nullptr), W[309], &C[2060]), S(W[40]))) && !tru(held_3630)); (void)who_3634;
float r_3635 = ((tru(tools_3633) ? 0.64f : ((who_3634) ? 0.74f : 0.86f)) * num(E[5].o->v[0])); (void)r_3635;
return js_mcall(E[6].o->v[0], W[935], M_none, 6, Vs({ E[1].o->v[0], js_arr(Vs({ S(W[455]) }), 1), N(r_3635), E[5].o->v[0], js_add(E[5].o->v[0], ((tru(tools_3633) ? (-0.03f) : ((who_3634) ? 0.04f : (-0.05f))) * num(E[5].o->v[0]))), N((float)((tru(held_3630) ? 0 : 1))) })); }
V c_3632 = js_mcall(E[6].o->v[0], W[935], M_none, 5, Vs({ E[1].o->v[0], get(js_call(E[3].o->v[0], 0, nullptr), W[458], &C[2061]), E[5].o->v[0], E[5].o->v[0], N((num(E[5].o->v[0]) - (0.04f * num(E[5].o->v[0])))) })); (void)c_3632;
if ((!eq(E[7].o->v[0], S(W[23])))) { ({ V t_3735 = c_3632;  auto t_3737 = (num(get(t_3735, W[79], &C[2062])) - (0.1f * num(E[5].o->v[0]))); set(t_3735, W[79], val(t_3737), &C[2062]); (void)0; }); }
return c_3632;
return UNDEF;
}
static V w532(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b532(E)); }
/* step, avatar-round.js:81 */
static V b533(V *E, V dt_3636) {
set(E[0].o->v[0], W[800], val(eq(get(js_call(E[1].o->v[0], 0, nullptr), W[309], &C[2063]), S(W[341]))), &C[2064]);
dt_3636 = val(mn(0.05f, num(dt_3636)));
bset(E[2].o, js_add(E[2].o->v[0], (num(dt_3636) * (float)(1000))));
bset(E[3].o, js_add(E[3].o->v[0], dt_3636));
bset(E[4].o, val(mx((float)(0), (num(E[4].o->v[0]) - num(dt_3636)))));
bset(E[5].o, val(mx((float)(0), (num(E[5].o->v[0]) - (num(dt_3636) * 1.6f)))));
if (((((tru(E[6].o->v[0]) && !tru(get(E[6].o->v[0], W[955], &C[2065]))) && !tru(get(E[6].o->v[0], W[769], &C[2066]))) && (((num(E[2].o->v[0]) - num(get(E[6].o->v[0], W[201], &C[2067]))) > num(get(E[7].o->v[0], W[68], &C[2068]))))) && ((num(idx(get(E[6].o->v[0], W[654], &C[2069]), 1)) < (num(get(E[7].o->v[0], W[69], &C[2070])) * num(E[8].o->v[0])))))) { set(E[6].o->v[0], W[769], val(true), &C[2071]);
(void)js_mcall(E[0].o->v[0], W[792], M_none, 1, Vs({ js_call(E[9].o->v[0], 1, Vs({ get(E[6].o->v[0], W[953], &C[2072]) })) }));
(void)js_mcall(E[0].o->v[0], W[793], M_none, 1, Vs({ js_call(E[9].o->v[0], 1, Vs({ get(E[6].o->v[0], W[953], &C[2073]) })) }));
if (tru(get(js_global("navigator"), W[965], &C[2074]))) { { (void)js_mcall(js_global("navigator"), W[965], M_none, 1, Vs({ N((float)(8)) })); } } }
if ((!eq(E[10].o->v[0], NUL_()))) { V n_3639 = js_add(js_add(E[11].o->v[0], ((num(E[10].o->v[0]) - num(E[11].o->v[0])) * mn((float)(1), (num(dt_3636) * (float)(11))))), (sgn((num(E[10].o->v[0]) - num(E[11].o->v[0]))) * mn(fabsf((num(E[10].o->v[0]) - num(E[11].o->v[0]))), (num(dt_3636) * 0.6f)))); (void)n_3639;
if (((fabsf((num(E[10].o->v[0]) - num(n_3639))) < 0.01f))) { V i_3640 = E[10].o->v[0]; (void)i_3640;
bset(E[10].o, NUL_());
(void)js_call(E[12].o->v[0], 1, Vs({ i_3640 })); } else { (void)js_call(E[12].o->v[0], 1, Vs({ n_3639 })); } }
if (tru(E[13].o->v[0])) { bset(E[14].o, js_add(E[14].o->v[0], (((num(get(E[13].o->v[0], W[960], &C[2075])) - num(E[14].o->v[0])) * mn((float)(1), (num(dt_3636) * (float)(15)))) + (sgn((num(get(E[13].o->v[0], W[960], &C[2076])) - num(E[14].o->v[0]))) * mn(fabsf((num(get(E[13].o->v[0], W[960], &C[2077])) - num(E[14].o->v[0]))), (num(dt_3636) * (float)(260)))))));
if (((fabsf((num(get(E[13].o->v[0], W[960], &C[2078])) - num(E[14].o->v[0]))) < (float)(3)))) { (void)js_call(E[15].o->v[0], 0, nullptr); } }
(void)js_mcall(E[0].o->v[0], W[161], M_none, 1, Vs({ dt_3636 }));
if (tru(E[16].o->v[0])) { (void)js_mcall(get(E[16].o->v[0], W[929], &C[2079]), W[161], M_none, 0, nullptr); }
(void)js_mcall(E[17].o->v[0], W[161], M_none, 3, Vs({ E[0].o->v[0], dt_3636, (tru(E[6].o->v[0]) ? E[18].o->v[0] : NUL_()) }));
if (tru(E[16].o->v[0])) { set(get(E[16].o->v[0], W[929], &C[2081]), W[882], get(E[0].o->v[0], W[882], &C[2080]), &C[2082]);
set(get(E[16].o->v[0], W[929], &C[2084]), W[103], get(E[0].o->v[0], W[103], &C[2083]), &C[2085]);
set(get(E[16].o->v[0], W[929], &C[2087]), W[195], get(E[0].o->v[0], W[195], &C[2086]), &C[2088]); }
V to_3637 = js_call(E[19].o->v[0], 0, nullptr); (void)to_3637;
float k_3638 = mn((float)(1), (num(dt_3636) * (float)((((((num(E[4].o->v[0]) > (float)(0))) || ((num(E[3].o->v[0]) > num(js_add(get(E[7].o->v[0], W[73], &C[2089]), 1.5f))))) || (!eq(idx(E[20].o->v[0], 0), get(E[0].o->v[0], W[767], &C[2090])))) ? 9 : 4)))); (void)k_3638;
if (!tru(E[21].o->v[0])) { bset(E[21].o, ({ V t_3738 = js_objlit(nullptr, nullptr, 0); js_assign(t_3738, to_3637); t_3738; })); } else { set(E[21].o->v[0], W[928], val(expf(num(js_call(E[22].o->v[0], 3, Vs({ N(logf(num(get(E[21].o->v[0], W[928], &C[2091])))), N(logf(num(get(to_3637, W[928], &C[2092])))), N(k_3638) }))))), &C[2093]);
set(E[21].o->v[0], W[275], js_call(E[22].o->v[0], 3, Vs({ get(E[21].o->v[0], W[275], &C[2094]), get(to_3637, W[275], &C[2095]), N(k_3638) })), &C[2096]);
set(E[21].o->v[0], W[79], js_call(E[22].o->v[0], 3, Vs({ get(E[21].o->v[0], W[79], &C[2097]), get(to_3637, W[79], &C[2098]), N(k_3638) })), &C[2099]); }
return UNDEF;
}
static V w533(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b533(E, (n > 0 ? A[0] : UNDEF))); }
/* half, avatar-round.js:96 */
static float b535(V *E, V i_3655, V big_3656) {
return (((num(idx(E[0].o->v[0], i_3655)) * num(js_call(E[1].o->v[0], 3, Vs({ get(E[2].o->v[0], W[55], &C[2111]), get(E[2].o->v[0], W[54], &C[2112]), big_3656 })))) / (float)(2)) * num(E[3].o->v[0]));
}
static V w535(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b535(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* big, avatar-round.js:96 */
static V b536(V *E, float i_3657) {
return js_call(E[0].o->v[0], 1, Vs({ N(((float)(1) - fabsf((i_3657 - num(E[1].o->v[0]))))) }));
}
static V w536(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b536(E, (n > 0 ? num(A[0]) : NAN))); }
/* put, avatar-round.js:96 */
static V b537(V *E, V i_3658, V x_3659) {
return js_call(E[0].o->v[0], 7, Vs({ get(idx(E[1].o->v[0], i_3658), W[457], &C[2113]), js_add(E[2].o->v[0], x_3659), js_add(js_add(E[2].o->v[0], (num(get(E[3].o->v[0], W[53], &C[2114])) * num(E[2].o->v[0]))), num(E[4])), N((num(js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[55], &C[2115]), get(E[3].o->v[0], W[54], &C[2116]), js_call(E[6], 1, Vs({ i_3658 })) }))) * num(E[2].o->v[0]))), N((float)(600)), E[7].o->v[0], js_call(E[5].o->v[0], 3, Vs({ get(E[3].o->v[0], W[56], &C[2117]), N((float)(1)), js_call(E[6], 1, Vs({ i_3658 })) })) }));
}
static V w537(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b537(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:102 */
static V b538(V *E, V n_3682) {
return js_objlit(KT[343], Vs({ n_3682, ({ auto t_3742 = ({ auto t_3743 = B(eq(n_3682, S(W[30]))); tru(t_3743) ? get(js_call(E[0].o->v[0], 0, nullptr), W[459], &C[2131]) : t_3743; }); tru(t_3742) ? t_3742 : idx(get(E[1].o->v[0], W[627], &C[2132]), n_3682); }) }), 2);
}
static V w538(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b538(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:102 */
static V b539(V *E, V l_3683) {
return js_add(get(js_mcall(E[0].o->v[0], W[232], M_measureText, 1, Vs({ get(l_3683, W[201], &C[2135]) })), W[233], &C[2136]), (0.12f * num(E[1].o->v[0])));
}
static V w539(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b539(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:102 */
static V b540(V s_3684, V v_3685) {
return js_add(s_3684, v_3685);
}
static V w540(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b540((n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:102 */
static V b541(V *E, float v_3686, V i_3687) {
setidx(E[0], i_3687, val((v_3686 * num(E[1]))));
return UNDEF;
}
static V w541(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b541(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:103 */
static V b542(V *E, V l_3688, V i_3689) {
V mid_3690 = js_add(E[0].o->v[0], (num(idx(E[1], i_3689)) / (float)(2))); (void)mid_3690;
bool on_3691 = eq(get(l_3688, W[833], &C[2138]), E[2].o->v[0]); (void)on_3691;
if ((on_3691)) { (void)js_mcall(E[3].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[235], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[63], &C[2139])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3689), N((num(get(E[6].o->v[0], W[63], &C[2140])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[63], &C[2141])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[213], S(W[967]), &C[2142]);
(void)js_mcall(E[3].o->v[0], W[165], M_fill, 0, nullptr); } else { (void)js_mcall(E[3].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[3].o->v[0], W[235], M_roundRect, 5, Vs({ js_add(E[4].o->v[0], E[0].o->v[0]), N((num(js_add(E[4].o->v[0], num(E[5]))) - ((num(get(E[6].o->v[0], W[63], &C[2143])) / (float)(2)) * num(E[4].o->v[0])))), idx(E[1], i_3689), N((num(get(E[6].o->v[0], W[63], &C[2144])) * num(E[4].o->v[0]))), N(((num(get(E[6].o->v[0], W[63], &C[2145])) / (float)(2)) * num(E[4].o->v[0]))) }));
set(E[3].o->v[0], W[213], S(W[966]), &C[2146]);
(void)js_mcall(E[3].o->v[0], W[165], M_fill, 0, nullptr); }
(void)js_call(E[7].o->v[0], 6, Vs({ get(l_3688, W[201], &C[2147]), js_add(E[4].o->v[0], mid_3690), js_add(js_add(E[4].o->v[0], num(E[5])), (0.003f * num(E[4].o->v[0]))), N((num(E[8]) * num(E[9]))), N((float)(600)), ((on_3691) ? E[10].o->v[0] : E[11].o->v[0]) }));
(void)js_mcall(E[12].o->v[0], W[219], M_push, 1, Vs({ js_objlit(KT[344], Vs({ get(l_3688, W[833], &C[2148]), mid_3690, N(num(E[5])), idx(E[1], i_3689) }), 4) }));
bset(E[0].o, js_add(E[0].o->v[0], js_add(idx(E[1], i_3689), ((0.015f * num(E[4].o->v[0])) * num(E[9])))));
return UNDEF;
}
static V w542(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b542(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* paint, avatar-round.js:90 */
static V b534(V *E, V ctx_3641) {
if (!tru(E[0].o->v[0])) { (void)js_call(E[1].o->v[0], 1, Vs({ N((float)(0)) })); }
bset(E[2].o, ctx_3641);
(void)js_mcall(E[2].o->v[0], W[208], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_arc, 5, Vs({ E[3].o->v[0], E[3].o->v[0], E[3].o->v[0], N((float)(0)), N((float)(7)) }));
(void)js_mcall(E[2].o->v[0], W[224], M_clip, 0, nullptr);
set(E[2].o->v[0], W[213], E[4].o->v[0], &C[2100]);
(void)js_mcall(E[2].o->v[0], W[226], M_fillRect, 4, Vs({ N((float)(0)), N((float)(0)), N(((float)(2) * num(E[3].o->v[0]))), N(((float)(2) * num(E[3].o->v[0]))) }));
if (!tru(E[5].o->v[0])) { (void)js_call(E[6].o->v[0], 0, nullptr); }
V c_3642 = E[0].o->v[0]; (void)c_3642;
bool moves_3643 = eq(get(js_call(E[7].o->v[0], 0, nullptr), W[309], &C[2101]), S(W[43])); (void)moves_3643;
if (((tru(E[8].o->v[0]) && tru(js_call(E[9].o->v[0], 0, nullptr))) && tru(E[10].o->v[0]))) { (void)js_mcall(E[11].o->v[0], W[252], M_none, 3, Vs({ E[2].o->v[0], E[12].o->v[0], ({ V t_3739 = js_objlit(nullptr, nullptr, 0); js_assign(t_3739, c_3642); js_put(t_3739, W[79], js_add(get(c_3642, W[79], &C[2102]), E[8].o->v[0])); t_3739; }) }));
(void)js_mcall(E[11].o->v[0], W[252], M_none, 3, Vs({ E[2].o->v[0], get(E[10].o->v[0], W[929], &C[2103]), ({ V t_3740 = js_objlit(nullptr, nullptr, 0); js_assign(t_3740, c_3642); js_put(t_3740, W[79], N((num(js_add(get(c_3642, W[79], &C[2104]), E[8].o->v[0])) - (sgn(num(E[8].o->v[0])) * num(js_call(E[13].o->v[0], 0, nullptr)))))); t_3740; }) })); } else { (void)js_mcall(E[11].o->v[0], W[252], M_none, 4, Vs({ E[2].o->v[0], E[12].o->v[0], c_3642, (((tru(E[8].o->v[0]) && tru(E[10].o->v[0])) && !(moves_3643)) ? js_objlit(KT[342], Vs({ get(js_call(E[14].o->v[0], 0, nullptr), W[309], &C[2105]), get(E[10].o->v[0], W[929], &C[2106]), E[8].o->v[0], js_call(E[13].o->v[0], 0, nullptr) }), 4) : NUL_()) })); }
V a_3644 = (((num(E[15].o->v[0]) > (float)(0))) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(get(E[17].o->v[0], W[73], &C[2107])) - num(E[15].o->v[0])) * (float)(5)))) })) : (((moves_3643) && !tru(E[18].o->v[0])) ? js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - ((num(E[19].o->v[0]) - 1.6f) * 2.5f))) })) : N((float)(1)))); (void)a_3644;
float fade_3645 = (num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf(num(E[8].o->v[0])) / (0.7f * num(E[3].o->v[0]))))) }))) * num(js_call(E[16].o->v[0], 1, Vs({ N(((float)(1) - (fabsf((num(E[20].o->v[0]) - num(E[21].o->v[0]))) * 2.4f))) })))); (void)fade_3645;
float up_3646 = (((-((float)(1) - num(a_3644))) * 0.36f) * num(E[3].o->v[0])); (void)up_3646;
if (((num(a_3644) > (float)(0)))) { (void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_arc, 5, Vs({ E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[61], &C[2108])) * num(E[3].o->v[0]))), up_3646), N((num(get(E[17].o->v[0], W[60], &C[2109])) * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[213], E[22].o->v[0], &C[2110]);
(void)js_mcall(E[2].o->v[0], W[165], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[208], M_save, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[224], M_clip, 0, nullptr);
V b_3647 = js_call(E[16].o->v[0], 3, Vs({ N(floorf(num(E[20].o->v[0]))), N((float)(0)), N((num(E[23].o->v[0]) - (float)(1))) })); (void)b_3647;
float f_3648 = (num(E[20].o->v[0]) - num(b_3647)); (void)f_3648;
V half_3649 = js_fn(w535, Vs({ O(E[5].o), O(E[24].o), O(E[17].o), O(E[3].o) }), 4); (void)half_3649;
V big_3650 = js_fn(w536, Vs({ O(E[16].o), O(E[20].o) }), 2); (void)big_3650;
V put_3651 = js_fn(w537, Vs({ O(E[25].o), O(E[26].o), O(E[3].o), O(E[17].o), val(up_3646), O(E[24].o), big_3650, O(E[4].o) }), 8); (void)put_3651;
float gap_3652 = (num(get(E[17].o->v[0], W[57], &C[2118])) * num(E[3].o->v[0])); (void)gap_3652;
V d_3653 = js_add(js_add(js_call(half_3649, 2, Vs({ b_3647, js_call(big_3650, 1, Vs({ b_3647 })) })), js_call(half_3649, 2, Vs({ js_add(b_3647, (float)(1)), js_call(big_3650, 1, Vs({ js_add(b_3647, (float)(1)) })) }))), gap_3652); (void)d_3653;
V x_3654 = val(((-f_3648) * num(d_3653))); (void)x_3654;
(void)js_call(put_3651, 2, Vs({ b_3647, x_3654 }));
{ float i_3660 = (num(b_3647) - (float)(1)); (void)i_3660; for (; (((i_3660 >= (float)(0))) && ((num(x_3654) > (-num(E[3].o->v[0]))))); ({ float u_ = i_3660; i_3660 += -1; u_; })) { x_3654 = val((num(x_3654) - num(js_add(js_add(js_call(half_3649, 2, Vs({ N((i_3660 + (float)(1))), js_call(big_3650, 1, Vs({ N((i_3660 + (float)(1))) })) })), js_call(half_3649, 2, Vs({ N(i_3660), js_call(big_3650, 1, Vs({ N(i_3660) })) }))), gap_3652))));
(void)js_call(put_3651, 2, Vs({ N(i_3660), x_3654 })); } }
x_3654 = val((((float)(1) - f_3648) * num(d_3653)));
(void)js_call(put_3651, 2, Vs({ js_add(b_3647, (float)(1)), x_3654 }));
{ V i_3661 = js_add(b_3647, (float)(2)); (void)i_3661; for (; (((num(i_3661) <= num(E[23].o->v[0]))) && ((num(x_3654) < num(E[3].o->v[0])))); ({ float t_3741 = num(i_3661); i_3661 = val((t_3741 + 1)); t_3741; })) { x_3654 = js_add(x_3654, js_add(js_add(js_call(half_3649, 2, Vs({ N((num(i_3661) - (float)(1))), js_call(big_3650, 1, Vs({ N((num(i_3661) - (float)(1))) })) })), js_call(half_3649, 2, Vs({ i_3661, js_call(big_3650, 1, Vs({ i_3661 })) }))), gap_3652));
(void)js_call(put_3651, 2, Vs({ i_3661, x_3654 })); } }
(void)js_mcall(E[2].o->v[0], W[217], M_restore, 0, nullptr);
(void)js_call(E[25].o->v[0], 7, Vs({ js_call(E[27].o->v[0], 0, nullptr), E[3].o->v[0], js_add(js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[58], &C[2119])) * num(E[3].o->v[0]))), up_3646), N((num(get(E[17].o->v[0], W[59], &C[2120])) * num(E[3].o->v[0]))), N((float)(450)), E[4].o->v[0], N(fade_3645) })); }
{ V X_3662 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[44], &C[2121]), 0)) * num(E[3].o->v[0]))); (void)X_3662;
V Y_3663 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[44], &C[2122]), 1)) * num(E[3].o->v[0]))); (void)Y_3663;
float q_3664 = (num(get(E[17].o->v[0], W[70], &C[2123])) * num(E[3].o->v[0])); (void)q_3664;
float a0_3665 = ((-0.9f) + (6.283f * num(js_call(E[28].o->v[0], 1, Vs({ E[29].o->v[0] }))))); (void)a0_3665;
float a1_3666 = (a0_3665 + 5.1f); (void)a1_3666;
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[235], M_roundRect, 5, Vs({ N((num(X_3662) - (0.16f * num(E[3].o->v[0])))), N((num(Y_3663) - (0.115f * num(E[3].o->v[0])))), N((0.32f * num(E[3].o->v[0]))), N((0.33f * num(E[3].o->v[0]))), N((0.1f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[213], S(W[966]), &C[2124]);
(void)js_mcall(E[2].o->v[0], W[165], M_fill, 0, nullptr);
set(E[2].o->v[0], W[214], E[22].o->v[0], &C[2125]);
set(E[2].o->v[0], W[212], val((0.022f * num(E[3].o->v[0]))), &C[2126]);
set(E[2].o->v[0], W[211], S(W[209]), &C[2127]);
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_arc, 5, Vs({ X_3662, Y_3663, N(q_3664), N(a0_3665), N(a1_3666) }));
(void)js_mcall(E[2].o->v[0], W[216], M_stroke, 0, nullptr);
V ex_3667 = js_add(X_3662, (q_3664 * cosf(a1_3666))); (void)ex_3667;
V ey_3668 = js_add(Y_3663, (q_3664 * sinf(a1_3666))); (void)ey_3668;
float z_3669 = (0.62f * q_3664); (void)z_3669;
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[206], M_moveTo, 2, Vs({ js_add(ex_3667, (z_3669 * cosf((a1_3666 - 2.5f)))), js_add(ey_3668, (z_3669 * sinf((a1_3666 - 2.5f)))) }));
(void)js_mcall(E[2].o->v[0], W[221], M_lineTo, 2, Vs({ ex_3667, ey_3668 }));
(void)js_mcall(E[2].o->v[0], W[221], M_lineTo, 2, Vs({ js_add(ex_3667, (z_3669 * cosf((a1_3666 - 0.75f)))), js_add(ey_3668, (z_3669 * sinf((a1_3666 - 0.75f)))) }));
(void)js_mcall(E[2].o->v[0], W[216], M_stroke, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ get(E[30].o->v[0], W[44], &C[2128]), X_3662, js_add(Y_3663, (0.155f * num(E[3].o->v[0]))), N((num(get(E[17].o->v[0], W[71], &C[2129])) * num(E[3].o->v[0]))), N((float)(550)), E[22].o->v[0] })); }
bset(E[31].o, js_arr(nullptr, 0));
if ((tru(js_call(E[32].o->v[0], 0, nullptr)) && !((num(E[15].o->v[0]) > (float)(0))))) { V list_3670 = js_mcall(get(js_call(E[7].o->v[0], 0, nullptr), W[45], &C[2130]), W[245], M_map, 1, Vs({ js_fn(w538, Vs({ O(E[14].o), O(E[33].o) }), 2) })); (void)list_3670;
float px_3671 = (num(get(E[17].o->v[0], W[64], &C[2133])) * num(E[3].o->v[0])); (void)px_3671;
set(E[2].o->v[0], W[231], js_add(js_add(js_add(S(W[951]), px_3671), S(W[952])), E[34].o->v[0]), &C[2134]);
V w_3672 = js_mcall(list_3670, W[245], M_map, 1, Vs({ js_fn(w539, Vs({ O(E[2].o), O(E[3].o) }), 2) })); (void)w_3672;
V sum0_3673 = js_add(js_mcall(w_3672, W[884], M_reduce, 2, Vs({ js_fn(w540, nullptr, 0), N((float)(0)) })), ((0.015f * num(E[3].o->v[0])) * (js_len(list_3670) - (float)(1)))); (void)sum0_3673;
float fit_3674 = mn((float)(1), ((1.5f * num(E[3].o->v[0])) / num(sum0_3673))); (void)fit_3674;
float sum_3675 = (num(sum0_3673) * fit_3674); (void)sum_3675;
(void)js_mcall(w_3672, W[204], M_forEach, 1, Vs({ js_fn(w541, Vs({ w_3672, val(fit_3674) }), 2) }));
Obj *x_3676 = box(val(((-sum_3675) / (float)(2))));
float y_3677 = (num(get(E[17].o->v[0], W[62], &C[2137])) * num(E[3].o->v[0])); (void)y_3677;
(void)js_mcall(list_3670, W[204], M_forEach, 1, Vs({ js_fn(w542, Vs({ O(x_3676), w_3672, O(E[35].o), O(E[2].o), O(E[3].o), val(y_3677), O(E[17].o), O(E[25].o), val(px_3671), val(fit_3674), O(E[4].o), O(E[22].o), O(E[31].o) }), 13) }));
V X_3678 = js_add(E[3].o->v[0], (num(get(E[17].o->v[0], W[65], &C[2149])) * num(E[3].o->v[0]))); (void)X_3678;
V y0_3679 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[66], &C[2150]), 0)) * num(E[3].o->v[0]))); (void)y0_3679;
V y1_3680 = js_add(E[3].o->v[0], (num(idx(get(E[17].o->v[0], W[66], &C[2151]), 1)) * num(E[3].o->v[0]))); (void)y1_3680;
float px1_3681 = (0.066f * num(E[3].o->v[0])); (void)px1_3681;
if (tru(js_call(E[36].o->v[0], 0, nullptr))) { V C_3692 = js_call(E[37].o->v[0], 0, nullptr); (void)C_3692;
V n_3693 = js_add(idx(idx(get(E[12].o->v[0], W[767], &C[2152]), get(js_call(E[14].o->v[0], 0, nullptr), W[309], &C[2153])), js_call(E[38].o->v[0], 0, nullptr)), E[39].o->v[0]); (void)n_3693;
float y_3694 = (num(js_add(y0_3679, y1_3680)) / (float)(2)); (void)y_3694;
{ int i_3695 = 0; (void)i_3695; for (; (((float)(i_3695) < js_len(C_3692))); i_3695++) { float d_3696 = (((float)(i_3695) - num(n_3693)) * num(E[40].o->v[0])); (void)d_3696;
if (((fabsf(d_3696) > (2.4f * num(E[40].o->v[0]))))) { continue; }
float k_3697 = expf(((-powr(((float)(i_3695) - num(n_3693)), (float)(2))) * 1.2f)); (void)k_3697;
float r_3698 = ((0.066f + (0.04f * k_3697)) * num(E[3].o->v[0])); (void)r_3698;
set(E[2].o->v[0], W[225], js_call(E[16].o->v[0], 1, Vs({ N((2.4f - fabsf(((float)(i_3695) - num(n_3693))))) })), &C[2154]);
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_arc, 5, Vs({ X_3678, N((y_3694 + d_3696)), N((r_3698 + (0.014f * num(E[3].o->v[0])))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[213], E[4].o->v[0], &C[2155]);
(void)js_mcall(E[2].o->v[0], W[165], M_fill, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_arc, 5, Vs({ X_3678, N((y_3694 + d_3696)), N(r_3698), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[213], ({ auto t_3744 = idx(C_3692, i_3695); tru(t_3744) ? t_3744 : js_mcall(E[33].o->v[0], W[631], M_none, 3, Vs({ get(E[12].o->v[0], W[767], &C[2156]), get(js_call(E[14].o->v[0], 0, nullptr), W[309], &C[2157]), E[35].o->v[0] })); }), &C[2158]);
(void)js_mcall(E[2].o->v[0], W[165], M_fill, 0, nullptr);
set(E[2].o->v[0], W[225], val(1), &C[2159]); } } } else { if ((!eq(E[35].o->v[0], S(W[23])))) { V v_3699 = idx(idx(get(E[12].o->v[0], W[767], &C[2160]), get(js_call(E[14].o->v[0], 0, nullptr), W[309], &C[2161])), E[35].o->v[0]); (void)v_3699;
V t_3745 = idx(get(E[33].o->v[0], W[628], &C[2162]), E[35].o->v[0]); V e0_3700 = idx(t_3745, 0); (void)e0_3700; V e1_3701 = idx(t_3745, 1); (void)e1_3701;
float y_3702 = (num(y1_3680) - ((num(y1_3680) - num(y0_3679)) * num(v_3699))); (void)y_3702;
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[235], M_roundRect, 5, Vs({ N((num(X_3678) - (0.13f * num(E[3].o->v[0])))), N((num(y0_3679) - (0.19f * num(E[3].o->v[0])))), N((0.26f * num(E[3].o->v[0]))), N(((num(y1_3680) - num(y0_3679)) + (0.38f * num(E[3].o->v[0])))), N((0.12f * num(E[3].o->v[0]))) }));
set(E[2].o->v[0], W[213], S(W[968]), &C[2163]);
(void)js_mcall(E[2].o->v[0], W[165], M_fill, 0, nullptr);
set(E[2].o->v[0], W[211], S(W[209]), &C[2164]);
set(E[2].o->v[0], W[212], val((0.028f * num(E[3].o->v[0]))), &C[2165]);
set(E[2].o->v[0], W[214], S(W[969]), &C[2166]);
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[206], M_moveTo, 2, Vs({ X_3678, y0_3679 }));
(void)js_mcall(E[2].o->v[0], W[221], M_lineTo, 2, Vs({ X_3678, y1_3680 }));
(void)js_mcall(E[2].o->v[0], W[216], M_stroke, 0, nullptr);
set(E[2].o->v[0], W[214], E[22].o->v[0], &C[2167]);
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[206], M_moveTo, 2, Vs({ X_3678, y1_3680 }));
(void)js_mcall(E[2].o->v[0], W[221], M_lineTo, 2, Vs({ X_3678, N(y_3702) }));
(void)js_mcall(E[2].o->v[0], W[216], M_stroke, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_arc, 5, Vs({ X_3678, N(y_3702), N((0.066f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[213], E[22].o->v[0], &C[2168]);
(void)js_mcall(E[2].o->v[0], W[165], M_fill, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ e1_3701, X_3678, N((num(y0_3679) - (0.125f * num(E[3].o->v[0])))), N(px1_3681), N((float)(500)), E[22].o->v[0] }));
(void)js_call(E[25].o->v[0], 6, Vs({ e0_3700, X_3678, js_add(y1_3680, (0.125f * num(E[3].o->v[0]))), N(px1_3681), N((float)(500)), E[22].o->v[0] })); } } }
if ((!eq(get(E[41].o->v[0], W[267], &C[2169]), B(false)))) { (void)js_mcall(E[2].o->v[0], W[205], M_beginPath, 0, nullptr);
(void)js_mcall(E[2].o->v[0], W[207], M_arc, 5, Vs({ E[3].o->v[0], js_add(E[3].o->v[0], (2.62f * num(E[3].o->v[0]))), N((1.82f * num(E[3].o->v[0]))), N((float)(0)), N((float)(7)) }));
set(E[2].o->v[0], W[213], E[22].o->v[0], &C[2170]);
(void)js_mcall(E[2].o->v[0], W[165], M_fill, 0, nullptr);
(void)js_call(E[25].o->v[0], 6, Vs({ ({ auto t_3746 = get(E[41].o->v[0], W[207], &C[2171]); tru(t_3746) ? t_3746 : S(W[970]); }), E[3].o->v[0], js_add(E[3].o->v[0], (0.9f * num(E[3].o->v[0]))), N((0.076f * num(E[3].o->v[0]))), N((float)(600)), E[4].o->v[0] })); }
(void)js_mcall(E[2].o->v[0], W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w534(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b534(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static bool b493(V *E, V m_3559) {
return (eq(get(m_3559, W[650], &C[2187]), E[0]));
}
static V w493(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b493(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:9 */
static V b492(V *E, V n_3558) {
return js_mcall(get(E[0].o->v[0], W[750], &C[2186]), W[250], M_filter, 1, Vs({ js_fn(w493, Vs({ n_3558 }), 1) }));
}
static V w492(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b492(E, (n > 0 ? A[0] : UNDEF))); }
/* stop, avatar-round.js:11 */
static V b494(V *E) {
return idx(E[0].o->v[0], E[1].o->v[0]);
}
static V w494(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b494(E)); }
/* part, avatar-round.js:11 */
static V b495(V *E) {
return idx(get(E[0].o->v[0], W[625], &C[2192]), (num(E[1].o->v[0]) - (float)(1)));
}
static V w495(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b495(E)); }
/* isPart, avatar-round.js:11 */
static bool b496(V *E) {
return (((num(E[0].o->v[0]) > (float)(0))) && ((num(E[0].o->v[0]) <= js_len(get(E[1].o->v[0], W[625], &C[2193])))));
}
static V w496(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b496(E)); }
/* tell, avatar-round.js:11 */
static V b497(V *E) {
return ({ auto t_3756 = get(E[0].o->v[0], W[635], &C[2194]); tru(t_3756) ? js_mcall(E[0].o->v[0], W[635], M_none, 1, Vs({ E[1].o->v[0] })) : t_3756; });
}
static V w497(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b497(E)); }
/* moveOf, avatar-round.js:15 */
static V b498(V *E, float i_3560) {
return (((i_3560 >= js_len(E[0]))) ? js_mcall(E[1].o->v[0], W[752], M_none, 1, Vs({ N(((i_3560 - js_len(E[0])) + (float)(1))) })) : idx(E[0], fmodf((i_3560 + js_len(E[0])), js_len(E[0]))));
}
static V w498(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b498(E, (n > 0 ? num(A[0]) : NAN))); }
/* fix, avatar-round.js:15 */
static float b499(V *E, float i_3561) {
return (((i_3561 < (float)(0))) ? (i_3561 + js_len(E[0])) : i_3561);
}
static V w499(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b499(E, (n > 0 ? num(A[0]) : NAN))); }
/* person, avatar-round.js:16 */
static V b500(V *E, float i_3562) {
while (((js_len(E[0].o->v[0]) <= i_3562))) { (void)js_mcall(E[0].o->v[0], W[219], M_push, 1, Vs({ js_mcall(E[1].o->v[0], W[44], M_none, 1, Vs({ N(((float)(1) + floorf((js_random() * (float)(999999))))) })) })); }
return idx(E[0].o->v[0], i_3562);
return UNDEF;
}
static V w500(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b500(E, (n > 0 ? num(A[0]) : NAN))); }
/* start, avatar-round.js:26 */
static V b505(V *E, V m_3570) {
(void)js_mcall(get(js_global("window"), W[943], &C[2195]), W[941], M_none, 2, Vs({ E[0].o->v[0], m_3570 }));
return UNDEF;
}
static V w505(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b505(E, (n > 0 ? A[0] : UNDEF))); }
/* next_, avatar-round.js:40 */
static float b514(V *E, V i_3581) {
return (num(js_add((((num(js_add(idx(E[0].o->v[0], i_3581), idx(E[0].o->v[0], js_add(i_3581, (float)(1))))) / (float)(2)) * num(js_add(get(E[1].o->v[0], W[54], &C[2196]), get(E[1].o->v[0], W[55], &C[2197])))) / (float)(2)), get(E[1].o->v[0], W[57], &C[2198]))) * num(E[2].o->v[0]));
}
static V w514(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b514(E, (n > 0 ? A[0] : UNDEF))); }
/* toBody, avatar-round.js:43 */
static V b515(V *E, V p_3582) {
return js_arr(Vs({ N(((num(js_add(idx(p_3582, 0), E[0].o->v[0])) - num(get(E[1].o->v[0], W[275], &C[2199]))) / num(get(E[1].o->v[0], W[928], &C[2200])))), N((((num(get(E[1].o->v[0], W[79], &C[2201])) - num(idx(p_3582, 1))) - num(E[0].o->v[0])) / num(get(E[1].o->v[0], W[928], &C[2202])))) }), 2);
}
static V w515(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b515(E, (n > 0 ? A[0] : UNDEF))); }
/* whole, avatar-round.js:44 */
static V b516(V *E) {
return idx(js_objlit(KT[346], Vs({ N((float)(1)), N((float)(1)) }), 2), get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[2203]));
}
static V w516(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b516(E)); }
/* WIDE, avatar-round.js:44 */
static float b517(V *E) {
return (1.55f * num(E[0].o->v[0]));
}
static V w517(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b517(E)); }
/* colors, avatar-round.js:44 */
static V b518(V *E) {
return js_mcall(E[0].o->v[0], W[630], M_none, 2, Vs({ js_call(E[1].o->v[0], 0, nullptr), E[2].o->v[0] }));
}
static V w518(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b518(E)); }
/* isColor, avatar-round.js:44 */
static bool b519(V *E) {
return ((eq(E[0].o->v[0], S(W[30]))) || (eq(E[0].o->v[0], S(W[31]))));
}
static V w519(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b519(E)); }
/* cKey, avatar-round.js:44 */
static V b520(V *E) {
return ((eq(E[0].o->v[0], S(W[31]))) ? S(W[201]) : S(W[306]));
}
static V w520(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b520(E)); }
/* aim, avatar-round.js:61 */
static V b525(V *E, V p_3609) {
float n_3610 = ({ auto t_3757 = ({ V t_3758 = ({ V t_3759 = js_arr(nullptr, 0); js_push_all(t_3759, p_3609); t_3759; }); js_hypot(t_3758.o->n, t_3758.o->v); }); tru(t_3757) ? t_3757 : (float)(1); }); (void)n_3610;
bset(E[0].o, js_arr(Vs({ N((num(idx(p_3609, 0)) / mx(n_3610, (num(E[1].o->v[0]) * 0.5f)))), N((num(idx(p_3609, 1)) / mx(n_3610, (num(E[1].o->v[0]) * 0.5f)))) }), 2));
return UNDEF;
}
static V w525(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b525(E, (n > 0 ? A[0] : UNDEF))); }
/* nth, avatar-round.js:76 */
static V b530(V *E, V t_3627, V i_3628, V n_3629) {
return js_add(js_add(js_add(js_add(js_add(js_add(t_3627, S(W[972])), js_add(i_3628, (float)(1))), S(W[964])), get(E[0].o->v[0], W[13], &C[2207])), S(W[964])), n_3629);
}
static V w530(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b530(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF), (n > 2 ? A[2] : UNDEF))); }
/* name, avatar-round.js:76 */
static V b531(V *E) {
return ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[2208]), S(W[40]))) ? (tru(E[1].o->v[0]) ? get(E[2].o->v[0], W[40], &C[2209]) : get(E[2].o->v[0], W[41], &C[2210])) : ((eq(get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[2211]), S(W[43]))) ? (((num(E[3].o->v[0]) < js_len(E[4]))) ? js_call(E[5], 3, Vs({ get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[457], &C[2212]), E[3].o->v[0], N(js_len(E[4])) })) : get(js_call(E[6].o->v[0], 1, Vs({ E[3].o->v[0] })), W[457], &C[2213])) : js_call(E[5], 3, Vs({ idx(get(js_call(E[7].o->v[0], 0, nullptr), W[310], &C[2214]), get(idx(get(E[8].o->v[0], W[767], &C[2215]), get(js_call(E[7].o->v[0], 0, nullptr), W[309], &C[2216])), W[305], &C[2217])), get(idx(get(E[8].o->v[0], W[767], &C[2218]), get(js_call(E[7].o->v[0], 0, nullptr), W[309], &C[2219])), W[305], &C[2220]), N(js_len(get(js_call(E[7].o->v[0], 0, nullptr), W[310], &C[2221]))) }))));
}
static V w531(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b531(E)); }
/* a function, avatar-round.js:111 */
static V b543(V *E) {
return get(E[0].o->v[0], W[767], &C[2222]);
return UNDEF;
}
static V w543(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b543(E)); }
/* a function, avatar-round.js:111 */
static V b544(V *E) {
return get(js_call(E[0].o->v[0], 0, nullptr), W[309], &C[2223]);
return UNDEF;
}
static V w544(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b544(E)); }
/* a function, avatar-round.js:111 */
static V b545(V *E) {
return E[0].o->v[0];
return UNDEF;
}
static V w545(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b545(E)); }
/* a function, avatar-round.js:111 */
static V b546(V *E) {
return get(js_call(E[0].o->v[0], 1, Vs({ E[1].o->v[0] })), W[309], &C[2224]);
return UNDEF;
}
static V w546(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b546(E)); }
/* a function, avatar-round.js:112 */
static V b547(V *E, V av_3703) {
(void)js_call(E[0].o->v[0], 0, nullptr);
(void)js_call(E[1].o->v[0], 1, Vs({ av_3703 }));
if ((!eq(get(js_call(E[2].o->v[0], 0, nullptr), W[309], &C[2225]), S(W[40])))) { bset(E[3].o, js_arr(Vs({ av_3703 }), 1)); }
(void)js_call(E[4].o->v[0], 0, nullptr);
return UNDEF;
}
static V w547(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b547(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:112 */
static bool b549(V *E, V s_3706) {
return (eq(get(s_3706, W[309], &C[2226]), E[0]));
}
static V w549(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b549(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:112 */
static V b548(V *E, V id_3704, V a_3705) {
(void)js_call(E[0].o->v[0], 0, nullptr);
bset(E[1].o, NUL_());
bset(E[2].o, js_mcall(E[3].o->v[0], W[950], M_findIndex, 1, Vs({ js_fn(w549, Vs({ id_3704 }), 1) })));
(void)js_call(E[4].o->v[0], 2, Vs({ E[2].o->v[0], a_3705 }));
return UNDEF;
}
static V w548(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b548(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, avatar-round.js:113 */
static bool b551(V *E, V m_3708) {
return (eq(get(m_3708, W[309], &C[2228]), E[0]));
}
static V w551(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b551(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:113 */
static V b550(V *E, V id_3707) {
(void)js_call(E[0].o->v[0], 0, nullptr);
if ((!eq(get(js_call(E[1].o->v[0], 0, nullptr), W[309], &C[2227]), S(W[43])))) { bset(E[2].o, val(({ auto t_3761 = (js_len(E[4].o->v[0]) - (float)(1)); bset(E[3].o, val(t_3761)); t_3761; })));
bset(E[5].o, NUL_());
bset(E[6].o, S(W[23])); }
(void)js_call(E[7].o->v[0], 1, Vs({ ((eq(S(js_typeof(id_3707)), S(W[647]))) ? N((num(js_add(js_len(E[8]), id_3707)) - (float)(1))) : js_mcall(E[8], W[950], M_findIndex, 1, Vs({ js_fn(w551, Vs({ id_3707 }), 1) }))) }));
return UNDEF;
}
static V w550(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b550(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:113 */
static V b552(V *E, V v_3709) {
set(E[0].o->v[0], W[130], v_3709, &C[2229]);
return UNDEF;
}
static V w552(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b552(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, avatar-round.js:113 */
static V b553(V *E) {
return js_arr(Vs({ get(js_call(E[0].o->v[0], 0, nullptr), W[457], &C[2230]), js_call(E[1].o->v[0], 0, nullptr) }), 2);
return UNDEF;
}
static V w553(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b553(E)); }
/* a function, avatar-round.js:5 */
static V b491(V p_3710) {
Obj *opt_3475 = box(p_3710); Obj *P_3476 = box(UNDEF); Obj *Y_3477 = box(UNDEF); Obj *V_3478 = box(UNDEF); Obj *M_3479 = box(UNDEF); Obj *cl_3480 = box(UNDEF); Obj *mix_3481 = box(UNDEF); Obj *soft_3482 = box(UNDEF); Obj *LIGHT_3483 = box(UNDEF); Obj *DARK_3484 = box(UNDEF); Obj *FACE_3485 = box(UNDEF); Obj *T_3486 = box(UNDEF); Obj *L_3487 = box(UNDEF); Obj *STOPS_3488 = box(UNDEF); Obj *g_3491 = box(UNDEF); Obj *B_3492 = box(UNDEF); Obj *R_3493 = box(UNDEF); Obj *at_3494 = box(UNDEF); Obj *attr_3495 = box(UNDEF); Obj *cam_3496 = box(UNDEF); Obj *down_3497 = box(UNDEF); Obj *slide_3498 = box(UNDEF); Obj *goal_3499 = box(UNDEF); Obj *tw_3500 = box(UNDEF); Obj *shown_3501 = box(UNDEF); Obj *moveNo_3502 = box(UNDEF); Obj *people_3503 = box(UNDEF); Obj *who_3504 = box(UNDEF); Obj *strip_3506 = box(UNDEF); Obj *words_3507 = box(UNDEF); Obj *row_3508 = box(UNDEF); Obj *wide_3509 = box(UNDEF); Obj *run_3510 = box(UNDEF); Obj *look_3511 = box(UNDEF); Obj *clock_3512 = box(UNDEF); Obj *meet_3513 = box(UNDEF); Obj *turn_3514 = box(UNDEF); Obj *life_3515 = box(UNDEF); Obj *idle_3516 = box(UNDEF); Obj *stop_3517 = box(UNDEF); Obj *part_3518 = box(UNDEF); Obj *isPart_3519 = box(UNDEF); Obj *tell_3520 = box(UNDEF); Obj *moveOf_3521 = box(UNDEF); Obj *fix_3522 = box(UNDEF); Obj *person_3523 = box(UNDEF); Obj *beside_3524 = box(UNDEF); Obj *wear_3525 = box(UNDEF); Obj *take_3526 = box(UNDEF); Obj *play_3527 = box(UNDEF); Obj *start_3528 = box(UNDEF); Obj *go_3529 = box(UNDEF); Obj *anyone_3530 = box(UNDEF); Obj *last__3531 = box(UNDEF); Obj *to_3532 = box(UNDEF); Obj *roll_3533 = box(UNDEF); Obj *widths_3534 = box(UNDEF); Obj *next__3535 = box(UNDEF); Obj *toBody_3536 = box(UNDEF); Obj *whole_3537 = box(UNDEF); Obj *WIDE_3538 = box(UNDEF); Obj *LONG_3539 = box(UNDEF); Obj *STEP_3540 = box(UNDEF); Obj *colors_3541 = box(UNDEF); Obj *isColor_3542 = box(UNDEF); Obj *cKey_3543 = box(UNDEF); Obj *settle_3544 = box(UNDEF); Obj *aim_3548 = box(UNDEF); Obj *tap_3549 = box(UNDEF); Obj *text_3551 = box(UNDEF); Obj *name_3553 = box(UNDEF); Obj *where_3554 = box(UNDEF); Obj *step_3555 = box(UNDEF); Obj *api_3557 = box(UNDEF); bset(beside_3524, js_fn(w501, Vs({ O(stop_3517), O(who_3504), O(people_3503), O(B_3492), O(person_3523), O(part_3518), O(P_3476) }), 7)); bset(wear_3525, js_fn(w502, Vs({ O(B_3492) }), 1)); bset(take_3526, js_fn(w503, Vs({ O(stop_3517), O(play_3527), O(moveNo_3502), O(beside_3524), O(who_3504), O(wear_3525), O(shown_3501), O(tell_3520) }), 8)); bset(play_3527, js_fn(w504, Vs({ O(moveNo_3502), O(fix_3522), O(moveOf_3521), O(start_3528), O(shown_3501), O(tell_3520) }), 6)); bset(go_3529, js_fn(w506, Vs({ O(stop_3517), O(at_3494), O(cl_3480), O(STOPS_3488), O(attr_3495), O(shown_3501), O(slide_3498), O(goal_3499), O(tw_3500), O(start_3528), O(moveOf_3521), O(moveNo_3502), O(B_3492), O(idle_3516), O(people_3503), O(who_3504), O(tell_3520) }), 17)); bset(anyone_3530, js_fn(w507, Vs({ O(settle_3544), O(P_3476), O(at_3494), O(attr_3495), O(run_3510), O(slide_3498), O(tw_3500), O(shown_3501), O(people_3503), O(who_3504), O(wear_3525), O(meet_3513), O(L_3487), O(turn_3514), O(B_3492), O(M_3479), O(idle_3516), O(tell_3520) }), 18)); bset(to_3532, js_fn(w510, Vs({ O(run_3510), O(cl_3480), O(last__3531) }), 3)); bset(roll_3533, js_fn(w511, Vs({ O(row_3508), O(cl_3480), O(last__3531), O(at_3494), O(go_3529) }), 5)); bset(widths_3534, js_fn(w512, Vs({ O(L_3487), O(R_3493), O(g_3491), O(FACE_3485), O(wide_3509), O(STOPS_3488) }), 6)); bset(settle_3544, js_fn(w521, Vs({ O(goal_3499), O(slide_3498), O(tw_3500), O(take_3526) }), 4)); V press_3545 = js_fn(w522, Vs({ O(settle_3544), O(meet_3513), O(run_3510), O(down_3497), O(clock_3512), O(row_3508), O(isPart_3519), O(attr_3495), O(isColor_3542), O(B_3492), O(part_3518), O(cKey_3543), O(aim_3548) }), 13); (void)press_3545; V drag_3546 = js_fn(w523, Vs({ O(aim_3548), O(down_3497), O(clock_3512), O(B_3492), O(toBody_3536), O(wide_3509), O(next__3535), O(cl_3480), O(last__3531), O(roll_3533), O(attr_3495), O(beside_3524), O(slide_3498), O(stop_3517), O(whole_3537), O(tw_3500), O(Y_3477), O(isColor_3542), O(colors_3541), O(STEP_3540), O(strip_3506), O(part_3518), O(cKey_3543), O(wear_3525), O(P_3476), O(tell_3520), O(LONG_3539) }), 27); (void)drag_3546; V end_3547 = js_fn(w524, Vs({ O(down_3497), O(B_3492), O(cl_3480), O(cam_3496), O(tap_3549), O(row_3508), O(next__3535), O(at_3494), O(last__3531), O(to_3532), O(attr_3495), O(strip_3506), O(slide_3498), O(R_3493), O(beside_3524), O(goal_3499), O(WIDE_3538) }), 17); (void)end_3547; bset(tap_3549, js_fn(w526, Vs({ O(L_3487), O(R_3493), O(anyone_3530), O(words_3507), O(attr_3495), O(shown_3501), O(tell_3520), O(wide_3509), O(at_3494), O(last__3531), O(next__3535), O(to_3532), O(isPart_3519), O(isColor_3542), O(wear_3525), O(P_3476), O(B_3492), O(part_3518), O(cl_3480), O(LONG_3539), O(cKey_3543), O(STEP_3540), O(colors_3541), O(stop_3517), O(start_3528), O(moveOf_3521), O(moveNo_3502), O(M_3479), O(idle_3516) }), 29)); V key_3550 = js_fn(w528, Vs({ O(settle_3544), O(to_3532), O(run_3510), O(at_3494), O(attr_3495), O(beside_3524), O(stop_3517), O(take_3526), O(tw_3500), O(Y_3477), O(B_3492), O(slide_3498), O(goal_3499), O(WIDE_3538), O(isColor_3542), O(wear_3525), O(P_3476), O(part_3518), O(cl_3480), O(cKey_3543), O(colors_3541), O(tell_3520) }), 22); (void)key_3550; bset(text_3551, js_fn(w529, Vs({ O(g_3491), O(FACE_3485) }), 2)); bset(where_3554, js_fn(w532, Vs({ O(down_3497), O(B_3492), O(meet_3513), O(stop_3517), O(isPart_3519), O(R_3493), O(V_3478), O(attr_3495) }), 8)); bset(step_3555, js_fn(w533, Vs({ O(B_3492), O(stop_3517), O(clock_3512), O(shown_3501), O(meet_3513), O(turn_3514), O(down_3497), O(L_3487), O(R_3493), O(toBody_3536), O(run_3510), O(row_3508), O(roll_3533), O(goal_3499), O(slide_3498), O(settle_3544), O(tw_3500), O(life_3515), O(look_3511), O(where_3554), O(people_3503), O(cam_3496), O(mix_3481) }), 23)); V paint_3556 = js_fn(w534, Vs({ O(cam_3496), O(step_3555), O(g_3491), O(R_3493), O(LIGHT_3483), O(wide_3509), O(widths_3534), O(stop_3517), O(slide_3498), O(whole_3537), O(tw_3500), O(V_3478), O(B_3492), O(WIDE_3538), O(part_3518), O(meet_3513), O(cl_3480), O(L_3487), O(down_3497), O(shown_3501), O(row_3508), O(at_3494), O(DARK_3484), O(last__3531), O(mix_3481), O(text_3551), O(STOPS_3488), O(name_3553), O(soft_3482), O(turn_3514), O(T_3486), O(words_3507), O(isPart_3519), O(P_3476), O(FACE_3485), O(attr_3495), O(isColor_3542), O(colors_3541), O(cKey_3543), O(strip_3506), O(STEP_3540), O(opt_3475) }), 42); (void)paint_3556; 
bset(opt_3475, ({ auto t_3747 = opt_3475->v[0]; tru(t_3747) ? t_3747 : js_objlit(nullptr, nullptr, 0); }));
bset(P_3476, get(js_global("window"), W[639], &C[2172]));
bset(Y_3477, get(js_global("window"), W[831], &C[2173]));
bset(V_3478, get(js_global("window"), W[623], &C[2174]));
bset(M_3479, get(js_global("window"), W[754], &C[2175]));
V t_3748 = Y_3477->v[0]; bset(cl_3480, get(t_3748, W[828], &C[2176])); bset(mix_3481, get(t_3748, W[827], &C[2177])); bset(soft_3482, get(t_3748, W[829], &C[2178]));
bset(LIGHT_3483, get(V_3478->v[0], W[939], &C[2179]));
bset(DARK_3484, get(V_3478->v[0], W[938], &C[2180]));
bset(FACE_3485, S(W[971]));
bset(T_3486, ({ V t_3752 = js_objlit(nullptr, nullptr, 0); js_put(t_3752, W[40], S(W[8])); js_put(t_3752, W[41], S(W[9])); js_put(t_3752, W[42], S(W[10])); js_put(t_3752, W[43], S(W[11])); js_put(t_3752, W[44], S(W[12])); js_put(t_3752, W[13], S(W[13])); js_assign(t_3752, get(opt_3475->v[0], W[49], &C[2181])); t_3752; }));
bset(L_3487, ({ V t_3753 = js_objlit(nullptr, nullptr, 0); js_put(t_3753, W[53], N((-0.86f))); js_put(t_3753, W[54], N(0.122f)); js_put(t_3753, W[55], N(0.072f)); js_put(t_3753, W[56], N(0.52f)); js_put(t_3753, W[57], N(0.115f)); js_put(t_3753, W[58], N((-0.725f))); js_put(t_3753, W[59], N(0.076f)); js_put(t_3753, W[60], N(1.82f)); js_put(t_3753, W[61], N((-2.455f))); js_put(t_3753, W[62], N(0.595f)); js_put(t_3753, W[63], N(0.146f)); js_put(t_3753, W[64], N(0.074f)); js_put(t_3753, W[65], N((-0.76f))); js_put(t_3753, W[66], js_arr(Vs({ N((-0.27f)), N(0.33f) }), 2)); js_put(t_3753, W[67], N(0.2f)); js_put(t_3753, W[68], N((float)(360))); js_put(t_3753, W[69], N(0.5f)); js_put(t_3753, W[44], js_arr(Vs({ N(0.74f), N((-0.4f)) }), 2)); js_put(t_3753, W[70], N(0.07f)); js_put(t_3753, W[71], N(0.068f)); js_put(t_3753, W[72], N(0.2f)); js_put(t_3753, W[73], N(1.8f)); js_assign(t_3753, get(opt_3475->v[0], W[103], &C[2182])); t_3753; }));
bset(STOPS_3488, ({ V t_3754 = js_arr(nullptr, 0); js_push(t_3754, js_objlit(KT[345], Vs({ S(W[40]), get(T_3486->v[0], W[42], &C[2183]), js_arr(Vs({ S(W[455]) }), 1), js_arr(Vs({ S(W[23]) }), 1) }), 4)); js_push_all(t_3754, get(P_3476->v[0], W[625], &C[2184])); js_push(t_3754, js_objlit(KT[345], Vs({ S(W[43]), get(T_3486->v[0], W[43], &C[2185]), js_arr(Vs({ S(W[455]) }), 1), js_arr(Vs({ S(W[23]) }), 1) }), 4)); t_3754; }));
V ORDER_3489 = js_arr(Vs({ S(W[649]), S(W[676]), S(W[696]), S(W[691]), S(W[657]) }), 5); (void)ORDER_3489;
V MOVES_3490 = js_mcall(ORDER_3489, W[392], M_flatMap, 1, Vs({ js_fn(w492, Vs({ O(M_3479) }), 1) })); (void)MOVES_3490;
bset(g_3491, NUL_());
bset(B_3492, js_mcall(Y_3477->v[0], W[818], M_none, 1, Vs({ ({ auto t_3755 = get(opt_3475->v[0], W[50], &C[2188]); tru(t_3755) ? t_3755 : js_mcall(P_3476->v[0], W[632], M_none, 0, nullptr); }) })));
bset(R_3493, val(180));
bset(at_3494, ((eq(get(opt_3475->v[0], W[90], &C[2189]), UNDEF)) ? N((float)(1)) : get(opt_3475->v[0], W[90], &C[2190])));
bset(attr_3495, S(W[23]));
bset(cam_3496, NUL_());
bset(down_3497, NUL_());
bset(slide_3498, val(0));
bset(goal_3499, NUL_());
bset(tw_3500, NUL_());
bset(shown_3501, val(0));
bset(moveNo_3502, val(0));
bset(people_3503, js_arr(Vs({ NUL_() }), 1));
bset(who_3504, val(0));
int last_3505 = 0; (void)last_3505;
bset(strip_3506, val(0));
bset(words_3507, js_arr(nullptr, 0));
bset(row_3508, val(0));
bset(wide_3509, NUL_());
bset(run_3510, NUL_());
bset(look_3511, js_arr(Vs({ N((float)(0)), N((float)(0)) }), 2));
bset(clock_3512, val(0));
bset(meet_3513, val(0));
bset(turn_3514, val(0));
bset(life_3515, js_mcall(get(js_global("window"), W[943], &C[2191]), W[942], M_none, 0, nullptr));
bset(idle_3516, js_mcall(M_3479->v[0], W[751], M_none, 1, Vs({ S(W[655]) })));
bset(stop_3517, js_fn(w494, Vs({ O(STOPS_3488), O(at_3494) }), 2));
bset(part_3518, js_fn(w495, Vs({ O(P_3476), O(at_3494) }), 2));
bset(isPart_3519, js_fn(w496, Vs({ O(at_3494), O(P_3476) }), 2));
bset(tell_3520, js_fn(w497, Vs({ O(opt_3475), O(api_3557) }), 2));
(void)js_mcall(B_3492->v[0], W[781], M_none, 1, Vs({ idle_3516->v[0] }));
(void)js_mcall(B_3492->v[0], W[161], M_none, 1, Vs({ N(0.05f) }));
bset(row_3508, at_3494->v[0]);
bset(moveOf_3521, js_fn(w498, Vs({ MOVES_3490, O(M_3479) }), 2));
bset(fix_3522, js_fn(w499, Vs({ MOVES_3490 }), 1));
bset(person_3523, js_fn(w500, Vs({ O(people_3503), O(P_3476) }), 2));




bset(start_3528, js_fn(w505, Vs({ O(B_3492) }), 1));


bset(last__3531, val((js_len(STOPS_3488->v[0]) - (float)(1))));



bset(next__3535, js_fn(w514, Vs({ O(wide_3509), O(L_3487), O(R_3493) }), 3));
bset(toBody_3536, js_fn(w515, Vs({ O(R_3493), O(cam_3496) }), 2));
bset(whole_3537, js_fn(w516, Vs({ O(stop_3517) }), 1));
bset(WIDE_3538, js_fn(w517, Vs({ O(R_3493) }), 1));
bset(LONG_3539, val(((num(idx(get(L_3487->v[0], W[66], &C[2204]), 1)) - num(idx(get(L_3487->v[0], W[66], &C[2205]), 0))) * num(R_3493->v[0]))));
bset(STEP_3540, val((num(get(L_3487->v[0], W[67], &C[2206])) * num(R_3493->v[0]))));
bset(colors_3541, js_fn(w518, Vs({ O(P_3476), O(part_3518), O(attr_3495) }), 3));
bset(isColor_3542, js_fn(w519, Vs({ O(attr_3495) }), 1));
bset(cKey_3543, js_fn(w520, Vs({ O(attr_3495) }), 1));




bset(aim_3548, js_fn(w525, Vs({ O(look_3511), O(R_3493) }), 2));



V nth_3552 = js_fn(w530, Vs({ O(T_3486) }), 1); (void)nth_3552;
bset(name_3553, js_fn(w531, Vs({ O(stop_3517), O(who_3504), O(T_3486), O(moveNo_3502), MOVES_3490, nth_3552, O(moveOf_3521), O(part_3518), O(B_3492) }), 9));



bset(api_3557, ({ V t_3760 = js_objlit(nullptr, nullptr, 0); { V g_ = js_fn(w543, Vs({ O(B_3492) }), 1); g_.t = T_GET; js_put(t_3760, W[50], g_); } { V g_ = js_fn(w544, Vs({ O(stop_3517) }), 1); g_.t = T_GET; js_put(t_3760, W[973], g_); } { V g_ = js_fn(w545, Vs({ O(attr_3495) }), 1); g_.t = T_GET; js_put(t_3760, W[974], g_); } { V g_ = js_fn(w546, Vs({ O(moveOf_3521), O(moveNo_3502) }), 2); g_.t = T_GET; js_put(t_3760, W[43], g_); } js_put(t_3760, W[975], MOVES_3490); js_put(t_3760, W[307], B_3492->v[0]); js_put(t_3760, W[780], js_fn(w547, Vs({ O(settle_3544), O(wear_3525), O(stop_3517), O(people_3503), O(tell_3520) }), 5)); js_put(t_3760, W[976], js_fn(w548, Vs({ O(settle_3544), O(run_3510), O(row_3508), O(STOPS_3488), O(go_3529) }), 5)); js_put(t_3760, W[977], anyone_3530->v[0]); js_put(t_3760, W[781], js_fn(w550, Vs({ O(settle_3544), O(stop_3517), O(at_3494), O(row_3508), O(STOPS_3488), O(run_3510), O(attr_3495), O(play_3527), MOVES_3490 }), 9)); js_put(t_3760, W[130], js_fn(w552, Vs({ O(B_3492) }), 1)); js_put(t_3760, W[978], press_3545); js_put(t_3760, W[787], drag_3546); js_put(t_3760, W[979], end_3547); js_put(t_3760, W[980], aim_3548->v[0]); js_put(t_3760, W[981], key_3550); js_put(t_3760, W[161], step_3555->v[0]); js_put(t_3760, W[303], paint_3556); { V g_ = js_fn(w553, Vs({ O(stop_3517), O(name_3553) }), 2); g_.t = T_GET; js_put(t_3760, W[47], g_); } t_3760; }));
return api_3557->v[0];
return UNDEF;
}
static V w491(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b491((n > 0 ? A[0] : UNDEF))); }
/* the script avatar-round.js */
static void s554(void) {
set(js_global("window"), W[982], js_fn(w491, nullptr, 0), &C[2231]);

}
/* kept, circle-avatar.js:6 */
static V b557(V *E) {
{ return js_mcall(get(js_global("window"), W[639], &C[2244]), W[638], M_none, 1, Vs({ js_mcall(js_global("localStorage"), W[984], M_getItem, 1, Vs({ E[0] })) })); }
return UNDEF;
}
static V w557(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b557(E)); }
/* keep, circle-avatar.js:6 */
static V b558(V *E) {
{ (void)js_mcall(js_global("localStorage"), W[985], M_setItem, 2, Vs({ E[0], js_mcall(get(js_global("window"), W[639], &C[2245]), W[637], M_none, 1, Vs({ get(E[1].o->v[0], W[50], &C[2246]) })) })); }
return UNDEF;
}
static V w558(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b558(E)); }
/* open, circle-avatar.js:7 */
static V b559(V *E) {
return ({ auto t_3798 = E[0].o->v[0]; tru(t_3798) ? t_3798 : ({ auto t_3799 = js_mcall(js_global("window"), W[982], M_none, 1, Vs({ js_objlit(KT[347], Vs({ ({ auto t_3800 = js_call(E[1], 0, nullptr); tru(t_3800) ? t_3800 : js_mcall(get(js_global("window"), W[639], &C[2247]), W[632], M_none, 0, nullptr); }), N((float)(3)), B(false), E[2], E[3] }), 5) })); bset(E[0].o, t_3799); t_3799; }); });
}
static V w559(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b559(E)); }
/* at, circle-avatar.js:7 */
static V b560(V *E, float x_3773, float y_3774) {
V t_3801 = js_mcall(E[0], W[986], M_none, 0, nullptr); V cx_3775 = get(t_3801, W[987], &C[2248]); (void)cx_3775; V cy_3776 = get(t_3801, W[988], &C[2249]); (void)cy_3776; V R_3777 = get(t_3801, W[642], &C[2250]); (void)R_3777;
return js_arr(Vs({ N((((x_3773 - num(cx_3775)) / num(R_3777)) * (float)(180))), N((((y_3774 - num(cy_3776)) / num(R_3777)) * (float)(180))) }), 2);
return UNDEF;
}
static V w560(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b560(E, (n > 0 ? num(A[0]) : NAN), (n > 1 ? num(A[1]) : NAN))); }
/* a function, circle-avatar.js:9 */
static V b562(V *E, V x_3778, float cx_3779, float cy_3780, float R_3781) {
(void)js_mcall(x_3778, W[208], M_save, 0, nullptr);
(void)js_mcall(x_3778, W[280], M_translate, 2, Vs({ N((cx_3779 - R_3781)), N((cy_3780 - R_3781)) }));
(void)js_mcall(x_3778, W[282], M_scale, 2, Vs({ N((R_3781 / (float)(180))), N((R_3781 / (float)(180))) }));
(void)js_mcall(js_call(E[0], 0, nullptr), W[303], M_none, 1, Vs({ x_3778 }));
(void)js_mcall(x_3778, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w562(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b562(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:10 */
static V b564(V *E, V p_3784, V q_3785) {
return js_mcall(E[0].o->v[0], W[787], M_none, 1, Vs({ js_call(E[1], 2, Vs({ p_3784, q_3785 })) }));
}
static V w564(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b564(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:10 */
static V b565(V *E) {
(void)js_mcall(E[0].o->v[0], W[979], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr);
return UNDEF;
}
static V w565(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b565(E)); }
/* a function, circle-avatar.js:10 */
static V b563(V *E, V x_3782, V y_3783) {
(void)({ V t_3805 = js_call(E[0], 0, nullptr); js_mcall(t_3805, W[978], M_none, 1, Vs({ js_call(E[1], 2, Vs({ x_3782, y_3783 })) })); });
return js_objlit(KT[348], Vs({ js_fn(w564, Vs({ O(E[2].o), E[1] }), 2), js_fn(w565, Vs({ O(E[2].o), E[3] }), 2) }), 2);
return UNDEF;
}
static V w563(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b563(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? A[1] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static bool b566(V *E, V dt_3786) {
(void)js_mcall(js_call(E[0], 0, nullptr), W[161], M_none, 1, Vs({ dt_3786 }));
return (true);
return 0;
}
static V w566(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b566(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:11 */
static V b567(V *E) {
if (tru(E[0].o->v[0])) { (void)js_mcall(E[0].o->v[0], W[979], M_none, 0, nullptr);
(void)js_call(E[1], 0, nullptr); }
return UNDEF;
}
static V w567(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b567(E)); }
/* page, circle-avatar.js:8 */
static V b561(V *E) {
return js_objlit(KT[349], Vs({ B(true), S(W[391]), B(true), js_arr(nullptr, 0), js_fn(w562, Vs({ E[0] }), 1), js_fn(w563, Vs({ E[0], E[1], O(E[2].o), E[3] }), 4), js_fn(w566, Vs({ E[0] }), 1), js_fn(w567, Vs({ O(E[2].o), E[3] }), 2) }), 8);
}
static V w561(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b561(E)); }
/* a function, circle-avatar.js:14 */
static V b569(V *E, V q_3790) {
return js_mcall(E[0], W[249], M_none, 1, Vs({ q_3790 }));
}
static V w569(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b569(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:14 */
static bool b570() {
return (false);
}
static V w570(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b570()); }
/* a function, circle-avatar.js:15 */
static V b571(V *E) {
return js_mcall(E[0], W[300], M_none, 0, nullptr);
}
static V w571(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b571(E)); }
/* a function, circle-avatar.js:15 */
static V b572(V *E) {
return js_mcall(E[0], W[301], M_none, 0, nullptr);
}
static V w572(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b572(E)); }
/* a function, circle-avatar.js:15 */
static V b573(V *E) {
return js_mcall(E[0], W[302], M_none, 0, nullptr);
}
static V w573(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b573(E)); }
/* a function, circle-avatar.js:16 */
static bool b574(V *E, V dt_3791) {
(void)js_mcall(E[0], W[161], M_none, 1, Vs({ dt_3791 }));
return (true);
return 0;
}
static V w574(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b574(E, (n > 0 ? A[0] : UNDEF))); }
/* a function, circle-avatar.js:16 */
static V b575(V *E, V x_3792, float cx_3793, float cy_3794, float R_3795) {
(void)js_mcall(x_3792, W[208], M_save, 0, nullptr);
(void)js_mcall(x_3792, W[280], M_translate, 2, Vs({ N((cx_3793 - R_3795)), N((cy_3794 - R_3795)) }));
(void)js_mcall(x_3792, W[282], M_scale, 2, Vs({ N((R_3795 / (float)(180))), N((R_3795 / (float)(180))) }));
(void)js_mcall(E[0], W[303], M_none, 3, Vs({ x_3792, js_mcall(E[1], W[993], M_none, 0, nullptr), js_mcall(E[1], W[994], M_none, 0, nullptr) }));
(void)js_mcall(x_3792, W[217], M_restore, 0, nullptr);
return UNDEF;
}
static V w575(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b575(E, (n > 0 ? A[0] : UNDEF), (n > 1 ? num(A[1]) : NAN), (n > 2 ? num(A[2]) : NAN), (n > 3 ? num(A[3]) : NAN))); }
/* a function, circle-avatar.js:16 */
static V b576() {

return UNDEF;
}
static V w576(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b576()); }
/* a function, circle-avatar.js:16 */
static V b577(V *E) {
return js_mcall(E[0], W[894], M_none, 0, nullptr);
}
static V w577(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b577(E)); }
/* stage, circle-avatar.js:13 */
static V b568(V *E) {
V own_3787 = ({ auto t_3806 = js_call(E[0], 0, nullptr); tru(t_3806) ? t_3806 : js_mcall(get(js_global("window"), W[639], &C[2251]), W[632], M_none, 0, nullptr); }); (void)own_3787;
V FACE_3788 = js_mcall(js_global("window"), W[274], M_none, 1, Vs({ js_objlit(KT[350], Vs({ js_fn(w569, Vs({ E[1] }), 1), js_fn(w570, nullptr, 0) }), 2) })); (void)FACE_3788;
(void)js_mcall(E[1], W[270], M_none, 1, Vs({ js_mcall(js_global("window"), W[944], M_none, 1, Vs({ own_3787 })) }));
V S_3789 = js_mcall(js_global("window"), W[949], M_none, 1, Vs({ js_objlit(KT[351], Vs({ own_3787, js_mcall(E[1], W[40], M_none, 0, nullptr), js_mcall(E[1], W[179], M_none, 0, nullptr), js_mcall(E[1], W[461], M_none, 0, nullptr), js_mcall(E[1], W[946], M_none, 0, nullptr), js_mcall(E[1], W[285], M_none, 0, nullptr), js_mcall(E[1], W[178], M_none, 0, nullptr), js_fn(w571, Vs({ E[1] }), 1), js_fn(w572, Vs({ E[1] }), 1), js_fn(w573, Vs({ E[1] }), 1), FACE_3788, get(E[1], W[948], &C[2252]) }), 12) })); (void)S_3789;
return js_objlit(KT[352], Vs({ js_fn(w574, Vs({ S_3789 }), 1), js_fn(w575, Vs({ S_3789, E[1] }), 2), js_fn(w576, nullptr, 0), js_fn(w577, Vs({ S_3789 }), 1) }), 4);
return UNDEF;
}
static V w568(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b568(E)); }
/* a function, circle-avatar.js:18 */
static bool b578(V *E) {
return !!tru(js_call(E[0], 0, nullptr));
}
static V w578(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b578(E)); }
/* a function, circle-avatar.js:18 */
static V b579(V *E) {
{ return ({ auto t_3807 = js_mcall(js_global("localStorage"), W[984], M_getItem, 1, Vs({ E[0] })); tru(t_3807) ? t_3807 : S(W[391]); }); }
return UNDEF;
}
static V w579(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b579(E)); }
/* a function, circle-avatar.js:18 */
static V b580(V *E) {
return js_mcall(js_global("window"), W[944], M_none, 1, Vs({ ({ auto t_3808 = js_call(E[0], 0, nullptr); tru(t_3808) ? t_3808 : js_mcall(get(js_global("window"), W[639], &C[2253]), W[632], M_none, 0, nullptr); }) }));
}
static V w580(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b580(E)); }
/* a function, circle-avatar.js:18 */
static V b581(V *E) {
return E[0].o->v[0];
}
static V w581(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b581(E)); }
/* a function, circle-avatar.js:3 */
static V b556(V api_3762) {

V KEY_3763 = S(W[983]); (void)KEY_3763;
V T_3764 = get(get(get(get(js_global("window"), W[52], &C[2232]), W[51], &C[2233]), W[50], &C[2234]), W[49], &C[2235]); (void)T_3764;
V L_3765 = get(get(js_global("window"), W[200], &C[2236]), W[50], &C[2237]); (void)L_3765;
Obj *A_3766 = box(NUL_());
(void)({ V t_3796 = get(get(js_global("window"), W[639], &C[2238]), W[627], &C[2239]); js_assign(t_3796, get(T_3764, W[45], &C[2240])); t_3796; });
(void)({ V t_3797 = get(get(js_global("window"), W[639], &C[2241]), W[628], &C[2242]); js_assign(t_3797, get(T_3764, W[46], &C[2243])); t_3797; });
V kept_3767 = js_fn(w557, Vs({ KEY_3763 }), 1); (void)kept_3767;
V keep_3768 = js_fn(w558, Vs({ KEY_3763, O(A_3766) }), 2); (void)keep_3768;
V open_3769 = js_fn(w559, Vs({ O(A_3766), kept_3767, T_3764, L_3765 }), 4); (void)open_3769;
V at_3770 = js_fn(w560, Vs({ api_3762 }), 1); (void)at_3770;
V page_3771 = js_fn(w561, Vs({ open_3769, at_3770, O(A_3766), keep_3768 }), 4); (void)page_3771;
V stage_3772 = js_fn(w568, Vs({ kept_3767, api_3762 }), 2); (void)stage_3772;
return js_objlit(KT[354], Vs({ js_objlit(KT[353], Vs({ page_3771, stage_3772 }), 2), stage_3772, js_fn(w578, Vs({ kept_3767 }), 1), js_fn(w579, Vs({ KEY_3763 }), 1), js_fn(w580, Vs({ kept_3767 }), 1), js_fn(w581, Vs({ O(A_3766) }), 1) }), 6);
return UNDEF;
}
static V w556(V *E, int n, const V *A) { (void)E; (void)n; (void)A; return val(b556((n > 0 ? A[0] : UNDEF))); }
/* the script circle-avatar.js */
static void s582(void) {
set(js_global("window"), W[998], js_fn(w556, nullptr, 0), &C[2254]);

}
static void start(void) { const uint16_t *k = KI; const Str **o = KT_; for (int i = 0; i < 355; i++) { int n = *k++; KT[i] = o; while (n--) *o++ = W[*k++]; } for (V &g : G) g = UNDEF; s2(); s59(); s71(); s111(); s153(); s172(); s231(); s455(); s489(); s554(); s582(); }
extern const JsPart js_avatar = { WS, W, 999, G, 248, start };
